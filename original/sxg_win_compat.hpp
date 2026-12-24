#pragma once

// Minimal Win32/PE compatibility definitions for 32-bit Linux builds. The
// original driver and VST binaries are x86 PE images; the helper maps and
// executes them in a native 32-bit ELF process instead of requiring Wine.
#ifndef _WIN32

#include <cerrno>
#include <csignal>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <asm/ldt.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <ucontext.h>
#include <unistd.h>
#include <utility>
#include <vector>

using BYTE = uint8_t;
using WORD = uint16_t;
using DWORD = uint32_t;
using LONG = long;
using ULONG = unsigned long;
using ULONG_PTR = uintptr_t;
using BOOL = int;
using HANDLE = void*;
using HINSTANCE = void*;
using HMODULE = void*;
using LPVOID = void*;
using LPCSTR = const char*;
using LPSTR = char*;

#define __stdcall __attribute__((stdcall))
#define __cdecl
#define __declspec(x) __attribute__((x))
#define SXG_STDCALL __stdcall

#define IMAGE_DOS_SIGNATURE 0x5A4D
#define IMAGE_NT_SIGNATURE 0x00004550
#define IMAGE_NT_OPTIONAL_HDR32_MAGIC 0x10B
#define IMAGE_DIRECTORY_ENTRY_IMPORT 1
#define IMAGE_DIRECTORY_ENTRY_BASERELOC 5
#define IMAGE_REL_BASED_HIGHLOW 3

#define MEM_COMMIT 0x00001000
#define MEM_RESERVE 0x00002000
#define MEM_RELEASE 0x00008000
#define PAGE_EXECUTE_READWRITE 0x40

struct IMAGE_DOS_HEADER {
    uint16_t e_magic;
    uint16_t e_cblp;
    uint16_t e_cp;
    uint16_t e_crlc;
    uint16_t e_cparhdr;
    uint16_t e_minalloc;
    uint16_t e_maxalloc;
    uint16_t e_ss;
    uint16_t e_sp;
    uint16_t e_csum;
    uint16_t e_ip;
    uint16_t e_cs;
    uint16_t e_lfarlc;
    uint16_t e_ovno;
    uint16_t e_res[4];
    uint16_t e_oemid;
    uint16_t e_oeminfo;
    uint16_t e_res2[10];
    uint32_t e_lfanew;
};

struct IMAGE_FILE_HEADER {
    uint16_t Machine;
    uint16_t NumberOfSections;
    uint32_t TimeDateStamp;
    uint32_t PointerToSymbolTable;
    uint32_t NumberOfSymbols;
    uint16_t SizeOfOptionalHeader;
    uint16_t Characteristics;
};

struct IMAGE_DATA_DIRECTORY {
    uint32_t VirtualAddress;
    uint32_t Size;
};

struct IMAGE_OPTIONAL_HEADER32 {
    uint16_t Magic;
    uint8_t MajorLinkerVersion;
    uint8_t MinorLinkerVersion;
    uint32_t SizeOfCode;
    uint32_t SizeOfInitializedData;
    uint32_t SizeOfUninitializedData;
    uint32_t AddressOfEntryPoint;
    uint32_t BaseOfCode;
    uint32_t BaseOfData;
    uint32_t ImageBase;
    uint32_t SectionAlignment;
    uint32_t FileAlignment;
    uint16_t MajorOperatingSystemVersion;
    uint16_t MinorOperatingSystemVersion;
    uint16_t MajorImageVersion;
    uint16_t MinorImageVersion;
    uint16_t MajorSubsystemVersion;
    uint16_t MinorSubsystemVersion;
    uint32_t Win32VersionValue;
    uint32_t SizeOfImage;
    uint32_t SizeOfHeaders;
    uint32_t CheckSum;
    uint16_t Subsystem;
    uint16_t DllCharacteristics;
    uint32_t SizeOfStackReserve;
    uint32_t SizeOfStackCommit;
    uint32_t SizeOfHeapReserve;
    uint32_t SizeOfHeapCommit;
    uint32_t LoaderFlags;
    uint32_t NumberOfRvaAndSizes;
    IMAGE_DATA_DIRECTORY DataDirectory[16];
};

struct IMAGE_NT_HEADERS32 {
    uint32_t Signature;
    IMAGE_FILE_HEADER FileHeader;
    IMAGE_OPTIONAL_HEADER32 OptionalHeader;
};
using IMAGE_NT_HEADERS = IMAGE_NT_HEADERS32;

struct IMAGE_SECTION_HEADER {
    char Name[8];
    uint32_t VirtualSize;
    uint32_t VirtualAddress;
    uint32_t SizeOfRawData;
    uint32_t PointerToRawData;
    uint32_t PointerToRelocations;
    uint32_t PointerToLinenumbers;
    uint16_t NumberOfRelocations;
    uint16_t NumberOfLinenumbers;
    uint32_t Characteristics;
};

struct IMAGE_BASE_RELOCATION {
    uint32_t VirtualAddress;
    uint32_t SizeOfBlock;
};

struct IMAGE_IMPORT_DESCRIPTOR {
    uint32_t OriginalFirstThunk;
    uint32_t TimeDateStamp;
    uint32_t ForwarderChain;
    uint32_t Name;
    uint32_t FirstThunk;
};

struct IMAGE_THUNK_DATA32 {
    union {
        uint32_t ForwarderString;
        uint32_t Function;
        uint32_t Ordinal;
        uint32_t AddressOfData;
    } u1;
};

struct IMAGE_IMPORT_BY_NAME {
    uint16_t Hint;
    char Name[1];
};

namespace sxg_compat {
inline std::vector<std::pair<void*, size_t>>& allocations() {
    static std::vector<std::pair<void*, size_t>> list;
    return list;
}

inline void* VirtualAlloc(void* address, size_t size, uint32_t, uint32_t) {
    if (size == 0) return nullptr;
    const size_t page = static_cast<size_t>(::sysconf(_SC_PAGESIZE));
    const size_t mapped_size = (size + page - 1) & ~(page - 1);
    const int prot = PROT_READ | PROT_WRITE | PROT_EXEC;
    const int flags = MAP_PRIVATE | MAP_ANONYMOUS;
    void* result = MAP_FAILED;
#ifdef MAP_FIXED_NOREPLACE
    if (address != nullptr) {
        result = ::mmap(address, mapped_size, prot, flags | MAP_FIXED_NOREPLACE,
                        -1, 0);
        if (result == MAP_FAILED) {
            return nullptr;
        }
    } else
#endif
    {
        result = ::mmap(address, mapped_size, prot, flags, -1, 0);
    }
    if (result == MAP_FAILED) return nullptr;
    allocations().emplace_back(result, mapped_size);
    return result;
}

inline int VirtualFree(void* address, size_t, uint32_t) {
    if (address == nullptr) return 1;
    for (auto it = allocations().begin(); it != allocations().end(); ++it) {
        if (it->first == address) {
            ::munmap(it->first, it->second);
            allocations().erase(it);
            return 1;
        }
    }
    return 0;
}
}  // namespace sxg_compat

inline void* VirtualAlloc(void* address, size_t size, uint32_t type,
                          uint32_t protect) {
    return sxg_compat::VirtualAlloc(address, size, type, protect);
}

inline int VirtualFree(void* address, size_t size, uint32_t type) {
    return sxg_compat::VirtualFree(address, size, type);
}

inline LONG InterlockedIncrement(LONG* value) {
    return __sync_add_and_fetch(value, 1);
}

HMODULE LoadLibraryA(const char* path);
void* GetProcAddress(HMODULE module, const char* name);
BOOL FreeLibrary(HMODULE module);
DWORD GetLastError();
inline LONG InterlockedDecrement(LONG* value) {
    return __sync_sub_and_fetch(value, 1);
}

inline void install_fs_teb() {
    static bool installed = false;
    if (installed) return;
    installed = true;
    void* memory = ::mmap(nullptr, 8192, PROT_READ | PROT_WRITE,
                          MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (memory == MAP_FAILED) return;
    std::memset(memory, 0, 8192);
    const uint32_t base = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(memory));
    *reinterpret_cast<uint32_t*>(base + 0x00) = 0xFFFFFFFFu;  // SEH chain end
    *reinterpret_cast<uint32_t*>(base + 0x18) = base;          // TEB self
    *reinterpret_cast<uint32_t*>(base + 0x30) = base + 0x1000; // PEB
    struct user_desc desc {};
    desc.entry_number = static_cast<unsigned int>(-1);
    desc.base_addr = base;
    desc.limit = 0xFFFFFu;
    desc.seg_32bit = 1;
    desc.limit_in_pages = 1;
    desc.useable = 1;
    if (::syscall(__NR_set_thread_area, &desc) == 0) {
        const uint16_t selector = static_cast<uint16_t>((desc.entry_number << 3) | 3);
        __asm__ volatile("movw %0, %%fs" : : "r"(selector));
    }
}

inline void install_alignment_compat() {
    static bool installed = false;
    if (installed) return;
    installed = true;
    struct sigaction action {};
    action.sa_sigaction = [](int, siginfo_t*, void* context) {
        auto* ucontext = static_cast<ucontext_t*>(context);
        if (ucontext != nullptr) {
            // The original driver's CPU probe toggles EFLAGS.AC and leaves it
            // set. On Windows this does not fault unaligned accesses; on Linux
            // it raises #AC (SIGBUS). Clear AC and retry the instruction.
#if defined(__i386__)
            ucontext->uc_mcontext.gregs[REG_EFL] &= ~0x40000;
#endif
        }
    };
    action.sa_flags = SA_SIGINFO | SA_NODEFER;
    sigaction(SIGBUS, &action, nullptr);
}

#endif  // !_WIN32
