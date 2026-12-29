#include "sxg_plugin_engine.hpp"

#include "sxg_pvl_engine.hpp"
#include "sxg_sg_engine.hpp"
#include "sxg_sysex.hpp"

#include <algorithm>
#include <array>
#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <exception>
#include <filesystem>
#include <limits>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace sxg {

#if defined(_WIN32) && (defined(_M_IX86) || defined(__i386__))

namespace {

enum class Destination {
    xg,
    vl,
    both,
};

enum class VlSysexRoute {
    passThrough,
    remapPart,
    remapVoiceAssignment,
    drop,
};

constexpr uint8_t kUnassignedChannel = 0xFF;
constexpr uint8_t kCanonicalVlChannel = 2;
constexpr uint32_t kSgModelId = 0x5D;
constexpr uint32_t kVlModelId = 0x4C;
constexpr size_t kMaxSetupEvents = 8192;
constexpr size_t kMaxSetupSysexBytes = 1u << 20;

bool isVlBank(uint8_t bank_msb) {
    return bank_msb == 33 || bank_msb == 81 || bank_msb == 97;
}

uint32_t remapShortMessage(uint32_t packed, uint8_t native_channel) {
    const uint8_t status = static_cast<uint8_t>(packed & 0xFF);
    if (status < 0x80 || status >= 0xF0) {
        return packed;
    }
    return (packed & ~uint32_t{0x0F}) | (native_channel & 0x0F);
}

VlSysexRoute routeVlSysex(const std::vector<uint8_t>& bytes,
                          const std::array<uint8_t, 16>& part_channels,
                          uint8_t source_channel) {
    const bool xg_parameter = bytes.size() >= 9 && bytes[0] == 0xF0 &&
                              bytes[1] == 0x43 && bytes[3] == kVlModelId;
    if (!xg_parameter) {
        return VlSysexRoute::passThrough;
    }
    if (bytes[4] == 0x08 || bytes[4] == 0x09) {
        const uint8_t part = bytes[5] & 0x0F;
        return bytes[5] < 16 && part_channels[part] == source_channel
                   ? VlSysexRoute::remapPart
                   : VlSysexRoute::drop;
    }
    if (bytes[4] == 0x70 && bytes[5] == 0x00) {
        return bytes[7] == source_channel
                   ? VlSysexRoute::remapVoiceAssignment
                   : VlSysexRoute::drop;
    }
    return VlSysexRoute::passThrough;
}

bool parseVlVoiceAssignment(const std::vector<uint8_t>& bytes,
                            uint8_t& voice, uint8_t& channel) {
    if (bytes.size() < 9 || bytes[0] != 0xF0 || bytes[1] != 0x43 ||
        bytes[3] != kVlModelId || bytes[4] != 0x70 || bytes[5] != 0x00 ||
        bytes[6] >= 8 || bytes[7] >= 16) {
        return false;
    }
    voice = bytes[6];
    channel = bytes[7];
    return true;
}

bool isSgConfiguration(const std::vector<uint8_t>& bytes) {
    return bytes.size() >= 5 && bytes[0] == 0xF0 && bytes[1] == 0x43 &&
           bytes[3] == kSgModelId;
}

bool isBankSelect(uint32_t packed) {
    const uint8_t status = static_cast<uint8_t>(packed & 0xFF);
    if ((status & 0xF0) != 0xB0) {
        return false;
    }
    const uint8_t controller = static_cast<uint8_t>((packed >> 8) & 0x7F);
    return controller == 0 || controller == 32;
}

bool isNoteOperation(uint32_t packed) {
    const uint8_t operation = static_cast<uint8_t>(packed & 0xF0);
    return operation == 0x80 || operation == 0x90;
}

int16_t clampSample(int32_t value) {
    return static_cast<int16_t>(
        std::max<int32_t>(-32768, std::min<int32_t>(32767, value)));
}

int32_t divideRound3(int32_t value) {
    if (value >= 0) {
        return (value + 1) / 3;
    }
    return -((-value + 1) / 3);
}

// Base command 20 consumes the external four-plane bus at the XG engine's
// internal 3/4 rate (33.075 kHz for 44.1 kHz output) and resamples it back to
// 44.1 kHz in the output stage. PVL/SG render at 44.1 kHz, so downsample each
// plane by 4:3 before placing it on the bus; otherwise playback is stretched
// to 3/4 speed (about five semitones flat) and skips frames at block edges.
void downsamplePlane4To3(const std::array<int32_t, kExternalBusFrames * 2>& input,
                         int input_frames, int16_t* output) {
    const int groups = input_frames / 4;
    for (int group = 0; group < groups; ++group) {
        const int32_t* const x0 = input.data() + (group * 4 + 0) * 2;
        const int32_t* const x1 = input.data() + (group * 4 + 1) * 2;
        const int32_t* const x2 = input.data() + (group * 4 + 2) * 2;
        const int32_t* const x3 = input.data() + (group * 4 + 3) * 2;
        int16_t* const y0 = output + (group * 3 + 0) * 2;
        int16_t* const y1 = output + (group * 3 + 1) * 2;
        int16_t* const y2 = output + (group * 3 + 2) * 2;
        for (int channel = 0; channel < 2; ++channel) {
            y0[channel] = clampSample(x0[channel]);
            y1[channel] = clampSample(divideRound3(2 * x1[channel] + x2[channel]));
            y2[channel] = clampSample(divideRound3(x2[channel] + 2 * x3[channel]));
        }
    }
}

// Small persistent fork-join executor used to prepare the eight PVL VxD
// instances and to render simultaneous VL voices in parallel. The main thread
// participates in every job, so a one-thread configuration falls back to
// sequential execution with no worker threads.
class ParallelFor {
public:
    using Task = void (*)(void* context, int index);

    ParallelFor() = default;
    ~ParallelFor() { shutdown(); }
    ParallelFor(const ParallelFor&) = delete;
    ParallelFor& operator=(const ParallelFor&) = delete;

    void configureThreadCount(int total_threads) {
        shutdown();
        if (total_threads <= 1) {
            return;
        }
        const unsigned hardware = std::thread::hardware_concurrency();
        if (hardware > 0) {
            total_threads = std::min(
                total_threads, static_cast<int>(hardware));
        }
        if (total_threads <= 1) {
            return;
        }
        total_threads_ = total_threads;
        worker_count_ = total_threads - 1;
        try {
            workers_.reserve(static_cast<size_t>(worker_count_));
            for (int slot = 0; slot < worker_count_; ++slot) {
                workers_.emplace_back([this, slot] { workerLoop(slot); });
            }
        } catch (...) {
            shutdown();
        }
    }

    void run(int count, Task task, void* context) {
        if (count <= 0 || task == nullptr) {
            return;
        }
        if (count == 1 || workers_.empty()) {
            for (int index = 0; index < count; ++index) {
                task(context, index);
            }
            return;
        }
        {
            std::lock_guard<std::mutex> lock(mutex_);
            task_ = task;
            context_ = context;
            count_ = count;
            done_ = 0;
            ++generation_;
        }
        start_cv_.notify_all();
        for (int index = worker_count_; index < count;
             index += total_threads_) {
            task(context, index);
        }
        std::unique_lock<std::mutex> lock(mutex_);
        done_cv_.wait(lock, [this] { return done_ >= worker_count_; });
        task_ = nullptr;
        context_ = nullptr;
        count_ = 0;
    }

    void shutdown() noexcept {
        if (workers_.empty()) {
            return;
        }
        {
            std::lock_guard<std::mutex> lock(mutex_);
            shutdown_ = true;
            ++generation_;
        }
        start_cv_.notify_all();
        for (auto& worker : workers_) {
            if (worker.joinable()) {
                worker.join();
            }
        }
        workers_.clear();
        worker_count_ = 0;
        total_threads_ = 1;
        std::lock_guard<std::mutex> lock(mutex_);
        shutdown_ = false;
        done_ = 0;
        task_ = nullptr;
        context_ = nullptr;
        count_ = 0;
        generation_ = 0;
    }

private:
    void workerLoop(int slot) {
        uint64_t seen = 0;
        for (;;) {
            Task task = nullptr;
            void* context = nullptr;
            int count = 0;
            {
                std::unique_lock<std::mutex> lock(mutex_);
                start_cv_.wait(lock, [this, seen] {
                    return shutdown_ || generation_ != seen;
                });
                if (shutdown_) {
                    return;
                }
                seen = generation_;
                task = task_;
                context = context_;
                count = count_;
            }
            if (task != nullptr) {
                for (int index = slot; index < count;
                     index += total_threads_) {
                    task(context, index);
                }
            }
            {
                std::lock_guard<std::mutex> lock(mutex_);
                ++done_;
            }
            done_cv_.notify_one();
        }
    }

    std::mutex mutex_;
    std::condition_variable start_cv_;
    std::condition_variable done_cv_;
    std::vector<std::thread> workers_;
    Task task_ = nullptr;
    void* context_ = nullptr;
    int count_ = 0;
    int worker_count_ = 0;
    int total_threads_ = 1;
    int done_ = 0;
    uint64_t generation_ = 0;
    bool shutdown_ = false;
};

class VlVoiceAllocator {
public:
    static constexpr uint8_t noVoice = 8;

    struct Allocation {
        uint8_t voice = noVoice;
        bool reassigned = false;
        bool stoleActiveNote = false;
    };

    void reset() {
        slots_.fill({});
        configured_channels_.fill(kUnassignedChannel);
        configured_ = false;
        clock_ = 0;
    }

    bool configureVoice(uint8_t voice, uint8_t channel) {
        if (voice >= slots_.size() || channel >= 16) {
            return false;
        }
        configured_ = true;
        if (configured_channels_[voice] == channel) {
            return false;
        }
        configured_channels_[voice] = channel;
        slots_[voice] = {};
        return true;
    }

    Allocation noteOn(uint8_t channel, uint8_t note) {
        if (!configured_) {
            return noteOnMonophonic(0, channel, note);
        }
        const size_t assigned = countAssigned(channel);
        if (assigned == 0) {
            return {};
        }
        if (assigned == 1) {
            return noteOnMonophonic(findConfigured(channel), channel, note);
        }
        uint8_t voice = findIdle(channel);
        if (voice == noVoice) {
            voice = findUnassigned(channel);
        }
        if (voice == noVoice) {
            voice = findOldest(channel, false);
        }
        if (voice == noVoice) {
            voice = findOldest(channel, true);
        }
        if (voice == noVoice) {
            return {};
        }
        auto& slot = slots_[voice];
        const Allocation result{voice, slot.channel != channel, slot.active};
        slot.channel = channel;
        slot.note = note;
        slot.active = true;
        slot.held_notes = {};
        slot.age = ++clock_;
        return result;
    }

    uint8_t noteOff(uint8_t channel, uint8_t note) {
        if (!configured_) {
            return noteOffMonophonic(0, channel, note);
        }
        const size_t assigned = countAssigned(channel);
        if (assigned == 0) {
            return noVoice;
        }
        if (assigned == 1) {
            return noteOffMonophonic(findConfigured(channel), channel, note);
        }
        uint8_t found = noVoice;
        uint64_t oldest = std::numeric_limits<uint64_t>::max();
        for (uint8_t voice = 0; voice < slots_.size(); ++voice) {
            const auto& slot = slots_[voice];
            if (slot.active && slot.channel == channel && slot.note == note &&
                slot.age < oldest) {
                found = voice;
                oldest = slot.age;
            }
        }
        if (found != noVoice) {
            slots_[found].active = false;
        }
        return found;
    }

    uint8_t channel(uint8_t voice) const {
        return voice < slots_.size() ? slots_[voice].channel
                                     : kUnassignedChannel;
    }

    bool active(uint8_t voice) const {
        return voice < slots_.size() && slots_[voice].active;
    }

    bool hasExplicitConfiguration() const { return configured_; }

    void releaseChannel(uint8_t channel) {
        for (auto& slot : slots_) {
            if (slot.channel == channel) {
                slot.active = false;
                slot.held_notes = {};
            }
        }
    }

private:
    struct Slot {
        uint8_t channel = kUnassignedChannel;
        uint8_t note = 0;
        bool active = false;
        uint64_t age = 0;
        std::array<uint16_t, 128> held_notes{};
    };

    Allocation noteOnMonophonic(uint8_t voice, uint8_t channel,
                                uint8_t note) {
        auto& slot = slots_[voice];
        const bool reassigned = slot.channel != channel;
        const bool stole = slot.active;
        if (reassigned) {
            slot.held_notes = {};
        }
        slot.channel = channel;
        slot.note = note;
        if (slot.held_notes[note] != std::numeric_limits<uint16_t>::max()) {
            ++slot.held_notes[note];
        }
        slot.active = true;
        slot.age = ++clock_;
        return {voice, reassigned, stole};
    }

    uint8_t noteOffMonophonic(uint8_t voice, uint8_t channel,
                              uint8_t note) {
        if (voice == noVoice ||
            slots_[voice].channel == kUnassignedChannel) {
            return noVoice;
        }
        auto& slot = slots_[voice];
        if (slot.channel == channel && slot.held_notes[note] != 0) {
            --slot.held_notes[note];
        }
        slot.active = false;
        for (const auto count : slot.held_notes) {
            if (count != 0) {
                slot.active = true;
                break;
            }
        }
        return voice;
    }

    size_t countAssigned(uint8_t channel) const {
        size_t count = 0;
        for (const auto configured : configured_channels_) {
            count += configured == channel ? 1u : 0u;
        }
        return count;
    }

    uint8_t findConfigured(uint8_t channel) const {
        for (uint8_t voice = 0; voice < slots_.size(); ++voice) {
            if (configured_channels_[voice] == channel) {
                return voice;
            }
        }
        return noVoice;
    }

    uint8_t findIdle(uint8_t channel) const {
        for (uint8_t voice = 0; voice < slots_.size(); ++voice) {
            if (!slots_[voice].active && slots_[voice].channel == channel) {
                return voice;
            }
        }
        return noVoice;
    }

    uint8_t findUnassigned(uint8_t channel) const {
        for (uint8_t voice = 0; voice < slots_.size(); ++voice) {
            if (configured_channels_[voice] == channel &&
                slots_[voice].channel == kUnassignedChannel) {
                return voice;
            }
        }
        return noVoice;
    }

    uint8_t findOldest(uint8_t channel, bool active) const {
        uint8_t found = noVoice;
        uint64_t oldest = std::numeric_limits<uint64_t>::max();
        for (uint8_t voice = 0; voice < slots_.size(); ++voice) {
            if (configured_channels_[voice] == channel &&
                slots_[voice].active == active &&
                slots_[voice].age < oldest) {
                found = voice;
                oldest = slots_[voice].age;
            }
        }
        return found;
    }

    std::array<Slot, 8> slots_{};
    std::array<uint8_t, 8> configured_channels_ = [] {
        std::array<uint8_t, 8> result{};
        result.fill(kUnassignedChannel);
        return result;
    }();
    bool configured_ = false;
    uint64_t clock_ = 0;
};

struct SetupEvent {
    enum class Kind {
        shortMessage,
        sysex,
    } kind = Kind::shortMessage;
    uint8_t channel = 0;
    uint32_t packed = 0;
    std::vector<uint8_t> bytes;
};

struct VlVoiceRuntime {
    std::unique_ptr<PvlEngine> engine;
    uint8_t channel = kUnassignedChannel;
    bool started = false;
    bool prepared = false;
};

}  // namespace

struct CompositeEngine::Impl {
    std::unique_ptr<OriginalSynth> base;
    PluginOptions options;
    bool configured = false;
    bool bus_mode = false;

    std::array<uint8_t, 16> bank_msb{};
    std::array<uint8_t, 16> bank_lsb{};
    std::array<uint8_t, 16> part_rcv_channel{};
    std::array<bool, 16> bank_select_receive{};
    std::array<std::array<uint16_t, 128>, 16> held_vl_notes{};
    std::array<std::array<uint16_t, 128>, 16> held_xg_notes{};
    std::array<bool, 16> held_vl_sustain{};
    std::array<bool, 16> held_xg_sustain{};

    bool pvl_active = false;
    bool pvl_disabled = false;
    bool explicit_assignments = false;
    std::array<VlVoiceRuntime, 8> voices;
    VlVoiceAllocator allocator;
    std::vector<SetupEvent> vl_setup;
    size_t vl_setup_sysex_bytes = 0;
    bool vl_setup_frozen = false;

    bool sg_active = false;
    bool sg_disabled = false;
    bool sg_started = false;
    std::unique_ptr<SgEngine> sg;
    std::vector<SetupEvent> sg_setup;
    size_t sg_setup_sysex_bytes = 0;
    bool sg_setup_frozen = false;
    uint32_t sg_route_mask = 0;

    std::array<std::array<int32_t, kExternalBusFrames * 2>, 4> accum{};
    std::array<int16_t, kExternalBusFrames * 2 * 4> bus{};
    std::array<std::array<int16_t, kExternalBusFrames * 2>, 4> temp{};
    using VoicePlanes =
        std::array<std::array<int16_t, kExternalBusFrames * 2>, 4>;
    std::array<VoicePlanes, 8> voice_temp{};
    std::array<std::unique_ptr<PvlEngine>, 8> preloaded;
    std::array<std::exception_ptr, 8> preload_errors{};
    std::array<std::exception_ptr, 8> render_errors{};
    ParallelFor pool;
    int render_frames = 0;

    ~Impl() { pool.shutdown(); }

    void configure(const std::string& metadata_path,
                   const std::string& wave_path, int rate_hz, int polyphony,
                   int cpu_limit, bool reverb, bool chorus, bool variation) {
        // Start from the XG defaults (part receive channels map 0..15 and
        // Receive Bank Select is on). Without this, the member initializers
        // leave every part mapped to channel 0 and Bank Select disabled until
        // a reset SysEx, so VL bank selection via CC0/32 does not work from
        // init.
        resetRouter();
        const bool plugins_requested =
            options.pvl_enabled || options.sg_enabled;
        if (plugins_requested && rate_hz != 44100) {
            // PVL and SG VxDs only support 44.1 kHz. Keep the non-44.1 kHz
            // base playback path intact and fall back to base XG tones.
            if (options.verbose) {
                std::fprintf(stderr,
                             "PVL/SG disabled at %d Hz; using base XG "
                             "fallback\n",
                             rate_hz);
            }
            pvl_active = false;
            sg_active = false;
            bus_mode = false;
        } else {
            if (options.pvl_enabled && options.pvl_driver.empty()) {
                throw std::runtime_error(
                    "PVL is enabled but no Sxgpvknl.vxd path is configured");
            }
            if (options.sg_enabled && options.sg_driver.empty()) {
                throw std::runtime_error(
                    "SG is enabled but no sxgsgknl.vxd path is configured");
            }
            auto driver_exists = [](const std::string& path) {
                if (path.empty()) {
                    return false;
                }
                std::error_code ec;
                return std::filesystem::is_regular_file(path, ec);
            };
            pvl_active = options.pvl_enabled;
            sg_active = options.sg_enabled;
            if (pvl_active && !driver_exists(options.pvl_driver)) {
                if (options.verbose) {
                    std::fprintf(stderr,
                                 "PVL disabled: driver not found: %s\n",
                                 options.pvl_driver.c_str());
                }
                pvl_active = false;
            }
            if (sg_active && !driver_exists(options.sg_driver)) {
                if (options.verbose) {
                    std::fprintf(stderr,
                                 "SG disabled: driver not found: %s\n",
                                 options.sg_driver.c_str());
                }
                sg_active = false;
            }
            bus_mode = pvl_active || sg_active;
        }
        base->configure(metadata_path, wave_path, rate_hz, polyphony,
                        cpu_limit, reverb, chorus, variation);
        if (pvl_active) {
            try {
                startPvlPool();
                preloadPvlEngines();
            } catch (const std::exception& error) {
                if (options.verbose) {
                    std::fprintf(stderr,
                                 "PVL disabled after initialization failure: "
                                 "%s\n",
                                 error.what());
                }
                disablePvl();
                bus_mode = pvl_active || sg_active;
            }
        }
        configured = true;
    }

    void startPvlPool() {
        const unsigned hardware = std::thread::hardware_concurrency();
        const int threads = std::max(
            1, std::min(8, hardware == 0 ? 1 : static_cast<int>(hardware)));
        pool.configureThreadCount(threads);
    }

    static void initializePreloadedTask(void* context, int index) {
        auto* self = static_cast<Impl*>(context);
        try {
            self->preloaded[static_cast<size_t>(index)]->initialize(
                1, self->options.rate_hz);
        } catch (...) {
            self->preload_errors[static_cast<size_t>(index)] =
                std::current_exception();
        }
    }

    void preloadPvlEngines() {
        for (size_t index = 0; index < preloaded.size(); ++index) {
            auto engine = std::make_unique<PvlEngine>();
            engine->load(options.pvl_driver);
            preloaded[index] = std::move(engine);
        }
        preload_errors.fill(nullptr);
        pool.run(static_cast<int>(preloaded.size()),
                 &Impl::initializePreloadedTask, this);
        for (const auto& error : preload_errors) {
            if (error) {
                std::rethrow_exception(error);
            }
        }
    }

    void clearPreloaded() {
        for (auto& engine : preloaded) {
            if (engine) {
                engine->dispose();
                engine.reset();
            }
        }
        preload_errors.fill(nullptr);
    }

    bool isVlChannel(uint8_t channel) const {
        return pvl_active && channel < 16 && isVlBank(bank_msb[channel]);
    }

    Destination routeShortMessage(uint32_t packed) {
        const uint8_t status = static_cast<uint8_t>(packed & 0xFF);
        if (status < 0x80 || status >= 0xF0) {
            return Destination::xg;
        }
        const uint8_t channel = static_cast<uint8_t>(status & 0x0F);
        const uint8_t operation = static_cast<uint8_t>(status & 0xF0);
        const uint8_t data1 = static_cast<uint8_t>((packed >> 8) & 0x7F);
        const uint8_t data2 = static_cast<uint8_t>((packed >> 16) & 0x7F);
        const bool noteOn = operation == 0x90 && data2 != 0;
        const bool noteOff =
            operation == 0x80 || (operation == 0x90 && data2 == 0);
        const bool retainedVlNoteRelease =
            noteOff && held_vl_notes[channel][data1] != 0;
        const bool sustain = operation == 0xB0 && data1 == 64;
        const bool retainedVlSustainRelease =
            sustain && data2 < 64 && held_vl_sustain[channel];
        const bool clearsHeldNotes =
            operation == 0xB0 && (data1 == 120 || data1 == 123);
        const bool retainedVlAllNotesOff =
            clearsHeldNotes &&
            (hasHeldNotes(held_vl_notes[channel]) ||
             held_vl_sustain[channel]);
        const bool retainedXgNoteRelease =
            noteOff && held_xg_notes[channel][data1] != 0;
        const bool retainedXgSustainRelease =
            sustain && data2 < 64 && held_xg_sustain[channel];
        const bool retainedXgAllNotesOff =
            clearsHeldNotes &&
            (hasHeldNotes(held_xg_notes[channel]) ||
             held_xg_sustain[channel]);

        if (operation == 0xB0 && data1 == 0) {
            if (bank_select_receive[channel]) {
                bank_msb[channel] = data2;
            }
        } else if (operation == 0xB0 && data1 == 32) {
            if (bank_select_receive[channel]) {
                bank_lsb[channel] = data2;
            }
        }

        const bool isVl = isVlChannel(channel);
        if (noteOn) {
            auto& count =
                isVl ? held_vl_notes[channel][data1]
                     : held_xg_notes[channel][data1];
            if (count != std::numeric_limits<uint16_t>::max()) {
                ++count;
            }
        } else if (noteOff) {
            if (held_vl_notes[channel][data1] != 0) {
                --held_vl_notes[channel][data1];
            }
            if (held_xg_notes[channel][data1] != 0) {
                --held_xg_notes[channel][data1];
            }
        }
        if (sustain) {
            if (data2 >= 64) {
                (isVl ? held_vl_sustain[channel]
                      : held_xg_sustain[channel]) = true;
            } else {
                held_vl_sustain[channel] = false;
                held_xg_sustain[channel] = false;
            }
        }
        if (clearsHeldNotes) {
            held_vl_notes[channel].fill(0);
            held_xg_notes[channel].fill(0);
        }

        const bool bankSelection = isBankSelect(packed);
        if (bankSelection) {
            return Destination::both;
        }
        if (!isVl && (retainedVlNoteRelease || retainedVlSustainRelease ||
                      retainedVlAllNotesOff)) {
            return Destination::both;
        }
        if (isVl && (retainedXgNoteRelease || retainedXgSustainRelease ||
                     retainedXgAllNotesOff)) {
            return Destination::both;
        }
        return isVl ? Destination::vl : Destination::xg;
    }

    static bool hasHeldNotes(const std::array<uint16_t, 128>& notes) {
        return std::any_of(notes.begin(), notes.end(),
                           [](uint16_t count) { return count != 0; });
    }

    void resetRouter() {
        bank_msb.fill(0);
        bank_lsb.fill(0);
        for (uint8_t i = 0; i < 16; ++i) {
            part_rcv_channel[i] = i;
        }
        bank_select_receive.fill(true);
        for (auto& channel : held_vl_notes) {
            channel.fill(0);
        }
        for (auto& channel : held_xg_notes) {
            channel.fill(0);
        }
        held_vl_sustain.fill(false);
        held_xg_sustain.fill(false);
    }

    void disablePvl() {
        pvl_disabled = true;
        pvl_active = false;
        pool.shutdown();
        clearPreloaded();
        for (auto& voice : voices) {
            if (voice.engine) {
                voice.engine->dispose();
                voice.engine.reset();
            }
            voice.channel = kUnassignedChannel;
            voice.started = false;
            voice.prepared = false;
        }
        allocator.reset();
        held_vl_notes.fill({});
        held_vl_sustain.fill(false);
    }

    void disableSg() {
        sg_disabled = true;
        sg_active = false;
        sg_started = false;
        sg_route_mask = 0;
        if (sg) {
            sg->dispose();
            sg.reset();
        }
    }

    void resetPvlPlayback() {
        // Keep the already-initialized PVL VxD instances alive across a MIDI
        // system reset so the next notes do not pay an audio-thread startup
        // stall. Silence each old channel, then re-arm setup on the next note.
        for (auto& voice : voices) {
            if (voice.engine) {
                if (voice.channel != kUnassignedChannel) {
                    const uint8_t native_channel =
                        explicit_assignments ? kCanonicalVlChannel
                                             : voice.channel;
                    try {
                        sendVlShort(*voice.engine, 0x000078B0u,
                                    native_channel);
                    } catch (...) {
                        voice.engine->dispose();
                        voice.engine.reset();
                    }
                }
            }
            voice.channel = kUnassignedChannel;
            voice.started = false;
            voice.prepared = false;
        }
        allocator.reset();
        explicit_assignments = false;
        vl_setup.clear();
        vl_setup_sysex_bytes = 0;
        vl_setup_frozen = false;
    }

    void recordVlSetupShort(uint8_t channel, uint32_t packed) {
        if (vl_setup_frozen) {
            return;
        }
        if (vl_setup.size() >= kMaxSetupEvents) {
            vl_setup_frozen = true;
            return;
        }
        SetupEvent event;
        event.kind = SetupEvent::Kind::shortMessage;
        event.channel = channel;
        event.packed = packed;
        vl_setup.push_back(std::move(event));
    }

    void recordVlSetupSysex(const std::vector<uint8_t>& bytes) {
        if (vl_setup_frozen) {
            return;
        }
        if (vl_setup.size() >= kMaxSetupEvents ||
            bytes.size() >
                kMaxSetupSysexBytes - vl_setup_sysex_bytes) {
            vl_setup_frozen = true;
            return;
        }
        SetupEvent event;
        event.kind = SetupEvent::Kind::sysex;
        event.bytes = bytes;
        vl_setup_sysex_bytes += bytes.size();
        vl_setup.push_back(std::move(event));
    }

    void recordSgSetupShort(uint8_t status, uint8_t d1, uint8_t d2) {
        if (sg_setup_frozen) {
            return;
        }
        if (sg_setup.size() >= kMaxSetupEvents) {
            sg_setup_frozen = true;
            return;
        }
        SetupEvent event;
        event.kind = SetupEvent::Kind::shortMessage;
        event.packed = static_cast<uint32_t>(status) |
                       (static_cast<uint32_t>(d1) << 8) |
                       (static_cast<uint32_t>(d2) << 16);
        sg_setup.push_back(std::move(event));
    }

    void recordSgSetupSysex(const std::vector<uint8_t>& bytes) {
        if (sg_setup_frozen) {
            return;
        }
        if (sg_setup.size() >= kMaxSetupEvents ||
            bytes.size() > kMaxSetupSysexBytes - sg_setup_sysex_bytes) {
            sg_setup_frozen = true;
            return;
        }
        SetupEvent event;
        event.kind = SetupEvent::Kind::sysex;
        event.bytes = bytes;
        sg_setup_sysex_bytes += bytes.size();
        sg_setup.push_back(std::move(event));
    }

    void applyXgPartSysex(const std::vector<uint8_t>& bytes) {
        uint8_t part = 0;
        uint8_t low = 0;
        const uint8_t* data = nullptr;
        size_t len = 0;
        if (!decode_xg_part_sysex(bytes, part, low, data, len) || len == 0) {
            return;
        }
        if (low == 0x04) {
            const uint8_t channel = data[0] & 0x7F;
            part_rcv_channel[part] = channel >= 0x40 ? 127 : channel;
            return;
        }
        const uint8_t channel = part_rcv_channel[part];
        if (channel >= 16) {
            return;
        }
        if (low == 0x01) {
            bank_msb[channel] = data[0] & 0x7F;
        } else if (low == 0x02) {
            bank_lsb[channel] = data[0] & 0x7F;
        } else if (low == 0x40) {
            bank_select_receive[channel] = (data[0] & 0x7F) != 0;
        }
    }

    void sendVlSysex(PvlEngine& engine, const std::vector<uint8_t>& bytes,
                     uint8_t source_channel, uint8_t native_channel) {
        const VlSysexRoute route =
            routeVlSysex(bytes, part_rcv_channel, source_channel);
        if (route == VlSysexRoute::passThrough) {
            engine.send_long(bytes);
            return;
        }
        if (route == VlSysexRoute::drop) {
            return;
        }
        std::vector<uint8_t> remapped = bytes;
        if (route == VlSysexRoute::remapPart) {
            remapped[5] = native_channel;
        } else {
            remapped[6] = 0;
            remapped[7] = native_channel;
        }
        engine.send_long(remapped);
    }

    void sendVlShort(PvlEngine& engine, uint32_t packed,
                     uint8_t native_channel) {
        const uint32_t native = remapShortMessage(packed, native_channel);
        const uint8_t status = static_cast<uint8_t>(native & 0xFF);
        const uint8_t d1 = static_cast<uint8_t>((native >> 8) & 0xFF);
        const uint8_t d2 = static_cast<uint8_t>((native >> 16) & 0xFF);
        engine.send_short(status, d1, d2);
    }

    void warmupPvl(PvlEngine& engine) {
        std::array<int16_t, 512> dry{};
        std::array<int16_t, 512> reverb{};
        std::array<int16_t, 512> chorus{};
        std::array<int16_t, 512> variation{};
        engine.render(dry.data(), reverb.data(), chorus.data(),
                      variation.data(), 256);
    }

    void replayVlSetup(VlVoiceRuntime& voice, uint8_t native_channel) {
        for (const auto& event : vl_setup) {
            if (event.kind == SetupEvent::Kind::shortMessage) {
                if (event.channel == voice.channel) {
                    sendVlShort(*voice.engine, event.packed, native_channel);
                }
            } else {
                sendVlSysex(*voice.engine, event.bytes, voice.channel,
                            native_channel);
            }
        }
    }

    void resetVlVoiceForChannel(VlVoiceRuntime& voice,
                                uint8_t previous_native_channel,
                                uint8_t native_channel) {
        // Mirror hybrid voice reassignment: restore the target channel's VL
        // SysEx and controller/program state, stop old notes, then play the
        // new note on the existing worker instead of rebuilding the VxD.
        for (const auto& event : vl_setup) {
            if (event.kind == SetupEvent::Kind::sysex) {
                sendVlSysex(*voice.engine, event.bytes, voice.channel,
                            native_channel);
            }
        }
        if (previous_native_channel != kUnassignedChannel) {
            sendVlShort(*voice.engine, 0x000078B0u,
                        previous_native_channel);
        }
        sendVlShort(*voice.engine, 0x000078B0u, native_channel);
        for (const auto& event : vl_setup) {
            if (event.kind == SetupEvent::Kind::shortMessage &&
                event.channel == voice.channel) {
                sendVlShort(*voice.engine, event.packed, native_channel);
            }
        }
        // Re-run the silent warm-up transaction after re-applying setup so
        // the generated renderer consumes it before the real note. Without
        // this, the first note after a reset/channel change is swallowed.
        warmupPvl(*voice.engine);
        voice.prepared = true;
    }

    bool ensureVoiceEngine(uint8_t voice_index, uint8_t source_channel) {
        if (voice_index >= voices.size() || !pvl_active) {
            return false;
        }
        auto& voice = voices[voice_index];
        if (!voice.engine) {
            try {
                std::unique_ptr<PvlEngine> engine;
                if (voice_index < preloaded.size() &&
                    preloaded[voice_index] != nullptr) {
                    engine = std::move(preloaded[voice_index]);
                } else {
                    engine = std::make_unique<PvlEngine>();
                    engine->load(options.pvl_driver);
                    engine->initialize(1, options.rate_hz);
                }
                voice.engine = std::move(engine);
                voice.channel = source_channel;
                voice.started = false;
                voice.prepared = false;
                const uint8_t native_channel =
                    explicit_assignments ? kCanonicalVlChannel
                                         : source_channel;
                replayVlSetup(voice, native_channel);
                warmupPvl(*voice.engine);
                voice.prepared = true;
            } catch (const std::exception& error) {
                if (options.verbose) {
                    std::fprintf(stderr,
                                 "PVL disabled after initialization failure: "
                                 "%s\n",
                                 error.what());
                }
                disablePvl();
                return false;
            }
        } else if (voice.channel != source_channel) {
            const uint8_t previous_channel = voice.channel;
            const uint8_t previous_native =
                explicit_assignments ? kCanonicalVlChannel : previous_channel;
            voice.channel = source_channel;
            try {
                const uint8_t native_channel =
                    explicit_assignments ? kCanonicalVlChannel
                                         : source_channel;
                resetVlVoiceForChannel(voice, previous_native,
                                       native_channel);
            } catch (const std::exception& error) {
                if (options.verbose) {
                    std::fprintf(stderr,
                                 "PVL disabled after channel reset failure: "
                                 "%s\n",
                                 error.what());
                }
                disablePvl();
                return false;
            }
        }
        return true;
    }

    bool processVlShort(uint32_t packed) {
        const uint8_t status = static_cast<uint8_t>(packed & 0xFF);
        const uint8_t channel = static_cast<uint8_t>(status & 0x0F);
        const uint8_t operation = static_cast<uint8_t>(status & 0xF0);
        const uint8_t data1 = static_cast<uint8_t>((packed >> 8) & 0x7F);
        const uint8_t data2 = static_cast<uint8_t>((packed >> 16) & 0x7F);
        const bool noteOn = operation == 0x90 && data2 != 0;
        const bool noteOff =
            operation == 0x80 || (operation == 0x90 && data2 == 0);
        const uint8_t native_channel =
            explicit_assignments ? kCanonicalVlChannel : channel;

        if (noteOn) {
            const auto allocation = allocator.noteOn(channel, data1);
            if (allocation.voice == VlVoiceAllocator::noVoice) {
                return true;
            }
            if (!ensureVoiceEngine(allocation.voice, channel)) {
                return false;
            }
            auto& voice = voices[allocation.voice];
            sendVlShort(*voice.engine, packed, native_channel);
            voice.started = true;
            return true;
        }
        if (noteOff) {
            const uint8_t voice_index = allocator.noteOff(channel, data1);
            if (voice_index != VlVoiceAllocator::noVoice &&
                voice_index < voices.size() && voices[voice_index].engine) {
                auto& voice = voices[voice_index];
                sendVlShort(*voice.engine, packed, native_channel);
            }
            return true;
        }

        // Non-note events are part of setup history and are forwarded to any
        // already-started voice on this source channel.
        recordVlSetupShort(channel, packed);
        if (operation == 0xB0 &&
            (data1 == 120 || data1 == 123)) {
            allocator.releaseChannel(channel);
        }
        for (auto& voice : voices) {
            if (voice.engine && voice.channel == channel) {
                sendVlShort(*voice.engine, packed, native_channel);
            }
        }
        return true;
    }

    void processVlSysex(const std::vector<uint8_t>& bytes, bool reset) {
        if (!pvl_active) {
            return;
        }
        if (reset) {
            resetPvlPlayback();
        }
        recordVlSetupSysex(bytes);

        uint8_t assigned_voice = 0;
        uint8_t assigned_channel = 0;
        const bool is_assignment =
            parseVlVoiceAssignment(bytes, assigned_voice,
                                   assigned_channel);

        for (auto& voice : voices) {
            if (!voice.engine) {
                continue;
            }
            const uint8_t native_channel =
                explicit_assignments ? kCanonicalVlChannel : voice.channel;
            try {
                sendVlSysex(*voice.engine, bytes, voice.channel,
                            native_channel);
            } catch (const std::exception& error) {
                if (options.verbose) {
                    std::fprintf(stderr,
                                 "PVL disabled after SysEx failure: %s\n",
                                 error.what());
                }
                disablePvl();
                return;
            }
        }

        if (is_assignment) {
            const bool was_explicit = explicit_assignments;
            explicit_assignments = true;
            const bool changed =
                allocator.configureVoice(assigned_voice, assigned_channel);
            auto resetAssignment = [&](VlVoiceRuntime& voice,
                                       bool previous_explicit) {
                if (voice.engine && voice.channel != kUnassignedChannel) {
                    const uint8_t previous_native =
                        previous_explicit ? kCanonicalVlChannel
                                          : voice.channel;
                    try {
                        sendVlShort(*voice.engine, 0x000078B0u,
                                    previous_native);
                    } catch (...) {
                        voice.engine->dispose();
                        voice.engine.reset();
                    }
                }
                voice.channel = kUnassignedChannel;
                voice.started = false;
                voice.prepared = false;
            };
            if (changed && assigned_voice < voices.size()) {
                resetAssignment(voices[assigned_voice], was_explicit);
            }
            if (!was_explicit) {
                // Switching from mono to explicit routing changes every
                // engine's native channel mapping. Re-arm them on next note.
                for (size_t index = 0; index < voices.size(); ++index) {
                    if (changed && index == assigned_voice) {
                        continue;
                    }
                    resetAssignment(voices[index], false);
                }
            }
        }
    }

    bool createSg() {
        try {
            auto engine = std::make_unique<SgEngine>();
            engine->load(options.sg_driver);
            engine->initialize(options.rate_hz);
            sg = std::move(engine);
            return true;
        } catch (const std::exception& error) {
            if (options.verbose) {
                std::fprintf(stderr,
                             "SG disabled after initialization failure: "
                             "%s\n",
                             error.what());
            }
            disableSg();
            return false;
        }
    }

    void replaySgSetup() {
        if (!sg) {
            return;
        }
        for (const auto& event : sg_setup) {
            if (event.kind == SetupEvent::Kind::shortMessage) {
                const uint8_t status =
                    static_cast<uint8_t>(event.packed & 0xFF);
                const uint8_t d1 =
                    static_cast<uint8_t>((event.packed >> 8) & 0xFF);
                const uint8_t d2 =
                    static_cast<uint8_t>((event.packed >> 16) & 0xFF);
                sg->send_short(status, d1, d2);
            } else {
                sg->send_long(event.bytes);
            }
        }
        sg_setup.clear();
        sg_setup_sysex_bytes = 0;
        sg_setup_frozen = true;
    }

    void updateSgRouteMask() {
        if (!sg) {
            return;
        }
        sg_route_mask = sg->route_mask();
    }

    bool processSgSysex(const std::vector<uint8_t>& bytes) {
        if (!sg_active || sg_disabled) {
            return true;
        }
        const bool configuration = isSgConfiguration(bytes);
        if (!sg_started) {
            if (configuration) {
                if (!createSg()) {
                    return false;
                }
                replaySgSetup();
                sg->send_long(bytes);
                sg_started = true;
                updateSgRouteMask();
                return true;
            }
            recordSgSetupSysex(bytes);
            return true;
        }
        try {
            sg->send_long(bytes);
            updateSgRouteMask();
            return true;
        } catch (const std::exception& error) {
            if (options.verbose) {
                std::fprintf(stderr, "SG disabled after SysEx failure: %s\n",
                             error.what());
            }
            disableSg();
            return false;
        }
    }

    void processShort(uint8_t status, uint8_t d1, uint8_t d2) {
        const uint32_t packed = static_cast<uint32_t>(status) |
                                (static_cast<uint32_t>(d1) << 8) |
                                (static_cast<uint32_t>(d2) << 16);
        const Destination destination = routeShortMessage(packed);
        // Non-note events on a VL channel are forwarded to the base engine too,
        // so a late PVL failure still leaves the base program/controller state
        // complete for capital-tone fallback. Base note events stay suppressed
        // while PVL owns the channel.
        bool send_base = destination != Destination::vl ||
                         !isNoteOperation(packed);

        if (pvl_active && destination != Destination::xg) {
            bool handled = true;
            try {
                handled = processVlShort(packed);
            } catch (const std::exception& error) {
                if (options.verbose) {
                    std::fprintf(stderr,
                                 "PVL disabled after MIDI failure: %s\n",
                                 error.what());
                }
                disablePvl();
                handled = false;
            }
            if (!handled && !pvl_active) {
                send_base = true;
            }
        }

        if (sg_active && !sg_disabled) {
            if (sg_started) {
                try {
                    sg->send_short(status, d1, d2);
                } catch (const std::exception& error) {
                    if (options.verbose) {
                        std::fprintf(stderr,
                                     "SG disabled after MIDI failure: %s\n",
                                     error.what());
                    }
                    disableSg();
                }
                if (sg_started && isNoteOperation(packed)) {
                    const uint8_t channel =
                        static_cast<uint8_t>(status & 0x0F);
                    if ((sg_route_mask & (1u << channel)) != 0) {
                        send_base = false;
                    }
                }
            } else {
                recordSgSetupShort(status, d1, d2);
            }
        }

        if (send_base) {
            base->push_short(status, d1, d2);
        }
    }

    void processLong(const std::vector<uint8_t>& bytes) {
        if (bytes.empty()) {
            return;
        }
        const SysExInfo info = classify_sysex(bytes);
        const bool reset = is_reset_sysex(info);
        base->push_long(bytes);
        if (reset) {
            resetRouter();
            if (info.kind == SysExKind::GmReset) {
                bank_select_receive.fill(false);
            }
        } else {
            applyXgPartSysex(bytes);
        }

        if (pvl_active) {
            processVlSysex(bytes, reset);
        }

        if (sg_active && !sg_disabled) {
            (void)processSgSysex(bytes);
        }
    }

    static void renderPvlVoiceTask(void* context, int index) {
        auto* self = static_cast<Impl*>(context);
        const size_t slot = static_cast<size_t>(index);
        auto& voice = self->voices[slot];
        if (!voice.engine || !voice.started) {
            return;
        }
        auto& planes = self->voice_temp[slot];
        try {
            voice.engine->render(
                planes[0].data(), planes[1].data(), planes[2].data(),
                planes[3].data(), self->render_frames);
        } catch (...) {
            self->render_errors[slot] = std::current_exception();
        }
    }

    void renderPlugins(int frames) {
        // frames is a multiple of 16 (Output 44.1 kHz frames); both PVL and
        // SG render at 44.1 kHz. The base command-20 external bus runs at the
        // base engine's internal 3/4 rate (33.075 kHz at 44.1 kHz output).
        if (frames <= 0 || frames > kExternalBusFrames || (frames % 4) != 0) {
            throw std::runtime_error(
                "plugin render block must be a multiple of 4 frames");
        }
        const int internal_frames = (frames * 3) / 4;
        for (auto& plane : accum) {
            std::fill(plane.begin(), plane.end(), 0);
        }
        auto add_plane = [&](size_t plane, const int16_t* samples,
                             int frames_count) {
            const size_t count = static_cast<size_t>(frames_count) * 2;
            auto& target = accum[plane];
            for (size_t i = 0; i < count; ++i) {
                target[i] += samples[i];
            }
        };
        if (pvl_active) {
            std::array<size_t, 8> active{};
            int active_count = 0;
            for (size_t index = 0; index < voices.size(); ++index) {
                if (voices[index].engine && voices[index].started) {
                    active[active_count++] = index;
                }
            }
            if (active_count > 0) {
                render_errors.fill(nullptr);
                render_frames = frames;
                bool failed = false;
                if (active_count == 1) {
                    const size_t index = active[0];
                    try {
                        auto& planes = voice_temp[index];
                        voices[index].engine->render(
                            planes[0].data(), planes[1].data(),
                            planes[2].data(), planes[3].data(), frames);
                    } catch (const std::exception& error) {
                        if (options.verbose) {
                            std::fprintf(
                                stderr,
                                "PVL disabled after render failure: %s\n",
                                error.what());
                        }
                        disablePvl();
                        failed = true;
                    }
                } else {
                    pool.run(static_cast<int>(voices.size()),
                             &Impl::renderPvlVoiceTask, this);
                    for (const auto& error : render_errors) {
                        if (!error) {
                            continue;
                        }
                        if (options.verbose) {
                            try {
                                std::rethrow_exception(error);
                            } catch (const std::exception& exception) {
                                std::fprintf(
                                    stderr,
                                    "PVL disabled after render failure: "
                                    "%s\n",
                                    exception.what());
                            } catch (...) {
                                std::fprintf(
                                    stderr,
                                    "PVL disabled after render failure\n");
                            }
                        }
                        disablePvl();
                        failed = true;
                        break;
                    }
                }
                if (!failed) {
                    for (int item = 0; item < active_count; ++item) {
                        const size_t index = active[item];
                        for (size_t plane = 0; plane < 4; ++plane) {
                            add_plane(plane, voice_temp[index][plane].data(),
                                      frames);
                        }
                    }
                }
            }
        }
        if (sg_active && sg_started && sg) {
            try {
                sg->render(temp[0].data(), temp[1].data(), temp[2].data(),
                           temp[3].data(), frames);
                for (size_t plane = 0; plane < 4; ++plane) {
                    add_plane(plane, temp[plane].data(), frames);
                }
            } catch (const std::exception& error) {
                if (options.verbose) {
                    std::fprintf(stderr,
                                 "SG disabled after render failure: %s\n",
                                 error.what());
                }
                disableSg();
            }
        }
        const size_t internal_samples =
            static_cast<size_t>(internal_frames) * 2;
        for (size_t plane = 0; plane < 4; ++plane) {
            int16_t* const destination =
                bus.data() + plane * (kExternalBusFrames * 2);
            downsamplePlane4To3(accum[plane], frames, destination);
            if (internal_samples < kExternalBusFrames * 2) {
                std::fill(destination + internal_samples,
                          destination + kExternalBusFrames * 2,
                          int16_t{0});
            }
        }
    }

    void render(int16_t* pcm, int frames) {
        if (frames <= 0 || pcm == nullptr) {
            return;
        }
        if (!bus_mode) {
            base->render(pcm, frames);
            return;
        }
        // Base command-20 processing advances 16-frame-aligned blocks: the
        // internal rate scaling and MMX loops expect a multiple of 16 output
        // frames. Keep the plugin engines and resampler on the same padded
        // cadence, then copy only the requested frames.
        const int padded = (frames + 15) & ~15;
        std::vector<int16_t> padded_pcm;
        int16_t* output = pcm;
        if (padded != frames) {
            padded_pcm.assign(static_cast<size_t>(padded) * 2, 0);
            output = padded_pcm.data();
        }
        int rendered = 0;
        while (rendered < padded) {
            const int count = std::min(padded - rendered,
                                       kExternalBusFrames);
            renderPlugins(count);
            base->render_with_bus(
                output + static_cast<size_t>(rendered) * 2, count,
                bus.data());
            rendered += count;
        }
        if (output != pcm) {
            std::memcpy(pcm, output,
                        static_cast<size_t>(frames) * 2 * sizeof(int16_t));
        }
    }
};

CompositeEngine::CompositeEngine(std::unique_ptr<OriginalSynth> base,
                                 PluginOptions options) {
    if (base == nullptr) {
        throw std::runtime_error("composite engine requires a base engine");
    }
    auto implementation = std::make_unique<Impl>();
    implementation->base = std::move(base);
    implementation->options = std::move(options);
    impl_ = std::move(implementation);
}

CompositeEngine::~CompositeEngine() = default;

void CompositeEngine::configure(const std::string& metadata_path,
                                const std::string& wave_path, int rate_hz,
                                int polyphony, int cpu_limit, bool reverb,
                                bool chorus, bool variation) {
    impl_->configure(metadata_path, wave_path, rate_hz, polyphony, cpu_limit,
                     reverb, chorus, variation);
}

void CompositeEngine::push_short(uint8_t status, uint8_t d1, uint8_t d2) {
    if (!impl_->configured) {
        throw std::runtime_error("composite engine not configured");
    }
    impl_->processShort(status, d1, d2);
}

void CompositeEngine::push_long(const std::vector<uint8_t>& data) {
    if (!impl_->configured) {
        throw std::runtime_error("composite engine not configured");
    }
    impl_->processLong(data);
}

void CompositeEngine::render(int16_t* pcm, int frames) {
    if (!impl_->configured) {
        throw std::runtime_error("composite engine not configured");
    }
    impl_->render(pcm, frames);
}

#else

struct CompositeEngine::Impl {};

CompositeEngine::CompositeEngine(std::unique_ptr<OriginalSynth>, PluginOptions) {
    throw std::runtime_error(
        "PVL/SG plugin playback requires 32-bit Windows");
}
CompositeEngine::~CompositeEngine() = default;

void CompositeEngine::configure(const std::string&, const std::string&, int,
                                int, int, bool, bool, bool) {}
void CompositeEngine::push_short(uint8_t, uint8_t, uint8_t) {}
void CompositeEngine::push_long(const std::vector<uint8_t>&) {}
void CompositeEngine::render(int16_t*, int) {}

#endif

}  // namespace sxg
