// Portable C++ port of the mode-1 (x87) resampling/output kernels.
// Sources: sub_18B5A (ratio 1), sub_18AC7 (ratio 2), sub_18995 (ratio 3),
// sub_18D3F, sub_18D6E, sub_18DBA, sub_18C7D, sub_17BD9.
#pragma once

#include <cstdint>

namespace sxg::dsp {

// sub_27F76(1): save x87 state, set 24-bit/truncate control word for the
// wrapped kernel; restores rounding on scope exit.
class ScopedTruncateRounding {
public:
    ScopedTruncateRounding();
    ~ScopedTruncateRounding();
    ScopedTruncateRounding(const ScopedTruncateRounding&) = delete;
    ScopedTruncateRounding& operator=(const ScopedTruncateRounding&) = delete;

private:
    int previous_;
};

struct EffectState {
    int32_t ce888 = 0;  // reverb/slice1 activity latch
    int32_t ce88c = 0;  // chorus/slice2 activity latch
    int32_t ce890 = 0;  // variation/slice3 activity latch
    float pre_lpf1_l = 0.0f, pre_lpf1_r = 0.0f;
    float pre_lpf2_l = 0.0f, pre_lpf2_r = 0.0f;
    float pre_hpf1_lp_l = 0.0f, pre_hpf1_lp_r = 0.0f;
    float eq_low_l = 0.0f, eq_low_r = 0.0f;
    float eq_high_l = 0.0f, eq_high_r = 0.0f;
};

using EffectKernel = void (*)(float* ring, int frames, void* context);

// Ratio 1: 4 output frames per input frame (e.g. 11025 -> 44100).
void resample_ratio1(const float* input, float* state, float* output, int frames);

// Ratio 2: 2 output frames per input frame (e.g. 22050 -> 44100).
void resample_ratio2(const float* input, float* state, float* output, int frames);

// Ratio 3: 4 output frames per 3 input frames (e.g. 33075 -> 44100).
void resample_ratio3(const float* input, float* state, float* output, int frames);

// Dispatch as sub_18D3F does. Ratio 4 is a no-op.
void resample(int frames, int ratio, const float* input, float* state, float* output);

// sub_18D6E: process the four 0x2000-byte (1024-frame) stereo slices of a ring
// buffer in place. states is [4][2] floats; temp is at least frames*2 floats.
void mix_ring(float* ring, int frames, int ratio, float states[4][2], float* temp);

// sub_18C7D: add the float stereo buffer into an existing int16 stereo output.
// Returns true when every resulting sample is zero (the original OR-reduction
// status), false otherwise.
bool add_float_to_pcm(const float* input, int16_t* output, int frames,
                      int master_l, int master_r);

// sub_18DBA: resample if needed, then add to the int16 output buffer.
bool output_pcm(float* ring, int16_t* output, int frames, int ratio,
                int master_l, int master_r, float state[2], float* temp);

// sub_25679: dry-gain scaling of the first ring slice. Processes
// 4 * (frames >> 1) floats.
void scale_dry_slice0(float* ring, int frames, float left, float right);

// sub_2561D: scale the ring slice at +0x2000, zeroing the right channel.
void scale_slice_mono(float* slice, int frames, float gain);

// sub_255C1/sub_25565: scale a stereo ring slice by independent L/R gains.
void scale_slice_stereo(float* slice, int frames, float left, float right);

// sub_250E0: optional slice1 kernel wrapper, activity latch, and slice1->slice0
// mix. The kernel callback corresponds to off_57318[0].
void effect_wrap_slice1(float* ring, int frames, uint32_t disable_mask,
                       EffectState& state, EffectKernel kernel,
                       void* kernel_context = nullptr, float to0_l = 1.0f,
                       float to0_r = 1.0f, float pre_lpf = 0.0f,
                       float pre_hpf = 0.0f);
void apply_two_band_eq(float* slice, int frames, EffectState& state,
                       float low_gain, float low_alpha,
                       float high_gain, float high_alpha);

// sub_251F5: optional slice2 kernel wrapper, activity latch, slice2->slice1
// and slice2->slice0 mixes. The kernel callback corresponds to off_5731C[0].
void effect_wrap_slice2(float* ring, int frames, uint32_t disable_mask,
                        EffectState& state, EffectKernel kernel,
                        float to1_l, float to1_r, float to0_l, float to0_r,
                        void* kernel_context = nullptr, float pre_lpf = 0.0f);

// sub_25374: optional slice3 kernel wrapper, activity latch, slice3->slice2,
// slice3->slice1, and slice3->slice0 mixes. The kernel callback corresponds to
// off_57320.
void effect_wrap_slice3(float* ring, int frames, uint32_t disable_mask,
                        EffectState& state, EffectKernel kernel,
                        float to2_l, float to2_r, float to1_l, float to1_r,
                        float to0_l, float to0_r,
                        void* kernel_context = nullptr);

// sub_17BD9: frame-count scaling for ratio code 0/1/2/3/4.
int scale_count(int count, int ratio_code);

}  // namespace sxg::dsp
