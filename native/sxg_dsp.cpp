#include "sxg_dsp.hpp"

#include <cfenv>
#include <cmath>
#include <cstring>

namespace sxg::dsp {

ScopedTruncateRounding::ScopedTruncateRounding()
    : previous_(std::fegetround()) {
    std::fesetround(FE_TOWARDZERO);
}

ScopedTruncateRounding::~ScopedTruncateRounding() {
    std::fesetround(previous_);
}

namespace {

// sub_27F76(1) loads 0x0C7F: 24-bit precision and round-toward-zero.  Every
// x87 multiply/add/divide and the final fistp truncate toward zero to float32
// after each operation.  Reproduce this with the host's floating-point
// environment while a kernel runs.
struct TruncateGuard {
    int previous;
    TruncateGuard() : previous(std::fegetround()) {
        std::fesetround(FE_TOWARDZERO);
    }
    ~TruncateGuard() {
        std::fesetround(previous);
    }
};

inline float combine(float a, float mul, float b) {
    const float product = a * mul;
    return product + b;
}

inline float divide_float(float numerator, float divisor) {
    return numerator / divisor;
}

}  // namespace

void resample_ratio1(const float* input, float* state, float* output, int frames) {
    TruncateGuard fp_guard;
    const int count = frames >> 2;
    const float initial_l = state[0];
    const float initial_r = state[1];
    float s_l = initial_l;
    float s_r = initial_r;
    const float* in = input;
    float* out = output;
    for (int i = 0; i < count; ++i) {
        const float in_l = in[0];
        const float in_r = in[1];

        // (3*state + input)/4, (state + input)/2,
        // (3*input + state)/4, input
        out[0] = divide_float(combine(s_l, 3.0, in_l), 4.0);
        out[1] = divide_float(combine(s_r, 3.0, in_r), 4.0);
        out[2] = divide_float(combine(s_l, 1.0, in_l), 2.0);
        out[3] = divide_float(combine(s_r, 1.0, in_r), 2.0);
        out[4] = divide_float(combine(in_l, 3.0, s_l), 4.0);
        out[5] = divide_float(combine(in_r, 3.0, s_r), 4.0);
        out[6] = in_l;
        out[7] = in_r;

        s_l = in_l;
        s_r = in_r;
        in += 2;
        out += 8;
    }
    state[0] = s_l;
    state[1] = s_r;
}

void resample_ratio2(const float* input, float* state, float* output, int frames) {
    TruncateGuard fp_guard;
    const int count = frames >> 1;
    float s_l = state[0];
    float s_r = state[1];
    const float* in = input;
    float* out = output;
    for (int i = 0; i < count; ++i) {
        const float in_l = in[0];
        const float in_r = in[1];
        out[0] = divide_float(combine(s_l, 1.0, in_l), 2.0);
        out[1] = divide_float(combine(s_r, 1.0, in_r), 2.0);
        out[2] = in_l;
        out[3] = in_r;
        s_l = in_l;
        s_r = in_r;
        in += 2;
        out += 4;
    }
    state[0] = s_l;
    state[1] = s_r;
}

void resample_ratio3(const float* input, float* state, float* output, int frames) {
    TruncateGuard fp_guard;
    const int count = frames >> 2;
    float s_l = state[0];
    float s_r = state[1];
    const float* in = input;
    float* out = output;
    for (int i = 0; i < count; ++i) {
        const float in0_l = in[0];
        const float in0_r = in[1];
        const float in1_l = in[2];
        const float in1_r = in[3];
        const float in2_l = in[4];
        const float in2_r = in[5];

        out[0] = divide_float(combine(in0_l, 3.0, s_l), 4.0);
        out[1] = divide_float(combine(in0_r, 3.0, s_r), 4.0);
        out[2] = divide_float(combine(in0_l, 1.0, in1_l), 2.0);
        out[3] = divide_float(combine(in0_r, 1.0, in1_r), 2.0);
        out[4] = divide_float(combine(in1_l, 3.0, in2_l), 4.0);
        out[5] = divide_float(combine(in1_r, 3.0, in2_r), 4.0);
        out[6] = in2_l;
        out[7] = in2_r;

        s_l = in2_l;
        s_r = in2_r;
        in += 6;
        out += 8;
    }
    state[0] = s_l;
    state[1] = s_r;
}

void resample(int frames, int ratio, const float* input, float* state, float* output) {
    switch (ratio) {
        case 1:
            resample_ratio1(input, state, output, frames);
            break;
        case 2:
            resample_ratio2(input, state, output, frames);
            break;
        case 3:
            resample_ratio3(input, state, output, frames);
            break;
        default:
            break;
    }
}

void mix_ring(float* ring, int frames, int ratio, float states[4][2], float* temp) {
    if (ratio == 4) {
        return;
    }
    for (int ch = 0; ch < 4; ++ch) {
        float* slice = ring + ch * 2048;
        resample(frames, ratio, slice, states[ch], temp);
        std::memcpy(slice, temp, static_cast<size_t>(frames) * 2 * sizeof(float));
    }
}

bool add_float_to_pcm(const float* input, int16_t* output, int frames,
                      int master_l, int master_r) {
    TruncateGuard fp_guard;
    const float scale = 1.0f / 1024.0f;
    const float gain_l = static_cast<float>(master_l) * scale;
    const float gain_r = static_cast<float>(master_r) * scale;
    uint32_t any_bits = 0;
    for (int i = 0; i < frames; ++i) {
        const float fl = input[2 * i] * gain_l;
        const float fr = input[2 * i + 1] * gain_r;
        int left = static_cast<int>(fl) + static_cast<int>(output[2 * i]);
        int right = static_cast<int>(fr) + static_cast<int>(output[2 * i + 1]);
        if (left > 32767) {
            left = 32767;
        } else if (left < -32768) {
            left = -32768;
        }
        if (right > 32767) {
            right = 32767;
        } else if (right < -32768) {
            right = -32768;
        }
        output[2 * i] = static_cast<int16_t>(left);
        output[2 * i + 1] = static_cast<int16_t>(right);
        any_bits |= static_cast<uint32_t>(left);
        any_bits |= static_cast<uint32_t>(right);
    }
    return any_bits == 0;
}

bool output_pcm(float* ring, int16_t* output, int frames, int ratio,
                int master_l, int master_r, float state[2], float* temp) {
    const float* source = ring;
    if (ratio != 4) {
        resample(frames, ratio, ring, state, temp);
        source = temp;
    }
    return add_float_to_pcm(source, output, frames, master_l, master_r);
}

void scale_slice_mono(float* slice, int frames, float gain) {
    const int pairs = frames >> 1;
    const double g = static_cast<double>(gain);
    float* p = slice;
    for (int i = 0; i < pairs; ++i, p += 4) {
        const float l0 = static_cast<float>(static_cast<double>(p[0]) * g);
        const float r0 = static_cast<float>(static_cast<double>(p[1]) * 0.0);
        const float l1 = static_cast<float>(static_cast<double>(p[2]) * g);
        const float r1 = static_cast<float>(static_cast<double>(p[3]) * 0.0);
        p[0] = l0;
        p[1] = r0;
        p[2] = l1;
        p[3] = r1;
    }
}

void scale_slice_stereo(float* slice, int frames, float left, float right) {
    const int pairs = frames >> 1;
    const double gl = static_cast<double>(left);
    const double gr = static_cast<double>(right);
    float* p = slice;
    for (int i = 0; i < pairs; ++i, p += 4) {
        const float l0 = static_cast<float>(static_cast<double>(p[0]) * gl);
        const float r0 = static_cast<float>(static_cast<double>(p[1]) * gr);
        const float l1 = static_cast<float>(static_cast<double>(p[2]) * gl);
        const float r1 = static_cast<float>(static_cast<double>(p[3]) * gr);
        p[0] = l0;
        p[1] = r0;
        p[2] = l1;
        p[3] = r1;
    }
}

namespace {

bool any_abs_ge_one(const float* values, int count) {
    for (int i = 0; i < count; ++i) {
        if (std::fabs(values[i]) >= 1.0f) {
            return true;
        }
    }
    return false;
}

inline float mul_add(float value, float gain, float addend) {
    const float product = value * gain;
    return product + addend;
}

inline float dual_mul_add(float a, float a_gain, float b, float b_gain,
                          float addend) {
    const float pa = a * a_gain;
    const float pb = b * b_gain;
    const float sum = pa + pb;
    return sum + addend;
}

inline void mix_stereo(float* dst, const float* src, int frames,
                       float left, float right) {
    for (int i = 0; i < frames >> 1; ++i) {
        const float* s = src + 4 * i;
        float* d = dst + 4 * i;
        d[0] = mul_add(s[0], left, d[0]);
        d[1] = mul_add(s[1], right, d[1]);
        d[2] = mul_add(s[2], left, d[2]);
        d[3] = mul_add(s[3], right, d[3]);
    }
}

}  // namespace

void effect_wrap_slice1(float* ring, int frames, uint32_t disable_mask,
                        EffectState& state, EffectKernel kernel,
                        void* kernel_context, float to0_l, float to0_r,
                        float pre_lpf, float pre_hpf) {
    if (frames == 0 || (disable_mask & 1u) != 0) {
        return;
    }
    float* s0 = ring;
    float* s1 = ring + 2048;
    if (state.ce888 != 0 && !any_abs_ge_one(s1, 2 * frames)) {
        return;
    }
    state.ce888 = 0;
    if (pre_hpf > 0.0f && pre_hpf < 0.999f) {
        for (int f = 0; f < frames; ++f) {
            const int j = 2 * f;
            state.pre_hpf1_lp_l += pre_hpf * (s1[j] - state.pre_hpf1_lp_l);
            state.pre_hpf1_lp_r += pre_hpf * (s1[j + 1] - state.pre_hpf1_lp_r);
            s1[j] -= state.pre_hpf1_lp_l;
            s1[j + 1] -= state.pre_hpf1_lp_r;
        }
    }
    if (pre_lpf > 0.0f && pre_lpf < 0.999f) {
        for (int f = 0; f < frames; ++f) {
            const int j = 2 * f;
            state.pre_lpf1_l += pre_lpf * (s1[j] - state.pre_lpf1_l);
            state.pre_lpf1_r += pre_lpf * (s1[j + 1] - state.pre_lpf1_r);
            s1[j] = state.pre_lpf1_l;
            s1[j + 1] = state.pre_lpf1_r;
        }
    }
    if (kernel != nullptr) {
        kernel(ring, frames, kernel_context);
    }
    state.ce888 = any_abs_ge_one(s1, 2 * frames) ? 0 : 1;
    if ((disable_mask & 0x10u) == 0) {
        for (int i = 0; i < frames >> 1; ++i) {
            float* d = s0 + 4 * i;
            const float* s = s1 + 4 * i;
            d[0] = s[0] * to0_l + d[0];
            d[1] = s[1] * to0_r + d[1];
            d[2] = s[2] * to0_l + d[2];
            d[3] = s[3] * to0_r + d[3];
        }
    }
}

void apply_two_band_eq(float* slice, int frames, EffectState& state,
                       float low_gain, float low_alpha,
                       float high_gain, float high_alpha) {
    if (slice == nullptr || frames <= 0 ||
        (std::fabs(low_gain - 1.0f) < 1e-6f &&
         std::fabs(high_gain - 1.0f) < 1e-6f)) {
        return;
    }
    for (int f = 0; f < frames; ++f) {
        const int j = 2 * f;
        const float l = slice[j];
        const float r = slice[j + 1];
        state.eq_low_l += low_alpha * (l - state.eq_low_l);
        state.eq_low_r += low_alpha * (r - state.eq_low_r);
        state.eq_high_l += high_alpha * (l - state.eq_high_l);
        state.eq_high_r += high_alpha * (r - state.eq_high_r);
        const float high_l = l - state.eq_high_l;
        const float high_r = r - state.eq_high_r;
        slice[j] = l + (low_gain - 1.0f) * state.eq_low_l +
                   (high_gain - 1.0f) * high_l;
        slice[j + 1] = r + (low_gain - 1.0f) * state.eq_low_r +
                       (high_gain - 1.0f) * high_r;
    }
}

void effect_wrap_slice2(float* ring, int frames, uint32_t disable_mask,
                        EffectState& state, EffectKernel kernel,
                        float to1_l, float to1_r, float to0_l, float to0_r,
                        void* kernel_context, float pre_lpf) {
    if (frames == 0 || (disable_mask & 2u) != 0) {
        return;
    }
    float* s0 = ring;
    float* s1 = ring + 2048;
    float* s2 = ring + 4096;
    if (state.ce88c != 0 && !any_abs_ge_one(s2, 2 * frames)) {
        return;
    }
    state.ce88c = 0;
    if (pre_lpf > 0.0f && pre_lpf < 0.999f) {
        for (int f = 0; f < frames; ++f) {
            const int j = 2 * f;
            state.pre_lpf2_l += pre_lpf * (s2[j] - state.pre_lpf2_l);
            state.pre_lpf2_r += pre_lpf * (s2[j + 1] - state.pre_lpf2_r);
            s2[j] = state.pre_lpf2_l;
            s2[j + 1] = state.pre_lpf2_r;
        }
    }
    if (kernel != nullptr) {
        kernel(ring, frames, kernel_context);
    }
    state.ce88c = any_abs_ge_one(s2, 2 * frames) ? 0 : 1;
    if ((disable_mask & 0x80u) == 0) {
        for (int i = 0; i < frames >> 1; ++i) {
            const float* s = s2 + 4 * i;
            float* d = s1 + 4 * i;
            d[0] = dual_mul_add(s[1], to1_r, s[0], to1_l, d[0]);
            d[2] = dual_mul_add(s[3], to1_r, s[2], to1_l, d[2]);
        }
    }
    if ((disable_mask & 0x20u) == 0) {
        mix_stereo(s0, s2, frames, to0_l, to0_r);
    }
}

void effect_wrap_slice3(float* ring, int frames, uint32_t disable_mask,
                        EffectState& state, EffectKernel kernel,
                        float to2_l, float to2_r, float to1_l, float to1_r,
                        float to0_l, float to0_r,
                        void* kernel_context) {
    if (frames == 0 || (disable_mask & 4u) != 0) {
        return;
    }
    float* s0 = ring;
    float* s1 = ring + 2048;
    float* s2 = ring + 4096;
    float* s3 = ring + 6144;
    if (state.ce890 != 0 && !any_abs_ge_one(s3, 2 * frames)) {
        return;
    }
    state.ce890 = 0;
    if (kernel != nullptr) {
        kernel(ring, frames, kernel_context);
    }
    state.ce890 = any_abs_ge_one(s3, 2 * frames) ? 0 : 1;
    if ((disable_mask & 0x200u) == 0) {
        mix_stereo(s2, s3, frames, to2_l, to2_r);
    }
    if ((disable_mask & 0x100u) == 0) {
        for (int i = 0; i < frames >> 1; ++i) {
            const float* s = s3 + 4 * i;
            float* d = s1 + 4 * i;
            d[0] = dual_mul_add(s[1], to1_r, s[0], to1_l, d[0]);
            d[2] = dual_mul_add(s[3], to1_r, s[2], to1_l, d[2]);
        }
    }
    if ((disable_mask & 0x40u) == 0) {
        mix_stereo(s0, s3, frames, to0_l, to0_r);
    }
}

void scale_dry_slice0(float* ring, int frames, float left, float right) {
    const int pairs = frames >> 1;
    const double gain_l = static_cast<double>(left);
    const double gain_r = static_cast<double>(right);
    float* p = ring;
    for (int i = 0; i < pairs; ++i, p += 4) {
        const float l0 = static_cast<float>(static_cast<double>(p[0]) * gain_l);
        const float r0 = static_cast<float>(static_cast<double>(p[1]) * gain_r);
        const float l1 = static_cast<float>(static_cast<double>(p[2]) * gain_l);
        const float r1 = static_cast<float>(static_cast<double>(p[3]) * gain_r);
        p[0] = l0;
        p[1] = r0;
        p[2] = l1;
        p[3] = r1;
    }
}

int scale_count(int count, int ratio_code) {
    if (ratio_code == 1) {
        return (count * 3) >> 2;
    }
    if (ratio_code == 2) {
        return count >> 1;
    }
    if (ratio_code == 3) {
        return count >> 2;
    }
    return count;
}

}  // namespace sxg::dsp
