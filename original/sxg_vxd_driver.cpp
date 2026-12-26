#include "sxg_vxd_driver.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifdef _WIN32
#include <windows.h>
#endif

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "sxg_le_image.hpp"

namespace sxg {

#if defined(_WIN32) && (defined(_M_IX86) || defined(__i386__))

namespace {

constexpr uint32_t kDdbOffset = 0xC0C58;
constexpr uint32_t kDdbNameOffset = 0xC0C64;
constexpr uint32_t kDdbCtlOffset = 0xC0C70;  // DDB + 0x18
constexpr uint32_t kDdbPmCtlOffset = 0xC0C78;  // DDB + 0x20
constexpr uint32_t kCmdDispatchOffset = 0xA6850;
constexpr uint32_t kCmd2425Offset = 0xA66EC;
constexpr uint32_t kEffectTypeOffset = 0xA83D3;
constexpr uint32_t kEffectEnableOffset = 0xA84FB;
constexpr uint32_t kPnpRegisterOffset = 0xCD240;
constexpr uint32_t kSysTimeSite = 0xA6037;
constexpr uint32_t kRealTimeSite = 0xA60A8;
constexpr uint32_t kHeapAllocSite = 0xA63AB;
constexpr uint32_t kHeapFreeSite = 0xA63EF;
constexpr uint32_t kMmDevLdrSite = 0xCD2C8;
constexpr size_t kMaxSysExLength = 0x27FDu;  // 10237 bytes
constexpr uint64_t kTimeStep = 10000;

using CmdFn = uint32_t(__cdecl*)(uint32_t, uint32_t, uint32_t);
using PairArgFn = uint32_t(__cdecl*)(uint32_t, uint32_t);

std::vector<uint8_t> readFileBytes(const std::string& path) {
    std::ifstream input(path, std::ios::binary | std::ios::ate);
    if (!input) {
        throw std::runtime_error("cannot open " + path);
    }
    const std::streamoff end = input.tellg();
    if (end <= 0) {
        throw std::runtime_error("empty file " + path);
    }
    std::vector<uint8_t> data(static_cast<size_t>(end));
    input.seekg(0);
    input.read(reinterpret_cast<char*>(data.data()), end);
    if (!input) {
        throw std::runtime_error("cannot read " + path);
    }
    return data;
}

uint16_t readU16(const uint8_t* bytes) {
    return static_cast<uint16_t>(bytes[0]) |
           (static_cast<uint16_t>(bytes[1]) << 8);
}

uint32_t readU32(const uint8_t* bytes) {
    return static_cast<uint32_t>(bytes[0]) |
           (static_cast<uint32_t>(bytes[1]) << 8) |
           (static_cast<uint32_t>(bytes[2]) << 16) |
           (static_cast<uint32_t>(bytes[3]) << 24);
}

uint32_t pointer32(const void* pointer, const char* what) {
    const uintptr_t value = reinterpret_cast<uintptr_t>(pointer);
    if (value > std::numeric_limits<uint32_t>::max()) {
        throw std::runtime_error(std::string(what) + " is not a 32-bit address");
    }
    return static_cast<uint32_t>(value);
}

}  // namespace

struct VxDEngine::Impl {
    using EffectFn = uint32_t(__cdecl*)(uint32_t, uint32_t);

    std::unique_ptr<LeImage> image;
    uint8_t* base = nullptr;
    size_t image_size = 0;
    PVOID exception_handler = nullptr;
    bool loaded = false;
    bool configured = false;
    bool engine_created = false;
    uint64_t system_time = 0x100000;
    uint64_t real_time = 0x100000;
    std::vector<uint8_t> metadata;
    std::vector<uint8_t> wave;
    std::vector<uint8_t> long_buf;
    std::array<uint8_t, 8> long_header{};
    std::vector<int16_t> scratch;

    static Impl* current;

    ~Impl() { cleanup(); }

    static LONG CALLBACK handleException(PEXCEPTION_POINTERS info) {
        if (info == nullptr || info->ExceptionRecord == nullptr ||
            info->ContextRecord == nullptr) {
            return EXCEPTION_CONTINUE_SEARCH;
        }
        const DWORD code = info->ExceptionRecord->ExceptionCode;
        const uint32_t eip =
            static_cast<uint32_t>(info->ContextRecord->Eip);
        Impl* const runtime = current;
        const bool in_image =
            runtime != nullptr && runtime->base != nullptr &&
            eip >= reinterpret_cast<uintptr_t>(runtime->base) &&
            eip < reinterpret_cast<uintptr_t>(runtime->base) +
                      runtime->image_size;
        if (code == EXCEPTION_PRIV_INSTRUCTION && in_image) {
            const uint8_t* const instruction =
                reinterpret_cast<const uint8_t*>(
                    static_cast<uintptr_t>(eip));
            const size_t remaining =
                runtime->image_size -
                static_cast<size_t>(
                    eip - reinterpret_cast<uintptr_t>(runtime->base));
            if (remaining >= 1 &&
                (*instruction == 0xFA || *instruction == 0xFB)) {
                // cli/sti. The VxD uses them only as short critical-section
                // wrappers; the host is single-threaded for engine calls.
                info->ContextRecord->Eip += 1;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            if (remaining >= 2 && instruction[0] == 0x0F &&
                instruction[1] == 0x06) {
                // clts in the FPU critical-section guard.
                info->ContextRecord->Eip += 2;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            if (remaining >= 3 && instruction[0] == 0x0F &&
                instruction[1] == 0x20 && instruction[2] == 0xC0) {
                // mov eax, cr0. The VxD only inspects the CR0.TS bit before
                // clts and restores it after the FPU section; report TS=0.
                info->ContextRecord->Eax = 0;
                info->ContextRecord->Eip += 3;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            if (remaining >= 3 && instruction[0] == 0x0F &&
                instruction[1] == 0x22 && instruction[2] == 0xC0) {
                // mov cr0, eax. The corresponding read returned TS=0, so this
                // restore write is a no-op in user mode.
                info->ContextRecord->Eip += 3;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
        }
        if (in_image) {
            const size_t offset = static_cast<size_t>(
                eip - reinterpret_cast<uintptr_t>(runtime->base));
            std::fprintf(stderr,
                         "sxg VxD exception code=0x%08lx eip=0x%08lx "
                         "image_offset=0x%zx fault=%08lx eax=%08lx "
                         "edi=%08lx esi=%08lx ecx=%08lx\n",
                         static_cast<unsigned long>(code),
                         static_cast<unsigned long>(eip), offset,
                         info->ExceptionRecord->NumberParameters >= 2
                             ? static_cast<unsigned long>(
                                   info->ExceptionRecord->ExceptionInformation[1])
                             : 0ul,
                         static_cast<unsigned long>(info->ContextRecord->Eax),
                         static_cast<unsigned long>(info->ContextRecord->Edi),
                         static_cast<unsigned long>(info->ContextRecord->Esi),
                         static_cast<unsigned long>(info->ContextRecord->Ecx));
        } else {
            std::fprintf(stderr,
                         "sxg VxD exception code=0x%08lx eip=0x%08lx "
                         "image_offset=outside\n",
                         static_cast<unsigned long>(code),
                         static_cast<unsigned long>(eip));
        }
        std::fflush(stderr);
        return EXCEPTION_CONTINUE_SEARCH;
    }

    static uint64_t __cdecl getSystemTime() {
        if (current == nullptr) {
            return 0;
        }
        current->system_time += kTimeStep;
        return current->system_time;
    }

    static uint64_t __cdecl getRealTime() {
        if (current == nullptr) {
            return 0;
        }
        current->real_time += kTimeStep;
        return current->real_time;
    }

    static uint32_t __cdecl heapAllocate(uint32_t size, uint32_t) {
        const SIZE_T allocation = size == 0 ? 1u : size;
        void* const memory =
            ::HeapAlloc(::GetProcessHeap(), HEAP_ZERO_MEMORY, allocation);
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(memory));
    }

    static uint32_t __cdecl heapFree(uint32_t pointer, uint32_t) {
        if (pointer == 0) {
            return 1;
        }
        return ::HeapFree(::GetProcessHeap(), 0,
                          reinterpret_cast<void*>(
                              static_cast<uintptr_t>(pointer)))
                   ? 1u
                   : 0u;
    }

    uint32_t cmd(uint32_t command, uint32_t arg1 = 0,
                 uint32_t arg2 = 0) {
        if (base == nullptr) {
            throw std::runtime_error("VxD image is not mapped");
        }
        if (command == 24) {
            return reinterpret_cast<CmdFn>(base + kCmd2425Offset)(1, 0, 0);
        }
        if (command == 25) {
            return reinterpret_cast<CmdFn>(base + kCmd2425Offset)(0, 0, 0);
        }
        return reinterpret_cast<CmdFn>(base + kCmdDispatchOffset)(
            command, arg1, arg2);
    }

    uint32_t cmd17(uint32_t subcommand, uint32_t arg = 0) {
        return cmd(17, subcommand, arg);
    }

    uint32_t setEffectTypes(uint32_t packed) {
        return reinterpret_cast<EffectFn>(base + kEffectTypeOffset)(
            0xFFu, packed);
    }

    uint32_t setEffectEnabled(uint32_t slot, bool enabled) {
        return reinterpret_cast<EffectFn>(base + kEffectEnableOffset)(
            slot, enabled ? 1u : 0u);
    }

    void patchCall(uint32_t offset, uintptr_t shim, const char* name) {
        if (offset > image_size || image_size - offset < 6) {
            throw std::runtime_error(
                "unsupported VxD image: service site outside image");
        }
        uint8_t* const site = base + offset;
        if (site[0] != 0xCD || site[1] != 0x20) {
            throw std::runtime_error(
                std::string("unsupported VxD image: unexpected service "
                            "call at ") +
                std::string(name));
        }
        const uintptr_t site_address = reinterpret_cast<uintptr_t>(site);
        const intptr_t delta =
            static_cast<intptr_t>(shim) -
            static_cast<intptr_t>(site_address + 5);
        if (delta < std::numeric_limits<int32_t>::min() ||
            delta > std::numeric_limits<int32_t>::max()) {
            throw std::runtime_error(
                "VxD shim address is outside rel32 range");
        }
        site[0] = 0xE8;
        const int32_t relative = static_cast<int32_t>(delta);
        std::memcpy(site + 1, &relative, sizeof(relative));
        site[5] = 0x90;
    }

    void patchNops(uint32_t offset, const char* name) {
        if (offset > image_size || image_size - offset < 6) {
            throw std::runtime_error(
                "unsupported VxD image: service site outside image");
        }
        uint8_t* const site = base + offset;
        if (site[0] != 0xCD || site[1] != 0x20) {
            throw std::runtime_error(
                std::string("unsupported VxD image: unexpected service "
                            "call at ") +
                std::string(name));
        }
        std::memset(site, 0x90, 6);
    }

    void patchServices() {
        patchCall(kSysTimeSite,
                  reinterpret_cast<uintptr_t>(&Impl::getSystemTime),
                  "Get_System_Time");
        patchCall(kRealTimeSite,
                  reinterpret_cast<uintptr_t>(&Impl::getRealTime),
                  "VTD_Get_Real_Time");
        patchCall(kHeapAllocSite,
                  reinterpret_cast<uintptr_t>(&Impl::heapAllocate),
                  "_HeapAllocate");
        patchCall(kHeapFreeSite,
                  reinterpret_cast<uintptr_t>(&Impl::heapFree),
                  "_HeapFree");
        patchNops(kMmDevLdrSite, "MMDEVLDR");
        ::FlushInstructionCache(::GetCurrentProcess(), base, image_size);
    }

    void initialize(const std::string& path) {
        image = std::make_unique<LeImage>(path);
        base = image->base();
        image_size = image->size();
        if (base == nullptr || image_size < kDdbPmCtlOffset + 4) {
            throw std::runtime_error(
                "unsupported original VxD image: truncated image");
        }
        if (std::memcmp(base + kDdbNameOffset, "VTG     ", 8) != 0) {
            throw std::runtime_error(
                "unsupported original VxD image: missing VTG DDB");
        }
        // DDB ctrl/pm fields are internal fixups, so after relocation they
        // hold absolute addresses within the mapped image rather than offsets.
        const uint32_t ctl = readU32(base + kDdbCtlOffset);
        const uint32_t pm_ctl = readU32(base + kDdbPmCtlOffset);
        const uintptr_t image_begin = reinterpret_cast<uintptr_t>(base);
        const uintptr_t image_end = image_begin + image_size;
        if (static_cast<uintptr_t>(ctl) < image_begin ||
            static_cast<uintptr_t>(ctl) >= image_end ||
            static_cast<uintptr_t>(pm_ctl) < image_begin ||
            static_cast<uintptr_t>(pm_ctl) >= image_end) {
            throw std::runtime_error(
                "unsupported original VxD image: control entry outside image");
        }
        exception_handler =
            ::AddVectoredExceptionHandler(1, &Impl::handleException);
        if (exception_handler == nullptr) {
            throw std::runtime_error("cannot install VxD exception handler");
        }
        patchServices();
        current = this;
        loaded = true;
    }

    void configure(const std::string& metadata_path,
                   const std::string& wave_path, int rate_hz,
                   int polyphony, int cpu_limit, bool reverb, bool chorus,
                   bool variation) {
        if (!loaded) {
            throw std::runtime_error("VxD not loaded");
        }
        if (configured) {
            throw std::runtime_error("VxD engine already configured");
        }
        if (rate_hz != 11025 && rate_hz != 22050 && rate_hz != 44100) {
            throw std::runtime_error("unsupported sample rate");
        }
        metadata = readFileBytes(metadata_path);
        wave = readFileBytes(wave_path);
        if (wave.size() > std::numeric_limits<uint32_t>::max()) {
            throw std::runtime_error("wave ROM is too large for VxD");
        }
        const uint32_t metadata_pointer =
            pointer32(metadata.data(), "metadata buffer");
        const uint32_t wave_pointer = pointer32(wave.data(), "wave buffer");

        // XGDRIVEROPEN sends command 17/0x50 before engine creation. The VxD
        // reset paths reached from 17/0x40 use the table pointer initialized
        // here, so establish it before any reset subcommand.
        cmd17(0x50, 0);

        uint32_t rc = cmd(2);
        if (rc != 0) {
            // Direct command playback normally does not need PnP registration.
            // Try the registered device path once if command 2 refused.
            reinterpret_cast<PairArgFn>(base + kPnpRegisterOffset)(0, 2);
            rc = cmd(2);
        }
        if (rc != 0) {
            throw std::runtime_error("VxD engine init command 2 failed");
        }
        engine_created = true;

        rc = cmd17(0x14, metadata_pointer);
        if (rc != 0) {
            throw std::runtime_error("VxD metadata load failed");
        }
        rc = cmd(30, wave_pointer, static_cast<uint32_t>(wave.size()));
        if (rc != 0) {
            throw std::runtime_error("VxD wave ROM load failed");
        }

        for (const uint32_t subcommand :
             {0x20u, 0x40u, 0x50u, 0x05u}) {
            cmd17(subcommand, 0);
        }
        cmd(29);
        cmd(24);
        cmd(22);
        if (rate_hz != 22050) {
            cmd(5, static_cast<uint32_t>(rate_hz));
        }
        const bool effects_on = reverb || chorus || variation;
        cmd(4, 0x398, effects_on ? 1u : 0u);
        cmd(4, 3, 1);
        if (effects_on) {
            // Command 4/0x398 only arms effect slot 0. Arm all three effect
            // type lanes as the WDM initialization path does (0x01010001),
            // then apply the individual enable bits directly.
            setEffectTypes(0x01010001u);
            setEffectEnabled(0, reverb);
            setEffectEnabled(1, chorus);
            setEffectEnabled(2, variation);
        }
        cmd(4, 5, static_cast<uint32_t>(cpu_limit));
        cmd17(0x30, static_cast<uint32_t>(polyphony));
        cmd17(0, 0);
        configured = true;
    }

    void pushShort(uint8_t status, uint8_t d1, uint8_t d2) {
        if (!configured) {
            throw std::runtime_error("VxD engine not configured");
        }
        const uint32_t packed =
            static_cast<uint32_t>(status) |
            (static_cast<uint32_t>(d1) << 8) |
            (static_cast<uint32_t>(d2) << 16);
        uint32_t rc = cmd17(0x60, packed);
        if (rc == 67) {
            // The VxD queue occupancy is word_C00C3574; 67 means the
            // 0x2800-byte event ring is full. Drain the queued prefix and
            // retry so event order (including interleaved SysEx) is preserved.
            cmd17(0, 0);
            rc = cmd17(0x60, packed);
        }
        if (rc != 0) {
            throw std::runtime_error(
                "VxD MIDI short event rejected (code " +
                std::to_string(rc) + ")");
        }
    }

    void pushLong(const std::vector<uint8_t>& data) {
        if (!configured) {
            throw std::runtime_error("VxD engine not configured");
        }
        if (data.size() > kMaxSysExLength) {
            throw std::runtime_error(
                "SysEx too long for VxD (max 10237 bytes)");
        }
        long_buf.assign(data.begin(), data.end());
        if (long_buf.empty()) {
            long_buf.push_back(0);
        }
        const uint32_t data_pointer =
            pointer32(long_buf.data(), "SysEx buffer");
        const uint32_t length = static_cast<uint32_t>(data.size());
        std::memcpy(long_header.data(), &data_pointer, 4);
        std::memcpy(long_header.data() + 4, &length, 4);
        const uint32_t header_pointer =
            pointer32(long_header.data(), "SysEx header");
        uint32_t rc = cmd17(0x61, header_pointer);
        if (rc == 67) {
            // Queue-full is transient here; the absolute size limit was
            // checked above before submitting the header.
            cmd17(0, 0);
            rc = cmd17(0x61, header_pointer);
        }
        if (rc != 0) {
            throw std::runtime_error(
                "VxD MIDI long event rejected (code " +
                std::to_string(rc) + ")");
        }
    }

    void render(int16_t* pcm, int frames) {
        if (!configured) {
            throw std::runtime_error("VxD engine not configured");
        }
        if (frames <= 0 || pcm == nullptr) {
            return;
        }
        const int64_t padded64 =
            (static_cast<int64_t>(frames) + 15) & ~int64_t{15};
        if (padded64 > std::numeric_limits<int>::max()) {
            throw std::runtime_error("render block is too large");
        }
        const int padded = static_cast<int>(padded64);
        scratch.assign(static_cast<size_t>(padded) * 2, 0);
        cmd17(0, 0);
        const uint32_t scratch_pointer =
            pointer32(scratch.data(), "render buffer");
        cmd(7, scratch_pointer, static_cast<uint32_t>(padded));
        std::memcpy(pcm, scratch.data(),
                    static_cast<size_t>(frames) * 2 * sizeof(int16_t));
    }

    void cleanup() noexcept {
        if (engine_created && base != nullptr) {
            try {
                (void)cmd(3);
            } catch (...) {
            }
            engine_created = false;
        }
        if (exception_handler != nullptr) {
            ::RemoveVectoredExceptionHandler(exception_handler);
            exception_handler = nullptr;
        }
        if (current == this) {
            current = nullptr;
        }
        image.reset();
        base = nullptr;
        image_size = 0;
        loaded = false;
        configured = false;
    }
};

VxDEngine::Impl* VxDEngine::Impl::current = nullptr;

VxDEngine::VxDEngine() = default;
VxDEngine::~VxDEngine() = default;

void VxDEngine::load(const std::string& vxd_path) {
    if (impl_ != nullptr && impl_->loaded) {
        throw std::runtime_error("VxD already loaded");
    }
    auto implementation = std::make_unique<Impl>();
    implementation->initialize(vxd_path);
    impl_ = std::move(implementation);
}

void VxDEngine::configure(const std::string& metadata_path,
                          const std::string& wave_path, int rate_hz,
                          int polyphony, int cpu_limit, bool reverb,
                          bool chorus, bool variation) {
    if (impl_ == nullptr) {
        throw std::runtime_error("VxD not loaded");
    }
    impl_->configure(metadata_path, wave_path, rate_hz, polyphony, cpu_limit,
                     reverb, chorus, variation);
}

void VxDEngine::push_short(uint8_t status, uint8_t d1, uint8_t d2) {
    if (impl_ == nullptr) {
        throw std::runtime_error("VxD not configured");
    }
    impl_->pushShort(status, d1, d2);
}

void VxDEngine::push_long(const std::vector<uint8_t>& data) {
    if (impl_ == nullptr) {
        throw std::runtime_error("VxD not configured");
    }
    impl_->pushLong(data);
}

void VxDEngine::render(int16_t* pcm, int frames) {
    if (impl_ == nullptr) {
        throw std::runtime_error("VxD not configured");
    }
    impl_->render(pcm, frames);
}

void VxDEngine::render_with_bus(int16_t* pcm, int frames,
                                int16_t* external_bus) {
    if (impl_ == nullptr) {
        throw std::runtime_error("VxD not configured");
    }
    if (frames <= 0 || pcm == nullptr) {
        return;
    }
    if (external_bus == nullptr) {
        impl_->render(pcm, frames);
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
    uint32_t descriptor[6] = {
        0,
        static_cast<uint32_t>(padded),
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(external_bus)),
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(output)),
        0,
        0,
    };
    impl_->cmd17(0, 0);
    (void)impl_->cmd(20, 0, static_cast<uint32_t>(
                                  reinterpret_cast<uintptr_t>(descriptor)));
    if (output != pcm) {
        std::memcpy(pcm, output,
                    static_cast<size_t>(frames) * 2 * sizeof(int16_t));
    }
}

#else

struct VxDEngine::Impl {};

VxDEngine::VxDEngine() = default;
VxDEngine::~VxDEngine() = default;

void VxDEngine::load(const std::string&) {
    throw std::runtime_error("VxD playback requires 32-bit Windows");
}

void VxDEngine::configure(const std::string&, const std::string&, int, int,
                          int, bool, bool, bool) {
    throw std::runtime_error("VxD playback requires 32-bit Windows");
}

void VxDEngine::push_short(uint8_t, uint8_t, uint8_t) {
    throw std::runtime_error("VxD playback requires 32-bit Windows");
}

void VxDEngine::push_long(const std::vector<uint8_t>&) {
    throw std::runtime_error("VxD playback requires 32-bit Windows");
}

void VxDEngine::render(int16_t*, int) {
    throw std::runtime_error("VxD playback requires 32-bit Windows");
}

void VxDEngine::render_with_bus(int16_t*, int, int16_t*) {
    throw std::runtime_error("VxD playback requires 32-bit Windows");
}

#endif

}  // namespace sxg
