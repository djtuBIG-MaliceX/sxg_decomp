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
