#include "sxg_sg_engine.hpp"

#include "sxg_embedded_blob.hpp"
#include "sxg_low_arena.hpp"
#include "sxg_sg_data.inc"

#include <algorithm>
#include <cstring>
#include <mutex>
#include <stdexcept>

extern "C" {
void sg_set_arena(uint8_t* arena);
uint32_t sg_boot(void);
void sg_set_rate(int rate);
void sg_open(int rate);
void sg_send_short(uint32_t packed);
void sg_send_long(const uint8_t* data, uint32_t size);
int sg_process_events(void);
int sg_render_host_planes(int16_t* out, uint32_t frames);
uint32_t sg_route_mask(void);
}

namespace sxg {
namespace {

constexpr size_t kArenaSize = 0x02000000u;
constexpr uintptr_t kArenaHint = 0x10000000u;
constexpr int kMaxRenderFrames = 2048;

std::mutex g_sg_engine_mutex;

}  // namespace

struct SgEngine::Impl {
    uint8_t* arena = nullptr;
    bool loaded = false;
    bool initialized = false;

    ~Impl() { cleanup(); }

    void cleanup() noexcept {
        if (arena != nullptr) {
            release_low_arena(arena, kArenaSize);
            arena = nullptr;
        }
        initialized = false;
    }

    void load(const std::string&) {
        if (loaded) {
            throw std::runtime_error("SG engine already loaded");
        }
        loaded = true;
    }

    void initialize(int rate_hz) {
        if (!loaded) {
            throw std::runtime_error("SG engine not loaded");
        }
        if (initialized) {
            throw std::runtime_error("SG engine already initialized");
        }
        if (rate_hz != 44100) {
            throw std::runtime_error("SG supports only 44100 Hz");
        }
        std::lock_guard<std::mutex> lock(g_sg_engine_mutex);
        arena = static_cast<uint8_t*>(
            allocate_low_arena(kArenaSize, kArenaHint));
        if (arena == nullptr) {
            throw std::runtime_error(
                "cannot allocate SG low-address arena");
        }
        std::memset(arena, 0, kArenaSize);
        if (!embedded_blob::inflate_zlib(
                embedded::sg_compressed, sizeof(embedded::sg_compressed),
                arena, embedded::sg_image_size)) {
            cleanup();
            throw std::runtime_error("cannot unpack SG embedded data");
        }
        const uint32_t base32 = static_cast<uint32_t>(
            reinterpret_cast<uintptr_t>(arena));
        for (uint32_t offset : embedded::sg_relocations) {
            if (static_cast<size_t>(offset) + 4u > embedded::sg_image_size) {
                continue;
            }
            uint32_t value = 0;
            std::memcpy(&value, arena + offset, 4);
            value += base32;
            std::memcpy(arena + offset, &value, 4);
        }
        sg_set_arena(arena);
        if (!sg_boot()) {
            cleanup();
            throw std::runtime_error("SG critical initialization failed");
        }
        sg_set_rate(rate_hz);
        sg_open(rate_hz);
        initialized = true;
    }

    void send_short(uint8_t status, uint8_t d1, uint8_t d2) {
        if (!initialized) {
            throw std::runtime_error("SG engine not initialized");
        }
        std::lock_guard<std::mutex> lock(g_sg_engine_mutex);
        const uint32_t packed = static_cast<uint32_t>(status) |
                                (static_cast<uint32_t>(d1) << 8) |
                                (static_cast<uint32_t>(d2) << 16);
        sg_send_short(packed);
    }

    void send_long(const std::vector<uint8_t>& data) {
        if (!initialized) {
            throw std::runtime_error("SG engine not initialized");
        }
        if (data.empty()) {
            return;
        }
        if (data.size() > 0x00100000u) {
            throw std::runtime_error("SG SysEx message too large");
        }
        std::lock_guard<std::mutex> lock(g_sg_engine_mutex);
        sg_send_long(data.data(), static_cast<uint32_t>(data.size()));
    }

    void render(int16_t* dry, int16_t* reverb, int16_t* chorus,
                int16_t* variation, int frames) {
        if (!initialized) {
            throw std::runtime_error("SG engine not initialized");
        }
        if (frames < 0 || frames > kMaxRenderFrames) {
            throw std::runtime_error("SG render frame count out of range");
        }
        if (frames == 0) {
            return;
        }
        std::lock_guard<std::mutex> lock(g_sg_engine_mutex);
        static thread_local int16_t planes[4 * kMaxRenderFrames * 2];
        sg_process_events();
        sg_render_host_planes(planes, static_cast<uint32_t>(frames));
        const size_t samples = static_cast<size_t>(frames) * 2u;
        if (dry) std::memcpy(dry, planes + 0 * samples, samples * sizeof(int16_t));
        if (reverb) std::memcpy(reverb, planes + 1 * samples, samples * sizeof(int16_t));
        if (chorus) std::memcpy(chorus, planes + 2 * samples, samples * sizeof(int16_t));
        if (variation) std::memcpy(variation, planes + 3 * samples, samples * sizeof(int16_t));
    }

    uint32_t route_mask() const {
        if (!initialized) {
            return 0;
        }
        std::lock_guard<std::mutex> lock(g_sg_engine_mutex);
        return sg_route_mask();
    }
};

SgEngine::SgEngine() = default;
SgEngine::~SgEngine() = default;

void SgEngine::load(const std::string& vxd_path) {
    if (!impl_) {
        impl_ = std::make_unique<Impl>();
    }
    impl_->load(vxd_path);
}

void SgEngine::initialize(int rate_hz) {
    if (!impl_) {
        throw std::runtime_error("SG engine not loaded");
    }
    impl_->initialize(rate_hz);
}

void SgEngine::send_short(uint8_t status, uint8_t d1, uint8_t d2) {
    if (!impl_) {
        throw std::runtime_error("SG engine not loaded");
    }
    impl_->send_short(status, d1, d2);
}

void SgEngine::send_long(const std::vector<uint8_t>& data) {
    if (!impl_) {
        throw std::runtime_error("SG engine not loaded");
    }
    impl_->send_long(data);
}

void SgEngine::render(int16_t* dry, int16_t* reverb, int16_t* chorus,
                      int16_t* variation, int frames) {
    if (!impl_) {
        throw std::runtime_error("SG engine not loaded");
    }
    impl_->render(dry, reverb, chorus, variation, frames);
}

uint32_t SgEngine::route_mask() const {
    return impl_ ? impl_->route_mask() : 0;
}

void SgEngine::dispose() { impl_.reset(); }

bool SgEngine::loaded() const { return impl_ && impl_->loaded; }

}  // namespace sxg
