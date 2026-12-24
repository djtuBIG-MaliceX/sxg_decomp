#include "sxg_worker_client.hpp"

#include "sxg_worker_protocol.hpp"

#include <algorithm>
#include <array>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <csignal>
#include <fcntl.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif
#endif

namespace sxg {
namespace {

namespace fs = std::filesystem;

bool file_exists(const fs::path& path) {
    std::error_code ec;
    return fs::is_regular_file(path, ec);
}

std::string get_env(const char* name) {
#ifdef _WIN32
    std::wstring wide(name, name + std::strlen(name));
    wchar_t buffer[32768];
    const DWORD size = GetEnvironmentVariableW(wide.c_str(), buffer,
                                               static_cast<DWORD>(std::size(buffer)));
    if (size == 0 || size >= std::size(buffer)) return {};
    const auto utf8 = fs::path(std::wstring(buffer, size)).u8string();
    return std::string(reinterpret_cast<const char*>(utf8.data()), utf8.size());
#else
    const char* value = std::getenv(name);
    return value ? std::string(value) : std::string();
#endif
}

fs::path executable_directory() {
#ifdef _WIN32
    std::wstring buffer(MAX_PATH, L'\0');
    for (;;) {
        const DWORD size = GetModuleFileNameW(nullptr, buffer.data(),
                                               static_cast<DWORD>(buffer.size()));
        if (size == 0) break;
        if (size < buffer.size()) {
            buffer.resize(size);
            return fs::path(buffer).parent_path();
        }
        buffer.resize(buffer.size() * 2);
    }
#elif defined(__APPLE__)
    std::uint32_t size = 0;
    _NSGetExecutablePath(nullptr, &size);
    if (size > 0) {
        std::string buffer(size, '\0');
        if (_NSGetExecutablePath(buffer.data(), &size) == 0) {
            buffer.resize(std::strlen(buffer.c_str()));
            std::error_code ec;
            auto absolute = fs::weakly_canonical(buffer, ec);
            return (ec ? fs::path(buffer) : absolute).parent_path();
        }
    }
#else
    std::array<char, PATH_MAX> buffer{};
    const ssize_t size = ::readlink("/proc/self/exe", buffer.data(),
                                    buffer.size() - 1);
    if (size > 0) {
        buffer[static_cast<size_t>(size)] = '\0';
        return fs::path(buffer.data()).parent_path();
    }
#endif
    std::error_code ec;
    return fs::current_path(ec);
}

std::string path_string(const fs::path& path) {
#ifdef _WIN32
    const auto utf8 = path.u8string();
    return std::string(reinterpret_cast<const char*>(utf8.data()), utf8.size());
#else
    return path.string();
#endif
}

#ifdef _WIN32
std::wstring widen(const std::string& value) {
    if (value.empty()) return {};
    int size = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, value.data(),
                                   static_cast<int>(value.size()), nullptr, 0);
    UINT codePage = CP_UTF8;
    DWORD flags = MB_ERR_INVALID_CHARS;
    if (size <= 0) {
        codePage = CP_ACP;
        flags = 0;
        size = MultiByteToWideChar(codePage, flags, value.data(),
                                   static_cast<int>(value.size()), nullptr, 0);
    }
    if (size <= 0) return std::wstring(value.begin(), value.end());
    std::wstring out(static_cast<size_t>(size), L'\0');
    MultiByteToWideChar(codePage, flags, value.data(),
                        static_cast<int>(value.size()), out.data(), size);
    return out;
}

std::wstring quote_arg(const std::wstring& arg) {
    if (arg.empty()) return L"\"\"";
    if (arg.find_first_of(L" \t\n\v\"") == std::wstring::npos) return arg;
    std::wstring out = L"\"";
    size_t backslashes = 0;
    for (wchar_t ch : arg) {
        if (ch == L'\\') {
            ++backslashes;
        } else if (ch == L'"') {
            out.append(backslashes * 2 + 1, L'\\');
            out.push_back(L'"');
            backslashes = 0;
        } else {
            out.append(backslashes, L'\\');
            backslashes = 0;
            out.push_back(ch);
        }
    }
    out.append(backslashes * 2, L'\\');
    out.push_back(L'"');
    return out;
}
#endif

}  // namespace

std::string find_worker(const std::string& requested_name) {
    std::string preferred_name = requested_name;
#ifdef _WIN32
    if (preferred_name.size() < 4 ||
        preferred_name.compare(preferred_name.size() - 4, 4, ".exe") != 0) {
        preferred_name += ".exe";
    }
#else
    if (preferred_name.size() >= 4 &&
        preferred_name.compare(preferred_name.size() - 4, 4, ".exe") == 0) {
        preferred_name.resize(preferred_name.size() - 4);
    }
#endif
    const std::string override_path = get_env("SYXG50_WORKER");
    if (!override_path.empty()) {
        std::error_code ec;
        if (fs::is_regular_file(fs::path(override_path), ec)) {
            return override_path;
        }
    }
    const std::string worker_dir = get_env("SYXG50_WORKER_DIR");
    if (!worker_dir.empty()) {
        const fs::path candidate = fs::path(worker_dir) / preferred_name;
        if (file_exists(candidate)) return path_string(candidate);
    }
    std::vector<fs::path> roots;
    fs::path directory = executable_directory();
    for (int i = 0; i < 6 && !directory.empty(); ++i) {
        roots.push_back(directory);
        const fs::path parent = directory.parent_path();
        if (parent == directory) break;
        directory = parent;
    }
    std::error_code ec;
    roots.push_back(fs::current_path(ec));
    const fs::path relative_candidates[] = {
        fs::path(preferred_name),
        fs::path("worker") / preferred_name,
        fs::path("driver") / preferred_name,
        fs::path("native") / "bin" / preferred_name,
        fs::path("original") / "Release" / preferred_name,
        fs::path("original") / preferred_name,
        fs::path("build-win32") / "original" / "Release" / preferred_name,
        fs::path("build-win32") / "original" / preferred_name,
        fs::path("build-linux-x86") / "original" / "Release" / preferred_name,
        fs::path("build-linux-x86") / "original" / preferred_name,
        fs::path("build-linux32") / "original" / "Release" / preferred_name,
        fs::path("build-linux32") / "original" / preferred_name,
        fs::path("build") / "Release" / preferred_name,
    };
    for (const auto& root : roots) {
        for (const auto& relative : relative_candidates) {
            const fs::path candidate = root / relative;
            if (file_exists(candidate)) return path_string(candidate);
        }
    }
    return {};
}

struct WorkerClient::Impl {
    std::string description = "worker";
    bool open = false;
#ifdef _WIN32
    HANDLE process = nullptr;
    HANDLE write_handle = nullptr;
    HANDLE read_handle = nullptr;
    HANDLE err_handle = nullptr;
#else
    pid_t process_id = -1;
    int write_fd = -1;
    int read_fd = -1;
    int err_fd = -1;
#endif

    ~Impl() {
        try {
            close();
        } catch (...) {
        }
    }

    void close() {
        if (!open) return;
        try {
            uint8_t command = worker::kCommandClose;
            write_all(&command, 1);
            read_status();
        } catch (...) {
        }
        cleanup();
    }

    [[noreturn]] void fail(const std::string& message) const {
        throw std::runtime_error(message);
    }

    void read_status() {
        uint8_t status = 0;
        if (!read_exact_pipe(&status, sizeof(status))) {
            fail("worker closed stdout");
        }
        if (status == 0) return;
        uint32_t length = 0;
        if (!read_u32_pipe(length)) fail("worker closed stdout");
        std::string message(length, '\0');
        if (length > 0 && !read_exact_pipe(message.data(), length)) {
            fail("worker closed stdout");
        }
        const std::string err = read_stderr();
        if (!err.empty()) {
            message += " (worker stderr: " + err + ")";
        }
        fail("worker error: " + message);
    }

    void send_event(const std::vector<uint8_t>& data, int32_t delta_frames) {
        if (!open) fail("worker is not running");
        if (data.empty()) return;
        uint8_t command = worker::kCommandEvent;
        write_all(&command, 1);
        write_i32(delta_frames);
        write_u32(static_cast<uint32_t>(data.size()));
        write_all(data.data(), data.size());
        read_status();
    }

    void render(int frames, int16_t* pcm) {
        if (!open) fail("worker is not running");
        if (frames <= 0) return;
        uint8_t command = worker::kCommandRender;
        write_all(&command, 1);
        write_u32(static_cast<uint32_t>(frames));
        read_status();
        if (!read_exact_pipe(pcm, static_cast<size_t>(frames) * 2 * sizeof(int16_t))) {
            fail("worker closed stdout during render");
        }
    }

    void write_u32(uint32_t value) {
        const uint8_t bytes[4] = {
            static_cast<uint8_t>(value),
            static_cast<uint8_t>(value >> 8),
            static_cast<uint8_t>(value >> 16),
            static_cast<uint8_t>(value >> 24),
        };
        write_all(bytes, sizeof(bytes));
    }

    void write_i32(int32_t value) {
        write_u32(static_cast<uint32_t>(value));
    }

    void write_all(const void* data, size_t size) {
        const auto* cursor = static_cast<const uint8_t*>(data);
        while (size > 0) {
#ifdef _WIN32
            DWORD wrote = 0;
            if (!WriteFile(write_handle, cursor, static_cast<DWORD>(size),
                           &wrote, nullptr) || wrote == 0) {
                fail("worker closed stdin");
            }
#else
            const ssize_t wrote = ::write(write_fd, cursor, size);
            if (wrote < 0 && errno == EINTR) continue;
            if (wrote <= 0) fail("worker closed stdin");
#endif
            cursor += wrote;
            size -= static_cast<size_t>(wrote);
        }
    }

    bool read_exact_pipe(void* data, size_t size) {
        auto* cursor = static_cast<uint8_t*>(data);
        while (size > 0) {
#ifdef _WIN32
            DWORD got = 0;
            if (!ReadFile(read_handle, cursor, static_cast<DWORD>(size),
                          &got, nullptr) || got == 0) {
                return false;
            }
#else
            const ssize_t got = ::read(read_fd, cursor, size);
            if (got < 0 && errno == EINTR) continue;
            if (got <= 0) return false;
#endif
            cursor += got;
            size -= static_cast<size_t>(got);
        }
        return true;
    }

    bool read_u32_pipe(uint32_t& value) {
        uint8_t bytes[4]{};
        if (!read_exact_pipe(bytes, sizeof(bytes))) return false;
        value = static_cast<uint32_t>(bytes[0]) |
                (static_cast<uint32_t>(bytes[1]) << 8) |
                (static_cast<uint32_t>(bytes[2]) << 16) |
                (static_cast<uint32_t>(bytes[3]) << 24);
        return true;
    }

    std::string read_stderr() {
        std::string out;
#ifdef _WIN32
        if (err_handle == nullptr) return out;
        char buffer[512];
        for (;;) {
            DWORD got = 0;
            if (!ReadFile(err_handle, buffer, sizeof(buffer), &got, nullptr) ||
                got == 0) {
                break;
            }
            out.append(buffer, got);
            if (out.size() >= 8192) break;
        }
#else
        if (err_fd < 0) return out;
        char buffer[512];
        for (;;) {
            const ssize_t got = ::read(err_fd, buffer, sizeof(buffer));
            if (got < 0 && errno == EINTR) continue;
            if (got <= 0) break;
            out.append(buffer, static_cast<size_t>(got));
            if (out.size() >= 8192) break;
        }
#endif
        while (!out.empty() &&
               (out.back() == '\n' || out.back() == '\r' || out.back() == ' ')) {
            out.pop_back();
        }
        return out;
    }

    void cleanup() {
#ifdef _WIN32
        auto close_handle = [](HANDLE& handle) {
            if (handle != nullptr && handle != INVALID_HANDLE_VALUE) CloseHandle(handle);
            handle = nullptr;
        };
        close_handle(write_handle);
        close_handle(read_handle);
        close_handle(err_handle);
        if (process != nullptr) {
            WaitForSingleObject(process, 2000);
            CloseHandle(process);
            process = nullptr;
        }
#else
        if (write_fd >= 0) { ::close(write_fd); write_fd = -1; }
        if (read_fd >= 0) { ::close(read_fd); read_fd = -1; }
        if (err_fd >= 0) { ::close(err_fd); err_fd = -1; }
        if (process_id > 0) {
            int status = 0;
            ::waitpid(process_id, &status, 0);
            process_id = -1;
        }
#endif
        open = false;
    }
};

namespace {
void launch_worker(WorkerClient::Impl& impl, const std::string& worker_path,
                   const std::vector<WorkerArg>& args) {
#ifdef _WIN32
    SECURITY_ATTRIBUTES security{sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
    HANDLE child_in_read = nullptr;
    HANDLE parent_in_write = nullptr;
    HANDLE child_out_write = nullptr;
    HANDLE parent_out_read = nullptr;
    HANDLE child_err_write = nullptr;
    HANDLE parent_err_read = nullptr;
    auto close_local = [&]() {
        if (child_in_read) CloseHandle(child_in_read);
        if (parent_in_write) CloseHandle(parent_in_write);
        if (child_out_write) CloseHandle(child_out_write);
        if (parent_out_read) CloseHandle(parent_out_read);
        if (child_err_write) CloseHandle(child_err_write);
        if (parent_err_read) CloseHandle(parent_err_read);
    };
    if (!CreatePipe(&child_in_read, &parent_in_write, &security, 0) ||
        !CreatePipe(&parent_out_read, &child_out_write, &security, 0) ||
        !CreatePipe(&parent_err_read, &child_err_write, &security, 0)) {
        close_local();
        throw std::runtime_error("cannot create worker pipes");
    }
    SetHandleInformation(parent_in_write, HANDLE_FLAG_INHERIT, 0);
    SetHandleInformation(parent_out_read, HANDLE_FLAG_INHERIT, 0);
    SetHandleInformation(parent_err_read, HANDLE_FLAG_INHERIT, 0);
    const std::wstring worker_wide = widen(worker_path);
    std::wstring command_line = quote_arg(worker_wide);
    for (const auto& arg : args) {
        command_line += L" ";
        command_line += quote_arg(widen(arg.value));
    }
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_USESTDHANDLES;
    startup.hStdInput = child_in_read;
    startup.hStdOutput = child_out_write;
    startup.hStdError = child_err_write;
    PROCESS_INFORMATION process{};
    const BOOL ok = CreateProcessW(worker_wide.c_str(), command_line.data(),
                                   nullptr, nullptr, TRUE, CREATE_NO_WINDOW,
                                   nullptr, nullptr, &startup, &process);
    CloseHandle(child_in_read);
    CloseHandle(child_out_write);
    CloseHandle(child_err_write);
    if (!ok) {
        if (parent_in_write) CloseHandle(parent_in_write);
        if (parent_out_read) CloseHandle(parent_out_read);
        if (parent_err_read) CloseHandle(parent_err_read);
        throw std::runtime_error("cannot launch worker executable: " + worker_path);
    }
    CloseHandle(process.hThread);
    impl.process = process.hProcess;
    impl.write_handle = parent_in_write;
    impl.read_handle = parent_out_read;
    impl.err_handle = parent_err_read;
    impl.open = true;
#else
    std::vector<std::string> argv;
    argv.push_back(worker_path);
    for (const auto& arg : args) {
        argv.push_back(arg.value);
    }
    int in_pipe[2] = {-1, -1};
    int out_pipe[2] = {-1, -1};
    int err_pipe[2] = {-1, -1};
    if (::pipe(in_pipe) != 0 || ::pipe(out_pipe) != 0 || ::pipe(err_pipe) != 0) {
        if (in_pipe[0] >= 0) { ::close(in_pipe[0]); ::close(in_pipe[1]); }
        if (out_pipe[0] >= 0) { ::close(out_pipe[0]); ::close(out_pipe[1]); }
        if (err_pipe[0] >= 0) { ::close(err_pipe[0]); ::close(err_pipe[1]); }
        throw std::runtime_error("cannot create worker pipes");
    }
    const pid_t pid = ::fork();
    if (pid < 0) {
        ::close(in_pipe[0]); ::close(in_pipe[1]);
        ::close(out_pipe[0]); ::close(out_pipe[1]);
        ::close(err_pipe[0]); ::close(err_pipe[1]);
        throw std::runtime_error("cannot fork worker process");
    }
    if (pid == 0) {
        ::dup2(in_pipe[0], STDIN_FILENO);
        ::dup2(out_pipe[1], STDOUT_FILENO);
        ::dup2(err_pipe[1], STDERR_FILENO);
        ::close(in_pipe[0]); ::close(in_pipe[1]);
        ::close(out_pipe[0]); ::close(out_pipe[1]);
        ::close(err_pipe[0]); ::close(err_pipe[1]);
        std::vector<char*> cargv;
        cargv.reserve(argv.size() + 1);
        for (auto& item : argv) cargv.push_back(const_cast<char*>(item.c_str()));
        cargv.push_back(nullptr);
        ::execvp(cargv[0], cargv.data());
        _exit(127);
    }
    ::close(in_pipe[0]);
    ::close(out_pipe[1]);
    ::close(err_pipe[1]);
    impl.process_id = pid;
    impl.write_fd = in_pipe[1];
    impl.read_fd = out_pipe[0];
    impl.err_fd = err_pipe[0];
    impl.open = true;
#endif
}
}  // namespace

WorkerClient::WorkerClient(const std::string& worker_name,
                           const std::vector<WorkerArg>& args)
    : impl_(std::make_unique<Impl>()) {
    const std::string worker = find_worker(worker_name);
    if (worker.empty()) {
        throw std::runtime_error(
            "32-bit worker helper not found; set SYXG50_WORKER or place "
            + worker_name + " beside the player");
    }
    launch_worker(*impl_, worker, args);
    impl_->read_status();
}

WorkerClient::~WorkerClient() = default;

void WorkerClient::send_event(const std::vector<uint8_t>& data,
                              int32_t delta_frames) {
    impl_->send_event(data, delta_frames);
}

void WorkerClient::render(int frames, int16_t* pcm) {
    impl_->render(frames, pcm);
}

void WorkerClient::close() {
    impl_->close();
}

const std::string& WorkerClient::description() const {
    return impl_->description;
}

}  // namespace sxg
