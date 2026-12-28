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

#if !defined(PVL_FORCE_SCALAR) && \
    (defined(__SSE__) || defined(_M_X64) || \
     (defined(_M_IX86_FP) && _M_IX86_FP >= 1))
#define PVL_NATIVE_X86_SIMD 1
#include <mmintrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#else
#define PVL_NATIVE_X86_SIMD 0
#include <simde/x86/mmx.h>
#include <simde/x86/sse.h>
#include <simde/x86/sse2.h>
typedef simde__m64 pvl_m64;
#define __m128 simde__m128
#define __m128i simde__m128i
#endif

#if PVL_NATIVE_X86_SIMD

#if defined(_MSC_VER) && defined(_M_IX86)
// MSVC x86's native pvl_m64 maps to MMX registers; keep 64-bit SIMD values in a
// GPR/memory union so SSE2 float kernels and scalar x87 code can coexist.
typedef union {
    uint64_t m64_u64;
    int64_t m64_i64;
    float m64_f32[2];
    int32_t m64_i32[2];
    uint16_t m64_u16[4];
    int16_t m64_i16[4];
    uint8_t m64_u8[8];
    int8_t m64_i8[8];
} pvl_m64;
#else
typedef __m64 pvl_m64;
#endif

static inline pvl_m64 pvl_m_from_int(int value) {
    pvl_m64 r;
    uint64_t v = (uint32_t)value;
    memcpy(&r, &v, sizeof(r));
    return r;
}
static inline int pvl_m_to_int(pvl_m64 value) {
    uint32_t u = 0;
    memcpy(&u, &value, sizeof(u));
    return (int)u;
}
#define pvl_mm_cvtsi32_si64(v) pvl_m_from_int((int)(v))
#define pvl_mm_cvtsi64_si32(v) pvl_m_to_int((v))

// On x86/x64 keep 64-bit MMX-style values in SSE2 registers with movq
// load/store helpers instead of zeroing/memcpy'ing through 128-bit stack
// temporaries; the translated kernels call these helpers tens of times per
// rendered sample.
static inline __m128i pvl_m64_to_xmm(pvl_m64 value) {
    uint64_t u = 0;
    memcpy(&u, &value, 8);
    return _mm_loadl_epi64((const __m128i*)&u);
}
static inline pvl_m64 pvl_xmm_to_m64(__m128i value) {
    uint64_t u = 0;
    _mm_storel_epi64((__m128i*)&u, value);
    pvl_m64 r;
    memcpy(&r, &u, 8);
    return r;
}

static inline void pvl_m_empty(void) {}
#define pvl_mm_empty pvl_m_empty
static inline pvl_m64 pvl_m_paddd(pvl_m64 a, pvl_m64 b) {
    return pvl_xmm_to_m64(_mm_add_epi32(pvl_m64_to_xmm(a), pvl_m64_to_xmm(b)));
}
static inline pvl_m64 pvl_m_paddw(pvl_m64 a, pvl_m64 b) {
    return pvl_xmm_to_m64(_mm_add_epi16(pvl_m64_to_xmm(a), pvl_m64_to_xmm(b)));
}
static inline pvl_m64 pvl_m_psubw(pvl_m64 a, pvl_m64 b) {
    return pvl_xmm_to_m64(_mm_sub_epi16(pvl_m64_to_xmm(a), pvl_m64_to_xmm(b)));
}
static inline pvl_m64 pvl_m_paddsw(pvl_m64 a, pvl_m64 b) {
    return pvl_xmm_to_m64(_mm_adds_epi16(pvl_m64_to_xmm(a), pvl_m64_to_xmm(b)));
}
static inline pvl_m64 pvl_m_pand(pvl_m64 a, pvl_m64 b) {
    return pvl_xmm_to_m64(_mm_and_si128(pvl_m64_to_xmm(a), pvl_m64_to_xmm(b)));
}
// MMX packssdw packs two dwords from each 64-bit operand into four words:
// [a0, a1, b0, b1].  _mm_packs_epi32 packs all four dwords of each 128-bit
// operand, so gather the two low words of each half afterwards.
static inline pvl_m64 pvl_m_packssdw(pvl_m64 a, pvl_m64 b) {
    __m128i packed = _mm_packs_epi32(pvl_m64_to_xmm(a), pvl_m64_to_xmm(b));
    return pvl_xmm_to_m64(_mm_shuffle_epi32(packed, _MM_SHUFFLE(3, 2, 2, 0)));
}
static inline pvl_m64 pvl_m_pshufw(pvl_m64 a, int imm) {
    if (imm == 0) {
        return pvl_xmm_to_m64(
            _mm_shufflelo_epi16(pvl_m64_to_xmm(a), 0));
    }
    uint64_t packed = 0;
    memcpy(&packed, &a, sizeof(packed));
    uint16_t in[4], out[4];
    memcpy(in, &packed, sizeof(in));
    for (int i = 0; i < 4; ++i) out[i] = in[(imm >> (2 * i)) & 3];
    memcpy(&packed, out, sizeof(out));
    pvl_m64 r;
    memcpy(&r, &packed, sizeof(r));
    return r;
}
static inline pvl_m64 pvl_m_psllwi(pvl_m64 a, int count) {
    // Variable-count SSE2 shift: matches the scalar helper for count >= 16
    // and avoids requiring a compile-time immediate in the inline wrapper.
    return pvl_xmm_to_m64(
        _mm_sll_epi16(pvl_m64_to_xmm(a), _mm_cvtsi32_si128(count)));
}
static inline pvl_m64 pvl_m_psrlqi(pvl_m64 a, int count) {
    return pvl_xmm_to_m64(
        _mm_srl_epi64(pvl_m64_to_xmm(a), _mm_cvtsi32_si128(count)));
}

static inline pvl_m64 pvl_mm_cvt_ps2pi(__m128 a) {
    __m128i iv = _mm_cvtps_epi32(a);
    return pvl_xmm_to_m64(iv);
}
static inline __m128 pvl_mm_cvt_pi2ps(__m128 a, pvl_m64 b) {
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
    // All call sites use constant immediates; handle the lane patterns the
    // translated kernels emit with the hardware shufps and keep the scalar
    // fallback for any other pattern.
    switch (imm) {
        case 0: return _mm_shuffle_ps(a, b, 0);
        case 14: return _mm_shuffle_ps(a, b, 14);
        case 16: return _mm_shuffle_ps(a, b, 16);
        case 48: return _mm_shuffle_ps(a, b, 48);
        case 68: return _mm_shuffle_ps(a, b, 68);
        case 136: return _mm_shuffle_ps(a, b, 136);
        default: {
            float av[4], bv[4], out[4];
            _mm_storeu_ps(av, a);
            _mm_storeu_ps(bv, b);
            out[0] = av[(imm >> 0) & 3];
            out[1] = av[(imm >> 2) & 3];
            out[2] = bv[(imm >> 4) & 3];
            out[3] = bv[(imm >> 6) & 3];
            return _mm_loadu_ps(out);
        }
    }
}
static inline void pvl_mm_stream_ps(float* destination, __m128 value) {
    // The smoothing/delay state written here is read again on the next
    // rendered frame; non-temporal stores evict it from cache every time.
    _mm_storeu_ps(destination, value);
}
static inline void pvl_mm_prefetch(const char* address, int locality) {
    (void)address;
    (void)locality;
}

static inline uint32_t pvl_mm_lane_u32(__m128 v, int i) {
    const __m128i x = _mm_castps_si128(v);
    switch (i) {
        case 0: return (uint32_t)_mm_cvtsi128_si32(x);
        case 1: return (uint32_t)_mm_cvtsi128_si32(_mm_srli_si128(x, 4));
        case 2: return (uint32_t)_mm_cvtsi128_si32(_mm_srli_si128(x, 8));
        case 3: return (uint32_t)_mm_cvtsi128_si32(_mm_srli_si128(x, 12));
        default: {
            uint32_t lanes[4];
            _mm_storeu_si128((__m128i*)lanes, x);
            return lanes[i & 3];
        }
    }
}
static inline float pvl_mm_lane_f32(__m128 v, int i) {
    const uint32_t bits = pvl_mm_lane_u32(v, i);
    float value;
    memcpy(&value, &bits, sizeof(value));
    return value;
}
static inline int32_t pvl_mm_lane_i32(__m128 v, int i) {
    return (int32_t)pvl_mm_lane_u32(v, i);
}
static inline void pvl_mm_set_i32(__m128* v, int i, int32_t value) {
    __m128i x = _mm_castps_si128(*v);
    __m128i val = _mm_cvtsi32_si128(value);
    __m128i mask = _mm_cvtsi32_si128(-1);
    switch (i) {
        case 0:
            break;
        case 1:
            val = _mm_slli_si128(val, 4);
            mask = _mm_slli_si128(mask, 4);
            break;
        case 2:
            val = _mm_slli_si128(val, 8);
            mask = _mm_slli_si128(mask, 8);
            break;
        case 3:
            val = _mm_slli_si128(val, 12);
            mask = _mm_slli_si128(mask, 12);
            break;
        default: {
            uint32_t lanes[4];
            _mm_storeu_si128((__m128i*)lanes, x);
            lanes[i & 3] = (uint32_t)value;
            x = _mm_loadu_si128((const __m128i*)lanes);
            *v = _mm_castsi128_ps(x);
            return;
        }
    }
    *v = _mm_castsi128_ps(
        _mm_or_si128(_mm_andnot_si128(mask, x), val));
}
static inline __m128 pvl_mm_loadu_ps(const float* lanes) {
    return _mm_loadu_ps(lanes);
}
static inline __m128 pvl_mm_loadu_i32x4(const int32_t* lanes) {
    return _mm_castsi128_ps(
        _mm_loadu_si128((const __m128i*)lanes));
}

#else  /* scalar fallback via SIMDe */
static inline unsigned int pvl_mm_getcsr(void) { return 0u; }
static inline void pvl_mm_setcsr(unsigned int value) { (void)value; }
#define _mm_getcsr pvl_mm_getcsr
#define _mm_setcsr pvl_mm_setcsr

/* The scalar core normally relies on the C floating-point environment to
 * emulate the PVL render section's MXCSR/x87 round-down + FTZ state.  wasm
 * has no dynamic rounding mode (musl's fenv is a no-op), so the one
 * rounding-sensitive conversion path below uses floorf directly. */

static inline pvl_m64 pvl_m_from_int(int value) {
    return simde_mm_cvtsi32_si64(value);
}
static inline int pvl_m_to_int(pvl_m64 value) {
    return simde_mm_cvtsi64_si32(value);
}
#define pvl_mm_cvtsi32_si64(v) pvl_m_from_int((int)(v))
#define pvl_mm_cvtsi64_si32(v) pvl_m_to_int((v))

static inline void pvl_m_empty(void) {}
#define pvl_mm_empty pvl_m_empty

static inline pvl_m64 pvl_m_paddd(pvl_m64 a, pvl_m64 b) {
    return simde_mm_add_pi32(a, b);
}
static inline pvl_m64 pvl_m_paddw(pvl_m64 a, pvl_m64 b) {
    return simde_mm_add_pi16(a, b);
}
static inline pvl_m64 pvl_m_psubw(pvl_m64 a, pvl_m64 b) {
    return simde_mm_sub_pi16(a, b);
}
static inline pvl_m64 pvl_m_paddsw(pvl_m64 a, pvl_m64 b) {
    return simde_mm_adds_pi16(a, b);
}
static inline pvl_m64 pvl_m_pand(pvl_m64 a, pvl_m64 b) {
    return simde_mm_and_si64(a, b);
}
static inline pvl_m64 pvl_m_packssdw(pvl_m64 a, pvl_m64 b) {
    return simde_mm_packs_pi32(a, b);
}
static inline pvl_m64 pvl_m_pshufw(pvl_m64 a, int imm) {
    uint16_t in[4], out[4];
    memcpy(in, &a, sizeof(in));
    for (int i = 0; i < 4; ++i) {
        out[i] = in[(imm >> (2 * i)) & 3];
    }
    pvl_m64 r;
    memcpy(&r, out, sizeof(r));
    return r;
}
static inline pvl_m64 pvl_m_psllwi(pvl_m64 a, int count) {
    return simde_mm_slli_pi16(a, count);
}
static inline pvl_m64 pvl_m_psrlqi(pvl_m64 a, int count) {
    return simde_mm_srli_si64(a, count);
}
static inline pvl_m64 pvl_mm_cvt_ps2pi(__m128 a) {
    simde_float32 lanes[4];
    int32_t packed[2];
    simde_mm_storeu_ps(lanes, a);
    for (int i = 0; i < 2; ++i) {
        // The PVL render section runs with x87/MXCSR round-down; emulate the
        // conversion rounding explicitly instead of relying on fenv, which is
        // a no-op on wasm32.
        float rounded = floorf(lanes[i]);
        if (!(rounded >= -2147483648.0f) || rounded >= 2147483648.0f) {
            packed[i] = INT32_MIN;
        } else {
            packed[i] = (int32_t)rounded;
        }
    }
    pvl_m64 result;
    memcpy(&result, packed, sizeof(result));
    return result;
}
static inline __m128 pvl_mm_cvt_pi2ps(__m128 a, pvl_m64 b) {
    return simde_mm_cvtpi32_ps(a, b);
}
static inline __m128i pvl_mm_cvtsi32_si128(int value) {
    return simde_mm_cvtsi32_si128(value);
}
static inline __m128 pvl_mm_castsi128_ps(__m128i a) {
    return simde_mm_castsi128_ps(a);
}
static inline __m128 pvl_mm_setzero_ps(void) {
    return simde_mm_setzero_ps();
}
static inline __m128 pvl_ftz_m128(__m128 v) {
#if defined(__aarch64__)
    // pvl_generated_b enables FPCR.FZ while rendering, so AArch64 hardware
    // flushes subnormal results without a per-operation fixup.
    return v;
#else
    simde_float32 lanes[4];
    simde_mm_storeu_ps(lanes, v);
    for (int i = 0; i < 4; ++i) {
        if (lanes[i] != 0.0f && fabsf(lanes[i]) < FLT_MIN) {
            lanes[i] = copysignf(0.0f, lanes[i]);
        }
    }
    return simde_mm_loadu_ps(lanes);
#endif
}
static inline __m128 pvl_mm_add_ps(__m128 a, __m128 b) {
    return pvl_ftz_m128(simde_mm_add_ps(a, b));
}
static inline __m128 pvl_mm_sub_ps(__m128 a, __m128 b) {
    return pvl_ftz_m128(simde_mm_sub_ps(a, b));
}
static inline __m128 pvl_mm_mul_ps(__m128 a, __m128 b) {
    return pvl_ftz_m128(simde_mm_mul_ps(a, b));
}
static inline __m128 pvl_mm_and_ps(__m128 a, __m128 b) {
    return simde_mm_and_ps(a, b);
}
static inline __m128 pvl_mm_or_ps(__m128 a, __m128 b) {
    return simde_mm_or_ps(a, b);
}
static inline __m128 pvl_mm_andnot_ps(__m128 a, __m128 b) {
    return simde_mm_andnot_ps(a, b);
}
static inline __m128 pvl_mm_cmplt_ps(__m128 a, __m128 b) {
    return simde_mm_cmplt_ps(a, b);
}
static inline __m128 pvl_mm_cmpnle_ps(__m128 a, __m128 b) {
    // SSE CMPNLEPS is !(a <= b), so it is true for unordered (NaN) inputs.
    // SIMDe implements simde_mm_cmpnle_ps as cmpgt, which returns false for
    // NaN; derive it from the ordered compare instead.
    const __m128 mask = simde_mm_castsi128_ps(simde_mm_set1_epi32(-1));
    return simde_mm_xor_ps(simde_mm_cmple_ps(a, b), mask);
}
static inline __m128 pvl_mm_cmpnlt_ps(__m128 a, __m128 b) {
    // SSE CMPNLTPS is !(a < b), also true for unordered (NaN) inputs.
    const __m128 mask = simde_mm_castsi128_ps(simde_mm_set1_epi32(-1));
    return simde_mm_xor_ps(simde_mm_cmplt_ps(a, b), mask);
}
static inline __m128 pvl_mm_min_ps(__m128 a, __m128 b) {
    return pvl_ftz_m128(simde_mm_min_ps(a, b));
}
static inline __m128 pvl_mm_max_ps(__m128 a, __m128 b) {
    return pvl_ftz_m128(simde_mm_max_ps(a, b));
}
#define pvl_mm_shuffle_ps(a, b, imm) simde_mm_shuffle_ps((a), (b), (imm))
static inline void pvl_mm_stream_ps(float* destination, __m128 value) {
    simde_mm_stream_ps(destination, value);
}
static inline void pvl_mm_prefetch(const char* address, int locality) {
    (void)locality;
#if defined(__GNUC__) || defined(__clang__)
    __builtin_prefetch(address);
#else
    (void)address;
#endif
}
static inline float pvl_mm_lane_f32(__m128 v, int i) {
    float lanes[4];
    simde_mm_storeu_ps(lanes, v);
    return lanes[i];
}
static inline uint32_t pvl_mm_lane_u32(__m128 v, int i) {
    uint32_t lanes[4];
    simde_mm_storeu_si128((__m128i*)lanes, simde_mm_castps_si128(v));
    return lanes[i];
}
static inline int32_t pvl_mm_lane_i32(__m128 v, int i) {
    return (int32_t)pvl_mm_lane_u32(v, i);
}
static inline void pvl_mm_set_i32(__m128* v, int i, int32_t value) {
    uint32_t lanes[4];
    simde_mm_storeu_si128((__m128i*)lanes, simde_mm_castps_si128(*v));
    lanes[i] = (uint32_t)value;
    *v = simde_mm_castsi128_ps(simde_mm_loadu_si128((const __m128i*)lanes));
}
static inline __m128 pvl_mm_loadu_ps(const float* lanes) {
    return simde_mm_loadu_ps(lanes);
}
static inline __m128 pvl_mm_loadu_i32x4(const int32_t* lanes) {
    return simde_mm_castsi128_ps(
        simde_mm_loadu_si128((const __m128i*)lanes));
}
#endif
#define __m64 pvl_m64
