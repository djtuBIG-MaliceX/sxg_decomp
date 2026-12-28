#include "sxg_render_pipeline.hpp"
#include "sxg_effect_mode2.hpp"
#include "sxg_voice_render_chunk.hpp"

#include <array>
#include <cstring>

namespace sxg {

namespace {

// The original command-20 external bus is injected in S16 units at the
// internal 3/4 rate; the output kernel applies the host master (4080/1024).
// Calibrated against original PVL plugin playback: S16/1.0 into the ring
// matches original RMS/peak (voice samples themselves use S16/4 units).
constexpr float kPluginBusToRingScale = 1.0f;

void add_plugin_bus_to_ring(float* ring, int output_frames, int mix_ratio,
                            const PluginBus* plugin_bus) {
    if (plugin_bus == nullptr || plugin_bus->frames != output_frames ||
        output_frames <= 0) {
        return;
    }
    // The router already delivers the planes at the engine's output rate, so
    // only the 44.1 kHz path needs the 4->3 drop to the internal clock; at
    // any other rate voices and effects run at the output rate (mix_ratio 4)
    // and the planes go in one-for-one.
    const int internal_frames = mix_ratio == 3 ? (output_frames * 3) / 4
                                              : output_frames;
    if (internal_frames > 1024 || (mix_ratio != 3 && mix_ratio != 4)) {
        return;
    }
    if (mix_ratio == 4) {
        const int direct_samples = internal_frames * 2;
        for (int plane = 0; plane < kPluginBusPlaneCount; ++plane) {
            float* slice = ring + static_cast<size_t>(plane) * 2048;
            const int32_t* source =
                plugin_bus->plane[static_cast<size_t>(plane)].data();
            for (int i = 0; i < direct_samples; ++i) {
                slice[i] += static_cast<float>(source[i]) *
                            kPluginBusToRingScale;
            }
        }
        return;
    }
    if ((output_frames % 4) != 0) {
        return;
    }
    std::array<int16_t, kPluginBusMaxSamples> tmp{};
    for (int plane = 0; plane < kPluginBusPlaneCount; ++plane) {
        downsample_plugin_plane_4_to_3(plugin_bus->plane[static_cast<size_t>(plane)],
                                       output_frames, tmp.data());
        float* slice = ring + static_cast<size_t>(plane) * 2048;
        const int samples = internal_frames * 2;
        for (int i = 0; i < samples; ++i) {
            slice[i] += static_cast<float>(tmp[static_cast<size_t>(i)]) *
                        kPluginBusToRingScale;
        }
    }
}

}  // namespace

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
    if (env.fast_midi) {
        local_env.segment_remaining = &voice.state->fast_segment_remaining;
    }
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
                         dsp::EffectState& state,
                         mode2::Mode2ChainState* mode2_state) {
    if (mode2_state != nullptr && frames > 0 && (frames % 12) == 0 &&
        frames <= 1024) {
        mode2_state->coeff.disable_mask = effects.disable_mask;
        auto slice_silent = [&](const float* slice) {
            const int count = frames * 2;
            for (int i = 0; i < count; ++i) {
                if (slice[i] != 0.0f) return false;
            }
            return true;
        };
        const bool chorus_needs_kernel =
            (effects.disable_mask & 2u) == 0 && !slice_silent(ring + 4096);
        const bool variation_needs_kernel =
            (effects.disable_mask & 4u) == 0 && !slice_silent(ring + 6144);
        const bool unsupported =
            (chorus_needs_kernel && mode2_state->chorus_kernel == nullptr) ||
            (variation_needs_kernel && mode2_state->variation_kernel == nullptr);
        // The ported mode-2 chain runs fixed-point kernels for every active
        // effect. Fall back to the mode-1 pipeline only for an effect type
        // whose mode-2 kernel has not been ported and whose slice carries
        // signal.
        if (!unsupported) {
            mode2_state->process_float_ring(ring, frames);
            return;
        }
    }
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
                      float* ring, float ring_states[4][2],
                      float out_state[2], float* temp,
                      int16_t* pcm_out, int mix_ratio, int output_ratio,
                      int master_l, int master_r,
                      const EffectConfig* effects,
                      dsp::EffectState* effect_state,
                      mode2::Mode2ChainState* mode2_state,
                      const PluginBus* plugin_bus) {
    std::memset(ring, 0, 4 * 2048 * sizeof(float));
    VoiceRenderEnv env = voice_env;
    env.output = ring;
    const int32_t internal_frames = mix_ratio == 3 ? (frames * 3) / 4 : frames;
    // The fast_midi path keeps the original 128-frame voice control cadence
    // but renders in sub-chunks so MIDI events can be applied at the event
    // boundary; otherwise schedule complete 128-frame voice chunks.
    const int32_t scheduled_frames =
        voice_env.fast_midi ? internal_frames : ((internal_frames + 127) & ~127);
    std::array<int32_t, 512> voice_frames_arr;
    std::array<int32_t, 512> start_offsets;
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
        voice_frames_arr[i] = voice_frames;
        start_offsets[i] = start_offset;
        if (voices[i].state != nullptr) {
            std::memcpy(voices[i].state->bytes.data() + 12, &start_offset,
                        sizeof(int32_t));
            if (voice_frames != 0) {
                std::memcpy(voices[i].state->bytes.data() + 16, &voice_frames,
                            sizeof(int32_t));
            }
        }
    }
    auto batch_eligible = [&](size_t index) {
        return !voice_env.fast_midi && env.segment_remaining == nullptr &&
               env.tables != nullptr && voice_frames_arr[index] > 0 &&
               (voice_frames_arr[index] % 128) == 0 &&
               voices[index].state != nullptr;
    };
    for (size_t i = 0; i < voice_count;) {
        const int32_t voice_frames = voice_frames_arr[i];
        if (voice_frames == 0) {
            ++i;
            continue;
        }
        if (batch_eligible(i)) {
            size_t group = 1;
            while (group < 4 && i + group < voice_count &&
                   voice_frames_arr[i + group] == voice_frames &&
                   start_offsets[i + group] == start_offsets[i] &&
                   batch_eligible(i + group)) {
                ++group;
            }
            if (group == 4) {
                uint8_t* states[4];
                for (size_t g = 0; g < 4; ++g) {
                    states[g] = voices[i + g].state->bytes.data();
                }
                render_voice_batch4(states, env, voice_frames, 4);
                i += 4;
                continue;
            }
        }
        render_voice_to_ring(voices[i], env, voice_frames);
        ++i;
    }
    add_plugin_bus_to_ring(ring, frames, mix_ratio, plugin_bus);
    // Effects run on the internal voice clock (33.075 kHz at 44.1 kHz
    // output), matching the original driver: mix kernel direct, optional
    // effect chain, then output conversion resamples to the output rate.
    if (effects != nullptr) {
        dsp::EffectState local_state;
        process_effect_ring(ring, internal_frames, *effects,
                            effect_state != nullptr ? *effect_state : local_state,
                            mode2_state);
    }
    if (pcm_out != nullptr) {
        std::memset(pcm_out, 0,
                    static_cast<size_t>(frames) * 2 * sizeof(int16_t));
    }
    return dsp::output_pcm(ring, pcm_out, frames, output_ratio,
                           master_l, master_r, out_state, temp);
}

bool render_engine_block(VoiceParamEngine& engine, const VoiceRenderEnv& voice_env,
                         int frames, float* ring, float ring_states[4][2],
                         float out_state[2], float* temp, int16_t* pcm_out,
                         int mix_ratio, int output_ratio, int master_l, int master_r,
                         const EffectConfig* effects,
                         dsp::EffectState* effect_state,
                         RenderEventCallback callback,
                         void* callback_context,
                         mode2::Mode2ChainState* mode2_state,
                         const PluginBus* plugin_bus) {
    if (voice_env.fast_midi) {
        // Fast MIDI keeps the 512-frame effects/output block and its latch
        // cadence, but renders active voices in 4-internal-frame segments so
        // the engine can drain queued MIDI events between segments while the
        // voice renderer preserves its original 128-frame control cadence.
        const int32_t total_internal =
            mix_ratio == 3 ? (frames * 3) / 4 : frames;
        if (frames > 0 && (frames % 16) == 0 && (total_internal % 4) == 0) {
            VoiceRenderEnv fast_env = voice_env;
            fast_env.fast_midi = true;
            fast_env.output = ring;
            std::memset(ring, 0, 4 * 2048 * sizeof(float));
            std::array<NativeVoiceSlot, 512> slots;
            std::array<int, 512> indices;
            int32_t internal_done = 0;
            while (internal_done < total_internal) {
                const int32_t step_internal =
                    (total_internal - internal_done) < 4
                        ? (total_internal - internal_done) : 4;
                if (callback != nullptr) {
                    const int64_t output_offset = mix_ratio == 3
                        ? (static_cast<int64_t>(internal_done) * 4) / 3
                        : static_cast<int64_t>(internal_done);
                    callback(callback_context, output_offset);
                }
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
                        VoiceParamState* state =
                            engine.voices[static_cast<size_t>(index)];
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
                for (size_t i = 0; i < count; ++i) {
                    int32_t pending = slots[i].pending_start;
                    int32_t voice_frames = step_internal;
                    if (pending != 0) {
                        if (step_internal <= pending) {
                            pending -= step_internal;
                            voice_frames = 0;
                        } else {
                            voice_frames = step_internal - pending;
                            pending = 0;
                        }
                    }
                    slots[i].pending_start = pending;
                    if (voice_frames > 0 && slots[i].state != nullptr) {
                        const int32_t start_offset =
                            internal_done + (step_internal - voice_frames);
                        std::memcpy(slots[i].state->bytes.data() + 12,
                                    &start_offset, sizeof(int32_t));
                        render_voice_to_ring(slots[i], fast_env, voice_frames);
                    }
                }
                for (size_t i = 0; i < count; ++i) {
                    engine.pending_frames[static_cast<size_t>(indices[i])] =
                        slots[i].pending_start;
                }
                internal_done += step_internal;
            }
            add_plugin_bus_to_ring(ring, frames, mix_ratio, plugin_bus);
            if (effects != nullptr) {
                dsp::EffectState local_state;
                process_effect_ring(ring, total_internal, *effects,
                                    effect_state != nullptr ? *effect_state
                                                            : local_state,
                                    mode2_state);
            }
                    if (pcm_out != nullptr) {
                std::memset(pcm_out, 0,
                            static_cast<size_t>(frames) * 2 * sizeof(int16_t));
            }
            return dsp::output_pcm(ring, pcm_out, frames, output_ratio,
                                   master_l, master_r, out_state, temp);
        }
        // Fast mode requires 16-frame output blocks; fall back to the legacy
        // path for non-aligned callers.
        VoiceRenderEnv legacy_env = voice_env;
        legacy_env.fast_midi = false;
        return render_engine_block(engine, legacy_env, frames, ring, ring_states,
                                   out_state, temp, pcm_out, mix_ratio,
                                   output_ratio, master_l, master_r, effects,
                                   effect_state, nullptr, nullptr, mode2_state,
                                   plugin_bus);
    }
    std::array<NativeVoiceSlot, 512> slots;
    std::array<int, 512> indices;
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
        temp, pcm_out, mix_ratio, output_ratio, master_l, master_r, effects,
        effect_state, mode2_state, plugin_bus);
    for (size_t i = 0; i < count; ++i) {
        engine.pending_frames[static_cast<size_t>(indices[i])] =
            slots[i].pending_start;
    }
    return result;
}

}  // namespace sxg
