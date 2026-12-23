#include "sxg_driver.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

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
    install_cpu_override();
#if defined(_M_IX86)
    // Unicorn starts with the x87 control word at 0x037F (64-bit precision,
    // round-to-nearest). Match it so the original x87 DSP path is bit-exact.
    const unsigned short x87_cw = 0x037F;
    __asm fldcw word ptr [x87_cw];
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

void OriginalEngine::install_cpu_override() {
    // sub_1618F is the original CPU/x87 mode probe. The real driver chooses
    // mode 1 on an x87 host; the Python harness hooks it to force that mode.
    // Patch the entry here with an equivalent return-8 stub.
    std::vector<uint8_t> stub = {
        0x8B, 0x44, 0x24, 0x04,                   // mov eax, [esp+4] (a1)
        0x8B, 0x4C, 0x24, 0x08,                   // mov ecx, [esp+8] (a2)
        0x85, 0xC9,                               // test ecx, ecx
        0x74, 0x26,                               // jz zero
        0xC7, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // [57394]=0
        0xC7, 0x05, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, // [57238]=1
        0xC7, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // [5739C]=0
        0xB8, 0x01, 0x00, 0x00, 0x00,             // mov eax, 1
        0xC2, 0x08, 0x00,                         // ret 8
        0x83, 0xF8, 0x01,                         // zero: cmp eax, 1
        0x75, 0x12,                               // jne ret0
        0xC7, 0x05, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, // [57238]=1
        0xB8, 0x01, 0x00, 0x00, 0x00,             // mov eax, 1
        0xC2, 0x08, 0x00,                         // ret 8
        0x31, 0xC0,                               // ret0: xor eax, eax
        0xC2, 0x08, 0x00                          // ret 8
    };
    auto put32 = [&](size_t off, uint32_t value) {
        std::memcpy(stub.data() + off, &value, 4);
    };
    const uint32_t rva_57394 = 0x47394;
    const uint32_t rva_57238 = 0x47238;
    const uint32_t rva_5739c = 0x4739c;
    put32(14, image_base_ + rva_57394);
    put32(24, image_base_ + rva_57238);
    put32(34, image_base_ + rva_5739c);
    put32(57, image_base_ + rva_57238);
    std::memcpy(image_ + 0x618F, stub.data(), stub.size());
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
    const uint32_t metadata_ptr = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(metadata_.data()));
    if (cmd17(0x14, metadata_ptr) != 0) {
        throw std::runtime_error("metadata load failed");
    }
    const uint32_t wave_ptr = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(wave_.data()));
    if (cmd(30, wave_ptr, static_cast<uint32_t>(wave_.size())) != 0) {
        throw std::runtime_error("wave ROM load failed");
    }
    for (int sub : {0x20, 0x40, 0x50, 0x05}) {
        cmd17(sub, 0);
    }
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
    cmd(4, 3, 1);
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
}

void OriginalEngine::render(int16_t* pcm, int frames) {
    if (frames <= 0 || pcm == nullptr) {
        return;
    }
    std::memset(pcm, 0, static_cast<size_t>(frames) * 2 * sizeof(int16_t));
    // The normal API drains/updates the engine before each command-7 render.
    // Without this per-block command-17(0), work-item state transitions that
    // apply NRPN-derived decay/release values are never ticked.
    drain();
    const int padded = (frames + 15) & ~15;
    if (padded != frames) {
        std::vector<int16_t> tmp(static_cast<size_t>(padded) * 2, 0);
        const uint32_t tmp_ptr = static_cast<uint32_t>(
            reinterpret_cast<uintptr_t>(tmp.data()));
        cmd(7, tmp_ptr, static_cast<uint32_t>(padded));
        std::memcpy(pcm, tmp.data(),
                    static_cast<size_t>(frames) * 2 * sizeof(int16_t));
        return;
    }
    const uint32_t ptr = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(pcm));
    cmd(7, ptr, static_cast<uint32_t>(frames));
}

}  // namespace sxg
