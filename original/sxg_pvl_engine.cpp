#include "sxg_pvl_engine.hpp"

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
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "sxg_le_image.hpp"

namespace sxg {

#if defined(_WIN32) && (defined(_M_IX86) || defined(__i386__))

namespace {

constexpr uint32_t kVersionOffset = 0x95DAC;
constexpr uint32_t kCriticalInitOffset = 0x171860;
constexpr uint32_t kDeviceInitOffset = 0x171870;
constexpr uint32_t kDispatcherOffset = 0x171910;
constexpr uint32_t kRenderStateInitOffset = 0x16D121;
// IDT/GDT anti-debug hook checks (SIDT/SGDT) and their restore companion.
constexpr std::array<uint32_t, 8> kIdtCheckOffsets{
    0x16D1BA, 0x172F80, 0x17BA40, 0x1830E0,
    0x188020, 0x18A170, 0x18D760, 0x19A5C0,
};
constexpr uint32_t kIdtRestoreOffset = 0x16D26E;
constexpr uint32_t kGetDdbProbeOffset = 0x19A4E0;
constexpr size_t kPlaneStride = 0x2000;
constexpr size_t kPlaneCount = 4;
constexpr int kMaxRenderFrames = 2048;

using NoArgFn = uint32_t(__cdecl*)();
using DispatcherFn = uint32_t(__cdecl*)(uint32_t, uint32_t, uint32_t);

uint32_t pointer32(const void* pointer, const char* what) {
    const uintptr_t value = reinterpret_cast<uintptr_t>(pointer);
    if (value > std::numeric_limits<uint32_t>::max()) {
        throw std::runtime_error(std::string(what) + " is not a 32-bit address");
    }
    return static_cast<uint32_t>(value);
}

}  // namespace

struct PvlEngine::Impl {
    std::unique_ptr<LeImage> image;
    uint8_t* base = nullptr;
    size_t image_size = 0;
    PVOID exception_handler = nullptr;
    bool loaded = false;
    bool initialized = false;
    bool registered = false;
    std::array<int16_t, kPlaneCount * kMaxRenderFrames * 2> planes{};
    std::string version_text;

    static std::array<Impl*, 16> instances;
    static size_t instance_count;

    ~Impl() { cleanup(); }

    static LONG CALLBACK handleException(PEXCEPTION_POINTERS info) {
        if (info == nullptr || info->ExceptionRecord == nullptr ||
            info->ContextRecord == nullptr) {
            return EXCEPTION_CONTINUE_SEARCH;
        }
        const DWORD code = info->ExceptionRecord->ExceptionCode;
        CONTEXT* const context = info->ContextRecord;
        const uint32_t eip = static_cast<uint32_t>(context->Eip);
        Impl* runtime = nullptr;
        for (size_t instance = 0; instance < instance_count; ++instance) {
            Impl* const candidate = instances[instance];
            if (candidate != nullptr && candidate->base != nullptr &&
                eip >= reinterpret_cast<uintptr_t>(candidate->base) &&
                eip < reinterpret_cast<uintptr_t>(candidate->base) +
                          candidate->image_size) {
                runtime = candidate;
                break;
            }
        }
        const bool in_image = runtime != nullptr;
        {
            const uint8_t* const atEip =
                reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(eip));
            if (eip != 0 && atEip[0] == 0xCD && atEip[1] == 0x20) {
                const uint16_t service = static_cast<uint16_t>(
                    atEip[2] | (atEip[3] << 8));
                const uint16_t device = static_cast<uint16_t>(
                    atEip[4] | (atEip[5] << 8));
                if (device == 0x0001 && (service & 0x7FFF) == 0x0146) {
                    // VMM Get_DDB(device_id in EAX, name in EDI) returns the
                    // DDB in ECX, or zero if the VxD is not installed.
                    context->Ecx = 0;
                    context->Eip += 6;
                    return EXCEPTION_CONTINUE_EXECUTION;
                }
                if (device == 0x0001 && (service & 0x7FFF) == 0x0001) {
                    // VMM Get_Cur_VM_Handle returns the handle in EBX.
                    context->Ebx = 1;
                    context->Eip += 6;
                    return EXCEPTION_CONTINUE_EXECUTION;
                }
            }
        }
        if (code == EXCEPTION_ACCESS_VIOLATION &&
            info->ExceptionRecord->NumberParameters >= 2 &&
            info->ExceptionRecord->ExceptionInformation[0] == 8 &&
            eip >= context->Esp - 0x20000 &&
            eip <= context->Esp + 0x20000) {
            SYSTEM_INFO systemInfo{};
            ::GetSystemInfo(&systemInfo);
            const uintptr_t pageSize =
                static_cast<uintptr_t>(systemInfo.dwPageSize);
            const uintptr_t eipAddress = static_cast<uintptr_t>(eip);
            const uintptr_t firstPage = eipAddress & ~(pageSize - 1);
            DWORD oldProtection = 0;
            bool protectedAll = ::VirtualProtect(
                                    reinterpret_cast<void*>(firstPage),
                                    pageSize, PAGE_EXECUTE_READWRITE,
                                    &oldProtection) != 0;
            const uintptr_t faultAddress = static_cast<uintptr_t>(
                info->ExceptionRecord->ExceptionInformation[1]);
            if (faultAddress >= context->Esp - 0x20000 &&
                faultAddress <= context->Esp + 0x20000) {
                const uintptr_t secondPage =
                    faultAddress & ~(pageSize - 1);
                if (secondPage != firstPage) {
                    DWORD ignored = 0;
                    protectedAll =
                        ::VirtualProtect(
                            reinterpret_cast<void*>(secondPage), pageSize,
                            PAGE_EXECUTE_READWRITE, &ignored) != 0 &&
                        protectedAll;
                }
            }
            if (protectedAll) {
                return EXCEPTION_CONTINUE_EXECUTION;
            }
        }
        if (code == EXCEPTION_PRIV_INSTRUCTION && in_image) {
            const uint8_t* const instruction =
                reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(eip));
            const size_t offset = static_cast<size_t>(
                eip - reinterpret_cast<uintptr_t>(runtime->base));
            const size_t remaining = runtime->image_size - offset;
            if (remaining >= 1 &&
                (*instruction == 0xFA || *instruction == 0xFB)) {
                context->Eip += 1;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            if (remaining >= 2 && instruction[0] == 0x0F &&
                instruction[1] == 0x06) {
                context->Eip += 2;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            if (remaining >= 3 && instruction[0] == 0x0F &&
                instruction[1] == 0x20 && instruction[2] == 0xC0) {
                context->Eax = 0;
                context->Eip += 3;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            if (remaining >= 3 && instruction[0] == 0x0F &&
                instruction[1] == 0x22 && instruction[2] == 0xC0) {
                context->Eip += 3;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            const uint8_t opcode = *instruction;
            if (opcode == 0xEC || opcode == 0xED ||
                opcode == 0xE4 || opcode == 0xE5) {
                context->Eax = context->Eax & 0xFFFFFF00u;
                context->Eip +=
                    (opcode == 0xE4 || opcode == 0xE5) ? 2 : 1;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            if (opcode == 0xEE || opcode == 0xEF ||
                opcode == 0xE6 || opcode == 0xE7) {
                context->Eip +=
                    (opcode == 0xE6 || opcode == 0xE7) ? 2 : 1;
                return EXCEPTION_CONTINUE_EXECUTION;
            }
        }
        return EXCEPTION_CONTINUE_SEARCH;
    }

    uint32_t call0(uint32_t offset) const {
        return reinterpret_cast<NoArgFn>(base + offset)();
    }

    uint32_t dispatch(uint32_t command, uint32_t a1 = 0,
                      uint32_t a2 = 0) const {
        return reinterpret_cast<DispatcherFn>(base + kDispatcherOffset)(
            command, a1, a2);
    }

    void initialize(int polyphony, int rate_hz) {
        if (!loaded) {
            throw std::runtime_error("PVL VxD not loaded");
        }
        if (initialized) {
            throw std::runtime_error("PVL VxD already initialized");
        }
        if (rate_hz != 44100) {
            throw std::runtime_error("PVL supports only 44100 Hz");
        }
        if (polyphony < 1 || polyphony > 8) {
            throw std::runtime_error("PVL polyphony must be 1..8");
        }
        if (call0(kCriticalInitOffset) != 1) {
            throw std::runtime_error("PVL critical init failed");
        }
        if (call0(kDeviceInitOffset) != 1) {
            throw std::runtime_error("PVL device init failed");
        }
        dispatch(13, static_cast<uint32_t>(polyphony));
        call0(kRenderStateInitOffset);
        dispatch(4, 44100, 44100);
        initialized = true;
    }

    void sendShort(uint8_t status, uint8_t d1, uint8_t d2) {
        const uint32_t packed =
            static_cast<uint32_t>(status) |
            (static_cast<uint32_t>(d1) << 8) |
            (static_cast<uint32_t>(d2) << 16);
        (void)dispatch(5, packed);
    }

    void sendLong(const std::vector<uint8_t>& data) {
        if (data.size() < 2 ||
            data.size() > std::numeric_limits<uint32_t>::max()) {
            return;
        }
        std::vector<uint8_t> copy(data.begin(), data.end());
        const uint32_t header[2] = {
            pointer32(copy.data(), "PVL SysEx buffer"),
            static_cast<uint32_t>(copy.size()),
        };
        (void)dispatch(6, pointer32(header, "PVL SysEx header"));
    }

    void render(int16_t* dry, int16_t* reverb, int16_t* chorus,
                int16_t* variation, int frames) {
        if (!initialized) {
            throw std::runtime_error("PVL VxD not initialized");
        }
        if (frames < 0 || frames > kMaxRenderFrames) {
            throw std::runtime_error("PVL render frame count out of range");
        }
        if (frames == 0) {
            return;
        }
        std::memset(planes.data(), 0, planes.size() * sizeof(int16_t));
        // The xg9x VxD computes the other three planes from desc[3] using
        // fixed 0x2000-byte plane strides, so all four buffers must be
        // contiguous in that order.
        struct Descriptor {
            uint32_t frame_offset;
            uint32_t frames;
            uint32_t reserved;
            uint32_t planes;
            uint32_t result;
        } descriptor{};
        descriptor.frame_offset = 0;
        descriptor.frames = static_cast<uint32_t>(frames);
        descriptor.reserved = 0;
        int16_t* const plane0 = planes.data();
        int16_t* const plane1 = plane0 + kMaxRenderFrames * 2;
        int16_t* const plane2 = plane1 + kMaxRenderFrames * 2;
        int16_t* const plane3 = plane2 + kMaxRenderFrames * 2;
        descriptor.planes = pointer32(plane0, "PVL render planes");
        descriptor.result = 0;
        // Use the VxD's native 256-frame cadence independent of the host
        // block size, as the original driver does.
        uint32_t rendered = 0;
        while (rendered < static_cast<uint32_t>(frames)) {
            const uint32_t quantum =
                std::min<uint32_t>(256, static_cast<uint32_t>(frames) - rendered);
            descriptor.frame_offset = 0;
            descriptor.frames = quantum;
            descriptor.planes = pointer32(
                plane0 + static_cast<size_t>(rendered) * 2,
                "PVL render planes");
            *reinterpret_cast<uint32_t*>(base + 0x159640) = 0;
            (void)dispatch(7,
                           pointer32(&descriptor, "PVL render descriptor"));
            rendered += quantum;
        }
        std::memcpy(dry, plane0,
                    static_cast<size_t>(frames) * 2 * sizeof(int16_t));
        std::memcpy(reverb, plane1,
                    static_cast<size_t>(frames) * 2 * sizeof(int16_t));
        std::memcpy(chorus, plane2,
                    static_cast<size_t>(frames) * 2 * sizeof(int16_t));
        std::memcpy(variation, plane3,
                    static_cast<size_t>(frames) * 2 * sizeof(int16_t));
    }

    void cleanup() noexcept {
        if (initialized && base != nullptr) {
            try {
                (void)dispatch(3);
            } catch (...) {
            }
            initialized = false;
        }
        if (exception_handler != nullptr) {
            ::RemoveVectoredExceptionHandler(exception_handler);
            exception_handler = nullptr;
        }
        if (registered) {
            for (size_t instance = 0; instance < instance_count; ++instance) {
                if (instances[instance] == this) {
                    instances[instance] = instances[instance_count - 1];
                    instances[instance_count - 1] = nullptr;
                    --instance_count;
                    break;
                }
            }
            registered = false;
        }
        image.reset();
        base = nullptr;
        image_size = 0;
        loaded = false;
    }
};

std::array<PvlEngine::Impl*, 16> PvlEngine::Impl::instances{};
size_t PvlEngine::Impl::instance_count = 0;

PvlEngine::PvlEngine() = default;
PvlEngine::~PvlEngine() = default;

void PvlEngine::load(const std::string& vxd_path) {
    if (impl_ != nullptr && impl_->loaded) {
        throw std::runtime_error("PVL VxD already loaded");
    }
    auto implementation = std::make_unique<Impl>();
    implementation->image = std::make_unique<LeImage>(vxd_path);
    implementation->base = implementation->image->base();
    implementation->image_size = implementation->image->size();
    if (implementation->base == nullptr ||
        implementation->image_size < kVersionOffset + 16) {
        throw std::runtime_error("unsupported PVL VxD image: truncated");
    }
    if (std::memcmp(implementation->base + kVersionOffset,
                    "SVL Ver.0.20d", 13) != 0) {
        throw std::runtime_error(
            "unsupported PVL VxD image: unexpected version");
    }
    // The xg9x PVL VxD reads the IDT/GDT with SIDT/SGDT to detect debugger
    // hook VxDs; those privileged descriptors are not valid in a ring-3
    // process.  Bypass the eight check routines and their restore companion.
    if (implementation->image_size > kIdtRestoreOffset) {
        for (const uint32_t check : kIdtCheckOffsets) {
            implementation->base[check] = 0xC3;
        }
        implementation->base[kIdtRestoreOffset] = 0xC3;
    }
    // Skip the Get_DDB debugger-probe loop (SICE/SIWVID/SoftICE IDs), which
    // would otherwise build and execute VMMCall thunks on the stack.
    if (implementation->image_size > kGetDdbProbeOffset) {
        implementation->base[kGetDdbProbeOffset] = 0xC3;
    }
    if (implementation->image_size > kIdtRestoreOffset ||
        implementation->image_size > kGetDdbProbeOffset) {
        ::FlushInstructionCache(::GetCurrentProcess(), implementation->base,
                                implementation->image_size);
    }
    implementation->version_text.assign(
        reinterpret_cast<const char*>(implementation->base + kVersionOffset),
        13);
    implementation->exception_handler =
        ::AddVectoredExceptionHandler(1, &Impl::handleException);
    if (implementation->exception_handler == nullptr) {
        throw std::runtime_error("cannot install PVL exception handler");
    }
    if (Impl::instance_count >= Impl::instances.size()) {
        throw std::runtime_error("too many PVL VxD instances");
    }
    Impl::instances[Impl::instance_count++] = implementation.get();
    implementation->registered = true;
    implementation->loaded = true;
    impl_ = std::move(implementation);
}

void PvlEngine::initialize(int polyphony, int rate_hz) {
    if (impl_ == nullptr) {
        throw std::runtime_error("PVL VxD not loaded");
    }
    impl_->initialize(polyphony, rate_hz);
}

void PvlEngine::send_short(uint8_t status, uint8_t d1, uint8_t d2) {
    if (impl_ == nullptr) {
        throw std::runtime_error("PVL VxD not loaded");
    }
    impl_->sendShort(status, d1, d2);
}

void PvlEngine::send_long(const std::vector<uint8_t>& data) {
    if (impl_ == nullptr) {
        throw std::runtime_error("PVL VxD not loaded");
    }
    impl_->sendLong(data);
}

void PvlEngine::render(int16_t* dry, int16_t* reverb, int16_t* chorus,
                       int16_t* variation, int frames) {
    if (impl_ == nullptr) {
        throw std::runtime_error("PVL VxD not loaded");
    }
    impl_->render(dry, reverb, chorus, variation, frames);
}

void PvlEngine::dispose() {
    if (impl_ != nullptr) {
        impl_->cleanup();
    }
}

bool PvlEngine::loaded() const {
    return impl_ != nullptr && impl_->loaded;
}

const std::string& PvlEngine::version() const {
    static const std::string empty;
    return impl_ != nullptr ? impl_->version_text : empty;
}

#else

struct PvlEngine::Impl {};

PvlEngine::PvlEngine() = default;
PvlEngine::~PvlEngine() = default;

void PvlEngine::load(const std::string&) {
    throw std::runtime_error("PVL VxD playback requires 32-bit Windows");
}

void PvlEngine::initialize(int, int) {
    throw std::runtime_error("PVL VxD playback requires 32-bit Windows");
}

void PvlEngine::send_short(uint8_t, uint8_t, uint8_t) {
    throw std::runtime_error("PVL VxD playback requires 32-bit Windows");
}

void PvlEngine::send_long(const std::vector<uint8_t>&) {
    throw std::runtime_error("PVL VxD playback requires 32-bit Windows");
}

void PvlEngine::render(int16_t*, int16_t*, int16_t*, int16_t*, int) {
    throw std::runtime_error("PVL VxD playback requires 32-bit Windows");
}

void PvlEngine::dispose() {}

bool PvlEngine::loaded() const { return false; }

const std::string& PvlEngine::version() const {
    static const std::string empty;
    return empty;
}

#endif

}  // namespace sxg
