// Arena allocation used by the portable VxD-derived cores.
//
// The reconstructed PVL/SG C code preserves the original 32-bit pointer
// fields. Low-memory hosts map the image below 4 GiB; Apple Silicon uses
// SXG_HIGH_ARENA, which maps above 4 GiB and exposes a positive 32-bit guest
// base through the pointer translation helpers.
#pragma once

#include <cstddef>
#include <cstdint>
#include <system_error>
#include <cstring>
#include <mutex>
#include <utility>
#include <vector>

#include "sxg_guest_ptr.h"

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <sys/mman.h>
#include <unistd.h>
#endif
#if defined(__APPLE__)
#include <mach/mach.h>
#include <mach/mach_vm.h>
#endif

namespace sxg {

inline void* allocate_low_arena(size_t size, uintptr_t first_hint) {
#if SXG_HIGH_ARENA
    (void)first_hint;
    // The translated code keeps guest pointers in signed 32-bit locals and
    // stores function tokens at 0x80000000..0xC0000000. Keep the arena's low
    // 32 bits in [0x10000000, 0x80000000 - size) so every guest address is
    // positive, does not wrap past 2 GiB, and cannot collide with tokens.
    const uintptr_t max_low = 0x80000000u - static_cast<uintptr_t>(size);
    const auto valid_high_mapping = [&](void* pointer) {
        if (pointer == MAP_FAILED) return false;
        const uintptr_t address = reinterpret_cast<uintptr_t>(pointer);
        const uintptr_t low = address & 0xFFFFFFFFu;
        if (address >= 0x100000000ull && low >= 0x10000000u &&
            low <= max_low) {
            return true;
        }
        ::munmap(pointer, size);
        return false;
    };
#if defined(__APPLE__)
    // XNU arm64 does not reliably honor non-fixed mmap hints, and the usable
    // user VA layout differs between macOS releases (macOS 26 leaves much of
    // 64 GiB..448 GiB unmappable). Reserve an exact address with
    // mach_vm_allocate(VM_FLAGS_FIXED); it fails harmlessly on collision and
    // guarantees the low-32 guest base required by the translated cores.
    for (uint64_t band = 1; band <= 4096; ++band) {
        const uintptr_t high = static_cast<uintptr_t>(band) << 32;
        for (uintptr_t low = 0x10000000u; low + size <= 0x80000000u;
             low += 0x04000000u) {
            mach_vm_address_t address = high + low;
            const kern_return_t result = ::mach_vm_allocate(
                ::mach_task_self(), &address, size, VM_FLAGS_FIXED);
            if (result != KERN_SUCCESS) {
                continue;
            }
            void* pointer = reinterpret_cast<void*>(address);
            if (valid_high_mapping(pointer)) {
                return pointer;
            }
        }
    }
#else
    for (uintptr_t i = 0; i < 64; ++i) {
        const uintptr_t hint =
            0x0000001014000000ull + i * 0x0000000100000000ull;
        void* pointer = ::mmap(reinterpret_cast<void*>(hint), size,
                               PROT_READ | PROT_WRITE,
                               MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (valid_high_mapping(pointer)) {
            return pointer;
        }
    }
    for (int attempt = 0; attempt < 64; ++attempt) {
        void* pointer = ::mmap(nullptr, size, PROT_READ | PROT_WRITE,
                               MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (valid_high_mapping(pointer)) {
            return pointer;
        }
    }
#endif
    return nullptr;
#elif defined(__EMSCRIPTEN__)
    // wasm32 pointers are 32-bit linear-memory addresses, so a normal heap
    // mapping is already a valid low arena. Emscripten's mmap rejects address
    // hints; pass a null hint and let it allocate from the wasm heap.
    (void)first_hint;
    void* pointer = ::mmap(nullptr, size, PROT_READ | PROT_WRITE,
                           MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (pointer == MAP_FAILED) {
        return nullptr;
    }
    return pointer;
#elif defined(_WIN32)
    const uintptr_t hints[] = {first_hint, 0x10000000u, 0x14000000u,
                               0x18000000u, 0x20000000u, 0x28000000u,
                               0x30000000u, 0x38000000u, 0x40000000u,
                               0x48000000u, 0x50000000u, 0x58000000u,
                               0x60000000u, 0x68000000u, 0x70000000u,
                               0x78000000u};
    for (uintptr_t hint : hints) {
        if (hint == 0) continue;
        void* pointer = ::VirtualAlloc(reinterpret_cast<void*>(hint), size,
                                       MEM_RESERVE | MEM_COMMIT,
                                       PAGE_READWRITE);
        if (pointer != nullptr &&
            reinterpret_cast<uintptr_t>(pointer) < 0x100000000ull) {
            return pointer;
        }
        if (pointer != nullptr) {
            ::VirtualFree(pointer, 0, MEM_RELEASE);
        }
    }
    // Fixed hints can all collide with a large wave-bank allocation in a
    // 32-bit process. Let the OS pick; on 32-bit every user address is below
    // 4 GiB, while on 64-bit a high result is rejected and released.
    void* fallback = ::VirtualAlloc(nullptr, size, MEM_RESERVE | MEM_COMMIT,
                                    PAGE_READWRITE);
    if (fallback != nullptr) {
        if (reinterpret_cast<uintptr_t>(fallback) < 0x100000000ull) {
            return fallback;
        }
        ::VirtualFree(fallback, 0, MEM_RELEASE);
    }
    return nullptr;
#else
    const uintptr_t hints[] = {first_hint, 0x10000000u, 0x14000000u,
                               0x18000000u, 0x20000000u, 0x28000000u,
                               0x30000000u, 0x38000000u, 0x40000000u,
                               0x48000000u, 0x50000000u, 0x58000000u,
                               0x60000000u, 0x68000000u, 0x70000000u,
                               0x78000000u};
    for (uintptr_t hint : hints) {
        if (hint == 0) continue;
        int flags = MAP_PRIVATE | MAP_ANONYMOUS;
#if defined(MAP_32BIT)
        flags |= MAP_32BIT;
#endif
        void* pointer = ::mmap(reinterpret_cast<void*>(hint), size,
                               PROT_READ | PROT_WRITE, flags, -1, 0);
        if (pointer == MAP_FAILED) {
            continue;
        }
        const uintptr_t address = reinterpret_cast<uintptr_t>(pointer);
        if (address < 0x100000000ull && address != 0) {
            return pointer;
        }
        ::munmap(pointer, size);
    }
#if defined(MAP_32BIT)
    void* pointer = ::mmap(nullptr, size, PROT_READ | PROT_WRITE,
                           MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (pointer != MAP_FAILED) {
        const uintptr_t address = reinterpret_cast<uintptr_t>(pointer);
        if (address < 0x100000000ull && address != 0) {
            return pointer;
        }
        ::munmap(pointer, size);
    }
#endif
    return nullptr;
#endif
}


inline void* allocate_low_exec(size_t size, uintptr_t first_hint) {
#if SXG_HIGH_ARENA
    (void)size;
    (void)first_hint;
    return nullptr;
#elif defined(_WIN32)
    const uintptr_t hints[] = {first_hint, 0x20000000u, 0x30000000u,
                               0x40000000u, 0x50000000u};
    for (uintptr_t hint : hints) {
        if (hint == 0) continue;
        void* pointer = ::VirtualAlloc(reinterpret_cast<void*>(hint), size,
                                       MEM_RESERVE | MEM_COMMIT,
                                       PAGE_EXECUTE_READWRITE);
        if (pointer != nullptr &&
            reinterpret_cast<uintptr_t>(pointer) < 0x100000000ull) {
            return pointer;
        }
        if (pointer != nullptr) {
            ::VirtualFree(pointer, 0, MEM_RELEASE);
        }
    }
    return nullptr;
#else
    const uintptr_t hints[] = {first_hint, 0x20000000u, 0x30000000u,
                               0x40000000u, 0x50000000u};
    for (uintptr_t hint : hints) {
        if (hint == 0) continue;
        int flags = MAP_PRIVATE | MAP_ANONYMOUS;
#if defined(MAP_32BIT)
        flags |= MAP_32BIT;
#endif
        void* pointer = ::mmap(reinterpret_cast<void*>(hint), size,
                               PROT_READ | PROT_WRITE | PROT_EXEC, flags, -1, 0);
        if (pointer == MAP_FAILED) continue;
        const uintptr_t address = reinterpret_cast<uintptr_t>(pointer);
        if (address < 0x100000000ull && address != 0) return pointer;
        ::munmap(pointer, size);
    }
#if defined(MAP_32BIT)
    void* pointer = ::mmap(nullptr, size, PROT_READ | PROT_WRITE | PROT_EXEC,
                           MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (pointer != MAP_FAILED) {
        const uintptr_t address = reinterpret_cast<uintptr_t>(pointer);
        if (address < 0x100000000ull && address != 0) return pointer;
        ::munmap(pointer, size);
    }
#endif
    return nullptr;
#endif
}

// Returns a 32-bit-callable trampoline address for a native C function.  The
// reconstructed PVL data tables store 32-bit function pointers; on 64-bit
// hosts the table entries point at low executable trampolines instead of
// truncating the real 64-bit function address.
inline uint32_t low_function_thunk(void* target) {
    if (target == nullptr) return 0;
#if SXG_HIGH_ARENA
    return sxg_pointer_token_encode(target);
#elif UINTPTR_MAX <= 0xFFFFFFFFu
    // On a 32-bit host the function address already fits the VxD's 32-bit
    // pointer table; no low executable trampoline is needed.
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(target));
#endif
    static std::mutex mutex;
    static uint8_t* pool = nullptr;
    static size_t used = 0;
    static constexpr size_t kPoolSize = 0x10000;
    static constexpr size_t kSlotSize = 16;
    static std::vector<std::pair<void*, uint32_t>> cache;
    std::lock_guard<std::mutex> lock(mutex);
    for (const auto& entry : cache) {
        if (entry.first == target) return entry.second;
    }
    if (pool == nullptr) {
        pool = static_cast<uint8_t*>(allocate_low_exec(kPoolSize, 0x1c000000u));
        if (pool == nullptr) return 0;
        used = 0;
    }
    if (used + kSlotSize > kPoolSize) return 0;
    uint8_t* slot = pool + used;
    used += kSlotSize;
    std::memset(slot, 0xCC, kSlotSize);
#if defined(_M_X64) || defined(__x86_64__)
    // endbr64; mov rax, imm64; jmp rax
    const uint8_t code[16] = {0xF3, 0x0F, 0x1E, 0xFA,
                              0x48, 0xB8, 0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0xE0};
    std::memcpy(slot, code, sizeof(code));
    const uintptr_t value = reinterpret_cast<uintptr_t>(target);
    std::memcpy(slot + 6, &value, sizeof(value));
#elif defined(_M_ARM64) || defined(__aarch64__)
    const uint32_t ldr_x16_pc8 = 0x58000050u;
    const uint32_t br_x16 = 0xD61F0200u;
    std::memcpy(slot, &ldr_x16_pc8, 4);
    std::memcpy(slot + 4, &br_x16, 4);
    const uintptr_t value = reinterpret_cast<uintptr_t>(target);
    std::memcpy(slot + 8, &value, sizeof(value));
#else
    return 0;
#endif
#if defined(_WIN32) && defined(_MSC_VER)
    ::FlushInstructionCache(::GetCurrentProcess(), slot, kSlotSize);
#elif !defined(_WIN32)
    ::__builtin___clear_cache(reinterpret_cast<char*>(slot),
                              reinterpret_cast<char*>(slot + kSlotSize));
#endif
    const uint32_t address = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(slot));
    cache.emplace_back(target, address);
    return address;
}

// The reconstructed 32-bit VxD code also keeps stack pointers in 32-bit
// locals/arguments in a few places.  Run its public entry points on a stack
// allocated below 4 GiB so that truncating a stack pointer and widening it
// again stays valid, matching the original 32-bit address space.
struct LowStackCall {
    uint64_t target = 0;
    uint64_t args[6] = {};
    uint64_t new_rsp = 0;
    uint64_t old_rsp = 0;
    uint64_t result = 0;
    uint64_t saved_rbx = 0;
    uint64_t old_stack_base = 0;
    uint64_t old_stack_limit = 0;
    uint64_t new_stack_base = 0;
};
static_assert(offsetof(LowStackCall, target) == 0x00, "low stack call layout");
static_assert(offsetof(LowStackCall, args) == 0x08, "low stack call layout");
static_assert(offsetof(LowStackCall, new_rsp) == 0x38, "low stack call layout");
static_assert(offsetof(LowStackCall, old_rsp) == 0x40, "low stack call layout");
static_assert(offsetof(LowStackCall, result) == 0x48, "low stack call layout");

struct LowStackRange {
    uint8_t* base = nullptr;
    uint8_t* top = nullptr;
};

inline const LowStackRange& low_stack_range() {
    static constexpr size_t kStackSize = 4u << 20;
    static LowStackRange range = []() {
        LowStackRange value;
#if SXG_HIGH_ARENA
        return value;
#else
        uint8_t* base = static_cast<uint8_t*>(
            allocate_low_arena(kStackSize, 0x24000000u));
        if (base != nullptr) {
            uintptr_t top = reinterpret_cast<uintptr_t>(base) + kStackSize - 0x1000u;
            top &= ~static_cast<uintptr_t>(15);
            value.base = base;
            value.top = reinterpret_cast<uint8_t*>(top);
        }
        return value;
#endif
    }();
    return range;
}

inline uint64_t low_stack_top() {
    return reinterpret_cast<uintptr_t>(low_stack_range().top);
}

#if defined(__aarch64__) && defined(__ELF__)
// Executes on the low stack, passes up to six 64-bit arguments using the
// AAPCS64 integer registers, then restores the caller's stack and returns.
extern "C" void sxg_aarch64_low_stack_call(LowStackCall* call);
#endif

inline uint64_t low_stack_stub() {
#if defined(__aarch64__) && defined(__ELF__)
    return reinterpret_cast<uintptr_t>(&sxg_aarch64_low_stack_call);
#else
    static uint64_t stub = []() -> uint64_t {
#if (defined(_M_X64) || defined(__x86_64__))
        uint8_t* slot = static_cast<uint8_t*>(
            allocate_low_exec(128u, 0x1c010000u));
        if (slot == nullptr) return 0;
        std::memset(slot, 0xCC, 128u);
#if defined(_WIN32)
        static const uint8_t code[] = {
            0xF3,0x0F,0x1E,0xFA,             // endbr64
            0x48,0x89,0x61,0x40,             // mov [rcx+40h], rsp
            0x48,0x89,0x59,0x50,             // mov [rcx+50h], rbx
            0x65,0x4C,0x8B,0x14,0x25,0x08,0x00,0x00,0x00, // mov r10, gs:[08h]
            0x4C,0x89,0x51,0x58,             // mov [rcx+58h], r10
            0x65,0x4C,0x8B,0x14,0x25,0x10,0x00,0x00,0x00, // mov r10, gs:[10h]
            0x4C,0x89,0x51,0x60,             // mov [rcx+60h], r10
            0x48,0x89,0xCB,                  // mov rbx, rcx
            0x4C,0x8B,0x53,0x38,             // mov r10, [rbx+38h]
            0x65,0x4C,0x89,0x14,0x25,0x08,0x00,0x00,0x00, // mov gs:[08h], r10
            0x4C,0x8B,0x53,0x68,             // mov r10, [rbx+68h]
            0x65,0x4C,0x89,0x14,0x25,0x10,0x00,0x00,0x00, // mov gs:[10h], r10
            0x48,0x8B,0x63,0x38,             // mov rsp, [rbx+38h]
            0x55,                            // push rbp
            0x56,                            // push rsi
            0x57,                            // push rdi
            0x41,0x54,                       // push r12
            0x41,0x55,                       // push r13
            0x41,0x56,                       // push r14
            0x41,0x57,                       // push r15
            0x48,0x83,0xEC,0x48,             // sub rsp, 48h
            0x48,0x8B,0x4B,0x08,             // mov rcx, [rbx+08h]
            0x48,0x8B,0x53,0x10,             // mov rdx, [rbx+10h]
            0x4C,0x8B,0x43,0x18,             // mov r8, [rbx+18h]
            0x4C,0x8B,0x4B,0x20,             // mov r9, [rbx+20h]
            0x48,0x8B,0x43,0x28,             // mov rax, [rbx+28h]
            0x48,0x89,0x44,0x24,0x20,        // mov [rsp+20h], rax
            0x48,0x8B,0x43,0x30,             // mov rax, [rbx+30h]
            0x48,0x89,0x44,0x24,0x28,        // mov [rsp+28h], rax
            0xFF,0x13,                       // call qword ptr [rbx]
            0x48,0x89,0x43,0x48,             // mov [rbx+48h], rax
            0x48,0x83,0xC4,0x48,             // add rsp, 48h
            0x41,0x5F,                       // pop r15
            0x41,0x5E,                       // pop r14
            0x41,0x5D,                       // pop r13
            0x41,0x5C,                       // pop r12
            0x5F,                            // pop rdi
            0x5E,                            // pop rsi
            0x5D,                            // pop rbp
            0x4C,0x8B,0x53,0x58,             // mov r10, [rbx+58h]
            0x65,0x4C,0x89,0x14,0x25,0x08,0x00,0x00,0x00, // mov gs:[08h], r10
            0x4C,0x8B,0x53,0x60,             // mov r10, [rbx+60h]
            0x65,0x4C,0x89,0x14,0x25,0x10,0x00,0x00,0x00, // mov gs:[10h], r10
            0x4C,0x8B,0x53,0x40,             // mov r10, [rbx+40h]
            0x4C,0x8B,0x5B,0x48,             // mov r11, [rbx+48h]
            0x48,0x8B,0x5B,0x50,             // mov rbx, [rbx+50h]
            0x4C,0x89,0xD4,                  // mov rsp, r10
            0x4C,0x89,0xD8,                  // mov rax, r11
            0xC3                             // ret
        };
#else
        static const uint8_t code[] = {
            0xF3,0x0F,0x1E,0xFA,             // endbr64
            0x48,0x89,0x67,0x40,             // mov [rdi+40h], rsp
            0x48,0x89,0x5F,0x50,             // mov [rdi+50h], rbx
            0x48,0x89,0xFB,                  // mov rbx, rdi
            0x48,0x8B,0x63,0x38,             // mov rsp, [rbx+38h]
            0x55,                            // push rbp
            0x41,0x54,                       // push r12
            0x41,0x55,                       // push r13
            0x41,0x56,                       // push r14
            0x41,0x57,                       // push r15
            0x48,0x83,0xEC,0x08,             // sub rsp, 8
            0x48,0x8B,0x7B,0x08,             // mov rdi, [rbx+08h]
            0x48,0x8B,0x73,0x10,             // mov rsi, [rbx+10h]
            0x48,0x8B,0x53,0x18,             // mov rdx, [rbx+18h]
            0x48,0x8B,0x4B,0x20,             // mov rcx, [rbx+20h]
            0x4C,0x8B,0x43,0x28,             // mov r8, [rbx+28h]
            0x4C,0x8B,0x4B,0x30,             // mov r9, [rbx+30h]
            0xFF,0x13,                       // call qword ptr [rbx]
            0x48,0x89,0x43,0x48,             // mov [rbx+48h], rax
            0x48,0x83,0xC4,0x08,             // add rsp, 8
            0x41,0x5F,                       // pop r15
            0x41,0x5E,                       // pop r14
            0x41,0x5D,                       // pop r13
            0x41,0x5C,                       // pop r12
            0x5D,                            // pop rbp
            0x4C,0x8B,0x53,0x40,             // mov r10, [rbx+40h]
            0x4C,0x8B,0x5B,0x48,             // mov r11, [rbx+48h]
            0x48,0x8B,0x5B,0x50,             // mov rbx, [rbx+50h]
            0x4C,0x89,0xD4,                  // mov rsp, r10
            0x4C,0x89,0xD8,                  // mov rax, r11
            0xC3                             // ret
        };
#endif
        std::memcpy(slot, code, sizeof(code));
#if defined(_WIN32) && defined(_MSC_VER)
        ::FlushInstructionCache(::GetCurrentProcess(), slot, sizeof(code));
#elif !defined(_WIN32)
        ::__builtin___clear_cache(reinterpret_cast<char*>(slot),
                                  reinterpret_cast<char*>(slot + sizeof(code)));
#endif
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slot));
#elif defined(_M_ARM64) || defined(__aarch64__)
        uint8_t* slot = static_cast<uint8_t*>(
            allocate_low_exec(128u, 0x1c010000u));
        if (slot == nullptr) return 0;
        std::memset(slot, 0xCC, 128u);
        // AAPCS64 stack switch: save caller state on the old stack, switch to
        // LowStackCall::new_rsp, pass args[0..5] in x0-x5, call target, then
        // restore the old stack and return result. See the ELF assembly
        // version in sxg_pvl_engine.cpp for the same sequence.
        static const uint8_t code[] = {
            0xfd, 0x7b, 0xbf, 0xa9, 0xfd, 0x03, 0x00, 0x91,
            0xf3, 0x53, 0xbf, 0xa9, 0xf3, 0x03, 0x00, 0xaa,
            0xe9, 0x03, 0x00, 0x91, 0x69, 0x22, 0x00, 0xf9,
            0x69, 0x1e, 0x40, 0xf9, 0x3f, 0x01, 0x00, 0x91,
            0x6a, 0x02, 0x40, 0xf9, 0x60, 0x86, 0x40, 0xa9,
            0x62, 0x8e, 0x41, 0xa9, 0x64, 0x96, 0x42, 0xa9,
            0x40, 0x01, 0x3f, 0xd6, 0x60, 0x26, 0x00, 0xf9,
            0x69, 0x22, 0x40, 0xf9, 0x3f, 0x01, 0x00, 0x91,
            0xf3, 0x53, 0xc1, 0xa8, 0xfd, 0x7b, 0xc1, 0xa8,
            0xc0, 0x03, 0x5f, 0xd6,
        };
        std::memcpy(slot, code, sizeof(code));
#if defined(_WIN32)
        ::FlushInstructionCache(::GetCurrentProcess(), slot, sizeof(code));
#elif !defined(_WIN32)
        ::__builtin___clear_cache(reinterpret_cast<char*>(slot),
                                  reinterpret_cast<char*>(slot + sizeof(code)));
#endif
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slot));
#else
        return 0;
#endif
    }();
    return stub;
#endif
}

inline uint64_t invoke_on_low_stack(void* fn, uint64_t a1 = 0,
                                    uint64_t a2 = 0, uint64_t a3 = 0,
                                    uint64_t a4 = 0, uint64_t a5 = 0,
                                    uint64_t a6 = 0) {
    if (fn == nullptr) return 0;
#if UINTPTR_MAX <= 0xFFFFFFFFu
    // 32-bit calling convention: pass low-32-bit arena/stack arguments as
    // 32-bit values instead of widening them to 64-bit stack slots.
    // wasm32 pointers are 32-bit linear-memory addresses, so no low stack or
    // trampolines are needed either.
    using Fallback32 = uint32_t (*)(uint32_t, uint32_t, uint32_t,
                                    uint32_t, uint32_t, uint32_t);
    return static_cast<uint64_t>(reinterpret_cast<Fallback32>(fn)(
        static_cast<uint32_t>(a1), static_cast<uint32_t>(a2),
        static_cast<uint32_t>(a3), static_cast<uint32_t>(a4),
        static_cast<uint32_t>(a5), static_cast<uint32_t>(a6)));
#endif
    const uint64_t top = low_stack_top();
    const uint64_t stub = low_stack_stub();
    if (SXG_HIGH_ARENA || top == 0 || stub == 0) {
        using Fallback = uint64_t (*)(uint64_t, uint64_t, uint64_t,
                                      uint64_t, uint64_t, uint64_t);
        return reinterpret_cast<Fallback>(fn)(a1, a2, a3, a4, a5, a6);
    }
    LowStackCall call;
    call.target = reinterpret_cast<uintptr_t>(fn);
    call.args[0] = a1;
    call.args[1] = a2;
    call.args[2] = a3;
    call.args[3] = a4;
    call.args[4] = a5;
    call.args[5] = a6;
    call.new_rsp = top;
    call.new_stack_base = reinterpret_cast<uintptr_t>(low_stack_range().base);
    using Stub = void (*)(LowStackCall*);
    reinterpret_cast<Stub>(static_cast<uintptr_t>(stub))(&call);
    return call.result;
}

inline void release_low_arena(void* pointer, size_t size) {
    if (pointer == nullptr) {
        return;
    }
#if defined(_WIN32)
    (void)size;
    ::VirtualFree(pointer, 0, MEM_RELEASE);
#else
    ::munmap(pointer, size);
#endif
}

}  // namespace sxg
