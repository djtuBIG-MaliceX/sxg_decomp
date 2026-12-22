// Native engine facade tying the voice pool, voice renderer, and effect chain together.
#pragma once

#include "sxg_dsp.hpp"
#include "sxg_render_pipeline.hpp"
#include "sxg_midi_state.hpp"
#include "sxg_reverb.hpp"
#include "sxg_tables.hpp"
#include "sxg_voice.hpp"
#include "sxg_voice_param.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace sxg {

class NativeEngine {
public:
    void configure(const ParamTables& param_tables,
                   const StaticTables& render_tables,
                   const std::vector<uint8_t>& wave,
                   const Metadata* metadata = nullptr);
    void reset_voices();
    void set_metadata(const Metadata* metadata) { metadata_ = metadata; }
    void set_sample_rate(int rate_hz);
    bool note_on(int channel, int note, int velocity,
                 int bank_msb = 0, int bank_lsb = 0, int program = 0);
    void note_off(int channel, int note);
    void all_notes_off();
    void all_notes_off(int channel);
    void all_sound_off(int channel);
    void control_change(int channel, int cc, int value);
    void program_change(int channel, int program);
    void pitch_bend(int channel, int lsb, int msb);
    void channel_pressure(int channel, int value);
    void poly_aftertouch(int channel, int note, int value);
    void reset_controllers();
    void reset_controllers(int channel);
    void reset_all_parts();
    int release_time(int channel) const;
    int reverb_send(int channel) const;
    const PartState& part(int channel) const { return parts_[static_cast<size_t>(channel < 0 ? 0 : (channel > 15 ? 15 : channel))]; }

    VoiceParamEngine& params() { return params_; }
    dsp::EffectState& effect_state() { return effect_state_; }
    EffectConfig& effects() { return effects_; }
    ReverbState& reverb() { return reverb_; }

    bool render_block(int frames, int16_t* pcm, int ratio = 4,
                      int master_l = 4080, int master_r = 4080);

private:
    VoiceParamEngine params_{};
    std::array<VoiceParamState, 512> primary_{};
    std::array<VoiceParamState, 512> spare_{};
    VoiceRenderTables render_tables_{};
    VoiceRenderEnv env_{};
    ReverbState reverb_{};
    std::vector<float> reverb_buffer_;
    dsp::EffectState effect_state_{};
    EffectConfig effects_{};
    std::vector<float> ring_;
    std::vector<float> temp_;
    float ring_states_[4][2]{};
    float out_state_[2]{};
    const Metadata* metadata_ = nullptr;
    struct DrumSetupOverride {
        uint16_t mask = 0;
        uint8_t cutoff = 64;
        uint8_t resonance = 64;
        uint8_t attack = 64;
        uint8_t decay = 64;
        uint8_t pitch_coarse = 64;
        uint8_t pitch_fine = 64;
        uint8_t level = 100;
        uint8_t pan = 64;
        uint8_t reverb_send = 40;
        uint8_t chorus_send = 0;
        uint8_t variation_send = 0;
    };
    std::array<PartState, 16> parts_{};
    std::array<DrumSetupOverride, 128> drum_setup_{};
    std::array<int16_t, 512> voice_note_{};
    std::array<int8_t, 512> voice_channel_{};
    std::array<uint8_t, 512> voice_release_base_{};
    std::array<int8_t, 512> voice_sound106_{};
    std::array<uint8_t, 512> voice_drum_{};
    std::array<int16_t, 512> voice_base_pitch_cents_{};
    std::array<uint8_t, 512> voice_pending_release_{};
    std::array<uint8_t, 512> voice_held_sustain_{};
    std::array<uint8_t, 512> voice_held_sostenuto_{};
    std::array<uint8_t, 512> voice_sostenuto_captured_{};

    void release_voice(int index, int channel);
    void refresh_voice_pitch(int channel);
    void apply_rpn_nrpn(int channel);
    void deactivate_index(int index);
};

}  // namespace sxg
