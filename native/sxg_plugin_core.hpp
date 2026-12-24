// Shared stateful synth instance used by the native plugin wrappers (CLAP, VST2).
#pragma once

#include "sxg_engine.hpp"
#include "sxg_sgp2_engine.hpp"

#include <array>
#include <cstdint>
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

    // Renders frames of stereo int16 PCM in 512-frame engine blocks.
    // Fills pcm with silence when the engine is not loaded.
    void render_pcm(int frames, int16_t* pcm);

    NativeEngine& engine() { return engine_; }
    const NativeEngine& engine() const { return engine_; }
    Sgp2Engine& sgp2_engine() { return sgp2_engine_; }
    const Sgp2Engine& sgp2_engine() const { return sgp2_engine_; }
    bool sgp2_mode() const { return sgp2_mode_; }

private:
    enum class MidiKind {
        NoteOn,
        NoteOff,
        Control,
        Program,
        PolyAftertouch,
        ChannelPressure,
        PitchBend,
    };

    struct MidiMessage {
        MidiKind kind = MidiKind::Control;
        int channel = 0;
        int a = 0;
        int b = 0;
    };

    void handle_midi(const MidiMessage& msg);

    Metadata metadata_;
    std::vector<uint8_t> wave_;
    std::vector<uint8_t> sgp2_wave_;
    ParamTables param_tables_;
    StaticTables static_tables_;
    NativeEngine engine_;
    Sgp2Engine sgp2_engine_;
    bool sgp2_mode_ = false;
    bool loaded_ = false;
    double sample_rate_ = 44100.0;
    std::array<int, 16> bank_msb_{};
    std::array<int, 16> bank_lsb_{};
    std::array<int, 16> program_{};
};

}  // namespace sxg
