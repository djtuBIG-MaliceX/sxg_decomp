#include "sxg_pvl_engine.hpp"

#include "sxg_embedded_blob.hpp"
#include "sxg_low_arena.hpp"
#include "sxg_pvl_data.inc"

#include <algorithm>
#include <cstring>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <type_traits>
#include <vector>

#if defined(__aarch64__) && defined(__ELF__)
// Switch to the low 32-bit address-space stack before calling reconstructed
// VxD code whose pointer locals are truncated to 32 bits.
__asm__(
    ".text\n"
    ".p2align 2\n"
    ".type sxg_aarch64_low_stack_call, %function\n"
    "sxg_aarch64_low_stack_call:\n"
    "stp x29, x30, [sp, #-16]!\n"
    "mov x29, sp\n"
    "stp x19, x20, [sp, #-16]!\n"
    "mov x19, x0\n"
    "mov x9, sp\n"
    "str x9, [x19, #0x40]\n"
    "ldr x9, [x19, #0x38]\n"
    "mov sp, x9\n"
    "ldr x10, [x19, #0x00]\n"
    "ldp x0, x1, [x19, #0x08]\n"
    "ldp x2, x3, [x19, #0x18]\n"
    "ldp x4, x5, [x19, #0x28]\n"
    "blr x10\n"
    "str x0, [x19, #0x48]\n"
    "ldr x9, [x19, #0x40]\n"
    "mov sp, x9\n"
    "ldp x19, x20, [sp], #16\n"
    "ldp x29, x30, [sp], #16\n"
    "ret\n"
    ".size sxg_aarch64_low_stack_call, .-sxg_aarch64_low_stack_call\n");
#endif

#if defined(_MSC_VER) && defined(_M_IX86)
#include <intrin.h>
#endif

extern "C" {
void pvl_attach_arena(uint8_t* base);
void pvl_arena_enter(uint8_t* base);
void pvl_arena_leave(void);
void pvl_apply_relocs(void);
void pvl_patch_function_tables(void);
int pvl_init_critical(void);
int pvl_init_device(void);
int pvl_dispatch(uint32_t cmd, uint32_t a1, uint32_t a2, uint32_t a3);
int pvl_render_state_init(void);
int pvl_send_short(uint32_t packed);
int pvl_send_long(const uint8_t* data, uint32_t size);
int pvl_render_frames(uint32_t frames, int16_t* out_planes);

void pvl_scalar_pvl_attach_arena(uint8_t* base);
void pvl_scalar_pvl_arena_enter(uint8_t* base);
void pvl_scalar_pvl_arena_leave(void);
void pvl_scalar_pvl_apply_relocs(void);
void pvl_scalar_pvl_patch_function_tables(void);
int pvl_scalar_pvl_init_critical(void);
int pvl_scalar_pvl_init_device(void);
int pvl_scalar_pvl_dispatch(uint32_t cmd, uint32_t a1, uint32_t a2, uint32_t a3);
int pvl_scalar_pvl_render_state_init(void);
int pvl_scalar_pvl_send_short(uint32_t packed);
int pvl_scalar_pvl_send_long(const uint8_t* data, uint32_t size);
int pvl_scalar_pvl_render_frames(uint32_t frames, int16_t* out_planes);
}

namespace sxg {
namespace {

bool pvl_cpu_has_sse2() {
#if defined(_M_X64) || defined(__x86_64__)
    return true;
#elif defined(_MSC_VER) && defined(_M_IX86)
    int registers[4] = {0, 0, 0, 0};
    __cpuid(registers, 1);
    return (registers[3] & (1 << 26)) != 0;
#elif defined(__i386__)
    unsigned int eax = 1, ebx = 0, ecx = 0, edx = 0;
    __asm__ __volatile__("cpuid"
                         : "+a"(eax), "=b"(ebx), "+c"(ecx), "=d"(edx));
    return (edx & (1u << 26)) != 0;
#else
    return false;
#endif
}

struct PvlApi {
    void (*attach_arena)(uint8_t*) = nullptr;
    void (*arena_enter)(uint8_t*) = nullptr;
    void (*arena_leave)() = nullptr;
    void (*apply_relocs)() = nullptr;
    void (*patch_function_tables)() = nullptr;
    int (*init_critical)() = nullptr;
    int (*init_device)() = nullptr;
    int (*dispatch)(uint32_t, uint32_t, uint32_t, uint32_t) = nullptr;
    int (*render_state_init)() = nullptr;
    int (*send_short)(uint32_t) = nullptr;
    int (*send_long)(const uint8_t*, uint32_t) = nullptr;
    int (*render_frames)(uint32_t, int16_t*) = nullptr;
};

const PvlApi& pvl_api() {
    static const PvlApi api = []() {
        PvlApi selected;
        if (pvl_cpu_has_sse2()) {
            selected.attach_arena = &pvl_attach_arena;
            selected.arena_enter = &pvl_arena_enter;
            selected.arena_leave = &pvl_arena_leave;
            selected.apply_relocs = &pvl_apply_relocs;
            selected.patch_function_tables = &pvl_patch_function_tables;
            selected.init_critical = &pvl_init_critical;
            selected.init_device = &pvl_init_device;
            selected.dispatch = &pvl_dispatch;
            selected.render_state_init = &pvl_render_state_init;
            selected.send_short = &pvl_send_short;
            selected.send_long = &pvl_send_long;
            selected.render_frames = &pvl_render_frames;
        } else {
            selected.attach_arena = &pvl_scalar_pvl_attach_arena;
            selected.arena_enter = &pvl_scalar_pvl_arena_enter;
            selected.arena_leave = &pvl_scalar_pvl_arena_leave;
            selected.apply_relocs = &pvl_scalar_pvl_apply_relocs;
            selected.patch_function_tables = &pvl_scalar_pvl_patch_function_tables;
            selected.init_critical = &pvl_scalar_pvl_init_critical;
            selected.init_device = &pvl_scalar_pvl_init_device;
            selected.dispatch = &pvl_scalar_pvl_dispatch;
            selected.render_state_init = &pvl_scalar_pvl_render_state_init;
            selected.send_short = &pvl_scalar_pvl_send_short;
            selected.send_long = &pvl_scalar_pvl_send_long;
            selected.render_frames = &pvl_scalar_pvl_render_frames;
        }
        return selected;
    }();
    return api;
}

}  // namespace
}  // namespace sxg

extern "C" uint32_t pvl_low_function_thunk(void* fn) {
    if (fn == nullptr) {
        return 0;
    }
    if (sizeof(void*) <= 4) {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(fn));
    }
    return sxg::low_function_thunk(fn);
}

namespace sxg {
namespace {

constexpr size_t kArenaSize = 0x00400000u;
constexpr uintptr_t kArenaHint = 0x14000000u;
constexpr int kMaxRenderFrames = 2048;

std::mutex g_pvl_engine_mutex;
const std::string kVersion = "SVL Ver.0.20d";

// The embedded VxD image is shared by every PVL voice engine; inflating and
// patching it once avoids a ~7 ms decompression burst for each newly created
// engine (the router preloads eight of them).
struct PvlImageTemplate {
    std::vector<uint8_t> bytes;
    bool ready = false;
};

const PvlImageTemplate& pvl_image_template() {
    static const PvlImageTemplate image = []() {
        PvlImageTemplate result;
        result.bytes.resize(embedded::pvl_image_size);
        if (!embedded_blob::inflate_zlib(
                embedded::pvl_compressed, sizeof(embedded::pvl_compressed),
                result.bytes.data(), result.bytes.size())) {
            result.bytes.clear();
            return result;
        }
        for (const auto& patch : embedded::pvl_data_patches) {
            if (patch.size <= sizeof(patch.bytes) &&
                static_cast<size_t>(patch.offset) + patch.size <=
                    result.bytes.size()) {
                std::memcpy(result.bytes.data() + patch.offset, patch.bytes,
                            patch.size);
            }
        }
        result.ready = true;
        return result;
    }();
    return image;
}

static inline uint64_t pvl_arg(uint64_t value) { return value; }
template <typename T>
static inline uint64_t pvl_arg(T* pointer) {
    return static_cast<uint64_t>(reinterpret_cast<uintptr_t>(pointer));
}

template <typename Fn, typename... Args>
uint64_t invoke_pvl(uint8_t* arena, Fn fn, Args... args) {
#if defined(__wasm32__)
    if (arena != nullptr) pvl_api().arena_enter(arena);
    uint64_t result = 0;
    if constexpr (std::is_void_v<decltype(fn(args...))>) {
        fn(args...);
    } else {
        result = static_cast<uint64_t>(fn(args...));
    }
    if (arena != nullptr) pvl_api().arena_leave();
    return result;
#else
    if (arena != nullptr) {
        (void)invoke_on_low_stack(
            (void*)pvl_api().arena_enter,
            static_cast<uint64_t>(reinterpret_cast<uintptr_t>(arena)));
    }
    const uint64_t result =
        invoke_on_low_stack((void*)fn, pvl_arg(args)...);
    if (arena != nullptr) {
        (void)invoke_on_low_stack((void*)pvl_api().arena_leave);
    }
    return result;
#endif
}

}  // namespace

struct PvlEngine::Impl {
    uint8_t* arena = nullptr;
    bool loaded = false;
    bool initialized = false;
    std::string version_text = kVersion;

    ~Impl() { cleanup(); }

    void cleanup() noexcept {
        if (initialized && arena != nullptr) {
            try {
                (void)invoke_pvl(arena, pvl_api().dispatch, 3, 0, 0, 0);
            } catch (...) {
            }
        }
        initialized = false;
        if (arena != nullptr) {
            release_low_arena(arena, kArenaSize);
            arena = nullptr;
        }
    }

    void load(const std::string&) {
        if (loaded) {
            throw std::runtime_error("PVL engine already loaded");
        }
        loaded = true;
    }

    void initialize(int polyphony, int rate_hz) {
        if (!loaded) {
            throw std::runtime_error("PVL engine not loaded");
        }
        if (initialized) {
            throw std::runtime_error("PVL engine already initialized");
        }
        if (rate_hz != 44100) {
            throw std::runtime_error("PVL supports only 44100 Hz");
        }
        if (polyphony < 1 || polyphony > 8) {
            throw std::runtime_error("PVL polyphony must be 1..8");
        }
        std::lock_guard<std::mutex> lock(g_pvl_engine_mutex);
        const PvlImageTemplate& image = pvl_image_template();
        if (!image.ready) {
            throw std::runtime_error("cannot unpack PVL embedded data");
        }
        arena = static_cast<uint8_t*>(
            allocate_low_arena(kArenaSize, kArenaHint));
        if (arena == nullptr) {
            throw std::runtime_error(
                "cannot allocate PVL low-address arena");
        }
        // Fresh low-arena mappings are zero-filled; copy the shared
        // inflated/patched image and leave the unused tail zeroed.
        std::memcpy(arena, image.bytes.data(), image.bytes.size());
        (void)invoke_pvl(nullptr, pvl_api().attach_arena, arena);
        (void)invoke_pvl(nullptr, pvl_api().apply_relocs);
        (void)invoke_pvl(arena, pvl_api().patch_function_tables);
        if (!invoke_pvl(arena, pvl_api().init_critical)) {
            cleanup();
            throw std::runtime_error("PVL critical initialization failed");
        }
        if (!invoke_pvl(arena, pvl_api().init_device)) {
            cleanup();
            throw std::runtime_error("PVL device initialization failed");
        }
        (void)invoke_pvl(arena, pvl_api().dispatch, 13,
                         static_cast<uint32_t>(polyphony), 0, 0);
        (void)invoke_pvl(arena, pvl_api().render_state_init);
        (void)invoke_pvl(arena, pvl_api().dispatch, 4, 44100, 44100, 0);
        initialized = true;
    }

    void send_short(uint8_t status, uint8_t d1, uint8_t d2) {
        if (!initialized) {
            throw std::runtime_error("PVL engine not initialized");
        }
        std::lock_guard<std::mutex> lock(g_pvl_engine_mutex);
        const uint32_t packed = static_cast<uint32_t>(status) |
                                (static_cast<uint32_t>(d1) << 8) |
                                (static_cast<uint32_t>(d2) << 16);
        (void)invoke_pvl(arena, pvl_api().send_short, packed);
    }

    void send_long(const std::vector<uint8_t>& data) {
        if (!initialized) {
            throw std::runtime_error("PVL engine not initialized");
        }
        if (data.size() < 2) {
            return;
        }
        if (data.size() > 0x10000u) {
            throw std::runtime_error("PVL SysEx message too large");
        }
        std::lock_guard<std::mutex> lock(g_pvl_engine_mutex);
        (void)invoke_pvl(arena, pvl_api().send_long, data.data(),
                         static_cast<uint32_t>(data.size()));
    }

    void render(int16_t* dry, int16_t* reverb, int16_t* chorus,
                int16_t* variation, int frames) {
        if (!initialized) {
            throw std::runtime_error("PVL engine not initialized");
        }
        if (frames < 0 || frames > kMaxRenderFrames) {
            throw std::runtime_error("PVL render frame count out of range");
        }
        if (frames == 0) {
            return;
        }
        std::lock_guard<std::mutex> lock(g_pvl_engine_mutex);
        static thread_local int16_t planes[4 * 4096];
        std::memset(planes, 0, sizeof(planes));
        (void)invoke_pvl(arena, pvl_api().render_frames,
                         static_cast<uint32_t>(frames), planes);
        const size_t samples = static_cast<size_t>(frames) * 2u;
        if (dry) std::memcpy(dry, planes + 0 * 4096, samples * sizeof(int16_t));
        if (reverb) std::memcpy(reverb, planes + 1 * 4096, samples * sizeof(int16_t));
        if (chorus) std::memcpy(chorus, planes + 2 * 4096, samples * sizeof(int16_t));
        if (variation) std::memcpy(variation, planes + 3 * 4096, samples * sizeof(int16_t));
    }
};

PvlEngine::PvlEngine() = default;
PvlEngine::~PvlEngine() = default;

void PvlEngine::load(const std::string& vxd_path) {
    if (!impl_) impl_ = std::make_unique<Impl>();
    impl_->load(vxd_path);
}

void PvlEngine::initialize(int polyphony, int rate_hz) {
    if (!impl_) throw std::runtime_error("PVL engine not loaded");
    impl_->initialize(polyphony, rate_hz);
}

void PvlEngine::send_short(uint8_t status, uint8_t d1, uint8_t d2) {
    if (!impl_) throw std::runtime_error("PVL engine not loaded");
    impl_->send_short(status, d1, d2);
}

void PvlEngine::send_long(const std::vector<uint8_t>& data) {
    if (!impl_) throw std::runtime_error("PVL engine not loaded");
    impl_->send_long(data);
}

void PvlEngine::render(int16_t* dry, int16_t* reverb, int16_t* chorus,
                       int16_t* variation, int frames) {
    if (!impl_) throw std::runtime_error("PVL engine not loaded");
    impl_->render(dry, reverb, chorus, variation, frames);
}

void PvlEngine::dispose() { impl_.reset(); }

bool PvlEngine::loaded() const { return impl_ && impl_->loaded; }

const std::string& PvlEngine::version() const {
    static const std::string empty;
    return impl_ ? impl_->version_text : empty;
}

}  // namespace sxg
