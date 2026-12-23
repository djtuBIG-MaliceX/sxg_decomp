#pragma once

#include <filesystem>
#include <optional>
#include <string>

namespace sxg {

// Native engine options loaded from an optional config.ini. Unknown keys are
// ignored so the file can also carry settings for the Python reference tools.
struct NativeConfig {
    // XG mode only: allow MIDI CC0/32 Bank Select on the default drum part
    // (MIDI channel 10 / part 10) to leave bank MSB 127 and select a melodic
    // voice. Default false keeps channel 10 on the drum table.
    bool channel10_melodic_bank_select = false;

    // Optional native defaults:
    //   polyphony = 512
    //   meta_bank = sxgbin41.tbl
    //   wave_bank = sxgwave4.tbl
    //   waveset = 2MB | 4MB
    std::optional<int> polyphony;
    std::optional<std::string> meta_bank;
    std::optional<std::string> wave_bank;
    std::optional<int> waveset;

    std::filesystem::path file_path;
    std::filesystem::path base_directory;
};

// Directory containing the running executable.
std::filesystem::path native_executable_directory();

// Finds config.ini using this search order:
//   1. SYXG50_CONFIG override (if set, missing path returns nullopt)
//   2. primary_directory and up to five ancestors
//   3. current working directory
std::optional<std::filesystem::path> find_native_config_file(
    const std::filesystem::path& primary_directory);

// Parses an INI-style key=value file. Supports #/; comments, optional
// [section] headers, quoted values, and a UTF-8 BOM. Unknown keys are ignored.
// Returns false and fills error on a malformed entry; out is untouched then.
bool load_native_config(const std::filesystem::path& path, NativeConfig& out,
                        std::string* error = nullptr);

// Resolves a path from config relative to the config file directory (falling
// back to the current working directory).
std::filesystem::path resolve_native_config_path(const NativeConfig& config,
                                                 const std::string& value);

}  // namespace sxg
