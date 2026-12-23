#include "sxg_variation.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>

namespace sxg {

namespace {
float trunc_to_float(double value) {
    if (!std::isfinite(value)) {
        return static_cast<float>(value);
    }
    float result = static_cast<float>(value);
    if (std::fabs(static_cast<double>(result)) > std::fabs(value)) {
        uint32_t bits;
        std::memcpy(&bits, &result, sizeof(bits));
        const uint32_t magnitude = bits & 0x7FFFFFFFu;
        if (magnitude != 0) {
            bits = (bits & 0x80000000u) | (magnitude - 1u);
            std::memcpy(&result, &bits, sizeof(result));
        }
    }
    return result;
}
inline float fv_mul(float a, float b) {
    return trunc_to_float(static_cast<double>(a) * static_cast<double>(b));
}
inline float fv_add(float a, float b) {
    return trunc_to_float(static_cast<double>(a) + static_cast<double>(b));
}
inline float fv_sub(float a, float b) {
    return trunc_to_float(static_cast<double>(a) - static_cast<double>(b));
}
double round24(double value) {
    if (!std::isfinite(value) || value == 0.0) {
        return value;
    }
    int exponent = 0;
    const double mantissa = std::frexp(value, &exponent);
    const double truncated = std::trunc(mantissa * 16777216.0);
    return std::ldexp(truncated, exponent - 24);
}
float next_toward_zero(float value) {
    uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    const uint32_t magnitude = bits & 0x7FFFFFFFu;
    if (magnitude != 0) {
        bits = (bits & 0x80000000u) | (magnitude - 1u);
        std::memcpy(&value, &bits, sizeof(value));
    }
    return value;
}
double add_with_sticky(float base, double other) {
    if (other == 0.0) {
        return static_cast<double>(base);
    }
    const double sum = static_cast<double>(base) + other;
    if (sum == static_cast<double>(base)) {
        if ((base > 0.0f && other < 0.0) ||
            (base < 0.0f && other > 0.0)) {
            return static_cast<double>(next_toward_zero(base));
        }
        return static_cast<double>(base);
    }
    return round24(sum);
}
int32_t fistp_i32(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) {
        return INT32_MIN;
    }
    const double rounded = std::trunc(static_cast<double>(value));
    if (rounded < -2147483648.0 || rounded > 2147483647.0) {
        return INT32_MIN;
    }
    return static_cast<int32_t>(rounded);
}
}  // namespace

void render_variation_24de3_kernel(float* ring, int frames, void* context) {
    if (context != nullptr) {
        render_variation_24de3(ring, frames,
                               *static_cast<Variation24de3State*>(context));
    }
}

void render_variation_24de3(float* ring, int frames, Variation24de3State& s) {
    render_variation_24de3_data(ring + 6144, frames, s);
}

void render_variation_24de3_data(float* sample, int frames, Variation24de3State& s) {
    if (frames == 0) {
        return;
    }
    const int32_t frame_bits = frames;
    float a2bits;
    std::memcpy(&a2bits, &frame_bits, sizeof(a2bits));
    float v4 = a2bits;
    int32_t remaining = frames;
    while (remaining != 0) {
        const float v5 = sample[0];
        sample[0] = s.cc04c;
        --remaining;

        const float p1 = fv_mul(s.cbdc0, s.cc010);
        const float p2 = fv_mul(s.cbdb8, s.cc00c);
        const float p3 = fv_mul(s.cbdbc, v5);
        const float v6 = fv_add(fv_add(p1, p2), p3);
        s.cc00c = v5;
        const float q1 = fv_mul(s.cbdcc, s.cc014);
        const float q2 = fv_mul(s.cbdc4, s.cc010);
        const float q3 = fv_mul(s.cbdc8, v6);
        s.cc014 = fv_add(fv_add(q1, q2), q3);
        s.cc010 = v6;

        const float v7 = sample[1];
        sample[1] = s.cc050;
        const float r1 = fv_mul(s.cbd7c, s.cc020);
        const float r2 = fv_mul(s.cbd74, s.cc01c);
        const float r3 = fv_mul(s.cbd78, v7);
        const float v8 = fv_add(fv_add(r1, r2), r3);
        const float t1 = fv_mul(s.cbd88, s.cc024);
        const float t2 = fv_mul(s.cbd80, s.cc020);
        const float t3 = fv_mul(s.cbd84, v8);
        s.cc024 = fv_add(fv_add(t1, t2), t3);
        s.cc020 = v8;
        s.cc01c = v7;

        if ((remaining & 3) == 3) {
            float v9 = fv_add(s.cbdb0, s.cc048);
            if (v9 > 1.0f) {
                v9 = fv_sub(v9, 2.0f);
            }
            s.cc048 = v9;
            const float av = static_cast<float>(std::fabs(static_cast<double>(v9)));
            const float v16 = fv_sub(fv_mul(av, s.cbdd0), s.cbdd4);
            const int32_t iv = fistp_i32(v16);
            const uint32_t shift = static_cast<uint32_t>(iv) & 31u;
            const int32_t pow_int = static_cast<int32_t>(1u << shift);
            const float frac = fv_add(fv_sub(v16, static_cast<float>(iv)), 1.0f);
            const float powf = trunc_to_float(
                static_cast<double>(pow_int) * static_cast<double>(s.cbeb4));
            float gain = fv_mul(powf, frac);
            if (gain >= 1.0) gain = 1.0;
            if (gain <= -1.0) gain = -1.0;
            v4 = gain;
        }

        const float u1 = fv_mul(s.cbde0, s.cc02c);
        const float u2 = fv_mul(s.cbddc, s.cc028);
        const float u3 = fv_mul(s.cbdd8, s.cc014);
        const float u_sum = fv_add(fv_add(u1, u2), u3);
        const double u_gain =
            round24(static_cast<double>(u_sum) * static_cast<double>(v4));
        const float p_de4 = fv_mul(s.cbde4, s.cc028);
        const float v13 = trunc_to_float(add_with_sticky(p_de4, u_gain));
        s.cc028 = v13;
        const float p_dec = fv_mul(s.cbdec, s.cc02c);
        const double p_v13 =
            round24(static_cast<double>(v13) * static_cast<double>(v4));
        s.cc02c = trunc_to_float(add_with_sticky(p_dec, p_v13));
        const float l1 = fv_mul(s.cbea0, v13);
        const float l2 = fv_mul(s.cbe9c, s.cc014);
        s.cc04c = fv_mul(fv_add(l1, l2), s.cc058);

        const float w1 = fv_mul(s.cbe14, s.cc034);
        const float w2 = fv_mul(s.cbe10, s.cc030);
        const float w3 = fv_mul(s.cbe0c, s.cc024);
        const float w4 = fv_mul(s.cbe08, s.cc014);
        const float w_sum = fv_add(fv_add(fv_add(w1, w2), w3), w4);
        const double w_gain =
            round24(static_cast<double>(w_sum) * static_cast<double>(v4));
        const float p_18 = fv_mul(s.cbe18, s.cc030);
        const float v14 = trunc_to_float(add_with_sticky(p_18, w_gain));
        s.cc030 = v14;
        const float p_20 = fv_mul(s.cbe20, s.cc034);
        const double p_v14 =
            round24(static_cast<double>(v14) * static_cast<double>(v4));
        s.cc034 = trunc_to_float(add_with_sticky(p_20, p_v14));
        const float rl1 = fv_mul(s.cbe6c, v14);
        const float rl2 = fv_mul(s.cbe64, s.cc024);
        s.cc050 = fv_mul(fv_add(rl1, rl2), s.cc058);

        const float d1 = fv_mul(s.cbeac, s.cc058);
        const float v15 = fv_add(d1, s.cbea8);
        s.cc058 = (v15 <= 1.0f) ? v15 : 1.0f;
        sample += 2;
    }
}

void render_variation_kernel(float* ring, int frames, void* context) {
    if (context != nullptr) {
        render_variation_23944(ring, frames, *static_cast<VariationState*>(context));
    }
}

void render_variation_2499c_kernel(float* ring, int frames, void* context) {
    if (context != nullptr) {
        render_variation_2499c(ring, frames,
                               *static_cast<Variation2499cState*>(context));
    }
}

void render_variation_2499c(float* ring, int frames, Variation2499cState& s) {
    if (frames == 0 || s.buffer == nullptr) {
        return;
    }
    float* sample = ring + 6144;
    int32_t cursor = s.ce884 & 0xFFFF;
    for (int i = 0; i < frames; ++i) {
        const float left = sample[0];
        const float right = sample[1];
        const float v6 = left * s.cbd6c + right * s.cbd70;
        const float old_l = s.cc04c;
        const float old_r = s.cc050;
        s.cc04c = left;
        s.cc050 = right;
        sample[0] = old_l;
        sample[1] = old_r;

        const float v9 = s.cbd74 * s.cc01c;
        s.cc01c = v6;
        const float v10 = s.cbd7c * s.cc020 + (s.cbd78 * v6 + v9);
        const float v11 = s.cbd80 * s.cc020;
        s.cc020 = v10;
        const float v12 = s.cbd88 * s.cc024 + (s.cbd84 * v10 + v11);
        s.cc024 = v12;

        const float v14 = s.buffer[(cursor + s.cbf48) & 0x7FFF];
        s.buffer[(cursor + s.cbf54) & 0x7FFF] = v14 * s.cbd8c + v12;
        const int32_t b4c = (cursor + s.cbf4c) & 0x7FFF;
        const int32_t b50 = (cursor + s.cbf50) & 0x7FFF;
        const float v17 = s.cbd9c * v14 + s.cbd98 * s.buffer[b4c];
        const float v18 = s.cbdac * v17;
        const float v19 = v17 * s.cbda4 + s.cbda0 * s.buffer[b50];
        const float v20 = v18 + s.cbda8 * s.buffer[b50];
        s.buffer[(cursor + s.cbf58) & 0x7FFF] =
            v14 * s.cbd94 + s.cbd90 * s.buffer[b4c];
        s.buffer[(cursor + s.cbf5c) & 0x7FFF] = v19;

        const float v22 = s.cc038 * s.cbe4c;
        const float v23 = s.buffer[(cursor + s.cbf88) & 0x7FFF];
        s.cc038 = v23;
        const float v24 = s.cbe54 * v20 + v22 + v23 * s.cbe50;
        const float v25 = s.cc03c * s.cbe58;
        const float v26 = s.buffer[(cursor + s.cbf8c) & 0x7FFF];
        s.cc03c = v26;
        s.buffer[(cursor + s.cbf98) & 0x7FFF] =
            s.cbe60 * v20 + v25 + v26 * s.cbe5c;
        s.buffer[(cursor + s.cbfa0) & 0x7FFF] = v24;

        const float v28 = s.cc040 * s.cbe84;
        const float v29 = s.buffer[(cursor + s.cbf9c) & 0x7FFF];
        s.cc040 = v29;
        const float v30 = s.cbe8c * v20 + v28 + v29 * s.cbe88;
        const float v31 = s.cc044 * s.cbe90;
        const float v32 = s.buffer[(cursor + s.cbfa4) & 0x7FFF];
        s.cc044 = v32;
        s.buffer[(cursor + s.cbfac) & 0x7FFF] =
            v20 * s.cbe98 + v31 + v32 * s.cbe94;
        s.buffer[(cursor + s.cbfb0) & 0x7FFF] = v30;

        const int32_t b60 = (cursor + s.cbf60) & 0x7FFF;
        const float v35 = s.cbe38 * s.buffer[b60];
        const float v36 = s.cbe04 * s.buffer[b60] +
                          (s.buffer[(cursor + s.cbf64) & 0x7FFF] +
                           s.buffer[(cursor + s.cbf68) & 0x7FFF] +
                           s.buffer[(cursor + s.cbf6c) & 0x7FFF] +
                           s.buffer[(cursor + s.cbf70) & 0x7FFF]) *
                              s.cbdf4;
        const int32_t b94 = (cursor + s.cbf94) & 0x7FFF;
        const float v38 = s.cbe74 * s.buffer[b94];
        const float out_l =
            ((s.cbe80 * v36 + s.cbe7c * s.buffer[b94]) * s.cbea4 +
             s.cc04c * s.cbe9c) *
            s.cc058;
        s.cc04c = out_l;
        s.buffer[(cursor + s.cbfa8) & 0x7FFF] = v36 * s.cbe78 + v38;
        const float v39 = v35 +
                          (s.buffer[(cursor + s.cbf74) & 0x7FFF] +
                           s.buffer[(cursor + s.cbf78) & 0x7FFF] +
                           s.buffer[(cursor + s.cbf7c) & 0x7FFF] +
                           s.buffer[(cursor + s.cbf80) & 0x7FFF]) *
                              s.cbe28;
        const int32_t b84 = (cursor + s.cbf84) & 0x7FFF;
        const float v41 = s.cbe3c * s.buffer[b84];
        const float out_r =
            ((s.cbe48 * v39 + s.cbe44 * s.buffer[b84]) * s.cbe70 +
             s.cc050 * s.cbe68) *
            s.cc058;
        s.cc050 = out_r;
        s.buffer[(cursor + s.cbf90) & 0x7FFF] = v39 * s.cbe40 + v41;
        const float decayed = s.cc058 * s.cbeac + s.cbea8;
        s.cc058 = (decayed >= 1.0f) ? 1.0f : decayed;
        sample += 2;
        cursor = (cursor - 1) & 0x7FFF;
    }
    s.ce884 = cursor;
}

void render_variation_24798_kernel(float* ring, int frames, void* context) {
    if (context != nullptr) {
        render_variation_24798(ring, frames,
                               *static_cast<Variation24798State*>(context));
    }
}

void render_variation_24798(float* ring, int frames, Variation24798State& s) {
    if (frames == 0) {
        return;
    }
    float* sample = ring + 6144;
    int32_t cursor = s.ce880 & 0xFFFF;
    for (int i = 0; i < frames; ++i) {
        const float left = sample[0];
        const float right = sample[1];
        const float v5 = left * s.cbd6c + right * s.cbd70;
        const float old_l = s.cc04c;
        const float old_r = s.cc050;
        s.cc04c = left;
        s.cc050 = right;
        sample[0] = old_l;
        sample[1] = old_r;

        const float v8 = s.cbd74 * s.cc010;
        s.cc010 = v5;
        const float v9 = s.cbd7c * s.cc014 + (s.cbd78 * v5 + v8);
        const float v10 = s.cbd80 * s.cc014;
        s.cc014 = v9;
        const float v11 = s.cbd88 * s.cc018 + (s.cbd84 * v9 + v10);
        s.cc018 = v11;

        const float v12 = s.cbe40 * s.cc01c;
        s.cc01c = v11;
        const float v13 = s.cc020;
        const float v14 = s.cbe48 * s.cc020 + (s.cbe44 * v11 + v12);
        const float v15 = s.cbe5c * v14 +
                          (s.cbe58 * s.cc020 +
                           (s.cbe50 * s.cc028 +
                            (s.cbe54 * s.cc024 + s.cbe4c * s.cc02c)));
        s.cc020 = v14;
        s.cc02c = s.cc028;
        s.cc024 = v13;
        const float v16 = s.cbe60 * s.cc028;
        s.cc028 = v15;
        const float v17 = s.cbe68 * s.cc030 + (s.cbe64 * v15 + v16);
        s.cc050 = (s.cbe84 * v17 + s.cbe7c * s.cc050) * s.cc058;
        s.cc04c = (s.cbe78 * v17 + s.cbe6c * s.cc04c) * s.cc058;
        s.cc030 = v17;
        const float decayed = s.cc058 * s.cbeac + s.cbea8;
        s.cc058 = (decayed >= 1.0f) ? 1.0f : decayed;
        sample += 2;
        cursor = (cursor - 1) & 0x7FFF;
    }
    s.ce880 = cursor;
}

void render_variation_2225c_kernel(float* ring, int frames, void* context) {
    if (context != nullptr) {
        render_variation_2225c(ring, frames,
                               *static_cast<Variation2225cState*>(context));
    }
}

void render_variation_2225c(float* ring, int frames, Variation2225cState& s) {
    if (frames == 0 || s.buffer == nullptr) {
        return;
    }
    float* sample = ring + 6144;
    int32_t cursor = s.cc858 & 0xFFFF;
    for (int i = 0; i < frames; ++i) {
        const float right = sample[1];
        const float left = sample[0];
        const float old_left = s.cc04c;
        const float old_right = s.cc050;
        sample[0] = old_left;
        sample[1] = old_right;

        const float p1 = s.cbdb0 * s.cc00c;
        s.cc00c = left;
        const float p2 = s.cbdb8 * s.cc010;
        const float p3 = s.cbdb4 * left;
        const float v10 = p2 + (p3 + p1);
        const float p4 = s.cbe54 * s.cc010;
        s.cc010 = v10;
        const float p5 = s.cbe5c * s.cc014;
        const float p6 = s.cbe58 * v10;
        const float v12 = p5 + (p6 + p4);

        const float p7 = s.cbe18 * s.cc000;
        s.cc000 = right;
        const float p8 = s.cbe20 * s.cc004;
        const float p9 = s.cbe1c * right;
        const float v14 = p8 + (p9 + p7);
        const float p10 = s.cbe24 * s.cc004;
        s.cc004 = v14;
        const float p11 = s.cbe2c * s.cc008;
        const float p12 = s.cbe28 * v14;
        const float v15 = p11 + (p12 + p10);
        s.cc008 = v15;
        s.cc014 = v12;
        const int32_t idx_f58 = (cursor + s.cbf58) & 0x7FFF;
        const int32_t idx_f6c = (cursor + s.cbf6c) & 0x7FFF;
        const float v27 = s.buffer[idx_f58];
        const float v28 = s.buffer[idx_f6c];
        const float v16 = s.cbe30 * s.cc020;
        s.cc020 = v27;
        const float p13 = s.cbe3c * v28;
        const float p14 = s.cbe38 * s.cc02c;
        const float v17 = p13 + p14;
        s.cc02c = v28;
        const float v18 = v16 + s.cbe34 * v27;
        const int32_t idx_fa4 = (cursor + s.cbfa4) & 0x7FFF;
        const float bwrite = s.cbe64 * v18 +
                             (s.cbe68 * v17 +
                              (s.cbe60 * s.cc008 + s.cc014));
        s.buffer[(cursor + s.cbfa0) & 0x7FFF] = bwrite;
        s.buffer[idx_fa4] = s.cbe74 * v17 +
                            (s.cbe70 * v18 + s.cbe6c * s.cc008);
        const int32_t idx_f84 = (cursor + s.cbf84) & 0x7FFF;
        const int32_t idx_f98 = (cursor + s.cbf98) & 0x7FFF;
        const float b20 = s.buffer[idx_f84];
        const float b21 = s.buffer[idx_f98];
        const float dl = s.cbe80 * s.cc014 +
                         (s.cbe84 * s.cc008 +
                          (s.cbe88 * v27 +
                           (s.cbe8c * b20 + s.cbe90 * b21)));
        s.cc04c = dl * s.cc058;
        const float dr = s.cbe98 * s.cc008 +
                         (s.cbe94 * s.cc014 +
                          (s.cbe9c * v28 +
                           (s.cbea4 * b21 + s.cbea0 * b20)));
        s.cc050 = dr * s.cc058;
        const float decayed = s.cc058 * s.cbeac + s.cbea8;
        s.cc058 = (decayed >= 1.0f) ? 1.0f : decayed;
        sample += 2;
        cursor = (cursor - 1) & 0x7FFF;
    }
    s.cc858 = cursor;
}

void render_variation_220f8_kernel(float* ring, int frames, void* context) {
    if (context != nullptr) {
        render_variation_220f8(ring, frames,
                               *static_cast<Variation220f8State*>(context));
    }
}

void render_variation_220f8(float* ring, int frames, Variation220f8State& s) {
    if (frames == 0) {
        return;
    }
    float* sample = ring + 6144;
    int32_t cursor = s.cc854 & 0xFFFF;
    for (int frame = 0; frame < frames; ++frame) {
        const float right = sample[1];
        const float left = sample[0];
        const float old_left = s.cc04c;
        const float old_right = s.cc050;
        sample[0] = old_left;
        sample[1] = old_right;

        const float p1 = s.cbdb0 * s.cc00c;
        s.cc00c = left;
        const float p2 = s.cbdb8 * s.cc010;
        const float p3 = s.cbdb4 * left;
        const float v9 = p2 + (p3 + p1);
        const float p4 = s.cbe54 * s.cc010;
        s.cc010 = v9;
        const float p5 = s.cbe5c * s.cc014;
        const float p6 = s.cbe58 * v9;
        const float v11 = p5 + (p6 + p4);

        const float p7 = s.cbe18 * s.cc000;
        s.cc000 = right;
        const float p8 = s.cbe20 * s.cc004;
        const float p9 = s.cbe1c * right;
        const float v13 = p8 + (p9 + p7);
        const float p10 = s.cbe24 * s.cc004;
        s.cc004 = v13;
        const float p11 = s.cbe2c * s.cc008;
        const float p12 = s.cbe28 * v13;
        const float v15 = p11 + (p12 + p10);
        s.cc008 = v15;

        const float gain = s.cc058;
        s.cc050 = v15 * gain;
        s.cc014 = v11;
        s.cc04c = v11 * gain;
        const float decayed = gain * s.cbeac + s.cbea8;
        s.cc058 = (decayed >= 1.0f) ? 1.0f : decayed;
        sample += 2;
        cursor = (cursor - 1) & 0x7FFF;
    }
    s.cc854 = cursor;
}

void render_variation_23944(float* ring, int frames, VariationState& s) {
    if (frames == 0) {
        return;
    }
    float* sample = ring + 6144;  // slice3, interleaved stereo pairs
    int32_t cursor = s.cc870 & 0xFFFF;
    for (int frame = 0; frame < frames; ++frame) {
        const float left = sample[0];
        const float right = sample[1];
        const float old_left = s.cc04c;
        const float old_right = s.cc050;
        sample[0] = old_left;
        sample[1] = old_right;
        const float feedback = s.cc058;
        s.cc04c = left * feedback;
        s.cc050 = right * feedback;
        const float decayed = feedback * s.cbeac + s.cbea8;
        s.cc058 = (decayed >= 1.0f) ? 1.0f : decayed;
        sample += 2;
        cursor = (cursor - 1) & 0x7FFF;
    }
    s.cc870 = cursor;
}

}  // namespace sxg

namespace sxg {
namespace {
constexpr float kSimplePi = 3.14159265358979323846f;

inline float simple_clamp(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}
inline float simple_param(const VariationSimpleState& s, int index) {
    if (index < 0 || index >= 16) return 0.0f;
    return static_cast<float>(s.params[static_cast<size_t>(index)] & 0x7Fu);
}
inline float simple_lfo_hz(float v) {
    const float x = simple_clamp(v / 127.0f, 0.0f, 1.0f);
    return simple_clamp(0.05f * std::pow(800.0f, x), 0.03f, 40.0f);
}
inline float simple_db_gain(float v) {
    const float db = simple_clamp(v - 64.0f, -12.0f, 12.0f);
    return std::pow(10.0f, db / 20.0f);
}
inline float simple_cutoff_hz(float v) {
    const float x = simple_clamp((v - 34.0f) / 26.0f, 0.0f, 1.0f);
    return 1000.0f * std::pow(20.0f, x);
}
template <size_t N>
inline float simple_read_delay(const std::array<float, N>& buf,
                               float position) {
    const float size = static_cast<float>(N);
    float p = position;
    while (p < 0.0f) p += size;
    while (p >= size) p -= size;
    const int i0 = static_cast<int>(p) & static_cast<int>(N - 1);
    const int i1 = (i0 + 1) & static_cast<int>(N - 1);
    const float frac = p - static_cast<float>(static_cast<int>(p));
    return buf[static_cast<size_t>(i0)] * (1.0f - frac) +
           buf[static_cast<size_t>(i1)] * frac;
}
}  // namespace

void render_variation_simple_kernel(float* ring, int frames, void* context) {
    if (context != nullptr) {
        render_variation_simple(ring, frames,
                                *static_cast<VariationSimpleState*>(context));
    }
}

void render_variation_simple(float* ring, int frames,
                             VariationSimpleState& s) {
    if (frames <= 0 || ring == nullptr) {
        return;
    }
    float* buf = ring + 6144;
    const float rate = s.sample_rate > 0 ? static_cast<float>(s.sample_rate)
                                         : 44100.0f;
    int type = s.type_msb;
    if (type >= 0x0C && type <= 0x13) {
        // Alias native XG chorus/celeste/flanger/symphonic variation slots
        // onto the generic modulated-delay family when parameter edits route
        // through the fallback.
        type = 0x41 + ((type - 0x0C) >> 1);
    }
    const int lsb = s.type_lsb;
    const float fx_mod = s.control[0];

    // Thru (0x4E 0x40): pass the send slice unchanged.
    if (type == 0x4E && lsb == 0x40) {
        return;
    }

    if ((type >= 0x01 && type <= 0x0B) ||
        (type >= 0x14 && type <= 0x16)) {
        auto delay_ms = [&](int index, float fallback_ms) {
            const float p = simple_param(s, index);
            if (p <= 0.0f) return fallback_ms;
            return 2.0f + p * 4.0f;
        };
        float d_l = 40.0f, d_r = 40.0f, d2_l = 0.0f, d2_r = 0.0f;
        float fb_l = 0.0f, fb_r = 0.0f;
        float level = 0.5f;
        if (type == 0x05) {  // Delay L,C,R
            d_l = delay_ms(0, 100.0f);
            d_r = delay_ms(1, 140.0f);
            d2_l = d2_r = delay_ms(2, 100.0f);
            fb_l = fb_r = simple_clamp((simple_param(s, 4) - 64.0f) / 127.0f + 0.30f, -0.75f, 0.85f);
            level = simple_param(s, 5) / 127.0f;
        } else if (type == 0x06) {  // Delay L,R
            d_l = delay_ms(0, 100.0f);
            d_r = delay_ms(1, 130.0f);
            d2_l = d2_r = delay_ms(2, 80.0f);
            fb_l = fb_r = simple_clamp((simple_param(s, 4) - 64.0f) / 127.0f + 0.30f, -0.75f, 0.85f);
        } else if (type == 0x07) {  // Echo
            d_l = delay_ms(0, 120.0f);
            d_r = delay_ms(2, 140.0f);
            d2_l = delay_ms(5, 0.0f);
            d2_r = delay_ms(6, 0.0f);
            fb_l = simple_clamp((simple_param(s, 1) - 64.0f) / 127.0f + 0.35f, -0.75f, 0.85f);
            fb_r = simple_clamp((simple_param(s, 3) - 64.0f) / 127.0f + 0.35f, -0.75f, 0.85f);
            level = simple_param(s, 7) / 127.0f;
            if (level == 0.0f) level = 0.35f;
        } else if (type == 0x08) {  // Cross delay
            d_l = delay_ms(0, 100.0f);
            d_r = delay_ms(1, 130.0f);
            fb_l = fb_r = simple_clamp((simple_param(s, 2) - 64.0f) / 127.0f + 0.25f, -0.75f, 0.85f);
        } else if (type == 0x0A || type == 0x0B) {  // Gate / reverse gate
            d_l = delay_ms(0, 80.0f);
            d_r = delay_ms(0, 80.0f) * 1.13f;
            fb_l = fb_r = 0.15f;
        } else if (type >= 0x14) {  // Karaoke delay feedback
            d_l = delay_ms(0, 90.0f);
            d_r = delay_ms(0, 90.0f) * 1.07f;
            fb_l = fb_r = simple_clamp((simple_param(s, 1) - 64.0f) / 127.0f + 0.35f, -0.75f, 0.85f);
        } else {  // variation reverb-like programs 1..4 and early reflections
            d_l = 35.0f;
            d_r = 47.0f;
            d2_l = 71.0f;
            d2_r = 89.0f;
            fb_l = fb_r = type <= 0x04 ? 0.55f : 0.25f;
            level = 0.5f;
        }
        const float ms_to_samples = rate / 1000.0f;
        const float max_delay = static_cast<float>(VariationSimpleState::kDelaySize - 2);
        auto to_samples = [&](float ms) {
            return simple_clamp(ms * ms_to_samples, 1.0f, max_delay);
        };
        const float sl = to_samples(d_l);
        const float sr = to_samples(d_r);
        const float s2l = to_samples(d2_l);
        const float s2r = to_samples(d2_r);
        const float wet = simple_clamp(simple_param(s, 8) / 127.0f, 0.0f, 1.0f);
        const float dry = 1.0f - wet;
        const size_t mask = static_cast<size_t>(VariationSimpleState::kDelaySize - 1);
        for (int f = 0; f < frames; ++f) {
            const float in_l = buf[2 * f];
            const float in_r = buf[2 * f + 1];
            const float dl = simple_read_delay(s.delay_l,
                static_cast<float>(s.delay_pos) - sl);
            const float dr = simple_read_delay(s.delay_r,
                static_cast<float>(s.delay_pos) - sr);
            float dl2 = 0.0f, dr2 = 0.0f;
            if (d2_l > 0.0f || d2_r > 0.0f) {
                dl2 = simple_read_delay(s.delay_l,
                    static_cast<float>(s.delay_pos) - s2l);
                dr2 = simple_read_delay(s.delay_r,
                    static_cast<float>(s.delay_pos) - s2r);
            }
            const float wl = dl + level * dl2;
            const float wr = dr + level * dr2;
            s.delay_l[static_cast<size_t>(s.delay_pos) & mask] =
                in_l + wl * fb_l;
            s.delay_r[static_cast<size_t>(s.delay_pos) & mask] =
                in_r + wr * fb_r;
            s.delay_pos = (s.delay_pos + 1) &
                          (VariationSimpleState::kDelaySize - 1);
            buf[2 * f] = in_l * dry + wl * wet;
            buf[2 * f + 1] = in_r * dry + wr * wet;
        }
        return;
    }

    if (type >= 0x41 && type <= 0x44) {
        const float freq = simple_lfo_hz(simple_param(s, 0));
        const float p_depth = simple_param(s, 1);
        const float p_fb = simple_param(s, 2);
        const float p_delay = simple_param(s, 3);
        // DRY/WET is XG parameter 10 (address 0x54 == params[9]).
        const float wet = simple_clamp(simple_param(s, 9) / 127.0f, 0.0f, 1.0f);
        const float dry = 1.0f - wet;
        const float depth_ms = (type == 0x43 ? 0.15f + p_depth * 0.035f
                               : type == 0x42 ? 0.8f + p_depth * 0.11f
                               : type == 0x44 ? 1.2f + p_depth * 0.10f
                                               : 0.4f + p_depth * 0.07f) +
                               fx_mod * 0.5f;
        const float base_ms = (type == 0x43 ? 0.4f + p_delay * 0.05f
                               : type == 0x42 ? 2.0f + p_delay * 0.10f
                               : type == 0x44 ? 6.0f + p_delay * 0.12f
                                               : 3.0f + p_delay * 0.18f);
        const float feedback = simple_clamp((p_fb - 64.0f) / 64.0f, -0.9f, 0.9f) *
                               (type == 0x43 ? 0.9f : 0.45f);
        const float delta = 2.0f * kSimplePi * freq / rate;
        for (int f = 0; f < frames; ++f) {
            const float in_l = buf[2 * f];
            const float in_r = buf[2 * f + 1];
            const float lfo_l = std::sin(s.lfo_phase);
            const float lfo_r = type == 0x44
                ? std::sin(s.lfo_phase + 2.0f * kSimplePi / 3.0f)
                : std::sin(s.lfo_phase2);
            const float d_l = (base_ms + depth_ms * lfo_l) * rate / 1000.0f;
            const float d_r = (base_ms + depth_ms * lfo_r) * rate / 1000.0f;
            const float dl = simple_read_delay(s.delay_l,
                                               static_cast<float>(s.delay_pos) - d_l);
            const float dr = simple_read_delay(s.delay_r,
                                               static_cast<float>(s.delay_pos) - d_r);
            const float mono = (dl + dr) * 0.5f;
            const float wet_l = type == 0x44 ? 0.55f * dl + 0.45f * mono : dl;
            const float wet_r = type == 0x44 ? 0.55f * dr + 0.45f * mono : dr;
            s.delay_l[static_cast<size_t>(s.delay_pos)] = in_l + wet_l * feedback;
            s.delay_r[static_cast<size_t>(s.delay_pos)] = in_r + wet_r * feedback;
            s.delay_pos = (s.delay_pos + 1) & (VariationSimpleState::kDelaySize - 1);
            s.lfo_phase += delta;
            if (s.lfo_phase > 2.0f * kSimplePi) s.lfo_phase -= 2.0f * kSimplePi;
            s.lfo_phase2 += delta;
            if (s.lfo_phase2 > 2.0f * kSimplePi) s.lfo_phase2 -= 2.0f * kSimplePi;
            buf[2 * f] = in_l * dry + wet_l * wet;
            buf[2 * f + 1] = in_r * dry + wet_r * wet;
        }
        return;
    }

    if (type == 0x45 || type == 0x46 || type == 0x47) {
        const float freq = simple_lfo_hz(simple_param(s, 0));
        const float p_depth = type == 0x45 ? simple_param(s, 1)
                             : type == 0x46 ? simple_param(s, 1)
                                            : simple_param(s, 1);
        const float depth = simple_clamp(p_depth / 127.0f + fx_mod * 0.5f,
                                         0.0f, 1.0f);
        const float wet = type == 0x45
            ? simple_clamp(simple_param(s, 6) / 127.0f, 0.0f, 1.0f)
            : 1.0f;
        const float delta = 2.0f * kSimplePi * freq / rate;
        for (int f = 0; f < frames; ++f) {
            const float in_l = buf[2 * f];
            const float in_r = buf[2 * f + 1];
            const float lfo = std::sin(s.lfo_phase);
            const float lfo2 = std::sin(s.lfo_phase2);
            float out_l = in_l;
            float out_r = in_r;
            if (type == 0x45) {
                // Rotary speaker: rotating amplitude and stereo image.
                const float am = 1.0f - depth * 0.45f * (0.5f + 0.5f * lfo);
                const float pan = 0.5f + 0.5f * depth * lfo2;
                out_l = in_l * am * (1.0f - pan * 0.8f);
                out_r = in_r * am * (0.2f + pan * 0.8f);
                out_l = in_l * (1.0f - wet) + out_l * wet;
                out_r = in_r * (1.0f - wet) + out_r * wet;
            } else if (type == 0x46) {
                const float am = 1.0f - depth * 0.5f * (1.0f + lfo);
                out_l = in_l * am;
                out_r = in_r * am;
            } else {
                // Auto pan; parameter 4 selects direction; treat 0..5 as
                // amplitude/pan shapes around the L/R axis.
                const int direction = static_cast<int>(simple_param(s, 3));
                const float pan = 0.5f + 0.5f * depth *
                    (direction == 3 || direction == 4 ? std::fabs(lfo) : lfo);
                out_l = in_l * (1.0f - pan);
                out_r = in_r * pan;
            }
            s.lfo_phase += delta;
            if (s.lfo_phase > 2.0f * kSimplePi) s.lfo_phase -= 2.0f * kSimplePi;
            s.lfo_phase2 += delta;
            if (s.lfo_phase2 > 2.0f * kSimplePi) s.lfo_phase2 -= 2.0f * kSimplePi;
            buf[2 * f] = out_l;
            buf[2 * f + 1] = out_r;
        }
        return;
    }

    if (type == 0x48) {
        const float freq = simple_lfo_hz(simple_param(s, 0));
        const float depth = simple_clamp(simple_param(s, 1) / 127.0f +
                                         fx_mod * 0.5f, 0.0f, 1.0f);
        const float wet = simple_clamp(simple_param(s, 8) / 127.0f, 0.0f, 1.0f);
        const float fb = simple_clamp((simple_param(s, 3) - 64.0f) / 64.0f,
                                      -0.85f, 0.85f) * 0.6f;
        const float delta = 2.0f * kSimplePi * freq / rate;
        const float stage = 4.0f + simple_param(s, 9) * 0.5f;
        for (int f = 0; f < frames; ++f) {
            const float in_l = buf[2 * f];
            const float in_r = buf[2 * f + 1];
            const float mod_l = 0.5f + 0.5f * std::sin(s.lfo_phase);
            const float mod_r = 0.5f + 0.5f * std::sin(s.lfo_phase2);
            const float fc_l = 300.0f + (200.0f + 2600.0f * mod_l) * (0.3f + depth);
            const float fc_r = 300.0f + (200.0f + 2600.0f * mod_r) * (0.3f + depth);
            const float wl = simple_clamp(2.0f * kSimplePi * fc_l / rate, 0.0001f, 0.99f);
            const float wr = simple_clamp(2.0f * kSimplePi * fc_r / rate, 0.0001f, 0.99f);
            const float al = (1.0f - wl) / (1.0f + wl);
            const float ar = (1.0f - wr) / (1.0f + wr);
            float xl = in_l + fb * s.ph_l3;
            float xr = in_r + fb * s.ph_r3;
            const float yl0 = -al * xl + s.ph_l0; s.ph_l0 = xl + al * yl0;
            const float yl1 = -al * yl0 + s.ph_l1; s.ph_l1 = yl0 + al * yl1;
            const float yl2 = -al * yl1 + s.ph_l2; s.ph_l2 = yl1 + al * yl2;
            const float yl3 = -al * yl2 + s.ph_l3; s.ph_l3 = yl2 + al * yl3;
            const float yr0 = -ar * xr + s.ph_r0; s.ph_r0 = xr + ar * yr0;
            const float yr1 = -ar * yr0 + s.ph_r1; s.ph_r1 = yr0 + ar * yr1;
            const float yr2 = -ar * yr1 + s.ph_r2; s.ph_r2 = yr1 + ar * yr2;
            const float yr3 = -ar * yr2 + s.ph_r3; s.ph_r3 = yr2 + ar * yr3;
            (void)stage;
            s.lfo_phase += delta;
            if (s.lfo_phase > 2.0f * kSimplePi) s.lfo_phase -= 2.0f * kSimplePi;
            s.lfo_phase2 += delta;
            if (s.lfo_phase2 > 2.0f * kSimplePi) s.lfo_phase2 -= 2.0f * kSimplePi;
            buf[2 * f] = in_l * (1.0f - wet) + yl3 * wet;
            buf[2 * f + 1] = in_r * (1.0f - wet) + yr3 * wet;
        }
        return;
    }

    if (type == 0x49 || type == 0x4A || type == 0x4B) {
        const float drive_raw = simple_param(s, 0);
        const float drive = 1.0f + (drive_raw / 127.0f) *
                                   (type == 0x49 ? 30.0f : type == 0x4A ? 8.0f : 0.6f) +
                            fx_mod * 3.0f;
        const int lpf_index = type == 0x4B ? 2 : 3;
        const int out_index = type == 0x4B ? 3 : 4;
        // XG DRY/WET is parameter 10 (params[9]); EDGE is optional param 11
        // (address 0x70 == params[10]).
        const int wet_index = 9;
        const int edge_index = 10;
        if (type == 0x4B && simple_param(s, 1) <= 0.0f) {
            return;  // AMP TYPE = OFF bypasses the simulator.
        }
        const float fc = simple_cutoff_hz(simple_param(s, lpf_index));
        const float lp_alpha = 1.0f - std::exp(-2.0f * kSimplePi * fc / rate);
        const float out_norm = simple_clamp(simple_param(s, out_index) / 127.0f,
                                            0.0f, 1.0f);
        // Output Level follows the driver's steep post-distortion gain curve;
        // a linear 0..1 trim left the amp simulator far quieter than original.
        // Amp Simulator is a wet-only return at its XG defaults, so its
        // output level setting maps to a large post-distortion gain.
        const float out_gain = (type == 0x4B ? 5000.0f : 14.0f) *
                               out_norm * out_norm;
        const float wet = simple_clamp(simple_param(s, wet_index) / 127.0f,
                                       0.0f, 1.0f);
        const float edge = simple_clamp(simple_param(s, edge_index) / 127.0f,
                                        0.0f, 1.0f);
        for (int f = 0; f < frames; ++f) {
            const float in_l = buf[2 * f];
            const float in_r = buf[2 * f + 1];
            const float amp_trim = type == 0x4B ? 0.3f : 1.0f;
            float l = in_l * drive * amp_trim;
            float r = in_r * drive * amp_trim;
            if (type == 0x4B) {
                const int amp_type = static_cast<int>(simple_param(s, 1));
                if (amp_type == 3) { l += 0.15f * s.lp_l; r += 0.15f * s.lp_r; }
                if (amp_type == 1) { l *= 1.3f; r *= 1.3f; }
            }
            l = std::tanh(l * (0.6f + edge * 1.4f));
            r = std::tanh(r * (0.6f + edge * 1.4f));
            s.lp_l += lp_alpha * (l - s.lp_l);
            s.lp_r += lp_alpha * (r - s.lp_r);
            const float yl = s.lp_l * out_gain;
            const float yr = s.lp_r * out_gain;
            if (type == 0x4B) {
                buf[2 * f] = yl;
                buf[2 * f + 1] = yr;
            } else {
                buf[2 * f] = in_l * (1.0f - wet) + yl * wet;
                buf[2 * f + 1] = in_r * (1.0f - wet) + yr * wet;
            }
        }
        return;
    }

    if (type == 0x4C || type == 0x4D) {
        const bool three_band = type == 0x4C;
        const float low_hz = three_band
            ? 80.0f * std::pow(12.0f, simple_param(s, 5) / 127.0f)
            : 80.0f * std::pow(12.0f, simple_param(s, 0) / 127.0f);
        const float high_hz = three_band
            ? 1500.0f * std::pow(10.0f, simple_param(s, 6) / 127.0f)
            : 1500.0f * std::pow(10.0f, simple_param(s, 2) / 127.0f);
        const float mid_hz = 500.0f * std::pow(16.0f, simple_param(s, 1) / 127.0f);
        const float low_gain = simple_db_gain(simple_param(s, three_band ? 0 : 1));
        const float mid_gain = simple_db_gain(simple_param(s, three_band ? 2 : 64));
        const float high_gain = simple_db_gain(simple_param(s, three_band ? 4 : 3));
        const float a_low = 1.0f - std::exp(-2.0f * kSimplePi *
                                           simple_clamp(low_hz, 20.0f, 8000.0f) / rate);
        const float a_high = 1.0f - std::exp(-2.0f * kSimplePi *
                                            simple_clamp(high_hz, 200.0f, 18000.0f) / rate);
        const float a_mid = 1.0f - std::exp(-2.0f * kSimplePi *
                                           simple_clamp(mid_hz, 100.0f, 10000.0f) / rate);
        for (int f = 0; f < frames; ++f) {
            const float in_l = buf[2 * f];
            const float in_r = buf[2 * f + 1];
            s.lp_l += a_low * (in_l - s.lp_l);
            s.lp_r += a_low * (in_r - s.lp_r);
            s.hp_l += a_high * (in_l - s.hp_l);
            s.hp_r += a_high * (in_r - s.hp_r);
            s.mid_l += a_mid * (in_l - s.mid_l);
            s.mid_r += a_mid * (in_r - s.mid_r);
            const float low_l = s.lp_l;
            const float low_r = s.lp_r;
            const float high_l = in_l - s.hp_l;
            const float high_r = in_r - s.hp_r;
            const float mid_l = s.mid_l - low_l;
            const float mid_r = s.mid_r - low_r;
            buf[2 * f] = in_l + (low_gain - 1.0f) * low_l +
                         (mid_gain - 1.0f) * mid_l +
                         (high_gain - 1.0f) * high_l;
            buf[2 * f + 1] = in_r + (low_gain - 1.0f) * low_r +
                             (mid_gain - 1.0f) * mid_r +
                             (high_gain - 1.0f) * high_r;
        }
        return;
    }

    if (type == 0x4E) {
        const float freq = simple_lfo_hz(simple_param(s, 0));
        const float depth = simple_clamp(simple_param(s, 1) / 127.0f +
                                         fx_mod * 0.5f, 0.0f, 1.0f);
        const float base = 150.0f * std::pow(40.0f, simple_param(s, 2) / 127.0f);
        const float res = simple_clamp(simple_param(s, 3) / 127.0f, 0.0f, 0.98f);
        const float wet = simple_clamp(simple_param(s, 8) / 127.0f, 0.0f, 1.0f);
        const float delta = 2.0f * kSimplePi * freq / rate;
        for (int f = 0; f < frames; ++f) {
            const float in_l = buf[2 * f];
            const float in_r = buf[2 * f + 1];
            const float lfo = 0.5f + 0.5f * std::sin(s.lfo_phase);
            const float fc = simple_clamp(base * (0.35f + depth * (1.0f + lfo)),
                                          30.0f, 9000.0f);
            const float fcoef = 2.0f * std::sin(kSimplePi * fc / rate);
            s.svf_lp_l += fcoef * s.svf_bp_l;
            s.svf_bp_l += fcoef * (in_l - s.svf_lp_l - res * s.svf_bp_l);
            s.svf_lp_r += fcoef * s.svf_bp_r;
            s.svf_bp_r += fcoef * (in_r - s.svf_lp_r - res * s.svf_bp_r);
            s.lfo_phase += delta;
            if (s.lfo_phase > 2.0f * kSimplePi) s.lfo_phase -= 2.0f * kSimplePi;
            buf[2 * f] = in_l * (1.0f - wet) + s.svf_bp_l * wet;
            buf[2 * f + 1] = in_r * (1.0f - wet) + s.svf_bp_r * wet;
        }
        return;
    }
}

}  // namespace sxg
