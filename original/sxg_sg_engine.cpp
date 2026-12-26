#include "sxg_sg_engine.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifdef _WIN32
#include <windows.h>
#endif

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>

#include "sxg_le_image.hpp"

namespace sxg {

#if defined(_WIN32) && (defined(_M_IX86) || defined(__i386__))

namespace {

constexpr uintptr_t kSgImageBase = 0x20000000u;
constexpr uint32_t kControlDispatcherOffset = 0x21E;
constexpr uint32_t kSgDispatcherOffset = 0x1419F8;
constexpr uint32_t kVfmOpenOffset = 0x143699;
constexpr uint32_t kVfmCloseOffset = 0x1437D5;
constexpr uint32_t kProcessEventsOffset = 0x142109;
constexpr uint32_t kAcceptsMidiChannelOffset = 0x15064E;
constexpr uint32_t kSgEnableOffset = 0x14911D;
constexpr uint32_t kRenderHostBridgeOffset = 0x1460F9;
constexpr uint32_t kOutputPlaneSelectorOffset = 0x153BFD;
constexpr uint32_t kStartupPatchOffset = 0x1533C8;
constexpr std::array<uint8_t, 4> kStartupPatchOriginal{0x80, 0x65, 0xFC, 0x00};
constexpr std::array<uint8_t, 4> kStartupPatchCorrected{0xC6, 0x45, 0xFC, 0x01};
constexpr uint32_t kFpuGuardStartOffset = 0x143573;
constexpr uint32_t kFpuGuardEndOffset = 0x1435DF;
constexpr uint32_t kRingCliOffset = 0x1422EF;
constexpr uint32_t kRingStiOffset = 0x14230E;
constexpr uint32_t kVmmHeapAllocate = 0x0001804Fu;
constexpr uint32_t kVmmHeapFree = 0x00018051u;
constexpr uint32_t kOutputPlaneStrideSamples = 0x1000;
constexpr uint32_t kNativeQuantumFrames = 256;
constexpr int kMaxRenderFrames = 2048;

uint32_t callControl(uint8_t* base, uint32_t operation) {
    using Fn = uint32_t(__cdecl*)(uint32_t, uint32_t, uint32_t, uint32_t);
    return reinterpret_cast<Fn>(base + kControlDispatcherOffset)(
        operation, 0, 0, 0);
}

uint32_t callSg(uint8_t* base, uint32_t operation, uint32_t arg1,
                uint32_t arg2) {
    using Fn = uint32_t(__cdecl*)(uint32_t, uint32_t, uint32_t);
    return reinterpret_cast<Fn>(base + kSgDispatcherOffset)(
        operation, arg1, arg2);
}

uint32_t callUnary(uint8_t* base, uint32_t offset, uint32_t value) {
    using Fn = uint32_t(__cdecl*)(uint32_t);
    return reinterpret_cast<Fn>(base + offset)(value);
}

uint32_t callNoArguments(uint8_t* base, uint32_t offset) {
    using Fn = uint32_t(__cdecl*)();
    return reinterpret_cast<Fn>(base + offset)();
}

uint32_t callHostRender(uint8_t* base, int16_t* output, uint32_t frames) {
    struct HostState {
        uint32_t reserved;
        uint32_t active;
    } state{0, 1};
    struct RenderRequest {
        uint32_t reserved;
        uint32_t frames;
        uint32_t reserved2;
        uint32_t output;
        uint32_t completed;
    } request{0, frames, 0,
              static_cast<uint32_t>(reinterpret_cast<uintptr_t>(output)), 0};
    using Fn = uint32_t(__cdecl*)(HostState*, RenderRequest*);
    return reinterpret_cast<Fn>(base + kRenderHostBridgeOffset)(&state,
                                                                &request);
}

}  // namespace

struct SgEngine::Impl {
    std::unique_ptr<LeImage> image;
    uint8_t* base = nullptr;
    size_t image_size = 0;
    PVOID exception_handler = nullptr;
    bool loaded = false;
    bool initialized = false;
    bool controls_initialized = false;
    bool audio_open = false;
    uint32_t sample_rate = 0;
    std::array<int16_t, kOutputPlaneStrideSamples * 4> native_planes{};

    static Impl* current;

    ~Impl() { cleanup(); }

    static LONG CALLBACK handleException(PEXCEPTION_POINTERS info) {
        if (info == nullptr || info->ExceptionRecord == nullptr ||
            info->ContextRecord == nullptr) {
            return EXCEPTION_CONTINUE_SEARCH;
        }
        Impl* const runtime = current;
        if (runtime == nullptr || runtime->base == nullptr) {
            return EXCEPTION_CONTINUE_SEARCH;
        }
        const DWORD code = info->ExceptionRecord->ExceptionCode;
        CONTEXT* const context = info->ContextRecord;
        const uint32_t eip = static_cast<uint32_t>(context->Eip);
        const uint32_t base =
            static_cast<uint32_t>(reinterpret_cast<uintptr_t>(runtime->base));
        if (eip < base || eip >= base + runtime->image_size) {
            return EXCEPTION_CONTINUE_SEARCH;
        }
        const uint32_t offset = eip - base;
        const uint8_t* const instruction =
            reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(eip));
        const bool fpu_guard = offset >= kFpuGuardStartOffset &&
                               offset < kFpuGuardEndOffset;
        const bool ring_guard = offset == kRingCliOffset ||
                                offset == kRingStiOffset;
        if (code == EXCEPTION_PRIV_INSTRUCTION && (fpu_guard || ring_guard)) {
            if (instruction[0] == 0xFA || instruction[0] == 0xFB) {
                ++context->Eip;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            if (instruction[0] == 0x0F && instruction[1] == 0x20 &&
                instruction[2] == 0xC0) {
                context->Eax = 0;
                context->Eip += 3;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            if (instruction[0] == 0x0F && instruction[1] == 0x06) {
                context->Eip += 2;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            if (instruction[0] == 0x0F && instruction[1] == 0x22 &&
                instruction[2] == 0xC0) {
                context->Eip += 3;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
        }
        if ((code == EXCEPTION_ACCESS_VIOLATION ||
             code == EXCEPTION_PRIV_INSTRUCTION || code == EXCEPTION_ILLEGAL_INSTRUCTION) &&
            instruction[0] == 0xCD && instruction[1] == 0x20) {
            uint32_t service = 0;
            std::memcpy(&service, instruction + 2, sizeof(service));
            const uint32_t* const stack =
                reinterpret_cast<const uint32_t*>(
                    static_cast<uintptr_t>(context->Esp));
            if (service == kVmmHeapAllocate) {
                const uint32_t requested = stack[1] == 0 ? 1u : stack[1];
                void* const memory = ::HeapAlloc(
                    ::GetProcessHeap(), HEAP_ZERO_MEMORY, requested);
                context->Eax = static_cast<uint32_t>(
                    reinterpret_cast<uintptr_t>(memory));
                context->Eip = stack[0];
                context->Esp += sizeof(uint32_t);
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            if (service == kVmmHeapFree) {
                context->Eax = ::HeapFree(
                    ::GetProcessHeap(), 0,
                    reinterpret_cast<void*>(
                        static_cast<uintptr_t>(stack[1])))
                                   ? 1u
                                   : 0u;
                context->Eip = stack[0];
                context->Esp += sizeof(uint32_t);
                return EXCEPTION_CONTINUE_EXECUTION;
            }
        }
        std::fprintf(stderr,
                     "sxg SG exception code=0x%08lx eip=0x%08lx offset=0x%08x\n",
                     static_cast<unsigned long>(code),
                     static_cast<unsigned long>(eip), offset);
        std::fflush(stderr);
        return EXCEPTION_CONTINUE_SEARCH;
    }

    void open(uint32_t rate) {
        if (rate != 44100) {
            throw std::runtime_error("SG VxD supports only 44100 Hz");
        }
        if (callUnary(base, kVfmOpenOffset, rate) != 0) {
            throw std::runtime_error("SG audio open failed");
        }
        callSg(base, 17, 5, 0);
        callSg(base, 17, 0x20, 0);
        callUnary(base, kSgEnableOffset, 1);
        sample_rate = rate;
        audio_open = true;
    }

    void cleanup() noexcept {
        if (!loaded && base == nullptr && exception_handler == nullptr &&
            !audio_open && !controls_initialized) {
            return;
        }
        if (audio_open && base != nullptr) {
            callUnary(base, kSgEnableOffset, 0);
            callSg(base, 17, 0x40, 0);
            callNoArguments(base, kVfmCloseOffset);
            audio_open = false;
        }
        if (controls_initialized && base != nullptr) {
            callControl(base, 28);
            controls_initialized = false;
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
        initialized = false;
    }

    void sendShort(uint8_t status, uint8_t d1, uint8_t d2) {
        if (!initialized) {
            throw std::runtime_error("SG VxD not initialized");
        }
        const uint32_t packed =
            static_cast<uint32_t>(status) |
            (static_cast<uint32_t>(d1) << 8) |
            (static_cast<uint32_t>(d2) << 16);
        callSg(base, 17, 0x60, packed);
        callNoArguments(base, kProcessEventsOffset);
    }

    void sendLong(const std::vector<uint8_t>& data) {
        if (!initialized) {
            throw std::runtime_error("SG VxD not initialized");
        }
        struct LongMessage {
            uint32_t data;
            uint32_t size;
        } message{
            static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data.data())),
            static_cast<uint32_t>(data.size()),
        };
        callSg(base, 17, 0x61,
               static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&message)));
        callNoArguments(base, kProcessEventsOffset);
    }

    void render(int16_t* dry, int16_t* reverb, int16_t* chorus,
                int16_t* variation, int frames) {
        if (!initialized) {
            throw std::runtime_error("SG VxD not initialized");
        }
        if (frames < 0 || frames > kMaxRenderFrames) {
            throw std::runtime_error("SG render frame count out of range");
        }
        if (frames == 0) {
            return;
        }
        std::array<int16_t*, 4> planes{dry, reverb, chorus, variation};
        for (int16_t* plane : planes) {
            std::memset(plane, 0, static_cast<size_t>(frames) * 2 *
                                      sizeof(int16_t));
        }
        uint32_t output_offset = 0;
        while (output_offset < static_cast<uint32_t>(frames)) {
            const uint32_t count = std::min<uint32_t>(
                kNativeQuantumFrames,
                static_cast<uint32_t>(frames) - output_offset);
            callNoArguments(base, kProcessEventsOffset);
            native_planes.fill(0);
            (void)callHostRender(base, native_planes.data(), count);
            for (size_t plane = 0; plane < 4; ++plane) {
                std::memcpy(
                    planes[plane] + output_offset * 2,
                    native_planes.data() + plane * kOutputPlaneStrideSamples,
                    count * 2 * sizeof(int16_t));
            }
            output_offset += count;
        }
    }

    uint32_t routeMask() const {
        if (!initialized) {
            return 0;
        }
        uint32_t mask = 0;
        for (uint32_t channel = 0; channel < 16; ++channel) {
            if (callUnary(base, kAcceptsMidiChannelOffset, channel) == 0) {
                mask |= 1u << channel;
            }
        }
        return mask;
    }
};

SgEngine::Impl* SgEngine::Impl::current = nullptr;

SgEngine::SgEngine() = default;
SgEngine::~SgEngine() = default;

void SgEngine::load(const std::string& vxd_path) {
    if (impl_ != nullptr && impl_->loaded) {
        throw std::runtime_error("SG VxD already loaded");
    }
    auto implementation = std::make_unique<Impl>();
    implementation->image = nullptr;
    impl_ = std::move(implementation);
    // Image loading and initialization are done together in initialize().
    impl_->image = std::make_unique<LeImage>(vxd_path, kSgImageBase, 0x100000);
    impl_->base = impl_->image->base();
    impl_->image_size = impl_->image->size();
    if (impl_->base == nullptr ||
        impl_->image_size < kStartupPatchOffset + kStartupPatchOriginal.size() ||
        impl_->image_size <= kOutputPlaneSelectorOffset + 4) {
        impl_.reset();
        throw std::runtime_error("unsupported SG VxD image: truncated");
    }
    if (std::memcmp(impl_->base + kStartupPatchOffset,
                    kStartupPatchOriginal.data(),
                    kStartupPatchOriginal.size()) != 0) {
        impl_.reset();
        throw std::runtime_error(
            "unsupported SG VxD image: unexpected startup code");
    }
    std::copy(kStartupPatchCorrected.begin(), kStartupPatchCorrected.end(),
              impl_->base + kStartupPatchOffset);
    *reinterpret_cast<uint32_t*>(impl_->base +
                                 kOutputPlaneSelectorOffset) = 0x2000;
    ::FlushInstructionCache(::GetCurrentProcess(), impl_->base,
                            impl_->image_size);
    impl_->exception_handler =
        ::AddVectoredExceptionHandler(1, &Impl::handleException);
    if (impl_->exception_handler == nullptr) {
        impl_.reset();
        throw std::runtime_error("cannot install SG exception handler");
    }
    Impl::current = impl_.get();
    impl_->loaded = true;
}

void SgEngine::initialize(int rate_hz) {
    if (impl_ == nullptr || impl_->base == nullptr) {
        throw std::runtime_error("SG VxD not loaded");
    }
    if (impl_->initialized) {
        throw std::runtime_error("SG VxD already initialized");
    }
    if (rate_hz != 44100) {
        throw std::runtime_error("SG supports only 44100 Hz");
    }
    for (uint32_t operation = 0; operation <= 2; ++operation) {
        if (callControl(impl_->base, operation) != 1) {
            throw std::runtime_error("SG control initialization failed");
        }
    }
    if (callControl(impl_->base, 27) != 1) {
        throw std::runtime_error("SG dynamic initialization failed");
    }
    impl_->controls_initialized = true;
    callSg(impl_->base, 5, 0, 0);
    impl_->open(44100u);
    impl_->initialized = true;
}

void SgEngine::send_short(uint8_t status, uint8_t d1, uint8_t d2) {
    if (impl_ == nullptr) {
        throw std::runtime_error("SG VxD not loaded");
    }
    impl_->sendShort(status, d1, d2);
}

void SgEngine::send_long(const std::vector<uint8_t>& data) {
    if (impl_ == nullptr) {
        throw std::runtime_error("SG VxD not loaded");
    }
    impl_->sendLong(data);
}

void SgEngine::render(int16_t* dry, int16_t* reverb, int16_t* chorus,
                      int16_t* variation, int frames) {
    if (impl_ == nullptr) {
        throw std::runtime_error("SG VxD not loaded");
    }
    impl_->render(dry, reverb, chorus, variation, frames);
}

uint32_t SgEngine::route_mask() const {
    return impl_ == nullptr ? 0 : impl_->routeMask();
}

void SgEngine::dispose() {
    if (impl_ != nullptr) {
        impl_->cleanup();
        impl_.reset();
    }
}

bool SgEngine::loaded() const {
    return impl_ != nullptr && impl_->loaded;
}

#else

struct SgEngine::Impl {};

SgEngine::SgEngine() = default;
SgEngine::~SgEngine() = default;

void SgEngine::load(const std::string&) {
    throw std::runtime_error("SG VxD playback requires 32-bit Windows");
}

void SgEngine::initialize(int) {
    throw std::runtime_error("SG VxD playback requires 32-bit Windows");
}

void SgEngine::send_short(uint8_t, uint8_t, uint8_t) {
    throw std::runtime_error("SG VxD playback requires 32-bit Windows");
}

void SgEngine::send_long(const std::vector<uint8_t>&) {
    throw std::runtime_error("SG VxD playback requires 32-bit Windows");
}

void SgEngine::render(int16_t*, int16_t*, int16_t*, int16_t*, int) {
    throw std::runtime_error("SG VxD playback requires 32-bit Windows");
}

uint32_t SgEngine::route_mask() const { return 0; }

void SgEngine::dispose() {}

bool SgEngine::loaded() const { return false; }

#endif

}  // namespace sxg
