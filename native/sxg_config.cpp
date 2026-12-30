#include "sxg_config.hpp"

#include <array>
#include <cstdlib>
#include <fstream>
#include <system_error>
#include <vector>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#else
#include <limits.h>
#include <unistd.h>
#endif

namespace sxg {
namespace {

std::string trim(const std::string& text) {
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return {};
    }
    const auto last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

std::string to_lower(std::string value) {
    for (char& ch : value) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return value;
}

std::string normalize_key(const std::string& key) {
    std::string normalized = to_lower(key);
    for (char& ch : normalized) {
        if (ch == '-') {
            ch = '_';
        }
    }
    return normalized;
}

bool parse_int(const std::string& text, long long& out) {
    if (text.empty()) {
        return false;
    }
    char* end = nullptr;
    const long long value = std::strtoll(text.c_str(), &end, 10);
    if (end == text.c_str() || *end != '\0') {
        return false;
    }
    out = value;
    return true;
}

bool parse_bool(const std::string& text, bool& out) {
    const std::string lowered = to_lower(text);
    if (lowered == "1" || lowered == "true" || lowered == "yes" ||
        lowered == "on") {
        out = true;
        return true;
    }
    if (lowered == "0" || lowered == "false" || lowered == "no" ||
        lowered == "off") {
        out = false;
        return true;
    }
    return false;
}

}  // namespace

std::filesystem::path native_executable_directory() {
#if defined(_WIN32)
    std::wstring buffer(MAX_PATH, L'\0');
    for (;;) {
        const DWORD size = GetModuleFileNameW(nullptr, buffer.data(),
                                              static_cast<DWORD>(buffer.size()));
        if (size == 0) {
            break;
        }
        if (size < buffer.size()) {
            buffer.resize(size);
            return std::filesystem::path(buffer).parent_path();
        }
        buffer.resize(buffer.size() * 2);
    }
#elif defined(__APPLE__)
    std::uint32_t size = 0;
    _NSGetExecutablePath(nullptr, &size);
    if (size > 0) {
        std::string buffer(size, '\0');
        if (_NSGetExecutablePath(buffer.data(), &size) == 0) {
            buffer.resize(std::char_traits<char>::length(buffer.c_str()));
            std::error_code ec;
            const auto absolute = std::filesystem::weakly_canonical(buffer, ec);
            return (ec ? std::filesystem::path(buffer) : absolute).parent_path();
        }
    }
#else
    std::array<char, PATH_MAX> buffer{};
    const ssize_t size = ::readlink("/proc/self/exe", buffer.data(),
                                    buffer.size() - 1);
    if (size > 0) {
        buffer[static_cast<std::size_t>(size)] = '\0';
        return std::filesystem::path(buffer.data()).parent_path();
    }
#endif
    std::error_code ec;
    return std::filesystem::current_path(ec);
}

std::optional<std::filesystem::path> find_native_config_file(
    const std::filesystem::path& primary_directory) {
    if (const char* override_path = std::getenv("SYXG50_CONFIG")) {
        if (*override_path != '\0') {
            const std::filesystem::path path(override_path);
            std::error_code ec;
            if (std::filesystem::is_regular_file(path, ec)) {
                return path;
            }
            return std::nullopt;
        }
    }

    std::vector<std::filesystem::path> roots;
    auto add_root = [&](const std::filesystem::path& path) {
        if (path.empty()) {
            return;
        }
        for (const auto& existing : roots) {
            if (existing == path) {
                return;
            }
        }
        roots.push_back(path);
    };

    std::filesystem::path directory = primary_directory;
    if (directory.empty()) {
        std::error_code ec;
        directory = std::filesystem::current_path(ec);
    }
    for (int i = 0; i <= 5 && !directory.empty(); ++i) {
        add_root(directory);
        const auto parent = directory.parent_path();
        if (parent == directory) {
            break;
        }
        directory = parent;
    }
    std::error_code ec;
    add_root(std::filesystem::current_path(ec));

    for (const auto& root : roots) {
        const auto candidate = root / "config.ini";
        if (std::filesystem::is_regular_file(candidate, ec)) {
            return candidate;
        }
    }
    return std::nullopt;
}

bool load_native_config(const std::filesystem::path& path, NativeConfig& out,
                        std::string* error) {
    auto fail = [&](std::string message) {
        if (error != nullptr) {
            *error = std::move(message);
        }
        return false;
    };

    std::ifstream file(path, std::ios::binary);
    if (!file) {
        return fail("cannot open config file");
    }

    NativeConfig parsed;
    parsed.file_path = path;
    std::error_code ec;
    const auto absolute_path = std::filesystem::absolute(path, ec);
    parsed.base_directory = (ec ? path : absolute_path).parent_path();

    std::string section;
    std::string line;
    int line_number = 0;
    while (std::getline(file, line)) {
        ++line_number;
        if (line_number == 1 && line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF) {
            line.erase(0, 3);
        }
        line = trim(line);
        if (line.empty() || line[0] == '#' || line[0] == ';') {
            continue;
        }
        if (line.front() == '[' && line.back() == ']') {
            section = normalize_key(trim(line.substr(1, line.size() - 2)));
            continue;
        }
        const auto equal = line.find('=');
        if (equal == std::string::npos) {
            return fail("line " + std::to_string(line_number) +
                        ": expected key=value");
        }
        const std::string key = normalize_key(trim(line.substr(0, equal)));
        std::string value = trim(line.substr(equal + 1));
        if (value.size() >= 2 &&
            ((value.front() == '"' && value.back() == '"') ||
             (value.front() == '\'' && value.back() == '\''))) {
            value = value.substr(1, value.size() - 2);
        }
        if (key.empty()) {
            return fail("line " + std::to_string(line_number) +
                        ": empty key");
        }

        if (key == "channel10_melodic_bank_select" ||
            key == "xg_channel10_melodic_bank_select") {
            bool enabled = false;
            if (!parse_bool(value, enabled)) {
                return fail("line " + std::to_string(line_number) +
                            ": invalid value for '" + key +
                            "' (expected true/false or 1/0)");
            }
            parsed.channel10_melodic_bank_select = enabled;
        } else if (key == "fast_midi") {
            bool enabled = false;
            if (!parse_bool(value, enabled)) {
                return fail("line " + std::to_string(line_number) +
                            ": invalid value for '" + key +
                            "' (expected true/false or 1/0)");
            }
            parsed.fast_midi = enabled;
        } else if (key == "allow_extended_pitch_bend") {
            bool enabled = false;
            if (!parse_bool(value, enabled)) {
                return fail("line " + std::to_string(line_number) +
                            ": invalid value for '" + key +
                            "' (expected true/false or 1/0)");
            }
            parsed.allow_extended_pitch_bend = enabled;
        } else if (key == "driver") {
            parsed.original_driver = value;
        } else if (key == "fix_broken_legato_porta") {
            bool enabled = true;
            if (!parse_bool(value, enabled)) {
                return fail("line " + std::to_string(line_number) +
                            ": invalid value for '" + key +
                            "' (expected true/false or 1/0)");
            }
            parsed.fix_broken_legato_porta = enabled;
        } else if (key == "lag_free_controllers") {
            bool enabled = false;
            if (!parse_bool(value, enabled)) {
                return fail("line " + std::to_string(line_number) +
                            ": invalid value for '" + key +
                            "' (expected true/false or 1/0)");
            }
            parsed.lag_free_controllers = enabled;
        } else if (key == "reverb") {
            bool enabled = true;
            if (!parse_bool(value, enabled)) {
                return fail("line " + std::to_string(line_number) +
                            ": invalid value for '" + key +
                            "' (expected true/false or 1/0)");
            }
            parsed.reverb = enabled;
        } else if (key == "chorus") {
            bool enabled = true;
            if (!parse_bool(value, enabled)) {
                return fail("line " + std::to_string(line_number) +
                            ": invalid value for '" + key +
                            "' (expected true/false or 1/0)");
            }
            parsed.chorus = enabled;
        } else if (key == "variation") {
            bool enabled = true;
            if (!parse_bool(value, enabled)) {
                return fail("line " + std::to_string(line_number) +
                            ": invalid value for '" + key +
                            "' (expected true/false or 1/0)");
            }
            parsed.variation = enabled;
        } else if (key == "mubasic" || key == "mu_basic" ||
                   key == "mu_basic_voice_map") {
            bool enabled = false;
            if (!parse_bool(value, enabled)) {
                return fail("line " + std::to_string(line_number) +
                            ": invalid value for '" + key +
                            "' (expected true/false or 1/0)");
            }
            parsed.mu_basic_voice_map = enabled;
        } else if (key == "alternate_plugin_synth_reset" ||
                   key == "alt_plugreset") {
            bool enabled = false;
            if (!parse_bool(value, enabled)) {
                return fail("line " + std::to_string(line_number) +
                            ": invalid value for '" + key +
                            "' (expected true/false or 1/0)");
            }
            parsed.alternate_plugin_synth_reset = enabled;
        } else if (key == "pvl" || key == "pvl_enabled") {
            bool enabled = false;
            if (!parse_bool(value, enabled)) {
                return fail("line " + std::to_string(line_number) +
                            ": invalid value for '" + key +
                            "' (expected true/false or 1/0)");
            }
            if (section == "native") {
                parsed.native_pvl = enabled;
            } else {
                parsed.pvl = enabled;
            }
        } else if (key == "sg" || key == "sg_enabled") {
            bool enabled = false;
            if (!parse_bool(value, enabled)) {
                return fail("line " + std::to_string(line_number) +
                            ": invalid value for '" + key +
                            "' (expected true/false or 1/0)");
            }
            if (section == "native") {
                parsed.native_sg = enabled;
            } else {
                parsed.sg = enabled;
            }
        } else if (key == "pvl_driver") {
            parsed.pvl_driver = value;
        } else if (key == "sg_driver") {
            parsed.sg_driver = value;
        } else if (key == "polyphony" || key == "poly") {
            long long voices = 0;
            if (!parse_int(value, voices)) {
                return fail("line " + std::to_string(line_number) +
                            ": invalid value for '" + key +
                            "' (expected an integer)");
            }
            parsed.polyphony = static_cast<int>(
                voices < 32 ? 32 : (voices > 512 ? 512 : voices));
        } else if (key == "meta" || key == "meta_bank" ||
                   key == "metadata" || key == "metadata_bank") {
            parsed.meta_bank = value;
        } else if (key == "wave" || key == "wave_bank" ||
                   key == "wavebank") {
            parsed.wave_bank = value;
        } else if (key == "waveset" || key == "set_size" || key == "set") {
            const std::string lowered = to_lower(value);
            if (lowered == "2mb" || lowered == "2" || lowered == "0") {
                parsed.waveset = 2;
            } else if (lowered == "4mb" || lowered == "4" || lowered == "1") {
                parsed.waveset = 4;
            } else {
                return fail("line " + std::to_string(line_number) +
                            ": invalid value for '" + key +
                            "' (expected 2MB or 4MB)");
            }
        }
        // Unknown keys are ignored for forward compatibility and for sharing
        // config.ini with the Python reference tools.
    }

    out = std::move(parsed);
    return true;
}

std::filesystem::path resolve_native_config_path(const NativeConfig& config,
                                                 const std::string& value) {
    std::filesystem::path path(value);
    if (path.is_absolute()) {
        return path;
    }
    std::error_code ec;
    if (!config.base_directory.empty()) {
        const auto candidate = config.base_directory / path;
        if (std::filesystem::is_regular_file(candidate, ec)) {
            return candidate;
        }
    }
    const auto cwd_candidate = std::filesystem::current_path(ec) / path;
    if (!ec && std::filesystem::is_regular_file(cwd_candidate, ec)) {
        return cwd_candidate;
    }
    if (!config.base_directory.empty()) {
        return config.base_directory / path;
    }
    return path;
}

}  // namespace sxg
