/* Portable SIMD layer for the reconstructed PVL DSP kernels.
 *
 * On x86/x64 the original SSE/MMX subset maps directly to hardware
 * intrinsics.  Other architectures use scalar-compatible fallbacks with the
 * same lane layout and rounding/FTZ behavior.  The 32-bit VxD runs its
 * kernels with MXCSR 0xbfa0 (round-down + flush-to-zero); the hardware path
 * therefore requires the caller to install that MXCSR while rendering.
 */
#pragma once
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <limits.h>
#include <float.h>

#if defined(__SSE__) || defined(_M_X64) || \
    ((defined(_M_IX86_FP) && _M_IX86_FP >= 1) && !defined(_M_IX86))
#define PVL_NATIVE_X86_SIMD 1
#include <mmintrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#else
#define PVL_NATIVE_X86_SIMD 0
// 32-bit MSVC maps __m64 to MMX registers and x87 scalar floats in the same
// generated kernels (warning C4730); use the scalar-equivalent fallback on
// that ABI while keeping hardware SIMD on x64/GCC targets.
#if defined(_MSC_VER) && defined(_M_IX86)
#undef __m64
#undef __m128
typedef union {
    uint64_t m64_u64;
    int64_t m64_i64;
    float m64_f32[2];
    int32_t m64_i32[2];
    uint16_t m64_u16[4];
    int16_t m64_i16[4];
    uint8_t m64_u8[8];
    int8_t m64_i8[8];
} __m64;
typedef union {
    float m128_f32[4];
    int32_t m128_i32[4];
    uint32_t m128_u32[4];
    uint64_t m128_u64[2];
    int64_t m128_i64[2];
} __m128;
typedef union {
    int32_t m128i_i32[4];
    uint32_t m128i_u32[4];
    uint64_t m128i_u64[2];
    __m128 m128_f32_as_i;
} __m128i;
#else
typedef union {
    uint64_t m64_u64;
    int64_t m64_i64;
    float m64_f32[2];
    int32_t m64_i32[2];
    uint16_t m64_u16[4];
    int16_t m64_i16[4];
    uint8_t m64_u8[8];
    int8_t m64_i8[8];
} __m64;

typedef union {
    float m128_f32[4];
    int32_t m128_i32[4];
    uint32_t m128_u32[4];
    uint64_t m128_u64[2];
    int64_t m128_i64[2];
} __m128;

typedef union {
    int32_t m128i_i32[4];
    uint32_t m128i_u32[4];
    uint64_t m128i_u64[2];
    __m128 m128_f32_as_i;
} __m128i;
#endif
#endif

#if PVL_NATIVE_X86_SIMD

static inline __m64 pvl_m_from_int(int value) {
    uint32_t u = (uint32_t)value;
    __m64 r;
    memset(&r, 0, sizeof(r));
    memcpy(&r, &u, sizeof(u));
    return r;
}
static inline int pvl_m_to_int(__m64 value) {
    uint32_t u = 0;
    memcpy(&u, &value, sizeof(u));
    return (int)u;
}
#define pvl_mm_cvtsi32_si64(v) pvl_m_from_int((int)(v))
#define pvl_mm_cvtsi64_si32(v) pvl_m_to_int((v))

static inline __m128i pvl_m64_to_xmm(__m64 value) {
    __m128i r;
    memset(&r, 0, sizeof(r));
    memcpy(&r, &value, 8);
    return r;
}
static inline __m64 pvl_xmm_to_m64(__m128i value) {
    __m64 r;
    memset(&r, 0, sizeof(r));
    memcpy(&r, &value, 8);
    return r;
}

static inline void pvl_m_empty(void) {}
#define pvl_mm_empty pvl_m_empty
static inline __m64 pvl_m_paddd(__m64 a, __m64 b) {
    return pvl_xmm_to_m64(_mm_add_epi32(pvl_m64_to_xmm(a), pvl_m64_to_xmm(b)));
}
static inline __m64 pvl_m_paddw(__m64 a, __m64 b) {
    return pvl_xmm_to_m64(_mm_add_epi16(pvl_m64_to_xmm(a), pvl_m64_to_xmm(b)));
}
static inline __m64 pvl_m_psubw(__m64 a, __m64 b) {
    return pvl_xmm_to_m64(_mm_sub_epi16(pvl_m64_to_xmm(a), pvl_m64_to_xmm(b)));
}
static inline __m64 pvl_m_paddsw(__m64 a, __m64 b) {
    return pvl_xmm_to_m64(_mm_adds_epi16(pvl_m64_to_xmm(a), pvl_m64_to_xmm(b)));
}
static inline __m64 pvl_m_pand(__m64 a, __m64 b) {
    return pvl_xmm_to_m64(_mm_and_si128(pvl_m64_to_xmm(a), pvl_m64_to_xmm(b)));
}
static inline int16_t pvl_sat16(int32_t v) {
    if (v > 32767) return 32767;
    if (v < -32768) return -32768;
    return (int16_t)v;
}
static inline __m64 pvl_m_packssdw(__m64 a, __m64 b) {
    __m128i xa = pvl_m64_to_xmm(a);
    __m128i xb = pvl_m64_to_xmm(b);
    int32_t av[4], bv[4];
    _mm_storeu_si128((__m128i*)av, xa);
    _mm_storeu_si128((__m128i*)bv, xb);
    uint64_t r = (uint64_t)(uint16_t)pvl_sat16(av[0]) |
                 ((uint64_t)(uint16_t)pvl_sat16(av[1]) << 16) |
                 ((uint64_t)(uint16_t)pvl_sat16(bv[0]) << 32) |
                 ((uint64_t)(uint16_t)pvl_sat16(bv[1]) << 48);
    __m64 out;
    memcpy(&out, &r, sizeof(out));
    return out;
}
static inline __m64 pvl_m_pshufw(__m64 a, int imm) {
    uint64_t packed = 0;
    memcpy(&packed, &a, sizeof(packed));
    uint16_t in[4], out[4];
    memcpy(in, &packed, sizeof(in));
    for (int i = 0; i < 4; ++i) out[i] = in[(imm >> (2 * i)) & 3];
    memcpy(&packed, out, sizeof(out));
    __m64 r;
    memcpy(&r, &packed, sizeof(r));
    return r;
}
static inline __m64 pvl_m_psllwi(__m64 a, int count) {
    uint64_t packed = 0;
    memcpy(&packed, &a, sizeof(packed));
    if (count >= 16) {
        packed = 0;
    } else {
        uint16_t lanes[4];
        memcpy(lanes, &packed, sizeof(lanes));
        for (int i = 0; i < 4; ++i) lanes[i] = (uint16_t)(lanes[i] << count);
        memcpy(&packed, lanes, sizeof(lanes));
    }
    __m64 r;
    memcpy(&r, &packed, sizeof(r));
    return r;
}
static inline __m64 pvl_m_psrlqi(__m64 a, int count) {
    uint64_t packed = 0;
    memcpy(&packed, &a, sizeof(packed));
    packed = count >= 64 ? 0 : (packed >> count);
    __m64 r;
    memcpy(&r, &packed, sizeof(r));
    return r;
}

static inline __m64 pvl_mm_cvt_ps2pi(__m128 a) {
    __m128i iv = _mm_cvtps_epi32(a);
    return pvl_xmm_to_m64(iv);
}
static inline __m128 pvl_mm_cvt_pi2ps(__m128 a, __m64 b) {
    __m128 converted = _mm_cvtepi32_ps(pvl_m64_to_xmm(b));
    return _mm_shuffle_ps(converted, a, 0xE4);
}
static inline __m128i pvl_mm_cvtsi32_si128(int value) {
    return _mm_cvtsi32_si128(value);
}
static inline __m128 pvl_mm_castsi128_ps(__m128i a) {
    return _mm_castsi128_ps(a);
}
static inline __m128 pvl_mm_setzero_ps(void) { return _mm_setzero_ps(); }
static inline __m128 pvl_mm_add_ps(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
static inline __m128 pvl_mm_sub_ps(__m128 a, __m128 b) { return _mm_sub_ps(a, b); }
static inline __m128 pvl_mm_mul_ps(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
static inline __m128 pvl_mm_and_ps(__m128 a, __m128 b) { return _mm_and_ps(a, b); }
static inline __m128 pvl_mm_or_ps(__m128 a, __m128 b) { return _mm_or_ps(a, b); }
static inline __m128 pvl_mm_andnot_ps(__m128 a, __m128 b) {
    return _mm_andnot_ps(a, b);
}
static inline __m128 pvl_mm_cmplt_ps(__m128 a, __m128 b) {
    return _mm_cmplt_ps(a, b);
}
static inline __m128 pvl_mm_cmpnle_ps(__m128 a, __m128 b) {
    return _mm_cmpnle_ps(a, b);
}
static inline __m128 pvl_mm_cmpnlt_ps(__m128 a, __m128 b) {
    return _mm_cmpnlt_ps(a, b);
}
static inline __m128 pvl_mm_min_ps(__m128 a, __m128 b) { return _mm_min_ps(a, b); }
static inline __m128 pvl_mm_max_ps(__m128 a, __m128 b) { return _mm_max_ps(a, b); }
static inline __m128 pvl_mm_shuffle_ps(__m128 a, __m128 b, int imm) {
    float av[4], bv[4], out[4];
    _mm_storeu_ps(av, a);
    _mm_storeu_ps(bv, b);
    out[0] = av[(imm >> 0) & 3];
    out[1] = av[(imm >> 2) & 3];
    out[2] = bv[(imm >> 4) & 3];
    out[3] = bv[(imm >> 6) & 3];
    return _mm_loadu_ps(out);
}
static inline void pvl_mm_stream_ps(float* destination, __m128 value) {
    _mm_stream_ps(destination, value);
}
static inline void pvl_mm_prefetch(const char* address, int locality) {
    (void)address;
    (void)locality;
}

static inline float pvl_mm_lane_f32(__m128 v, int i) {
    float lanes[4];
    _mm_storeu_ps(lanes, v);
    return lanes[i];
}
static inline uint32_t pvl_mm_lane_u32(__m128 v, int i) {
    uint32_t lanes[4];
    _mm_storeu_si128((__m128i*)lanes, _mm_castps_si128(v));
    return lanes[i];
}
static inline int32_t pvl_mm_lane_i32(__m128 v, int i) {
    return (int32_t)pvl_mm_lane_u32(v, i);
}
static inline void pvl_mm_set_i32(__m128* v, int i, int32_t value) {
    uint32_t lanes[4];
    _mm_storeu_si128((__m128i*)lanes, _mm_castps_si128(*v));
    lanes[i] = (uint32_t)value;
    *v = _mm_castsi128_ps(
        _mm_loadu_si128((const __m128i*)lanes));
}
static inline __m128 pvl_mm_loadu_ps(const float* lanes) {
    return _mm_loadu_ps(lanes);
}
static inline __m128 pvl_mm_loadu_i32x4(const int32_t* lanes) {
    return _mm_castsi128_ps(
        _mm_loadu_si128((const __m128i*)lanes));
}

#else  /* scalar fallback */

static inline unsigned int pvl_mm_getcsr(void) { return 0u; }
static inline void pvl_mm_setcsr(unsigned int value) { (void)value; }
#define _mm_getcsr pvl_mm_getcsr
#define _mm_setcsr pvl_mm_setcsr

static inline __m64 pvl_m_from_int(int value) {
    __m64 r;
    r.m64_u64 = (uint64_t)(uint32_t)value;
    return r;
}
static inline int pvl_m_to_int(__m64 value) {
    return (int)(uint32_t)value.m64_u64;
}
#define pvl_mm_cvtsi32_si64(v) pvl_m_from_int((int)(v))
#define pvl_mm_cvtsi64_si32(v) pvl_m_to_int((v))

static inline void pvl_m_empty(void) {}
#define pvl_mm_empty pvl_m_empty

static inline __m64 pvl_m_paddd(__m64 a, __m64 b) {
    __m64 r;
    r.m64_i32[0] = (int32_t)((uint32_t)a.m64_i32[0] + (uint32_t)b.m64_i32[0]);
    r.m64_i32[1] = (int32_t)((uint32_t)a.m64_i32[1] + (uint32_t)b.m64_i32[1]);
    return r;
}
static inline __m64 pvl_m_paddw(__m64 a, __m64 b) {
    __m64 r;
    for (int i = 0; i < 4; ++i)
        r.m64_u16[i] = (uint16_t)((uint32_t)a.m64_u16[i] + (uint32_t)b.m64_u16[i]);
    return r;
}
static inline __m64 pvl_m_psubw(__m64 a, __m64 b) {
    __m64 r;
    for (int i = 0; i < 4; ++i)
        r.m64_u16[i] = (uint16_t)((uint32_t)a.m64_u16[i] - (uint32_t)b.m64_u16[i]);
    return r;
}
static inline __m64 pvl_m_paddsw(__m64 a, __m64 b) {
    __m64 r;
    for (int i = 0; i < 4; ++i) {
        int v = (int)a.m64_i16[i] + (int)b.m64_i16[i];
        if (v > 32767) v = 32767;
        if (v < -32768) v = -32768;
        r.m64_i16[i] = (int16_t)v;
    }
    return r;
}
static inline __m64 pvl_m_pand(__m64 a, __m64 b) {
    __m64 r;
    r.m64_u64 = a.m64_u64 & b.m64_u64;
    return r;
}
static inline int16_t pvl_sat16(int32_t v) {
    if (v > 32767) return 32767;
    if (v < -32768) return -32768;
    return (int16_t)v;
}
static inline __m64 pvl_m_packssdw(__m64 a, __m64 b) {
    __m64 r;
    r.m64_i16[0] = pvl_sat16(a.m64_i32[0]);
    r.m64_i16[1] = pvl_sat16(a.m64_i32[1]);
    r.m64_i16[2] = pvl_sat16(b.m64_i32[0]);
    r.m64_i16[3] = pvl_sat16(b.m64_i32[1]);
    return r;
}
static inline __m64 pvl_m_pshufw(__m64 a, int imm) {
    __m64 r;
    for (int i = 0; i < 4; ++i) {
        const int sel = (imm >> (2 * i)) & 3;
        r.m64_u16[i] = a.m64_u16[sel];
    }
    return r;
}
static inline __m64 pvl_m_psllwi(__m64 a, int count) {
    __m64 r;
    if (count >= 16) {
        r.m64_u64 = 0;
    } else {
        for (int i = 0; i < 4; ++i)
            r.m64_u16[i] = (uint16_t)((uint32_t)a.m64_u16[i] << count);
    }
    return r;
}
static inline __m64 pvl_m_psrlqi(__m64 a, int count) {
    __m64 r;
    r.m64_u64 = count >= 64 ? 0 : (a.m64_u64 >> count);
    return r;
}

static inline int pvl_cvt_round(float value) {
    if (!(value >= -2147483648.0f && value <= 2147483520.0f)) {
        return INT32_MIN;
    }
    return (int)nearbyintf(value);
}
static inline __m64 pvl_mm_cvt_ps2pi(__m128 a) {
    __m64 r;
    r.m64_i32[0] = pvl_cvt_round(a.m128_f32[0]);
    r.m64_i32[1] = pvl_cvt_round(a.m128_f32[1]);
    return r;
}
static inline __m128 pvl_mm_cvt_pi2ps(__m128 a, __m64 b) {
    __m128 r = a;
    r.m128_f32[0] = (float)b.m64_i32[0];
    r.m128_f32[1] = (float)b.m64_i32[1];
    return r;
}
static inline __m128i pvl_mm_cvtsi32_si128(int value) {
    __m128i r;
    r.m128i_i32[0] = value;
    r.m128i_i32[1] = 0;
    r.m128i_i32[2] = 0;
    r.m128i_i32[3] = 0;
    return r;
}
static inline __m128 pvl_mm_castsi128_ps(__m128i a) {
    __m128 r;
    memcpy(&r, &a, sizeof(r));
    return r;
}
static inline __m128 pvl_mm_setzero_ps(void) {
    __m128 r;
    r.m128_u32[0] = 0;
    r.m128_u32[1] = 0;
    r.m128_u32[2] = 0;
    r.m128_u32[3] = 0;
    return r;
}
static inline float pvl_ftz(float v) {
    if (v != 0.0f && fabsf(v) < FLT_MIN) {
        return copysignf(0.0f, v);
    }
    return v;
}
static inline __m128 pvl_mm_add_ps(__m128 a, __m128 b) {
    __m128 r;
    for (int i = 0; i < 4; ++i) r.m128_f32[i] = pvl_ftz(a.m128_f32[i] + b.m128_f32[i]);
    return r;
}
static inline __m128 pvl_mm_sub_ps(__m128 a, __m128 b) {
    __m128 r;
    for (int i = 0; i < 4; ++i) r.m128_f32[i] = pvl_ftz(a.m128_f32[i] - b.m128_f32[i]);
    return r;
}
static inline __m128 pvl_mm_mul_ps(__m128 a, __m128 b) {
    __m128 r;
    for (int i = 0; i < 4; ++i) r.m128_f32[i] = pvl_ftz(a.m128_f32[i] * b.m128_f32[i]);
    return r;
}
static inline __m128 pvl_mm_and_ps(__m128 a, __m128 b) {
    __m128 r;
    for (int i = 0; i < 4; ++i) r.m128_u32[i] = a.m128_u32[i] & b.m128_u32[i];
    return r;
}
static inline __m128 pvl_mm_or_ps(__m128 a, __m128 b) {
    __m128 r;
    for (int i = 0; i < 4; ++i) r.m128_u32[i] = a.m128_u32[i] | b.m128_u32[i];
    return r;
}
static inline __m128 pvl_mm_andnot_ps(__m128 a, __m128 b) {
    __m128 r;
    for (int i = 0; i < 4; ++i) r.m128_u32[i] = (~a.m128_u32[i]) & b.m128_u32[i];
    return r;
}
static inline __m128 pvl_mm_cmplt_ps(__m128 a, __m128 b) {
    __m128 r;
    for (int i = 0; i < 4; ++i) r.m128_u32[i] = a.m128_f32[i] < b.m128_f32[i] ? 0xFFFFFFFFu : 0u;
    return r;
}
static inline __m128 pvl_mm_cmpnle_ps(__m128 a, __m128 b) {
    __m128 r;
    for (int i = 0; i < 4; ++i) r.m128_u32[i] = !(a.m128_f32[i] <= b.m128_f32[i]) ? 0xFFFFFFFFu : 0u;
    return r;
}
static inline __m128 pvl_mm_cmpnlt_ps(__m128 a, __m128 b) {
    __m128 r;
    for (int i = 0; i < 4; ++i) r.m128_u32[i] = !(a.m128_f32[i] < b.m128_f32[i]) ? 0xFFFFFFFFu : 0u;
    return r;
}
static inline __m128 pvl_mm_min_ps(__m128 a, __m128 b) {
    __m128 r;
    for (int i = 0; i < 4; ++i) r.m128_f32[i] = pvl_ftz(a.m128_f32[i] < b.m128_f32[i] ? a.m128_f32[i] : b.m128_f32[i]);
    return r;
}
static inline __m128 pvl_mm_max_ps(__m128 a, __m128 b) {
    __m128 r;
    for (int i = 0; i < 4; ++i) r.m128_f32[i] = pvl_ftz(a.m128_f32[i] > b.m128_f32[i] ? a.m128_f32[i] : b.m128_f32[i]);
    return r;
}
static inline __m128 pvl_mm_shuffle_ps(__m128 a, __m128 b, int imm) {
    const float source[8] = {a.m128_f32[0], a.m128_f32[1], a.m128_f32[2], a.m128_f32[3],
                             b.m128_f32[0], b.m128_f32[1], b.m128_f32[2], b.m128_f32[3]};
    __m128 r;
    r.m128_f32[0] = source[(imm >> 0) & 3];
    r.m128_f32[1] = source[(imm >> 2) & 3];
    r.m128_f32[2] = source[4 + ((imm >> 4) & 3)];
    r.m128_f32[3] = source[4 + ((imm >> 6) & 3)];
    return r;
}
static inline void pvl_mm_stream_ps(float* destination, __m128 value) {
    memcpy(destination, &value, sizeof(value));
}
static inline void pvl_mm_prefetch(const char* address, int locality) {
    (void)address;
    (void)locality;
}
static inline float pvl_mm_lane_f32(__m128 v, int i) { return v.m128_f32[i]; }
static inline uint32_t pvl_mm_lane_u32(__m128 v, int i) { return v.m128_u32[i]; }
static inline int32_t pvl_mm_lane_i32(__m128 v, int i) { return v.m128_i32[i]; }
static inline void pvl_mm_set_i32(__m128* v, int i, int32_t value) {
    v->m128_i32[i] = value;
}
static inline __m128 pvl_mm_loadu_ps(const float* lanes) {
    __m128 r;
    memcpy(&r, lanes, sizeof(r));
    return r;
}
static inline __m128 pvl_mm_loadu_i32x4(const int32_t* lanes) {
    __m128 r;
    memcpy(&r, lanes, sizeof(r));
    return r;
}
#endif
