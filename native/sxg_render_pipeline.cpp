#include "sxg_render_pipeline.hpp"

#include <array>
#include <cstring>

namespace sxg {

uint32_t compute_effect_disable_mask(uint32_t cbba8, uint32_t cbbae,
                                     uint8_t cbbac, uint8_t cbbad,
                                     const bool available[6]) {
    uint32_t mask = 0;
    if (cbba8 != 0) {
        if (((cbbae >> 8) & 0xFFu) == 0 || cbbac == 0) {
            mask |= 1;
        }
        if (((cbbae >> 16) & 0xFFu) == 0 || cbbad == 0) {
            mask |= 2;
        }
        if (((cbbae >> 24) & 0xFFu) == 0 || (cbbae & 0xFFu) == 0) {
            mask |= 4;
        }
        if (available[0]) mask |= 0x10;
        if (available[1]) mask |= 0x20;
        if (available[2]) mask |= 0x40;
        if (available[3] || (mask & 1)) mask |= 0x80;
        if (available[4] || (mask & 1)) mask |= 0x100;
        if (available[5] || (mask & 2)) mask |= 0x200;
    } else {
        if (((cbbae >> 8) & 0xFFu) == 0 || cbbac == 0) {
            mask = 1;
        }
        mask |= 6;
        if (available[0]) mask |= 0x10;
        mask |= 0x3E0;
    }
    return mask;
}

int render_voice_to_ring(NativeVoiceSlot& voice, const VoiceRenderEnv& env,
                         int frames) {
    static constexpr uint32_t kZeroLfoTable[4] = {0, 0, 0, 0};
    if (voice.state == nullptr) {
        return 0;
    }
    uint8_t* state = voice.state->bytes.data();
    // Voice +12 is the output-frame offset within the ring/channel buffer;
    // +16 is the number of frames processed by the voice callback.
    std::memcpy(state + 16, &frames, sizeof(int32_t));
    const uint32_t flags = [&]() {
        uint32_t value;
        std::memcpy(&value, state + 24, 4);
        return value;
    }();
    VoiceRenderTables tables{};
    VoiceRenderEnv local_env = env;
    if (env.tables != nullptr && (flags & 0x80u) == 0) {
        tables = *env.tables;
        tables.table304 = kZeroLfoTable;
        tables.table308 = kZeroLfoTable;
        local_env.tables = &tables;
    }
    if (flags & 0x200u) {
        return render_voice_16bit(state, local_env);
    }
    return render_voice_8bit(state, local_env);
}

void process_effect_ring(float* ring, int frames, const EffectConfig& effects,
                         dsp::EffectState& state) {
    dsp::ScopedTruncateRounding fp_guard;
    dsp::scale_dry_slice0(ring, frames, effects.dry_l, effects.dry_r);
    if ((effects.disable_mask & 1u) == 0) {
        dsp::scale_slice_mono(ring + 2048, frames, effects.slice1_gain);
    }
    if ((effects.disable_mask & 2u) == 0) {
        dsp::scale_slice_stereo(ring + 4096, frames, effects.slice2_l,
                                effects.slice2_r);
    }
    if ((effects.disable_mask & 4u) == 0) {
        dsp::scale_slice_stereo(ring + 6144, frames, effects.slice3_l,
                                effects.slice3_r);
    }
    dsp::effect_wrap_slice3(ring, frames, effects.disable_mask, state,
                            effects.kernel_slice3, effects.slice3_to2_l,
                            effects.slice3_to2_r, effects.slice3_to1_l,
                            effects.slice3_to1_r, effects.slice3_to0_l,
                            effects.slice3_to0_r,
                            effects.kernel_context3 != nullptr
                                ? effects.kernel_context3 : effects.kernel_context);
    dsp::apply_two_band_eq(ring + 4096, frames, state,
                           effects.cho_eq_low_gain, effects.cho_eq_low_alpha,
                           effects.cho_eq_high_gain, effects.cho_eq_high_alpha);
    dsp::effect_wrap_slice2(ring, frames, effects.disable_mask, state,
                            effects.kernel_slice2, effects.slice2_to1_l,
                            effects.slice2_to1_r, effects.slice2_to0_l,
                            effects.slice2_to0_r,
                            effects.kernel_context2 != nullptr
                                ? effects.kernel_context2 : effects.kernel_context,
                            effects.pre_lpf2);
    dsp::effect_wrap_slice1(ring, frames, effects.disable_mask, state,
                            effects.kernel_slice1, effects.kernel_context,
                            effects.slice1_to0_l, effects.slice1_to0_r,
                            effects.pre_lpf1, effects.pre_hpf1);
}

bool render_pcm_block(NativeVoiceSlot* voices, size_t voice_count,
                      const VoiceRenderEnv& voice_env, int frames,
                      float* ring,                       float ring_states[4][2],
                     float out_state[2], float* temp,
                     int16_t* pcm_out, int mix_ratio, int output_ratio,
                     int master_l, int master_r,
                      const EffectConfig* effects,
                      dsp::EffectState* effect_state) {
    std::memset(ring, 0, 4 * 2048 * sizeof(float));
    VoiceRenderEnv env = voice_env;
    env.output = ring;
    const int32_t internal_frames = mix_ratio == 3 ? (frames * 3) / 4 : frames;
    const int32_t scheduled_frames = (internal_frames + 127) & ~127;
    for (size_t i = 0; i < voice_count; ++i) {
        int32_t pending = voices[i].pending_start;
        int32_t voice_frames = scheduled_frames;
        if (pending != 0) {
            if (scheduled_frames <= pending) {
                pending -= scheduled_frames;
                voice_frames = 0;
            } else {
                voice_frames = scheduled_frames - pending;
                pending = 0;
            }
        }
        voices[i].pending_start = pending;
        const int32_t start_offset = scheduled_frames - voice_frames;
        if (voices[i].state != nullptr) {
            std::memcpy(voices[i].state->bytes.data() + 12, &start_offset,
                        sizeof(int32_t));
        }
        if (voice_frames != 0) {
            render_voice_to_ring(voices[i], env, voice_frames);
        }
    }
    // Effects run on the internal voice clock (33.075 kHz at 44.1 kHz
    // output), matching the original driver: mix kernel direct, optional
    // effect chain, then output conversion resamples to the output rate.
    if (effects != nullptr) {
        dsp::EffectState local_state;
        process_effect_ring(ring, internal_frames, *effects,
                            effect_state != nullptr ? *effect_state : local_state);
    }
    if (pcm_out != nullptr) {
        std::memset(pcm_out, 0,
                    static_cast<size_t>(frames) * 2 * sizeof(int16_t));
    }
    return dsp::output_pcm(ring, pcm_out, frames, output_ratio,
                           master_l, master_r, out_state, temp);
}

bool render_engine_block(VoiceParamEngine& engine,
                         const VoiceRenderEnv& voice_env, int frames,
                         float* ring, float ring_states[4][2],
                         float out_state[2], float* temp, int16_t* pcm_out,
                         int mix_ratio, int output_ratio, int master_l, int master_r,
                         const EffectConfig* effects,
                         dsp::EffectState* effect_state) {
    std::array<NativeVoiceSlot, 512> slots{};
    std::array<int, 512> indices{};
    size_t count = 0;
    for (int group = 0; group < 16; ++group) {
        uint32_t bits = engine.active_mask[static_cast<size_t>(group)];
        for (int bit = 0; bit < 32 && bits != 0; ++bit) {
            if ((bits & 1u) == 0) {
                bits >>= 1;
                continue;
            }
            bits >>= 1;
            const int index = group * 32 + bit;
            VoiceParamState* state = engine.voices[static_cast<size_t>(index)];
            if (state == nullptr) {
                continue;
            }
            slots[count].state = state;
            slots[count].pending_start =
                engine.pending_frames[static_cast<size_t>(index)];
            indices[count] = index;
            ++count;
        }
    }
    const bool result = render_pcm_block(
        slots.data(), count, voice_env, frames, ring, ring_states, out_state,
        temp, pcm_out, mix_ratio, output_ratio, master_l, master_r, effects, effect_state);
    for (size_t i = 0; i < count; ++i) {
        engine.pending_frames[static_cast<size_t>(indices[i])] =
            slots[i].pending_start;
    }
    return result;
}

}  // namespace sxg
