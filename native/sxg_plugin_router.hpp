#pragma once

#include "sxg_plugin_bus.hpp"
#include "sxg_pvl_engine.hpp"
#include "sxg_sg_engine.hpp"

#include <array>
#include <cstdint>
#include <deque>
#include <functional>
#include <limits>
#include <memory>
#include <string>
#include <vector>

namespace sxg {

// Portable PVL/SG MIDI router and plugin-bus renderer. Mirrors the routing,
// per-voice VL engine pool, SG lazy setup replay, retain-XG release logic,
// voice assignment handling, and reset/reassignment behavior of the original
// 32-bit plugin composition engine.
class PluginRouter {
public:
    struct Options {
        bool pvl_enabled = false;
        bool sg_enabled = false;
        // Clock the PVL/SG cores themselves run on. Both VxD reconstructions
        // are 44.1 kHz-only; anything else disables them.
        int rate_hz = 44100;
        // Frame rate `render_bus` delivers at. Defaults to the engine clock;
        // a host running at another rate (a 48 kHz DAW, for example) gets the
        // planes resampled to its own clock instead of a silently empty bus.
        int output_rate_hz = 44100;
        int pvl_polyphony = 8;
        bool verbose = false;
        // When true, reset_pvl_playback() disposes/recreates PVL voice
        // engines so latched VL physical-model state cannot survive a
        // system reset/restart. Default false retains initialized engines.
        bool alternate_plugin_synth_reset = false;
    };

    explicit PluginRouter(Options options);
    ~PluginRouter();
    PluginRouter(const PluginRouter&) = delete;
    PluginRouter& operator=(const PluginRouter&) = delete;

    void initialize();

    using BaseShortFn =
        std::function<void(uint8_t status, uint8_t d1, uint8_t d2)>;
    using BaseLongFn =
        std::function<void(const std::vector<uint8_t>& bytes)>;
    void process_short(uint8_t status, uint8_t d1, uint8_t d2,
                       const BaseShortFn& base_short);
    void process_long(const std::vector<uint8_t>& bytes,
                      const BaseLongFn& base_long);

    // Fills bus with the summed four-plane PVL/SG output for `frames` frames
    // at Options::output_rate_hz (may be called with any count up to
    // kPluginBusMaxFrames). The cores stay on their 44.1 kHz clock; the planes
    // are resampled to the requested rate when the two differ.
    void render_bus(PluginBus& bus, int frames);

    bool pvl_active() const { return pvl_active_; }
    bool sg_active() const { return sg_active_; }
    bool any_active() const { return pvl_active_ || sg_active_; }
    uint32_t sg_route_mask() const { return sg_route_mask_; }

private:
    enum class Destination { xg, vl, both };

    struct SetupEvent {
        bool sysex = false;
        uint8_t channel = 0;
        uint32_t packed = 0;
        std::vector<uint8_t> bytes;
    };

    struct VlVoiceRuntime {
        std::unique_ptr<PvlEngine> engine;
        uint8_t channel = 0xFF;
        bool started = false;
        bool prepared = false;
    };

    struct VlVoiceAllocator {
        static constexpr uint8_t kNoVoice = 8;
        struct Allocation {
            uint8_t voice = kNoVoice;
            bool reassigned = false;
            bool stole_active_note = false;
        };
        struct Slot {
            uint8_t channel = 0xFF;
            uint8_t note = 0;
            bool active = false;
            uint64_t age = 0;
            std::array<uint16_t, 128> held_notes{};
        };

        void reset();
        bool configure_voice(uint8_t voice, uint8_t channel);
        Allocation note_on(uint8_t channel, uint8_t note);
        uint8_t note_off(uint8_t channel, uint8_t note);
        uint8_t channel(uint8_t voice) const;
        bool active(uint8_t voice) const;
        bool has_explicit_configuration() const { return configured_; }
        void release_channel(uint8_t channel);

    private:
        Allocation note_on_monophonic(uint8_t voice, uint8_t channel,
                                      uint8_t note);
        uint8_t note_off_monophonic(uint8_t voice, uint8_t channel,
                                    uint8_t note);
        size_t count_assigned(uint8_t channel) const;
        uint8_t find_configured(uint8_t channel) const;
        uint8_t find_idle(uint8_t channel) const;
        uint8_t find_unassigned(uint8_t channel) const;
        uint8_t find_oldest(uint8_t channel, bool active) const;

        std::array<Slot, 8> slots_{};
        std::array<uint8_t, 8> configured_channels_{[] {
            std::array<uint8_t, 8> result{};
            result.fill(0xFF);
            return result;
        }()};
        bool configured_ = false;
        uint64_t clock_ = 0;
    };

    Destination route_short(uint32_t packed);
    void reset_routing();
    void disable_pvl();
    void disable_sg();
    bool create_sg();
    void replay_sg_setup();
    bool process_sg_sysex(const std::vector<uint8_t>& bytes);
    void add_engine_planes(const int16_t* dry, const int16_t* reverb,
                           const int16_t* chorus, const int16_t* variation,
                           int frames, int output_offset, PluginBus& bus);

    // 44.1 kHz bus body of render_bus (no rate conversion).
    void fill_bus_44k(PluginBus& bus, int frames);
    void reset_bus_resampler();

    void record_vl_setup_short(uint8_t channel, uint32_t packed);
    void record_vl_setup_sysex(const std::vector<uint8_t>& bytes);
    void apply_xg_part_sysex(const std::vector<uint8_t>& bytes);
    void send_vl_sysex(PvlEngine& engine, const std::vector<uint8_t>& bytes,
                       uint8_t source_channel, uint8_t native_channel);
    void send_vl_short(PvlEngine& engine, uint32_t packed,
                       uint8_t native_channel);
    void warmup_pvl_engine(PvlEngine& engine);
    void render_pvl_cadence();
    void clear_pvl_pending();
    void replay_vl_setup(VlVoiceRuntime& voice, uint8_t native_channel);
    void reset_vl_voice(VlVoiceRuntime& voice,
                        uint8_t previous_native_channel,
                        uint8_t native_channel);
    bool ensure_voice_engine(uint8_t voice_index, uint8_t source_channel);
    bool process_vl_short(uint32_t packed);
    void process_vl_sysex(const std::vector<uint8_t>& bytes, bool reset);
    void reset_pvl_playback();

    Options options_;
    bool pvl_active_ = false;
    bool pvl_disabled_ = false;
    bool sg_active_ = false;
    bool sg_disabled_ = false;
    bool sg_started_ = false;
    uint32_t sg_route_mask_ = 0;

    std::unique_ptr<SgEngine> sg_;

    std::array<int, 16> bank_msb_{};
    std::array<int, 16> bank_lsb_{};
    std::array<uint8_t, 16> part_rcv_channel_{};
    std::array<bool, 16> bank_select_receive_{};
    std::array<std::array<uint16_t, 128>, 16> held_vl_notes_{};
    std::array<std::array<uint16_t, 128>, 16> held_xg_notes_{};
    std::array<bool, 16> held_vl_sustain_{};
    std::array<bool, 16> held_xg_sustain_{};

    bool explicit_assignments_ = false;
    // Eight one-voice PVL engines initialized during initialize() and moved
    // into voices_ on first use, mirroring the original plugin engine pool.
    std::array<std::unique_ptr<PvlEngine>, 8> preloaded_{};
    std::array<VlVoiceRuntime, 8> voices_{};
    VlVoiceAllocator allocator_;
    std::vector<SetupEvent> vl_setup_;
    size_t vl_setup_sysex_bytes_ = 0;
    bool vl_setup_frozen_ = false;

    std::vector<SetupEvent> sg_setup_;
    size_t sg_setup_sysex_bytes_ = 0;
    bool sg_setup_frozen_ = false;

    static constexpr int kPvlRenderCadence = 256;
    std::array<int16_t, 4 * 2048 * 2> scratch_{};
    std::array<std::array<int32_t, kPvlRenderCadence * 2>, 4>
        pvl_pending_{};
    int pvl_pending_pos_ = 0;
    int pvl_pending_remaining_ = 0;

    // Rate conversion from the fixed 44.1 kHz core clock to the host clock:
    // unconsumed source frames (four planes, interleaved stereo per plane) and
    // the fractional read position inside them.
    static constexpr int kBusPlaneSamplesPerFrame = kPluginBusPlaneCount * 2;
    double bus_ratio_ = 1.0;  // source frames consumed per output frame
    double bus_src_pos_ = 0.0;
    std::deque<std::array<int32_t, kBusPlaneSamplesPerFrame>> bus_src_pending_;
    PluginBus bus_stage_;
};

}  // namespace sxg
