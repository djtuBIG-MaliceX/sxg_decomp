// Chunk-stage implementation of the mode-1 voice renderer phases.
#include "sxg_voice_render_chunk.hpp"

#include <cfenv>
#include <cmath>
#include <cstring>
#include <cstdlib>

#if defined(__SSE2__) || defined(_M_X64) || \
    (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
#include <emmintrin.h>
#define SXG_VOICE_RENDER_SSE2 1
#else
#define SXG_VOICE_RENDER_SSE2 0
#endif

namespace sxg {

namespace {

using i32 = int32_t;
using u32 = uint32_t;

struct TruncateGuard {
    int previous;
    TruncateGuard() : previous(std::fegetround()) {
        std::fesetround(FE_TOWARDZERO);
    }
    ~TruncateGuard() {
        std::fesetround(previous);
    }
};

template <typename T>
inline T ld(const uint8_t* p, int off) {
    T value;
    std::memcpy(&value, p + off, sizeof(T));
    return value;
}

template <typename T>
inline void st(uint8_t* p, int off, T value) {
    std::memcpy(p + off, &value, sizeof(T));
}

inline i32 I(const uint8_t* p, int off) { return ld<i32>(p, off); }
inline u32 U(const uint8_t* p, int off) { return ld<u32>(p, off); }
inline float F(const uint8_t* p, int off) { return ld<float>(p, off); }
inline void SI(uint8_t* p, int off, i32 v) { st<i32>(p, off, v); }
inline void SU(uint8_t* p, int off, u32 v) { st<u32>(p, off, v); }
inline void SF(uint8_t* p, int off, float v) { st<float>(p, off, v); }

inline uint16_t ldu16(const uint8_t* p, i32 off) {
    uint16_t value;
    std::memcpy(&value, p + off, 2);
    return value;
}

inline float ldf(const uint8_t* p) {
    float value;
    std::memcpy(&value, p, 4);
    return value;
}
inline void stf(uint8_t* p, float value) { std::memcpy(p, &value, 4); }

inline i32 control_rate(const VoiceRenderEnv& env, i32 value) {
    if (env.control_den <= 1 || env.control_num == env.control_den) {
        return value;
    }
    return (value * env.control_num) / env.control_den;
}

template <bool Is16, bool Chunked>
void render_voice_sample_chunk_impl(uint8_t* a1, const VoiceRenderEnv& env,
                                    i32 chunk, float* scratch) {
    i32 v78 = 0, v79 = 0, v80 = 0, v81 = 0, v82 = 0;
    i32 v84 = 0, v85 = 0, v86 = 0, v87 = 0;
    u32 v88 = 0, v89 = 0;

    v78 = I(a1, 32);
    v79 = I(a1, 24);
    v80 = I(a1, 40);
    v81 = -chunk;
    v82 = I(a1, 12) + chunk;
    SI(a1, 12, v82);
    constexpr i32 sample_bytes = Is16 ? 2 : 1;
    if ((0x10000u & static_cast<u32>(v79)) != 0) {
        goto LABEL_105;
    }
    v84 = I(a1, 36);
    {
        const uint8_t* wave_ptr = Chunked ? nullptr : env.wave;
        const u32 pitch_increment = static_cast<u32>(I(a1, 56));
        const u32 loop_increment = static_cast<u32>(I(a1, 52));
        const i32 sample_end = I(a1, 44);
        const i32 loop_start = I(a1, 48);
        while (1) {
            if constexpr (!Is16) {
                i32 s0;
                i32 s1;
                if constexpr (Chunked) {
                    s0 = wave_chunk_byte(env, static_cast<size_t>(v78));
                    s1 = wave_chunk_byte(env, static_cast<size_t>(v84));
                } else {
                    s0 = wave_ptr[static_cast<size_t>(v78)];
                    s1 = wave_ptr[static_cast<size_t>(v84)];
                }
                v85 = (s0 ^ 0x5C) << 8;
                v86 = (s1 ^ 0x5C) << 8;
            } else {
                if constexpr (Chunked) {
                    v85 = static_cast<i32>(
                               wave_chunk_word(env, static_cast<size_t>(v78)) ^
                               0x5CDC);
                    v86 = static_cast<i32>(
                               wave_chunk_word(env, static_cast<size_t>(v84)) ^
                               0x5CDC);
                } else {
                    v85 = static_cast<i32>(ldu16(wave_ptr, v78) ^ 0x5CDC);
                    v86 = static_cast<i32>(ldu16(wave_ptr, v84) ^ 0x5CDC);
                }
            }
            v87 = ((v80 * (v86 - v85)) >> 15) + v85 - 0x8000;
            v88 = static_cast<u32>(pitch_increment + v80);
            v79 = v87 >> 2;
            v80 = static_cast<i32>(v88 & 0x7FFF);
            scratch[chunk + v81] = static_cast<float>(v79);
            v78 += static_cast<i32>(v88 >> 15) * sample_bytes;
            v84 = v78 + sample_bytes;
            if (v78 - sample_end + sample_bytes >= 0) break;
        LABEL_95:
            if (++v81 == 0) {
                SI(a1, 40, v80);
                SI(a1, 32, v78);
                SI(a1, 36, v84);
                return;
            }
        }
        v79 = sample_end - loop_start;
        if (v79 != 0) {
            if (v78 - sample_end < 0) goto LABEL_101;
            do {
                v89 = static_cast<u32>(loop_increment + v80);
                v78 += static_cast<i32>(v89 >> 15) * (Is16 ? 2 : 1) - v79;
                v80 = static_cast<i32>(v89 & 0x7FFF);
            } while (v78 - sample_end >= 0);
            v79 = sample_end;
            v84 = v78 + (Is16 ? 2 : 1);
            if (v78 - v79 + (Is16 ? 2 : 1) >= 0) {
            LABEL_101:
                v84 = loop_start;
            }
            goto LABEL_95;
        }
        if (v78 - sample_end < 0) {
            v84 = v78;
            goto LABEL_95;
        }
        SI(a1, 24, I(a1, 24) | 0x30000);
        if (++v81 != 0) {
            goto LABEL_105;
        }
        return;
    }

LABEL_105:
    do {
        scratch[chunk + v81] = 0.0f;
    } while (++v81 != 0);
}

}  // namespace

inline void render_voice_control_chunk(uint8_t* a1, const VoiceRenderEnv& env) {
    const u32* t41 = env.tables->phase_table;
    const u32* t43 = env.tables->decay_table;
    const float* t45 = env.tables->gain_table;
    const u32* tab304 = env.tables->table304;
    const u32* tab308 = env.tables->table308;

    i32 v3 = 0, v4 = 0, v5 = 0, v6 = 0, v8 = 0, v9 = 0, v10 = 0, v11 = 0;
    i32 v12 = 0, v13 = 0, v14 = 0, v15 = 0, v16 = 0, v17 = 0, v18 = 0, v19 = 0;
    i32 v20 = 0, v21 = 0, v22 = 0, v23 = 0, v24 = 0, v25 = 0, v26 = 0, v27 = 0;
    i32 v28 = 0, v29 = 0, v30 = 0, v31 = 0, v32 = 0, v33 = 0, v34 = 0, v35 = 0;
    i32 v36 = 0, v37 = 0, v38 = 0, v39 = 0, v40 = 0, v41 = 0, v42 = 0, v43 = 0;
    i32 v44 = 0, v45 = 0, v46 = 0, v47 = 0, v48 = 0, v49 = 0, v50 = 0, v51 = 0;
    i32 v52 = 0, v53 = 0, v55 = 0, v56 = 0, v57 = 0, v58 = 0, v62 = 0, v63 = 0;
    i32 v64 = 0, v65 = 0;
    float v72 = 0, v73 = 0, v74 = 0, v75 = 0, v76 = 0, v77 = 0;

    if ((0x40000u & U(a1, 24)) != 0) goto LABEL_58;
    while (1) {
        v3 = I(a1, 24);
        v4 = (I(a1, 300) + I(a1, 20)) & 0x7FFFFFF;
        v5 = I(a1, 60);
        SI(a1, 20, v4);
        SI(a1, 56, v5);
        if ((v3 & 0x40) == 0) {
            v6 = v4;
            u32 v7 = (static_cast<u32>(v4) & 0x6000000u) >> 25;
            v8 = v6;
            v9 = static_cast<i32>(tab308[v7]);
            v10 = I(a1, 100);
            v11 = static_cast<i32>(tab304[v7]);
            v12 = I(a1, 60);
            v13 = (v9 ^ v6) >> 16;
            v14 = I(a1, 96);
            v15 = (v11 ^ v8) >> 16;
            v16 = I(a1, 92);
            if (v10 != 0) v10 = (v13 * v10) >> 10;
            if (v14 != 0) v14 = (v15 * v14) >> 11;
            if (v16 != 0) v16 = (v15 * v16) >> 11;
            SI(a1, 312, v14);
            SI(a1, 56, v12 + v10);
            SI(a1, 316, v16);
        }
        v17 = I(a1, 24);
        v18 = I(a1, 272);
        v19 = I(a1, 64);
        if (v19 - 134152192 >= 0) goto LABEL_17;
        if (v19 == I(a1, 264) || ((v17 & 0x20) != 0 && v18 - 1 < 0)) {
            v20 = v18 - 1;
            if (v20 < 0) {
                v21 = v17 & 0xFFFFFFFC;
                SI(a1, 64, I(a1, 120) << 16);
                v22 = 1;
            } else {
                if (v20 - 1 >= 0) {
                LABEL_17:
                    SI(a1, 24, v17 | 0x20000);
                    goto LABEL_22;
                }
                if ((v17 & 0x20) == 0) goto LABEL_22;
                v21 = v17 | 0x10;
                v22 = 2;
                SI(a1, 64, (2047 - (static_cast<i32>(t43[I(a1, 120)]) >> 4)) << 16);
            }
            SI(a1, 24, v21);
            SI(a1, 272, v22);
            v23 = I(a1, 4 * v22 + 276);
            SI(a1, 268, I(a1, 4 * v22 + 288));
            SI(a1, 264, v23);
        }
    LABEL_22:
        if ((I(a1, 24) & 0x8000000) != 0) {
            v24 = I(a1, 68);
            v25 = I(a1, 72);
            if (v24 != v25) {
                v26 = control_rate(env, I(a1, 260));
                if (v24 - v25 < 0) {
                    v27 = v26 + v24;
                    if (v25 - v27 < 0) v27 = I(a1, 72);
                } else {
                    v27 = v24 - v26;
                    if (v27 - v25 < 0) v27 = I(a1, 72);
                }
                SI(a1, 68, v27);
            }
        }
        v28 = I(a1, 64);
        v29 = I(a1, 264);
        if (v28 != v29) {
            v30 = control_rate(env, I(a1, 268));
            if (v28 - v29 < 0) {
                v31 = v30 + v28;
                if (v29 - v31 < 0) v31 = I(a1, 264);
            } else {
                v31 = v28 - v30;
                if (v31 - v29 < 0) v31 = I(a1, 264);
            }
            SI(a1, 64, v31);
        }
        v32 = I(a1, 76);
        v33 = I(a1, 244);
        if (v32 != v33) {
            v34 = control_rate(env, I(a1, 256));
            if (v32 - v33 < 0) {
                v35 = v34 + v32;
                if (v33 - v35 < 0) v35 = I(a1, 244);
            } else {
                v35 = v32 - v34;
                if (v35 - v33 < 0) v35 = I(a1, 244);
            }
            SI(a1, 76, v35);
        }
        v36 = I(a1, 80);
        v37 = I(a1, 248);
        if (v36 != v37) {
            v38 = I(a1, 256);
            if (v36 - v37 < 0) {
                v39 = v38 + v36;
                if (v37 - v39 < 0) v39 = I(a1, 248);
            } else {
                v39 = v36 - v38;
                if (v39 - v37 < 0) v39 = I(a1, 248);
            }
            SI(a1, 80, v39);
        }
        v40 = I(a1, 84);
        v41 = I(a1, 252);
        if (v40 != v41) {
            v42 = I(a1, 256);
            if (v40 - v41 < 0) {
                v43 = v42 + v40;
                if (v41 - v43 < 0) v43 = I(a1, 252);
            } else {
                v43 = v40 - v42;
                if (v43 - v41 < 0) v43 = I(a1, 252);
            }
            SI(a1, 84, v43);
        }

    LABEL_58:
        v44 = I(a1, 24);
        v45 = I(a1, 64) >> 16;
        if ((v44 & 2) != 0) {
            v45 = 0;
        } else if ((v44 & 0x11) != 0) {
            v45 = static_cast<i32>(t41[static_cast<u32>(v45)]);
        }
        v46 = v45 + I(a1, 316) + I(a1, 76);
        SI(a1, 120, v45);
        v47 = v46 + I(a1, 104);
        if (v47 - 2047 >= 0) v47 = 2047;
        SF(a1, 176, t45[static_cast<u32>(v47)]);
        v48 = I(a1, 24);
        v49 = v46;
        v50 = I(a1, 80) + v46;
        v51 = I(a1, 84) + v49;
        v52 = v50 + I(a1, 108);
        v53 = v51 + I(a1, 108);
        if (v52 - 2047 >= 0) v52 = 2047;
        if (v53 - 2047 >= 0) v53 = 2047;
        SF(a1, 152, t45[static_cast<u32>(v52)]);
        SF(a1, 164, t45[static_cast<u32>(v53)]);
        if (v48 < 0) {
            v55 = v50 + I(a1, 112);
            v56 = v51 + I(a1, 112);
            v57 = v50 + I(a1, 116);
            v58 = v51 + I(a1, 116);
            if (v55 - 2047 >= 0) v55 = 2047;
            if (v56 - 2047 >= 0) v56 = 2047;
            if (v57 - 2047 >= 0) v57 = 2047;
            if (v58 - 2047 >= 0) v58 = 2047;
            SF(a1, 188, t45[static_cast<u32>(v55)]);
            SF(a1, 200, t45[static_cast<u32>(v56)]);
            SF(a1, 212, t45[static_cast<u32>(v57)]);
            SF(a1, 224, t45[static_cast<u32>(v58)]);
        }
        v62 = I(a1, 24);
        v63 = I(a1, 68);
        v64 = 0;
        if ((v62 & 0x8000000) != 0) {
            if ((v62 & 0x4000) == 0 || v63 != 134152192) {
                if ((v62 & 0x400) != 0) v63 = I(a1, 72);
                v64 = static_cast<u32>(v63 >> 16) < static_cast<u32>(I(a1, 312))
                          ? -2047
                          : (v63 >> 16) - I(a1, 312) - 2047;
                SI(a1, 24, v62 | 0x8000);
            }
            const int cutoff_part = static_cast<int>(v63 >> 16);
            const int g312 = I(a1, 312);
            const int gain_index = cutoff_part < g312
                ? -1
                : 2047 + g312 - cutoff_part;
            const float embedded_gain =
                (gain_index >= 0 && gain_index < 2048)
                    ? t45[static_cast<u32>(gain_index)] * env.filter_coeff_scale
                    : 0.0f;
            SF(a1, 140, embedded_gain);
        }
        v65 = I(a1, 24);
        if ((0x40000u & static_cast<u32>(v65)) == 0) break;
        SU(a1, 172, U(a1, 176));
        SU(a1, 148, U(a1, 152));
        SU(a1, 160, U(a1, 164));
        SU(a1, 136, U(a1, 140));
        if (v65 < 0) {
            SU(a1, 184, U(a1, 188));
            SU(a1, 196, U(a1, 200));
            SU(a1, 208, U(a1, 212));
            SU(a1, 220, U(a1, 224));
        }
        SI(a1, 24, v65 & 0xFFFBFFFF);
    }

    v72 = (F(a1, 164) - F(a1, 160)) * 0.03125f;
    v73 = (F(a1, 176) - F(a1, 172)) * 0.03125f;
    v74 = (F(a1, 140) - F(a1, 136)) * 0.03125f;
    SF(a1, 156, (F(a1, 152) - F(a1, 148)) * 0.03125f);
    SF(a1, 168, v72);
    SF(a1, 180, v73);
    SF(a1, 144, v74);
    if (I(a1, 24) < 0) {
        v75 = (F(a1, 200) - F(a1, 196)) * 0.03125f;
        v76 = (F(a1, 212) - F(a1, 208)) * 0.03125f;
        v77 = (F(a1, 224) - F(a1, 220)) * 0.03125f;
        SF(a1, 192, (F(a1, 188) - F(a1, 184)) * 0.03125f);
        SF(a1, 204, v75);
        SF(a1, 216, v76);
        SF(a1, 228, v77);
    }
}

inline void render_voice_sample_chunk_8(uint8_t* a1, const VoiceRenderEnv& env,
                                        int32_t chunk, float* scratch) {
    if (env.wave_chunks != nullptr) {
        render_voice_sample_chunk_impl<false, true>(a1, env, chunk, scratch);
    } else {
        render_voice_sample_chunk_impl<false, false>(a1, env, chunk, scratch);
    }
}

inline void render_voice_sample_chunk_16(uint8_t* a1, const VoiceRenderEnv& env,
                                         int32_t chunk, float* scratch) {
    if (env.wave_chunks != nullptr) {
        render_voice_sample_chunk_impl<true, true>(a1, env, chunk, scratch);
    } else {
        render_voice_sample_chunk_impl<true, false>(a1, env, chunk, scratch);
    }
}

inline void render_voice_filter_chunk(uint8_t* a1, int32_t chunk, float* scratch) {
    const i32 v90 = I(a1, 24);
    if ((v90 & 0x8000000) == 0 || (v90 & 0x8000) == 0) {
        return;
    }
    const float filter_damp = F(a1, 124);
    const float filter_inc = F(a1, 144);
    float v92 = F(a1, 136);
    float v93 = F(a1, 128);
    float v94 = F(a1, 132);
    i32 v91 = -chunk;
    do {
        const int k = chunk + v91;
        float v95 = v93 + (scratch[k] - v94 - v93 * filter_damp) * v92;
        float v96 = v94 + v95 * v92;
        scratch[k] = v96;
        float v97 = v95 + (scratch[k + 1] - v96 - v95 * filter_damp) * v92;
        float v98 = v96 + v97 * v92;
        scratch[k + 1] = v98;
        float v99 = v97 + (scratch[k + 2] - v98 - v97 * filter_damp) * v92;
        float v100 = v98 + v99 * v92;
        scratch[k + 2] = v100;
        v93 = v99 + (scratch[k + 3] - v100 - v99 * filter_damp) * v92;
        const float v101 = v93 * v92;
        v92 = v92 + filter_inc;
        v94 = v100 + v101;
        scratch[k + 3] = v94;
        v91 += 4;
    } while (v91 != 0);
    SF(a1, 132, v94);
    SF(a1, 128, v93);
    SF(a1, 136, v92);
}

inline void render_voice_filter_chunk_batch(uint8_t* const* voices,
                                            const int32_t* chunks,
                                            float* const* scratches, int lanes) {
    bool eligible = lanes == 4;
    if (eligible) {
        for (int l = 0; l < 4; ++l) {
            const u32 flags = U(voices[l], 24);
            if (chunks[l] != chunks[0] || (chunks[l] & 3) != 0 ||
                (flags & 0x8000000u) == 0 || (flags & 0x8000u) == 0) {
                eligible = false;
                break;
            }
        }
    }
#if SXG_VOICE_RENDER_SSE2
    if (eligible) {
        const i32 chunk = chunks[0];
        alignas(16) float fs[4], ds[4], ls[4], bs[4], incs[4];
        for (int l = 0; l < 4; ++l) {
            ds[l] = F(voices[l], 124);
            fs[l] = F(voices[l], 136);
            ls[l] = F(voices[l], 128);
            bs[l] = F(voices[l], 132);
            incs[l] = F(voices[l], 144);
        }
        __m128 vf = _mm_load_ps(fs);
        __m128 vd = _mm_load_ps(ds);
        __m128 vl = _mm_load_ps(ls);
        __m128 vb = _mm_load_ps(bs);
        __m128 vinc = _mm_load_ps(incs);
        for (i32 k = 0; k < chunk; k += 4) {
            for (int s = 0; s < 4; ++s) {
                const i32 ki = k + s;
                const __m128 x = _mm_set_ps(
                    scratches[3][ki], scratches[2][ki],
                    scratches[1][ki], scratches[0][ki]);
                const __m128 p = _mm_mul_ps(vl, vd);
                __m128 u = _mm_sub_ps(x, vb);
                u = _mm_sub_ps(u, p);
                u = _mm_mul_ps(u, vf);
                vl = _mm_add_ps(vl, u);
                vb = _mm_add_ps(vb, _mm_mul_ps(vl, vf));
                alignas(16) float out[4];
                _mm_store_ps(out, vb);
                scratches[0][ki] = out[0];
                scratches[1][ki] = out[1];
                scratches[2][ki] = out[2];
                scratches[3][ki] = out[3];
            }
            vf = _mm_add_ps(vf, vinc);
        }
        _mm_store_ps(ls, vl);
        _mm_store_ps(bs, vb);
        _mm_store_ps(fs, vf);
        for (int l = 0; l < 4; ++l) {
            SF(voices[l], 132, bs[l]);
            SF(voices[l], 128, ls[l]);
            SF(voices[l], 136, fs[l]);
        }
        return;
    }
#else
    (void)eligible;
#endif
    for (int l = 0; l < lanes; ++l) {
        render_voice_filter_chunk(voices[l], chunks[l], scratches[l]);
    }
}

inline int32_t render_voice_mix_chunk(uint8_t* a1, const VoiceRenderEnv& env,
                                      int32_t chunk, float* scratch) {
    const i32 v82 = I(a1, 12);
    uint8_t* v83 = reinterpret_cast<uint8_t*>(env.output) +
                   8 * static_cast<int64_t>(v82);

    if (I(a1, 108) - 2040 < 0) {
        const float dry_step_l = F(a1, 156);
        const float dry_step_r = F(a1, 168);
        i32 v102 = -chunk;
        float v103 = F(a1, 148);
        float v104 = F(a1, 160);
        do {
            const int k = chunk + v102;
            const float x0 = scratch[k];
            const float x1 = scratch[k + 1];
            const float x2 = scratch[k + 2];
            const float x3 = scratch[k + 3];
            const float v105 = x0 * v104 + ldf(v83 + 8 * v102 + 4);
            const float v106 = x1 * v103 + ldf(v83 + 8 * v102 + 8);
            const float v107 = x1 * v104 + ldf(v83 + 8 * v102 + 12);
            stf(v83 + 8 * v102, x0 * v103 + ldf(v83 + 8 * v102));
            stf(v83 + 8 * v102 + 4, v105);
            stf(v83 + 8 * v102 + 12, v107);
            stf(v83 + 8 * v102 + 8, v106);
            const float v108 = x2 * v104 + ldf(v83 + 8 * v102 + 20);
            const float v109 = x3 * v103 + ldf(v83 + 8 * v102 + 24);
            const float v110 = x3 * v104 + ldf(v83 + 8 * v102 + 28);
            stf(v83 + 8 * v102 + 16, x2 * v103 + ldf(v83 + 8 * v102 + 16));
            stf(v83 + 8 * v102 + 20, v108);
            stf(v83 + 8 * v102 + 28, v110);
            stf(v83 + 8 * v102 + 24, v109);
            v104 = v104 + dry_step_r;
            v103 = v103 + dry_step_l;
            v102 += 4;
        } while (v102 != 0);
        SF(a1, 160, v104);
        SF(a1, 148, v103);
    }

    if ((I(a1, 24) & 0x40000000) != 0) {
        if (I(a1, 104) - 2040 < 0) {
            const float slice1_step = F(a1, 180);
            i32 v111 = -chunk;
            float v112 = F(a1, 172);
            do {
                const int k = chunk + v111;
                const float v113 =
                    scratch[k + 1] * v112 + ldf(v83 + 8 * v111 + 8200);
                const float v114 =
                    scratch[k + 2] * v112 + ldf(v83 + 8 * v111 + 8208);
                const float v115 =
                    scratch[k + 3] * v112 + ldf(v83 + 8 * v111 + 8216);
                stf(v83 + 8 * v111 + 0x2000,
                    scratch[k] * v112 + ldf(v83 + 8 * v111 + 0x2000));
                stf(v83 + 8 * v111 + 8200, v113);
                stf(v83 + 8 * v111 + 8216, v115);
                stf(v83 + 8 * v111 + 8208, v114);
                v112 = v112 + slice1_step;
                v111 += 4;
            } while (v111 != 0);
            SF(a1, 172, v112);
        }
        if (I(a1, 24) < 0) {
            if (I(a1, 112) - 2040 < 0) {
                const float slice2_step_l = F(a1, 192);
                const float slice2_step_r = F(a1, 204);
                i32 v116 = -chunk;
                float v117 = F(a1, 184);
                float v118 = F(a1, 196);
                do {
                    const int k = chunk + v116;
                    const float x0 = scratch[k];
                    const float x1 = scratch[k + 1];
                    const float x2 = scratch[k + 2];
                    const float x3 = scratch[k + 3];
                    const float v119 = x0 * v118 + ldf(v83 + 8 * v116 + 16388);
                    const float v120 = x1 * v117 + ldf(v83 + 8 * v116 + 16392);
                    const float v121 = x1 * v118 + ldf(v83 + 8 * v116 + 16396);
                    stf(v83 + 8 * v116 + 0x4000,
                        x0 * v117 + ldf(v83 + 8 * v116 + 0x4000));
                    stf(v83 + 8 * v116 + 16388, v119);
                    stf(v83 + 8 * v116 + 16396, v121);
                    stf(v83 + 8 * v116 + 16392, v120);
                    const float v122 = x2 * v118 + ldf(v83 + 8 * v116 + 16404);
                    const float v123 = x3 * v117 + ldf(v83 + 8 * v116 + 16408);
                    const float v124 = x3 * v118 + ldf(v83 + 8 * v116 + 16412);
                    stf(v83 + 8 * v116 + 16400,
                        x2 * v117 + ldf(v83 + 8 * v116 + 16400));
                    stf(v83 + 8 * v116 + 16404, v122);
                    stf(v83 + 8 * v116 + 16412, v124);
                    stf(v83 + 8 * v116 + 16408, v123);
                    v118 = v118 + slice2_step_r;
                    v117 = v117 + slice2_step_l;
                    v116 += 4;
                } while (v116 != 0);
                SF(a1, 196, v118);
                SF(a1, 184, v117);
            }
            if (I(a1, 116) - 2040 < 0) {
                const float slice3_step_l = F(a1, 216);
                const float slice3_step_r = F(a1, 228);
                i32 v125 = -chunk;
                float v126 = F(a1, 208);
                float v127 = F(a1, 220);
                do {
                    const int k = chunk + v125;
                    const float x0 = scratch[k];
                    const float x1 = scratch[k + 1];
                    const float x2 = scratch[k + 2];
                    const float x3 = scratch[k + 3];
                    const float v128 = x0 * v127 + ldf(v83 + 8 * v125 + 24580);
                    const float v129 = x1 * v126 + ldf(v83 + 8 * v125 + 24584);
                    const float v130 = x1 * v127 + ldf(v83 + 8 * v125 + 24588);
                    stf(v83 + 8 * v125 + 24576,
                        x0 * v126 + ldf(v83 + 8 * v125 + 24576));
                    stf(v83 + 8 * v125 + 24580, v128);
                    stf(v83 + 8 * v125 + 24588, v130);
                    stf(v83 + 8 * v125 + 24584, v129);
                    const float v131 = x2 * v127 + ldf(v83 + 8 * v125 + 24596);
                    const float v132 = x3 * v126 + ldf(v83 + 8 * v125 + 24600);
                    const float v133 = x3 * v127 + ldf(v83 + 8 * v125 + 24604);
                    stf(v83 + 8 * v125 + 24592,
                        x2 * v126 + ldf(v83 + 8 * v125 + 24592));
                    stf(v83 + 8 * v125 + 24596, v131);
                    stf(v83 + 8 * v125 + 24604, v133);
                    stf(v83 + 8 * v125 + 24600, v132);
                    v127 = v127 + slice3_step_r;
                    v126 = v126 + slice3_step_l;
                    v125 += 4;
                } while (v125 != 0);
                SF(a1, 220, v127);
                SF(a1, 208, v126);
            }
        }
    }

    const i32 result = I(a1, 24);
    if (env.segment_remaining != nullptr) {
        *env.segment_remaining -= chunk;
        if ((result & 0x20000) != 0) {
            *env.segment_remaining = 0;
        }
    }
    const i32 v134 = I(a1, 16) - chunk;
    SI(a1, 16, v134);
    return result;
}

void render_voice_batch4(uint8_t* const* voices, const VoiceRenderEnv& env,
                         int32_t frames, int lanes) {
    if (lanes <= 0 || frames <= 0) return;
    TruncateGuard fp_guard;
    static constexpr uint32_t kZeroLfoTable[4] = {0, 0, 0, 0};
    bool is16[4] = {false, false, false, false};
    bool alive[4] = {false, false, false, false};
    VoiceRenderTables lane_tables[4];
    VoiceRenderEnv lane_envs[4];
    alignas(16) float scratch[4][128];
    for (int l = 0; l < lanes; ++l) {
        is16[l] = (U(voices[l], 24) & 0x200u) != 0;
        alive[l] = true;
        lane_envs[l] = env;
        if (env.tables != nullptr &&
            (U(voices[l], 24) & 0x80u) == 0) {
            lane_tables[l] = *env.tables;
            lane_tables[l].table304 = kZeroLfoTable;
            lane_tables[l].table308 = kZeroLfoTable;
            lane_envs[l].tables = &lane_tables[l];
        }
    }
    const int chunks = (frames + 127) / 128;
    for (int ci = 0; ci < chunks; ++ci) {
        uint8_t* active_voices[4];
        int32_t active_chunks[4];
        float* active_scratch[4];
        int active_count = 0;
        for (int l = 0; l < lanes; ++l) {
            if (!alive[l]) continue;
            render_voice_control_chunk(voices[l], lane_envs[l]);
            if (is16[l]) {
                render_voice_sample_chunk_16(voices[l], lane_envs[l], 128,
                                             scratch[l]);
            } else {
                render_voice_sample_chunk_8(voices[l], lane_envs[l], 128,
                                            scratch[l]);
            }
            active_voices[active_count] = voices[l];
            active_chunks[active_count] = 128;
            active_scratch[active_count] = scratch[l];
            ++active_count;
        }
        if (active_count == 0) break;
        render_voice_filter_chunk_batch(active_voices, active_chunks,
                                        active_scratch, active_count);
        for (int l = 0; l < lanes; ++l) {
            if (!alive[l]) continue;
            const i32 result = render_voice_mix_chunk(voices[l], lane_envs[l],
                                                      128, scratch[l]);
            if ((result & 0x20000) != 0 || I(voices[l], 16) == 0) {
                alive[l] = false;
            }
        }
    }
}

}  // namespace sxg
