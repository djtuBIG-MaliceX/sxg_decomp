#include "sxg_win_compat.hpp"

#ifndef _WIN32

#include <algorithm>
#include <cerrno>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <dirent.h>
#include <fcntl.h>
#include <filesystem>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

struct ModuleInfo {
    uint8_t* base = nullptr;
    size_t size = 0;
    std::string path;
    std::unordered_map<std::string, uint32_t> exports;
    HMODULE handle = nullptr;
};

std::unordered_map<uint8_t*, ModuleInfo>& modules() {
    static std::unordered_map<uint8_t*, ModuleInfo> value;
    return value;
}
std::vector<std::pair<void*, size_t>>& pe_allocations() {
    static std::vector<std::pair<void*, size_t>> value;
    return value;
}
DWORD g_last_error = 0;
uintptr_t g_tls[64] = {};
bool g_tls_used[64] = {};
char g_command_line[] = "sxg_vst_worker";
char g_env_block[] = "\0\0";
uint16_t g_env_block_w[] = {0, 0};

std::string unix_path(std::string path) {
    std::replace(path.begin(), path.end(), '\\', '/');
    return path;
}

std::string lower_ascii(std::string text) {
    for (char& ch : text) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return text;
}

std::string resolve_local_file(const std::string& raw_path) {
    const std::string path = unix_path(raw_path);
    if (::access(path.c_str(), R_OK) == 0) return path;
    const auto slash = path.find_last_of('/');
    const std::string base = slash == std::string::npos ? path : path.substr(slash + 1);
    if (base.empty()) return path;
    std::vector<std::string> roots;
    if (const char* env = std::getenv("SYXG50_DATA_DIR")) {
        if (*env) roots.push_back(env);
    }
    roots.push_back(".");
    for (const auto& entry : modules()) {
        const auto dir = std::filesystem::path(entry.second.path).parent_path().string();
        if (!dir.empty()) roots.push_back(dir);
    }
    const std::string needle = lower_ascii(base);
    for (const auto& root : roots) {
        std::string candidate = root + "/" + base;
        if (::access(candidate.c_str(), R_OK) == 0) return candidate;
        DIR* directory = ::opendir(root.c_str());
        if (directory == nullptr) continue;
        while (dirent* item = ::readdir(directory)) {
            if (lower_ascii(item->d_name) == needle) {
                candidate = root + "/" + item->d_name;
                ::closedir(directory);
                return candidate;
            }
        }
        ::closedir(directory);
    }
    return path;
}

bool read_full(const char* path, std::vector<uint8_t>& out) {
    FILE* file = std::fopen(path, "rb");
    if (file == nullptr) return false;
    std::fseek(file, 0, SEEK_END);
    const long length = std::ftell(file);
    std::fseek(file, 0, SEEK_SET);
    if (length <= 0) {
        std::fclose(file);
        return false;
    }
    out.resize(static_cast<size_t>(length));
    const bool ok = std::fread(out.data(), 1, out.size(), file) == out.size();
    std::fclose(file);
    return ok;
}

struct IMAGE_EXPORT_DIRECTORY {
    uint32_t Characteristics;
    uint32_t TimeDateStamp;
    uint16_t MajorVersion;
    uint16_t MinorVersion;
    uint32_t Name;
    uint32_t Base;
    uint32_t NumberOfFunctions;
    uint32_t NumberOfNames;
    uint32_t AddressOfFunctions;
    uint32_t AddressOfNames;
    uint32_t AddressOfNameOrdinals;
};

HANDLE handle_from_fd(int fd) {
    return fd < 0 ? reinterpret_cast<HANDLE>(-1) : reinterpret_cast<HANDLE>(
        static_cast<intptr_t>(fd + 1));
}

bool fd_from_handle(HANDLE handle, int& fd) {
    const intptr_t value = reinterpret_cast<intptr_t>(handle);
    if (value == -10) { fd = STDIN_FILENO; return true; }
    if (value == -11) { fd = STDOUT_FILENO; return true; }
    if (value == -12) { fd = STDERR_FILENO; return true; }
    if (value <= 0) return false;
    fd = static_cast<int>(value - 1);
    return true;
}

std::string read_ini_value(const char* app, const char* key, const char* file) {
    if (file == nullptr) return {};
    const std::string resolved = resolve_local_file(file);
    FILE* f = std::fopen(resolved.c_str(), "rb");
    if (f == nullptr) return {};
    std::string section;
    std::string result;
    char line[4096];
    while (std::fgets(line, sizeof(line), f) != nullptr) {
        std::string text(line);
        while (!text.empty() && (text.back() == '\n' || text.back() == '\r' ||
                                 text.back() == ' ' || text.back() == '\t')) {
            text.pop_back();
        }
        if (text.empty() || text[0] == ';' || text[0] == '#') continue;
        if (text.front() == '[') {
            const auto close = text.find(']');
            if (close != std::string::npos) {
                section = text.substr(1, close - 1);
            }
            continue;
        }
        if (app != nullptr && section != app) continue;
        const auto eq = text.find('=');
        if (eq == std::string::npos) continue;
        std::string k = text.substr(0, eq);
        while (!k.empty() && (k.back() == ' ' || k.back() == '\t')) k.pop_back();
        if (key != nullptr && k != key) continue;
        result = text.substr(eq + 1);
        const auto first = result.find_first_not_of(" \t");
        result = first == std::string::npos ? std::string() : result.substr(first);
        break;
    }
    std::fclose(f);
    return result;
}

// --- Win32 shim implementations -------------------------------------------
// The VST DLL is a 32-bit PE image. Its imports are ordinary Win32 stdcall
// entry points; these shims provide the subset used by the headless VST path.

#define SHIM_API(name) extern "C" uintptr_t SXG_STDCALL name

SHIM_API(shim_GetProcAddress)(HMODULE module_handle, const char* name) {
    return reinterpret_cast<uintptr_t>(GetProcAddress(module_handle, name));
}
SHIM_API(shim_LoadLibraryA)(const char* name) {
    return reinterpret_cast<uintptr_t>(LoadLibraryA(name));
}
SHIM_API(shim_FreeLibrary)(HMODULE module) {
    return static_cast<uintptr_t>(FreeLibrary(module));
}
SHIM_API(shim_GetPrivateProfileStringA)(const char* app, const char* key,
                                         const char* def, char* out,
                                         uint32_t size, const char* file) {
    const std::string value = read_ini_value(app, key, file);
    const std::string result = value.empty() ? (def ? def : "") : value;
    if (out != nullptr && size > 0) {
        const size_t n = std::min<size_t>(result.size(), size - 1);
        std::memcpy(out, result.data(), n);
        out[n] = '\0';
        return static_cast<uintptr_t>(n);
    }
    return static_cast<uintptr_t>(result.size());
}
SHIM_API(shim_GetPrivateProfileIntA)(const char* app, const char* key,
                                      int def, const char* file) {
    const std::string value = read_ini_value(app, key, file);
    return value.empty() ? static_cast<uintptr_t>(def)
                         : static_cast<uintptr_t>(std::atoi(value.c_str()));
}
SHIM_API(shim_lstrlenA)(const char* text) {
    return text ? static_cast<uintptr_t>(std::strlen(text)) : 0;
}
SHIM_API(shim_lstrlenW)(const uint16_t* text) {
    if (text == nullptr) return 0;
    uintptr_t length = 0;
    while (text[length] != 0) ++length;
    return length;
}
SHIM_API(shim_lstrcpyA)(char* dst, const char* src) {
    if (dst && src) std::strcpy(dst, src);
    return reinterpret_cast<uintptr_t>(dst);
}
SHIM_API(shim_lstrcatA)(char* dst, const char* src) {
    if (dst && src) std::strcat(dst, src);
    return reinterpret_cast<uintptr_t>(dst);
}
SHIM_API(shim_GetVersion)() { return 0x0A000000u; }
SHIM_API(shim_GetVersionExA)(void* info) {
    if (info != nullptr) {
        std::memset(info, 0, 148);
        auto* dwords = static_cast<uint32_t*>(info);
        dwords[0] = 148;
        dwords[1] = 6;
        dwords[2] = 1;
        dwords[3] = 7601;
        dwords[4] = 2;
    }
    return 1;
}
SHIM_API(shim_IsDebuggerPresent)() { return 0; }
SHIM_API(shim_ExitProcess)(uint32_t code) { std::_Exit(static_cast<int>(code)); }
SHIM_API(shim_WideCharToMultiByte)(uint32_t, uint32_t, const uint16_t* wide,
                                    int wide_len, char* out, int out_len,
                                    void*, void*) {
    if (wide == nullptr) return 0;
    if (wide_len < 0) {
        int length = 0;
        while (wide[length] != 0) ++length;
        wide_len = length + 1;
    }
    if (out == nullptr || out_len <= 0) return static_cast<uintptr_t>(wide_len);
    const int n = std::min(wide_len, out_len);
    for (int i = 0; i < n; ++i) out[i] = static_cast<char>(wide[i] & 0xFF);
    return static_cast<uintptr_t>(n);
}
SHIM_API(shim_MultiByteToWideChar)(uint32_t, uint32_t, const char* text,
                                    int text_len, uint16_t* out, int out_len) {
    if (text == nullptr) return 0;
    if (text_len < 0) text_len = static_cast<int>(std::strlen(text)) + 1;
    if (out == nullptr || out_len <= 0) return static_cast<uintptr_t>(text_len);
    const int n = std::min(text_len, out_len);
    for (int i = 0; i < n; ++i) out[i] = static_cast<uint16_t>(static_cast<unsigned char>(text[i]));
    return static_cast<uintptr_t>(n);
}
SHIM_API(shim_CompareStringA)(uint32_t, uint32_t, const char* a, int alen,
                               const char* b, int blen) {
    if (a == nullptr || b == nullptr) return 0;
    if (alen < 0) alen = static_cast<int>(std::strlen(a));
    if (blen < 0) blen = static_cast<int>(std::strlen(b));
    const int n = std::min(alen, blen);
    const int cmp = std::memcmp(a, b, static_cast<size_t>(n));
    if (cmp != 0) return cmp < 0 ? 1 : 3;
    return alen == blen ? 2 : (alen < blen ? 1 : 3);
}
SHIM_API(shim_CompareStringW)(uint32_t, uint32_t, const uint16_t* a, int alen,
                               const uint16_t* b, int blen) {
    if (a == nullptr || b == nullptr) return 0;
    if (alen < 0) {
        alen = 0;
        while (a[alen] != 0) ++alen;
    }
    if (blen < 0) {
        blen = 0;
        while (b[blen] != 0) ++blen;
    }
    const int n = std::min(alen, blen);
    for (int i = 0; i < n; ++i) {
        if (a[i] != b[i]) return a[i] < b[i] ? 1 : 3;
    }
    return alen == blen ? 2 : (alen < blen ? 1 : 3);
}
SHIM_API(shim_GetStringTypeA)(uint32_t, uint32_t, const char* text, int len,
                               uint16_t* out) {
    if (text == nullptr || out == nullptr) return 0;
    if (len < 0) len = static_cast<int>(std::strlen(text));
    for (int i = 0; i < len; ++i) out[i] = 0;
    return 1;
}
SHIM_API(shim_GetStringTypeW)(uint32_t, const uint16_t* text, int len,
                               uint16_t* out) {
    if (text == nullptr || out == nullptr) return 0;
    if (len < 0) {
        len = 0;
        while (text[len] != 0) ++len;
    }
    for (int i = 0; i < len; ++i) out[i] = 0;
    return 1;
}
SHIM_API(shim_LCMapStringA)(uint32_t, uint32_t, const char* src, int srclen,
                             char* dst, int dstlen) {
    if (src == nullptr || dst == nullptr) return 0;
    if (srclen < 0) srclen = static_cast<int>(std::strlen(src)) + 1;
    const int n = std::min(srclen, dstlen);
    std::memcpy(dst, src, static_cast<size_t>(n));
    return static_cast<uintptr_t>(n);
}
SHIM_API(shim_LCMapStringW)(uint32_t, uint32_t, const uint16_t* src, int srclen,
                             uint16_t* dst, int dstlen) {
    if (src == nullptr || dst == nullptr) return 0;
    if (srclen < 0) {
        srclen = 0;
        while (src[srclen] != 0) ++srclen;
        ++srclen;
    }
    const int n = std::min(srclen, dstlen);
    std::memcpy(dst, src, static_cast<size_t>(n) * sizeof(uint16_t));
    return static_cast<uintptr_t>(n);
}
SHIM_API(shim_GetVolumeInformationA)(const char*, char* volume, uint32_t,
                                      uint32_t* serial, uint32_t* maxcomp,
                                      uint32_t* flags, char* fs, uint32_t fslen) {
    if (volume) std::strcpy(volume, "SYSTEM");
    if (serial) *serial = 0x12345678;
    if (maxcomp) *maxcomp = 255;
    if (flags) *flags = 0;
    if (fs && fslen) std::strncpy(fs, "NTFS", fslen - 1);
    return 1;
}
SHIM_API(shim_FlushFileBuffers)(HANDLE) { return 1; }
SHIM_API(shim_SetStdHandle)(uint32_t, HANDLE) { return 1; }
SHIM_API(shim_WriteFile)(HANDLE handle, const void* data, uint32_t size,
                          uint32_t* written, void*) {
    int fd = -1;
    if (!fd_from_handle(handle, fd)) return 0;
    const ssize_t n = ::write(fd, data, size);
    if (n < 0) { g_last_error = static_cast<DWORD>(errno); return 0; }
    if (written) *written = static_cast<uint32_t>(n);
    return 1;
}
SHIM_API(shim_SetEnvironmentVariableA)(const char*, const char*) { return 1; }
SHIM_API(shim_IsBadCodePtr)(const void*) { return 0; }
SHIM_API(shim_IsBadReadPtr)(const void*, uint32_t) { return 0; }
SHIM_API(shim_IsBadWritePtr)(const void*, uint32_t) { return 0; }
SHIM_API(shim_SetUnhandledExceptionFilter)(void*) { return 0; }
SHIM_API(shim_SetFilePointer)(HANDLE handle, int32_t distance, int32_t* high,
                               uint32_t method) {
    int fd = -1;
    if (!fd_from_handle(handle, fd)) return 0xFFFFFFFFu;
    int whence = SEEK_SET;
    if (method == 1) whence = SEEK_CUR;
    else if (method == 2) whence = SEEK_END;
    const off_t pos = ::lseek(fd, distance, whence);
    if (pos < 0) return 0xFFFFFFFFu;
    if (high) *high = 0;
    return static_cast<uintptr_t>(pos);
}
SHIM_API(shim_CreateFileA)(const char* path, uint32_t access, uint32_t share,
                            void*, uint32_t disposition, uint32_t, HANDLE) {
    (void)access; (void)share;
    const std::string name = resolve_local_file(path ? path : "");
    int flags = O_RDWR;
    if (disposition == 2) flags |= O_CREAT | O_TRUNC;
    else if (disposition == 1) flags |= O_CREAT | O_TRUNC;
    else if (disposition == 4) flags |= O_CREAT;
    const int fd = ::open(name.c_str(), flags, 0666);
    if (fd < 0) {
        g_last_error = static_cast<DWORD>(errno);
        return static_cast<uintptr_t>(-1);
    }
    return reinterpret_cast<uintptr_t>(handle_from_fd(fd));
}
SHIM_API(shim_GetFileSize)(HANDLE handle, uint32_t* high) {
    int fd = -1;
    if (!fd_from_handle(handle, fd)) return 0xFFFFFFFFu;
    const off_t position = ::lseek(fd, 0, SEEK_CUR);
    const off_t length = ::lseek(fd, 0, SEEK_END);
    if (position >= 0) ::lseek(fd, position, SEEK_SET);
    if (length < 0) return 0xFFFFFFFFu;
    if (high) *high = 0;
    return static_cast<uintptr_t>(length);
}
SHIM_API(shim_ReadFile)(HANDLE handle, void* data, uint32_t size,
                         uint32_t* got, void*) {
    int fd = -1;
    if (!fd_from_handle(handle, fd)) return 0;
    const ssize_t n = ::read(fd, data, size);
    if (n < 0) { g_last_error = static_cast<DWORD>(errno); return 0; }
    if (got) *got = static_cast<uint32_t>(n);
    return 1;
}
SHIM_API(shim_CloseHandle)(HANDLE handle) {
    int fd = -1;
    if (fd_from_handle(handle, fd)) ::close(fd);
    return 1;
}
SHIM_API(shim_DisableThreadLibraryCalls)(HMODULE) { return 1; }
SHIM_API(shim_GetStartupInfoA)(void* info) {
    if (info) std::memset(info, 0, sizeof(void*) * 17);
    return 0;
}
SHIM_API(shim_GetFileType)(HANDLE) { return 1; }
SHIM_API(shim_GetStdHandle)(uint32_t which) {
    if (which == 0xFFFFFFF6u) return static_cast<uintptr_t>(-10);
    if (which == 0xFFFFFFF5u) return static_cast<uintptr_t>(-11);
    if (which == 0xFFFFFFF4u) return static_cast<uintptr_t>(-12);
    return static_cast<uintptr_t>(-1);
}
SHIM_API(shim_SetHandleCount)(uint32_t count) { return count; }
SHIM_API(shim_HeapAlloc)(void*, uint32_t flags, uint32_t size) {
    void* p = flags & 8 ? std::calloc(1, std::max<uint32_t>(size, 1))
                        : std::malloc(std::max<uint32_t>(size, 1));
    return reinterpret_cast<uintptr_t>(p);
}
SHIM_API(shim_HeapFree)(void*, uint32_t, void* p) { std::free(p); return 1; }
SHIM_API(shim_HeapReAlloc)(void*, uint32_t, void* p, uint32_t size) {
    return reinterpret_cast<uintptr_t>(std::realloc(p, std::max<uint32_t>(size, 1)));
}
SHIM_API(shim_HeapCreate)(uint32_t, uint32_t, uint32_t) { return 1; }
SHIM_API(shim_HeapDestroy)(void*) { return 1; }
SHIM_API(shim_GetTimeZoneInformation)(void* info) {
    if (info) std::memset(info, 0, 172);
    return 0;
}
SHIM_API(shim_GetSystemTime)(void* time_ptr) {
    if (time_ptr) std::memset(time_ptr, 0, 16);
    return 0;
}
SHIM_API(shim_GetLocalTime)(void* time_ptr) {
    if (time_ptr) std::memset(time_ptr, 0, 16);
    return 0;
}
SHIM_API(shim_GetCommandLineA)() { return reinterpret_cast<uintptr_t>(g_command_line); }
SHIM_API(shim_GetModuleFileNameA)(HMODULE module_handle, char* out, uint32_t size) {
    if (out == nullptr || size == 0) return 0;
    std::string path = "/proc/self/exe";
    if (module_handle != nullptr) {
        auto it = modules().find(static_cast<uint8_t*>(module_handle));
        if (it != modules().end()) path = it->second.path;
    }
    const size_t n = std::min(path.size(), static_cast<size_t>(size - 1));
    std::memcpy(out, path.data(), n);
    out[n] = '\0';
    return static_cast<uintptr_t>(n);
}
SHIM_API(shim_GetModuleHandleA)(const char* name) {
    if (name == nullptr) return 0;
    for (const auto& entry : modules()) {
        if (entry.second.path.find(name) != std::string::npos) {
            return reinterpret_cast<uintptr_t>(entry.first);
        }
    }
    return 1;  // non-null pseudo-handle for system modules
}
SHIM_API(shim_GetEnvironmentStringsW)() { return reinterpret_cast<uintptr_t>(g_env_block_w); }
SHIM_API(shim_GetEnvironmentStrings)() { return reinterpret_cast<uintptr_t>(g_env_block); }
SHIM_API(shim_FreeEnvironmentStringsW)(void*) { return 1; }
SHIM_API(shim_FreeEnvironmentStringsA)(void*) { return 1; }
SHIM_API(shim_GetEnvironmentVariableA)(const char* name, char* out, uint32_t size) {
    const char* value = name ? std::getenv(name) : nullptr;
    if (value == nullptr) return 0;
    if (out && size) {
        std::strncpy(out, value, size - 1);
        out[size - 1] = '\0';
    }
    return static_cast<uintptr_t>(std::strlen(value));
}
SHIM_API(shim_TlsAlloc)() {
    for (uint32_t i = 0; i < 64; ++i) {
        if (!g_tls_used[i]) { g_tls_used[i] = true; g_tls[i] = 0; return i; }
    }
    return 0xFFFFFFFFu;
}
SHIM_API(shim_TlsFree)(uint32_t index) {
    if (index < 64) g_tls_used[index] = false;
    return 1;
}
SHIM_API(shim_TlsGetValue)(uint32_t index) {
    return index < 64 ? g_tls[index] : 0;
}
SHIM_API(shim_TlsSetValue)(uint32_t index, uintptr_t value) {
    if (index < 64) g_tls[index] = value;
    return 1;
}
SHIM_API(shim_SetLastError)(uint32_t value) { g_last_error = value; return 0; }
SHIM_API(shim_GetLastError)() { return g_last_error; }
SHIM_API(shim_GetCurrentProcess)() { return static_cast<uintptr_t>(-1); }
SHIM_API(shim_GetCurrentThreadId)() { return 1; }
SHIM_API(shim_GetCPInfo)(uint32_t, void* info) {
    if (info) std::memset(info, 0, 20);
    return 1;
}
SHIM_API(shim_GetACP)() { return 1252; }
SHIM_API(shim_GetOEMCP)() { return 437; }
SHIM_API(shim_InitializeCriticalSection)(void*) { return 0; }
SHIM_API(shim_DeleteCriticalSection)(void*) { return 0; }
SHIM_API(shim_EnterCriticalSection)(void*) { return 0; }
SHIM_API(shim_LeaveCriticalSection)(void*) { return 0; }
SHIM_API(shim_RaiseException)(uint32_t, uint32_t, uint32_t, void*) {
    std::fprintf(stderr, "S-YXG50 VST raised a Windows exception\n");
    std::_Exit(98);
}
SHIM_API(shim_RtlUnwind)(void*, void*, void*, void*) { return 0; }
SHIM_API(shim_CreateProcessA)(const char*, char*, void*, void*, int, uint32_t,
                               void*, const char*, void*, void*) {
    return 0;
}
SHIM_API(shim_TerminateProcess)(HANDLE, uint32_t code) {
    std::_Exit(static_cast<int>(code));
}
SHIM_API(shim_RegOpenKeyExA)(void*, const char*, uint32_t, uint32_t, void*) { return 2; }
SHIM_API(shim_RegQueryValueExA)(void*, const char*, void*, void*, void*, void*) { return 2; }
SHIM_API(shim_RegCloseKey)(void*) { return 0; }
SHIM_API(shim_GetFileVersionInfoSizeA)(const char*, uint32_t* size) {
    if (size) *size = 0;
    return 0;
}
SHIM_API(shim_VerQueryValueA)(const void*, const char*, void**, uint32_t* len) {
    if (len) *len = 0;
    return 0;
}
SHIM_API(shim_GetFileVersionInfoA)(const char*, uint32_t, uint32_t, void*) {
    return 0;
}
SHIM_API(shim_timeGetTime)() {
    struct timespec ts {};
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return static_cast<uintptr_t>(ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}
SHIM_API(shim_LoadStringA)(void*, uint32_t, char* out, int max) {
    if (out && max > 0) out[0] = '\0';
    return 0;
}
extern "C" int wsprintfA(char* out, const char* fmt, ...) {
    if (out == nullptr || fmt == nullptr) return 0;
    va_list args;
    va_start(args, fmt);
    const int n = std::vsnprintf(out, 1024, fmt, args);
    va_end(args);
    return n < 0 ? 0 : n;
}
SHIM_API(shim_GetParent)(void*) { return 0; }
SHIM_API(shim_SendMessageA)(void*, uint32_t, uintptr_t, uintptr_t) { return 0; }
SHIM_API(shim_GetDlgItem)(void*, int) { return 0; }
SHIM_API(shim_SetWindowTextA)(void*, const char*) { return 1; }
SHIM_API(shim_UnregisterClassA)(const char*, void*) { return 1; }
SHIM_API(shim_LoadBitmapA)(void*, const char*) { return 0; }
SHIM_API(shim_RegisterClassA)(const void*) { return 1; }
SHIM_API(shim_CreateWindowExA)(uint32_t, const char*, const char*, uint32_t,
                                int, int, int, int, void*, void*, void*, void*) { return 0; }
SHIM_API(shim_BeginPaint)(void*, void* paint) { return 0; }
SHIM_API(shim_EndPaint)(void*, const void*) { return 1; }
SHIM_API(shim_DefWindowProcA)(void*, uint32_t, uintptr_t, uintptr_t) { return 0; }
SHIM_API(shim_ReleaseCapture)() { return 1; }
SHIM_API(shim_SetCapture)(void*) { return 0; }
SHIM_API(shim_GetDC)(void*) { return 0; }
SHIM_API(shim_ReleaseDC)(void*, void*) { return 1; }
SHIM_API(shim_ShowWindow)(void*, int) { return 1; }
SHIM_API(shim_GetDesktopWindow)() { return 0; }
SHIM_API(shim_CreateDialogParamA)(void*, const char*, void*, void*, void*) { return 0; }
SHIM_API(shim_GetWindowRect)(void*, void* rect) {
    if (rect) std::memset(rect, 0, 16);
    return 1;
}
SHIM_API(shim_DestroyWindow)(void*) { return 1; }
SHIM_API(shim_SetWindowLongA)(void*, int, long value) { return value; }
SHIM_API(shim_GetWindowLongA)(void*, int) { return 0; }
SHIM_API(shim_CheckDlgButton)(void*, int, uint32_t) { return 1; }
SHIM_API(shim_BitBlt)(void*, int, int, int, int, void*, int, int, uint32_t) { return 1; }
SHIM_API(shim_CreateCompatibleDC)(void*) { return 0; }
SHIM_API(shim_SelectObject)(void*, void*) { return 0; }
SHIM_API(shim_DeleteDC)(void*) { return 1; }
SHIM_API(shim_DeleteObject)(void*) { return 1; }
SHIM_API(shim_PropertySheetA)(void*) { return 0; }

struct ShimEntry {
    const char* dll;
    const char* name;
    void* fn;
};

template <typename T>
void* fn_ptr(T fn) {
    return reinterpret_cast<void*>(fn);
}

void* resolve_import(const char* dll, const char* name) {
    static const ShimEntry entries[] = {
        {"KERNEL32.dll", "GetProcAddress", fn_ptr(shim_GetProcAddress)},
        {"KERNEL32.dll", "LoadLibraryA", fn_ptr(shim_LoadLibraryA)},
        {"KERNEL32.dll", "GetPrivateProfileStringA", fn_ptr(shim_GetPrivateProfileStringA)},
        {"KERNEL32.dll", "lstrlenA", fn_ptr(shim_lstrlenA)},
        {"KERNEL32.dll", "IsDebuggerPresent", fn_ptr(shim_IsDebuggerPresent)},
        {"KERNEL32.dll", "GetVersion", fn_ptr(shim_GetVersion)},
        {"KERNEL32.dll", "ExitProcess", fn_ptr(shim_ExitProcess)},
        {"KERNEL32.dll", "WideCharToMultiByte", fn_ptr(shim_WideCharToMultiByte)},
        {"KERNEL32.dll", "lstrlenW", fn_ptr(shim_lstrlenW)},
        {"KERNEL32.dll", "GetVolumeInformationA", fn_ptr(shim_GetVolumeInformationA)},
        {"KERNEL32.dll", "FlushFileBuffers", fn_ptr(shim_FlushFileBuffers)},
        {"KERNEL32.dll", "SetStdHandle", fn_ptr(shim_SetStdHandle)},
        {"KERNEL32.dll", "FreeLibrary", fn_ptr(shim_FreeLibrary)},
        {"KERNEL32.dll", "WriteFile", fn_ptr(shim_WriteFile)},
        {"KERNEL32.dll", "SetEnvironmentVariableA", fn_ptr(shim_SetEnvironmentVariableA)},
        {"KERNEL32.dll", "CompareStringW", fn_ptr(shim_CompareStringW)},
        {"KERNEL32.dll", "CompareStringA", fn_ptr(shim_CompareStringA)},
        {"KERNEL32.dll", "GetStringTypeW", fn_ptr(shim_GetStringTypeW)},
        {"KERNEL32.dll", "GetStringTypeA", fn_ptr(shim_GetStringTypeA)},
        {"KERNEL32.dll", "LCMapStringW", fn_ptr(shim_LCMapStringW)},
        {"KERNEL32.dll", "LCMapStringA", fn_ptr(shim_LCMapStringA)},
        {"KERNEL32.dll", "MultiByteToWideChar", fn_ptr(shim_MultiByteToWideChar)},
        {"KERNEL32.dll", "IsBadCodePtr", fn_ptr(shim_IsBadCodePtr)},
        {"KERNEL32.dll", "IsBadReadPtr", fn_ptr(shim_IsBadReadPtr)},
        {"KERNEL32.dll", "SetUnhandledExceptionFilter", fn_ptr(shim_SetUnhandledExceptionFilter)},
        {"KERNEL32.dll", "SetFilePointer", fn_ptr(shim_SetFilePointer)},
        {"KERNEL32.dll", "InterlockedIncrement", reinterpret_cast<void*>(&InterlockedIncrement)},
        {"KERNEL32.dll", "InterlockedDecrement", reinterpret_cast<void*>(&InterlockedDecrement)},
        {"KERNEL32.dll", "GetEnvironmentStringsW", fn_ptr(shim_GetEnvironmentStringsW)},
        {"KERNEL32.dll", "GetEnvironmentStrings", fn_ptr(shim_GetEnvironmentStrings)},
        {"KERNEL32.dll", "GetModuleFileNameA", fn_ptr(shim_GetModuleFileNameA)},
        {"KERNEL32.dll", "lstrcpyA", fn_ptr(shim_lstrcpyA)},
        {"KERNEL32.dll", "lstrcatA", fn_ptr(shim_lstrcatA)},
        {"KERNEL32.dll", "CreateProcessA", fn_ptr(shim_CreateProcessA)},
        {"KERNEL32.dll", "GetPrivateProfileIntA", fn_ptr(shim_GetPrivateProfileIntA)},
        {"KERNEL32.dll", "CreateFileA", fn_ptr(shim_CreateFileA)},
        {"KERNEL32.dll", "GetFileSize", fn_ptr(shim_GetFileSize)},
        {"KERNEL32.dll", "ReadFile", fn_ptr(shim_ReadFile)},
        {"KERNEL32.dll", "CloseHandle", fn_ptr(shim_CloseHandle)},
        {"KERNEL32.dll", "FreeEnvironmentStringsW", fn_ptr(shim_FreeEnvironmentStringsW)},
        {"KERNEL32.dll", "FreeEnvironmentStringsA", fn_ptr(shim_FreeEnvironmentStringsA)},
        {"KERNEL32.dll", "DisableThreadLibraryCalls", fn_ptr(shim_DisableThreadLibraryCalls)},
        {"KERNEL32.dll", "GetStartupInfoA", fn_ptr(shim_GetStartupInfoA)},
        {"KERNEL32.dll", "GetFileType", fn_ptr(shim_GetFileType)},
        {"KERNEL32.dll", "GetStdHandle", fn_ptr(shim_GetStdHandle)},
        {"KERNEL32.dll", "SetHandleCount", fn_ptr(shim_SetHandleCount)},
        {"KERNEL32.dll", "RtlUnwind", fn_ptr(shim_RtlUnwind)},
        {"KERNEL32.dll", "HeapAlloc", fn_ptr(shim_HeapAlloc)},
        {"KERNEL32.dll", "HeapFree", fn_ptr(shim_HeapFree)},
        {"KERNEL32.dll", "GetTimeZoneInformation", fn_ptr(shim_GetTimeZoneInformation)},
        {"KERNEL32.dll", "GetSystemTime", fn_ptr(shim_GetSystemTime)},
        {"KERNEL32.dll", "GetLocalTime", fn_ptr(shim_GetLocalTime)},
        {"KERNEL32.dll", "GetCommandLineA", fn_ptr(shim_GetCommandLineA)},
        {"KERNEL32.dll", "GetModuleHandleA", fn_ptr(shim_GetModuleHandleA)},
        {"KERNEL32.dll", "RaiseException", fn_ptr(shim_RaiseException)},
        {"KERNEL32.dll", "GetCurrentThreadId", fn_ptr(shim_GetCurrentThreadId)},
        {"KERNEL32.dll", "TlsSetValue", fn_ptr(shim_TlsSetValue)},
        {"KERNEL32.dll", "TlsAlloc", fn_ptr(shim_TlsAlloc)},
        {"KERNEL32.dll", "TlsFree", fn_ptr(shim_TlsFree)},
        {"KERNEL32.dll", "SetLastError", fn_ptr(shim_SetLastError)},
        {"KERNEL32.dll", "TlsGetValue", fn_ptr(shim_TlsGetValue)},
        {"KERNEL32.dll", "GetLastError", fn_ptr(shim_GetLastError)},
        {"KERNEL32.dll", "GetEnvironmentVariableA", fn_ptr(shim_GetEnvironmentVariableA)},
        {"KERNEL32.dll", "GetVersionExA", fn_ptr(shim_GetVersionExA)},
        {"KERNEL32.dll", "HeapDestroy", fn_ptr(shim_HeapDestroy)},
        {"KERNEL32.dll", "HeapCreate", fn_ptr(shim_HeapCreate)},
        {"KERNEL32.dll", "VirtualFree", reinterpret_cast<void*>(&VirtualFree)},
        {"KERNEL32.dll", "VirtualAlloc", reinterpret_cast<void*>(&VirtualAlloc)},
        {"KERNEL32.dll", "HeapReAlloc", fn_ptr(shim_HeapReAlloc)},
        {"KERNEL32.dll", "IsBadWritePtr", fn_ptr(shim_IsBadWritePtr)},
        {"KERNEL32.dll", "InitializeCriticalSection", fn_ptr(shim_InitializeCriticalSection)},
        {"KERNEL32.dll", "DeleteCriticalSection", fn_ptr(shim_DeleteCriticalSection)},
        {"KERNEL32.dll", "EnterCriticalSection", fn_ptr(shim_EnterCriticalSection)},
        {"KERNEL32.dll", "LeaveCriticalSection", fn_ptr(shim_LeaveCriticalSection)},
        {"KERNEL32.dll", "GetCPInfo", fn_ptr(shim_GetCPInfo)},
        {"KERNEL32.dll", "GetACP", fn_ptr(shim_GetACP)},
        {"KERNEL32.dll", "GetOEMCP", fn_ptr(shim_GetOEMCP)},
        {"KERNEL32.dll", "TerminateProcess", fn_ptr(shim_TerminateProcess)},
        {"KERNEL32.dll", "GetCurrentProcess", fn_ptr(shim_GetCurrentProcess)},
        {"USER32.dll", "GetParent", fn_ptr(shim_GetParent)},
        {"USER32.dll", "SendMessageA", fn_ptr(shim_SendMessageA)},
        {"USER32.dll", "GetDlgItem", fn_ptr(shim_GetDlgItem)},
        {"USER32.dll", "SetWindowTextA", fn_ptr(shim_SetWindowTextA)},
        {"USER32.dll", "wsprintfA", reinterpret_cast<void*>(&wsprintfA)},
        {"USER32.dll", "UnregisterClassA", fn_ptr(shim_UnregisterClassA)},
        {"USER32.dll", "LoadBitmapA", fn_ptr(shim_LoadBitmapA)},
        {"USER32.dll", "RegisterClassA", fn_ptr(shim_RegisterClassA)},
        {"USER32.dll", "CreateWindowExA", fn_ptr(shim_CreateWindowExA)},
        {"USER32.dll", "BeginPaint", fn_ptr(shim_BeginPaint)},
        {"USER32.dll", "EndPaint", fn_ptr(shim_EndPaint)},
        {"USER32.dll", "DefWindowProcA", fn_ptr(shim_DefWindowProcA)},
        {"USER32.dll", "ReleaseCapture", fn_ptr(shim_ReleaseCapture)},
        {"USER32.dll", "SetCapture", fn_ptr(shim_SetCapture)},
        {"USER32.dll", "GetDC", fn_ptr(shim_GetDC)},
        {"USER32.dll", "ReleaseDC", fn_ptr(shim_ReleaseDC)},
        {"USER32.dll", "ShowWindow", fn_ptr(shim_ShowWindow)},
        {"USER32.dll", "GetDesktopWindow", fn_ptr(shim_GetDesktopWindow)},
        {"USER32.dll", "CreateDialogParamA", fn_ptr(shim_CreateDialogParamA)},
        {"USER32.dll", "GetWindowRect", fn_ptr(shim_GetWindowRect)},
        {"USER32.dll", "DestroyWindow", fn_ptr(shim_DestroyWindow)},
        {"USER32.dll", "SetWindowLongA", fn_ptr(shim_SetWindowLongA)},
        {"USER32.dll", "GetWindowLongA", fn_ptr(shim_GetWindowLongA)},
        {"USER32.dll", "LoadStringA", fn_ptr(shim_LoadStringA)},
        {"USER32.dll", "CheckDlgButton", fn_ptr(shim_CheckDlgButton)},
        {"GDI32.dll", "BitBlt", fn_ptr(shim_BitBlt)},
        {"GDI32.dll", "CreateCompatibleDC", fn_ptr(shim_CreateCompatibleDC)},
        {"GDI32.dll", "SelectObject", fn_ptr(shim_SelectObject)},
        {"GDI32.dll", "DeleteDC", fn_ptr(shim_DeleteDC)},
        {"GDI32.dll", "DeleteObject", fn_ptr(shim_DeleteObject)},
        {"ADVAPI32.dll", "RegOpenKeyExA", fn_ptr(shim_RegOpenKeyExA)},
        {"ADVAPI32.dll", "RegQueryValueExA", fn_ptr(shim_RegQueryValueExA)},
        {"ADVAPI32.dll", "RegCloseKey", fn_ptr(shim_RegCloseKey)},
        {"WINMM.dll", "timeGetTime", fn_ptr(shim_timeGetTime)},
        {"COMCTL32.dll", "PropertySheetA", fn_ptr(shim_PropertySheetA)},
        {"VERSION.dll", "GetFileVersionInfoSizeA", fn_ptr(shim_GetFileVersionInfoSizeA)},
        {"VERSION.dll", "VerQueryValueA", fn_ptr(shim_VerQueryValueA)},
        {"VERSION.dll", "GetFileVersionInfoA", fn_ptr(shim_GetFileVersionInfoA)},
    };
    for (const auto& entry : entries) {
        if (std::strcmp(entry.name, name) == 0 &&
            (dll == nullptr || std::strcmp(entry.dll, dll) == 0)) {
            return entry.fn;
        }
    }
    return nullptr;
}

HMODULE load_pe_library(const char* path, std::string* error) {
    if (path == nullptr) return nullptr;
    install_fs_teb();
    install_alignment_compat();
    std::vector<uint8_t> file;
    if (!read_full(path, file)) {
        if (error) *error = std::string("cannot read ") + path;
        return nullptr;
    }
    if (file.size() < sizeof(IMAGE_DOS_HEADER)) {
        if (error) *error = "PE image too small";
        return nullptr;
    }
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(file.data());
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) {
        if (error) *error = "not an MZ image";
        return nullptr;
    }
    const size_t pe_offset = static_cast<size_t>(dos->e_lfanew);
    if (pe_offset + sizeof(IMAGE_NT_HEADERS32) > file.size()) {
        if (error) *error = "truncated PE headers";
        return nullptr;
    }
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(file.data() + pe_offset);
    if (nt->Signature != IMAGE_NT_SIGNATURE ||
        nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC) {
        if (error) *error = "not a 32-bit PE image";
        return nullptr;
    }
    const size_t image_size =
        (static_cast<size_t>(nt->OptionalHeader.SizeOfImage) + 0xFFFu) & ~size_t(0xFFFu);
    void* mapped = VirtualAlloc(
        reinterpret_cast<void*>(static_cast<uintptr_t>(nt->OptionalHeader.ImageBase)),
        image_size, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE);
    if (mapped == nullptr) {
        mapped = VirtualAlloc(reinterpret_cast<void*>(static_cast<uintptr_t>(0x30000000u)),
                              image_size, MEM_RESERVE | MEM_COMMIT,
                              PAGE_EXECUTE_READWRITE);
    }
    if (mapped == nullptr) {
        mapped = VirtualAlloc(nullptr, image_size, MEM_RESERVE | MEM_COMMIT,
                              PAGE_EXECUTE_READWRITE);
    }
    if (mapped == nullptr) {
        if (error) *error = "cannot map PE image";
        return nullptr;
    }
    auto* base = static_cast<uint8_t*>(mapped);
    const uint32_t chosen_base = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(base));
    std::memset(base, 0, image_size);
    const size_t headers_size = std::min<size_t>(
        nt->OptionalHeader.SizeOfHeaders, file.size());
    std::memcpy(base, file.data(), headers_size);
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
        const auto& section = *reinterpret_cast<const IMAGE_SECTION_HEADER*>(
            file.data() + pe_offset + sizeof(IMAGE_NT_HEADERS32) +
            i * sizeof(IMAGE_SECTION_HEADER));
        const size_t dst_off = section.VirtualAddress;
        const size_t copy_size = std::min<size_t>(
            section.SizeOfRawData,
            file.size() > section.PointerToRawData
                ? file.size() - section.PointerToRawData : 0);
        if (dst_off <= image_size && copy_size <= image_size - dst_off && copy_size != 0) {
            std::memcpy(base + dst_off, file.data() + section.PointerToRawData, copy_size);
        }
    }
    const uint32_t delta = chosen_base - nt->OptionalHeader.ImageBase;
    if (delta != 0) {
        const auto& reloc =
            nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
        if (reloc.VirtualAddress != 0 && reloc.Size != 0) {
            size_t pos = reloc.VirtualAddress;
            const size_t end = pos + reloc.Size;
            while (pos + sizeof(IMAGE_BASE_RELOCATION) <= end) {
                const auto* block =
                    reinterpret_cast<const IMAGE_BASE_RELOCATION*>(base + pos);
                if (block->SizeOfBlock < sizeof(IMAGE_BASE_RELOCATION)) break;
                const size_t count =
                    (block->SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(WORD);
                const auto* entries = reinterpret_cast<const WORD*>(block + 1);
                for (size_t i = 0; i < count; ++i) {
                    const WORD entry = entries[i];
                    const WORD type = entry >> 12;
                    const size_t offset = block->VirtualAddress + (entry & 0x0FFFu);
                    if (type == IMAGE_REL_BASED_HIGHLOW && offset + 4 <= image_size) {
                        uint32_t value = 0;
                        std::memcpy(&value, base + offset, 4);
                        value += delta;
                        std::memcpy(base + offset, &value, 4);
                    }
                }
                pos += block->SizeOfBlock;
            }
        }
    }
    const auto& import_dir =
        nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (import_dir.VirtualAddress != 0) {
        auto* desc = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(
            base + import_dir.VirtualAddress);
        for (; desc->Name != 0; ++desc) {
            const char* dll = reinterpret_cast<const char*>(base + desc->Name);
            const uint32_t first_thunk = desc->OriginalFirstThunk != 0
                ? desc->OriginalFirstThunk : desc->FirstThunk;
            auto* thunks = reinterpret_cast<IMAGE_THUNK_DATA32*>(base + first_thunk);
            auto* iat = reinterpret_cast<IMAGE_THUNK_DATA32*>(base + desc->FirstThunk);
            for (uint32_t i = 0; thunks[i].u1.AddressOfData != 0; ++i) {
                std::string name;
                if ((thunks[i].u1.AddressOfData & 0x80000000u) == 0) {
                    auto* by_name = reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(
                        base + thunks[i].u1.AddressOfData);
                    name = reinterpret_cast<const char*>(by_name->Name);
                }
                void* fn = resolve_import(dll, name.c_str());
                if (fn == nullptr) {
                    std::fprintf(stderr, "sxg linux PE loader: unresolved import %s!%s\n",
                                 dll, name.c_str());
                    fn = reinterpret_cast<void*>(&shim_IsBadCodePtr);
                }
                iat[i].u1.Function = static_cast<uint32_t>(
                    reinterpret_cast<uintptr_t>(fn));
            }
        }
    }
    ModuleInfo info;
    info.base = base;
    info.size = image_size;
    info.path = path;
    info.handle = base;
    modules()[base] = info;
    if (nt->OptionalHeader.AddressOfEntryPoint != 0) {
        using DllMainFn = BOOL (SXG_STDCALL *)(void*, uint32_t, void*);
        auto entry = reinterpret_cast<DllMainFn>(
            base + nt->OptionalHeader.AddressOfEntryPoint);
        if (!entry(base, 1, nullptr)) {
            if (error) *error = "DllMain failed";
            return nullptr;
        }
    }
    return base;
}

}  // namespace

HMODULE LoadLibraryA(const char* path) {
    if (path == nullptr) return nullptr;
    for (const auto& entry : modules()) {
        if (entry.second.path == path) return entry.first;
    }
    std::string error;
    HMODULE module = load_pe_library(path, &error);
    if (module == nullptr) {
        g_last_error = 126;
        if (!error.empty()) {
            std::fprintf(stderr, "sxg linux PE loader: %s\n", error.c_str());
        }
    }
    return module;
}

void* GetProcAddress(HMODULE module_handle, const char* name) {
    if (module_handle == nullptr || name == nullptr) return nullptr;
    auto it = modules().find(static_cast<uint8_t*>(module_handle));
    if (it == modules().end()) return nullptr;
    if (it->second.exports.empty()) {
        auto* nt = reinterpret_cast<IMAGE_NT_HEADERS32*>(
            it->second.base + reinterpret_cast<IMAGE_DOS_HEADER*>(it->second.base)->e_lfanew);
        const auto& dir = nt->OptionalHeader.DataDirectory[0];
        if (dir.VirtualAddress != 0) {
            auto* exports = reinterpret_cast<IMAGE_EXPORT_DIRECTORY*>(
                it->second.base + dir.VirtualAddress);
            auto* names = reinterpret_cast<uint32_t*>(
                it->second.base + exports->AddressOfNames);
            auto* ordinals = reinterpret_cast<uint16_t*>(
                it->second.base + exports->AddressOfNameOrdinals);
            auto* functions = reinterpret_cast<uint32_t*>(
                it->second.base + exports->AddressOfFunctions);
            for (uint32_t i = 0; i < exports->NumberOfNames; ++i) {
                const char* export_name = reinterpret_cast<const char*>(
                    it->second.base + names[i]);
                it->second.exports[export_name] = functions[ordinals[i]];
            }
        }
    }
    auto found = it->second.exports.find(name);
    if (found == it->second.exports.end()) return nullptr;
    return it->second.base + found->second;
}

BOOL FreeLibrary(HMODULE module) {
    (void)module;
    return 1;
}

DWORD GetLastError() {
    return g_last_error;
}

#endif  // !_WIN32
