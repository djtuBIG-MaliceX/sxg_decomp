// Native render-block pipeline: voice states -> four-slice ring -> stereo PCM.
// This composes the ported voice renderers (sub_28484/sub_28F14) with the
// ported mix/output kernels (sub_18D6E/sub_18DBA). The original scheduler
// sets voice+12 (frame offset) and voice+16 (frame count) before invoking the
// voice callback.
#pragma once

#include "sxg_dsp.hpp"
#include "sxg_plugin_bus.hpp"
#include "sxg_tables.hpp"
#include "sxg_voice_param.hpp"
#include "sxg_voice_render.hpp"

#include <cstddef>
#include <cstdint>

namespace sxg {

namespace mode2 {
struct Mode2ChainState;
}

struct NativeVoiceSlot {
    // Shared voice state; the parameter writer, voice lifecycle, and
    // renderer all mutate the same 364-byte voice object.
    VoiceParamState* state = nullptr;
    // Mirror of the engine's per-voice unk_6C034 start/remaining count
    // (sub_17A14): delay frames still to be skipped before this voice renders.
    int32_t pending_start = 0;
};

// Effects configuration used by sub_20927. The effects-off configuration
// observed in the driver has dword_CBBA4 = 0x3e7 (bits 0/1/2 set) and
// dry gains flt_CBEB0 = flt_CBBBC = -1.0. The dry/slice scaling and wrapper
// state/mix stages are ported; the actual reverb/chorus/variation kernels
// remain caller-supplied hooks (`kernel_slice*`).
struct EffectConfig {
    uint32_t disable_mask = 0x3E7;  // dword_CBBA4
    float dry_l = -1.0f;            // flt_CBEB0
    float dry_r = -1.0f;            // flt_CBBBC
    float slice1_gain = -2.0f;      // flt_CBBFC (sub_2561D)
    float slice2_l = -3.21875f;     // flt_CBBC0 (sub_255C1)
    float slice2_r = -3.21875f;     // flt_CBBCC
    float slice3_l = -1.0f;         // flt_CBBC8 (sub_25565)
    float slice3_r = -1.0f;         // flt_CBBD4

    // Reverb return pan (1.0/1.0 preserves the original mono return).
    float slice1_to0_l = 1.0f;
    float slice1_to0_r = 1.0f;

    // sub_251F5 slice2 -> slice1 / slice0 gains.
    float slice2_to1_l = 0.0f;      // flt_CBC00
    float slice2_to1_r = 0.0f;      // flt_CBC04
    float slice2_to0_l = 0.35546875f; // flt_CBC14
    float slice2_to0_r = 0.35546875f; // flt_CBBF0

    // sub_25374 slice3 -> slice2 / slice1 / slice0 gains.
    float slice3_to2_l = 0.0f;      // flt_CBBC4
    float slice3_to2_r = 0.0f;      // flt_CBBD0
    float slice3_to1_l = 0.0f;      // flt_CBC08
    float slice3_to1_r = 0.0f;      // flt_CBC0C
    float slice3_to0_l = 0.70703125f; // flt_CBC18
    float slice3_to0_r = 0.70703125f; // flt_CBBF4
    // Optional one-pole pre-LPF applied to effect send slices (0 = bypass).
    float pre_lpf1 = 0.0f;
    float pre_lpf2 = 0.0f;
    float pre_hpf1 = 0.0f;
    float cho_eq_low_gain = 1.0f;
    float cho_eq_low_alpha = 0.08f;
    float cho_eq_high_gain = 1.0f;
    float cho_eq_high_alpha = 0.45f;

    // Effect kernel hooks (off_57318/1C/20). Null means no kernel.
    dsp::EffectKernel kernel_slice1 = nullptr;
    dsp::EffectKernel kernel_slice2 = nullptr;
    dsp::EffectKernel kernel_slice3 = nullptr;
    void* kernel_context = nullptr;   // slice 1 (reverb)
    void* kernel_context2 = nullptr;  // slice 2 (chorus)
    void* kernel_context3 = nullptr;  // slice 3 (variation)
};

// sub_20587: derive dword_CBBA4 from effect configuration state. `available`
// is the six sub_28366(0..5) results.
uint32_t compute_effect_disable_mask(uint32_t cbba8, uint32_t cbbae,
                                     uint8_t cbbac, uint8_t cbbad,
                                     const bool available[6]);

// Render one voice into a shared float ring. `voice.state` must contain
// byte-offset sample pointers (+32/+36/+44/+48) and a valid output offset
// (+12); this sets +16 = frames and invokes the mode-1 voice renderer.
int render_voice_to_ring(NativeVoiceSlot& voice, const VoiceRenderEnv& env,
                         int frames);

// Apply the sub_20927 effect chain to a rendered ring buffer. When
// mode2_state is supplied and no mode-2 chorus/variation kernel is needed for
// this block, the exact mode-2 fixed-point reverb chain is used.
void process_effect_ring(float* ring, int frames, const EffectConfig& effects,
                         dsp::EffectState& state,
                         mode2::Mode2ChainState* mode2_state = nullptr);

// Render a block of already-scheduled active voices into `ring` (32 KiB,
// four 0x2000-byte slices), then run the portable mix/output kernels.
// ring_states is [4][2] floats; out_state is [2] floats; temp has at least
// frames*2 floats. ratio is 1..4 (4 is bypass). Returns whether the output
// kernel reported a silent block.
bool render_pcm_block(NativeVoiceSlot* voices, size_t voice_count,
                      const VoiceRenderEnv& voice_env, int frames,
                      float* ring, float ring_states[4][2],
                      float out_state[2], float* temp,
                      int16_t* pcm_out, int mix_ratio, int output_ratio,
                      int master_l, int master_r,
                      const EffectConfig* effects = nullptr,
                      dsp::EffectState* effect_state = nullptr,
                      mode2::Mode2ChainState* mode2_state = nullptr,
                      const PluginBus* plugin_bus = nullptr);

// Render all active primary voices in a VoiceParamEngine, syncing the
// engine's pending_frames scheduler fields to/from NativeVoiceSlot.
using RenderEventCallback = void (*)(void* context, int64_t output_frame_offset);

bool render_engine_block(VoiceParamEngine& engine, const VoiceRenderEnv& voice_env,
                         int frames, float* ring, float ring_states[4][2],
                         float out_state[2], float* temp, int16_t* pcm_out,
                         int mix_ratio, int output_ratio, int master_l, int master_r,
                         const EffectConfig* effects = nullptr,
                         dsp::EffectState* effect_state = nullptr,
                         RenderEventCallback callback = nullptr,
                         void* callback_context = nullptr,
                         mode2::Mode2ChainState* mode2_state = nullptr,
                         const PluginBus* plugin_bus = nullptr);

}  // namespace sxg
