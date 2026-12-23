#include "sxg_effect_kernels.hpp"

#include "sxg_effect_buffer.hpp"

#include <cmath>
#include <cstdint>

namespace sxg {
namespace {

// Force each x87-equivalent operation to round before the next one, matching
// the original driver's 24-bit x87 arithmetic and avoiding FMA contraction.
inline float fmul(float a, float b) {
    volatile float r = a * b;
    return r;
}
inline float fadd(float a, float b) {
    volatile float r = a + b;
    return r;
}
inline float fsub(float a, float b) {
    volatile float r = a - b;
    return r;
}

int32_t x87_fistp_i32(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) {
        return INT32_MIN;
    }
    const double rounded = std::nearbyint(static_cast<double>(value));
    if (rounded < -2147483648.0 || rounded > 2147483647.0) {
        return INT32_MIN;
    }
    return static_cast<int32_t>(rounded);
}

float wave_from_value(float v) {
    const int32_t iv = x87_fistp_i32(v);
    const uint32_t shift = static_cast<uint32_t>(iv) & 31u;
    const float pow_scale = fmul(static_cast<float>(1u << shift),
                                 0.00390625f);
    const float frac = fadd(fsub(v, static_cast<float>(iv)), 1.0f);
    const float term = fmul(pow_scale, frac);
    return fsub(1.0f, term);
}

}  // namespace

namespace {
inline float clamp32767(float x) {
    if (x >= 32767.0f) return 32767.0f;
    if (x <= -32767.0f) return -32767.0f;
    return x;
}
}  // namespace

void render_effect_2442c(float* ring, int frames, Effect2442cState& s) {
    if (frames == 0) return;
    float* data = ring + 6144;
    for (int i = 0; i < frames; ++i, data += 2) {
        const float in_l = data[0];
        const float in_r = data[1];
        const float v6 = fadd(fmul(in_l, s.cbd6c), fmul(in_r, s.cbd70));
        const float out_l = s.cc04c;
        const float out_r = s.cc050;
        s.cc04c = in_l;
        s.cc050 = in_r;
        data[0] = out_l;
        data[1] = out_r;

        const float v10 = fadd(fadd(fmul(s.cbd74, s.cc010), fmul(s.cbd78, v6)),
                               fmul(s.cbd7c, s.cc014));
        const float v14 = fadd(fadd(fmul(s.cbd80, s.cc014), fmul(s.cbd84, v10)),
                               fmul(s.cbd88, s.cc018));
        s.cc010 = v6;
        s.cc014 = v10;
        s.cc018 = v14;

        float x = clamp32767(fmul(v14, s.cbd90));
        float b = fmul(s.cbdfc, x);
        const float y1 = clamp32767(fmul(s.cbdc4, x));
        b = fadd(b, fmul(s.cbe00, y1));
        const float y2 = clamp32767(fmul(s.cbdd4, y1));
        b = fadd(b, fmul(s.cbe04, y2));
        const float y3 = clamp32767(fmul(s.cbde0, y2));
        b = fadd(b, fmul(s.cbe08, y3));
        const float y4 = clamp32767(fmul(s.cbdec, y3));
        b = fadd(b, fmul(s.cbe0c, y4));
        const float y5 = clamp32767(fmul(s.cbdf8, y4));
        b = fadd(b, fmul(s.cbe10, y5));

        const float z = fmul(b, s.cbe3c);
        const float old01c = s.cc01c;
        const float old020 = s.cc020;
        const float old024 = s.cc024;
        const float old028 = s.cc028;
        const float old02c = s.cc02c;
        const float old030 = s.cc030;
        const float w = fadd(fadd(fmul(s.cbe40, old01c), fmul(s.cbe44, z)),
                             fmul(s.cbe48, old020));
        s.cc01c = z;

        float q = fadd(fmul(s.cbe50, old028), fmul(s.cbe54, old024));
        q = fadd(q, fmul(s.cbe58, old020));
        q = fadd(q, fmul(s.cbe5c, w));
        q = fadd(q, fmul(s.cbe4c, old02c));
        s.cc020 = w;
        s.cc024 = old020;
        s.cc02c = old028;

        const float r = fadd(fadd(fmul(s.cbe60, old028), fmul(s.cbe64, q)),
                             fmul(s.cbe68, old030));
        s.cc028 = q;
        s.cc030 = r;

        const float wet_l = fmul(fadd(fmul(s.cbe78, r), fmul(s.cbe6c, in_l)), s.cc058);
        const float wet_r = fmul(fadd(fmul(s.cbe84, r), fmul(s.cbe7c, in_r)), s.cc058);
        s.cc04c = wet_l;
        s.cc050 = wet_r;

        float level = fadd(fmul(s.cc058, s.cbeac), s.cbea8);
        if (level >= 1.0f) level = 1.0f;
        s.cc058 = level;
    }
}

void render_effect_23b30(float* data, int frames, Effect23b30State& s) {
    for (int i = 0; i < frames; ++i, data += 2) {
        const float in_l = data[0];
        const float out_l = s.cc04c;
        const float in_r = data[1];
        const float out_r = s.cc050;
        data[0] = out_l;
        data[1] = out_r;

        float v5 = fadd(fadd(fmul(s.cbd74, s.cc010),
                             fmul(s.cbd6c, s.cc00c)),
                        fmul(s.cbd70, in_l));
        s.cc00c = in_l;
        s.cc014 = fadd(fadd(fmul(s.cbd80, s.cc014),
                            fmul(s.cbd78, s.cc010)),
                       fmul(s.cbd7c, v5));
        s.cc010 = v5;

        float v7 = fadd(fadd(fmul(s.cbd8c, s.cc004),
                             fmul(s.cbd84, s.cc000)),
                        fmul(s.cbd88, in_r));
        s.cc000 = in_r;
        s.cc008 = fadd(fadd(fmul(s.cbd98, s.cc008),
                            fmul(s.cbd90, s.cc004)),
                       fmul(s.cbd94, v7));
        s.cc004 = v7;

        const float v22 = fadd(fadd(fmul(s.cbdac, s.cc02c),
                                    fmul(s.cbda8, s.cc028)),
                               fmul(s.cbda4, s.cc024));
        const float v23 = fadd(fadd(fmul(s.cbdb8, s.cc044),
                                    fmul(s.cbdb4, s.cc040)),
                               fmul(s.cbdb0, s.cc03c));

        float lsum = fadd(fmul(s.cbe48, s.cc038),
                          fmul(s.cbe4c, s.cc040));
        lsum = fadd(lsum, fmul(s.cbe40, s.cc014));
        lsum = fadd(lsum, fmul(s.cbe44, v22));
        s.cc04c = fmul(lsum, s.cc058);

        float rsum = fadd(fmul(s.cbe50, s.cc008),
                          fmul(s.cbe54, v23));
        s.cc050 = fmul(rsum, s.cc058);

        float phase = fadd(s.cbd9c, s.cc048);
        s.cc048 = phase;
        if (phase > 1.0f) {
            phase = fsub(phase, 2.0f);
            s.cc048 = phase;
        }

        float v24 = fabsf(phase);
        v24 = fadd(fmul(v24, s.cbdc4), s.cbdc0);
        const float v12 = wave_from_value(v24);

        const float v13 = fadd(
            fadd(fadd(fmul(s.cbdcc, s.cc008), fmul(s.cbdc8, s.cc014)),
                 fmul(s.cbdd4, v23)),
            fmul(s.cbdd0, v22));
        const float v14 = fsub(fadd(fmul(s.cc01c, v12), s.cc018),
                               fmul(v12, v13));
        s.cc018 = v13;
        const float v25 = fsub(fadd(fmul(s.cc020, v12), s.cc01c),
                               fmul(v14, v12));
        s.cc01c = v14;
        const float v15 = fsub(fadd(fmul(s.cc024, v12), s.cc020),
                               fmul(v12, v25));
        s.cc020 = v25;
        const float v26 = fsub(fadd(fmul(s.cc028, v12), s.cc024),
                               fmul(v15, v12));
        s.cc024 = v15;
        s.cc02c = fsub(fadd(fmul(s.cc02c, v12), s.cc028),
                       fmul(v12, v26));
        s.cc028 = v26;

        float v16 = fsub(s.cc048, s.cbe28);
        v16 = fabsf(v16);
        if (v16 > 1.0f) {
            v16 = fsub(2.0f, v16);
        }
        const float v27 = fadd(fmul(s.cbe30, v16), s.cbe2c);
        const float v17 = wave_from_value(v27);

        const float v18 = fadd(fadd(fmul(s.cbe34, s.cc008),
                                    fmul(s.cbe3c, v23)),
                               fmul(s.cbe38, v22));
        const float v19 = fsub(fadd(fmul(s.cc034, v17), s.cc030),
                               fmul(v17, v18));
        s.cc030 = v18;
        const float v28 = fsub(fadd(fmul(s.cc038, v17), s.cc034),
                               fmul(v19, v17));
        s.cc034 = v19;
        const float v20 = fsub(fadd(fmul(s.cc03c, v17), s.cc038),
                               fmul(v17, v28));
        s.cc038 = v28;
        const float v29 = fsub(fadd(fmul(s.cc040, v17), s.cc03c),
                               fmul(v20, v17));
        s.cc03c = v20;
        s.cc044 = fsub(fadd(fmul(s.cc044, v17), s.cc040),
                       fmul(v17, v29));
        s.cc040 = v29;

        const float v21 = fadd(fmul(s.cbeac, s.cc058), s.cbea8);
        s.cc058 = (v21 <= 1.0f) ? v21 : 1.0f;
    }
}

void render_effect_23a94(int16_t* buffer, float* chunk, int frames,
                         Effect23b30State& state) {
    if (frames <= 0) {
        return;
    }
    effect_i16_to_f32(buffer, chunk, frames);
    render_effect_23b30(chunk, frames, state);
    effect_f32_to_i16(chunk, buffer, frames);
}

void render_effect_23afc(int16_t* buffer, float* chunk, int frames,
                         Variation24de3State& state) {
    if (frames <= 0) {
        return;
    }
    effect_i16_to_f32(buffer, chunk, frames);
    render_variation_24de3_data(chunk, frames, state);
    effect_f32_to_i16(chunk, buffer, frames);
}

void render_effect_23fa6(float* data, int frames, Effect23fa6State& s) {
    if (frames == 0 || s.delay == nullptr) {
        return;
    }
    float* delay = s.delay;
    uint32_t index = s.index & 0x7FFFu;
    for (int i = 0; i < frames; ++i, data += 2) {
        const float in_l = data[0];
        const float in_r = data[1];
        const float v6 = fadd(fmul(in_l, s.cbd6c), fmul(in_r, s.cbd70));
        const float out_l = s.cc04c;
        const float out_r = s.cc050;
        s.cc04c = in_l;
        s.cc050 = in_r;
        data[0] = out_l;
        data[1] = out_r;

        const float v9 = fmul(s.cbd74, s.cc010);
        s.cc010 = v6;
        const float v10 = fadd(fadd(v9, fmul(s.cbd78, v6)),
                               fmul(s.cbd7c, s.cc014));
        const float v11 = fmul(s.cbd80, s.cc014);
        s.cc014 = v10;
        s.cc018 = fadd(fadd(fmul(s.cbd84, v10), v11),
                       fmul(s.cbd88, s.cc018));

        const uint32_t v12 = (index + static_cast<uint32_t>(s.cbf5c)) & 0x7FFFu;
        const float v13 = fadd(fmul(s.cc034, s.cbde8),
                               fmul(delay[v12], s.cbde4));
        delay[(index + static_cast<uint32_t>(s.cbf70)) & 0x7FFFu] =
            fadd(fmul(s.cc034, s.cbddc), fmul(delay[v12], s.cbdd8));
        const uint32_t v14 = (index + static_cast<uint32_t>(s.cbf64)) & 0x7FFFu;
        const float v15 = fadd(fmul(s.cc038, s.cbe18),
                               fmul(delay[v14], s.cbe14));
        delay[(index + static_cast<uint32_t>(s.cbf88)) & 0x7FFFu] =
            fadd(fmul(s.cc038, s.cbdf4), fmul(delay[v14], s.cbdf0));
        s.cc050 = fmul(fadd(fmul(v15, s.cbe80),
                            fmul(s.cbe7c, s.cc050)), s.cc058);
        s.cc04c = fmul(fadd(fmul(v13, s.cbe74),
                            fmul(s.cbe6c, s.cc04c)), s.cc058);

        const uint32_t v16 = (index + static_cast<uint32_t>(s.cbf48)) & 0x7FFFu;
        const uint32_t v17 = (index + static_cast<uint32_t>(s.cbf58)) & 0x7FFFu;
        const float v18 = fadd(fmul(s.cbda8, s.cc018),
                               fmul(s.cbda4, delay[v16]));
        const float v19 = fadd(fmul(s.cbdb4, s.cc018),
                               fmul(s.cbdb0, delay[v16]));
        const float v20 = fadd(fmul(s.cbdcc, v19),
                               fmul(s.cbdc8, delay[v17]));
        const uint32_t v21 = (index + static_cast<uint32_t>(s.cbf60)) & 0x7FFFu;
        delay[(index + static_cast<uint32_t>(s.cbf68)) & 0x7FFFu] =
            fadd(fmul(v19, s.cbdc0), fmul(s.cbdbc, delay[v17]));
        delay[v21] = v18;

        const uint32_t tap4c = (index + static_cast<uint32_t>(s.cbf4c)) & 0x7FFFu;
        const float v22 = delay[tap4c];
        const float v23 = fmul(s.cbd94, s.cc004);
        s.cc004 = v22;
        const float v24 = fadd(fmul(s.cbd9c, s.cc008),
                               fadd(v23, fmul(s.cbd98, v22)));
        s.cc008 = v24;
        delay[(index + static_cast<uint32_t>(s.cbf6c)) & 0x7FFFu] =
            fadd(v20, fmul(s.cbdd0, v24));

        const uint32_t i80 = (index + static_cast<uint32_t>(s.cbf80)) & 0x7FFFu;
        const uint32_t i7c = (index + static_cast<uint32_t>(s.cbf7c)) & 0x7FFFu;
        const uint32_t i78 = (index + static_cast<uint32_t>(s.cbf78)) & 0x7FFFu;
        const uint32_t i74 = (index + static_cast<uint32_t>(s.cbf74)) & 0x7FFFu;
        const uint32_t i54 = (index + static_cast<uint32_t>(s.cbf54)) & 0x7FFFu;
        const uint32_t i50 = (index + static_cast<uint32_t>(s.cbf50)) & 0x7FFFu;
        const float b4 = fadd(fmul(delay[i78], s.cbe2c),
                              fmul(delay[i74], s.cbe28));
        const float b1 = fadd(fmul(delay[i80], s.cbe34),
                              fadd(fmul(delay[i7c], s.cbe30), b4));
        const float b7 = fadd(fmul(delay[i50], s.cbe20),
                              fmul(delay[tap4c], s.cbe1c));
        const float v25 = fadd(b1, fadd(fmul(delay[i54], s.cbe24), b7));

        const uint32_t ia4 = (index + static_cast<uint32_t>(s.cbfa4)) & 0x7FFFu;
        const uint32_t ia0 = (index + static_cast<uint32_t>(s.cbfa0)) & 0x7FFFu;
        const uint32_t i9c = (index + static_cast<uint32_t>(s.cbf9c)) & 0x7FFFu;
        const uint32_t i98 = (index + static_cast<uint32_t>(s.cbf98)) & 0x7FFFu;
        const uint32_t i94 = (index + static_cast<uint32_t>(s.cbf94)) & 0x7FFFu;
        const uint32_t i90 = (index + static_cast<uint32_t>(s.cbf90)) & 0x7FFFu;
        const uint32_t i8c = (index + static_cast<uint32_t>(s.cbf8c)) & 0x7FFFu;
        const float a4 = fadd(fmul(delay[i9c], s.cbe98),
                              fmul(delay[i98], s.cbe94));
        const float a1 = fadd(fmul(delay[ia4], s.cbea0),
                              fadd(fmul(delay[ia0], s.cbe9c), a4));
        const float a7 = fadd(fmul(delay[i90], s.cbe8c),
                              fmul(delay[i8c], s.cbe88));
        const float v26 = fadd(a1, fadd(fmul(delay[i94], s.cbe90), a7));

        const uint32_t ib0 = (index + static_cast<uint32_t>(s.cbfb0)) & 0x7FFFu;
        delay[(index + static_cast<uint32_t>(s.cbfac)) & 0x7FFFu] = v25;
        delay[ib0] = v26;
        const float v28 = fmul(
            delay[(index + static_cast<uint32_t>(s.cbf84)) & 0x7FFFu],
            s.cbe38);
        s.cc034 = fadd(v26, fmul(
            delay[(index + static_cast<uint32_t>(s.cbfa8)) & 0x7FFFu],
            s.cbea4));
        s.cc038 = fadd(v25, v28);

        const float v29 = fadd(fmul(s.cc058, s.cbeac), s.cbea8);
        s.cc058 = (v29 <= 1.0f) ? v29 : 1.0f;
        index = (index - 1u) & 0x7FFFu;
    }
    s.index = static_cast<uint16_t>(index);
}

void render_effect_23ac8(int16_t* buffer, float* chunk, int frames,
                         Effect23fa6State& state) {
    if (frames <= 0) {
        return;
    }
    effect_i16_to_f32(buffer, chunk, frames);
    render_effect_23fa6(chunk, frames, state);
    effect_f32_to_i16(chunk, buffer, frames);
}

namespace {
int32_t x87_trunc_i32(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) {
        return INT32_MIN;
    }
    return static_cast<int32_t>(std::trunc(static_cast<double>(value)));
}
}  // namespace

void render_effect_21e4c(float* ring, int frames, Effect21e4cState& s) {
    if (frames == 0 || s.delay == nullptr) {
        return;
    }
    float* data = ring + 4096;
    float* delay = s.delay;
    uint32_t index = s.index & 0x1FFFu;
    int32_t v18 = 0;
    int32_t v22 = 0;
    float w1 = 0.0f;
    float frac1 = 0.0f;
    float w2 = 0.0f;
    float frac2 = 0.0f;
    for (int i = 0; i < frames; ++i, data += 2) {
        const float in_l = data[0];
        const float in_r = data[1];
        const float out_l = s.cbfec;
        const float out_r = s.cbff0;
        data[0] = out_l;
        data[1] = out_r;

        const float old_fe0 = s.cbfe0;
        const float old_fe4 = s.cbfe4;
        const float old_fe8 = s.cbfe8;
        const float old_ff4 = s.cbff4;
        const float old_ff8 = s.cbff8;
        const float old_ffc = s.cbffc;

        const float v1 = fadd(fmul(s.cbce4, old_fe4),
                              fadd(fmul(s.cbce0, in_l),
                                   fmul(s.cbcdc, old_fe0)));
        const float v2 = fadd(fmul(s.cbcf0, old_fe8),
                              fadd(fmul(s.cbcec, v1),
                                   fmul(s.cbce8, old_fe4)));
        const float v3 = fadd(fmul(s.cbcb0, old_ff8),
                              fadd(fmul(s.cbcac, in_r),
                                   fmul(s.cbca8, old_ff4)));
        const float v4 = fadd(fmul(s.cbcbc, old_ffc),
                              fadd(fmul(s.cbcb8, v3),
                                   fmul(s.cbcb4, old_ff8)));
        s.cbfe0 = in_l;
        s.cbfe4 = v1;
        s.cbfe8 = v2;
        s.cbff4 = in_r;
        s.cbff8 = v3;
        s.cbffc = v4;

        if (((frames - i) & 3) == 0) {
            float phase = fadd(s.cbfdc, s.cbbdc);
            if (phase >= 1.0f) {
                phase = fsub(phase, 2.0f);
            }
            s.cbfdc = phase;

            const float x1 = fmul(std::fabs(phase), s.cbc20);
            v18 = x87_trunc_i32(x1);
            frac1 = fsub(x1, static_cast<float>(v18));
            w1 = fsub(1.0f, frac1);

            float x2 = std::fabs(fsub(phase, s.cbc4c));
            if (x2 >= 1.0f) {
                x2 = fsub(2.0f, x2);
            }
            x2 = fmul(x2, s.cbc58);
            v22 = x87_trunc_i32(x2);
            frac2 = fsub(x2, static_cast<float>(v22));
            w2 = fsub(1.0f, frac2);
        }

        const uint32_t ia = (index + static_cast<uint32_t>(v18) +
                             static_cast<uint32_t>(s.cbedc)) & 0x1FFFu;
        const uint32_t ib = (index + static_cast<uint32_t>(v18) +
                             static_cast<uint32_t>(s.cbee0)) & 0x1FFFu;
        const float sum1 = fadd(fmul(delay[ia], w1), fmul(delay[ib], frac1));
        const float l1 = fmul(sum1, s.cbcf4);
        const float l2 = fmul(sum1, s.cbd38);

        const uint32_t ic = (index + static_cast<uint32_t>(v22) +
                             static_cast<uint32_t>(s.cbef0)) & 0x1FFFu;
        const uint32_t id = (index + static_cast<uint32_t>(v22) +
                             static_cast<uint32_t>(s.cbef4)) & 0x1FFFu;
        const float sum2 = fadd(fmul(delay[ic], w2), fmul(delay[id], frac2));
        const float x = fadd(fmul(sum2, s.cbcc0), v4);
        const float y = fadd(fadd(l1, v2), fmul(v4, s.cbcf8));

        delay[(index + static_cast<uint32_t>(s.cbf24)) & 0x1FFFu] = y;
        delay[(index + static_cast<uint32_t>(s.cbf10)) & 0x1FFFu] = x;
        s.cbfec = fmul(l2, s.cc068);
        s.cbff0 = fmul(fmul(sum2, s.cbd5c), s.cc068);

        const float level = fadd(fmul(s.cc068, s.cbd18), s.cbd14);
        s.cc068 = (level < 1.0f) ? level : 1.0f;
        index = (index - 1u) & 0x1FFFu;
    }
    s.index = static_cast<uint16_t>(index);
}

void render_effect_21af4(float* ring, int frames, Effect21af4State& s) {
    if (frames == 0 || s.delay == nullptr) {
        return;
    }
    float* data = ring + 4096;
    float* delay = s.delay;
    uint32_t index = s.index & 0x1FFFu;
    int32_t v25 = 0;
    int32_t v29 = 0;
    int32_t v30 = 0;
    float w1 = 0.0f, frac1 = 0.0f;
    float w2 = 0.0f, frac2 = 0.0f;
    float w3 = 0.0f, frac3 = 0.0f;
    for (int i = 0; i < frames; ++i, data += 2) {
        const float in_l = data[0];
        const float in_r = data[1];
        const float out_l = s.cbfec;
        const float out_r = s.cbff0;
        data[0] = out_l;
        data[1] = out_r;

        const float old_fe0 = s.cbfe0;
        const float old_fe4 = s.cbfe4;
        const float old_fe8 = s.cbfe8;
        const float old_ff4 = s.cbff4;
        const float old_ff8 = s.cbff8;
        const float old_ffc = s.cbffc;

        const float v1 = fadd(fmul(s.cbce4, old_fe4),
                              fadd(fmul(s.cbce0, in_l),
                                   fmul(s.cbcdc, old_fe0)));
        const float v2 = fadd(fmul(s.cbcf0, old_fe8),
                              fadd(fmul(s.cbcec, v1),
                                   fmul(s.cbce8, old_fe4)));
        const float v3 = fadd(fmul(s.cbcb0, old_ff8),
                              fadd(fmul(s.cbcac, in_r),
                                   fmul(s.cbca8, old_ff4)));
        const float v4 = fadd(fmul(s.cbcbc, old_ffc),
                              fadd(fmul(s.cbcb8, v3),
                                   fmul(s.cbcb4, old_ff8)));
        s.cbfe0 = in_l;
        s.cbfe4 = v1;
        s.cbfe8 = v2;
        s.cbff4 = in_r;
        s.cbff8 = v3;
        s.cbffc = v4;

        if (((frames - i) & 3) == 0) {
            float phase = fadd(s.cbfdc, s.cbbdc);
            if (phase >= 1.0f) {
                phase = fsub(phase, 2.0f);
            }
            s.cbfdc = phase;

            const float x1 = fmul(std::fabs(phase), s.cbc20);
            v25 = x87_trunc_i32(x1);
            frac1 = fsub(x1, static_cast<float>(v25));
            w1 = fsub(1.0f, frac1);

            float x2 = std::fabs(fsub(phase, s.cbc4c));
            if (x2 >= 1.0f) {
                x2 = fsub(2.0f, x2);
            }
            x2 = fmul(x2, s.cbc58);
            v29 = x87_trunc_i32(x2);
            frac2 = fsub(x2, static_cast<float>(v29));
            w2 = fsub(1.0f, frac2);

            float x3 = std::fabs(fsub(phase, s.cbc88));
            if (x3 >= 1.0f) {
                x3 = fsub(2.0f, x3);
            }
            x3 = fmul(x3, s.cbc94);
            v30 = x87_trunc_i32(x3);
            frac3 = fsub(x3, static_cast<float>(v30));
            w3 = fsub(1.0f, frac3);
        }

        const uint32_t ia = (index + static_cast<uint32_t>(v25) +
                             static_cast<uint32_t>(s.cbedc)) & 0x1FFFu;
        const uint32_t ib = (index + static_cast<uint32_t>(v25) +
                             static_cast<uint32_t>(s.cbee0)) & 0x1FFFu;
        const float sum1 = fadd(fmul(delay[ia], w1), fmul(delay[ib], frac1));
        const float l1 = fmul(sum1, s.cbcf4);
        const float l2 = fmul(sum1, s.cbd38);

        const uint32_t ic = (index + static_cast<uint32_t>(v29) +
                             static_cast<uint32_t>(s.cbef0)) & 0x1FFFu;
        const uint32_t id = (index + static_cast<uint32_t>(v29) +
                             static_cast<uint32_t>(s.cbef4)) & 0x1FFFu;
        const float sum2 = fadd(fmul(delay[ic], w2), fmul(delay[id], frac2));
        const float x = fadd(fmul(sum2, s.cbcc0), v4);
        const float y = fadd(fadd(l1, v2), fmul(v4, s.cbcf8));
        delay[(index + static_cast<uint32_t>(s.cbf24)) & 0x1FFFu] = y;
        delay[(index + static_cast<uint32_t>(s.cbf10)) & 0x1FFFu] = x;
        const float z2 = fmul(sum2, s.cbd5c);

        const uint32_t ie = (index + static_cast<uint32_t>(v30) +
                             static_cast<uint32_t>(s.cbf04)) & 0x1FFFu;
        const uint32_t if_ = (index + static_cast<uint32_t>(v30) +
                              static_cast<uint32_t>(s.cbf08)) & 0x1FFFu;
        const float sum3 = fadd(fmul(delay[ie], w3), fmul(delay[if_], frac3));
        const uint32_t ig = (index + static_cast<uint32_t>(v30) +
                             static_cast<uint32_t>(s.cbf1c)) & 0x1FFFu;
        const uint32_t ih = (index + static_cast<uint32_t>(v30) +
                             static_cast<uint32_t>(s.cbf20)) & 0x1FFFu;
        const float sum4 = fadd(fmul(delay[ig], w3), fmul(delay[ih], frac3));

        const float out_ec = l2;
        const float out_f0 = fadd(z2, fmul(sum4, s.cbd60));
        s.cbfec = fmul(out_ec, s.cc068);
        s.cbff0 = fmul(out_f0, s.cc068);

        const float level = fadd(fmul(s.cc068, s.cbd18), s.cbd14);
        s.cc068 = (level < 1.0f) ? level : 1.0f;
        index = (index - 1u) & 0x1FFFu;
    }
    s.index = static_cast<uint16_t>(index);
}

void render_effect_2367c(float* ring, int frames, Effect2367cState& s) {
    if (frames == 0 || s.delay == nullptr) {
        return;
    }
    float* data = ring + 6144;
    float* delay = s.delay;
    uint32_t index = s.index & 0x7FFFu;
    int32_t v18 = 0;
    int32_t v22 = 0;
    float w1 = 0.0f, frac1 = 0.0f;
    float w2 = 0.0f, frac2 = 0.0f;
    for (int i = 0; i < frames; ++i, data += 2) {
        const float in_l = data[0];
        const float in_r = data[1];
        data[0] = s.cc04c;
        data[1] = s.cc050;

        const float old_00c = s.cc00c;
        const float old_010 = s.cc010;
        const float old_014 = s.cc014;
        const float old_000 = s.cc000;
        const float old_004 = s.cc004;
        const float old_008 = s.cc008;
        const float v10 = fadd(fmul(s.cbdb8, old_010),
                               fadd(fmul(s.cbdb4, in_l),
                                    fmul(s.cbdb0, old_00c)));
        const float v12 = fadd(fmul(s.cbe5c, old_014),
                               fadd(fmul(s.cbe58, v10),
                                    fmul(s.cbe54, old_010)));
        const float v14 = fadd(fmul(s.cbe20, old_004),
                               fadd(fmul(s.cbe1c, in_r),
                                    fmul(s.cbe18, old_000)));
        const float v16 = fadd(fmul(s.cbe2c, old_008),
                               fadd(fmul(s.cbe28, v14),
                                    fmul(s.cbe24, old_004)));
        s.cc00c = in_l;
        s.cc010 = v10;
        s.cc014 = v12;
        s.cc000 = in_r;
        s.cc004 = v14;
        s.cc008 = v16;

        if (((frames - i) & 3) == 0) {
            float phase = fadd(s.cc048, s.cbd94);
            if (phase >= 1.0f) {
                phase = fsub(phase, 2.0f);
            }
            s.cc048 = phase;

            const float x1 = fmul(std::fabs(phase), s.cbd8c);
            v18 = x87_trunc_i32(x1);
            frac1 = fsub(x1, static_cast<float>(v18));
            w1 = fsub(1.0f, frac1);

            float x2 = std::fabs(fsub(phase, s.cbd9c));
            if (x2 >= 1.0f) {
                x2 = fsub(2.0f, x2);
            }
            x2 = fmul(x2, s.cbdcc);
            v22 = x87_trunc_i32(x2);
            frac2 = fsub(x2, static_cast<float>(v22));
            w2 = fsub(1.0f, frac2);
        }

        const uint32_t ia = (index + static_cast<uint32_t>(v18) +
                             static_cast<uint32_t>(s.cbf58)) & 0x7FFFu;
        const uint32_t ib = (index + static_cast<uint32_t>(v18) +
                             static_cast<uint32_t>(s.cbf5c)) & 0x7FFFu;
        const float sum1 = fadd(fmul(delay[ia], w1), fmul(delay[ib], frac1));
        const float l_a = fmul(sum1, s.cbe64);
        const float l_b = fadd(fmul(sum1, s.cbe88),
                               fmul(s.cc014, s.cbe80));

        const uint32_t ic = (index + static_cast<uint32_t>(v22) +
                             static_cast<uint32_t>(s.cbf6c)) & 0x7FFFu;
        const uint32_t id = (index + static_cast<uint32_t>(v22) +
                             static_cast<uint32_t>(s.cbf70)) & 0x7FFFu;
        const float sum2 = fadd(fmul(delay[ic], w2), fmul(delay[id], frac2));
        const float m = fadd(fmul(sum2, s.cbe9c),
                             fmul(s.cc008, s.cbe98));
        const float x = fadd(fmul(sum2, s.cbe74), s.cc008);
        const float y = fadd(fadd(l_a, s.cc014),
                             fmul(s.cc008, s.cbe60));

        delay[(index + static_cast<uint32_t>(s.cbfa0)) & 0x7FFFu] = y;
        delay[(index + static_cast<uint32_t>(s.cbfa4)) & 0x7FFFu] = x;
        s.cc04c = fmul(l_b, s.cc058);
        s.cc050 = fmul(m, s.cc058);

        const float level = fadd(fmul(s.cc058, s.cbeac), s.cbea8);
        s.cc058 = (level < 1.0f) ? level : 1.0f;
        index = (index - 1u) & 0x7FFFu;
    }
    s.index = static_cast<uint16_t>(index);
}

void render_effect_23308(float* ring, int frames, Effect23308State& s) {
    if (frames == 0 || s.delay == nullptr) {
        return;
    }
    float* data = ring + 6144;
    float* delay = s.delay;
    uint32_t index = s.index & 0x7FFFu;
    int32_t v25 = 0, v29 = 0, v30 = 0;
    float w1 = 0.0f, frac1 = 0.0f;
    float w2 = 0.0f, frac2 = 0.0f;
    float w3 = 0.0f, frac3 = 0.0f;
    for (int i = 0; i < frames; ++i, data += 2) {
        const float in_l = data[0];
        const float in_r = data[1];
        data[0] = s.cc04c;
        data[1] = s.cc050;

        const float old_00c = s.cc00c;
        const float old_010 = s.cc010;
        const float old_014 = s.cc014;
        const float old_000 = s.cc000;
        const float old_004 = s.cc004;
        const float old_008 = s.cc008;
        const float v10 = fadd(fmul(s.cbdb8, old_010),
                               fadd(fmul(s.cbdb4, in_l),
                                    fmul(s.cbdb0, old_00c)));
        const float v12 = fadd(fmul(s.cbe5c, old_014),
                               fadd(fmul(s.cbe58, v10),
                                    fmul(s.cbe54, old_010)));
        const float v14 = fadd(fmul(s.cbe20, old_004),
                               fadd(fmul(s.cbe1c, in_r),
                                    fmul(s.cbe18, old_000)));
        const float v16 = fadd(fmul(s.cbe2c, old_008),
                               fadd(fmul(s.cbe28, v14),
                                    fmul(s.cbe24, old_004)));
        s.cc00c = in_l;
        s.cc010 = v10;
        s.cc014 = v12;
        s.cc000 = in_r;
        s.cc004 = v14;
        s.cc008 = v16;

        if (((frames - i) & 3) == 0) {
            float phase = fadd(s.cc048, s.cbd94);
            if (phase >= 1.0f) {
                phase = fsub(phase, 2.0f);
            }
            s.cc048 = phase;

            const float x1 = fmul(std::fabs(phase), s.cbd8c);
            v25 = x87_trunc_i32(x1);
            frac1 = fsub(x1, static_cast<float>(v25));
            w1 = fsub(1.0f, frac1);

            float x2 = std::fabs(fsub(phase, s.cbd9c));
            if (x2 >= 1.0f) {
                x2 = fsub(2.0f, x2);
            }
            x2 = fmul(x2, s.cbdcc);
            v29 = x87_trunc_i32(x2);
            frac2 = fsub(x2, static_cast<float>(v29));
            w2 = fsub(1.0f, frac2);

            float x3 = std::fabs(fsub(phase, s.cbdd8));
            if (x3 >= 1.0f) {
                x3 = fsub(2.0f, x3);
            }
            x3 = fmul(x3, s.cbe0c);
            v30 = x87_trunc_i32(x3);
            frac3 = fsub(x3, static_cast<float>(v30));
            w3 = fsub(1.0f, frac3);
        }

        const uint32_t ia = (index + static_cast<uint32_t>(v25) +
                             static_cast<uint32_t>(s.cbf58)) & 0x7FFFu;
        const uint32_t ib = (index + static_cast<uint32_t>(v25) +
                             static_cast<uint32_t>(s.cbf5c)) & 0x7FFFu;
        const float sum1 = fadd(fmul(delay[ia], w1), fmul(delay[ib], frac1));
        const float l_a = fmul(sum1, s.cbe64);
        const float l_b = fadd(fmul(sum1, s.cbe88),
                               fmul(s.cc014, s.cbe80));

        const uint32_t ic = (index + static_cast<uint32_t>(v29) +
                             static_cast<uint32_t>(s.cbf6c)) & 0x7FFFu;
        const uint32_t id = (index + static_cast<uint32_t>(v29) +
                             static_cast<uint32_t>(s.cbf70)) & 0x7FFFu;
        const float sum2 = fadd(fmul(delay[ic], w2), fmul(delay[id], frac2));
        const float m = fadd(fmul(sum2, s.cbe9c),
                             fmul(s.cc008, s.cbe98));
        const float x = fadd(fmul(sum2, s.cbe74), s.cc008);
        const float y = fadd(fadd(l_a, s.cc014),
                             fmul(s.cc008, s.cbe60));
        delay[(index + static_cast<uint32_t>(s.cbfa0)) & 0x7FFFu] = y;
        delay[(index + static_cast<uint32_t>(s.cbfa4)) & 0x7FFFu] = x;

        const uint32_t ie = (index + static_cast<uint32_t>(v30) +
                             static_cast<uint32_t>(s.cbf84)) & 0x7FFFu;
        const uint32_t if_ = (index + static_cast<uint32_t>(v30) +
                              static_cast<uint32_t>(s.cbf88)) & 0x7FFFu;
        const float sum3 = fadd(fmul(delay[ie], w3), fmul(delay[if_], frac3));
        const uint32_t ig = (index + static_cast<uint32_t>(v30) +
                             static_cast<uint32_t>(s.cbf98)) & 0x7FFFu;
        const uint32_t ih = (index + static_cast<uint32_t>(v30) +
                             static_cast<uint32_t>(s.cbf9c)) & 0x7FFFu;
        const float sum4 = fadd(fmul(delay[ig], w3), fmul(delay[ih], frac3));

        s.cc04c = fmul(l_b, s.cc058);
        s.cc050 = fmul(fadd(m, fmul(sum4, s.cbea4)), s.cc058);
        (void)sum3;

        const float level = fadd(fmul(s.cc058, s.cbeac), s.cbea8);
        s.cc058 = (level < 1.0f) ? level : 1.0f;
        index = (index - 1u) & 0x7FFFu;
    }
    s.index = static_cast<uint16_t>(index);
}

void render_effect_22994(float* ring, int frames, Effect22994State& s) {
    if (frames == 0 || s.delay == nullptr) {
        return;
    }
    float* data = ring + 6144;
    float* delay = s.delay;
    uint32_t index = s.index & 0x7FFFu;
    int32_t v74 = 0, v81 = 0, v82 = 0, v83 = 0;
    float v85 = 1.0f, v79 = 1.0f, v76 = 1.0f;
    float v78 = 0.0f, v77 = 0.0f, v84 = 0.0f, v73 = 0.0f;
    float v72 = 0.0f, v71 = 0.0f, v80 = 0.0f, v75 = 0.0f;
    for (int i = 0; i < frames; ++i, data += 2) {
        const float in_l = data[0];
        const float in_r = data[1];
        data[0] = s.cc04c;
        data[1] = s.cc050;

        const float old_00c = s.cc00c;
        const float old_010 = s.cc010;
        const float old_014 = s.cc014;
        const float old_000 = s.cc000;
        const float old_004 = s.cc004;
        const float old_008 = s.cc008;
        const float v10 = fadd(fmul(s.cbdb8, old_010),
                               fadd(fmul(s.cbdb4, in_l),
                                    fmul(s.cbdb0, old_00c)));
        const float v12 = fadd(fmul(s.cbe5c, old_014),
                               fadd(fmul(s.cbe58, v10),
                                    fmul(s.cbe54, old_010)));
        const float v14 = fadd(fmul(s.cbe20, old_004),
                               fadd(fmul(s.cbe1c, in_r),
                                    fmul(s.cbe18, old_000)));
        const float v16 = fadd(fmul(s.cbe2c, old_008),
                               fadd(fmul(s.cbe28, v14),
                                    fmul(s.cbe24, old_004)));
        s.cc00c = in_l;
        s.cc010 = v10;
        s.cc014 = v12;
        s.cc000 = in_r;
        s.cc004 = v14;
        s.cc008 = v16;

        if (((frames - i) & 3) == 0) {
            float phase1 = fadd(s.cc048, s.cbd94);
            float phase2 = fadd(s.cc054, s.cbeb4);
            if (phase2 >= 1.0f) {
                phase2 = fsub(phase2, 2.0f);
            }
            s.cc054 = phase2;
            if (phase1 >= 1.0f) {
                phase1 = fsub(phase1, 2.0f);
            }
            s.cc048 = phase1;

            float x1 = std::fabs(fsub(phase1, s.cbd70));
            if (x1 >= 1.0f) {
                x1 = fsub(2.0f, x1);
            }
            const float v31 = fadd(fmul(fsub(x1, s.cbd74), s.cbd80),
                                   fmul(s.cc01c, s.cbd7c));
            s.cc01c = v31;
            const float v32 = fmul(fsub(v31, s.cbd84), 4.0f);
            v85 = fadd(fmul(s.cbdc4, v32), 1.0f);
            const float v33 = fmul(v32, s.cbd8c);
            v74 = x87_trunc_i32(v33);
            const float v34 = fsub(v33, static_cast<float>(v74));
            v78 = fsub(1.0f, v34);
            v77 = v34;

            float x2 = std::fabs(fsub(phase1, s.cbd9c));
            if (x2 >= 1.0f) {
                x2 = fsub(2.0f, x2);
            }
            const float v40 = fadd(fmul(fsub(x2, s.cbda0), s.cbda8),
                                   fmul(s.cc028, s.cbda4));
            s.cc028 = v40;
            const float v41 = fmul(fsub(v40, s.cbdac), 4.0f);
            v79 = fadd(fmul(s.cbe08, v41), 1.0f);
            const float v42 = fmul(v41, s.cbdcc);
            v81 = x87_trunc_i32(v42);
            const float v43 = fsub(v42, static_cast<float>(v81));
            v84 = fsub(1.0f, v43);
            v73 = v43;

            float x3 = std::fabs(fsub(phase1, s.cbdd8));
            if (x3 >= 1.0f) {
                x3 = fsub(2.0f, x3);
            }
            const float v49 = fadd(fmul(fsub(x3, s.cbddc), s.cbde4),
                                   fmul(s.cc034, s.cbde0));
            s.cc034 = v49;
            const float v50 = fmul(fsub(v49, s.cbde8), 4.0f);
            v76 = fadd(fmul(s.cbe48, v50), 1.0f);
            const float v51 = fmul(v50, s.cbe0c);
            v82 = x87_trunc_i32(v51);
            const float v60 = fsub(v51, static_cast<float>(v82));
            v72 = fsub(1.0f, v60);
            v71 = v60;

            float x4 = std::fabs(fsub(phase2, s.cbdec));
            if (x4 >= 1.0f) {
                x4 = fsub(2.0f, x4);
            }
            const float v57 = fadd(fmul(fsub(x4, s.cbdf0), s.cbdf8),
                                   fmul(s.cc03c, s.cbdf4));
            s.cc03c = v57;
            const float v58 = fmul(fmul(fsub(v57, s.cbdfc), 4.0f), s.cbe4c);
            v83 = x87_trunc_i32(v58);
            const float v59 = fsub(v58, static_cast<float>(v83));
            v80 = v59;
            v75 = fsub(1.0f, v59);
        }

        const uint32_t i74a = (index + static_cast<uint32_t>(v74) +
                               static_cast<uint32_t>(s.cbf58)) & 0x7FFFu;
        const uint32_t i74b = (index + static_cast<uint32_t>(v74) +
                               static_cast<uint32_t>(s.cbf5c)) & 0x7FFFu;
        const float sum1 = fadd(fmul(delay[i74a], v78),
                                fmul(delay[i74b], v77));
        const float t1 = fmul(fmul(sum1, v85), s.cbe88);

        const uint32_t i81a = (index + static_cast<uint32_t>(v81) +
                               static_cast<uint32_t>(s.cbf6c)) & 0x7FFFu;
        const uint32_t i81b = (index + static_cast<uint32_t>(v81) +
                               static_cast<uint32_t>(s.cbf70)) & 0x7FFFu;
        const float sum2 = fadd(fmul(delay[i81a], v84),
                                fmul(delay[i81b], v73));
        const float t2 = fmul(fmul(sum2, v79), s.cbe9c);

        const uint32_t i82a = (index + static_cast<uint32_t>(v82) +
                               static_cast<uint32_t>(s.cbf84)) & 0x7FFFu;
        const uint32_t i82b = (index + static_cast<uint32_t>(v82) +
                               static_cast<uint32_t>(s.cbf88)) & 0x7FFFu;
        const float sum3 = fadd(fmul(delay[i82a], v72),
                                fmul(delay[i82b], v71));
        const float v61 = fmul(sum3, v76);

        const uint32_t i83a = (index + static_cast<uint32_t>(v83) +
                               static_cast<uint32_t>(s.cbf98)) & 0x7FFFu;
        const uint32_t i83b = (index + static_cast<uint32_t>(v83) +
                               static_cast<uint32_t>(s.cbf9c)) & 0x7FFFu;
        const float v62 = fadd(fmul(delay[i83a], v75),
                               fmul(delay[i83b], v80));

        const float v63 = fadd(fadd(fadd(t1, fmul(v62, s.cbe90)),
                                    fmul(v61, s.cbe8c)),
                               fmul(s.cc014, s.cbe80));
        s.cc04c = fmul(v63, s.cc058);
        const float right = fadd(
            fadd(fadd(t2, fmul(s.cbea4, v62)), fmul(v61, s.cbea0)),
            fmul(s.cc008, s.cbe98));
        s.cc050 = fmul(right, s.cc058);

        delay[(index + static_cast<uint32_t>(s.cbfa0)) & 0x7FFFu] =
            fadd(s.cc014, fmul(s.cbe60, s.cc008));
        delay[(index + static_cast<uint32_t>(s.cbfa4)) & 0x7FFFu] =
            fmul(s.cc008, s.cbe6c);

        const float level = fadd(fmul(s.cc058, s.cbeac), s.cbea8);
        s.cc058 = (level < 1.0f) ? level : 1.0f;
        index = (index - 1u) & 0x7FFFu;
    }
    s.index = static_cast<uint16_t>(index);
}

void render_effect_22e80(float* ring, int frames, Effect22e80State& s) {
    if (frames == 0 || s.delay == nullptr) {
        return;
    }
    float* data = ring + 6144;
    float* delay = s.delay;
    uint32_t index = s.index & 0x7FFFu;
    int32_t v80 = 0, v83 = 0, v84 = 0;
    float v82 = 0.0f, v81 = 0.0f;
    float v85 = 0.0f, v79 = 0.0f;
    float v78 = 0.0f, v77 = 0.0f;
    for (int i = 0; i < frames; ++i, data += 2) {
        const float in_l = data[0];
        const float in_r = data[1];
        data[0] = s.cc04c;
        data[1] = s.cc050;

        const float old_00c = s.cc00c;
        const float old_010 = s.cc010;
        const float old_014 = s.cc014;
        const float old_000 = s.cc000;
        const float old_004 = s.cc004;
        const float old_008 = s.cc008;
        const float v10 = fadd(fmul(s.cbdb8, old_010),
                               fadd(fmul(s.cbdb4, in_l),
                                    fmul(s.cbdb0, old_00c)));
        const float v12 = fadd(fmul(s.cbe5c, old_014),
                               fadd(fmul(s.cbe58, v10),
                                    fmul(s.cbe54, old_010)));
        const float v14 = fadd(fmul(s.cbe20, old_004),
                               fadd(fmul(s.cbe1c, in_r),
                                    fmul(s.cbe18, old_000)));
        const float v16 = fadd(fmul(s.cbe2c, old_008),
                               fadd(fmul(s.cbe28, v14),
                                    fmul(s.cbe24, old_004)));
        s.cc00c = in_l;
        s.cc010 = v10;
        s.cc014 = v12;
        s.cc000 = in_r;
        s.cc004 = v14;
        s.cc008 = v16;

        if (((frames - i) & 3) == 0) {
            float phase1 = fadd(s.cc048, s.cbd94);
            float phase2 = fadd(s.cc054, s.cbeb4);
            if (phase2 >= 1.0f) {
                phase2 = fsub(phase2, 2.0f);
            }
            s.cc054 = phase2;
            if (phase1 >= 1.0f) {
                phase1 = fsub(phase1, 2.0f);
            }
            s.cc048 = phase1;

            float x1 = std::fabs(fsub(phase1, s.cbd70));
            if (x1 >= 1.0f) {
                x1 = fsub(2.0f, x1);
            }
            const float v31 = fadd(fmul(fsub(x1, s.cbd74), s.cbd80),
                                   fmul(s.cc01c, s.cbd7c));
            s.cc01c = v31;
            const float v32 = fmul(fmul(fsub(v31, s.cbd84), 4.0f), s.cbd8c);
            float x1b = std::fabs(fsub(phase2, s.cbd88));
            if (x1b >= 1.0f) {
                x1b = fsub(2.0f, x1b);
            }
            const float v38 = fadd(v32, fmul(x1b, s.cbd90));
            v80 = x87_trunc_i32(v38);
            const float v39 = fsub(v38, static_cast<float>(v80));
            v82 = fsub(1.0f, v39);
            v81 = v39;

            float x2 = std::fabs(fsub(phase1, s.cbd9c));
            if (x2 >= 1.0f) {
                x2 = fsub(2.0f, x2);
            }
            const float v45 = fadd(fmul(fsub(x2, s.cbda0), s.cbda8),
                                   fmul(s.cc028, s.cbda4));
            s.cc028 = v45;
            const float v46 = fmul(fmul(fsub(v45, s.cbdac), 4.0f), s.cbdcc);
            float x2b = std::fabs(fsub(phase2, s.cbdc8));
            if (x2b >= 1.0f) {
                x2b = fsub(2.0f, x2b);
            }
            const float v52 = fadd(v46, fmul(x2b, s.cbdd0));
            v83 = x87_trunc_i32(v52);
            const float v53 = fsub(v52, static_cast<float>(v83));
            v85 = fsub(1.0f, v53);
            v79 = v53;

            float x3 = std::fabs(fsub(phase1, s.cbdd8));
            if (x3 >= 1.0f) {
                x3 = fsub(2.0f, x3);
            }
            const float v59 = fadd(fmul(fsub(x3, s.cbddc), s.cbde4),
                                   fmul(s.cc034, s.cbde0));
            s.cc034 = v59;
            const float v60 = fmul(fmul(fsub(v59, s.cbde8), 4.0f), s.cbe0c);
            float x3b = std::fabs(fsub(phase2, s.cbdec));
            if (x3b >= 1.0f) {
                x3b = fsub(2.0f, x3b);
            }
            const float v66 = fadd(v60, fmul(x3b, s.cbe10));
            v84 = x87_trunc_i32(v66);
            const float v67 = fsub(v66, static_cast<float>(v84));
            v78 = fsub(1.0f, v67);
            v77 = v67;
        }

        const uint32_t i84a = (index + static_cast<uint32_t>(v84) +
                               static_cast<uint32_t>(s.cbf84)) & 0x7FFFu;
        const uint32_t i84b = (index + static_cast<uint32_t>(v84) +
                               static_cast<uint32_t>(s.cbf88)) & 0x7FFFu;
        const float v68 = fadd(fmul(delay[i84a], v78),
                               fmul(delay[i84b], v77));

        const uint32_t i80a = (index + static_cast<uint32_t>(v80) +
                               static_cast<uint32_t>(s.cbf58)) & 0x7FFFu;
        const uint32_t i80b = (index + static_cast<uint32_t>(v80) +
                               static_cast<uint32_t>(s.cbf5c)) & 0x7FFFu;
        const float v69 = fadd(
            fadd(fmul(fadd(fmul(delay[i80a], v82),
                           fmul(delay[i80b], v81)), s.cbe88),
                 fmul(s.cbe8c, v68)),
            fmul(s.cc014, s.cbe80));

        const uint32_t i83a = (index + static_cast<uint32_t>(v83) +
                               static_cast<uint32_t>(s.cbf6c)) & 0x7FFFu;
        const uint32_t i83b = (index + static_cast<uint32_t>(v83) +
                               static_cast<uint32_t>(s.cbf70)) & 0x7FFFu;
        const float right = fadd(
            fadd(fmul(fadd(fmul(delay[i83a], v85),
                           fmul(delay[i83b], v79)), s.cbe9c),
                 fmul(v68, s.cbea0)),
            fmul(s.cc008, s.cbe98));
        s.cc04c = fmul(v69, s.cc058);
        s.cc050 = fmul(right, s.cc058);

        delay[(index + static_cast<uint32_t>(s.cbfa0)) & 0x7FFFu] =
            fadd(s.cc014, fmul(s.cbe60, s.cc008));
        delay[(index + static_cast<uint32_t>(s.cbfa4)) & 0x7FFFu] =
            fmul(s.cc008, s.cbe6c);

        const float level = fadd(fmul(s.cc058, s.cbeac), s.cbea8);
        s.cc058 = (level < 1.0f) ? level : 1.0f;
        index = (index - 1u) & 0x7FFFu;
    }
    s.index = static_cast<uint16_t>(index);
}

namespace {
float fold_unit(float value) {
    float x = std::fabs(value);
    if (x >= 1.0f) {
        x = fsub(2.0f, x);
    }
    return x;
}

float clamp_unit(float value) {
    if (std::fabs(value) >= 1.0f) {
        return (value < 0.0f) ? -1.0f : 1.0f;
    }
    return value;
}
}  // namespace

void render_effect_22518(float* ring, int frames, Effect22518State& s) {
    if (frames == 0 || s.delay == nullptr) {
        return;
    }
    float* data = ring + 6144;
    float* delay = s.delay;
    uint32_t index = s.index & 0x7FFFu;
    int32_t tap1 = 0, tap2 = 0;
    float gain1 = 1.0f, gain2 = 1.0f;
    float w1 = 0.0f, frac1 = 0.0f;
    float w2 = 0.0f, frac2 = 0.0f;
    for (int i = 0; i < frames; ++i, data += 2) {
        const float in_l = data[0];
        const float in_r = data[1];
        data[0] = s.cc04c;
        data[1] = s.cc050;

        const float old_00c = s.cc00c;
        const float old_010 = s.cc010;
        const float old_014 = s.cc014;
        const float old_000 = s.cc000;
        const float old_004 = s.cc004;
        const float old_008 = s.cc008;
        const float v10 = fadd(fmul(s.cbdb8, old_010),
                               fadd(fmul(s.cbdb4, in_l),
                                    fmul(s.cbdb0, old_00c)));
        const float v12 = fadd(fmul(s.cbe5c, old_014),
                               fadd(fmul(s.cbe58, v10),
                                    fmul(s.cbe54, old_010)));
        const float v14 = fadd(fmul(s.cbe20, old_004),
                               fadd(fmul(s.cbe1c, in_r),
                                    fmul(s.cbe18, old_000)));
        const float v16 = fadd(fmul(s.cbe2c, old_008),
                               fadd(fmul(s.cbe28, v14),
                                    fmul(s.cbe24, old_004)));
        s.cc00c = in_l;
        s.cc010 = v10;
        s.cc014 = v12;
        s.cc000 = in_r;
        s.cc004 = v14;
        s.cc008 = v16;

        if (((frames - i) & 3) == 0) {
            float phase1 = fadd(s.cc048, s.cbd94);
            float phase2 = fadd(s.cc054, s.cbeb4);
            if (phase2 >= 1.0f) {
                phase2 = fsub(phase2, 2.0f);
            }
            s.cc054 = phase2;
            if (phase1 >= 1.0f) {
                phase1 = fsub(phase1, 2.0f);
            }
            s.cc048 = phase1;

            const float a1 = clamp_unit(fsub(fold_unit(fsub(phase1, s.cbd70)),
                                             s.cbd74));
            const float v31 = fadd(fmul(a1, s.cbd80),
                                   fmul(s.cc01c, s.cbd7c));
            s.cc01c = v31;
            const float b1 = clamp_unit(fmul(fsub(v31, s.cbd84), 4.0f));
            gain1 = fadd(fmul(b1, s.cbdc4), 1.0f);
            const float idx1f = fadd(fmul(b1, s.cbd8c),
                                     fmul(fold_unit(fsub(phase2, s.cbd88)),
                                          s.cbd90));
            tap1 = x87_trunc_i32(idx1f);
            frac1 = fsub(idx1f, static_cast<float>(tap1));
            w1 = fsub(1.0f, frac1);

            const float a2 = clamp_unit(fsub(fold_unit(fsub(phase1, s.cbd9c)),
                                             s.cbda0));
            const float v40 = fadd(fmul(a2, s.cbda8),
                                   fmul(s.cc028, s.cbda4));
            s.cc028 = v40;
            const float b2 = clamp_unit(fmul(fsub(v40, s.cbdac), 4.0f));
            gain2 = fadd(fmul(b2, s.cbe08), 1.0f);
            const float idx2f = fadd(fmul(b2, s.cbdcc),
                                     fmul(fold_unit(fsub(phase2, s.cbdc8)),
                                          s.cbdd0));
            tap2 = x87_trunc_i32(idx2f);
            frac2 = fsub(idx2f, static_cast<float>(tap2));
            w2 = fsub(1.0f, frac2);
        }

        const uint32_t ia = (index + static_cast<uint32_t>(tap1) +
                             static_cast<uint32_t>(s.cbf58)) & 0x7FFFu;
        const uint32_t ib = (index + static_cast<uint32_t>(tap1) +
                             static_cast<uint32_t>(s.cbf5c)) & 0x7FFFu;
        const float sum1 = fadd(fmul(delay[ia], w1), fmul(delay[ib], frac1));
        const float t1 = fmul(fmul(sum1, gain1), s.cbe88);

        const uint32_t ic = (index + static_cast<uint32_t>(tap2) +
                             static_cast<uint32_t>(s.cbf6c)) & 0x7FFFu;
        const uint32_t id = (index + static_cast<uint32_t>(tap2) +
                             static_cast<uint32_t>(s.cbf70)) & 0x7FFFu;
        const float sum2 = fadd(fmul(delay[ic], w2), fmul(delay[id], frac2));
        const float t2 = fmul(fmul(sum2, gain2), s.cbe9c);

        s.cc04c = fmul(fadd(t1, fmul(s.cc014, s.cbe80)), s.cc058);
        s.cc050 = fmul(fadd(t2, fmul(s.cc008, s.cbe98)), s.cc058);

        delay[(index + static_cast<uint32_t>(s.cbfa0)) & 0x7FFFu] =
            fadd(s.cc014, fmul(s.cbe60, s.cc008));
        delay[(index + static_cast<uint32_t>(s.cbfa4)) & 0x7FFFu] =
            fmul(s.cc008, s.cbe6c);

        const float level = fadd(fmul(s.cc058, s.cbeac), s.cbea8);
        s.cc058 = (level < 1.0f) ? level : 1.0f;
        index = (index - 1u) & 0x7FFFu;
    }
    s.index = static_cast<uint16_t>(index);
}

}  // namespace sxg
