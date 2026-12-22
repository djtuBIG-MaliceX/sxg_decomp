// Native engine facade tying the voice pool, voice renderer, and effect chain together.
#pragma once

#include "sxg_dsp.hpp"
#include "sxg_render_pipeline.hpp"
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
    void control_change(int channel, int cc, int value);
    void reset_controllers();
    int release_time(int channel) const;
    int reverb_send(int channel) const;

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
    std::array<int16_t, 512> voice_note_{};
    std::array<int8_t, 512> voice_channel_{};
    std::array<uint8_t, 16> release_time_{};
    std::array<uint8_t, 16> reverb_send_{};
    std::array<uint8_t, 16> volume_{};
    std::array<uint8_t, 16> pan_{};
    std::array<uint8_t, 512> voice_release_base_{};
    std::array<int8_t, 512> voice_sound106_{};
    std::array<uint8_t, 512> voice_drum_{};
};

}  // namespace sxg
