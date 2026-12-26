#include "sxg_driver.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifdef _WIN32
#include <windows.h>
#else
#include "sxg_win_compat.hpp"
#endif

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace sxg {
namespace {

constexpr uint32_t kImageBase = 0x10000;
constexpr uint32_t kCmdDispatch = 0x15EE8;

std::vector<uint8_t> read_file_bytes(const std::string& path) {
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in) {
        throw std::runtime_error("cannot open " + path);
    }
    const auto end = in.tellg();
    if (end <= 0) {
        throw std::runtime_error("empty file " + path);
    }
    std::vector<uint8_t> data(static_cast<size_t>(end));
    in.seekg(0);
    in.read(reinterpret_cast<char*>(data.data()), end);
    if (!in) {
        throw std::runtime_error("cannot read " + path);
    }
    return data;
}

void* __stdcall shim_alloc_pool(uint32_t, uint32_t bytes, uint32_t) {
    return std::calloc(1, bytes == 0 ? 1 : bytes);
}

void __stdcall shim_free_pool(void* ptr) {
    std::free(ptr);
}

uint64_t g_perf_counter = 0x100000;
uint64_t g_file_time = 133000000000000000ull;

uint64_t __stdcall shim_query_performance_counter(uint64_t* out) {
    g_perf_counter += 1000;
    if (out != nullptr) {
        *out = g_perf_counter;
    }
    return g_perf_counter;
}

void __stdcall shim_query_system_time(uint64_t* out) {
    g_file_time += 10000;
    if (out != nullptr) {
        *out = g_file_time;
    }
}

uint64_t __stdcall shim_extended_large_integer_divide(uint64_t dividend,
                                                       uint32_t divisor,
                                                       uint32_t* remainder) {
    const uint64_t quotient = divisor == 0 ? 0 : dividend / divisor;
    if (remainder != nullptr) {
        *remainder = divisor == 0
                         ? 0
                         : static_cast<uint32_t>(dividend % divisor);
    }
    return quotient;
}

uint64_t __stdcall shim_extended_integer_multiply(uint64_t value,
                                                   uint32_t multiplier) {
    return value * static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(multiplier)));
}

uint32_t __stdcall shim_save_floating_point_state(void*) { return 0; }
uint32_t __stdcall shim_restore_floating_point_state(void*) { return 0; }
void __stdcall shim_initialize_spin_lock(void*) {}
void __stdcall shim_initialize_mutex(void*, uint32_t) {}
uint32_t __stdcall shim_wait_for_single_object(void*, uint32_t, uint8_t, uint8_t, void*) {
    return 0;
}
uint32_t __stdcall shim_release_mutex(void*, uint8_t) { return 0; }
uint8_t __stdcall shim_acquire_spin_lock(void*) { return 0; }
void __stdcall shim_release_spin_lock(void*, uint8_t) {}
void __stdcall shim_acquire_spin_lock_dpc(void*) {}
void __stdcall shim_release_spin_lock_dpc(void*) {}
long __stdcall shim_interlocked_increment(long* ptr) {
    return InterlockedIncrement(ptr);
}
long __stdcall shim_interlocked_decrement(long* ptr) {
    return InterlockedDecrement(ptr);
}
void* __cdecl shim_memmove(void* dst, const void* src, size_t count) {
    return std::memmove(dst, src, count);
}
int64_t __stdcall shim_alldiv(int64_t a, int64_t b) {
    if (b == 0) {
        return 0;
    }
    return a / b;
}
int64_t __stdcall shim_allmul(int64_t a, int64_t b) {
    return a * b;
}
uint32_t __stdcall shim_unimplemented() {
    std::fprintf(stderr, "sxg original driver called an unimplemented kernel import\n");
    std::fflush(stderr);
    std::exit(99);
}

struct Shim {
    const char* name;
    void* fn;
};

void* find_shim(const std::string& name) {
    static const Shim shims[] = {
        {"ExAllocatePoolWithTag", reinterpret_cast<void*>(&shim_alloc_pool)},
        {"ExFreePool", reinterpret_cast<void*>(&shim_free_pool)},
        {"KeQueryPerformanceCounter", reinterpret_cast<void*>(&shim_query_performance_counter)},
        {"KeQuerySystemTime", reinterpret_cast<void*>(&shim_query_system_time)},
        {"RtlExtendedLargeIntegerDivide", reinterpret_cast<void*>(&shim_extended_large_integer_divide)},
        {"RtlExtendedIntegerMultiply", reinterpret_cast<void*>(&shim_extended_integer_multiply)},
        {"KeSaveFloatingPointState", reinterpret_cast<void*>(&shim_save_floating_point_state)},
        {"KeRestoreFloatingPointState", reinterpret_cast<void*>(&shim_restore_floating_point_state)},
        {"KeInitializeSpinLock", reinterpret_cast<void*>(&shim_initialize_spin_lock)},
        {"KeInitializeMutex", reinterpret_cast<void*>(&shim_initialize_mutex)},
        {"KeWaitForSingleObject", reinterpret_cast<void*>(&shim_wait_for_single_object)},
        {"KeReleaseMutex", reinterpret_cast<void*>(&shim_release_mutex)},
        {"KfAcquireSpinLock", reinterpret_cast<void*>(&shim_acquire_spin_lock)},
        {"KfReleaseSpinLock", reinterpret_cast<void*>(&shim_release_spin_lock)},
        {"KefAcquireSpinLockAtDpcLevel", reinterpret_cast<void*>(&shim_acquire_spin_lock_dpc)},
        {"KefReleaseSpinLockFromDpcLevel", reinterpret_cast<void*>(&shim_release_spin_lock_dpc)},
        {"InterlockedIncrement", reinterpret_cast<void*>(&shim_interlocked_increment)},
        {"InterlockedDecrement", reinterpret_cast<void*>(&shim_interlocked_decrement)},
        {"memmove", reinterpret_cast<void*>(&shim_memmove)},
        {"_alldiv", reinterpret_cast<void*>(&shim_alldiv)},
        {"_allmul", reinterpret_cast<void*>(&shim_allmul)},
    };
    for (const auto& shim : shims) {
        if (name == shim.name) {
            return shim.fn;
        }
    }
    return reinterpret_cast<void*>(&shim_unimplemented);
}

extern "C" uint32_t __cdecl call_driver(uint32_t va, const uint32_t* args,
                                        uint32_t argc);

#if defined(_M_IX86)
extern "C" __declspec(naked) uint32_t __cdecl call_driver(
    uint32_t va, const uint32_t* args, uint32_t argc) {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        mov ebx, esp
        mov esi, [ebp + 12]
        mov ecx, [ebp + 16]
        test ecx, ecx
        jz no_args
    push_args:
        dec ecx
        push dword ptr [esi + ecx * 4]
        test ecx, ecx
        jnz push_args
    no_args:
        mov eax, [ebp + 8]
        call eax
        mov esp, ebx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}
#elif defined(__i386__)
extern "C" __declspec(naked) uint32_t __cdecl call_driver(
    uint32_t, const uint32_t*, uint32_t) {
    __asm__(
        "push %ebp\n\t"
        "mov %esp, %ebp\n\t"
        "push %ebx\n\t"
        "push %esi\n\t"
        "push %edi\n\t"
        "mov %esp, %ebx\n\t"
        "mov 12(%ebp), %esi\n\t"
        "mov 16(%ebp), %ecx\n\t"
        "test %ecx, %ecx\n\t"
        "jz 1f\n\t"
        "2:\n\t"
        "decl %ecx\n\t"
        "pushl (%esi,%ecx,4)\n\t"
        "test %ecx, %ecx\n\t"
        "jnz 2b\n\t"
        "1:\n\t"
        "pushfl\n\t"
        "andl $-262145, (%esp)\n\t"
        "popfl\n\t"
        "mov 8(%ebp), %eax\n\t"
        "call *%eax\n\t"
        "mov %ebx, %esp\n\t"
        "pushfl\n\t"
        "andl $-262145, (%esp)\n\t"
        "popfl\n\t"
        "pop %edi\n\t"
        "pop %esi\n\t"
        "pop %ebx\n\t"
        "pop %ebp\n\t"
        "ret\n\t");
}
#else
extern "C" uint32_t __cdecl call_driver(uint32_t, const uint32_t*, uint32_t) {
    throw std::runtime_error("original driver mapping requires a 32-bit build");
}
#endif

}  // namespace

OriginalEngine::OriginalEngine() = default;

OriginalEngine::~OriginalEngine() {
    if (image_ != nullptr) {
        VirtualFree(image_, 0, MEM_RELEASE);
    }
}

void OriginalEngine::load(const std::string& driver_path) {
#ifndef _WIN32
    install_alignment_compat();
#endif
    if (image_ != nullptr) {
        throw std::runtime_error("driver already loaded");
    }
    const auto file = read_file_bytes(driver_path);
    if (file.size() < sizeof(IMAGE_DOS_HEADER)) {
        throw std::runtime_error("driver image too small");
    }
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(file.data());
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) {
        throw std::runtime_error("driver is not an MZ image");
    }
    const size_t pe_offset = static_cast<size_t>(dos->e_lfanew);
    if (pe_offset + sizeof(IMAGE_NT_HEADERS32) > file.size()) {
        throw std::runtime_error("truncated PE headers");
    }
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(file.data() + pe_offset);
    if (nt->Signature != IMAGE_NT_SIGNATURE ||
        nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC) {
        throw std::runtime_error("driver is not a 32-bit PE image");
    }
    if (nt->OptionalHeader.ImageBase != kImageBase) {
        throw std::runtime_error("unexpected driver image base");
    }
    const size_t image_size =
        (static_cast<size_t>(nt->OptionalHeader.SizeOfImage) + 0xFFFu) & ~size_t(0xFFFu);
    // The original image prefers 0x10000. Modern 32-bit processes may reserve
    // that region; when that happens load at a safe high base and apply the
    // image's own base relocations.
    void* mapped = VirtualAlloc(reinterpret_cast<void*>(static_cast<uintptr_t>(kImageBase)),
                                image_size, MEM_RESERVE | MEM_COMMIT,
                                PAGE_EXECUTE_READWRITE);
    uint32_t chosen_base = kImageBase;
    if (mapped == nullptr) {
        chosen_base = 0x30000000u;
        mapped = VirtualAlloc(reinterpret_cast<void*>(static_cast<uintptr_t>(chosen_base)),
                              image_size, MEM_RESERVE | MEM_COMMIT,
                              PAGE_EXECUTE_READWRITE);
    }
    if (mapped == nullptr) {
        throw std::runtime_error("cannot map original driver in 32-bit address space");
    }
    chosen_base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(mapped));
    image_ = static_cast<uint8_t*>(mapped);
    image_size_ = image_size;
    image_base_ = chosen_base;
    std::memset(image_, 0, image_size_);

    const size_t headers_size = std::min<size_t>(
        nt->OptionalHeader.SizeOfHeaders, file.size());
    std::memcpy(image_, file.data(), headers_size);
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
        const auto& section = *reinterpret_cast<const IMAGE_SECTION_HEADER*>(
            file.data() + pe_offset + sizeof(IMAGE_NT_HEADERS32) +
            i * sizeof(IMAGE_SECTION_HEADER));
        const size_t dst_off = section.VirtualAddress;
        const size_t copy_size = std::min<size_t>(
            section.SizeOfRawData, file.size() > section.PointerToRawData
                ? file.size() - section.PointerToRawData : 0);
        if (dst_off > image_size_ || copy_size > image_size_ - dst_off) {
            throw std::runtime_error("section outside image");
        }
        if (copy_size != 0) {
            std::memcpy(image_ + dst_off, file.data() + section.PointerToRawData, copy_size);
        }
    }
    const uint32_t delta = image_base_ - kImageBase;
    if (delta != 0) {
        const auto& reloc_dir =
            nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
        if (reloc_dir.VirtualAddress == 0 || reloc_dir.Size == 0) {
            throw std::runtime_error("driver has no relocations");
        }
        size_t pos = reloc_dir.VirtualAddress;
        const size_t end = pos + reloc_dir.Size;
        while (pos + sizeof(IMAGE_BASE_RELOCATION) <= end) {
            const auto* block =
                reinterpret_cast<const IMAGE_BASE_RELOCATION*>(image_ + pos);
            if (block->SizeOfBlock < sizeof(IMAGE_BASE_RELOCATION)) {
                break;
            }
            const size_t count =
                (block->SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(WORD);
            const auto* entries = reinterpret_cast<const WORD*>(block + 1);
            for (size_t i = 0; i < count; ++i) {
                const WORD entry = entries[i];
                const WORD type = entry >> 12;
                const size_t offset = block->VirtualAddress + (entry & 0x0FFFu);
                if (type == IMAGE_REL_BASED_HIGHLOW) {
                    if (offset + 4 > image_size_) {
                        throw std::runtime_error("relocation outside image");
                    }
                    uint32_t value = 0;
                    std::memcpy(&value, image_ + offset, 4);
                    value += delta;
                    std::memcpy(image_ + offset, &value, 4);
                }
            }
            pos += block->SizeOfBlock;
        }
    }
    patch_imports();
    install_runtime_overrides();
#if defined(_M_IX86)
    // Unicorn starts with the x87 control word at 0x037F (64-bit precision,
    // round-to-nearest). Match it so the original x87 DSP path is bit-exact.
    const unsigned short x87_cw = 0x037F;
    __asm fldcw word ptr [x87_cw];
#elif defined(__i386__)
    const unsigned short x87_cw = 0x037F;
    __asm__ volatile("fldcw %0" : : "m"(x87_cw));
#endif
}

void OriginalEngine::patch_imports() {
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS32*>(image_ +
        reinterpret_cast<IMAGE_DOS_HEADER*>(image_)->e_lfanew);
    const auto& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (dir.VirtualAddress == 0 || dir.Size == 0) {
        return;
    }
    auto* desc = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(
        image_ + dir.VirtualAddress);
    for (; desc->Name != 0; ++desc) {
        const uint32_t first_thunk = desc->OriginalFirstThunk != 0
            ? desc->OriginalFirstThunk : desc->FirstThunk;
        if (first_thunk == 0) {
            continue;
        }
        auto* thunks = reinterpret_cast<IMAGE_THUNK_DATA32*>(image_ + first_thunk);
        auto* iat = reinterpret_cast<IMAGE_THUNK_DATA32*>(image_ + desc->FirstThunk);
        for (uint32_t i = 0; thunks[i].u1.AddressOfData != 0; ++i) {
            std::string name;
            if ((thunks[i].u1.AddressOfData & 0x80000000u) == 0) {
                const auto* by_name = reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(
                    image_ + thunks[i].u1.AddressOfData);
                name = reinterpret_cast<const char*>(by_name->Name);
            }
            void* fn = name.empty() ? reinterpret_cast<void*>(&shim_unimplemented)
                                    : find_shim(name);
            const uint32_t address = static_cast<uint32_t>(
                reinterpret_cast<uintptr_t>(fn));
            iat[i].u1.Function = address;
        }
    }
}

void OriginalEngine::install_runtime_overrides() {
    // Leave sub_1618F (the original CPU/x87 mode probe) intact.  The real
    // driver chooses mode 1 on an x87-only CPU and mode 2 on an MMX-capable
    // CPU; forcing mode 1 changes the mix/effect kernels and makes chorus
    // differ from normal XP playback.  The XP-host detection path works in
    // this 32-bit process without emulation by Unicorn.
    // sub_31826 lazily points the engine lock at unk_EB788 (the Unicorn
    // harness maps page zero, which hides this missing initialization).
    const uint32_t lock_ptr = image_base_ + (0xEB788u - kImageBase);
    std::memcpy(image_ + (0xEB780u - kImageBase), &lock_ptr, sizeof(lock_ptr));
    // The original command 0x60/0x61 queue helpers temporarily disable
    // interrupts with cli/sti. Those are privileged in user mode, while
    // Unicorn silently accepts them; provide the equivalent IF save/restore
    // no-ops here.
    const uint8_t saved_if[] = {0xB8, 0x00, 0x02, 0x00, 0x00, 0xC3};
    std::memcpy(image_ + 0x202DA, saved_if, sizeof(saved_if));
    const uint8_t restore_if[] = {0xC2, 0x04, 0x00};
    std::memcpy(image_ + 0x202F2, restore_if, sizeof(restore_if));
    // The MMX DSP path (mode 2) matches the VST/XP chorus and variation
    // effect chains.  The x87 path is retained under SXG_CPU_MODE=1 for
    // filter/CC75 A/B comparison.
    const char* cpu_mode_env = std::getenv("SXG_CPU_MODE");
    if (cpu_mode_env != nullptr && std::atoi(cpu_mode_env) == 1) {
        const uint8_t cpu_probe[] = {0xB8, 0x05, 0x02, 0x00, 0x00, 0xC3};
        std::memcpy(image_ + (0x1876C - kImageBase), cpu_probe, sizeof(cpu_probe));
    }
}

int OriginalEngine::cmd(int command, uint32_t arg1, uint32_t arg2) {
    if (image_ == nullptr) {
        throw std::runtime_error("driver not loaded");
    }
    const uint32_t args[3] = {
        static_cast<uint32_t>(command), arg1, arg2
    };
    return static_cast<int>(call_driver(image_base_ + (kCmdDispatch - kImageBase),
                                        args, 3));
}

int OriginalEngine::cmd17(int subcommand, uint32_t arg) {
    return cmd(17, static_cast<uint32_t>(subcommand), arg);
}

void OriginalEngine::drain() {
    cmd17(0x00, 0);
}

void OriginalEngine::ensure_long_buffers() {
    if (long_buf_.size() < 0x10000) {
        long_buf_.assign(0x10000, 0);
    }
    if (long_hdr_.size() < 8) {
        long_hdr_.assign(8, 0);
    }
}

void OriginalEngine::push_short(uint8_t status, uint8_t d1, uint8_t d2) {
    const uint32_t packed = static_cast<uint32_t>(status) |
                            (static_cast<uint32_t>(d1) << 8) |
                            (static_cast<uint32_t>(d2) << 16);
    int rc = cmd17(0x60, packed);
    if (rc == 67) {
        // Driver ring full: drain the queued prefix, then append this event so
        // event order (including interleaved SysEx) is preserved.
        drain();
        rc = cmd17(0x60, packed);
    }
    if (rc != 0) {
        throw std::runtime_error("driver MIDI queue rejected short event");
    }
}

void OriginalEngine::send_short(uint8_t status, uint8_t d1, uint8_t d2) {
    push_short(status, d1, d2);
    drain();
}

void OriginalEngine::push_long(const std::vector<uint8_t>& data) {
    if (data.size() > 0x10000) {
        throw std::runtime_error("SysEx too long");
    }
    ensure_long_buffers();
    std::memcpy(long_buf_.data(), data.data(), data.size());
    const uint32_t ptr = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(long_buf_.data()));
    const uint32_t len = static_cast<uint32_t>(data.size());
    std::memcpy(long_hdr_.data(), &ptr, 4);
    std::memcpy(long_hdr_.data() + 4, &len, 4);
    const uint32_t hdr = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(long_hdr_.data()));
    int rc = cmd17(0x61, hdr);
    if (rc == 67) {
        // Preserve ordering when the driver's 0x2800-byte event ring is full.
        drain();
        rc = cmd17(0x61, hdr);
    }
    if (rc != 0) {
        throw std::runtime_error("driver MIDI queue rejected SysEx event");
    }
}

void OriginalEngine::send_long(const std::vector<uint8_t>& data) {
    push_long(data);
    drain();
}

void OriginalEngine::configure(const std::string& metadata_path,
                               const std::string& wave_path,
                               int rate_hz,
                               int polyphony,
                               int cpu_limit,
                               bool reverb,
                               bool chorus,
                               bool variation) {
    if (image_ == nullptr) {
        throw std::runtime_error("driver not loaded");
    }
    if (rate_hz != 11025 && rate_hz != 22050 && rate_hz != 44100) {
        throw std::runtime_error("unsupported sample rate");
    }
    metadata_ = read_file_bytes(metadata_path);
    wave_ = read_file_bytes(wave_path);

    if (cmd(2) != 0) {
        throw std::runtime_error("engine init command 2 failed");
    }
    if (std::getenv("SXG_USE_15574")) {
        const uint32_t meta_ptr0 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(metadata_.data()));
        const uint32_t wave_ptr0 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(wave_.data()));
        if (cmd(30, wave_ptr0, static_cast<uint32_t>(wave_.size())) != 0) throw std::runtime_error("wave");
        if (cmd17(0x14, meta_ptr0) != 0) throw std::runtime_error("meta");
        cmd17(0x50, 0);
        cmd(29, 0, 0);
        uint32_t cfg[9] = {0, 2, 1, 1, 1, 90, 512, 0, 1};
        std::memcpy(image_ + (0x56EEC - kImageBase), cfg, sizeof(cfg));
        image_[0x5738C - kImageBase] = 1;
        const uint32_t args[5] = {0, 0, 0, 0, 0};
        call_driver(image_base_ + (0x15574 - kImageBase), args, 5);
        cmd(24, 0, 0);
        cmd(22, 0, 0);
        cmd(14, 9, 0x01010001u);
        drain();
        return;
    }
    const uint32_t metadata_ptr = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(metadata_.data()));
    const uint32_t wave_ptr = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(wave_.data()));
    if (std::getenv("SXG_WAVE_FIRST")) {
        if (cmd(30, wave_ptr, static_cast<uint32_t>(wave_.size())) != 0) {
            throw std::runtime_error("wave ROM load failed");
        }
        if (cmd17(0x14, metadata_ptr) != 0) {
            throw std::runtime_error("metadata load failed");
        }
    } else {
        if (cmd17(0x14, metadata_ptr) != 0) {
            throw std::runtime_error("metadata load failed");
        }
        if (cmd(30, wave_ptr, static_cast<uint32_t>(wave_.size())) != 0) {
            throw std::runtime_error("wave ROM load failed");
        }
    }
    for (int sub : {0x20, 0x40, 0x50, 0x05}) {
        if (sub == 0x20 && std::getenv("SXG_SKIP_20")) continue;
        if (sub == 0x40 && std::getenv("SXG_LATE_RESET")) continue;
        cmd17(sub, 0);
    }
    // Normal one-time init (sub_15488) selects the default drum kit table
    // after loading metadata and sending command 17/0x50.
    cmd(29, 0, 0);
    // Match the normal user-mode API open sequence (recMessage message 0):
    // command 24 marks the stream active, and command 22 disables the
    // dynamic CPU-load limiter (dword_573A0). Without command 22 the engine
    // recalculates polyphony from timing statistics and can clamp it to the
    // startup value (32).
    cmd(24, 0, 0);
    cmd(22, 0, 0);
    if (rate_hz != 22050) {
        cmd(5, static_cast<uint32_t>(rate_hz), 0);
    }
    const bool effects_on = reverb || chorus || variation;
    cmd(4, 0x398, effects_on ? 1u : 0u);
    // Enable the per-voice filter stage.  sub_1826A case 3 sets bit 27 in
    // engine+0x6E0F0; without this, the normal startup path skips all
    // cutoff/resonance updates, including CC74/CC71.
    if (!std::getenv("SXG_NO_FILTER")) cmd(4, 3, 1);
    // VST startup state has all three effect types armed (type 1) with the
    // default parameters initialized by sub_2069C. The driver constructor
    // leaves chorus/variation types at 0, so enabling command 14/0x1B or
    // 14/0x1C alone leaves sub_1632B returning 0 and the effect bypassed.
    // Packed value: reverb=1 (bits 24..31), chorus=1 (bits 16..23),
    // variation=1 (bits 0..7).
    if (effects_on) {
        cmd(14, 9, 0x01010001u);
    }
    cmd(14, 0x1A, reverb ? 1u : 0u);
    cmd(14, 0x1B, chorus ? 1u : 0u);
    cmd(14, 0x1C, variation ? 1u : 0u);
    cmd(4, 5, static_cast<uint32_t>(cpu_limit));
    cmd17(0x30, static_cast<uint32_t>(polyphony));
    drain();
    if (std::getenv("SXG_RATE_LAST")) {
        cmd(5, static_cast<uint32_t>(rate_hz), 0);
    }
    if (std::getenv("SXG_NO_FEG_STEP")) {
        const uint8_t nops[4] = {0x90,0x90,0x90,0x90};
        std::memcpy(image_ + (0x361A3 - kImageBase), nops, 4);
    }
    if (const char* env = std::getenv("SXG_BIT30")) {
        cmd(4, 2, std::atoi(env));
    }
    if (const char* env = std::getenv("SXG_MODE_CF")) {
        image_[0xCF1E0 - kImageBase] = static_cast<uint8_t>(std::atoi(env));
        std::fprintf(stderr, "mode_CF1E0=%u\n", image_[0xCF1E0 - kImageBase]);
    }
    if (std::getenv("SXG_LATE_RESET")) {
        if (rate_hz != 22050) cmd(5, static_cast<uint32_t>(rate_hz), 0);
        cmd(4, 0x398, effects_on ? 1u : 0u);
        cmd(4, 3, 1);
        cmd17(0x05, 0);
        cmd17(0x20, 0);
        cmd17(0x30, static_cast<uint32_t>(polyphony));
        drain();
    }
    if (std::getenv("SXG_DUMP_PARTS")) {
        uint32_t flags = 0;
        const uint32_t eng_va = 0x57390;
        uint32_t eng = 0;
        std::memcpy(&eng, image_ + (eng_va - kImageBase), 4);
        std::memcpy(&flags, reinterpret_cast<void*>(eng + 0x6E0F0), 4);
        uint32_t mode=0, cpu=0, feat=0; std::memcpy(&mode, image_+(0x57238-kImageBase),4); std::memcpy(&cpu, image_+(0x57398-kImageBase),4); std::memcpy(&feat, image_+(0x5739C-kImageBase),4);
        std::fprintf(stderr, "engine=%08x mode=%u cpu=%u feat=%u flags=%08x bit30=%d bit27=%d\n", eng, mode, cpu, feat, flags, (flags>>30)&1, (flags>>27)&1);
        const uint32_t part_base = 0xCF260;
        for (int ch = 0; ch < 16; ++ch) {
            const uint8_t* part = image_ + (part_base - kImageBase) + 288 * ch;
            uint32_t p28 = 0, p32 = 0;
            std::memcpy(&p28, part + 28, 4); std::memcpy(&p32, part + 32, 4);
            std::fprintf(stderr, "part%02d p7=%02x p221=%02x p254=%02x p28=%08x p32=%08x rcv44=%02x cc71=%02x cc74=%02x cc75=%02x f30=%02x f71=%02x f84=%02x f91=%02x cache272=%04x\n",
                         ch, part[7], part[221], part[254], p28, p32, part[44], part[25], part[24], part[27], part[30], part[71], part[84], part[91],
                         *reinterpret_cast<const uint16_t*>(part + 272));
        }
    }
}

void OriginalEngine::render(int16_t* pcm, int frames) {
    if (frames <= 0 || pcm == nullptr) {
        return;
    }
    std::memset(pcm, 0, static_cast<size_t>(frames) * 2 * sizeof(int16_t));
    auto render_cmd7 = [&](int16_t* dst, int n) {
        const int padded = (n + 15) & ~15;
        if (padded != n) {
            std::vector<int16_t> tmp(static_cast<size_t>(padded) * 2, 0);
            const uint32_t tmp_ptr = static_cast<uint32_t>(
                reinterpret_cast<uintptr_t>(tmp.data()));
            cmd(7, tmp_ptr, static_cast<uint32_t>(padded));
            std::memcpy(dst, tmp.data(),
                        static_cast<size_t>(n) * 2 * sizeof(int16_t));
            return;
        }
        const uint32_t ptr = static_cast<uint32_t>(
            reinterpret_cast<uintptr_t>(dst));
        cmd(7, ptr, static_cast<uint32_t>(n));
    };
    size_t out_pos = 0;
    while (out_pos < static_cast<size_t>(frames)) {
        if (pending_pos_ >= pending_pcm_.size() / 2) {
            // Normal DirectMusic playback feeds command 7 in fixed 432/448
            // frame chunks from the driver's buffer schedule at unk_56F18.
            // The schedule index starts at 1 (sub_157AD pre-increments it).
            uint32_t tick = 0;
            const uint32_t off = (++tick_index_ & 0x3F) * 4;
            std::memcpy(&tick, image_ + (0x56F18 - kImageBase) + off, 4);
            if (tick == 0) tick = 512;
            tick = std::min<uint32_t>(tick, 4096);
            pending_pcm_.assign(static_cast<size_t>(tick) * 2, 0);
            drain();
            render_cmd7(pending_pcm_.data(), static_cast<int>(tick));
            pending_pos_ = 0;
            debug_frames_ += static_cast<uint64_t>(tick);
            if (std::getenv("SXG_DUMP_VOICES") != nullptr &&
                (tick_index_ % 2) == 0 && tick_index_ <= 130) {
                uint32_t eng = 0;
                std::memcpy(&eng, image_ + (0x57390 - kImageBase), 4);
                if (eng != 0) {
                    for (int slot = 0; slot < 8; ++slot) {
                        uint32_t active = 0;
                        std::memcpy(&active, reinterpret_cast<void*>(eng + 0x6E070),
                                     sizeof(active));
                        if ((active & (1u << slot)) == 0) continue;
                        uint32_t vptr = 0;
                        std::memcpy(&vptr, reinterpret_cast<void*>(eng + 0x6B030 + 4 * slot),
                                    sizeof(vptr));
                        if (vptr == 0) continue;
                        const uint8_t* v = reinterpret_cast<const uint8_t*>(vptr);
                        auto u32 = [&](int off) {
                            uint32_t value = 0;
                            std::memcpy(&value, v + off, 4);
                            return value;
                        };
                        std::fprintf(stderr,
                            "OV slot=%d block=%u frame=%llu flags=%08x pos=%08x end=%08x anchor=%08x "
                            "f64=%08x f264=%08x f268=%08x f280=%08x f292=%08x "
                            "f72=%08x f124=%08x f68=%08x f260=%08x f332=%08x f336=%08x "
                            "f76=%08x f140=%08x f312=%08x f316=%08x f104=%08x f108=%08x f112=%08x f116=%08x f128=%08x f132=%08x f136=%08x\n",
                            slot, tick_index_, static_cast<unsigned long long>(debug_frames_),
                            u32(24), u32(32), u32(44), u32(48),
                            u32(64), u32(264), u32(268), u32(280), u32(292),
                            u32(72), u32(124), u32(68), u32(260), u32(332), u32(336),
                            u32(76), u32(140), u32(312), u32(316), u32(104), u32(108), u32(112), u32(116),
                            u32(128), u32(132), u32(136));
                    }
                }
            }
        }
        const size_t avail = pending_pcm_.size() / 2 - pending_pos_;
        const size_t take = std::min<size_t>(avail, static_cast<size_t>(frames) - out_pos);
        std::memcpy(pcm + out_pos * 2, pending_pcm_.data() + pending_pos_ * 2,
                    take * 2 * sizeof(int16_t));
        pending_pos_ += take;
        out_pos += take;
    }
}

void OriginalEngine::render_with_bus(int16_t* pcm, int frames,
                                     int16_t* external_bus) {
    if (frames <= 0 || pcm == nullptr) {
        return;
    }
    if (external_bus == nullptr) {
        render(pcm, frames);
        return;
    }
    if (frames > kExternalBusFrames) {
        throw std::runtime_error(
            "external four-plane bus render exceeds 2048 frames");
    }
    const int padded = (frames + 15) & ~15;
    std::vector<int16_t> padded_pcm;
    int16_t* output = pcm;
    if (padded != frames) {
        padded_pcm.assign(static_cast<size_t>(padded) * 2, 0);
        output = padded_pcm.data();
    }
    std::memset(output, 0,
                static_cast<size_t>(padded) * 2 * sizeof(int16_t));
    struct Descriptor {
        uint32_t values[6];
    } descriptor{};
    descriptor.values[0] = 0;
    descriptor.values[1] = static_cast<uint32_t>(padded);
    descriptor.values[2] = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(external_bus));
    descriptor.values[3] = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(output));
    descriptor.values[4] = 0;
    descriptor.values[5] = 0;
    drain();
    (void)cmd(20, 0, static_cast<uint32_t>(
                           reinterpret_cast<uintptr_t>(&descriptor)));
    if (output != pcm) {
        std::memcpy(pcm, output,
                    static_cast<size_t>(frames) * 2 * sizeof(int16_t));
    }
}
}  // namespace sxg
