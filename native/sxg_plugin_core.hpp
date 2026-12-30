// Shared stateful synth instance used by the native plugin wrappers (CLAP, VST2).
#pragma once

#include "sxg_engine.hpp"
#include "sxg_plugin_router.hpp"
#include "sxg_sgp2_engine.hpp"

#include <array>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <vector>

namespace sxg {

class PluginInstance {
public:
    // Loads config.ini and the configured metadata/wave banks relative to
    // plugin_dir. Returns true when the engine is ready; on failure the
    // instance stays silent and MIDI calls are ignored.
    bool load(const std::filesystem::path& plugin_dir, const char* log_prefix);
    bool loaded() const { return loaded_; }

    double sample_rate() const { return sample_rate_; }
    void set_sample_rate(double rate);
    void reset();

    void note_on(int channel, int note, int velocity);
    void note_off(int channel, int note);
    void handle_midi_bytes(const uint8_t* data, uint32_t size);
    void handle_sysex(const uint8_t* data, uint32_t size);

    // Queue MIDI for the next render_pcm call. frame_offset is relative to
    // the start of that call (host process block). Events are applied at the
    // engine's native scheduling boundaries while rendering.
    void queue_midi_bytes(int frame_offset, const uint8_t* data, uint32_t size);
    void queue_note_on(int frame_offset, int channel, int note, int velocity);
    void queue_note_off(int frame_offset, int channel, int note);

    // Renders frames of stereo int16 PCM. The engine is clocked in its
    // native 512-frame (S-YXG50) or 64-frame (SGP2) quanta and the remains
    // are buffered across host blocks so arbitrary DAW buffer sizes stay
    // continuous. Fills pcm with silence when the engine is not loaded.
    void render_pcm(int frames, int16_t* pcm);

    NativeEngine& engine() { return engine_; }
    const NativeEngine& engine() const { return engine_; }
    Sgp2Engine& sgp2_engine() { return sgp2_engine_; }
    const Sgp2Engine& sgp2_engine() const { return sgp2_engine_; }
    bool sgp2_mode() const { return sgp2_mode_; }

 private:
    struct ScheduledEvent {
        int64_t frame = 0;
        uint64_t order = 0;
        std::vector<uint8_t> bytes;
    };

    void configure_plugins();
    void dispatch_base_short(uint8_t status, uint8_t d1, uint8_t d2);
    void dispatch_short(uint8_t status, uint8_t d1, uint8_t d2);
    void dispatch_events_through(int64_t inclusive_frame);
    void flush_late_events();
    static void native_dispatch_callback(void* context, int64_t output_offset);

    Metadata metadata_;
    bank::WaveBank wave_bank_;
    ParamTables param_tables_;
    StaticTables static_tables_;
    NativeEngine engine_;
    Sgp2Engine sgp2_engine_;
    std::unique_ptr<PluginRouter> plugins_;
    PluginBus plugin_bus_;
    bool plugin_pvl_enabled_ = true;
    bool plugin_sg_enabled_ = true;
    bool plugin_alternate_synth_reset_ = false;
    bool sgp2_mode_ = false;
    bool loaded_ = false;
    double sample_rate_ = 44100.0;
    std::array<int, 16> bank_msb_{};
    std::array<int, 16> bank_lsb_{};
    std::array<int, 16> program_{};
    std::deque<ScheduledEvent> scheduled_events_;
    std::deque<int16_t> pending_pcm_;
    uint64_t delivered_frames_ = 0;
    uint64_t event_sequence_ = 0;
};

}  // namespace sxg
