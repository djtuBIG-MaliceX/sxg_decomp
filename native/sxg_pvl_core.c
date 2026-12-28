/* Portable reconstruction of the Win9x PolyVL engine (Sxgpvknl.vxd).
 * Mechanical C translation of the VxD code plus the verified JIT A/B ports.
 * The original image and its relocations are supplied by the caller through
 * pvl_attach_arena()/pvl_apply_relocs(); all engine state stays in the
 * relocated low-32-bit arena.
 */
#include "sxg_pvl_simd.h"
#include "sxg_guest_ptr.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <stdbool.h>
#include <fenv.h>

typedef int BOOL;
typedef __m128 _OWORD;
static inline int abs16(int v) { return v < 0 ? -v : v; }
#ifndef __cdecl
#define __cdecl
#endif

static uint8_t* g_arena;
#if SXG_HIGH_ARENA
#define PVL_GUEST_SIZE 0x00400000u
static uint32_t pvl_guest_base;
static inline void* pvl_host_ptr(uintptr_t value) {
    if (value >= pvl_guest_base &&
        value < (uintptr_t)pvl_guest_base + PVL_GUEST_SIZE) {
        return g_arena + (value - pvl_guest_base);
    }
    return (void*)(value >= SXG_POINTER_TOKEN_BASE &&
                           value < SXG_POINTER_TOKEN_LIMIT
                       ? sxg_pointer_token_decode((uint32_t)value)
                       : (void*)value);
}
static inline uint32_t pvl_guest_ptr(const void* pointer) {
    const uintptr_t value = (uintptr_t)pointer;
    const uintptr_t base = (uintptr_t)g_arena;
    if (value >= base && value < base + PVL_GUEST_SIZE) {
        return (uint32_t)value;
    }
    if (value < 0x100000000ULL) {
        return (uint32_t)value;
    }
    return sxg_pointer_token_encode(pointer);
}
#else
static uint32_t pvl_guest_base;
static inline void* pvl_host_ptr(uintptr_t value) {
    return (void*)(value);
}
static inline uint32_t pvl_guest_ptr(const void* pointer) {
    return (uint32_t)(uintptr_t)pointer;
}
#endif
static uintptr_t pvl_ctx_native;
#define dword_C016CF18 pvl_ctx_native
#define PVL_SET_CTX(p) (pvl_ctx_native = (uintptr_t)(p))
static inline uint32_t pvl_ctx_field32(uintptr_t ctx, uint32_t offset) {
    uint32_t value = 0;
    memcpy(&value, (const void *)(ctx + offset), sizeof(value));
    return value;
}
static inline void* pvl_ctx_field_host(uintptr_t ctx, uint32_t offset) {
    const uint32_t value = pvl_ctx_field32(ctx, offset);
#if SXG_HIGH_ARENA
    return (void *)(ctx + value);
#else
    return (void *)(uintptr_t)value;
#endif
}
static inline void pvl_ctx_field_set(uintptr_t ctx, uint32_t offset,
                                     uintptr_t target) {
#if SXG_HIGH_ARENA
    const uint32_t value = (uint32_t)(target - ctx);
#else
    const uint32_t value = (uint32_t)target;
#endif
    memcpy((void *)(ctx + offset), &value, sizeof(value));
}
static inline void pvl_ctx_field_add(uintptr_t ctx, uint32_t offset,
                                     uint32_t delta) {
    uint32_t value = pvl_ctx_field32(ctx, offset) + delta;
    memcpy((void *)(ctx + offset), &value, sizeof(value));
}
#define A(off) (g_arena + (uint32_t)(off))
#define A32(x) ((uint32_t)(uintptr_t)(x))
static inline uint32_t pvl_arena32(void) { return (uint32_t)(uintptr_t)g_arena; }
static inline uintptr_t pvl_fn_ptr(uint32_t token) {
#if SXG_HIGH_ARENA
    if (token >= SXG_POINTER_TOKEN_BASE && token < SXG_POINTER_TOKEN_LIMIT) {
        return (uintptr_t)sxg_pointer_token_decode(token);
    }
#endif
    return (uintptr_t)token;
}

/* Map the legacy intrinsic spellings used by the generated source onto the
 * portable scalar SIMD helpers. */
#define _m_empty             pvl_mm_empty
#define _m_packssdw          pvl_m_packssdw
#define _m_paddd             pvl_m_paddd
#define _m_paddsw            pvl_m_paddsw
#define _m_paddw             pvl_m_paddw
#define _m_pand              pvl_m_pand
#define _m_pshufw            pvl_m_pshufw
#define _m_psllwi            pvl_m_psllwi
#define _m_psrlqi            pvl_m_psrlqi
#define _m_psubw             pvl_m_psubw
#define _mm_add_ps           pvl_mm_add_ps
#define _mm_and_ps           pvl_mm_and_ps
#define _mm_andnot_ps        pvl_mm_andnot_ps
#define _mm_castsi128_ps     pvl_mm_castsi128_ps
#define _mm_cmplt_ps         pvl_mm_cmplt_ps
#define _mm_cmpnle_ps        pvl_mm_cmpnle_ps
#define _mm_cmpnlt_ps        pvl_mm_cmpnlt_ps
#define _mm_cvt_pi2ps        pvl_mm_cvt_pi2ps
#define _mm_cvt_ps2pi        pvl_mm_cvt_ps2pi
#define _mm_cvtsi32_si128    pvl_mm_cvtsi32_si128
#define _mm_cvtsi32_si64     pvl_mm_cvtsi32_si64
#define _mm_cvtsi64_si32     pvl_mm_cvtsi64_si32
#define _mm_max_ps           pvl_mm_max_ps
#define _mm_min_ps           pvl_mm_min_ps
#define _mm_mul_ps           pvl_mm_mul_ps
#define _mm_or_ps            pvl_mm_or_ps
#define _mm_prefetch         pvl_mm_prefetch
#define _mm_setzero_ps       pvl_mm_setzero_ps
/* _mm_shuffle_ps is not remapped here: on native-SSE hosts SIMDe aliases
 * simde_mm_shuffle_ps to _mm_shuffle_ps, so mapping that name back to
 * pvl_mm_shuffle_ps creates a recursive macro expansion in the scalar build.
 * Call pvl_mm_shuffle_ps directly instead. */
#define _mm_stream_ps        pvl_mm_stream_ps
#define _mm_sub_ps           pvl_mm_sub_ps

uint64_t pvl_rdtsc(void);
static inline uint8_t pvl_inbyte(int port) { (void)port; return 0; }
static inline void pvl_outbyte(int port, uint8_t v) { (void)port; (void)v; }
static inline uint32_t pvl_readeflags(void) { return 0; }
static inline void pvl_writeeflags(uint32_t f) { (void)f; }
static inline uint8_t pvl_readcr0(void) { return 8; }
static inline void pvl_writecr0(uint32_t v) { (void)v; }
static inline void pvl_disable(void) {}
static inline void pvl_enable(void) {}
static inline uint32_t pvl_rotr32(uint32_t v, int n) { return (v >> (n & 31)) | (v << ((32 - n) & 31)); }
static inline uint32_t pvl_rotl32(uint32_t v, int n) { return (v << (n & 31)) | (v >> ((32 - n) & 31)); }
static int pvl_fistp_round(double v) {
    double fl = floor(v);
    double frac = v - fl;
    if (frac > 0.5) fl += 1.0;
    else if (frac == 0.5 && fmod(fl, 2.0) != 0.0) fl += 1.0;
    return (int)fl;
}

/* Portable model of the VxD x87 control word.  Scalar x87 code in the
 * original uses nearest/53-bit at init, and round-down while the render
 * section has installed CW 0x63F.  C scalar arithmetic on x64 uses SSE, so
 * the same rounding direction is applied through the C floating environment.
 * The SSE vector kernels have their own fixed mode (round-down + FTZ) and are
 * emulated explicitly by sxg_pvl_simd.h. */
static uint16_t pvl_c_cw = 0x027F;
static void pvl_apply_cw(uint16_t cw) {
    pvl_c_cw = cw;
    unsigned rc = (uint16_t)(cw >> 10) & 3u;
    int mode = rc == 0u ? FE_TONEAREST : (rc == 1u ? FE_DOWNWARD : (rc == 2u ? FE_UPWARD : FE_TOWARDZERO));
    fesetround(mode);
#if defined(_M_IX86)
    // 32-bit MSVC evaluates scalar float/double code on x87; mirror the
    // VxD's precision/rounding control word as well as the C fenv rounding.
    unsigned short cw_value = cw;
    __asm { fldcw cw_value }
#elif defined(__i386__)
    uint16_t cw_value = cw;
    __asm__ __volatile__("fldcw %0" : : "m"(cw_value));
#endif
}
static unsigned short pvl_get_cw(void) { return (unsigned short)pvl_c_cw; }
static void pvl_set_cw(unsigned short cw) { pvl_apply_cw((uint16_t)cw); }
static void pvl_fpu_reset(void) { pvl_apply_cw(0x037Fu); }

/* Scalar double math on x86-64 uses SSE and therefore follows MXCSR, not the
 * x87 control word.  The translated voice model temporarily switches to
 * round-to-nearest for x87-equivalent partial computations; do that with a
 * direct MXCSR swap instead of fegetround()/fesetround() PLT calls (the
 * model runs this twice per rendered sample).  32-bit x86 keeps the fenv
 * path because its scalar code still evaluates on x87. */
#if defined(__aarch64__)
static inline uint64_t pvl_get_fpcr(void) {
    uint64_t value;
    __asm__ __volatile__("mrs %0, fpcr" : "=r"(value));
    return value;
}
static inline void pvl_set_fpcr(uint64_t value) {
    __asm__ __volatile__("msr fpcr, %0" : : "r"(value));
}
#define PVL_FPCR_RMODE_MASK ((uint64_t)3 << 22)
#define PVL_FPCR_FZ_BIT ((uint64_t)1 << 24)
#endif
static inline unsigned int pvl_fenv_begin_nearest(void) {
#if PVL_NATIVE_X86_SIMD && (defined(_M_X64) || defined(__x86_64__))
    unsigned int old = _mm_getcsr();
    _mm_setcsr(old & ~0x6000u);
    return old;
#elif defined(__aarch64__)
    const uint64_t old = pvl_get_fpcr();
    pvl_set_fpcr(old & ~PVL_FPCR_RMODE_MASK);
    return (unsigned int)old;
#else
    int old = fegetround();
    fesetround(FE_TONEAREST);
    return (unsigned int)old;
#endif
}
static inline void pvl_fenv_end(unsigned int saved) {
#if PVL_NATIVE_X86_SIMD && (defined(_M_X64) || defined(__x86_64__))
    _mm_setcsr(saved);
#elif defined(__aarch64__)
    pvl_set_fpcr((uint64_t)saved);
#else
    fesetround((int)saved);
#endif
}
static float pvl_scalar_sum4_mul_nearest(__m128 v, float scale) {
    unsigned int old = pvl_fenv_begin_nearest();
    float r = (pvl_mm_lane_f32(v,3) + pvl_mm_lane_f32(v,0) + pvl_mm_lane_f32(v,1) + pvl_mm_lane_f32(v,2)) * scale;
    pvl_fenv_end(old);
    return r;
}

uint32_t pvl_low_function_thunk(void* fn);
unsigned int pvl_generated_a(void);

#define LOBYTE(x) (*((uint8_t*)(void*)&(x)))
#define HIBYTE(x) (*((uint8_t*)(void*)&(x) + sizeof(x) - 1))
#define LOWORD(x) (*((uint16_t*)(void*)&(x)))
#define HIWORD(x) (*((uint16_t*)(void*)&(x) + 1))
#define BYTE1(x) (*((uint8_t*)(void*)&(x) + 1))
#define BYTE2(x) (*((uint8_t*)(void*)&(x) + 2))
#define BYTE3(x) (*((uint8_t*)(void*)&(x) + 3))
#define BYTE4(x) (*((uint8_t*)(void*)&(x) + 4))
#define SLOBYTE(x) ((int8_t)(x))
#define SHIBYTE(x) ((int8_t)((uint64_t)(x) >> (8 * (sizeof(x) - 1))))
#define SBYTE1(x) ((int8_t)((uint32_t)(x) >> 8))
#define SBYTE2(x) ((int8_t)((uint32_t)(x) >> 16))
#define SBYTE3(x) ((int8_t)((uint32_t)(x) >> 24))
#define SBYTE4(x) ((int8_t)((uint64_t)(x) >> 32))
#define SWORD1(x) ((int16_t)((uint32_t)(x) >> 16))
#define SWORD2(x) ((int16_t)((uint32_t)(x) >> 32))
#define SHIWORD(x) ((int16_t)((uint32_t)(x) >> 16))
#define SLOWORD(x) ((int16_t)((uint32_t)(x) & 0xFFFFu))
#define SLODWORD(x) ((int32_t)(x))
#define SHIDWORD(x) ((int32_t)((uint64_t)(x) >> 32))
#define LODWORD(x) (*((uint32_t*)(void*)&(x)))
#define HIDWORD(x) (*((uint32_t*)(void*)&(x) + 1))
#define HIDWORD128(x) (*((uint32_t*)(void*)&(x) + 3))
#define WORD1(x) (*((uint16_t*)(void*)&(x)))
#define WORD2(x) (*((uint16_t*)(void*)&(x) + 1))
#define COERCE_FLOAT(x) pvl_coerce_float((uint32_t)(x))
static inline float pvl_coerce_float(uint32_t v) { float f; memcpy(&f, &v, 4); return f; }
#define __FSCALE__(x,y) ldexp((double)(x),(int)(y))
#define __PAIR64__(hi,lo) (((uint64_t)(uint32_t)(hi) << 32) | (uint32_t)(lo))
#define JUMPOUT(x) do {} while (0)
#define pvl_cvt_pi32ps(m) _mm_cvt_pi2ps(_mm_setzero_ps(), (m))
static inline __m64 pvl_m64_from_u64(uint64_t v) { __m64 m; memcpy(&m, &v, 8); return m; }
static inline uint64_t pvl_m64_to_u64(__m64 m) { uint64_t v; memcpy(&v, &m, 8); return v; }
static inline __m128 pvl_cvtsi32_si128_ps(int v) { return _mm_castsi128_ps(_mm_cvtsi32_si128(v)); }
static inline __m128 pvl_xmm_movss(unsigned int v) { return pvl_cvtsi32_si128_ps((int)v); }
static inline __m128 pvl_xmm_u32(uint32_t v) {
    __m128i q = _mm_cvtsi32_si128((int)v);
    __m128 f = _mm_castsi128_ps(q);
    return pvl_mm_shuffle_ps(f, f, 0);
}
#define MK_FP(seg,off) ((void*)0)
#define __CFADD__(a,b) 0


#define asc_C0095C80 ((char*)A(0x95c80u))
#define asc_C00E8388 ((char*)A(0xe8388u))
#define asc_C00F3510 ((char*)A(0xf3510u))
#define byte_C009AC48 (*((int8_t(*)[1])A(0x9ac48u)))
#define byte_C009AC49 (*((int8_t(*)[1])A(0x9ac49u)))
#define byte_C009B4FF (*((int8_t(*)[1])A(0x9b4ffu)))
#define byte_C009B500 (*((int8_t(*)[1])A(0x9b500u)))
#define byte_C009BAF1 (*((int8_t(*)[1])A(0x9baf1u)))
#define byte_C009BAF5 (*((int8_t(*)[1])A(0x9baf5u)))
#define byte_C009BC53 (*((int8_t(*)[1])A(0x9bc53u)))
#define byte_C00E6260 (*((int8_t(*)[1])A(0xe6260u)))
#define byte_C00E6268 (*((uint8_t(*)[1])A(0xe6268u)))
#define byte_C00E6288 (*((int8_t(*)[1])A(0xe6288u)))
#define byte_C00E6308 (*((int8_t(*)[1])A(0xe6308u)))
#define byte_C00E6388 (*((int8_t(*)[1])A(0xe6388u)))
#define byte_C00E6880 (*((int8_t(*)[1])A(0xe6880u)))
#define byte_C00E6910 (*((int8_t(*)[1])A(0xe6910u)))
#define byte_C00E6911 (*((int8_t(*)[1])A(0xe6911u)))
#define byte_C00E6990 (*((int8_t(*)[1])A(0xe6990u)))
#define byte_C00E69D0 (*((int8_t(*)[1])A(0xe69d0u)))
#define byte_C00E69D1 (*((int8_t(*)[1])A(0xe69d1u)))
#define byte_C00E69D2 (*((int8_t(*)[1])A(0xe69d2u)))
#define byte_C00E6A90 (*((int8_t(*)[1])A(0xe6a90u)))
#define byte_C00E6A91 (*((int8_t(*)[1])A(0xe6a91u)))
#define byte_C00E6AA0 (*((int8_t(*)[1])A(0xe6aa0u)))
#define byte_C00E6AA1 (*((int8_t(*)[1])A(0xe6aa1u)))
#define byte_C00E6CE8 (*((int8_t(*)[1])A(0xe6ce8u)))
#define byte_C00E6CE9 (*((int8_t(*)[1])A(0xe6ce9u)))
#define byte_C00E6D18 (*((int8_t(*)[1])A(0xe6d18u)))
#define byte_C00E6D19 (*((int8_t(*)[1])A(0xe6d19u)))
#define byte_C00E6D38 (*((int8_t(*)[1])A(0xe6d38u)))
#define byte_C00E6D39 (*((int8_t(*)[1])A(0xe6d39u)))
#define byte_C00E6D58 (*((int8_t(*)[1])A(0xe6d58u)))
#define byte_C00E6D59 (*((int8_t(*)[1])A(0xe6d59u)))
#define byte_C00E7AE0 (*((int8_t(*)[1])A(0xe7ae0u)))
#define byte_C00E7AE1 (*((int8_t(*)[1])A(0xe7ae1u)))
#define byte_C00E7AE2 (*((int8_t(*)[1])A(0xe7ae2u)))
#define byte_C00E8220 (*((int8_t(*)[1])A(0xe8220u)))
#define byte_C00E8230 (*((uint8_t(*)[1])A(0xe8230u)))
#define byte_C00E8268 (*((int8_t(*)[1])A(0xe8268u)))
#define byte_C00E82B8 (*((int8_t(*)[1])A(0xe82b8u)))
#define byte_C00E82D0 (*((int8_t(*)[1])A(0xe82d0u)))
#define byte_C00E82E0 (*((uint8_t(*)[1])A(0xe82e0u)))
#define byte_C00E8310 (*((int8_t(*)[1])A(0xe8310u)))
#define byte_C00E8318 (*((int8_t(*)[1])A(0xe8318u)))
#define byte_C00E8340 (*((int8_t(*)[1])A(0xe8340u)))
#define byte_C00E8350 (*((int8_t(*)[1])A(0xe8350u)))
#define byte_C00E86C8 (*((int8_t(*)[1])A(0xe86c8u)))
#define byte_C00EAC68 (*((int8_t(*)[1])A(0xeac68u)))
#define byte_C00EBFA8 (*((uint8_t(*)[1])A(0xebfa8u)))
#define byte_C00EECE8 (*((int8_t(*)[1])A(0xeece8u)))
#define byte_C00F2FBC (*((int8_t(*)[1])A(0xf2fbcu)))
#define byte_C00F31C0 (*((int8_t*)A(0xf31c0u)))
#define byte_C00F31DB (*((uint8_t*)A(0xf31dbu)))
#define byte_C00F31E8 (*((int8_t(*)[1])A(0xf31e8u)))
#define byte_C00F31F8 (*((int8_t(*)[1])A(0xf31f8u)))
#define byte_C00F31FA (*((uint8_t*)A(0xf31fau)))
#define byte_C00F31FC (*((uint8_t*)A(0xf31fcu)))
#define byte_C00F3268 (*((int8_t(*)[1])A(0xf3268u)))
#define byte_C00F3920 (*((int8_t(*)[1])A(0xf3920u)))
#define byte_C00F3921 (*((int8_t(*)[1])A(0xf3921u)))
#define byte_C00F3940 (*((int8_t(*)[1])A(0xf3940u)))
#define byte_C00F39C0 (*((int8_t(*)[1])A(0xf39c0u)))
#define byte_C00F39C1 (*((int8_t(*)[1])A(0xf39c1u)))
#define byte_C00F39D8 (*((int8_t(*)[1])A(0xf39d8u)))
#define byte_C00F3A58 (*((int8_t(*)[1])A(0xf3a58u)))
#define byte_C00F3A59 (*((int8_t(*)[1])A(0xf3a59u)))
#define byte_C00F3AB8 (*((int8_t*)A(0xf3ab8u)))
#define byte_C00F3AF8 (*((uint8_t*)A(0xf3af8u)))
#define byte_C00F3B40 (*((int8_t(*)[1])A(0xf3b40u)))
#define byte_C00F3C0D (*((uint8_t*)A(0xf3c0du)))
#define byte_C00F3C0E (*((uint8_t*)A(0xf3c0eu)))
#define byte_C00F3C0F (*((uint8_t*)A(0xf3c0fu)))
#define byte_C00F3C10 (*((uint8_t*)A(0xf3c10u)))
#define byte_C00F3C11 (*((uint8_t*)A(0xf3c11u)))
#define byte_C00F3C12 (*((uint8_t*)A(0xf3c12u)))
#define byte_C00F3C13 (*((uint8_t*)A(0xf3c13u)))
#define byte_C00F3C14 (*((uint8_t*)A(0xf3c14u)))
#define byte_C00F3C5A (*((uint8_t*)A(0xf3c5au)))
#define byte_C00F3C5B (*((uint8_t*)A(0xf3c5bu)))
#define byte_C00F3C5C (*((uint8_t*)A(0xf3c5cu)))
#define byte_C00F3C5D (*((uint8_t*)A(0xf3c5du)))
#define byte_C00F3C61 (*((uint8_t*)A(0xf3c61u)))
#define byte_C00F3C62 (*((uint8_t*)A(0xf3c62u)))
#define byte_C00F3C63 (*((uint8_t*)A(0xf3c63u)))
#define byte_C00F3C7F (*((uint8_t*)A(0xf3c7fu)))
#define byte_C00F3C80 (*((uint8_t*)A(0xf3c80u)))
#define byte_C00F3C81 (*((uint8_t*)A(0xf3c81u)))
#define byte_C00F3C82 (*((uint8_t*)A(0xf3c82u)))
#define byte_C00F3CF4 (*((int8_t(*)[1])A(0xf3cf4u)))
#define byte_C00F4638 (*((int8_t(*)[1])A(0xf4638u)))
#define byte_C00F4660 (*((int8_t(*)[1])A(0xf4660u)))
#define byte_C00F5860 (*((int8_t(*)[1])A(0xf5860u)))
#define byte_C00F5868 (*((int8_t(*)[1])A(0xf5868u)))
#define byte_C00F5908 (*((int8_t(*)[1])A(0xf5908u)))
#define byte_C00F5909 (*((int8_t(*)[1])A(0xf5909u)))
#define byte_C01595B8 (*((uint8_t*)A(0x1595b8u)))
#define byte_C015971C (*((uint8_t*)A(0x15971cu)))
#define byte_C018638E (*((uint8_t(*)[1])A(0x18638eu)))
#define byte_C0187698 (*((uint8_t(*)[1])A(0x187698u)))
#define byte_C018E5BD (*((uint8_t(*)[1])A(0x18e5bdu)))
#define byte_C01A09F3 (*((uint8_t(*)[1])A(0x1a09f3u)))
#define byte_C01A0B03 (*((uint8_t(*)[1])A(0x1a0b03u)))
#define byte_C01A0D63 (*((uint8_t(*)[1])A(0x1a0d63u)))
#define byte_C01A0FB3 (*((uint8_t(*)[1])A(0x1a0fb3u)))
#define byte_C01A10E3 (*((uint8_t(*)[1])A(0x1a10e3u)))
#define byte_C01A1363 (*((uint8_t(*)[1])A(0x1a1363u)))
#define byte_C01A164D (*((uint8_t(*)[1])A(0x1a164du)))
#define byte_C01A17CD (*((uint8_t(*)[1])A(0x1a17cdu)))
#define byte_C01A1A9D (*((uint8_t(*)[1])A(0x1a1a9du)))
#define byte_C01A6B4D (*((uint8_t(*)[1])A(0x1a6b4du)))
#define dbl_C0095830 (*((double*)A(0x95830u)))
#define dbl_C0095838 (*((double*)A(0x95838u)))
#define dbl_C0095840 (*((double*)A(0x95840u)))
#define dbl_C0095848 (*((double*)A(0x95848u)))
#define dbl_C016CFB0 (*((double*)A(0x16cfb0u)))
#define dbl_C016CFB8 (*((double*)A(0x16cfb8u)))
#define dword_C0000000 (*((uint32_t(*)[1])A(0x0u)))
#define dword_C0000070 (*((uint32_t(*)[1])A(0x70u)))
#define dword_C0001774 (*((uint32_t(*)[1])A(0x1774u)))
#define dword_C0001778 (*((uint32_t(*)[1])A(0x1778u)))
#define dword_C004AAC0 (*((uint32_t(*)[1])A(0x4aac0u)))
#define dword_C004AB44 (*((uint32_t*)A(0x4ab44u)))
#define dword_C0095690 (*((uint32_t*)A(0x95690u)))
#define dword_C0095A10 (*((uint32_t*)A(0x95a10u)))
#define dword_C0095C60 (*((uint32_t*)A(0x95c60u)))
#define dword_C0095EC8 (*((uint32_t*)A(0x95ec8u)))
#define dword_C0095ECC (*((uint32_t*)A(0x95eccu)))
#define dword_C0095ED4 (*((uint32_t*)A(0x95ed4u)))
#define dword_C0095EE0 (*((uint32_t(*)[1])A(0x95ee0u)))
#define dword_C0095EF0 (*((uint32_t(*)[1])A(0x95ef0u)))
#define dword_C0095EFC (*((uint32_t*)A(0x95efcu)))
#define dword_C0095F00 (*((uint32_t*)A(0x95f00u)))
#define dword_C0095F04 (*((uint32_t*)A(0x95f04u)))
#define dword_C0095F08 (*((uint32_t*)A(0x95f08u)))
#define dword_C0095F10 ((uint32_t*)A(0x95f10u))
#define dword_C009B504 (*((uint32_t*)A(0x9b504u)))
#define dword_C009BC54 (*((uint32_t*)A(0x9bc54u)))
#define dword_C00E4234 (*((uint32_t*)A(0xe4234u)))
#define dword_C00E4238 (*((uint32_t*)A(0xe4238u)))
#define dword_C00E423C (*((uint32_t*)A(0xe423cu)))
#define dword_C00E4240 (*((uint32_t*)A(0xe4240u)))
#define dword_C00E4244 (*((uint32_t*)A(0xe4244u)))
#define dword_C00E4248 (*((uint32_t(*)[1])A(0xe4248u)))
#define dword_C00E6248 (*((uint32_t*)A(0xe6248u)))
#define dword_C00E624C (*((uint32_t*)A(0xe624cu)))
#define dword_C00E6250 (*((uint32_t*)A(0xe6250u)))
#define dword_C00E6254 (*((uint32_t*)A(0xe6254u)))
#define dword_C00E6258 (*((uint32_t*)A(0xe6258u)))
#define dword_C00E6278 (*((uint32_t*)A(0xe6278u)))
#define dword_C00E627C (*((uint32_t*)A(0xe627cu)))
#define dword_C00E6280 (*((uint32_t*)A(0xe6280u)))
#define dword_C00E6408 (*((uint32_t(*)[1])A(0xe6408u)))
#define dword_C00E6428 (*((uint32_t(*)[1])A(0xe6428u)))
#define dword_C00E6828 (*((uint32_t*)A(0xe6828u)))
#define dword_C00E682C (*((uint32_t*)A(0xe682cu)))
#define dword_C00E6830 (*((uint32_t*)A(0xe6830u)))
#define dword_C00E6834 (*((uint32_t*)A(0xe6834u)))
#define dword_C00E6848 (*((uint32_t*)A(0xe6848u)))
#define dword_C00E6850 (*((uint32_t*)A(0xe6850u)))
#define dword_C00E6860 (*((uint32_t(*)[1])A(0xe6860u)))
#define dword_C00E6870 (*((uint32_t(*)[1])A(0xe6870u)))
#define dword_C00E7290 (*((uint32_t*)A(0xe7290u)))
#define dword_C00E7298 (*((uint32_t*)A(0xe7298u)))
#define dword_C00E72A8 (*((uint32_t(*)[1])A(0xe72a8u)))
#define dword_C00E72B8 (*((uint32_t(*)[1])A(0xe72b8u)))
#define dword_C00E7C78 (*((uint32_t*)A(0xe7c78u)))
#define dword_C00E7C80 (*((uint32_t*)A(0xe7c80u)))
#define dword_C00E7C90 (*((uint32_t(*)[1])A(0xe7c90u)))
#define dword_C00E7CA0 (*((uint32_t(*)[1])A(0xe7ca0u)))
#define dword_C00E9DB0 (*((uint32_t*)A(0xe9db0u)))
#define dword_C00E9DB8 (*((uint32_t*)A(0xe9db8u)))
#define dword_C00E9DE8 (*((uint32_t*)A(0xe9de8u)))
#define dword_C00E9DF0 (*((uint32_t*)A(0xe9df0u)))
#define dword_C00EBFE8 (*((uint32_t(*)[1])A(0xebfe8u)))
#define dword_C00EC2E8 (*((uint32_t(*)[1])A(0xec2e8u)))
#define dword_C00ED6E8 (*((uint32_t(*)[1])A(0xed6e8u)))
#define dword_C00EEAE8 (*((uint32_t(*)[1])A(0xeeae8u)))
#define dword_C00F2088 (*((uint32_t(*)[1])A(0xf2088u)))
#define dword_C00F20B4 (*((uint32_t*)A(0xf20b4u)))
#define dword_C00F20B8 (*((uint32_t*)A(0xf20b8u)))
#define dword_C00F20BC (*((uint32_t*)A(0xf20bcu)))
#define dword_C00F20C0 (*((uint32_t*)A(0xf20c0u)))
#define dword_C00F20C4 (*((uint32_t*)A(0xf20c4u)))
#define dword_C00F20C8 (*((uint32_t*)A(0xf20c8u)))
#define dword_C00F2170 (*((uint32_t(*)[1])A(0xf2170u)))
#define dword_C00F2F80 (*((uint32_t*)A(0xf2f80u)))
#define dword_C00F2F88 (*((uint32_t*)A(0xf2f88u)))
#define dword_C00F2F98 (*((uint32_t(*)[1])A(0xf2f98u)))
#define dword_C00F2FA8 (*((uint32_t(*)[1])A(0xf2fa8u)))
#define dword_C00F3288 (*((uint32_t(*)[1])A(0xf3288u)))
#define dword_C00F32F0 (*((uint32_t(*)[1])A(0xf32f0u)))
#define dword_C00F3388 (*((uint32_t*)A(0xf3388u)))
#define dword_C00F3398 (*((uint32_t(*)[1])A(0xf3398u)))
#define dword_C00F3408 (*((uint32_t(*)[1])A(0xf3408u)))
#define dword_C00F3420 (*((uint32_t(*)[1])A(0xf3420u)))
#define dword_C00F3438 (*((uint32_t(*)[1])A(0xf3438u)))
#define dword_C00F3450 (*((uint32_t(*)[1])A(0xf3450u)))
#define dword_C00F3468 (*((uint32_t(*)[1])A(0xf3468u)))
#define dword_C00F3480 (*((uint32_t(*)[1])A(0xf3480u)))
#define dword_C00F3498 (*((uint32_t(*)[1])A(0xf3498u)))
#define dword_C00F34B0 (*((uint32_t(*)[1])A(0xf34b0u)))
#define dword_C00F34C8 (*((uint32_t(*)[1])A(0xf34c8u)))
#define dword_C00F34E0 (*((uint32_t(*)[1])A(0xf34e0u)))
#define dword_C00F34F8 (*((uint32_t(*)[1])A(0xf34f8u)))
#define dword_C00F3BC0 (*((uint32_t(*)[1])A(0xf3bc0u)))
#define dword_C00F3BF8 (*((uint32_t(*)[1])A(0xf3bf8u)))
#define dword_C00F3C68 (*((uint32_t(*)[1])A(0xf3c68u)))
#define dword_C00F3C88 (*((uint32_t(*)[1])A(0xf3c88u)))
#define dword_C00F4358 (*((uint32_t*)A(0xf4358u)))
#define dword_C00F5D68 (*((uint32_t(*)[1])A(0xf5d68u)))
#define dword_C00F6B70 (*((uint32_t(*)[1])A(0xf6b70u)))
#define dword_C00F7978 (*((uint32_t(*)[1])A(0xf7978u)))
#define dword_C0159598 (*((uint32_t*)A(0x159598u)))
#define dword_C01595A0 (*((uint32_t*)A(0x1595a0u)))
#define dword_C01595A4 (*((uint32_t*)A(0x1595a4u)))
#define dword_C01595A8 (*((uint32_t*)A(0x1595a8u)))
#define dword_C01595AC (*((uint32_t*)A(0x1595acu)))
#define dword_C01595B0 (*((uint32_t*)A(0x1595b0u)))
#define dword_C01595B4 (*((uint32_t*)A(0x1595b4u)))
#define dword_C0159638 (*((uint32_t*)A(0x159638u)))
#define dword_C0159640 (*((uint32_t*)A(0x159640u)))
#define dword_C0159644 (*((uint32_t*)A(0x159644u)))
#define dword_C015964C (*((uint32_t*)A(0x15964cu)))
#define dword_C0159650 ((uint32_t)(uintptr_t)A(0x159650u))
#define dword_C01596BC (*((uint32_t*)A(0x1596bcu)))
#define dword_C01596C0 ((uint32_t)(uintptr_t)A(0x1596c0u))
#define dword_C0159724 (*((uint32_t*)A(0x159724u)))
#define dword_C0159728 (*((uint32_t*)A(0x159728u)))
#define dword_C015972C (*((uint32_t*)A(0x15972cu)))
#define dword_C0159730 (*((uint32_t*)A(0x159730u)))
#define dword_C015973C (*((uint32_t*)A(0x15973cu)))
#define dword_C0159740 (*((uint32_t*)A(0x159740u)))
#define dword_C0159744 (*((uint32_t(*)[1])A(0x159744u)))
#define dword_C0159764 (*((uint32_t*)A(0x159764u)))
#define dword_C015976C (*((uint32_t*)A(0x15976cu)))
#define dword_C0159770 (*((uint32_t*)A(0x159770u)))
#define dword_C0159774 (*((uint32_t*)A(0x159774u)))
#define dword_C0159778 (*((uint32_t*)A(0x159778u)))
#define dword_C015977C (*((uint32_t*)A(0x15977cu)))
#define dword_C0159780 (*((uint32_t*)A(0x159780u)))
#define dword_C0159784 (*((uint32_t*)A(0x159784u)))
#define dword_C0159788 (*((uint32_t*)A(0x159788u)))
#define dword_C015A794 (*((uint32_t(*)[40])A(0x15a794u)))
#define dword_C015A834 (*((uint32_t*)A(0x15a834u)))
#define dword_C015A860 (*((uint32_t*)A(0x15a860u)))
#define dword_C015A864 (*((uint32_t*)A(0x15a864u)))
#define dword_C015A868 (*((uint32_t(*)[1])A(0x15a868u)))
#define dword_C015C490 (*((uint32_t(*)[1])A(0x15c490u)))
#define dword_C016CF30 (*((uint32_t*)A(0x16cf30u)))
#define dword_C016D196 (*((uint32_t*)A(0x16d196u)))
#define dword_C016D19A (*((uint32_t*)A(0x16d19au)))
#define dword_C016D19E (*((uint32_t*)A(0x16d19eu)))
#define dword_C016D1A4 (*((uint32_t*)A(0x16d1a4u)))
#define dword_C016D26A (*((uint32_t*)A(0x16d26au)))
#define dword_C016D2D0 (*((uint32_t(*)[1])A(0x16d2d0u)))
#define dword_C01A6B2C (*((uint32_t(*)[1])A(0x1a6b2cu)))
#define dword_C01A6B88 (*((uint32_t(*)[1])A(0x1a6b88u)))
#define dword_C01A9F0C ((uint32_t)(uintptr_t)A(0x1a9f0cu))
#define dword_C01AA734 (*((uint32_t(*)[1])A(0x1aa734u)))
#define dword_C01AA784 ((uint32_t)(uintptr_t)A(0x1aa784u))
#define dword_C01AB874 (*((uint32_t(*)[1])A(0x1ab874u)))
#define dword_C01AD004 (*((uint32_t(*)[1])A(0x1ad004u)))
#define flt_C0095CD0 (*((float*)A(0x95cd0u)))
#define flt_C0095D10 (*((float*)A(0x95d10u)))
#define flt_C0095D14 (*((float*)A(0x95d14u)))
#define flt_C0095D1C (*((float*)A(0x95d1cu)))
#define flt_C016CF70 (*((float*)A(0x16cf70u)))
#define flt_C016CFD0 (*((float*)A(0x16cfd0u)))
#define flt_C016D070 (*((float*)A(0x16d070u)))
#define flt_C016D074 (*((float*)A(0x16d074u)))
#define funcs_C017B462 (*((uint32_t(*)[1])A(0xe72d0u)))
#define funcs_C017B490 (*((uint32_t(*)[1])A(0xe72c8u)))
#define loc_C01963D0 (*(uint8_t*)A(0x1963d0u))
#define off_C0095EDC (*((uint32_t*)A(0x95edcu)))
static int (*pvl_off_C00E4230)[16384];
#define off_C00E4230 pvl_off_C00E4230
#define PVL_T9921 ((uint8_t *)pvl_host_ptr((uint32_t)(*off_C00E4230)[9921]))
#define off_C00E6858 (*((uint32_t*)A(0xe6858u)))
#define off_C00E6888 (*((uint32_t(*)[1])A(0xe6888u)))
#define off_C00E72A0 (*((uint32_t*)A(0xe72a0u)))
#define off_C00E7C88 (*((uint32_t*)A(0xe7c88u)))
#define off_C00E8AB8 (*((uint32_t(*)[1])A(0xe8ab8u)))
#define off_C00E9DC0 (*((uint32_t*)A(0xe9dc0u)))
#define off_C00E9DF8 (*((uint32_t*)A(0xe9df8u)))
#define off_C00F20CC ((uint32_t (*)[1])(uintptr_t)*(uint32_t*)A(0xf20ccu))
#define off_C00F2F90 (*((uint32_t*)A(0xf2f90u)))
#define off_C015963C (*((uint32_t*)A(0x15963cu)))
#define off_C0159648 (*((uint32_t*)A(0x159648u)))
#define off_C01596B8 (*((uint32_t*)A(0x1596b8u)))
#define off_C0159768 (*((uint32_t*)A(0x159768u)))
#define off_C01A711D ((uint32_t)(uintptr_t)A(0x1a711du))
#define off_C01A72A5 ((uint32_t)(uintptr_t)A(0x1a72a5u))
#define qword_C016CF1C (*((uint64_t*)A(0x16cf1cu)))
#define qword_C016CF24 (*((uint64_t*)A(0x16cf24u)))
#define unk_C00F40C8 ((uint8_t*)A(0xf40c8u))
#define word_C00E6D60 (*((int16_t(*)[1])A(0xe6d60u)))
#define word_C00E6D62 (*((int16_t(*)[1])A(0xe6d62u)))
#define word_C00E7068 (*((int16_t(*)[1])A(0xe7068u)))
#define word_C00E706A (*((int16_t(*)[1])A(0xe706au)))
#define word_C00E706C (*((int16_t(*)[1])A(0xe706cu)))
#define word_C00E706E (*((int16_t(*)[1])A(0xe706eu)))
#define word_C00E7AE4 (*((int16_t(*)[1])A(0xe7ae4u)))
#define word_C00E7AE6 (*((int16_t(*)[1])A(0xe7ae6u)))
#define word_C00E7B58 (*((int16_t(*)[1])A(0xe7b58u)))
#define word_C00E8B50 (*((int16_t(*)[1])A(0xe8b50u)))
#define word_C00E8B52 (*((int16_t(*)[1])A(0xe8b52u)))
#define word_C00E8BB0 (*((int16_t(*)[1])A(0xe8bb0u)))
#define word_C00E93B0 (*((int16_t(*)[1])A(0xe93b0u)))
#define word_C00E9BB0 (*((int16_t(*)[1])A(0xe9bb0u)))
#define word_C00E9CAE (*((int16_t(*)[1])A(0xe9caeu)))
#define word_C00E9CB0 (*((int16_t(*)[1])A(0xe9cb0u)))
#define word_C00E9D30 (*((int16_t(*)[1])A(0xe9d30u)))
#define word_C00EA020 (*((int16_t(*)[1])A(0xea020u)))
#define word_C00EA1B8 (*((int16_t(*)[1])A(0xea1b8u)))
#define word_C00EBC68 (*((int16_t(*)[1])A(0xebc68u)))
#define word_C00EBD68 (*((int16_t(*)[1])A(0xebd68u)))
#define word_C00EBDE8 (*((int16_t(*)[1])A(0xebde8u)))
#define word_C00EBEE8 (*((int16_t(*)[1])A(0xebee8u)))
#define word_C00EC1E8 (*((int16_t(*)[1])A(0xec1e8u)))
#define word_C00EED68 (*((int16_t(*)[1])A(0xeed68u)))
#define word_C00F1E68 (*((int16_t(*)[1])A(0xf1e68u)))
#define word_C00F1F68 (*((int16_t(*)[1])A(0xf1f68u)))
#define word_C00F20D0 (*((int16_t(*)[1])A(0xf20d0u)))
#define word_C00F2FB8 (*((int16_t(*)[1])A(0xf2fb8u)))
#define word_C00F2FBA (*((int16_t(*)[1])A(0xf2fbau)))
#define word_C00F3CF0 (*((int16_t(*)[1])A(0xf3cf0u)))
#define word_C00F3CF2 (*((int16_t(*)[1])A(0xf3cf2u)))
#define word_C016D1AA (*((uint16_t(*)[1])A(0x16d1aau)))
#define xmmword_C0000050 (*((__m128*)A(0x50u)))
#define xmmword_C0000060 (*((__m128*)A(0x60u)))
#define xmmword_C0001790 (*((__m128*)A(0x1790u)))
#define xmmword_C0095650 (*((__m128*)A(0x95650u)))
#define xmmword_C0095660 (*((__m128*)A(0x95660u)))
#define xmmword_C0095670 (*((__m128*)A(0x95670u)))
#define xmmword_C0095680 (*((__m128*)A(0x95680u)))
#define xmmword_C00956E0 (*((__m128*)A(0x956e0u)))
#define xmmword_C00956F0 (*((__m128*)A(0x956f0u)))
#define xmmword_C0095700 (*((__m128*)A(0x95700u)))
#define xmmword_C0095710 (*((__m128*)A(0x95710u)))
#define xmmword_C0095720 (*((__m128*)A(0x95720u)))
#define xmmword_C0095730 (*((__m128*)A(0x95730u)))
#define xmmword_C0095740 (*((__m128*)A(0x95740u)))
#define xmmword_C0095750 (*((__m128*)A(0x95750u)))
#define xmmword_C0095760 (*((__m128*)A(0x95760u)))
#define xmmword_C0095770 (*((__m128*)A(0x95770u)))
#define xmmword_C0095780 (*((__m128*)A(0x95780u)))
#define xmmword_C0095790 (*((__m128*)A(0x95790u)))
#define xmmword_C00957A0 (*((__m128*)A(0x957a0u)))
#define xmmword_C00957B0 (*((__m128*)A(0x957b0u)))
#define xmmword_C00957C0 (*((__m128*)A(0x957c0u)))
#define xmmword_C00957D0 (*((__m128*)A(0x957d0u)))
#define xmmword_C00957E0 (*((__m128*)A(0x957e0u)))
#define xmmword_C00957F0 (*((__m128*)A(0x957f0u)))
#define xmmword_C0095800 (*((__m128*)A(0x95800u)))
#define xmmword_C0095810 (*((__m128*)A(0x95810u)))
#define xmmword_C0095820 (*((__m128*)A(0x95820u)))
#define xmmword_C00959B0 (*((__m128*)A(0x959b0u)))
#define xmmword_C00959C0 (*((__m128*)A(0x959c0u)))
#define xmmword_C00959D0 (*((__m128*)A(0x959d0u)))
#define xmmword_C00959E0 (*((__m128*)A(0x959e0u)))
#define xmmword_C00959F0 (*((__m128*)A(0x959f0u)))
#define xmmword_C0095A00 (*((__m128*)A(0x95a00u)))
#define xmmword_C0095A30 (*((__m128*)A(0x95a30u)))
#define xmmword_C0095A40 (*((__m128*)A(0x95a40u)))
#define xmmword_C0095A50 (*((__m128*)A(0x95a50u)))
#define xmmword_C0095A60 (*((__m128*)A(0x95a60u)))
#define xmmword_C0095A70 (*((__m128*)A(0x95a70u)))
#define xmmword_C0095A80 (*((__m128*)A(0x95a80u)))
#define xmmword_C0095A90 (*((__m128*)A(0x95a90u)))
#define xmmword_C0095AA0 (*((__m128*)A(0x95aa0u)))
#define xmmword_C0095AB0 (*((__m128*)A(0x95ab0u)))
#define xmmword_C0095AC0 (*((__m128*)A(0x95ac0u)))
#define xmmword_C0095AD0 (*((__m128*)A(0x95ad0u)))
#define xmmword_C0095AE0 (*((__m128*)A(0x95ae0u)))
#define xmmword_C0095AF0 (*((__m128*)A(0x95af0u)))
#define xmmword_C0095B00 (*((__m128*)A(0x95b00u)))
#define xmmword_C0095B10 (*((__m128*)A(0x95b10u)))
#define xmmword_C0095B20 (*((__m128*)A(0x95b20u)))
#define xmmword_C0095B30 (*((__m128*)A(0x95b30u)))
#define a050d ((const char*)A(0x95ca0u))
#define a8888Kl ((const char*)A(0xf3560u))
#define a8888L ((const char*)A(0xf3588u))
#define a99L ((const char*)A(0xf35d8u))
#define a99L99k ((const char*)A(0xf35b0u))
#define aBgdiHq ((const char*)A(0xf3600u))
#define aBulkOffsetErro ((const char*)A(0xea148u))
#define aFerkT ((const char*)A(0xf38f8u))
#define aFesckT ((const char*)A(0xf38d0u))
#define aGdiHq ((const char*)A(0xf3628u))
#define aIjl ((const char*)A(0xf3b38u))
#define aInitvce ((const char*)A(0xf3be8u))
#define aJdihq ((const char*)A(0xf3538u))
#define aK ((const char*)A(0xf3858u))
#define aKHq ((const char*)A(0xf3650u))
#define aKaqk ((const char*)A(0xf37b8u))
#define aKatmai ((const char*)A(0x95cc0u))
#define aKiKMP ((const char*)A(0xf3678u))
#define aKkIMP ((const char*)A(0xf36a0u))
#define aKkMP ((const char*)A(0xf36f0u))
#define aKkkMP ((const char*)A(0xf36c8u))
#define aKkkMPT ((const char*)A(0xf3718u))
#define aKkkMP_0 ((const char*)A(0xf3768u))
#define aKkkbMPT ((const char*)A(0xf3740u))
#define aKkknMP ((const char*)A(0xf3830u))
#define aKknMP ((const char*)A(0xf38a8u))
#define aKmQkON ((const char*)A(0xf3790u))
#define aMPT ((const char*)A(0xf3808u))
#define aMadTube ((const char*)A(0x128e88u))
#define aNew ((const char*)A(0x95cb0u))
#define aONMpT ((const char*)A(0xf37e0u))
#define aPkkT ((const char*)A(0xf3880u))
#define aPoly ((const char*)A(0x95c70u))
#define aSilencev ((const char*)A(0xe7cb0u))
#define aVento ((const char*)A(0xf8780u))
#define aVer ((const char*)A(0x95c90u))
#define aVlslave1BulkDu ((const char*)A(0xea198u))
#define aVlslave1Functi ((const char*)A(0xea120u))
#define aVlslave1KscTab ((const char*)A(0xe7c58u))
#define aVlslave1Parame ((const char*)A(0xea174u))
#define aVlslave1Status ((const char*)A(0xea15cu))

/* prototypes */
void pvl_nullsub_2();
void sub_C00F208C();
BOOL sub_C0171860();
int sub_C0171870();
int sub_C0171890();
int sub_C01718A0();
int sub_C01718C0();
int sub_C01718D0();
int sub_C01718E0();
int sub_C0171910();
int sub_C0171A10(uint32_t *a1);
int sub_C0171AA0();
int sub_C0171B40(int a1, uint8_t a2, int16_t a3);
int sub_C0171B80();
int sub_C0171BC0();
void sub_C0171BE0();
int sub_C01721A0();
int sub_C0172250();
int sub_C0172280();
int sub_C01722C0();
int sub_C0172490();
int sub_C01724E0();
int sub_C01725C0();
int sub_C0172640();
int sub_C0172660();
int sub_C0172800();
int sub_C01728A0();
int * sub_C0172A30();
int sub_C0172B60();
int * sub_C0172C00();
int sub_C0172C60();
int sub_C0172C80();
int sub_C0172CA0();
int sub_C0172CC0();
void sub_C0173040();
void sub_C0173050();
int sub_C0173060();
int * sub_C0173130();
int sub_C0173200();
int sub_C0173230();
int sub_C0173310(uintptr_t *a1, unsigned int a2, unsigned int a3);
int sub_C0173710();
void sub_C01737A0(uint8_t *a1);
int sub_C0173880();
int sub_C0173B20(uintptr_t *a1, int a2, int a3, int a4);
uint64_t sub_C0173C00();
int sub_C0173C10(uint16_t a1, uint8_t *a2);
int sub_C0173FA0(uint8_t *a1);
int sub_C0174060();
int sub_C0174110(uint8_t *a1);
unsigned int sub_C0174160();
int sub_C01741B0();
int sub_C0174210();
int sub_C01742A0();
int sub_C0174360();
unsigned int sub_C01743A0(char a1, char a2);
int sub_C01743E0();
int sub_C0174460();
int sub_C01744A0();
int sub_C01744B0();
void sub_C0174690();
int sub_C01746A0();
int * sub_C01748D0(uint16_t a1);
char sub_C0174AD0(char a1);
int * sub_C0174B00();
int sub_C0175290(uint16_t a1);
int sub_C01754A0();
int16_t sub_C01761F0(uint16_t a1, char a2);
int sub_C0176290();
int sub_C01766E0(uint16_t a1);
int sub_C01775F0();
int sub_C01781B0(uint16_t a1);
int sub_C01784B0(uint8_t a1);
int16_t sub_C01784E0(uint16_t a1);
int sub_C0178600(uint16_t a1, int a2);
int16_t sub_C01789C0();
int16_t sub_C01797B0();
int16_t sub_C017AC70(uint16_t a1);
int16_t sub_C017AD60(char a1, uint8_t a2, uint8_t a3, char a4, uint16_t a5);
int * sub_C017B0E0();
int sub_C017B110(uint16_t a1);
char sub_C017B140();
int sub_C017B1E0(uint16_t a1, char a2);
char sub_C017B220(uint16_t a1, char a2);
int sub_C017B2F0(uint16_t a1, char a2);
void sub_C017B350();
int16_t sub_C017BB70(int16_t a1, uint8_t a2);
void sub_C017BD20();
void sub_C017BE90();
void sub_C017BEE0();
int sub_C017BF10();
int sub_C017C030();
int sub_C017C040(uint8_t a2);
int sub_C017C650();
char sub_C017C880();
int sub_C017C9E0();
int sub_C017CBF0();
int sub_C017CCA0(uint16_t a1);
char sub_C017CFC0();
int sub_C017D060();
int sub_C017D380();
char sub_C017D480(int a1, int a2, char a3);
int16_t sub_C017D590(int16_t a1, int16_t a2);
int16_t sub_C017D5F0();
int sub_C017D640(int16_t a1, int a2, int16_t a3);
int * sub_C017D760(char a1);
int sub_C017D7A0(int16_t a1);
int * sub_C017D830(int16_t a1);
char sub_C017D8C0(int16_t a1, int a2, char a3);
int sub_C017D9D0();
int sub_C017D9F0(int16_t a1, int a2, int16_t a3);
int * sub_C017DA80(char a1);
char sub_C017DAC0(int16_t a1, int a2, int a3, char a4);
int sub_C017DC00();
int sub_C017DC10(int16_t a1, ...);
int * sub_C017DC50();
int * sub_C017DC80(int16_t a1);
char sub_C017DCE0(int16_t a1, int a2, int a3, char a4);
char sub_C017DE80(int16_t a1, int a2, int a3, char a4);
int * sub_C017E000();
int * sub_C017E080();
int sub_C017E100(int a1, int a2, int16_t a3, ...);
int sub_C017E2A0(int16_t a1, int a2);
int * sub_C017E470(char a1);
int sub_C017E4B0(int16_t a1);
uint8_t sub_C017E5F0(int16_t a1, int a2, int a3, char a4);
uint8_t sub_C017E800(int a1, int a2, int a3, char a4);
int16_t sub_C017E9D0(int16_t a1, uint8_t a2, uint8_t a3);
int16_t sub_C017EA90();
int sub_C017EAD0(int16_t a1, ...);
char sub_C017EB30(int16_t a1, int a2, char a3);
char sub_C017EC10(int16_t a1, int a2, int a3, char a4);
char sub_C017ED10(char a1, int16_t a2, uint8_t a3, ...);
char sub_C017ED80(char a1, int16_t a2, uint8_t a3, ...);
int sub_C017EDF0(uint8_t *a1, uint8_t a2, uint8_t a3);
int sub_C017EE80();
int sub_C017EEC0(uint8_t *a1, uint8_t a2, uint8_t a3);
int * sub_C017EF40();
int * sub_C017EF70();
int * sub_C017EFA0();
int sub_C017EFD0();
int sub_C017EFF0();
int sub_C017F8C0();
int * sub_C017F8F0();
int sub_C017F970();
int * sub_C017FAA0();
int16_t sub_C017FD10(int16_t a1);
int16_t sub_C017FDE0(char a1, int a2);
int sub_C017FEA0(uint8_t a1);
int sub_C017FF30();
int sub_C017FFA0();
int sub_C0180030();
int sub_C01800B0();
int sub_C0180120();
int sub_C0180150();
int * sub_C01801C0();
int sub_C0180330(uint8_t a1);
int sub_C01803E0();
int sub_C01805C0();
int sub_C01806C0();
int sub_C0180850();
int sub_C01809E0();
int16_t sub_C0180C00(uint8_t *a1, uint8_t *a2);
char sub_C0180F20(uint8_t *a1, int a2, uint8_t *a3);
int sub_C0181220(uint8_t *a1);
int sub_C0181310();
int16_t sub_C0181330();
int16_t sub_C0181500(char a1, int a2);
int16_t sub_C01815C0(char a1, int a2);
int16_t sub_C0181650(char a1, int a2);
int16_t sub_C0181710(char a1, int a2);
int sub_C01817A0(uint8_t a1);
int sub_C01817E0(uint8_t a1);
int sub_C0181860(uint8_t a1);
int sub_C01818E0(uint8_t a1);
int sub_C0181960(uint8_t a1);
int sub_C01819E0();
char sub_C0181A10();
int sub_C0181C50(uint8_t a1);
int sub_C0181E40();
int sub_C0182080(uint8_t a1);
int sub_C01821A0();
int sub_C0182220();
int sub_C0182390();
int * sub_C0182430();
int sub_C0182450();
int sub_C0182470();
int sub_C0182510();
unsigned int sub_C01825E0(uint8_t a1);
int sub_C0182690();
int sub_C01826A0();
int sub_C01826B0();
int16_t sub_C0182730(uint8_t a1);
int16_t sub_C0182870();
int16_t sub_C01828F0();
unsigned int sub_C0182A10(uint8_t a1);
int16_t sub_C0182AB0(char a1);
int sub_C0182AF0();
int sub_C0182B20();
int sub_C0182B90();
int16_t sub_C0182C40(uint8_t a1);
int * sub_C0182D20(uint8_t a1);
int sub_C0182DB0();
int sub_C0182DF0();
int16_t sub_C0183210();
int16_t sub_C01835A0(uint8_t *a1, int16_t a2);
int sub_C0183630(int a1, int a2, int a3, int a4, char a5);
int sub_C0183780(int a1, uint8_t a2);
char sub_C0183860(char a1);
int sub_C0183880(char a1, int16_t a2, ...);
int sub_C01838E0(uint8_t *a1, char a2);
int sub_C0183940(uint8_t *a1, char a2);
int sub_C01839A0(uint8_t *a1, char a2);
int16_t sub_C01839F0(uint8_t *a1, int16_t a2);
int16_t sub_C0183AC0(uint8_t *a1, int16_t a2);
char sub_C0183B90();
int * sub_C0183BC0();
int sub_C0183C60(uint8_t a1, char a2);
int sub_C0183D40(uint8_t a1);
int * sub_C0183DD0(uint8_t *a1, char a2);
char sub_C0183E50();
int sub_C0183EB0();
int * sub_C0185AD0();
char sub_C0185B40();
int16_t sub_C0185C30(uint8_t *a1, int16_t a2);
int16_t sub_C0185C90(uint8_t *a1, int16_t a2);
int16_t sub_C0185CE0(uint8_t a1);
int16_t sub_C0185D80(int16_t a1);
char sub_C0185E50();
int * sub_C0185EA0();
int * sub_C0185F20();
int sub_C0185F50();
int * sub_C0185FC0();
int * sub_C0185FD0();
int sub_C0185FE0(uint8_t a1);
int sub_C0186040();
int sub_C01860A0();
int sub_C01860E0();
int sub_C0186110(uint8_t a1, int a2);
int sub_C01861C0(int a1, uint8_t a2);
int sub_C01863B0(int16_t a1);
int sub_C0186550();
int sub_C0186580(char *a1, int16_t a2);
int sub_C01866F0();
int sub_C01868C0(int16_t a1);
int sub_C0186AC0(char *a1, int16_t a2);
int sub_C0186D70();
uint8_t * sub_C0187060(int16_t a1, char a2, char a3, int16_t a4, int16_t a5, uint8_t *a6);
uint16_t * sub_C0187220(int16_t a1, char a2, char a3, int16_t a4, int16_t a5, uint16_t *a6);
int16_t sub_C01873F0();
int16_t sub_C0187580();
int sub_C01876B0();
int sub_C01876D0();
int sub_C0187D60();
int sub_C0188150();
int sub_C0188180();
int * sub_C0188430();
int sub_C0188700();
int * sub_C0188740();
int16_t sub_C01887D0();
int sub_C01888A0();
int sub_C01888D0();
int sub_C0188900();
int sub_C0188990();
int sub_C01889E0();
int sub_C0188A40();
int sub_C0188B10(uint8_t a1);
int sub_C0188BB0(uint8_t a1, char a2);
int sub_C0188C80(uint8_t a1);
int sub_C0188D20(uint8_t a1);
int sub_C0188DC0(uint8_t a1, uint8_t a2);
char sub_C0188ED0();
int sub_C0189180(uint8_t a1);
char sub_C0189220();
int sub_C01892E0(uint8_t a1);
int sub_C0189380(uint8_t a1);
int sub_C0189450(uint8_t a1, char a2);
char sub_C0189550(uint8_t a1);
int sub_C0189750(uint8_t a1);
int sub_C0189820(uint8_t a1);
int sub_C01898A0(uint8_t a1, uint8_t a2);
int sub_C0189990(uint8_t a1);
int * sub_C0189A10();
int sub_C018A030();
int sub_C018A060();
int sub_C018A230();
int sub_C018A2E0();
int sub_C018A300();
int sub_C018A320();
void sub_C018A430();
void sub_C018A440();
int * sub_C018A450();
int sub_C018A600();
int sub_C018A650();
int sub_C018A6A0();
int sub_C018A740();
int sub_C018A7D0();
int sub_C018A860();
int sub_C018A8F0();
int sub_C018A940();
int * sub_C018A9F0();
int * sub_C018AA80();
int * sub_C018AC80();
int * sub_C018ACF0();
int * sub_C018ADA0();
int sub_C018AE50();
int sub_C018AEB0();
int sub_C018AF10();
int sub_C018B020();
int sub_C018B210();
int sub_C018B400();
int sub_C018B560();
int sub_C018B5C0();
int sub_C018B630();
int sub_C018B690();
int sub_C018B720();
int sub_C018B7B0();
int sub_C018B800();
int sub_C018B850();
int * sub_C018B8A0();
int sub_C018B980();
int sub_C018B9D0();
int sub_C018BA20();
int sub_C018BAE0();
int * sub_C018BB60();
int sub_C018BBF0();
int sub_C018BCA0();
int16_t sub_C018BD60();
int sub_C018BDB0();
int sub_C018BEB0();
int sub_C018C050();
int sub_C018C200();
int sub_C018C240();
int sub_C018C2F0();
int16_t sub_C018C380();
int sub_C018C3D0();
int * sub_C018C630();
int * sub_C018C6F0();
int * sub_C018C7A0();
int * sub_C018C870();
int16_t sub_C018C8E0();
int sub_C018C930();
int sub_C018CA90();
int sub_C018CB80();
int sub_C018CD40();
int * sub_C018CDB0();
int sub_C018CE40();
void sub_C018CF60();
int sub_C018CF70();
int * sub_C018D020();
int sub_C018D070();
int sub_C018D120(int16_t a1);
int sub_C018D1E0();
int sub_C018D210(uint8_t a1);
int * sub_C018D400();
int * sub_C018D430();
char sub_C018D820(int16_t a1);
int sub_C018D920();
bool sub_C018D950();
int * sub_C018D9F0();
int sub_C018DB10();
int * sub_C018DC50(uint8_t a1);
int sub_C018E050();
int16_t sub_C018E070(uint8_t a1);
int16_t sub_C018E0B0();
int sub_C018E100();
int * sub_C018E120();
int * sub_C018E140();
int sub_C018E1E0();
int * sub_C018E2C0();
int sub_C018E4F0(int16_t a1);
int sub_C018E520();
int * sub_C018E5D0();
int sub_C018E6D0();
int sub_C018E6F0();
int sub_C018E710();
int sub_C018E730(char a1);
int * sub_C018E830();
int16_t sub_C018E880();
int16_t sub_C018E8F0(int16_t a1);
int sub_C018E9B0();
int sub_C018E9E0();
int16_t sub_C018EA90(int a1, int a2, int16_t a3, int16_t a4);
int sub_C018ED90();
int sub_C018EDD0();
int * sub_C018EE20(int16_t a1, int16_t a2);
int sub_C018EEC0(const uint8_t *a1);
int * sub_C018EEF0(int16_t a1);
int sub_C018EF70(const uint8_t *a1);
int sub_C018EFB0(int16_t a1, int16_t a2);
int sub_C018F1F0(const uint8_t *a1);
int * sub_C018F220(int16_t a1);
int sub_C018F290(int16_t a1);
int sub_C018FF10(int16_t a1);
int16_t sub_C01902F0(char a1, int16_t a2, int16_t a3);
int sub_C0190340(uint8_t *a1);
int16_t sub_C01909D0(int16_t a1);
int16_t sub_C0190AF0(int16_t a1);
int sub_C0190C10(int16_t a1, uint8_t a2);
int sub_C0190CA0(int16_t a1, int a2, uint8_t a3);
int sub_C0190D30(int16_t a1, uint8_t *a2);
int sub_C0190D90();
int16_t sub_C0190DB0(int16_t a1);
int * sub_C0191530(int16_t a1);
int sub_C0191BD0();
int * sub_C0191DF0();
int * sub_C0191E10(int16_t a1);
int sub_C01924E0();
int sub_C0192790();
int * sub_C0192850();
int sub_C0192E90();
int * sub_C0192FC0();
int * sub_C0192FE0();
int sub_C01931D0();
int sub_C01933B0();
int * sub_C01933C0();
int * sub_C01933E0();
int sub_C01934C0();
int16_t sub_C0193570(int16_t a1, int16_t a2);
int16_t sub_C01935E0(int16_t a1, int16_t a2);
int16_t sub_C0193640(int16_t a1, int16_t a2);
int16_t sub_C01936B0(int16_t a1);
int16_t sub_C0193760(int16_t a1);
int16_t sub_C0193840(int16_t a1);
char sub_C0193910();
int16_t sub_C0193D40(int16_t a1);
int sub_C0193D90();
int sub_C0193EC0();
int sub_C0193F10();
int sub_C0193FE0();
int sub_C01940C0();
int sub_C01941A0();
int sub_C01942A0();
int sub_C01942D0();
int sub_C01943B0();
int sub_C0194440();
int sub_C0194520();
int sub_C0194600();
int sub_C01946E0();
int sub_C01947C0();
int sub_C01948A0();
int sub_C0194980();
unsigned int sub_C0194A60();
int sub_C0195610();
int sub_C0195640();
int sub_C0195720();
int sub_C0195750();
int sub_C01958A0();
int sub_C0195B00();
int * sub_C0195B90();
char sub_C0195C50(int16_t a1, int16_t a2);
int16_t sub_C0196150(int16_t a1, int16_t a2, int16_t a3);
int sub_C01964F0();
int16_t sub_C0196710();
int sub_C01969B0();
int16_t sub_C01969F0(int16_t a1);
int16_t sub_C0196AC0(int16_t a1);
int16_t sub_C0196B20();
int sub_C0196B60();
int sub_C0191C80();
int sub_C01963D0();
int sub_C0197400(int a1);
int sub_C0197580(int a1, int a2, int a3);
int sub_C01976F0(int a1, int a2);
int sub_C0197A90();
int sub_C0197BB0();
int sub_C0197E70();
int sub_C0197FA0();
int sub_C0198150();
int sub_C01981A0();
int16_t sub_C01983B0();
int sub_C0198550();
uint8_t sub_C0198600();
int sub_C0198670();
int sub_C0198750();
int sub_C0198890();
int sub_C0198AF0();
int16_t sub_C0198CA0();
int sub_C0198DB0();
int16_t sub_C0198F00();
int16_t sub_C01991D0();
int sub_C0199330();
int16_t sub_C0199660();
int sub_C0199910();
int sub_C0199B10();
int16_t sub_C0199C20(int16_t a1);
int * sub_C0199CA0();
int16_t sub_C0199E40();
int sub_C019A000();
int16_t sub_C019A160();
int sub_C019A2C0();
int sub_C019A320();
int16_t sub_C019A350(int a1, int16_t a2);
int sub_C019A550();
int sub_C019A590(int a1, int16_t a2, ...);
int sub_C019A680();
int sub_C019A6C0(uint8_t a1, int16_t *a2);
int sub_C019A7B0(int a1, int16_t a2, ...);
int sub_C019A7E0();
int sub_C019A850();
int * sub_C019A8E0();
int * sub_C019AD30();
int * sub_C019BA10();
int sub_C019BD10();
int sub_C019C1A0();
int sub_C019CCB0();
int sub_C019DB80();
int sub_C019E770();
int sub_C019E7A0();
void sub_C019E7D0();
void sub_C019E7E0();
int sub_C019E7F0(int a1, uint8_t a2, uint8_t a3, ...);
void sub_C019EAB0();
void sub_C019EAC0();
int sub_C019EAD0();
int sub_C019EB00();
int sub_C019EB60();
char sub_C019EB90();
int sub_C019ED10(uint8_t a1);
int * sub_C019EFA0(uint8_t a1, ...);
int sub_C019F040(uint8_t a1);
char sub_C019F0A0(int16_t a1, int16_t a2, int16_t a3);
int * sub_C019F110();
int16_t sub_C019F130(char a1, int16_t a2);
int16_t sub_C019F4A0(int16_t a1);
int16_t sub_C019F550(int16_t a1, uint8_t *a2);
char sub_C019F880(int16_t a1, int a2, uint8_t *a3);
int16_t sub_C019FB70(int16_t a1, int16_t a2);
int16_t sub_C019FC20(int16_t a1);
char sub_C019FC70(int16_t a1, int a2);
int16_t sub_C019FCB0(int16_t a1, uint8_t *a2);
int16_t sub_C019FCF0(int16_t a1, int16_t a2);
int16_t sub_C019FDA0(int16_t a1, uint8_t a2);
char sub_C019FE00(int16_t a1, int a2, uint8_t a3);
int16_t sub_C019FE60(int16_t a1, uint8_t *a2);
int16_t sub_C019FEA0(int16_t a1, int16_t a2);
int16_t sub_C019FF50(int16_t a1, uint8_t a2);
char sub_C019FFB0(int16_t a1, int a2, uint8_t a3);
int16_t sub_C01A0010(int16_t a1, uint8_t *a2);
int16_t sub_C01A0050(int16_t a1, int16_t a2);
int16_t sub_C01A0100(int16_t a1);
char sub_C01A0150(int16_t a1, int a2);
int16_t sub_C01A0190(int16_t a1, uint8_t *a2);
int16_t sub_C01A01D0(int16_t a1, int16_t a2);
int16_t sub_C01A0270(int16_t a1);
char sub_C01A02C0(int16_t a1, int a2);
int16_t sub_C01A0300(int16_t a1, uint8_t *a2);
int16_t sub_C01A0340(int16_t a1, int16_t a2);
int16_t sub_C01A0410(int16_t a1);
char sub_C01A0460(int16_t a1, int a2);
int16_t sub_C01A04B0(int16_t a1, uint8_t *a2);
int sub_C01A04F0();
char sub_C01A0550(uint8_t *a1, int16_t a2);
char sub_C01A0580(uint8_t *a1, int16_t a2);
char sub_C01A05B0(uint8_t *a1, int16_t a2);
char sub_C01A05E0(uint8_t *a1, int16_t a2);
int16_t sub_C01A0610();
int16_t sub_C01A06D0();
int16_t sub_C01A0790();
int16_t sub_C01A0910();
int sub_C01A0950();
int sub_C01A0970(int16_t a1);
int sub_C01A0A40();
int sub_C01A0A60(int16_t a1);
int sub_C01A0B50();
int sub_C01A0B70(int16_t a1);
int sub_C01A0DD0();
int sub_C01A0DF0(int16_t a1);
int sub_C01A0EB0();
int sub_C01A0EF0(uint8_t a1);
int sub_C01A1000(uint8_t a1);
int sub_C01A1130(uint8_t a1);
int sub_C01A1410(uint8_t a1);
int sub_C01A1550();
int sub_C01A1590(uint8_t a1);
int sub_C01A16F0(uint8_t a1);
int sub_C01A1870(uint8_t a1);
int sub_C01A1B70(uint8_t a1);
int sub_C01A1CC0();
int sub_C01A1D60();
char sub_C01A1E60(uint8_t a1, int a2);
char sub_C01A27E0(char a1, int a2);
int sub_C01A2F30(uint8_t a1);
int sub_C01A2FA0(uint8_t a1);
int sub_C01A3010(uint8_t a1);
int sub_C01A3080(uint8_t a1);
int sub_C01A30F0();
int16_t sub_C01A3130();
char sub_C01A32D0();
char sub_C01A38D0();
char sub_C01A3ED0(uint8_t a1, uint8_t a2);
void sub_C01A3F50();
int sub_C01A3F60();
char sub_C01A3F70();
void sub_C01A4000();
int sub_C01A4010();
int sub_C01A4020();
void sub_C01A4030();
void sub_C01A4040();
int sub_C01A4050();
int sub_C01A4060();
int sub_C01A4070();
void sub_C01A4080();
int sub_C01A4090();
int sub_C01A40A0();
int sub_C01A40B0();
void sub_C01A40C0();
int sub_C01A40D0(const uint8_t *a1, int16_t a2);
int sub_C01A4130();
int sub_C01A4170(char a1, int a2);
int sub_C01A41B0(char a1, int16_t a2, int a3);
int sub_C01A4210(int16_t a1, int a2, int a3);
int sub_C01A42C0(int16_t a1, int a2, int a3);
int sub_C01A4340(int16_t a1, int a2, int a3);
int sub_C01A43C0(int16_t a1, int a2, int a3);
int sub_C01A4440(int16_t a1, int a2, int a3);
int sub_C01A44C0(char a1, int a2);
char sub_C01A4510(char a1);
int sub_C01A45A0();
char sub_C01A45C0();
int sub_C01A4690(uint8_t a1);
int * sub_C01A49E0();
int sub_C01A51A0();
int sub_C01A51D0();
int sub_C01A5300();
int * sub_C01A5360();
int * sub_C01A53C0();
int * sub_C01A5A30();
int sub_C01A60C0();
unsigned int sub_C01A6240();
int16_t sub_C01A6280(uint8_t a1);
int16_t sub_C01A6380(uint8_t a1);
int sub_C01A6570();
int * sub_C01A6810();
int sub_C01A6880(int16_t a1);
int sub_C01A6940();
int * sub_C01A6960();
int * sub_C01A69B0();
int sub_C01A69E0();
int * sub_C01A69F0();
int64_t sub_C01A6BA0(int16_t a1);
int sub_C01A6BD0();
int sub_C01A6C70();
void sub_C01A6DAC();
char * sub_C01A6E3C(intptr_t a1, float *a2, int a3, uint32_t a4, int a5, uint32_t *a6);
BOOL sub_C01A6EC0();
BOOL sub_C01A7020();
BOOL sub_C01A71A0();
uint32_t * sub_C01A733E();
int sub_C01A7384();
int sub_C01A73C2();
int sub_C01A769E();
int sub_C01A7AEA();
int sub_C01A7D3A();
char sub_C01A8150();
int sub_C01A8260();
int sub_C01A8710();
int sub_C01A879C();
int sub_C01A8DC0();
int sub_C01A8ECC();
int sub_C01A9134();
int sub_C01A9290();
int sub_C01A9334();
int sub_C01A9504(int a1, int16_t a2);
int sub_C01A95AC(int a1, int16_t a2);
int sub_C01A9662();
int sub_C01A9EE8();
int sub_C01AA4FC();
int sub_C01AA590();
int sub_C01AA614();
int * sub_C01AA6A8();
int sub_C01AA6B0();
int sub_C01AA6C4();
int sub_C01AA6D8();
int * sub_C01AA6EC();
void pvl_nullsub_5();
int sub_C01AA718();
int sub_C01AA7D0();
__m128 * sub_C01AA874();
int sub_C01AAC28();
int sub_C01AAC30();
__m128 sub_C01AADB8();
int sub_C01AB81C();
int sub_C01AB868();
int sub_C01ABA70();
int sub_C01ABAFC();
char sub_C01ABB90();
char sub_C01ABC1C();
char sub_C01ABE20();
char sub_C01AC024();
char sub_C01AC09C();
char sub_C01AC140();
char sub_C01AC1E4();
char sub_C01AC2E0();
char sub_C01AC398();
int * sub_C01AC568();
int sub_C01AC760();
int sub_C01AC7D4();
int sub_C01AC830();
int sub_C01AC8AC();
int sub_C01AC8D0();
BOOL sub_C01AC988();
int sub_C01AC9AC();
uint32_t * sub_C01ACA88();
int sub_C01ACAF6();
uint32_t * sub_C01ACBB0();
int sub_C01ACBE2();
int sub_C01ACC52();
__m128 * sub_C01ACC90();
int sub_C01AD6A8();
int sub_C01AEBBC();
void pvl_nullsub_1();
int sub_C01AEBC4();
int sub_C01AEBCC();
int sub_C01AEBE0();
int sub_C01AEC5C();
int sub_C01AED98();

#ifndef DWORD1
#define dbl_13BD000 (*((double*)A(0x16d000u)))
#define dbl_13BCFF8 (*((double*)A(0x16cff8u)))
#define dbl_13BCFF0 (*((double*)A(0x16cff0u)))
#define SDWORD1(x) ((int32_t)(*((uint32_t*)(void*)&(x)+1)))
#define SDWORD2(x) ((int32_t)(*((uint32_t*)(void*)&(x)+2)))
#define SDWORD3(x) ((int32_t)(*((uint32_t*)(void*)&(x)+3)))
#define DWORD1(x) (*((uint32_t*)(void*)&(x) + 1))
#define DWORD2(x) (*((uint32_t*)(void*)&(x) + 2))
#define DWORD3(x) (*((uint32_t*)(void*)&(x) + 3))
#endif
#define xmmword_C0095850 (*((__m128*)A(0x95850u)))
#define xmmword_C0095860 (*((__m128*)A(0x95860u)))
#define xmmword_C0095870 (*((__m128*)A(0x95870u)))
#define xmmword_C0095880 (*((__m128*)A(0x95880u)))
#define xmmword_C0095890 (*((__m128*)A(0x95890u)))
#define xmmword_C00958A0 (*((__m128*)A(0x958a0u)))
#define xmmword_C00958B0 (*((__m128*)A(0x958b0u)))
#define xmmword_C00958C0 (*((__m128*)A(0x958c0u)))
#define xmmword_C00958D0 (*((__m128*)A(0x958d0u)))
#define xmmword_C00958F0 (*((__m128*)A(0x958f0u)))
#define xmmword_C0095900 (*((__m128*)A(0x95900u)))
#define xmmword_C0095910 (*((__m128*)A(0x95910u)))
#define xmmword_C0095920 (*((__m128*)A(0x95920u)))
#define xmmword_C0095930 (*((__m128*)A(0x95930u)))
#define xmmword_C0095940 (*((__m128*)A(0x95940u)))
#define xmmword_C0095950 (*((__m128*)A(0x95950u)))
#define xmmword_C0095960 (*((__m128*)A(0x95960u)))
#define xmmword_C0095970 (*((__m128*)A(0x95970u)))
#define xmmword_C0095980 (*((__m128*)A(0x95980u)))
#define xmmword_C0095990 (*((__m128*)A(0x95990u)))
#define xmmword_C00959A0 (*((__m128*)A(0x959a0u)))
#define xmmword_C016CFE0 (*((__m128*)A(0x16cfe0u)))
#define dword_13ACAD8 ((uint32_t*)A(0x15cad8u))
#define dword_13ACADC ((uint32_t*)A(0x15cadcu))
#define dword_13ACEF8 ((uint32_t*)A(0x15cef8u))
#define dword_13ACEFC ((uint32_t*)A(0x15cefcu))
#define dword_13BD008 ((uint32_t*)A(0x16d008u))
#define dword_13BD028 ((uint32_t*)A(0x16d028u))
#define qword_13BD010 (*((uint64_t*)A(0x16d010u)))
#define qword_13BD018 (*((uint64_t*)A(0x16d018u)))
#define qword_13BD020 (*((uint64_t*)A(0x16d020u)))
#define qword_13BD030 (*((uint64_t*)A(0x16d030u)))
#define qword_13BD038 (*((uint64_t*)A(0x16d038u)))
#define qword_13BD040 (*((uint64_t*)A(0x16d040u)))
#define qword_13BD048 (*((uint64_t*)A(0x16d048u)))
/* manual body */
/* Manual implementations: runtime shims, lock/FPU/anti-debug no-ops,
 * entry points, usercall adapters, and backend switch/table functions. */

uint64_t pvl_rdtsc(void) { static uint64_t c = 0; return ++c; }

/* ---- VxD host service / FPU / lock shims ---- */
int sub_C01A80E8() { return 0; }   /* SSE-capable CPU check passes */
int sub_C0172160(int *a1, unsigned int a2) {
    unsigned short cw = pvl_get_cw();
    if (a1) a1[0] = (int)cw;
    pvl_fpu_reset();
    pvl_set_cw((unsigned short)((a2 & 0xffffu) | 0x23fu));
    return 0;
}
uint32_t sub_C01721B0(int *a1) {
    if (a1) {
        pvl_fpu_reset();
        pvl_set_cw((unsigned short)(a1[0] & 0xffff));
    }
    return 0;
}
int sub_C01721D0() { return 0; }
int sub_C0172230() { return 0; }
int sub_C0172F20(int *a1, unsigned int a2) {
    unsigned short cw = pvl_get_cw();
    if (a1) a1[0] = (int)cw;
    pvl_fpu_reset();
    pvl_set_cw((unsigned short)((a2 & 0xffffu) | 0x23fu));
    return 0;
}
uint32_t sub_C0172F60(int *a1) {
    if (a1) {
        pvl_fpu_reset();
        pvl_set_cw((unsigned short)(a1[0] & 0xffff));
    }
    return 0;
}

/* anti-debug sites patched to ret by the original wrapper: no-ops here */
void sub_C0172F80() {}
void sub_C016D1BA() {}
void sub_C016D26E() {}
void sub_C017BA40() {}
void sub_C01830E0() {}
void sub_C0188020() {}
int  sub_C018A170() { return 0; }
void sub_C018D760() {}
void sub_C019A5C0() {}
int  sub_C019A4E0() { return 0; }

static unsigned short pvl_cw_6de8 = 0x23f;
static int pvl_6de8_saved = 0;
int sub_C01A6DE8(int a1) {
    if (a1) {
        pvl_cw_6de8 = pvl_get_cw();
        pvl_6de8_saved = 1;
        pvl_fpu_reset();
        pvl_set_cw(0x0c7f);
    } else if (pvl_6de8_saved) {
        pvl_fpu_reset();
        pvl_set_cw(pvl_cw_6de8);
        pvl_6de8_saved = 0;
    }
    return 0;
}
int sub_C01AEE30() { return 0; }
int sub_C01A98D8() { return 0; }
int sub_C0191C80()
{
  int v0; 
  int v1; 
  if ( HIBYTE((*off_C00E4230)[5715]) == 2 && LOWORD((*off_C00E4230)[9638]) == 2 )
  {
    (*off_C00E4230)[9637] = 1073709056;
    LOWORD(v0) = 127;
  }
  else
  {
    (*off_C00E4230)[9637] += *((int16_t *)&(*off_C00E4230)[9627] + SLOWORD((*off_C00E4230)[9638]))
                           * (((*off_C00E4230)[SLOWORD((*off_C00E4230)[9638]) + 9629] - (*off_C00E4230)[9637]) >> 15);
    if ( (*off_C00E4230)[SLOWORD((*off_C00E4230)[9638]) + 9633] <= (*off_C00E4230)[9637] )
    {
      (*off_C00E4230)[9637] = (*off_C00E4230)[SLOWORD((*off_C00E4230)[9638]) + 9633];
      if ( SLOWORD((*off_C00E4230)[9638]) <= 1 )
        ++LOWORD((*off_C00E4230)[9638]);
    }
    if ( (*off_C00E4230)[9637] <= 1073709056 )
    {
      v1 = (*off_C00E4230)[9637];
      if ( v1 <= 0 )
        v1 = 0;
      (*off_C00E4230)[9637] = v1;
    }
    else
    {
      (*off_C00E4230)[9637] = 1073709056;
    }
    return (*off_C00E4230)[9637] >> 23;
  }
  return v0;
}
int sub_C01963D0()
{
  char v0; 
  int v1; 
  int16_t v3; 
  int16_t v4; 
  v0 = sub_C0195C50(11, 1);
  v3 = sub_C0196150(3, 1, v0);
  if ( HIBYTE((*off_C00E4230)[5715]) != 0 )
    v3 = (int16_t)((v3 + 1) * sub_C0191C80()) >> 7;
  LOBYTE((*off_C00E4230)[9602]) = (v3 * (SLOWORD((*off_C00E4230)[6324]) + 1)) >> 7;
  v1 = SBYTE2((*off_C00E4230)[9606]);
  if ( v1 != SLOBYTE((*off_C00E4230)[9602]) )
  {
    v4 = 258 * SLOBYTE((*off_C00E4230)[9602]);
    if ( ((*off_C00E4230)[9105] & 4) != 0 )
      LOWORD(v1) = 258 * SLOBYTE((*off_C00E4230)[9602]);
    else
    {
      sub_C019A590(BYTE1((*off_C00E4230)[9218]), v4);
      (*off_C00E4230)[2] = v4;
      LOWORD(v1) = v4;
    }
  }
  return v1;
}
int sub_C0197400(int a1)
{
  int v1; 
  int v3; 
  int16_t v4; 
  int16_t v5; 
  v4 = (64 - (char)((BYTE2((*off_C00E4230)[5592]) & 0x3F) - (BYTE2((*off_C00E4230)[5592]) & 0x40))) >> 1;
  v5 = ((uint16_t)((*((uint8_t *)&(*off_C00E4230)[7194] + LOBYTE((*off_C00E4230)[9104]))
                          + *((uint8_t *)&(*off_C00E4230)[7162] + LOBYTE((*off_C00E4230)[9104]))) >> 1) << 6)
     + ((*((uint8_t *)&(*off_C00E4230)[7194] + LOBYTE((*off_C00E4230)[9104]))
       - *((uint8_t *)&(*off_C00E4230)[7162] + LOBYTE((*off_C00E4230)[9104]))) >> 1)
     * a1;
  if ( v5 <= 0x1FFF )
  {
    v1 = v5;
    if ( v5 <= 0 )
      v1 = 0;
    v3 = v1;
  }
  else
  {
    v3 = 0x1FFF;
  }
  sub_C019A590(BYTE1((*off_C00E4230)[9220]),
    (int16_t)((((char)((BYTE2((*off_C00E4230)[5592]) & 0x3F) - (BYTE2((*off_C00E4230)[5592]) & 0x40)) + 65) >> 1)
            * (v3 >> 4)) >> 3);
  return sub_C019A590(LOBYTE((*off_C00E4230)[9220]), (int16_t)(v4 * (v3 >> 4)) >> 3);
}
int sub_C0197580(int a1, int a2, int a3)
{
  int v3; 
  int v5; 
  int16_t v6; 
  int16_t v7; 
  int16_t v8; 
  int16_t v9; 
  int16_t v10; 
  int16_t v11; 
  v11 = *((uint8_t *)&(*off_C00E4230)[7226] + LOBYTE((*off_C00E4230)[9104]));
  v6 = *((uint8_t *)&(*off_C00E4230)[7258] + LOBYTE((*off_C00E4230)[9104]));
  v7 = ((uint16_t)((v11 + v6) >> 1) << 6) + (int16_t)a1 * ((v6 - v11) >> 1);
  if ( v7 <= 0x1FFF )
  {
    v3 = v7;
    if ( v7 <= 0 )
      v3 = 0;
    v5 = v3;
  }
  else
  {
    v5 = 0x1FFF;
  }
  v8 = ((int16_t)(4 * (127 - a2) * HIBYTE((*off_C00E4230)[5605])) + 0x1FFF - v5) >> 1;
  if ( v8 != 0 )
    v9 = word_C00E93B0[v8 & 0x3FF] >> (v8 >> 10);
  else
    v9 = 0x7FFF;
  v10 = ((int16_t)a3 * v9) >> 8;
  sub_C019A590(HIBYTE((*off_C00E4230)[9218]), v10);
  LOWORD((*off_C00E4230)[9603]) = v10;
  return v10;
}
int sub_C01976F0(int a1, int a2)
{
  int v2; 
  int16_t v3; 
  int16_t v4; 
  int v5; 
  int16_t v6; 
  char result; 
  int16_t v8; 
  int16_t v9; 
  int16_t v10; 
  int16_t v11; 
  int16_t v12; 
  int16_t v13; 
  int16_t v14; 
  v14 = *((uint16_t *)&(*off_C00E4230)[7290] + LOBYTE((*off_C00E4230)[9104]));
  v9 = *((uint16_t *)&(*off_C00E4230)[7354] + LOBYTE((*off_C00E4230)[9104]));
  v11 = (v9 + v14) >> 1;
  v10 = (v9 - v14) >> 1;
  if ( BYTE1((*off_C00E4230)[5599]) == 1 )
  {
    v12 = 4092 - 85 * (LOBYTE((*off_C00E4230)[9104]) - 69) - (int16_t)a2 - LOWORD((*off_C00E4230)[9103]);
    if ( HIBYTE((*off_C00E4230)[5625]) != 0 )
      v2 = ((int16_t)((int16_t)a1 * v10) >> 4) + 4 * v11;
    else
      v2 = 16 * v11 + ((int16_t)((int16_t)a1 * v10) >> 2);
    v3 = v12 - v2;
    if ( (int16_t)(v12 - v2) <= 0 )
      v3 = 0;
    if ( v3 != 0 )
      v13 = word_C00E93B0[v3 & 0x3FF] >> (v3 >> 10);
    else
      v13 = 0x7FFF;
  }
  else
  {
    if ( HIBYTE((*off_C00E4230)[5625]) != 0 )
      v4 = ((int16_t)((int16_t)a1 * v10) >> 3) + 8 * v11;
    else
      v4 = 32 * v11 + ((int16_t)((int16_t)a1 * v10) >> 1);
    if ( (int16_t)a2 + v4 <= 0x1FFF )
    {
      v5 = (int16_t)a2 + v4;
      if ( v5 <= 0 )
        LOWORD(v5) = 0;
      v8 = v5;
    }
    else
    {
      v8 = 0x1FFF;
    }
    v6 = 0x1FFF - v8 - LOWORD((*off_C00E4230)[9103]);
    if ( v6 <= 0 )
      v6 = 0;
    if ( v6 != 0 )
      v13 = word_C00E93B0[v6 & 0x3FF] >> (v6 >> 10);
    else
      v13 = 0x7FFF;
  }
  if ( HIWORD((*off_C00E4230)[9106]) == 1 )
  {
    HIWORD((*off_C00E4230)[9614]) = v13;
    if ( v13 != 0 )
      (*off_C00E4230)[9107] = 0x3FFFFFFF / v13;
    else
      (*off_C00E4230)[9107] = 0x40000000;
  }
  else
  {
    sub_C019A590(BYTE2((*off_C00E4230)[9219]), v13);
    HIWORD((*off_C00E4230)[9614]) = v13;
    (*off_C00E4230)[9613] = SHIWORD((*off_C00E4230)[9614]);
    if ( v13 != 0 )
      (*off_C00E4230)[9107] = 0x3FFFFFFF / v13;
    else
      (*off_C00E4230)[9107] = 0x40000000;
    (*off_C00E4230)[9612] = (*off_C00E4230)[9107];
  }
  result = BYTE2((*off_C00E4230)[9106]);
  LOBYTE((*off_C00E4230)[9611]) = result;
  return result;
}
int sub_C01957C0()
{
  return sub_C01963D0();
}
/* integrity/plugin-table checks (anti-tamper): disabled in portable port */
int sub_C0172420() { return 0; }
int sub_C017BB00() { return 0; }
int sub_C01831A0() { return 0; }
int sub_C01880E0() { return 0; }
/* VxD service-table/anti-debug stack trampolines: no-ops in the C port. */
int sub_C0195840() { dword_C00F20BC = 1; return 0; }
int sub_C01958D0() { dword_C00F20BC = 0; return 0; }
int sub_C01955A0() { return sub_C0196B60(); }
int sub_C0195920()
{
  uint8_t *vb;
  if ( BYTE1((*off_C00E4230)[5880]) >= 0x10u )
    return 0;
  if ( BYTE2((*off_C00E4230)[5959]) == 1 || HIBYTE((*off_C00E4230)[9105]) == 2 )
  {
    BYTE2((*off_C00E4230)[5959]) = 0;
    return 0;
  }
  vb = (uint8_t *)(uintptr_t)(*off_C00E4230);
  if ( HIBYTE((*off_C00E4230)[9105]) == 1 )
  {
    sub_C01A6570();
  }
  else
  {
    int v;
    sub_C0195B90();
    sub_C0193910();
    sub_C0199B10();
    sub_C0199CA0();
    sub_C019A000();
    sub_C0199660();
    sub_C01957C0();
    sub_C01964F0();
    sub_C0196B20();
    sub_C01955A0(0);
    sub_C01969B0();
    sub_C0199910();
    sub_C0198670();
    v = sub_C0198F00();
    *(uint16_t *)(vb + 0x960au) = (uint16_t)v;
    sub_C01991D0();
    sub_C0197A90();
    sub_C0197FA0();
    sub_C0197BB0();
    sub_C0197E70();
    sub_C0198DB0();
    sub_C0199330();
    sub_C01940C0();
    {
      uint16_t fl = *(uint16_t *)(vb + 0x8e44u);
      if ( (fl >> 6) & 1u ) { sub_C018C050(); *(uint16_t *)(vb + 0x8e44u) &= (uint16_t)~0x40u; }
      fl = *(uint16_t *)(vb + 0x8e44u);
      if ( (fl >> 7) & 1u ) { sub_C018C3D0(); *(uint16_t *)(vb + 0x8e44u) &= (uint16_t)~0x80u; }
      fl = *(uint16_t *)(vb + 0x8e44u);
      if ( (fl >> 8) & 1u ) { sub_C018CA90(); *(uint16_t *)(vb + 0x8e44u) &= (uint16_t)~0x100u; }
    }
    vb[0x961a] = vb[0x9608];
    *(uint16_t *)(vb + 0x9624) = *(uint16_t *)(vb + 0x62e2u);
    vb[0x961b] = vb[0x9609];
  }
  BYTE2((*off_C00E4230)[5959]) = 0;
  return 0;
}
void sub_C01A6B90() {}
int pvl_nullsub_3() { return 0; }
int pvl_nullsub_4() { return 0; }
int pvl_nullsub_6() { return 0; }
int pvl_nullsub_7() { return 0; }

/* ---- VxD entry points (adapted to plain cdecl) ---- */
int pvl_Control_0(int op, int a2, int a3, int a4, int a5) {
    switch (op) {
      case 0: return sub_C0171860();
      case 1: return sub_C0171870();
      case 5: return sub_C0171890();
      case 27: return sub_C01718A0();
      case 28: return sub_C01718C0();
      case 35: return sub_C0171AA0(a3, a4, a2, (uint32_t *)pvl_host_ptr((uint32_t)a5));
      default: return op;
    }
}
int pvl_PM_0(int a1, int a2, uint16_t *a3) {
    (void)a1; (void)a2; (void)a3;
    return 0;
}
int unkserv_0() { return sub_C01718D0(); }
int unkserv_1(char *a1) { return sub_C01718E0(a1); }
int unkserv_2() { return sub_C01722C0(); }
int unkserv_3() { return sub_C01724E0(); }
int unkserv_4(int a1) { return sub_C01725C0(a1); }
int unkserv_5(int a1) { return sub_C0172800(a1); }
int unkserv_6(int a1, int a2) { return sub_C0172B60(a2, a1); }
int unkserv_7(int a1, int a2) { return sub_C0172CC0(a2, a1); }
int unkserv_8() { return sub_C0172C60(); }
int unkserv_9() { return sub_C0172C80(); }
int unkserv_a() { return sub_C0172CA0(); }
int unkserv_b(int a1, int a2, uint16_t a3) { (void)a1; (void)a2; return sub_C0173C10(a3, NULL); }
int unkserv_c() { return sub_C0171BC0(); }
int unkserv_d(int a1) { return sub_C0172660(a1); }

/* ---- template entry thunks (in-image tail jumps into vector kernels) ---- */
int sub_C01A73B4(uint32_t *a1, int a2) { return sub_C01A73C2(a1, a2); }
int sub_C01A7690(uint32_t *a1, int a2, __m128 *a3, int a4) { return sub_C01A769E(a1, a2, a3, a4); }
int sub_C01A7ADC(uint32_t *a1, int a2) { return sub_C01A7AEA(a1, a2); }
int sub_C01A7D2C(uint32_t *a1, int a2, __m128 *a3, int a4) { return sub_C01A7D3A(a1, a2, a3, a4); }
int sub_C01ACAE8() { return sub_C01ACAF6(); }

/* sub_C01A8838(a1=voice or -1, a2=op 1..6) - backend query/meter API.
 * Reconstructed from 0x1A8838 disassembly + jump table at 0x95BF0. */
int sub_C01A8838(int a1, int a2) {
    int result = 0;
    dword_C0159778 = dword_C0159778 + 1;
    if ((unsigned int)(a2 - 1) <= 5) {
        switch (a2) {
          case 1: { /* idle / quiescent check over both 4-lane contexts */
            int ctx;
            result = 1;
            for (ctx = 0; ctx < 2; ++ctx) {
                uint32_t cb = (uint32_t)(0x70u + (uint32_t)ctx * 0x4AAE0u);
                if (*(uint32_t *)(uintptr_t)(g_arena + cb + 0x1714) != 0 ||
                    *(uint32_t *)(uintptr_t)(g_arena + cb + 0x16FC) != 0 ||
                    *(uint32_t *)(uintptr_t)(g_arena + cb + 0x170C) != 0) {
                    result = 0; break;
                } else {
                    __m128 v = *(__m128 *)(uintptr_t)(g_arena + cb + 0x4AA90);
                    __m128 bad = _mm_or_ps(_mm_cmplt_ps(v, xmmword_C0095B20),
                                           _mm_cmpnle_ps(v, xmmword_C0095B30));
                    if (pvl_mm_lane_i32(bad,0) != 0 || pvl_mm_lane_i32(bad,1) != 0 ||
                        pvl_mm_lane_i32(bad,2) != 0 || pvl_mm_lane_i32(bad,3) != 0) {
                        result = 0; break;
                    }
                }
            }
            break;
          }
          case 2: result = 0; break;
          case 3: case 4: case 5: {
            uint32_t cb = 0x70u + (uint32_t)((a1 >> 2) & 1) * 0x4AAE0u;
            uint32_t slot = (uint32_t)(a1 & 3);
            uint32_t off = (a2 == 3) ? 0x10A0u : (a2 == 4) ? 0x4AA90u : 0x4AAA0u;
            float lvl = *(float *)(uintptr_t)(g_arena + cb + off + slot * 4u);
            PVL_SET_CTX(g_arena + cb);
            result = (int)(*(float *)(uintptr_t)(g_arena + 0x1595A8u) * lvl);
            break;
          }
          case 6: { /* active voice count */
            int v;
            result = 0;
            for (v = 0; v < 8; ++v) {
                uint32_t g = (uint32_t)(v >> 2);
                uint32_t slot = (uint32_t)(v & 3);
                uint32_t bit = 1u << slot;
                uint32_t off = g * 0x4AAE0u;
                uint32_t cb = 0x70u + off;
                if ((*(uint32_t *)(uintptr_t)(g_arena + cb + 0x4AAD0u) & bit) ||
                    (*(uint32_t *)(uintptr_t)(g_arena + cb + 0x16FCu) & bit)) {
                    ++result;
                } else {
                    uint32_t bits = *(uint32_t *)(uintptr_t)(g_arena + cb + 0x4AA90u + slot * 4u);
                    if (bits > 0xAF800000u) ++result;
                }
            }
            break;
          }
          default: result = 0; break;
        }
    }
    dword_C0159778 = dword_C0159778 - 1;
    return result;
}

/* sub_C01A93EC(voice 0..7, mode 1..3, enable) - backend lane enable writer.
 * Reconstructed from 0x1A93EC disassembly + jump table at 0x95C38. */
int sub_C01A93EC(int a1, int a2, int a3) {
    uint32_t ctx, slot, value;
    if ((unsigned int)a1 >= 8) return -1;
    dword_C0159778 = dword_C0159778 + 1;
    ctx = 0x70u + (uint32_t)(a1 >> 2) * 0x4AAE0u;
    slot = (uint32_t)(a1 & 3);
    PVL_SET_CTX(g_arena + ctx);
    value = a3 ? 0xFFFFFFFFu : 0u;
    switch (a2) {
      case 1:
        *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x4AA50u + slot * 4u) = value;
        break;
      case 2:
        *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x4AA60u + slot * 4u) = value;
        *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x4AAB0u + (2u * slot + 1u) * 4u) = value;
        *(uint32_t *)(uintptr_t)(dword_C016CF18 + 0x4AAB0u + slot * 8u) = value;
        break;
      case 3:
        *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x4AA70u + slot * 4u) = value;
        break;
      default:
        dword_C0159778 = dword_C0159778 - 1;
        return -1;
    }
    dword_C0159778 = dword_C0159778 - 1;
    return 0;
}

/* sub_C01A9718(voice 0..7, op 1..3, enable) - backend lane state selector.
 * Reconstructed from 0x1A9718 disassembly + jump table at 0x95C44. */
int sub_C01A9718(int a1, int a2, int a3) {
    uint32_t ctx, slot, off, bit;
    if ((unsigned int)a1 >= 8) return -1;
    dword_C0159778 = dword_C0159778 + 1;
    off = (uint32_t)(a1 >> 2) * 0x4AAE0u;
    slot = (uint32_t)(a1 & 3);
    ctx = 0x70u + off;
    bit = 1u << slot;
    PVL_SET_CTX(g_arena + ctx);
    switch (a2) {
      case 1: {
        uint32_t *p = (uint32_t *)(uintptr_t)(g_arena + ctx + 0x1700u);
        uint32_t a = *p;
        uint32_t b = *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x1704u);
        uint32_t c = *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x1708u);
        if (a3) *p = a | bit; else *p = a & ~bit;
        a = *p;
        *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x16FCu) = (a & b) | (~a & c);
        break;
      }
      case 2: {
        if (a3) {
          *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x4AAD0u) |= bit;
          *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x1714u) |= bit;
          *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x1720u + slot * 4u) = dword_C015A860;
          *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x1730u + slot * 4u) = 0xFFFFFFFFu;
          *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x1710u) &= ~bit;
        } else {
          *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x4AAD0u) &= ~bit;
          *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x1714u) &= ~bit;
        }
        break;
      }
      case 3:
        *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x1730u + slot * 4u) = 0;
        *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x170Cu) = 0x89Du;
        *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x1710u) &= ~bit;
        break;
      default:
        break;
    }
    dword_C0159778 = dword_C0159778 - 1;
    return 0;
}

/* sub_C01A8B18 - backend full lane reset (wait-for-quiescence state reset).
 * Reconstructed from 0x1A8B18 disassembly + jump table at 0x95C14; the IDA
 * decompilation lost the lane-state switch and post-reset coefficient blocks. */
int sub_C01A8B18() {
    int i, ctxn, lane;
    dword_C0159778 = dword_C0159778 + 1;
    if (dword_C015973C != 0) {
        dword_C0159778 = dword_C0159778 - 1;
        return 0;
    }
    for (ctxn = 0; ctxn < 2; ++ctxn) {
        uint32_t ctx = 0x70u + (uint32_t)ctxn * 0x4AAE0u;
        int v3, v4, v5;
        PVL_SET_CTX(g_arena + ctx);
        v3 = sub_C01ACC90();
        v4 = sub_C01AA7D0(v3);
        v5 = sub_C01AAC30(v4);
        sub_C01AC8AC(v5);
        for (lane = 0; lane < 4; ++lane) {
            int state = (int)(int8_t)g_arena[ctx + 0x16F0u + (uint32_t)lane];
            uint32_t prev = dword_C0159770;
            uint32_t now = (uint32_t)(uintptr_t)A(0x1ad004u);
            if (state == 1) {
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x16F4u) = (uint32_t)(uintptr_t)A(0x1a73b4u);
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x16F8u) = (uint32_t)(uintptr_t)A(0x1a7690u);
            } else if (state == 2) {
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x16F4u) = (uint32_t)(uintptr_t)A(0x1a7adcu);
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x16F8u) = (uint32_t)(uintptr_t)A(0x1a7d2cu);
            }
            dword_C0159770 = now;
            dword_C015976C = (uint32_t)(uintptr_t)A(0x1ab874u);
            if (now != prev) {
                int v15;
                int v12 = dword_C0159740;
                int v11 = dword_C0159764;
                float *v10 = (float *)pvl_host_ptr(off_C0159768);
                g_arena[(0x15A868u + 3u)] = 0;
                sub_C01A6E3C((intptr_t)&v15, v10, v11, (uint32_t)(uintptr_t)pvl_guest_ptr(&dword_C0159744), v12, &dword_C0159724);
            }
            sub_C01AC8D0(state, lane);
            if (state == 1) {
                uint32_t a = dword_C015A860, b = dword_C015A864;
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0xCD0u + (uint32_t)lane * 4u) = a;
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x14D0u + (uint32_t)lane * 4u) = a;
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0xA70u + (uint32_t)lane * 4u) = a;
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0xCE0u + (uint32_t)lane * 4u) = b;
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x270u + (uint32_t)lane * 4u) = a;
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x280u + (uint32_t)lane * 4u) = b;
            } else if (state == 2) {
                uint32_t a = dword_C015A860;
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x1060u + (uint32_t)lane * 4u) = a;
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x1430u + (uint32_t)lane * 4u) = a;
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x1360u + (uint32_t)lane * 4u) = a;
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x600u + (uint32_t)lane * 4u) = a;
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x9D0u + (uint32_t)lane * 4u) = a;
                *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x900u + (uint32_t)lane * 4u) = a;
            }
            *(uint32_t *)(uintptr_t)(g_arena + ctx + 0x4AAD0u) &= ~(1u << lane);
        }
    }
    dword_C015973C = 1;
    dword_C0159778 = dword_C0159778 - 1;
    return 0;
}


/* generated bodies */
void pvl_nullsub_2(int a1)
{
  ;
}
void sub_C00F208C()
{
  ;
}
BOOL sub_C0171860()
{
  return sub_C01A80E8() == 0;
}
int sub_C0171870()
{
  if ( sub_C01A80E8() != 0 )
    return 0;
  sub_C0171BE0();
  return 1;
}
int sub_C0171890()
{
  sub_C0172280();
  return 1;
}
int sub_C01718A0()
{
  if ( sub_C01A80E8() != 0 )
    return 0;
  sub_C0171BE0();
  return 1;
}
int sub_C01718C0()
{
  sub_C0172280();
  return 1;
}
int sub_C01718D0()
{
  return 352;
}
int sub_C01718E0(char *a1)
{
  strcpy(a1, "SVL Ver.0.20d");
  return 0;
}
int sub_C0171910(int a1, uint32_t *a2, int a3, char *a4)
{
  int result; 

  switch ( a1 )
  {
    case 0:
      result = sub_C01718D0();
      break;
    case 1:
      result = sub_C01718E0((char *)pvl_host_ptr((uint32_t)(uintptr_t)a4));
      break;
    case 2:
      result = sub_C01722C0(a1);
      break;
    case 3:
      result = sub_C01724E0(a1);
      break;
    case 4:
      if ( a2 == (uint32_t *)44100 )
      {
        if ( a3 == 44100 )
        {
          sub_C01725C0(44100);
          result = 0;
        }
        else
        {
          result = -1;
        }
      }
      else
      {
        result = -1;
      }
      break;
    case 5:
      result = sub_C0172800(a2);
      break;
    case 6:
      result = sub_C0172B60((uint8_t *)pvl_host_ptr((uint32_t)a2[0]),
                            (int)a2[1]);
      break;
    case 7:
      result = sub_C0171A10(a2);
      break;
    case 8:
      result = sub_C0172C60(a1);
      break;
    case 9:
      result = sub_C0172C80(a1);
      break;
    case 10:
      result = sub_C0172CA0(a1);
      break;
    case 11:
      result = sub_C0173C10(a3, (uint8_t *)pvl_host_ptr((uint32_t)(uintptr_t)a4));
      break;
    case 12:
      result = sub_C0171BC0(a1);
      break;
    case 13:
      result = sub_C0172660(a2);
      break;
    default:
      result = 50;
      break;
  }
  return result;
}
int sub_C0171A10(uint32_t *a1)
{
  uint64_t v1; 
  int v2; 
  uint64_t v3; 
  uintptr_t v5[5];
  int v6; 
  uintptr_t base;

  v1 = pvl_rdtsc();
  v6 = v1;
  base = (uintptr_t)pvl_host_ptr((uint32_t)a1[3]);
  v5[0] = base;
  v5[3] = base + 24576;
  v5[1] = base + 0x2000;
  v5[2] = base + 0x4000;
  sub_C0173310(v5, a1[1], a1[0]);
  v2 = sub_C0173C10(0x11u, 0);
  v3 = pvl_rdtsc();
  v5[4] = v3;
  *a1 = v3 - v6;
  if ( v2 != 0 )
  {
    a1[4] = 0;
    return v2;
  }
  else
  {
    a1[4] = sub_C0172640();
    return 0;
  }
}
int sub_C0171AA0(int a1, int a2, int a3, uint32_t *a4)
{
  int v4; 
  void *v6; 
  unsigned int v7; 
  unsigned int *v8; 
  uint8_t v9[12]; 
  int v10; 
  int v11; 

  v4 = a4[4];
  if ( a1 == 0 )
    return 0;
  if ( a1 == -1 )
    return 1;
  if ( v4 == 0 )
    return 9;
  v10 = sub_C0171910(a1,
                     (uint32_t *)pvl_host_ptr(*(uint32_t *)(uintptr_t)pvl_host_ptr(v4 + 12)),
                     *(uint32_t *)(uintptr_t)pvl_host_ptr(v4 + 8),
                     (char *)pvl_host_ptr(*(uint32_t *)(uintptr_t)pvl_host_ptr(v4 + 20)));
  v6 = (void *)pvl_host_ptr(a4[6]);
  if ( v6 != NULL )
  {
    v11 = 0;
    v7 = a4[7];
    if ( v7 > 0x1C )
      v7 = 28;
    memcpy(v6, v9, v7);
    v8 = (unsigned int *)pvl_host_ptr(a4[8]);
    if ( v8 != NULL )
      *v8 = v7;
  }
  return 0;
}
int sub_C0171B40(int a1, uint8_t a2, int16_t a3)
{
  return sub_C0171B80((a1 << 24) | (uint16_t)(a3 << 8) | (a2 << 16) | 0xF0);
}
int sub_C0171B80(int a1)
{
  int result; 

  result = a1;
  dword_C00E4248[dword_C00E6248++] = a1;
  if ( dword_C00E6248 >= 2048 )
    dword_C00E6248 = 0;
  return result;
}
int sub_C0171BC0()
{
  return 8;
}
void sub_C0171BE0()
{
  int v0; 
  int v1; 
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  int j; 
  int i; 
  int k; 
  uint8_t v9[136]; 

  if ( dword_C00E6258 == 0 )
  {
    v0 = sub_C0172160(v9, 0);
    if ( dword_C00E6254 == 0 )
    {
      v1 = sub_C01721D0(v0);
      for ( i = 0; i < 8; ++i )
      {
        off_C00E4230 = (int (*)[16384])&dword_C0095F10[10009 * i];
        dword_C0095F00 = 44100;
        dword_C0095F10[10009 * i] = i;
        LOBYTE((*off_C00E4230)[5881]) = 8;
        BYTE1((*off_C00E4230)[5881]) = i;
        HIWORD((*off_C00E4230)[9114]) = 3;
        LOBYTE((*off_C00E4230)[9115]) = 127;
        LOBYTE((*off_C00E4230)[6326]) = -1;
        LOBYTE((*off_C00E4230)[8830]) = 0;
        LOBYTE((*off_C00E4230)[8832]) = -1;
        BYTE1((*off_C00E4230)[8832]) = 0;
        BYTE2((*off_C00E4230)[8832]) = 1;
        for ( j = 0; j < 16; ++j )
        {
          *((uint8_t *)&(*off_C00E4230)[8861] + j) = 0;
          *((uint8_t *)&(*off_C00E4230)[8865] + j) = 0;
          *((uint8_t *)&(*off_C00E4230)[8869] + j) = 127;
          *((uint8_t *)&(*off_C00E4230)[8873] + j) = 127;
        }
        (*off_C00E4230)[9102] = 4096;
        LOBYTE((*off_C00E4230)[9104]) = 60;
        BYTE1((*off_C00E4230)[9104]) = 60;
        BYTE2((*off_C00E4230)[9104]) = 1;
        HIBYTE((*off_C00E4230)[9105]) = 0;
        LOBYTE((*off_C00E4230)[9106]) = 0;
        HIBYTE((*off_C00E4230)[5961]) = 1;
        BYTE2((*off_C00E4230)[5962]) = 1;
        v2 = sub_C0189A10();
        v3 = sub_C019EB60(v2);
        v4 = sub_C019EB00(v3);
        sub_C0172250(v4);
        sub_C019A320();
        sub_C01958A0();
        sub_C01942A0();
        sub_C0191BD0();
        sub_C018ED90();
        sub_C018E9B0();
        sub_C018D920();
        sub_C01743E0();
        sub_C018A030();
        sub_C0188150();
        sub_C0186550();
        sub_C01860E0();
        sub_C01821A0();
        sub_C0180120();
        v1 = sub_C017F8C0();
      }
      v0 = sub_C0172230(v1);
      dword_C00E6254 = 1;
    }
    v5 = sub_C01A8260(v0);
    for ( k = 0; k < 8; ++k )
    {
      off_C00E4230 = (int (*)[16384])&dword_C0095F10[10009 * k];
      sub_C017D480(16, 26, 0);
      v5 = sub_C01743A0(dword_C00E4234, k);
    }
    sub_C01721D0(v5);
    for ( k = 0; k < 8; ++k )
    {
      uint8_t *vbase;
      off_C00E4230 = (int (*)[16384])&dword_C0095F10[10009 * k];
      sub_C017CBF0(0);
      vbase = (uint8_t *)&dword_C0095F10[10009 * k];
      if ( *(uint8_t *)(vbase + 0x90b4) == 0 )
      {
        *(uint8_t *)(vbase + 0x90b4) = 1;
        sub_C017BF10();
        sub_C017C040(2);
        sub_C0174160();
      }
      sub_C0174460();
      *(uint8_t *)(vbase + 0x5d1e) = 0;
      *(uint32_t *)(vbase + 0x04) = 0;
      *(uint32_t *)(vbase + 0x08) = 0;
      *(uint32_t *)(vbase + 0x0c) = 0;
      *(uint32_t *)(vbase + 0x10) = 0;
      *(uint32_t *)(vbase + 0x14) = 0;
      *(uint32_t *)(vbase + 0x18) = 0;
      *(uint32_t *)(vbase + 0x1c) = 0;
      *(uint8_t *)(vbase + 0x90b5) = 0;
      *(uint16_t *)(vbase + 0x90ba) = 0xffff;
      *(uint16_t *)(vbase + 0x90b8) = *(uint16_t *)(vbase + 0x90ba);
      *(uint16_t *)(vbase + 0x90b6) = *(uint16_t *)(vbase + 0x90b8);
    }
    dword_C00E6258 = 1;
  }
}
int sub_C01721A0()
{
  ;

  return 0;
}
int sub_C0172250()
{
  return 0;
}
int sub_C0172280()
{
  int v0; 
  int v2[34]; 

  v0 = sub_C0172160(v2, 0);
  sub_C01AA614(v0);
  sub_C01721B0(v2);
  return 0;
}
int sub_C01722C0()
{
  int j; 
  int v2[34]; 
  unsigned int i; 

  if ( dword_C0095F04 != 0 )
    return -1;
  sub_C0172420();
  sub_C016D1BA();
  sub_C0172160(v2, 0);
  sub_C01721D0();
  sub_C019E7A0(0);
  for ( i = 0; i < dword_C00E4234; ++i )
  {
    off_C00E4230 = (int (*)[16384])&dword_C0095F10[10009 * i];
    BYTE1(dword_C0095F10[10009 * i + 9261]) = 0;
  }
  dword_C00E423C = 0;
  dword_C0095F04 = 1;
  for ( j = 0; j < 8; ++j )
  {
    off_C00E4230 = (int (*)[16384])&dword_C0095F10[10009 * j];
    sub_C017D480(16, 26, 0);
    sub_C01743A0(dword_C00E4234, j);
  }
  for ( i = 0; i < dword_C00E4234; ++i )
    ;
  sub_C0172230();
  sub_C01721B0(v2);
  return 0;
}
int sub_C0172490(int a1)
{
  sub_C01AA718();
  return a1;
}
int sub_C01724E0()
{
  int v1; 
  int v2; 
  int v3[34]; 
  unsigned int i; 

  sub_C0171B80(-1);
  if ( dword_C0095F04 == 0 )
    return 0;
  dword_C0095F04 = 0;
  sub_C0172160(v3, 0);
  v1 = sub_C01721D0();
  sub_C0195840(v1);
  for ( i = 0; dword_C00E4234 > i; ++i )
  {
    off_C00E4230 = (int (*)[16384])&dword_C0095F10[10009 * i];
    sub_C018D020();
  }
  sub_C01958D0();
  v2 = sub_C019E770(0);
  sub_C01A8DC0(v2);
  sub_C0172230();
  sub_C01721B0(v3);
  sub_C016D26E();
  return 0;
}
int sub_C01725C0(int a1)
{
  int v2[34]; 

  sub_C0172160(v2, 0);
  dword_C0095F00 = sub_C019A2C0(a1);
  dword_C00E4238 = 5120 * dword_C0095F00 / 0x3E8u;
  dword_C00E423C = 0;
  dword_C00E4240 = 1;
  sub_C01721B0(v2);
  sub_C0172420();
  return 0;
}
int sub_C0172640()
{
  return sub_C01A8838(-1, 6);
}
int sub_C0172660(int a1)
{
  int j; 
  int i; 

  if ( a1 < 0 )
    return -1;
  if ( a1 > 8 )
    a1 = 8;
  if ( dword_C00E4234 != a1 )
  {
    sub_C01721D0();
    if ( dword_C00E4234 <= (unsigned int)a1 )
    {
      for ( i = dword_C00E4234; i < a1; ++i )
      {
        off_C00E4230 = (int (*)[16384])&dword_C0095F10[10009 * i];
        sub_C017C040(2);
      }
    }
    else
    {
      sub_C0195840(a1);
      for ( i = a1; dword_C00E4234 > (unsigned int)i; ++i )
      {
        off_C00E4230 = (int (*)[16384])&dword_C0095F10[10009 * i];
        sub_C0182450();
        sub_C0195920();
      }
      sub_C01958D0();
    }
    dword_C00E4234 = a1;
    for ( j = 0; j < 8; ++j )
    {
      off_C00E4230 = (int (*)[16384])&dword_C0095F10[10009 * j];
      sub_C017D480(16, 26, 0);
      sub_C01743A0(dword_C00E4234, j);
    }
    sub_C01A8710(a1);
    sub_C0172230();
  }
  sub_C0172420();
  return a1;
}
int sub_C0172800(int a1)
{
  uint32_t v2; 
  int v3[34]; 
  unsigned int i; 

  if ( dword_C0095F04 == 0 )
    return 0;
  sub_C0171B80(a1);
  sub_C0172160(v3, 0x400u);
  sub_C01721D0();
  for ( i = 0; dword_C00E4234 > i; ++i )
    sub_C0172A30(i, a1);
  sub_C0172230();
  v2 = sub_C01721B0(v3);
  return sub_C01728A0(v2);
}
int sub_C01728A0()
{
  int v1; 
  int v2; 
  int v3; 
  int v4; 

  v4 = 0;
  sub_C01721D0();
  off_C00E4230 = (int (*)[16384])dword_C0095F10;
  v1 = *((uint8_t *)&dword_C0095F10[4941] + 110 * (uint8_t)byte_C009BAF1 + 2)
     + (*((uint8_t *)&dword_C0095F10[4941] + 110 * (uint8_t)byte_C009BAF1 + 1) << 8);
  if ( HIWORD(((uint32_t*)&dword_C009BC54)[3292]) != v1 )
  {
    HIWORD((*off_C00E4230)[9261]) = v1;
    v4 = HIWORD((*off_C00E4230)[9261]) | 0x10000;
  }
  v2 = *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 3);
  if ( LOWORD((*off_C00E4230)[9262]) != v2 )
  {
    LOWORD((*off_C00E4230)[9262]) = v2;
    v4 |= LOWORD((*off_C00E4230)[9262]) | 0x20000;
  }
  v3 = LOWORD((*off_C00E4230)[1]);
  if ( HIWORD((*off_C00E4230)[9262]) != v3 )
  {
    HIWORD((*off_C00E4230)[9262]) = v3;
    v4 |= HIWORD((*off_C00E4230)[9262]) | 0x40000;
  }
  sub_C0172230();
  return v4;
}
int *sub_C0172A30(int a1, int a2)
{
  int *result; 
  int v3; 
  int *v4; 
  uint8_t v5; 
  uint8_t v6; 
  int *v7; 

  off_C00E4230 = (int (*)[16384])&dword_C0095F10[10009 * a1];
  a2 &= 0x7F7FFFu;
  v7 = &a2;
  if ( (a2 & 0x80u) == 0 )
  {
    result = (int *)off_C00E4230;
    if ( BYTE1((*off_C00E4230)[9261]) == 0 )
      return result;
    v6 = byte_C00E6260[(uint8_t)(BYTE1((*off_C00E4230)[9261]) & 0x70) >> 4] - 1;
  }
  else if ( (uint8_t)a2 >= 0xF0u )
  {
    v6 = byte_C00E6268[a2 & 0xF];
    BYTE1((*off_C00E4230)[9261]) = 0;
  }
  else
  {
    v6 = byte_C00E6260[(uint8_t)(a2 & 0x70) >> 4];
    BYTE1((*off_C00E4230)[9261]) = a2;
  }
  result = (int *)v6;
  if ( v6 <= 3u )
  {
    while ( 1 )
    {
      v5 = v6--;
      result = (int *)v5;
      if ( v5 == 0 )
        break;
      v4 = v7;
      v7 = (int *)((char *)v7 + 1);
      v3 = (int)v4;
      LOBYTE(v3) = *(uint8_t *)v4;
      sub_C01746A0(3, v3);
    }
  }
  return result;
}
int sub_C0172B60(uint8_t *a1, int a2)
{
  int v3[34]; 
  unsigned int i; 

  if ( dword_C0095F04 == 0 )
    return 0;
  sub_C0172160(v3, 0x400u);
  sub_C01721D0();
  for ( i = 0; dword_C00E4234 > i; ++i )
    sub_C0172C00(i, a1, a2);
  sub_C0172230();
  sub_C01721B0(v3);
  return sub_C01728A0();
}
int *sub_C0172C00(int a1, uint8_t *a2, int a3)
{
  int *result; 
  int v4; 
  uint8_t *v5; 

  result = &dword_C0095F10[10009 * a1];
  off_C00E4230 = (int (*)[16384])result;
  while ( --a3 >= 0 )
  {
    v5 = a2++;
    v4 = (int)v5;
    LOBYTE(v4) = *v5;
    result = (int *)sub_C01746A0(3, v4);
  }
  return result;
}
int sub_C0172C60()
{
  return 0;
}
int sub_C0172C80()
{
  return 0;
}
int sub_C0172CA0()
{
  return 0;
}
int sub_C0172CC0(uint16_t *a1, int a2)
{
  int v3; 
  uint32_t v4; 
  unsigned int v5; 
  int v6; 
  int v7[34]; 
  int v8; 
  unsigned int v9; 
  uint8_t v10[136]; 
  int v11; 

  v11 = 1;
  if ( dword_C0095F04 == 0 )
    return sub_C0173200(-1, a1, a2);
  sub_C0172F80();
  v8 = dword_C00E6280++;
  if ( v8 <= 0 )
  {
    v3 = sub_C0172F20(v10, 1024);
    while ( a2 > 0 )
    {
      if ( dword_C00E4240 != 0 )
        v11 = sub_C0173060(v3);
      if ( a2 << 10 < (unsigned int)dword_C00E423C )
      {
        dword_C00E4240 = 0;
        v6 = dword_C0095EC8;
        v5 = a2;
        sub_C0173040();
      }
      else
      {
        dword_C00E4240 = 1;
        v6 = dword_C0095EC8;
        v5 = a2 / (((a2 << 10) - dword_C00E423C) / (unsigned int)dword_C00E4238 + 1);
        dword_C00E423C += dword_C00E4238;
      }
      dword_C00E627C = v6;
      dword_C00E423C -= v5 << 10;
      v9 = v5;
      if ( v6 != 0 )
      {
        sub_C0172160(v7, 0x400u);
        sub_C01725C0(dword_C0095F00);
        v4 = sub_C01721B0(v7);
        sub_C0173050(v4);
        dword_C00E423C = 0;
        *a1 = 0;
        sub_C0172F80();
        dword_C00E627C = 0;
        if ( dword_C00E4238 != 0 )
          break;
      }
      v11 = sub_C0173230(a1, v9);
      if ( v11 != 0 )
        break;
      a1 += v9;
      v3 = v9;
      a2 -= v9;
    }
    dword_C00E6280 = 0;
    sub_C0172F60(v10);
    return v11;
  }
  else
  {
    --dword_C00E6280;
    return sub_C0173200(0, a1, a2);
  }
}
void sub_C0173040()
{
  sub_C0172F80();
}
void sub_C0173050()
{
  sub_C0172F80();
}
int sub_C0173060()
{
  int v0; 
  int v1; 
  char v3; 

  v0 = sub_C01721D0();
  dword_C0095EFC = 1;
  sub_C0195840(v0);
  if ( dword_C00E4234 != 0 )
  {
    v3 = dword_C00E6278;
    off_C00E4230 = (int (*)[16384])dword_C0095F10;
    v1 = sub_C01A9718(dword_C0095F10[0], 1, HIBYTE(((uint32_t*)&dword_C009B504)[214]));
    if ( (v3 & 1) != 0 )
      sub_C019EB90(v1);
    else
      sub_C0173130(v1);
    sub_C0195920();
  }
  sub_C01958D0();
  ++dword_C00E6278;
  dword_C0095EFC = 0;
  sub_C0172230();
  return dword_C0095EC8;
}
int *sub_C0173130()
{
  int *result; 
  char v1; 
  char v2; 

  result = (int *)off_C00E4230;
  if ( BYTE1((*off_C00E4230)[5877]) != 0 )
  {
    result = (int *)off_C00E4230;
    if ( BYTE2((*off_C00E4230)[8828]) != LOBYTE((*off_C00E4230)[9108]) )
    {
      v1 = (char)(BYTE2((*off_C00E4230)[8828]) - LOBYTE((*off_C00E4230)[9108])) >> 2;
      if ( v1 == 0 )
        v1 = 1;
      v2 = v1 + LOBYTE((*off_C00E4230)[9108]);
      LOBYTE((*off_C00E4230)[9108]) = v2;
      LOBYTE((*off_C00E4230)[5913]) = 2 * (v2 & 0xBF);
      HIBYTE((*off_C00E4230)[5912]) = v2;
      return (int *)v2;
    }
  }
  return result;
}
int sub_C0173200(int a1, void *a2, int a3)
{
  memset(a2, 0, 2 * a3);
  return a1;
}
int sub_C0173230(void *a1, int a2)
{
  int v3; 
  unsigned int i; 
  int v5; 

  v5 = 0;
  if ( dword_C0095F08 != 0 )
  {
    for ( i = 0; i < dword_C00E4234; ++i )
    {
      if ( (uint8_t)byte_C009BC53[40036 * i] != 255 )
      {
        v3 = 1;
        goto LABEL_9;
      }
    }
    v3 = 0;
  }
  else
  {
    v3 = 0;
  }
LABEL_9:
  if ( v3 != 0 )
    return sub_C01A7020(a1, a2);
  memset(a1, 0, 2 * a2);
  return v5;
}
int sub_C0173310(uintptr_t *a1, unsigned int a2, unsigned int a3)
{
  unsigned int v4; 
  int v5; 
  uint16_t *v6; 
  int v7[34]; 
  int v8; 
  int v9; 
  int v10; 
  int v11[34]; 
  unsigned int v12; 
  int v13; 
  signed int v14; 
  uint16_t *v15; 
  uintptr_t v16;
  uintptr_t v17;
  uintptr_t i;
  int v19; 
  uint8_t v20[160]; 
  uintptr_t plane_bundle[4];

  v19 = 1;
  v9 = sub_C0173C00();
  if ( dword_C0095F04 == 0 )
    return sub_C0173710(-1, a1, a2);
  if ( (int)a2 <= 0 )
    return 0;
  sub_C0172F80();
  v8 = dword_C00E6828++;
  if ( v8 <= 0 )
  {
    v14 = a2;
    if ( dword_C00E682C != 0 )
    {
      a3 = (a3 + dword_C00E682C) >> 1;
      dword_C00E6830 = (unsigned int)(dword_C00E6834 + dword_C00E6830) >> 1;
    }
    dword_C00E682C = a3;
    dword_C00E6834 = dword_C00E6830;
    sub_C0172F20(v11, 0x400u);
    sub_C01737A0(v20);
    v13 = sub_C0173C00() - v9;
    v10 = sub_C01A9EE8(v20, a2, a2 * a3);
    v9 = sub_C0173C00();
    v12 = (a2 * (a3 - dword_C00E6830) - v10) / a2;
    v15 = (uint16_t *)(uintptr_t)a1[0];
    v16 = a1[1];
    v17 = a1[2];
    for ( i = a1[3]; (int)a2 > 0; i += (uintptr_t)(2 * v10) )
    {
      if ( dword_C00E4240 != 0 )
        v19 = sub_C0173060();
      if ( a2 << 10 < dword_C00E423C )
      {
        dword_C00E4240 = 0;
        v5 = dword_C0095EC8;
        v4 = a2;
        sub_C0173040();
      }
      else
      {
        dword_C00E4240 = 1;
        v5 = dword_C0095EC8;
        v4 = a2 / (((a2 << 10) - dword_C00E423C) / dword_C00E4238 + 1);
        dword_C00E423C += dword_C00E4238;
      }
      dword_C00E627C = v5;
      dword_C00E423C -= v4 << 10;
      v10 = v4;
      v6 = v15;
      if ( v5 != 0 )
      {
        sub_C0172160(v7, 0x400u);
        sub_C01725C0(dword_C0095F00);
        sub_C01721B0(v7);
        sub_C0173050();
        dword_C00E423C = 0;
        *v6 = 0;
        sub_C0172F80();
        dword_C00E627C = 0;
        if ( dword_C00E4238 != 0 )
          break;
      }
      v13 += sub_C0173C00() - v9;
      plane_bundle[0] = (uintptr_t)v15;
      plane_bundle[1] = v16;
      plane_bundle[2] = v17;
      plane_bundle[3] = i;
      v19 = sub_C0173B20(plane_bundle, v20, v10, v12);
      if ( v19 != 0 )
        break;
      v9 = sub_C0173C00();
      a2 -= v10;
      v10 *= 2;
      v15 += v10;
      v16 += 2 * v10;
      v17 += 2 * v10;
    }
    dword_C00E6828 = 0;
    sub_C0172F60(v11);
    v13 += sub_C0173C00() - v9;
    dword_C00E6830 = v13 / v14;
  }
  else
  {
    --dword_C00E6828;
    return sub_C0173710(0, a1, a2);
  }
  return v19;
}
int sub_C0173710(int a1, uintptr_t *a2, int a3)
{
  size_t n = (size_t)(4 * ((unsigned int)(4 * a3) >> 2));
  int k;
  for (k = 0; k < 4; ++k) {
    uintptr_t p = a2 ? a2[k] : 0;
    if (p) memset((void *)p, 0, n);
  }
  return a1;
}

void sub_C01737A0(uint8_t *a1)
{
  uint8_t v1[8]; 
  unsigned int i; 

  sub_C01721D0();
  for ( i = 0; dword_C00E4234 > i; ++i )
  {
    off_C00E4230 = (int (*)[16384])&dword_C0095F10[10009 * i];
    sub_C0173880(v1);
    *(uint32_t *)(a1 + 4 * i) = dword_C00E6408[v1[0]];
    *(uint32_t *)(a1 + 4 * i + 32) = dword_C00E6408[v1[1]];
    *(uint32_t *)(a1 + 4 * i + 64) = dword_C00E6408[v1[2]];
    *(uint32_t *)(a1 + 4 * i + 96) = dword_C00E6428[v1[3]];
    *(uint32_t *)(a1 + 4 * i + 128) = dword_C00E6428[v1[4]];
  }
  sub_C0172230();
}
int sub_C0173880(uint8_t *a1)
{
  char v2; 
  uint8_t v3; 
  uint16_t v4; 
  int16_t v5; 
  uint16_t v6; 

  if ( a1 == NULL )
    return 0;
  if ( dword_C0095F04 != 0 && dword_C0095F08 != 0 && HIBYTE((*off_C00E4230)[5968]) != 255 )
  {
    if ( BYTE1((*off_C00E4230)[5864]) != 0 || BYTE1((*off_C00E4230)[5880]) != BYTE2((*off_C00E4230)[5864]) )
    {
      v2 = -1;
      v3 = *((uint8_t *)&(*off_C00E4230)[4944] + 110 * BYTE1((*off_C00E4230)[5880]) + 2);
      if ( v3 == 0 )
        v3 = 64;
      v4 = (uint8_t)byte_C00E6308[v3];
      v6 = (uint8_t)byte_C00E6388[v3];
      if ( BYTE1((*off_C00E4230)[5864]) != 0 )
      {
        v5 = (uint8_t)byte_C00E6288[*((uint8_t *)&(*off_C00E4230)[4945]
                                            + 110 * BYTE1((*off_C00E4230)[5880])
                                            + 1)];
        v4 += v5;
        if ( v4 > 0xFFu )
          LOBYTE(v4) = -1;
        v6 += v5;
        if ( v6 > 0xFFu )
          LOBYTE(v6) = -1;
        v2 = byte_C00E6288[*((uint8_t *)&(*off_C00E4230)[4946] + 110 * BYTE1((*off_C00E4230)[5880]))];
      }
      *a1 = v4;
      a1[1] = v6;
      a1[2] = byte_C00E6288[*((uint8_t *)&(*off_C00E4230)[4945] + 110 * BYTE1((*off_C00E4230)[5880]) + 3)];
      a1[3] = byte_C00E6288[*((uint8_t *)&(*off_C00E4230)[4945] + 110 * BYTE1((*off_C00E4230)[5880]) + 2)];
      a1[4] = v2;
    }
    else
    {
      *a1 = -1;
      a1[1] = -1;
      a1[2] = -1;
      a1[3] = -1;
      a1[4] = 0;
    }
  }
  else
  {
    *a1 = -1;
    a1[1] = -1;
    a1[2] = -1;
    a1[3] = -1;
    a1[4] = -1;
  }
  return 5;
}
int sub_C0173B20(uintptr_t *a1, int a2, int a3, int a4)
{
  int v5; 
  unsigned int i; 
  int v7; 

  v7 = 0;
  if ( dword_C0095F08 != 0 )
  {
    for ( i = 0; dword_C00E4234 > i; ++i )
    {
      if ( (uint8_t)byte_C009BC53[40036 * i] != 255 )
      {
        v5 = 1;
        goto LABEL_9;
      }
    }
    v5 = 0;
  }
  else
  {
    v5 = 0;
  }
LABEL_9:
  if ( v5 != 0 )
    return sub_C01A71A0(a1, a2, a3, a4);
  sub_C0173710(0, a1, a3);
  return v7;
}
uint64_t sub_C0173C00()
{
  return pvl_rdtsc();
}
int sub_C0173C10(uint16_t a1, uint8_t *a2)
{
  int v3; 
  unsigned int i; 
  int v5; 
  int v6; 

  v6 = 0;
  if ( (uint8_t)a1 == 18 )
    return sub_C0173FA0(a2);
  if ( (uint8_t)a1 == 17 )
  {
    if ( dword_C0095F08 != 0 )
    {
      for ( i = 0; dword_C00E4234 > i; ++i )
      {
        if ( (uint8_t)byte_C009BC53[40036 * i] != 255 )
        {
          v3 = 1;
          return v3 == 0 || sub_C01A8838(-1, 1) != 0;
        }
      }
      v3 = 0;
    }
    else
    {
      v3 = 0;
    }
    return v3 == 0 || sub_C01A8838(-1, 1) != 0;
  }
  else
  {
    v5 = sub_C0174060((int)a1 >> 8);
    if ( v5 >= 0 )
    {
      sub_C01721D0();
      off_C00E4230 = (int (*)[16384])&dword_C0095F10[10009 * v5];
      switch ( (char)a1 )
      {
        case 1:
          v6 = BYTE2((*off_C00E4230)[5880]);
          break;
        case 2:
          v6 = BYTE2((*off_C00E4230)[5877]);
          break;
        case 3:
          sub_C0174110(a2);
          v6 = 9;
          break;
        case 4:
          v6 = *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 2)
             + (*((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) << 8);
          break;
        case 5:
          v6 = *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 3);
          break;
        case 6:
          v6 = LOWORD((*off_C00E4230)[1]);
          break;
        case 10:
          v6 = (*off_C00E4230)[2];
          break;
        case 11:
          v6 = (*off_C00E4230)[3];
          break;
        case 12:
          v6 = (*off_C00E4230)[4];
          break;
        case 13:
          v6 = (*off_C00E4230)[5];
          break;
        case 14:
          v6 = (*off_C00E4230)[6];
          break;
        case 15:
          v6 = (*off_C00E4230)[7];
          break;
        case 16:
          v6 = sub_C0173880(a2);
          break;
        case 19:
          v6 = sub_C01A8838(v5, 3);
          break;
        case 20:
          v6 = sub_C01A8838(v5, 4);
          break;
        case 21:
          v6 = sub_C01A8838(v5, 5);
          break;
        case 22:
          v6 = dword_C00E4234;
          break;
        default:
          break;
      }
      sub_C0172230();
      return v6;
    }
    else
    {
      return 0;
    }
  }
}
int sub_C0173FA0(uint8_t *a1)
{
  int v2; 
  uint32_t *v3; 
  int v4; 
  int v5; 

  v5 = 0;
  if ( a1 != 0 )
  {
    v3 = (uint32_t *)pvl_host_ptr(*(uint32_t *)a1);
    v4 = *(uint32_t *)(a1 + 4);
    while ( dword_C00E624C != dword_C00E6248 )
    {
      v2 = v4--;
      if ( v2 == 0 )
        break;
      *v3++ = dword_C00E4248[dword_C00E624C++];
      if ( dword_C00E624C >= 2048 )
        dword_C00E624C = 0;
      ++v5;
    }
  }
  else
  {
    dword_C00E6248 = 0;
    dword_C00E624C = 0;
  }
  return v5;
}
int sub_C0174060(int a1)
{
  unsigned int i; 
  unsigned int v3; 

  for ( i = 0; dword_C00E4234 > i; ++i )
  {
    v3 = (uint8_t)byte_C009BAF1[40036 * i];
    if ( v3 < 0x10 && (uint8_t)byte_C009AC48[40036 * i + 110 * v3] == a1 )
      return i;
  }
  return -1;
}
int sub_C0174110(uint8_t *a1)
{
  int i; 

  for ( i = 0; i < 8; ++i )
    *(uint8_t *)(i + a1) = sub_C019FC20(i);
  *(uint8_t *)(a1 + 8) = 0;
  return a1;
}
unsigned int sub_C0174160()
{
  unsigned int result; 
  unsigned int i; 

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( dword_C00E4234 <= i )
      break;
    sub_C01741B0(i);
    sub_C01742A0(i);
  }
  return result;
}
int sub_C01741B0(int a1)
{
  int result; 

  result = sub_C0174210(a1, (uint8_t)byte_C009BAF5[40036 * a1] + 1);
  byte_C009B500[40036 * a1] = result;
  return result;
}
int sub_C0174210(int a1, int a2)
{
  int i; 
  int v4; 

  v4 = 0;
  for ( i = 0; a2 > i; ++i )
  {
    if ( byte_C009BAF1[40036 * i] == byte_C009BAF1[40036 * a1] )
      ++v4;
  }
  return v4 - 1;
}
int sub_C01742A0(int a1)
{
  int result; 
  unsigned int v2; 

  v2 = (uint8_t)byte_C009BAF1[40036 * a1];
  if ( v2 < 0x10 && byte_C009AC49[40036 * a1 + 110 * v2] != 0 )
  {
    result = sub_C0174210(a1, dword_C00E4234);
    byte_C009B4FF[40036 * a1] = result;
  }
  else
  {
    byte_C009B4FF[40036 * a1] = 0;
    return 10009 * a1;
  }
  return result;
}
int sub_C0174360()
{
  int result; 
  unsigned int i; 

  for ( i = 0; ; ++i )
  {
    result = dword_C00E4234;
    if ( i >= dword_C00E4234 )
      break;
    sub_C01742A0(i);
  }
  return result;
}
unsigned int sub_C01743A0(char a1, char a2)
{
  LOBYTE((*off_C00E4230)[5881]) = a1;
  BYTE1((*off_C00E4230)[5881]) = a2;
  return sub_C0174160();
}
int sub_C01743E0()
{
  int i; 

  for ( i = 0; i < 4; ++i )
  {
    *((uint8_t *)&(*off_C00E4230)[9905] + i + 2) = -1;
    *((uint8_t *)&(*off_C00E4230)[9906] + i + 2) = -1;
    *((uint8_t *)&(*off_C00E4230)[9907] + i + 2) = -1;
  }
  HIWORD((*off_C00E4230)[9916]) = -1;
  return 0;
}
int sub_C0174460()
{
  int v0; 
  int v1; 
  int v2; 
  int v3; 

  v0 = sub_C01A30F0();
  v1 = sub_C01744A0(v0);
  v2 = sub_C01A1D60(v1);
  sub_C017D5F0(v2);
  BYTE2((*off_C00E4230)[8831]) = 1;
  v3 = sub_C0182220();
  return sub_C0188740(v3);
}
int sub_C01744A0()
{
  return sub_C01744B0();
}
int sub_C01744B0()
{
  int result; 
  int16_t j; 
  int16_t k; 
  int16_t m; 
  int16_t i; 

  HIBYTE((*off_C00E4230)[5958]) = 0;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 4 )
      break;
    *((uint8_t *)&(*off_C00E4230)[9904] + i + 2) = -1;
    *((uint8_t *)&(*off_C00E4230)[9826] + i + 2) = 0;
    *((uint16_t *)&(*off_C00E4230)[9827] + i + 1) = 0;
    *((uint16_t *)&(*off_C00E4230)[9829] + i + 1) = 0;
    *((uint8_t *)&(*off_C00E4230)[9831] + i + 2) = 0;
    *((uint8_t *)&(*off_C00E4230)[9832] + i + 2) = 0;
    for ( j = 0; j < 64; ++j )
      *((uint8_t *)&(*off_C00E4230)[16 * i + 9833] + j + 2) = -1;
    *((uint16_t *)&(*off_C00E4230)[9897] + i + 1) = 0;
    *((uint16_t *)&(*off_C00E4230)[9899] + i + 1) = 0;
    *((uint16_t *)&(*off_C00E4230)[9901] + i + 1) = 0;
    *((uint8_t *)&(*off_C00E4230)[9903] + i + 2) = 0;
    for ( k = 0; k < 3; ++k )
      *((uint8_t *)&(*off_C00E4230)[9908] + 3 * i + k + 2) = 0;
    *((uint8_t *)&(*off_C00E4230)[9911] + i + 2) = -1;
    *((uint16_t *)&(*off_C00E4230)[9696] + i + 1) = 0;
    for ( m = 0; m < 128; ++m )
      *((uint8_t *)&(*off_C00E4230)[32 * i + 9698] + m + 2) = 0;
  }
  return result;
}
void sub_C0174690()
{
  ;
}
int sub_C01746A0(int a1, int a2)
{
  if ( (a2 & 0x80u) != 0 )
  {
    if ( (uint8_t)a2 > 0xF0u && (uint8_t)a2 < 0xF7u )
    {
      if ( *((uint8_t *)&(*off_C00E4230)[9831] + (uint16_t)a1 + 2) == 1 )
        sub_C0174B00(a1);
      sub_C017B110(a1);
      sub_C0174690();
      return 0;
    }
    if ( (uint8_t)a2 != 240
      && (uint8_t)a2 != 247
      && *((uint8_t *)&(*off_C00E4230)[9831] + (uint16_t)a1 + 2) == 1 )
    {
      sub_C0174B00(a1);
      sub_C017B110(a1);
    }
  }
  if ( (uint8_t)a2 == 240 )
  {
    sub_C01748D0(a1);
    sub_C0174690();
  }
  else if ( (uint8_t)a2 == 247 && *((uint8_t *)&(*off_C00E4230)[9831] + (uint16_t)a1 + 2) == 1 )
  {
    sub_C0174B00(a1);
    sub_C0174690();
  }
  else if ( *((uint8_t *)&(*off_C00E4230)[9831] + (uint16_t)a1 + 2) == 1 )
  {
    sub_C0174690();
    ++*((uint16_t *)&(*off_C00E4230)[9827] + (uint16_t)a1 + 1);
    if ( *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) == 0 )
      sub_C01754A0(a1, a2);
  }
  else if ( sub_C017B140(a1, a2) == 1 )
  {
    sub_C017B350(a1, (uint8_t *)&(*off_C00E4230)[9908] + 3 * (uint16_t)a1 + 2);
  }

  return 0;
}
int *sub_C01748D0(uint16_t a1)
{
  int *result; 
  int16_t i; 
  char *v3; 

  HIBYTE((*off_C00E4230)[5958]) |= sub_C0174AD0(a1);
  *((uint8_t *)&(*off_C00E4230)[9904] + a1 + 2) = -1;
  *((uint8_t *)&(*off_C00E4230)[9831] + a1 + 2) = 1;
  if ( HIBYTE((*off_C00E4230)[5879]) != 0 )
  {
    *((uint8_t *)&(*off_C00E4230)[9832] + a1 + 2) = 0;
    *((uint16_t *)&(*off_C00E4230)[9827] + a1 + 1) = 1;
    *((uint16_t *)&(*off_C00E4230)[9829] + a1 + 1) = 0;
    v3 = (char *)&(*off_C00E4230)[16 * a1 + 9833] + 2;
    for ( i = 0; i < 64; ++i )
      v3[i] = -1;
    BYTE2((*off_C00E4230)[16 * a1 + 9833]) = -16;
    *((uint16_t *)&(*off_C00E4230)[9897] + a1 + 1) = 1;
    *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1) = 0;
    *((uint16_t *)&(*off_C00E4230)[9901] + a1 + 1) = 0;
    *((uint16_t *)&(*off_C00E4230)[9696] + a1 + 1) = 0;
    *((uint8_t *)&(*off_C00E4230)[9903] + a1 + 2) = 0;
    *((uint8_t *)&(*off_C00E4230)[9826] + a1 + 2) = 0;
    LOWORD((*off_C00E4230)[9916]) = 7;
    LOWORD((*off_C00E4230)[9696]) = 0;
    result = (int *)off_C00E4230;
    HIWORD((*off_C00E4230)[9916]) = -1;
  }
  else
  {
    *((uint8_t *)&(*off_C00E4230)[9832] + a1 + 2) = 1;
    return (int *)a1;
  }
  return result;
}
char sub_C0174AD0(char a1)
{
  return 1 << (a1 - 1);
}
int *sub_C0174B00(int a1)
{
  int *result; 
  int v2; 
  uint8_t v3; 
  uint8_t v4; 
  uint8_t v5; 
  char *v6; 
  int16_t v7; 

  v7 = 0;
  if ( HIBYTE((*off_C00E4230)[5879]) == 0 )
    return (int *)sub_C0175290(a1);
  v6 = (char *)&(*off_C00E4230)[16 * (uint16_t)a1 + 9833] + 2;
  if ( HIBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9833]) == 67
    && LOBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 16
    && BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 24
    && BYTE2((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 90 )
  {
    if ( HIBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 1 )
    {
      BYTE2((*off_C00E4230)[5956]) = 32;
      sub_C01A3F60(4, 1);
    }
    else if ( HIBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 0 )
    {
      sub_C0174690();
      sub_C01A40C0(1);
    }
  }
  else if ( HIBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9833]) == 126
         && BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 6
         && BYTE2((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 1 )
  {
    if ( LOBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) != 127 )
    {
      v3 = (*off_C00E4230)[5880];
      if ( LOBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) != v3 && v3 != 16 )
        v7 = -1;
    }
    if ( v7 == 0 )
    {
      BYTE2((*off_C00E4230)[5956]) = 4;
      BYTE1((*off_C00E4230)[5957]) = 0;
      sub_C01A3F60(4, 1);
    }
  }
  else if ( HIBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9833]) == 67 )
  {
    if ( ((*off_C00E4230)[16 * (uint16_t)a1 + 9834] & 0x70) != 0 )
    {
      if ( ((*off_C00E4230)[16 * (uint16_t)a1 + 9834] & 0x70) == 0x10
        && *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) == 0 )
      {
        if ( *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) == 6 )
        {
          v4 = (*off_C00E4230)[16 * (uint16_t)a1 + 9835];
          if ( *((uint16_t *)&(*off_C00E4230)[9827] + (uint16_t)a1 + 1) == 7 )
          {
            sub_C017EDF0(
              (uint8_t *)&(*off_C00E4230)[16 * (uint16_t)a1 + 9835] + 1,
              *((uint8_t *)&(*off_C00E4230)[9827] + 2 * (uint16_t)a1 + 2) - 7,
              v4);
          }
          else if ( *((int16_t *)&(*off_C00E4230)[9827] + (uint16_t)a1 + 1) < SLOWORD((*off_C00E4230)[9916]) )
          {
            sub_C017EE80();
            sub_C017EDF0((uint8_t *)(v6 + 7), *((uint8_t *)&(*off_C00E4230)[9827] + 2 * (uint16_t)a1 + 2) - 7, v4);
          }
        }
        else if ( *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) == 7 )
        {
          v5 = (*off_C00E4230)[16 * (uint16_t)a1 + 9835];
          if ( *((uint16_t *)&(*off_C00E4230)[9827] + (uint16_t)a1 + 1) == 7 )
          {
            sub_C017EEC0(
              (uint8_t *)&(*off_C00E4230)[16 * (uint16_t)a1 + 9835] + 1,
              *((uint8_t *)&(*off_C00E4230)[9827] + 2 * (uint16_t)a1 + 2) - 7,
              v5);
          }
          else if ( *((int16_t *)&(*off_C00E4230)[9827] + (uint16_t)a1 + 1) < SLOWORD((*off_C00E4230)[9916]) )
          {
            sub_C017EEC0(
              (uint8_t *)&(*off_C00E4230)[16 * (uint16_t)a1 + 9835] + 1,
              *((uint8_t *)&(*off_C00E4230)[9827] + 2 * (uint16_t)a1 + 2) - 7,
              v5);
          }
        }
        else if ( *((int16_t *)&(*off_C00E4230)[9827] + (uint16_t)a1 + 1) != SLOWORD((*off_C00E4230)[9916]) )
        {
          sub_C01A4030(6);
        }
      }
    }
    else if ( *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) == 0
           && *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1) != *((int16_t *)&(*off_C00E4230)[9827]
                                                                                 + (uint16_t)a1
                                                                                 + 1) )
    {
      sub_C01A4030(7);
    }
  }
  else if ( HIBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9833]) == 126
         && LOBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 127
         && BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 9
         && BYTE2((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 1 )
  {
    if ( ((*off_C00E4230)[5880] & 0x4000000) != 0 || (uint16_t)a1 != 2 )
    {
      dword_C0095F08 &= ~(1 << *(uint8_t *)off_C00E4230);
      HIWORD((*off_C00E4230)[9916]) = BYTE2((*off_C00E4230)[5880]);
      sub_C017C040(4);
      LOWORD((*off_C00E4230)[9696]) = 1;
      sub_C0174160();
    }
  }
  else if ( HIBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9833]) == 126
         && BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 9
         && BYTE2((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 1 )
  {
    if ( (LOBYTE((*off_C00E4230)[5880]) == LOBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9834])
       || LOBYTE((*off_C00E4230)[5880]) == 16)
      && (((*off_C00E4230)[5880] & 0x4000000) != 0 || (uint16_t)a1 != 2) )
    {
      dword_C0095F08 &= ~(1 << *(uint8_t *)off_C00E4230);
      HIWORD((*off_C00E4230)[9916]) = BYTE2((*off_C00E4230)[5880]);
      sub_C017C040(4);
      LOWORD((*off_C00E4230)[9696]) = 1;
      sub_C0174160();
    }
  }
  else if ( HIBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9833]) == 65
         && BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 66
         && BYTE2((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 18
         && HIBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 64
         && LOBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9835]) == 0
         && BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9835]) == 127
         && BYTE2((*off_C00E4230)[16 * (uint16_t)a1 + 9835]) == 0
         && HIBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9835]) == 65
         && (LOBYTE((*off_C00E4230)[5880]) == LOBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9834])
          || LOBYTE((*off_C00E4230)[5880]) == 16) )
  {
    dword_C0095F08 &= ~(1 << *(uint8_t *)off_C00E4230);
    HIWORD((*off_C00E4230)[9916]) = BYTE2((*off_C00E4230)[5880]);
    sub_C017C040(2);
    LOWORD((*off_C00E4230)[9696]) = 1;
    sub_C0174160();
  }
  if ( BYTE2((*off_C00E4230)[5880]) == SHIWORD((*off_C00E4230)[9916]) )
    LOWORD((*off_C00E4230)[9696]) = 0;
  sub_C0175290(a1);
  HIWORD(v2) = HIWORD(off_C00E4230);
  LOWORD(v2) = (*off_C00E4230)[9696];
  sub_C01A4040(v2);
  result = (int *)off_C00E4230;
  LOWORD((*off_C00E4230)[9696]) = 0;
  return result;
}
int sub_C0175290(uint16_t a1)
{
  int result; 
  int16_t i; 
  char *v3; 

  BYTE2((*off_C00E4230)[8831]) = 0;
  BYTE1((*off_C00E4230)[5959]) &= ~2u;
  HIBYTE((*off_C00E4230)[5958]) &= ~sub_C0174AD0(a1);
  if ( ((*off_C00E4230)[16 * a1 + 9834] & 0x70) == 0 && *((uint8_t *)&(*off_C00E4230)[9832] + a1 + 2) == 0 )
    sub_C01A4070(2, 0);
  *((uint8_t *)&(*off_C00E4230)[9904] + a1 + 2) = -1;
  HIWORD((*off_C00E4230)[9916]) = -1;
  *((uint8_t *)&(*off_C00E4230)[9831] + a1 + 2) = 0;
  *((uint8_t *)&(*off_C00E4230)[9832] + a1 + 2) = 0;
  *((uint16_t *)&(*off_C00E4230)[9827] + a1 + 1) = 0;
  *((uint16_t *)&(*off_C00E4230)[9829] + a1 + 1) = 0;
  *((uint16_t *)&(*off_C00E4230)[9897] + a1 + 1) = 0;
  *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1) = 0;
  *((uint16_t *)&(*off_C00E4230)[9901] + a1 + 1) = 0;
  *((uint16_t *)&(*off_C00E4230)[9696] + a1 + 1) = 0;
  *((uint8_t *)&(*off_C00E4230)[9903] + a1 + 2) = 0;
  *((uint8_t *)&(*off_C00E4230)[9826] + a1 + 2) = 0;
  v3 = (char *)&(*off_C00E4230)[16 * a1 + 9833] + 2;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 64 )
      break;
    v3[i] = -1;
  }
  return result;
}
int sub_C01754A0(int a1, int a2)
{
  int result; 
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  int v11; 
  int v12; 
  int v13; 
  int v14; 
  int v15; 
  int v16; 
  int v17; 
  int v18; 
  int v19; 
  int v20; 
  int v21; 
  int v22; 
  int v23; 
  int v24; 
  int v25; 
  int v26; 
  int v27; 
  int v28; 
  int v29; 
  int v30; 
  int v31; 
  uint32_t *v32; 
  int16_t *v33; 

  v33 = (int16_t *)&(*off_C00E4230)[9827] + (uint16_t)a1 + 1;
  v32 = (int *)((char *)&(*off_C00E4230)[9899] + 2 * (uint16_t)a1 + 2);
  if ( *((uint16_t *)&(*off_C00E4230)[9897] + (uint16_t)a1 + 1) == 1 )
  {
    *((uint8_t *)&(*off_C00E4230)[16 * (uint16_t)a1 + 9833] + *v33 + 1) = a2;
    result = SLOWORD((*off_C00E4230)[9916]);
    if ( result == *v33 )
      return sub_C0176290(a1);
  }
  else
  {
    result = (uint16_t)a1;
    if ( *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) == 0 )
    {
      result = LOBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9835]);
      switch ( LOBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9835]) )
      {
        case 0:
          if ( *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1) <= *v33 )
          {
            result = *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1);
            if ( result == *v33 )
            {
              v4 = sub_C01761F0(a1, a2);
              v5 = sub_C0181330(v4);
              sub_C017D5F0(v5);
              result = (int)off_C00E4230;
              BYTE2((*off_C00E4230)[8831]) = 0;
            }
          }
          else
          {
            v3 = *v32;
            if ( *(uint16_t *)v32 == 4 )
            {
              sub_C017D480(66 * (uint8_t)a2 / 127, v3, 0);
            }
            else
            {
              LOWORD(v3) = (uint8_t)a2;
              sub_C017D480(v3, *v32, 0);
            }
            if ( (*off_C00E4230)[0] == 0 && *(uint16_t *)v32 == 6 )
              sub_C0171B40(2, 0, (uint8_t)a2);
            *((uint8_t *)&(*off_C00E4230)[9903] + (uint16_t)a1 + 2) += a2;
            ++*(uint16_t *)v32;
            result = (int)v32;
          }
          break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 0xA:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x1F:
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2A:
        case 0x2B:
        case 0x2C:
        case 0x2D:
        case 0x2E:
        case 0x2F:
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x35:
        case 0x36:
        case 0x37:
        case 0x38:
        case 0x39:
        case 0x3A:
        case 0x3B:
        case 0x3C:
        case 0x3D:
        case 0x3E:
        case 0x3F:
          return result;
        case 8:
          if ( *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1) <= *v33 )
          {
            result = *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1);
            if ( result == *v33 )
            {
              sub_C01761F0(a1, a2);
              sub_C017FDE0(2, 1);
              if ( BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9835]) == BYTE1((*off_C00E4230)[5880]) )
              {
                if ( (uint16_t)a1 == 2 )
                {
                  sub_C017E000();
                  v8 = (uint16_t)a1;
                  LOWORD(v8) = *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1);
                  sub_C01A41B0(0, v8, 0);
                  if ( BYTE2((*off_C00E4230)[16 * (uint16_t)a1 + 9835]) == 0
                    && BYTE2((*off_C00E4230)[5880]) == 0
                    && BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 76 )
                  {
                    sub_C0187D60();
                  }
                }
                else
                {
                  sub_C017E080();
                  v9 = (uint16_t)a1;
                  LOWORD(v9) = *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1);
                  sub_C01A41B0(0, v9, 0);
                  if ( BYTE2((*off_C00E4230)[16 * (uint16_t)a1 + 9835]) == 0
                    && BYTE2((*off_C00E4230)[5880]) == 0
                    && BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9834]) == 76 )
                  {
                    sub_C0188180();
                  }
                }
              }
              result = (int)off_C00E4230;
              BYTE2((*off_C00E4230)[8831]) = 0;
            }
          }
          else
          {
            if ( BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9835]) == BYTE1((*off_C00E4230)[5880]) )
            {
              v6 = (uint16_t)a1 << 6;
              LOBYTE(v6) = *((uint8_t *)&(*off_C00E4230)[9835] + v6 + 1);
              v28 = v6;
              v7 = *v32;
              LOWORD(v7) = (uint8_t)a2;
              sub_C017DE80(v7, *v32, v28, 0);
              if ( *(uint16_t *)v32 == 5 )
                sub_C0174360();
            }
            else
            {
              sub_C017DCE0(
                (uint8_t)a2,
                *(int16_t *)v32,
                BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9835]),
                0);
            }
            if ( (*off_C00E4230)[0] == 0 && *(uint16_t *)v32 == 8 )
              sub_C0171B40(1, BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9835]), (uint8_t)a2);
            *((uint8_t *)&(*off_C00E4230)[9903] + (uint16_t)a1 + 2) += a2;
            ++*(uint16_t *)v32;
            result = (int)v32;
          }
          break;
        case 9:
          if ( *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1) <= *v33 )
          {
            result = *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1);
            if ( result == *v33 )
            {
              sub_C01761F0(a1, a2);
              sub_C017FDE0(2, 2);
              if ( BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9835]) == BYTE1((*off_C00E4230)[5880]) )
              {
                sub_C017EA90();
                v12 = (uint16_t)a1;
                LOWORD(v12) = *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1);
                sub_C01A41B0(1, v12, 0);
              }
              result = (int)off_C00E4230;
              BYTE2((*off_C00E4230)[8831]) = 0;
            }
          }
          else
          {
            v10 = (uint16_t)a1 << 6;
            LOBYTE(v10) = *((uint8_t *)&(*off_C00E4230)[9835] + v10 + 1);
            v29 = v10;
            v11 = *v32;
            v27 = *v32;
            LOWORD(v11) = (uint8_t)a2;
            if ( BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9835]) == BYTE1((*off_C00E4230)[5880]) )
              sub_C017E800(v11, v27, v29, 0);
            else
              sub_C017E5F0(v11, v27, v29, 0);
            *((uint8_t *)&(*off_C00E4230)[9903] + (uint16_t)a1 + 2) += a2;
            ++*(uint16_t *)v32;
            result = (int)v32;
          }
          break;
        case 0xB:
          if ( *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1) <= *v33 )
          {
            result = *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1);
            if ( result == *v33 )
            {
              sub_C01761F0(a1, a2);
              v14 = (uint16_t)a1;
              LOWORD(v14) = *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1);
              sub_C01A41B0(6, v14, 0);
              result = (int)off_C00E4230;
              BYTE2((*off_C00E4230)[8831]) = 0;
            }
          }
          else
          {
            v13 = *v32;
            LOWORD(v13) = (uint8_t)a2;
            sub_C017EB30(v13, *v32, 0);
            *((uint8_t *)&(*off_C00E4230)[9903] + (uint16_t)a1 + 2) += a2;
            ++*(uint16_t *)v32;
            result = (int)v32;
          }
          break;
        case 0x10:
          if ( *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1) <= *v33 )
          {
            result = *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1);
            if ( result == *v33 )
            {
              sub_C01761F0(a1, a2);
              v16 = sub_C017FDE0(2, 0);
              sub_C017D9D0(v16);
              result = (int)off_C00E4230;
              BYTE2((*off_C00E4230)[8831]) = 0;
            }
          }
          else
          {
            v15 = *v32;
            LOWORD(v15) = (uint8_t)a2;
            sub_C017D8C0(v15, *v32, 0);
            *((uint8_t *)&(*off_C00E4230)[9903] + (uint16_t)a1 + 2) += a2;
            ++*(uint16_t *)v32;
            result = (int)v32;
          }
          break;
        case 0x20:
          if ( *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1) <= *v33 )
          {
            result = *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1);
            if ( result == *v33 )
            {
              sub_C01761F0(a1, a2);
              v18 = *((int16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1);
              if ( *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1) == 0 || v18 == 1003 || v18 == 1259 )
                v18 = sub_C017FDE0(2, 4);
              sub_C017DC00(v18);
              v19 = (uint16_t)a1;
              LOWORD(v19) = *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1);
              sub_C01A41B0(3, v19, 0);
              result = (int)off_C00E4230;
              BYTE2((*off_C00E4230)[8831]) = 0;
            }
          }
          else
          {
            v17 = *v32;
            LOWORD(v17) = (uint8_t)a2;
            sub_C017DAC0(v17, *v32, 0, 0);
            *((uint8_t *)&(*off_C00E4230)[9903] + (uint16_t)a1 + 2) += a2;
            ++*(uint16_t *)v32;
            result = (int)v32;
          }
          break;
        case 0x30:
          if ( *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1) > *v33 )
            goto LABEL_73;
          result = *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1);
          if ( result == *v33 )
          {
            sub_C01761F0(a1, a2);
            v22 = (uint16_t)a1 << 6;
            LOBYTE(v22) = *((uint8_t *)&(*off_C00E4230)[9835] + v22 + 2);
            sub_C01815C0(1, v22);
            result = (int)off_C00E4230;
            BYTE2((*off_C00E4230)[8831]) = 0;
          }
          break;
        case 0x31:
          if ( *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1) > *v33 )
          {
LABEL_73:
            v20 = (uint16_t)a1 << 6;
            LOBYTE(v20) = *((uint8_t *)&(*off_C00E4230)[9835] + v20 + 2);
            v30 = v20;
            v21 = *v32;
            LOWORD(v21) = (uint8_t)a2;
            sub_C017ED80(v21, *v32, v30, 0);
            *((uint8_t *)&(*off_C00E4230)[9903] + (uint16_t)a1 + 2) += a2;
            ++*(uint16_t *)v32;
            result = (int)v32;
          }
          else
          {
            result = *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1);
            if ( result == *v33 )
            {
              sub_C01761F0(a1, a2);
              v23 = (uint16_t)a1 << 6;
              LOBYTE(v23) = *((uint8_t *)&(*off_C00E4230)[9835] + v23 + 2);
              sub_C0181650(2, v23);
              result = (int)off_C00E4230;
              BYTE2((*off_C00E4230)[8831]) = 0;
            }
          }
          break;
        case 0x40:
          if ( *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1) <= *v33 )
          {
            result = *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1);
            if ( result == *v33 )
            {
              sub_C01761F0(a1, a2);
              v26 = (uint16_t)a1 << 6;
              LOBYTE(v26) = *((uint8_t *)&(*off_C00E4230)[9835] + v26 + 2);
              sub_C0181710(1, v26);
              result = (int)off_C00E4230;
              BYTE2((*off_C00E4230)[8831]) = 0;
            }
          }
          else
          {
            v24 = (uint16_t)a1 << 6;
            LOBYTE(v24) = *((uint8_t *)&(*off_C00E4230)[9835] + v24 + 2);
            v31 = v24;
            v25 = *v32;
            LOWORD(v25) = (uint8_t)a2;
            sub_C017ED10(v25, *v32, v31, 0);
            *((uint8_t *)&(*off_C00E4230)[9903] + (uint16_t)a1 + 2) += a2;
            ++*(uint16_t *)v32;
            result = (int)v32;
          }
          break;
        default:
          result = (uint16_t)a1 << 6;
          break;
      }
    }
  }
  return result;
}
int16_t sub_C01761F0(uint16_t a1, char a2)
{
  if ( (-*((uint8_t *)&(*off_C00E4230)[9903] + a1 + 2) & 0x7F) == a2 )
    return 0;
  *((uint8_t *)&(*off_C00E4230)[9832] + a1 + 2) |= 0x40u;
  sub_C01A4030(8);
  return -1;
}
int sub_C0176290(int a1)
{
  int result; 
  int v2; 
  int16_t v3; 
  char *v4; 

  v4 = (char *)&(*off_C00E4230)[16 * (uint16_t)a1 + 9833] + 2;
  switch ( (*off_C00E4230)[16 * (uint16_t)a1 + 9834] & 0x70 )
  {
    case 0:
      if ( *((uint16_t *)&(*off_C00E4230)[9827] + (uint16_t)a1 + 1) == 9 )
      {
        *((uint16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1) = (v4[5] & 0x7F) + ((v4[4] & 0x7F) << 7) + 1;
        sub_C01789C0(a1);
        result = (uint16_t)a1;
        if ( *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) == 0 )
        {
          v2 = (uint16_t)a1;
          LOWORD(v2) = *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1);
          v3 = sub_C0178600(a1, v2);
          if ( *((int16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1) > v3 )
            *((uint16_t *)&(*off_C00E4230)[9829] + (uint16_t)a1 + 1) = v3;
          *((uint8_t *)&(*off_C00E4230)[9903] + (uint16_t)a1 + 2) = v4[4];
          *((uint8_t *)&(*off_C00E4230)[9903] + (uint16_t)a1 + 2) += v4[5];
          *((uint8_t *)&(*off_C00E4230)[9903] + (uint16_t)a1 + 2) += v4[6];
          *((uint8_t *)&(*off_C00E4230)[9903] + (uint16_t)a1 + 2) += v4[7];
          *((uint8_t *)&(*off_C00E4230)[9903] + (uint16_t)a1 + 2) += v4[8];
          *((uint16_t *)&(*off_C00E4230)[9897] + (uint16_t)a1 + 1) = 0;
          BYTE2((*off_C00E4230)[8831]) = 1;
          BYTE1((*off_C00E4230)[5959]) |= 2u;
          *((uint16_t *)&(*off_C00E4230)[9827] + (uint16_t)a1 + 1) = 0;
          sub_C0182450();
          result = sub_C01A4070(2, 1);
        }
      }
      else
      {
        result = (int)off_C00E4230;
        LOWORD((*off_C00E4230)[9916]) = 9;
      }
      break;
    case 0x10:
      if ( *((uint16_t *)&(*off_C00E4230)[9827] + (uint16_t)a1 + 1) == 7 )
      {
        result = SLOWORD((*off_C00E4230)[9916]) + (int16_t)sub_C01797B0(a1);
        LOWORD((*off_C00E4230)[9916]) = result;
      }
      else
      {
        result = (uint16_t)a1;
        if ( *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) == 0 )
          result = sub_C01766E0(a1);
      }
      break;
    case 0x20:
      result = *((int16_t *)&(*off_C00E4230)[9827] + (uint16_t)a1 + 1);
      if ( result == 7 )
        result = sub_C01775F0(a1);
      break;
    case 0x30:
      result = *((int16_t *)&(*off_C00E4230)[9827] + (uint16_t)a1 + 1);
      if ( result == 7 )
      {
        sub_C01797B0(a1);
        result = (uint16_t)a1;
        if ( *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) == 0 )
          result = sub_C01781B0(a1);
      }
      break;
    default:
      result = *((int16_t *)&(*off_C00E4230)[9827] + (uint16_t)a1 + 1);
      if ( result == 7 )
        result = sub_C01784B0(a1);
      break;
  }
  return result;
}
int sub_C01766E0(uint16_t a1)
{
  int result; 
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  int *v8; 
  int *v9; 
  int *v10; 
  int v11; 
  int v12; 
  int v13; 
  int v14; 
  int v15; 
  int v16; 
  int v17; 
  int v18; 
  int v19; 
  int v20; 
  int v21; 
  int v22; 
  int v23; 
  char *v24; 
  char *v25; 
  int v26; 
  int v27; 
  int v28; 
  int v29; 
  int v30; 
  int v31; 
  int v32; 
  int v33; 
  int v34; 
  int v35; 
  int v36; 
  int v37; 
  int v38; 
  int v39; 
  int v40; 
  int v41; 
  char *v42; 
  int16_t v43; 
  int16_t v44; 
  uint8_t *v45; 
  int16_t v46; 
  int16_t v47; 
  int16_t v48; 
  int16_t v49; 
  int16_t v50; 
  int16_t v51; 
  int16_t v52; 

  result = a1;
  if ( *((uint8_t *)&(*off_C00E4230)[9832] + a1 + 2) == 0 )
  {
    v45 = (uint8_t *)&(*off_C00E4230)[16 * a1 + 9833] + 2;
    result = *((uint8_t *)&(*off_C00E4230)[9904] + a1 + 2);
    switch ( *((uint8_t *)&(*off_C00E4230)[9904] + a1 + 2) )
    {
      case 0:
        v2 = a1;
        LOWORD(v2) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
        v46 = sub_C01A0190(v2, (char *)&(*off_C00E4230)[16 * a1 + 9835] + 1);
        v3 = a1;
        LOWORD(v3) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
        if ( (int16_t)v3 == 4 )
          sub_C017D480(66 * v46 / 127, v3, 0);
        else
          sub_C017D480(v46, v3, 0);
        result = (int)off_C00E4230;
        if ( (*off_C00E4230)[0] == 0 )
        {
          result = *((int16_t *)&(*off_C00E4230)[9899] + a1 + 1);
          if ( result == 6 )
            result = sub_C0171B40(2, 0, v45[7]);
        }
        break;
      case 1:
      case 4:
      case 5:
      case 0xB:
      case 0xC:
      case 0xD:
      case 0xE:
      case 0xF:
      case 0x11:
      case 0x12:
      case 0x13:
      case 0x14:
      case 0x15:
      case 0x16:
      case 0x17:
      case 0x18:
      case 0x19:
      case 0x1A:
      case 0x1B:
      case 0x1C:
      case 0x1D:
      case 0x1E:
      case 0x1F:
      case 0x21:
      case 0x22:
      case 0x23:
      case 0x24:
      case 0x25:
      case 0x26:
      case 0x27:
      case 0x28:
      case 0x29:
      case 0x2A:
      case 0x2B:
      case 0x2C:
      case 0x2D:
      case 0x2E:
      case 0x2F:
      case 0x30:
      case 0x31:
      case 0x32:
      case 0x33:
      case 0x34:
      case 0x35:
      case 0x36:
      case 0x37:
      case 0x38:
      case 0x39:
      case 0x3A:
      case 0x3B:
      case 0x3C:
      case 0x3D:
      case 0x3E:
      case 0x3F:
      case 0x40:
      case 0x41:
      case 0x42:
      case 0x43:
      case 0x44:
      case 0x45:
      case 0x46:
      case 0x47:
      case 0x48:
      case 0x49:
      case 0x4A:
      case 0x4B:
      case 0x4C:
      case 0x4D:
      case 0x4E:
      case 0x4F:
      case 0x50:
      case 0x51:
      case 0x52:
      case 0x53:
      case 0x54:
      case 0x55:
      case 0x56:
      case 0x57:
      case 0x58:
      case 0x59:
      case 0x5A:
      case 0x5B:
      case 0x5C:
      case 0x5D:
      case 0x5E:
      case 0x5F:
      case 0x60:
      case 0x61:
      case 0x62:
      case 0x63:
      case 0x64:
      case 0x65:
      case 0x66:
      case 0x67:
      case 0x68:
      case 0x69:
      case 0x6A:
      case 0x6B:
      case 0x6C:
      case 0x6D:
      case 0x6E:
      case 0x6F:
      case 0x71:
      case 0x72:
      case 0x73:
      case 0x74:
      case 0x76:
      case 0x79:
      case 0x7A:
      case 0x7B:
      case 0x7C:
      case 0x7D:
        return result;
      case 2:
      case 3:
        v5 = a1;
        LOWORD(v5) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
        v47 = sub_C01A04B0(v5, (char *)&(*off_C00E4230)[16 * a1 + 9835] + 1);
        v6 = a1;
        LOWORD(v6) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
        sub_C017EC10(v47, v6, 0, 0);
        result = *((int16_t *)&(*off_C00E4230)[9899] + a1 + 1);
        switch ( *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1) )
        {
          case 0:
            result = (int)off_C00E4230;
            LOWORD((*off_C00E4230)[9696]) = 2;
            break;
          case 1:
          case 2:
          case 3:
          case 4:
          case 5:
          case 6:
          case 7:
          case 8:
          case 9:
          case 0xA:
          case 0xB:
          case 0xC:
          case 0xD:
          case 0xE:
          case 0xF:
          case 0x10:
          case 0x11:
          case 0x12:
          case 0x13:
          case 0x15:
          case 0x16:
          case 0x17:
          case 0x18:
          case 0x19:
          case 0x1A:
          case 0x1B:
          case 0x1C:
          case 0x1D:
          case 0x1E:
          case 0x1F:
          case 0x20:
          case 0x21:
          case 0x22:
          case 0x23:
          case 0x24:
          case 0x25:
          case 0x26:
          case 0x27:
          case 0x28:
          case 0x2A:
          case 0x2B:
          case 0x2C:
          case 0x2D:
          case 0x2E:
          case 0x2F:
          case 0x30:
          case 0x31:
          case 0x32:
          case 0x33:
          case 0x34:
          case 0x35:
          case 0x36:
          case 0x37:
          case 0x38:
          case 0x39:
          case 0x3A:
          case 0x3B:
          case 0x3C:
          case 0x3D:
          case 0x3E:
          case 0x3F:
          case 0x40:
          case 0x41:
          case 0x42:
          case 0x44:
          case 0x45:
          case 0x46:
          case 0x47:
          case 0x48:
          case 0x49:
          case 0x4A:
          case 0x4B:
          case 0x4C:
          case 0x4D:
          case 0x4E:
          case 0x4F:
            return result;
          case 0x14:
            result = (int)off_C00E4230;
            LOWORD((*off_C00E4230)[9696]) = 4;
            break;
          case 0x29:
            result = (int)off_C00E4230;
            LOWORD((*off_C00E4230)[9696]) = 8;
            break;
          case 0x43:
            result = (int)off_C00E4230;
            LOWORD((*off_C00E4230)[9696]) = 32;
            break;
          case 0x50:
            result = (int)off_C00E4230;
            LOWORD((*off_C00E4230)[9696]) = 16;
            break;
          default:
            result = *((int16_t *)&(*off_C00E4230)[9899] + a1 + 1);
            break;
        }
        break;
      case 6:
        sub_C017EE80();
        result = sub_C017EDF0((uint8_t *)(v45 + 7), *((uint8_t *)&(*off_C00E4230)[9827] + 2 * a1 + 2) - 7, v45[6]);
        break;
      case 7:
        result = sub_C017EEC0((uint8_t *)(v45 + 7), *((uint8_t *)&(*off_C00E4230)[9827] + 2 * a1 + 2) - 7, v45[6]);
        break;
      case 8:
        v7 = a1;
        LOWORD(v7) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
        v48 = sub_C019FE60(v7, (char *)&(*off_C00E4230)[16 * a1 + 9835] + 1);
        if ( (*off_C00E4230)[0] == 0 && *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1) == 8 )
          sub_C0171B40(1, v45[5], v45[7]);
        if ( HIBYTE((*off_C00E4230)[16 * a1 + 9834]) == BYTE1((*off_C00E4230)[5880]) )
        {
          if ( *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1) == 7
            && *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) != 0
            && v48 == 0
            && *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) != 97 )
          {
            v8 = (int *)off_C00E4230;
            LOBYTE(v8) = BYTE1((*off_C00E4230)[5880]);
            sub_C017DE80(0, 1, v8, 0);
            v9 = (int *)off_C00E4230;
            LOBYTE(v9) = BYTE1((*off_C00E4230)[5880]);
            sub_C017DE80(0, 2, v9, 0);
            v10 = (int *)off_C00E4230;
            LOBYTE(v10) = BYTE1((*off_C00E4230)[5880]);
            v11 = sub_C017DE80(0, 3, v10, 0);
            sub_C0185EA0(v11);
          }
          v12 = a1 << 6;
          LOBYTE(v12) = *((uint8_t *)&(*off_C00E4230)[9834] + v12 + 3);
          v36 = v12;
          v13 = a1;
          LOWORD(v13) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
          sub_C017DE80(v48, v13, v36, 0);
          if ( *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1) == 1 )
          {
            v14 = a1 << 6;
            LOBYTE(v14) = *((uint8_t *)&(*off_C00E4230)[9834] + v14 + 3);
            sub_C017DE80(v48 == 127, 7, v14, 0);
          }
          result = a1 << 6;
          if ( *((uint8_t *)&(*off_C00E4230)[9835] + result) == 5 )
          {
            sub_C0182450();
            result = sub_C0174360();
          }
        }
        else
        {
          sub_C017DCE0(v48, *((int16_t *)&(*off_C00E4230)[9899] + a1 + 1), HIBYTE((*off_C00E4230)[16 * a1 + 9834]), 0);
          result = *((int16_t *)&(*off_C00E4230)[9899] + a1 + 1);
          if ( result == 1 )
          {
            if ( v48 == 127 )
              result = sub_C017DCE0(1, 7, HIBYTE((*off_C00E4230)[16 * a1 + 9834]), 0);
            else
              result = sub_C017DCE0(0, 7, HIBYTE((*off_C00E4230)[16 * a1 + 9834]), 0);
          }
        }
        break;
      case 9:
        v15 = a1;
        LOWORD(v15) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
        v49 = sub_C01A0010(v15, (char *)&(*off_C00E4230)[16 * a1 + 9835] + 1);
        if ( *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1) != 0 )
        {
          v22 = a1 << 6;
          LOBYTE(v22) = *((uint8_t *)&(*off_C00E4230)[9834] + v22 + 3);
          v40 = v22;
          v23 = a1;
          LOWORD(v23) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
          if ( HIBYTE((*off_C00E4230)[16 * a1 + 9834]) == BYTE1((*off_C00E4230)[5880]) )
            result = sub_C017E800(v49, v23, v40, 0);
          else
            result = sub_C017E5F0(v49, v23, v40, 0);
        }
        else
        {
          v43 = v45[5];
          if ( v49 != 0 )
          {
            if ( v45[5] < 0x10u )
              *((uint8_t *)&(*off_C00E4230)[5963] + v45[5] + 1) = 1;
            sub_C017D480(v43, 27, 0);
            v18 = a1 << 6;
            LOBYTE(v18) = *((uint8_t *)&(*off_C00E4230)[9834] + v18 + 3);
            v38 = v18;
            v19 = a1;
            LOWORD(v19) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
            sub_C017E800(v49, v19, v38, 0);
            v20 = a1 << 6;
            LOBYTE(v20) = *((uint8_t *)&(*off_C00E4230)[9834] + v20 + 3);
            v39 = v20;
            HIWORD(v20) = HIWORD(off_C00E4230);
            LOWORD(v20) = *((uint8_t *)&(*off_C00E4230)[4941] + 110 * HIBYTE((*off_C00E4230)[16 * a1 + 9834])
                                                                      + 3);
            v21 = sub_C017DE80(v20, 3, v39, 0);
            sub_C0185EA0(v21);
          }
          else
          {
            if ( v45[5] < 0x10u )
              *((uint8_t *)&(*off_C00E4230)[5963] + v45[5] + 1) = 0;
            if ( BYTE1((*off_C00E4230)[5880]) == v43 )
            {
              sub_C017D480(127, 27, 0);
              v16 = a1 << 6;
              LOBYTE(v16) = *((uint8_t *)&(*off_C00E4230)[9834] + v16 + 3);
              v37 = v16;
              v17 = a1;
              LOWORD(v17) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
              sub_C017E800(v49, v17, v37, 0);
            }
          }
          result = sub_C0174160();
        }
        break;
      case 0xA:
        v24 = (char *)&(*off_C00E4230)[16 * a1 + 9833] + 2;
        LOBYTE(v24) = BYTE1((*off_C00E4230)[16 * a1 + 9835]);
        v42 = v24;
        v25 = (char *)&(*off_C00E4230)[16 * a1 + 9833] + 2;
        LOBYTE(v25) = (*off_C00E4230)[16 * a1 + 9835];
        result = sub_C01A4050(v25, v42);
        break;
      case 0x10:
        result = *((int16_t *)&(*off_C00E4230)[9899] + a1 + 1);
        if ( result != 11 )
        {
          v28 = a1;
          LOWORD(v28) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
          v51 = sub_C019FCB0(v28, (char *)&(*off_C00E4230)[16 * a1 + 9835] + 1);
          v29 = a1;
          LOWORD(v29) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
          result = sub_C017D8C0(v51, v29, 0);
        }
        break;
      case 0x20:
        v30 = a1;
        LOWORD(v30) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
        v52 = sub_C0190D30(v30, (uint8_t *)&(*off_C00E4230)[16 * a1 + 9835] + 1);
        v31 = a1;
        LOWORD(v31) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
        result = sub_C017DAC0(v52, v31, 0, 0);
        break;
      case 0x70:
        result = (int)&(*off_C00E4230)[16 * a1 + 9833] + 2;
        if ( HIBYTE((*off_C00E4230)[16 * a1 + 9834]) == 0 )
        {
          if ( (*off_C00E4230)[0] == 0 )
            sub_C0171B40(0, v45[7], v45[6]);
          v44 = v45[7];
          result = v45[7];
          if ( BYTE1((*off_C00E4230)[5880]) != result )
          {
            if ( BYTE1((*off_C00E4230)[5881]) == v45[6] )
            {
              sub_C017D480(v44, 27, 0);
              if ( v44 < 16 )
              {
                *((uint8_t *)&(*off_C00E4230)[5963] + v44 + 1) = 1;
                v32 = a1 << 6;
                LOBYTE(v32) = *((uint8_t *)&(*off_C00E4230)[9835] + v32 + 1);
                v41 = v32;
                v33 = a1;
                LOWORD(v33) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
                sub_C017E800(1, v33, v41, 0);
                LOBYTE((*off_C00E4230)[9259]) = 1;
                BYTE1((*off_C00E4230)[9259]) = 0;
                BYTE2((*off_C00E4230)[9259]) = v44;
                LOWORD((*off_C00E4230)[9260]) = a1;
                v34 = 110 * v44;
                LOWORD(v34) = *((uint8_t *)&(*off_C00E4230)[4941] + v34 + 3);
                v35 = sub_C017DE80(v34, 3, v44, 0);
                sub_C0185EA0(v35);
              }
            }
            else
            {
              BYTE1((*off_C00E4230)[9259]) = 0;
            }
            result = sub_C0174160();
          }
        }
        break;
      case 0x75:
        if ( BYTE1((*off_C00E4230)[16 * a1 + 9835]) != 0 )
        {
          if ( BYTE1((*off_C00E4230)[16 * a1 + 9835]) == 1 )
          {
            sub_C01A44C0(2, 0);
            result = (int)off_C00E4230;
            LOBYTE((*off_C00E4230)[8831]) = 0;
          }
          else if ( BYTE1((*off_C00E4230)[16 * a1 + 9835]) == 2 )
          {
            HIBYTE((*off_C00E4230)[5957]) = 0;
            result = sub_C01A3F60(8, 1);
          }
          else
          {
            result = (int)&(*off_C00E4230)[16 * a1 + 9833] + 2;
            if ( BYTE1((*off_C00E4230)[16 * a1 + 9835]) == 3 )
            {
              result = (int)off_C00E4230;
              HIBYTE((*off_C00E4230)[5957]) = 1;
            }
          }
        }
        else
        {
          sub_C01A44C0(1, 0);
          result = (int)off_C00E4230;
          LOBYTE((*off_C00E4230)[8831]) = 1;
        }
        break;
      case 0x77:
        v26 = a1;
        LOWORD(v26) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
        v50 = sub_C01A0300(v26, (char *)&(*off_C00E4230)[16 * a1 + 9835] + 1);
        v27 = a1;
        LOWORD(v27) = *((uint16_t *)&(*off_C00E4230)[9899] + a1 + 1);
        result = sub_C017EB30(v50, v27, 0);
        break;
      case 0x78:
        result = sub_C017D7A0(v45[8] & 0xF | (uint16_t)(16 * (v45[7] & 0xF)));
        break;
      case 0x7E:
        if ( BYTE1((*off_C00E4230)[16 * a1 + 9835]) != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + a1 + 2) |= 0x80u;
          result = a1;
        }
        else if ( BYTE1((*off_C00E4230)[16 * a1 + 9834]) == 76 )
        {
          HIWORD((*off_C00E4230)[9916]) = BYTE2((*off_C00E4230)[5880]);
          sub_C017C040(2);
          LOWORD((*off_C00E4230)[9696]) = 1;
          result = sub_C0174160();
        }
        else
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + a1 + 2) |= 0x80u;
          result = a1;
        }
        break;
      case 0x7F:
        if ( BYTE1((*off_C00E4230)[16 * a1 + 9835]) != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + a1 + 2) |= 0x80u;
          result = a1;
        }
        else if ( BYTE1((*off_C00E4230)[16 * a1 + 9834]) == 76 )
        {
          v4 = sub_C017D060();
          sub_C017D380(v4);
          HIWORD((*off_C00E4230)[9916]) = BYTE2((*off_C00E4230)[5880]);
          sub_C017C040(2);
          LOWORD((*off_C00E4230)[9696]) = 1;
          result = sub_C0174160();
        }
        else
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + a1 + 2) |= 0x80u;
          result = a1;
        }
        break;
      default:
        result = a1;
        break;
    }
  }
  return result;
}
int sub_C01775F0(int a1)
{
  int result; 
  char v2; 
  char v3; 
  uint8_t v4; 
  char *v5; 
  char v6; 

  result = (int16_t)sub_C017AC70(a1);
  if ( (int16_t)result != -1 )
  {
    v3 = BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9834]);
    v6 = BYTE2((*off_C00E4230)[16 * (uint16_t)a1 + 9834]);
    v2 = HIBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9834]);
    v4 = (*off_C00E4230)[16 * (uint16_t)a1 + 9835];
    switch ( v6 )
    {
      case 0:
        if ( v2 != 0 || v4 != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          result = (uint16_t)a1;
        }
        else
        {
          result = (int16_t)sub_C017AD60(v6, v2, 0, v3, a1);
          if ( (uint16_t)result == 0 )
          {
            BYTE2((*off_C00E4230)[5956]) = 0;
            HIBYTE((*off_C00E4230)[5956]) = v6;
            LOBYTE((*off_C00E4230)[5957]) = 0;
            BYTE1((*off_C00E4230)[5957]) = 0;
            result = sub_C01A3F60(4, 1);
          }
        }
        break;
      case 1:
        if ( v2 != 0 || v4 != 0 || v3 != 76 )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          result = (uint16_t)a1;
        }
        else
        {
          BYTE2((*off_C00E4230)[5956]) = 4;
          BYTE1((*off_C00E4230)[5957]) = 1;
          result = sub_C01A3F60(4, 1);
        }
        break;
      case 2:
        if ( v2 == 1 )
        {
          switch ( v4 )
          {
            case 0u:
            case 0x10u:
            case 0x20u:
            case 0x30u:
            case 0x40u:
            case 0x70u:
              result = (int16_t)sub_C017AD60(v6, v2, v4, v3, a1);
              if ( (uint16_t)result == 0 )
              {
                BYTE2((*off_C00E4230)[5956]) = 1;
                HIBYTE((*off_C00E4230)[5956]) = v6;
                LOBYTE((*off_C00E4230)[5957]) = v2;
                BYTE1((*off_C00E4230)[5957]) = v4;
                result = sub_C01A3F60(4, 1);
              }
              break;
            default:
              *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
              result = (uint16_t)a1;
              break;
          }
        }
        else
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          result = (uint16_t)a1;
        }
        break;
      case 3:
        if ( v2 != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          result = (uint16_t)a1;
        }
        else if ( v4 == 0 || v4 == 32 )
        {
          result = (int16_t)sub_C017AD60(v6, v2, v4, v3, a1);
          if ( (uint16_t)result == 0 )
          {
            BYTE2((*off_C00E4230)[5956]) = 1;
            HIBYTE((*off_C00E4230)[5956]) = v6;
            LOBYTE((*off_C00E4230)[5957]) = 0;
            BYTE1((*off_C00E4230)[5957]) = v4;
            result = sub_C01A3F60(4, 1);
          }
        }
        else
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          result = (uint16_t)a1;
        }
        break;
      case 8:
        result = (int16_t)sub_C017AD60(v6, v2, v4, v3, a1);
        if ( (uint16_t)result == 0 )
        {
          if ( (BYTE2((*off_C00E4230)[5880]) != 0 || v3 != 87) && (uint8_t)sub_C01A0100(27) != (v2 & 0x7F) )
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 8u;
          result = (uint16_t)a1;
          if ( *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) == 0 )
          {
            if ( v4 == 0 || v4 == 48 || v4 == 112 )
            {
              BYTE2((*off_C00E4230)[5956]) = 1;
              HIBYTE((*off_C00E4230)[5956]) = v6;
              LOBYTE((*off_C00E4230)[5957]) = v2;
              BYTE1((*off_C00E4230)[5957]) = v4;
              result = sub_C01A3F60(4, 1);
            }
            else
            {
              *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
              result = (uint16_t)a1;
            }
          }
        }
        break;
      case 9:
        if ( v2 != 0 || v4 != 23 )
        {
          if ( (uint8_t)sub_C01A0100(27) != (v2 & 0x7F) )
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 8u;
            return (uint16_t)a1;
          }
          if ( v4 != 0 )
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
            return (uint16_t)a1;
          }
        }
        result = (int16_t)sub_C017AD60(v6, v2, v4, v3, a1);
        if ( (uint16_t)result == 0 )
        {
          BYTE2((*off_C00E4230)[5956]) = 1;
          HIBYTE((*off_C00E4230)[5956]) = v6;
          LOBYTE((*off_C00E4230)[5957]) = v2;
          BYTE1((*off_C00E4230)[5957]) = v4;
          result = sub_C01A3F60(4, 1);
        }
        break;
      case 16:
        if ( v2 != 0 || v4 != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          result = (uint16_t)a1;
        }
        else
        {
          result = (int16_t)sub_C017AD60(v6, v2, 0, v3, a1);
          if ( (uint16_t)result == 0 )
          {
            BYTE2((*off_C00E4230)[5956]) = 1;
            HIBYTE((*off_C00E4230)[5956]) = v6;
            LOBYTE((*off_C00E4230)[5957]) = 0;
            BYTE1((*off_C00E4230)[5957]) = 0;
            result = sub_C01A3F60(4, 1);
          }
        }
        break;
      case 32:
        if ( v2 != 0 )
        {
          v5 = (char *)&(*off_C00E4230)[16 * (uint16_t)a1 + 9833] + 2;
          if ( (int16_t)((v5[6] & 0x7F) + ((v5[5] & 0x7F) << 7)) == 1003 )
          {
            result = (int16_t)sub_C017AD60(v6, v2, v4, v3, a1);
            if ( (uint16_t)result == 0 )
            {
              BYTE2((*off_C00E4230)[5956]) = 19;
              BYTE1((*off_C00E4230)[5957]) = -1;
              LOBYTE((*off_C00E4230)[5957]) = BYTE1((*off_C00E4230)[5957]);
              HIBYTE((*off_C00E4230)[5956]) = (*off_C00E4230)[5957];
              result = sub_C01A3F60(4, 1);
            }
          }
          else
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
            result = (uint16_t)a1;
          }
        }
        else if ( v4 != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          result = (uint16_t)a1;
        }
        else
        {
          result = (int16_t)sub_C017AD60(v6, v2, 0, v3, a1);
          if ( (uint16_t)result == 0 )
          {
            BYTE2((*off_C00E4230)[5956]) = 19;
            BYTE1((*off_C00E4230)[5957]) = 0;
            LOBYTE((*off_C00E4230)[5957]) = BYTE1((*off_C00E4230)[5957]);
            HIBYTE((*off_C00E4230)[5956]) = (*off_C00E4230)[5957];
            result = sub_C01A3F60(4, 1);
          }
        }
        break;
      case 48:
      case 49:
        if ( v2 != 0 || v4 >= 6u )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          result = (uint16_t)a1;
        }
        else
        {
          result = (int16_t)sub_C017AD60(v6, v2, v4, v3, a1);
          if ( (uint16_t)result == 0 )
          {
            BYTE2((*off_C00E4230)[5956]) = 3;
            LOBYTE((*off_C00E4230)[5957]) = v6 & 1;
            BYTE1((*off_C00E4230)[5957]) = v4;
            result = sub_C01A3F60(4, 1);
          }
        }
        break;
      case 64:
        if ( v2 != 0 || v4 >= 0x40u )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          result = (uint16_t)a1;
        }
        else
        {
          result = (int16_t)sub_C017AD60(v6, v2, v4, v3, a1);
          if ( (uint16_t)result == 0 )
          {
            BYTE2((*off_C00E4230)[5956]) = 2;
            HIBYTE((*off_C00E4230)[5956]) = v6;
            LOBYTE((*off_C00E4230)[5957]) = 0;
            BYTE1((*off_C00E4230)[5957]) = v4;
            result = sub_C01A3F60(4, 1);
          }
        }
        break;
      default:
        *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
        result = (uint16_t)a1;
        break;
    }
  }
  return result;
}
int sub_C01781B0(uint16_t a1)
{
  int result; 
  char v2; 
  char v3; 
  char v4; 

  v4 = BYTE2((*off_C00E4230)[16 * a1 + 9834]);
  v2 = HIBYTE((*off_C00E4230)[16 * a1 + 9834]);
  v3 = (*off_C00E4230)[16 * a1 + 9835];
  switch ( v4 )
  {
    case 0:
    case 2:
    case 3:
    case 8:
    case 9:
    case 16:
    case 32:
      BYTE2((*off_C00E4230)[5956]) = 16;
      HIBYTE((*off_C00E4230)[5956]) = v4;
      LOBYTE((*off_C00E4230)[5957]) = v2;
      BYTE1((*off_C00E4230)[5957]) = v3;
      result = sub_C01A3F60(4, 1);
      break;
    default:
      *((uint8_t *)&(*off_C00E4230)[9832] + a1 + 2) |= 0x10u;
      result = a1;
      break;
  }
  return result;
}
int sub_C01784B0(uint8_t a1)
{
  return sub_C01784E0(a1);
}
int16_t sub_C01784E0(uint16_t a1)
{
  uint8_t v2; 
  int16_t v3; 

  v3 = 0;
  if ( HIBYTE((*off_C00E4230)[16 * a1 + 9833]) == 127 )
  {
    if ( BYTE1((*off_C00E4230)[16 * a1 + 9834]) == 4 )
    {
      if ( BYTE2((*off_C00E4230)[16 * a1 + 9834]) != 1 )
        v3 = -1;
    }
    else
    {
      v3 = -1;
    }
  }
  else
  {
    v3 = -1;
  }
  if ( v3 == 0 && LOBYTE((*off_C00E4230)[16 * a1 + 9834]) != 127 )
  {
    v2 = (*off_C00E4230)[5880];
    if ( LOBYTE((*off_C00E4230)[16 * a1 + 9834]) != v2 && v2 != 16 )
      v3 = -1;
  }
  if ( v3 == 0 )
    sub_C017D480(66 * LOBYTE((*off_C00E4230)[16 * a1 + 9835]) / 127, 4, 0);
  return v3;
}
int sub_C0178600(uint16_t a1, int a2)
{
  char v3; 
  int16_t v4; 
  char v5; 

  v4 = 0;
  v3 = BYTE1((*off_C00E4230)[16 * a1 + 9834]);
  v5 = BYTE2((*off_C00E4230)[16 * a1 + 9835]);
  switch ( LOBYTE((*off_C00E4230)[16 * a1 + 9835]) )
  {
    case 0:
      if ( v3 == 76 )
      {
        v4 = 7;
      }
      else if ( v3 == 87 )
      {
        v4 = 24;
      }
      break;
    case 2:
      switch ( v5 )
      {
        case 0:
          v4 = 14;
          break;
        case 16:
        case 48:
        case 112:
          v4 = 6;
          break;
        case 32:
          v4 = 15;
          break;
        case 64:
          v4 = 33;
          break;
        default:
          return v4 + 1;
      }
      break;
    case 3:
      if ( v5 != 0 )
      {
        if ( v5 == 32 )
          v4 = 6;
      }
      else
      {
        v4 = 18;
      }
      break;
    case 8:
      if ( v5 != 0 )
      {
        if ( v5 == 48 )
        {
          v4 = 63;
        }
        else if ( v5 == 112 )
        {
          v4 = 4;
        }
      }
      else
      {
        v4 = 41;
      }
      break;
    case 9:
      if ( v5 != 0 )
      {
        if ( v5 == 23 )
          v4 = 6;
      }
      else
      {
        v4 = 23;
      }
      break;
    case 0xB:
      v4 = 18;
      break;
    case 0x10:
      v4 = 15;
      break;
    case 0x20:
      if ( BYTE1((*off_C00E4230)[16 * a1 + 9835]) != 0 || v5 != 0 )
      {
        if ( (int16_t)a2 == 1003 )
          v4 = 384;
        else
          v4 = sub_C0190DB0(a2);
      }
      else
      {
        v4 = 1387;
      }
      break;
    case 0x30:
    case 0x40:
      v4 = 163;
      break;
    case 0x31:
      v4 = 1387;
      break;
    default:
      return v4 + 1;
  }
  return v4 + 1;
}
int16_t sub_C01789C0(int a1)
{
  int v1; 
  int v2; 
  int v3; 
  int v4; 
  char v6; 
  char v7; 
  uint8_t v8; 
  char *v9; 
  char v10; 

  LOWORD(v1) = sub_C017AC70(a1);
  if ( (int16_t)v1 != -1 )
  {
    v7 = BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9834]);
    v10 = (*off_C00E4230)[16 * (uint16_t)a1 + 9835];
    v6 = BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9835]);
    v8 = BYTE2((*off_C00E4230)[16 * (uint16_t)a1 + 9835]);
    switch ( v10 )
    {
      case 0:
      case 16:
        if ( v6 != 0 || v8 != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          LOWORD(v1) = a1;
        }
        else
        {
          LOWORD(v1) = sub_C017AD60(v10, v6, 0, v7, a1);
          if ( (uint16_t)v1 == 0 )
          {
            *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = 0;
            LOWORD(v1) = *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1);
            *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1) = v1;
          }
        }
        break;
      case 2:
        if ( v6 == 1 )
        {
          switch ( v8 )
          {
            case 0u:
            case 0x10u:
            case 0x20u:
            case 0x30u:
            case 0x40u:
            case 0x70u:
              v1 = (int16_t)sub_C017AD60(v10, v6, v8, v7, a1);
              if ( (uint16_t)v1 == 0 )
              {
                LOWORD(v1) = v8;
                *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = sub_C019F130(v10, v1);
                LOWORD(v1) = *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1);
                *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1) = v1;
              }
              break;
            default:
              *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
              LOWORD(v1) = a1;
              break;
          }
        }
        else
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          LOWORD(v1) = a1;
        }
        break;
      case 3:
        if ( v6 != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          LOWORD(v1) = a1;
        }
        else if ( v8 == 0 || v8 == 32 )
        {
          v1 = (int16_t)sub_C017AD60(v10, v6, v8, v7, a1);
          if ( (uint16_t)v1 == 0 )
          {
            LOWORD(v1) = v8;
            *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = sub_C019F130(v10, v1);
            LOWORD(v1) = *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1);
            *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1) = v1;
          }
        }
        else
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          LOWORD(v1) = a1;
        }
        break;
      case 8:
        LOWORD(v1) = sub_C017AD60(v10, v6, v8, v7, a1);
        if ( (uint16_t)v1 == 0 )
        {
          if ( BYTE2((*off_C00E4230)[5880]) == 0 && v7 == 87 || (uint8_t)sub_C01A0100(27) == (v6 & 0x7F) )
          {
            v2 = v8;
            if ( v8 == 0 || v8 == 48 || v8 == 112 )
            {
              LOWORD(v2) = v8;
              *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = sub_C019F130(v10, v2);
              LOWORD(v1) = *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1);
              *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1) = v1;
            }
            else
            {
              *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
              LOWORD(v1) = a1;
            }
          }
          else
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 8u;
            LOWORD(v1) = a1;
          }
        }
        break;
      case 9:
        LOWORD(v1) = sub_C017AD60(v10, v6, v8, v7, a1);
        if ( (uint16_t)v1 == 0 )
        {
          if ( BYTE2((*off_C00E4230)[5880]) == 0 && v7 == 87 || (uint8_t)sub_C01A0100(27) == (v6 & 0x7F) )
          {
            if ( v8 != 0 && v8 != 23 )
            {
              LOWORD(v1) = a1;
              *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
            }
            else
            {
              *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = v8;
              LOWORD(v1) = *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1);
              *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1) = v1;
            }
          }
          else
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 8u;
            LOWORD(v1) = a1;
          }
        }
        break;
      case 11:
        if ( v6 != 2 || v8 != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          LOWORD(v1) = a1;
        }
        else
        {
          LOWORD(v1) = sub_C017AD60(v10, v6, v8, v7, a1);
          if ( (uint16_t)v1 == 0 )
          {
            *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = 0;
            LOWORD(v1) = *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1);
            *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1) = v1;
          }
        }
        break;
      case 32:
        if ( v6 != 0 || v8 != 0 )
        {
          v9 = (char *)&(*off_C00E4230)[16 * (uint16_t)a1 + 9833] + 2;
          *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = (v9[8] & 0x7F) + ((v9[7] & 0x7F) << 7);
          v3 = (uint16_t)a1;
          LOWORD(v3) = *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1);
          *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = sub_C019F130(v10, v3);
          if ( *((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) == -1
            || *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) != 1003
            && (v4 = (uint16_t)a1,
                LOWORD(v4) = *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1),
                (int16_t)sub_C0190D90(v4) == -1) )
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
            LOWORD(v1) = a1;
          }
          else
          {
            LOWORD(v1) = sub_C017AD60(v10, v6, v8, v7, a1);
            if ( (uint16_t)v1 == 0 )
            {
              LOWORD(v1) = *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1);
              *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1) = v1;
            }
          }
        }
        else
        {
          LOWORD(v1) = sub_C017AD60(v10, v6, 0, v7, a1);
          if ( (uint16_t)v1 == 0 )
          {
            *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = 0;
            LOWORD(v1) = *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1);
            *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1) = v1;
          }
        }
        break;
      case 48:
        if ( v6 != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x20u;
          LOWORD(v1) = a1;
        }
        else if ( v8 >= 6u )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x20u;
          LOWORD(v1) = a1;
        }
        else
        {
          LOWORD(v1) = sub_C017AD60(v10, v6, v8, v7, a1);
          if ( (uint16_t)v1 == 0 )
          {
            *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = 0;
            LOWORD(v1) = *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1);
            *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1) = v1;
          }
        }
        break;
      case 49:
        if ( v6 != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x20u;
          LOWORD(v1) = a1;
        }
        else if ( v8 >= 6u )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x20u;
          LOWORD(v1) = a1;
        }
        else
        {
          LOWORD(v1) = sub_C017AD60(v10, v6, v8, v7, a1);
          if ( (uint16_t)v1 == 0 )
          {
            *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = 163;
            LOWORD(v1) = *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1);
            *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1) = v1;
          }
        }
        break;
      case 64:
        if ( v6 != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x20u;
          LOWORD(v1) = a1;
        }
        else if ( v8 >= 0x40u )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x20u;
          LOWORD(v1) = a1;
        }
        else
        {
          LOWORD(v1) = sub_C017AD60(v10, v6, v8, v7, a1);
          if ( (uint16_t)v1 == 0 )
          {
            *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = 0;
            LOWORD(v1) = *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1);
            *((uint16_t *)&(*off_C00E4230)[9901] + (uint16_t)a1 + 1) = v1;
          }
        }
        break;
      default:
        *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
        LOWORD(v1) = a1;
        break;
    }
  }
  return v1;
}
int16_t sub_C01797B0(int a1)
{
  int16_t result; 
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  int v11; 
  int v12; 
  int v13; 
  int v14; 
  int v15; 
  int v16; 
  int v17; 
  int v18; 
  int v19; 
  int v20; 
  int v21; 
  int v22; 
  int v23; 
  int v24; 
  int v25; 
  int v26; 
  int16_t v27; 
  char v28; 
  uint8_t v29; 
  int16_t v30; 
  uint8_t v31; 
  char v32; 
  char *v33; 
  char v34; 

  v30 = 1;
  if ( (int16_t)sub_C017AC70(a1) == -1 )
    return 1;
  v33 = (char *)&(*off_C00E4230)[16 * (uint16_t)a1 + 9833] + 2;
  v32 = (*off_C00E4230)[16 * (uint16_t)a1 + 9834] & 0x70;
  v29 = BYTE1((*off_C00E4230)[16 * (uint16_t)a1 + 9834]);
  v34 = BYTE2((*off_C00E4230)[16 * (uint16_t)a1 + 9834]);
  v28 = HIBYTE((*off_C00E4230)[16 * (uint16_t)a1 + 9834]);
  v31 = (*off_C00E4230)[16 * (uint16_t)a1 + 9835];
  switch ( v34 )
  {
    case 0:
      if ( v28 != 0 )
      {
        *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
      }
      else
      {
        v2 = (int16_t)sub_C017AD60(v34, v28, v31, v29, a1);
        if ( (uint16_t)v2 == 0 )
        {
          LOWORD(v2) = v31;
          *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = sub_C019F130(v34, v2);
          if ( v31 == 126 )
          {
            *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 126;
            v30 = 1;
          }
          else if ( v31 == 127 )
          {
            *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 127;
            v30 = 1;
          }
          else if ( *((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) == -1
                 || *((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) >= 24 )
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          }
          else if ( ((uint8_t*)&byte_C00F31C0)[*((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)] != 0 )
          {
            *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 0;
            v3 = (uint8_t)((uint8_t*)&byte_C00F31C0)[*((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)];
            v4 = 3 * v3;
            LOWORD(v4) = (uint8_t)byte_C00F2FBC[6 * v3];
            v30 = sub_C019F4A0(v4);
          }
          else
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
            if ( v32 == 16 )
              sub_C01A4030(5);
          }
        }
      }
      goto LABEL_141;
    case 2:
      if ( v28 == 1 )
      {
        v5 = (int16_t)sub_C017AD60(v34, v28, v31, v29, a1);
        if ( (uint16_t)v5 == 0 )
        {
          LOWORD(v5) = v31;
          *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = sub_C019F130(v34, v5);
          if ( *((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) == -1 )
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          }
          else if ( *((uint8_t *)&(*off_C00E4230)[9115]
                    + *((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)
                    + 2) != 0 )
          {
            v6 = *((uint8_t *)&(*off_C00E4230)[9115]
                 + *((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)
                 + 2);
            v7 = 3 * v6;
            LOWORD(v7) = (uint8_t)byte_C00F2FBC[6 * v6];
            v30 = sub_C019F4A0(v7);
            *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 2;
          }
          else
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
            if ( v32 == 16 )
              sub_C01A4030(5);
          }
        }
      }
      else
      {
        *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
      }
      goto LABEL_141;
    case 3:
      if ( v28 != 0 )
      {
        *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
      }
      else
      {
        v8 = (int16_t)sub_C017AD60(v34, v28, v31, v29, a1);
        if ( (uint16_t)v8 == 0 )
        {
          LOWORD(v8) = v31;
          *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = sub_C019F130(v34, v8);
          if ( *((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) == -1 )
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          }
          else if ( *((uint8_t *)&(*off_C00E4230)[9115]
                    + *((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)
                    + 2) != 0 )
          {
            v9 = *((uint8_t *)&(*off_C00E4230)[9115]
                 + *((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)
                 + 2);
            v10 = 3 * v9;
            LOWORD(v10) = (uint8_t)byte_C00F2FBC[6 * v9];
            v30 = sub_C019F4A0(v10);
            *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 3;
          }
          else
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
            if ( v32 == 16 )
              sub_C01A4030(5);
          }
        }
      }
      goto LABEL_141;
    case 6:
      if ( v28 != 0 )
      {
        *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
      }
      else if ( v31 >= 0x20u )
      {
        *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
        if ( v32 == 16 )
          sub_C01A4030(5);
      }
      else if ( (uint16_t)sub_C017AD60(v34, v28, v31, v29, a1) == 0 )
      {
        *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 6;
        *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = v31;
        v30 = 32 - v31;
      }
      goto LABEL_141;
    case 7:
      if ( v28 != 0 )
      {
        *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
      }
      else if ( v31 >= 0x30u )
      {
        *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
        if ( v32 == 16 )
          sub_C01A4030(5);
      }
      else if ( (uint16_t)sub_C017AD60(v34, v28, v31, v29, a1) == 0 )
      {
        *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 7;
        *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = v31;
        v30 = 48 - v31;
      }
      goto LABEL_141;
    case 8:
      if ( (uint16_t)sub_C017AD60(v34, v28, v31, v29, a1) == 0 )
      {
        HIWORD(v11) = HIWORD(off_C00E4230);
        if ( BYTE2((*off_C00E4230)[5880]) == 0 )
          v11 = v29;
        LOWORD(v11) = v31;
        *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = sub_C019F130(v34, v11);
        if ( *((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) == -1 )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
        }
        else if ( byte_C00F31F8[*((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)] != 0 )
        {
          v12 = (uint8_t)byte_C00F31F8[*((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)];
          v13 = 3 * v12;
          LOWORD(v13) = (uint8_t)byte_C00F2FBC[6 * v12];
          v30 = sub_C019F4A0(v13);
          *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 8;
        }
        else
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          if ( v32 == 16 )
            sub_C01A4030(5);
        }
      }
      goto LABEL_141;
    case 9:
      if ( v31 != 0 || BYTE2((*off_C00E4230)[5880]) == 0 )
      {
        v14 = (int16_t)sub_C017AD60(v34, v28, v31, v29, a1);
        if ( (uint16_t)v14 == 0 )
        {
          LOWORD(v14) = v31;
          *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = sub_C019F130(v34, v14);
          if ( *((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) == -1 )
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          }
          else if ( byte_C00F3268[*((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)] != 0 )
          {
            v15 = (uint8_t)byte_C00F3268[*((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)];
            v16 = 3 * v15;
            LOWORD(v16) = (uint8_t)byte_C00F2FBC[6 * v15];
            v30 = sub_C019F4A0(v16);
            *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 9;
          }
          else
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
            if ( v32 == 16 )
              sub_C01A4030(5);
          }
        }
LABEL_141:
        result = v30;
      }
      else
      {
        *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x80u;
        result = 1;
      }
      break;
    case 10:
      if ( v28 != 0 || v31 > 0xEu )
      {
        *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
      }
      else if ( (uint16_t)sub_C017AD60(v34, v28, v31, v29, a1) == 0 )
      {
        *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 10;
        v30 = 1;
      }
      goto LABEL_141;
    case 11:
      if ( v28 != 0 )
      {
        if ( v28 == 1 )
        {
          if ( (uint16_t)sub_C017AD60(v34, v28, v31, v29, a1) == 0 )
          {
            *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = v31;
            v19 = (uint8_t)byte_C00F4638[*((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)];
            v20 = 3 * v19;
            LOWORD(v20) = (uint8_t)byte_C00F3CF4[6 * v19];
            v30 = sub_C019F4A0(v20);
            *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 118;
          }
        }
        else if ( v28 == 2 )
        {
          if ( (uint16_t)sub_C017AD60(v34, v28, v31, v29, a1) == 0 )
          {
            *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = v31;
            v21 = (uint8_t)byte_C00F4638[*((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)];
            v22 = 3 * v21;
            LOWORD(v22) = (uint8_t)byte_C00F3CF4[6 * v21];
            v30 = sub_C019F4A0(v22);
            *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 119;
          }
        }
        else
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
        }
      }
      else if ( (uint16_t)sub_C017AD60(v34, v28, v31, v29, a1) == 0 )
      {
        *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = v31;
        v17 = (uint8_t)byte_C00F4638[*((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)];
        v18 = 3 * v17;
        LOWORD(v18) = (uint8_t)byte_C00F3CF4[6 * v17];
        v30 = sub_C019F4A0(v18);
        *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 117;
      }
      goto LABEL_141;
    case 16:
      if ( v28 != 0 )
      {
        *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
      }
      else
      {
        v23 = (int16_t)sub_C017AD60(v34, v28, v31, v29, a1);
        if ( (uint16_t)v23 == 0 )
        {
          LOWORD(v23) = v31;
          *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = sub_C019F130(v34, v23);
          if ( *((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) == -1 )
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          }
          else if ( byte_C00F31E8[*((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)] != 0 )
          {
            if ( *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) == 11 )
            {
              v30 = 2;
              *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 16;
            }
            else if ( *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) == 12 )
            {
              *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
              if ( v32 == 16 )
                sub_C01A4030(5);
            }
            else
            {
              v24 = (uint8_t)byte_C00F31E8[*((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)];
              v25 = 3 * v24;
              LOWORD(v25) = (uint8_t)byte_C00F2FBC[6 * v24];
              v30 = sub_C019F4A0(v25);
              *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 16;
            }
          }
          else
          {
            *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
            if ( v32 == 16 )
              sub_C01A4030(5);
          }
        }
      }
      goto LABEL_141;
    case 32:
      if ( (uint16_t)sub_C017AD60(v34, v28, v31, v29, a1) == 0 )
      {
        *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = (v33[6] & 0x7F) + ((v33[5] & 0x7F) << 7);
        v26 = (uint16_t)a1;
        LOWORD(v26) = *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1);
        *((uint16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) = sub_C019F130(v34, v26);
        if ( *((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) == -1 )
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
        }
        else if ( *((uint8_t *)&(*off_C00E4230)[5969] + *((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1)
                                                    + 1) != 0 )
        {
          if ( *((int16_t *)&(*off_C00E4230)[9899] + (uint16_t)a1 + 1) <= 1386 )
            v27 = sub_C019F4A0((uint8_t)byte_C00F3CF4[6
                                                            * *((uint8_t *)&(*off_C00E4230)[5969]
                                                              + *((int16_t *)&(*off_C00E4230)[9899]
                                                                + (uint16_t)a1
                                                                + 1)
                                                              + 1)]);
          else
            v27 = sub_C019F4A0(0);
          v30 = v27;
          *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 32;
        }
        else
        {
          *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
          if ( v32 == 16 )
            sub_C01A4030(5);
        }
      }
      goto LABEL_141;
    case 48:
      if ( v28 != 0 || v31 != 0 || v29 != 39 )
      {
        *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
      }
      else
      {
        v30 = 3;
        *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 120;
      }
      goto LABEL_141;
    case 112:
      if ( (uint16_t)sub_C017AD60(v34, v28, v31, v29, a1) == 0 )
      {
        v30 = 1;
        *((uint8_t *)&(*off_C00E4230)[9904] + (uint16_t)a1 + 2) = 112;
      }
      goto LABEL_141;
    default:
      *((uint8_t *)&(*off_C00E4230)[9832] + (uint16_t)a1 + 2) |= 0x10u;
      goto LABEL_141;
  }
  return result;
}
int16_t sub_C017AC70(uint16_t a1)
{
  char v2; 

  if ( HIBYTE((*off_C00E4230)[16 * a1 + 9833]) == 67 )
  {
    v2 = (*off_C00E4230)[5880];
    if ( ((*off_C00E4230)[16 * a1 + 9834] & 0xF) == v2 || v2 == 16 )
    {
      return 0;
    }
    else
    {
      *((uint8_t *)&(*off_C00E4230)[9832] + a1 + 2) |= 2u;
      return -1;
    }
  }
  else
  {
    *((uint8_t *)&(*off_C00E4230)[9832] + a1 + 2) |= 1u;
    return -1;
  }
}
int16_t sub_C017AD60(char a1, uint8_t a2, uint8_t a3, char a4, uint16_t a5)
{
  int16_t v6; 

  switch ( a1 )
  {
    case 0:
      if ( a4 == 76 || a4 == 87 )
        v6 = 0;
      else
        v6 = -1;
      break;
    case 2:
    case 3:
    case 6:
    case 7:
    case 112:
      if ( a4 == 76 )
        v6 = 0;
      else
        v6 = -1;
      break;
    case 8:
      if ( a4 == 76 )
      {
        if ( a2 >= 0x10u )
          v6 = -1;
        else
          v6 = 0;
      }
      else
      {
        v6 = -1;
      }
      break;
    case 9:
      if ( a3 >= 0x17u )
      {
        if ( a4 == 87 )
          v6 = 0;
        else
          v6 = -1;
      }
      else if ( a4 == 87 || a4 == 76 )
      {
        v6 = 0;
      }
      else
      {
        v6 = -1;
      }
      break;
    case 10:
      v6 = -1;
      break;
    case 11:
    case 16:
    case 48:
    case 49:
    case 64:
      if ( a4 == 87 )
        v6 = 0;
      else
        v6 = -1;
      break;
    case 32:
      if ( a4 == 87 )
      {
        if ( *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) == 33
          || *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) == 81
          || *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) == 97 )
        {
          v6 = 0;
        }
        else
        {
          v6 = -1;
        }
      }
      else
      {
        v6 = -1;
      }
      break;
    default:
      v6 = -1;
      break;
  }
  if ( v6 == -1 )
    *((uint8_t *)&(*off_C00E4230)[9832] + a5 + 2) |= 4u;
  return v6;
}
int *sub_C017B0E0()
{
  int *result; 

  HIBYTE((*off_C00E4230)[9911]) = -1;
  LOBYTE((*off_C00E4230)[9912]) = -1;
  result = (int *)off_C00E4230;
  BYTE1((*off_C00E4230)[9912]) = -1;
  return result;
}
int sub_C017B110(uint16_t a1)
{
  *((uint8_t *)&(*off_C00E4230)[9911] + a1 + 2) = -1;
  return a1;
}
char sub_C017B140(int a1, int a2)
{
  int v2; 

  if ( (a2 & 0x80u) == 0 )
    return sub_C017B220(a1, a2);
  if ( (uint8_t)a2 >= 0xF0u )
  {
    sub_C0174690();
  }
  else
  {
    *((uint8_t *)&(*off_C00E4230)[9911] + (uint16_t)a1 + 2) = a2;
    v2 = (uint16_t)a1;
    LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[9911] + (uint16_t)a1 + 2);
    sub_C017B1E0(a1, v2);
  }
  return 0;
}
int sub_C017B1E0(uint16_t a1, char a2)
{
  *((uint16_t *)&(*off_C00E4230)[9827] + a1 + 1) = 0;
  return sub_C017B2F0(a1, a2);
}
char sub_C017B220(uint16_t a1, char a2)
{
  if ( *((uint8_t *)&(*off_C00E4230)[9911] + a1 + 2) == 255 )
  {
    sub_C0174690();
    return 0;
  }
  else
  {
    sub_C017B2F0(a1, a2);
    if ( *((uint16_t *)&(*off_C00E4230)[9827] + a1 + 1) == (uint8_t)byte_C00E6880[(*((uint8_t *)&(*off_C00E4230)[9911]
                                                                                        + a1
                                                                                        + 2) >> 4)
                                                                                     & 7] )
    {
      *((uint16_t *)&(*off_C00E4230)[9827] + a1 + 1) = 1;
      return 1;
    }
    else
    {
      return 0;
    }
  }
}
int sub_C017B2F0(uint16_t a1, char a2)
{
  *((uint8_t *)&(*off_C00E4230)[9908] + 3 * a1 + (int16_t)(*((uint16_t *)&(*off_C00E4230)[9827] + a1 + 1))++ + 2) = a2;
  return a1;
}
void sub_C017B350(int a1, uint8_t *a2)
{
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  int i; 
  uint8_t v7; 
  char v8; 
  char v9; 

  if ( BYTE1((*off_C00E4230)[5880]) < 0x10u )
  {
    v9 = *((uint8_t *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]) + 2);
    v8 = *a2 & 0xF;
    sub_C017BA40();
    switch ( *a2 & 0xF0 )
    {
      case 0x80:
      case 0x90:
        if ( HIBYTE((*off_C00E4230)[5499]) >= (unsigned int)LOBYTE((*off_C00E4230)[5500]) )
        {
          if ( sub_C017BB70(a1, *a2) == -1 )
            goto LABEL_62;
          if ( (uint16_t)a1 == 1 )
          {
            if ( a2[2] != 0 && (*a2 & 0xF0) != 0x80 )
            {
              sub_C0185C30(a2, (uint16_t)a1);
              ((int (*)())pvl_fn_ptr(funcs_C017B490[HIBYTE((*off_C00E4230)[8829])]))();
            }
            else
            {
              sub_C0185C30(a2, (uint16_t)a1);
              ((int (*)())pvl_fn_ptr(funcs_C017B462[HIBYTE((*off_C00E4230)[8829])]))();
            }
            goto LABEL_61;
          }
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) == 0 )
          {
            if ( *((uint8_t *)&(*off_C00E4230)[4952] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) != 0
              && (BYTE2((*off_C00E4230)[5880]) != 0 || BYTE1((*off_C00E4230)[5880]) != 127) )
            {
              if ( a2[2] != 0 && (*a2 & 0xF0) != 0x80 )
              {
                sub_C0185C30(a2, (uint16_t)a1);
                ((int (*)())pvl_fn_ptr(funcs_C017B490[HIBYTE((*off_C00E4230)[8829])]))();
              }
              else
              {
                sub_C0185C30(a2, (uint16_t)a1);
                ((int (*)())pvl_fn_ptr(funcs_C017B462[HIBYTE((*off_C00E4230)[8829])]))();
              }
            }
            if ( v9 != v8 || v9 == 127 )
              sub_C017BE90();
            goto LABEL_61;
          }
          if ( v9 != v8 || v9 == 127 )
            sub_C017BE90();
        }
        return;
      case 0xA0:
        goto LABEL_35;
      case 0xB0:
        if ( *((uint8_t *)&(*off_C00E4230)[4952] + 110 * BYTE1((*off_C00E4230)[5880])) != 0 )
        {
          if ( a2[1] == 2 && BYTE2((*off_C00E4230)[5962]) != 0 && (uint16_t)a1 != 1 )
          {
            v7 = BYTE2((*off_C00E4230)[5876]) - 48;
            if ( v7 > 0x20u )
              v7 = 32;
            a2[2] = *((uint8_t *)pvl_host_ptr(off_C00E6888[v7]) + a2[2]);
            if ( BYTE1((*off_C00E4230)[5876]) != 0 )
              a2[1] = 11;
          }
          v2 = sub_C0185C30(a2, (uint16_t)a1);
          sub_C0183EB0(v2);
        }
LABEL_35:
        sub_C017BE90();
        goto LABEL_61;
      case 0xC0:
        for ( i = 0; i < 16; ++i )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * i) == (*a2 & 0xF) )
          {
            if ( BYTE1((*off_C00E4230)[5880]) == i )
            {
              sub_C0185C90(a2, (uint16_t)a1);
              if ( *((uint8_t *)&(*off_C00E4230)[4951] + 110 * i + 3) != 0 )
              {
                HIWORD(v3) = HIWORD(a2);
                LOWORD(v3) = a2[1];
                sub_C017DE80(v3, 3, i, 0);
              }
            }
            else if ( *((uint8_t *)&(*off_C00E4230)[4951] + 110 * i + 3) != 0 )
            {
              sub_C017DCE0(a2[1], 3, i, 0);
            }
          }
        }
        goto LABEL_61;
      case 0xD0:
        if ( sub_C017BB70(a1, *a2) == -1 )
          goto LABEL_62;
        if ( *((uint8_t *)&(*off_C00E4230)[4951] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) != 0 )
        {
          v4 = sub_C0185C90(a2, (uint16_t)a1);
          sub_C0185AD0(v4);
        }
        sub_C017BEE0(a1, a2);
        goto LABEL_61;
      case 0xE0:
        if ( sub_C017BB70(a1, *a2) == -1 )
        {
LABEL_62:
          sub_C017BD20(a1, a2);
        }
        else
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4951] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) != 0 )
          {
            v5 = sub_C0185C30(a2, (uint16_t)a1);
            sub_C0185B40(v5);
          }
          if ( BYTE2((*off_C00E4230)[5962]) == 0 || BYTE1((*off_C00E4230)[5877]) == 0 || (uint16_t)a1 == 1 )
            sub_C017BE90();
LABEL_61:
          sub_C017BB00();
          sub_C01A4040(0);
        }
        break;
      default:
        goto LABEL_61;
    }
  }
}
int16_t sub_C017BB70(int16_t a1, uint8_t a2)
{
  char v3; 
  char v4; 

  if ( a1 == 1 && (a2 == 144 || a2 == 128) )
    return 0;
  if ( BYTE2((*off_C00E4230)[5880]) != 0 )
  {
    v3 = (*off_C00E4230)[5876];
    if ( a1 == 1 && BYTE2((*off_C00E4230)[5877]) == 0 && v3 != 16 )
      a2 = a2 & 0xF0 | v3;
    if ( v3 == 16 || v3 == (a2 & 0xF) )
      return 0;
    else
      return -1;
  }
  else
  {
    v4 = *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880]));
    if ( a1 == 1 && BYTE2((*off_C00E4230)[5877]) == 0 && v4 != 127 )
      a2 = a2 & 0xF0 | v4;
    if ( v4 == (a2 & 0xF) )
      return 0;
    else
      return -1;
  }
}
void sub_C017BD20(int a1, uint8_t *a2)
{
  char v2; 

  v2 = *((uint8_t *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]) + 2);
  switch ( *a2 & 0xF0 )
  {
    case 0x80:
    case 0x90:
      if ( v2 != (*a2 & 0xF) || v2 == 127 )
        sub_C017BE90();
      break;
    case 0xA0:
    case 0xB0:
    case 0xE0:
      sub_C017BE90();
      break;
    case 0xC0:
    case 0xD0:
      sub_C017BEE0(a1, a2);
      break;
    default:
      return;
  }
}
void sub_C017BE90()
{
  sub_C0174690();
  sub_C0174690();
  sub_C0174690();
}
void sub_C017BEE0()
{
  sub_C0174690();
  sub_C0174690();
}
int sub_C017BF10()
{
  int v0; 
  int v1; 
  int v2; 
  int v3; 
  int *v4; 
  int v5; 
  int v6; 

  sub_C017CCA0(16);
  v0 = sub_C01744B0();
  v1 = sub_C01A1D60(v0);
  v2 = sub_C017C030(v1);
  v3 = sub_C017D060(v2);
  sub_C017D380(v3);
  BYTE2((*off_C00E4230)[5877]) = 1;
  BYTE2((*off_C00E4230)[5880]) = 1;
  *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) = 33;
  *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) = 0;
  *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = 0;
  BYTE1((*off_C00E4230)[5967]) = 0;
  BYTE2((*off_C00E4230)[5967]) = 4;
  HIBYTE((*off_C00E4230)[5967]) = 0;
  LOBYTE((*off_C00E4230)[5968]) = 0;
  v4 = (int *)off_C00E4230;
  BYTE2((*off_C00E4230)[8831]) = 1;
  sub_C017D5F0(v4);
  BYTE2((*off_C00E4230)[8831]) = 0;
  v5 = sub_C0187D60();
  v6 = sub_C017CFC0(v5);
  return sub_C01A4060(v6);
}
int sub_C017C030()
{
  return sub_C017C9E0();
}
int sub_C017C040(uint8_t a2)
{
  int result; 
  int v3; 
  int v4; 
  int v5; 
  int16_t v6; 
  int i; 
  int j; 

  sub_C01A1D60();
  result = a2;
  switch ( a2 )
  {
    case 0u:
      v6 = 2;
      break;
    case 2u:
    case 4u:
      v6 = 1;
      break;
    default:
      return result;
  }
  v3 = sub_C017CCA0(v6);
  sub_C017C650(v3);
  switch ( a2 )
  {
    case 0u:
      BYTE2((*off_C00E4230)[5880]) = 0;
      *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) = 81;
      *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) = 112;
      *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = 21;
      break;
    case 1u:
      BYTE2((*off_C00E4230)[5880]) = 1;
      *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) = 33;
      *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) = 0;
      *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = 0;
      break;
    case 2u:
      sub_C01A4070(128, 1);
      BYTE2((*off_C00E4230)[5873]) = BYTE1((*off_C00E4230)[5967]);
      HIBYTE((*off_C00E4230)[5873]) = BYTE2((*off_C00E4230)[5967]);
      LOBYTE((*off_C00E4230)[5874]) = HIBYTE((*off_C00E4230)[5967]);
      BYTE1((*off_C00E4230)[5874]) = (*off_C00E4230)[5968];
      BYTE2((*off_C00E4230)[5880]) = 0;
      for ( i = 0; i < 16; ++i )
      {
        if ( i == 9 )
          HIBYTE((*off_C00E4230)[5188]) = 127;
        else
          *((uint8_t *)&(*off_C00E4230)[4941] + 110 * i + 1) = 0;
        *((uint8_t *)&(*off_C00E4230)[4941] + 110 * i + 2) = 0;
        *((uint8_t *)&(*off_C00E4230)[4941] + 110 * i + 3) = 0;
      }
      if ( HIBYTE((*off_C00E4230)[5876]) == 0 )
        BYTE1((*off_C00E4230)[5877]) = 0;
      if ( LOBYTE((*off_C00E4230)[5877]) == 0 )
      {
        BYTE2((*off_C00E4230)[5877]) = 0;
        BYTE1((*off_C00E4230)[5876]) = 0;
        BYTE2((*off_C00E4230)[5876]) = 64;
      }
      break;
    case 3u:
      sub_C01A4070(128, 1);
      BYTE2((*off_C00E4230)[5880]) = 1;
      *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) = 33;
      *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) = 0;
      *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = 0;
      if ( HIBYTE((*off_C00E4230)[5876]) == 0 )
        BYTE1((*off_C00E4230)[5877]) = 0;
      if ( LOBYTE((*off_C00E4230)[5877]) == 0 )
      {
        BYTE2((*off_C00E4230)[5877]) = 0;
        BYTE1((*off_C00E4230)[5876]) = 0;
        BYTE2((*off_C00E4230)[5876]) = 64;
      }
      break;
    case 4u:
      BYTE2((*off_C00E4230)[5873]) = BYTE1((*off_C00E4230)[5967]);
      HIBYTE((*off_C00E4230)[5873]) = BYTE2((*off_C00E4230)[5967]);
      LOBYTE((*off_C00E4230)[5874]) = HIBYTE((*off_C00E4230)[5967]);
      BYTE1((*off_C00E4230)[5874]) = (*off_C00E4230)[5968];
      BYTE2((*off_C00E4230)[5880]) = 0;
      for ( j = 0; j < 16; ++j )
      {
        if ( j == 9 )
          HIBYTE((*off_C00E4230)[5188]) = 127;
        else
          *((uint8_t *)&(*off_C00E4230)[4941] + 110 * j + 1) = 0;
        *((uint8_t *)&(*off_C00E4230)[4941] + 110 * j + 2) = 0;
        *((uint8_t *)&(*off_C00E4230)[4941] + 110 * j + 3) = 0;
        *((uint8_t *)&(*off_C00E4230)[4955] + 110 * j + 1) = 0;
        *((uint8_t *)&(*off_C00E4230)[4953] + 110 * j) = 0;
      }
      if ( HIBYTE((*off_C00E4230)[5876]) == 0 )
        BYTE1((*off_C00E4230)[5877]) = 0;
      if ( LOBYTE((*off_C00E4230)[5877]) == 0 )
      {
        BYTE2((*off_C00E4230)[5877]) = 0;
        BYTE1((*off_C00E4230)[5876]) = 0;
        BYTE2((*off_C00E4230)[5876]) = 64;
      }
      break;
    default:
      break;
  }
  v4 = sub_C0187D60();
  v5 = sub_C017CFC0(v4);
  sub_C01A4000(v5);
  result = 1 << *(uint8_t *)off_C00E4230;
  dword_C0095F08 |= result;
  return result;
}
int sub_C017C650()
{
  uint16_t j; 
  uint16_t i; 
  uint16_t k; 
  uint16_t m; 
  char *v5; 
  int *v6; 
  char *v7; 
  char *v8; 

  v5 = (char *)&(*off_C00E4230)[5873] + 2;
  BYTE2((*off_C00E4230)[5874]) = 66;
  v5[5] = 0;
  v5[6] = 64;
  v5[27] = 0;
  v6 = &(*off_C00E4230)[5497];
  for ( i = 0; i < 0xFu; ++i )
    *((uint8_t *)v6 + i) = aInitvce[i];
  for ( j = 0; j < 0x10u; ++j )
  {
    v7 = (char *)&(*off_C00E4230)[4941] + 110 * j;
    for ( k = 0; k < 0x6Eu; ++k )
    {
      if ( k == 4 )
      {
        v7[k] = j;
      }
      else if ( j == 9 )
      {
        if ( k == 1 )
          v7[k] = 127;
        else
          v7[k] = *((uint8_t *)dword_C00F3BF8 + k);
      }
      else
      {
        v7[k] = *((uint8_t *)dword_C00F3BF8 + k);
      }
    }
    v8 = (char *)&(*off_C00E4230)[5381] + 29 * j;
    for ( m = 0; m < 0x1Du; ++m )
      v8[m] = *((uint8_t *)dword_C00F3C68 + m);
  }
  return sub_C017C880();
}
char sub_C017C880()
{
  int *v0; 
  int *v1; 
  int *v2; 
  int *v3; 
  char result; 
  char v5; 
  char v6; 
  int16_t i; 
  char v8; 
  int *v9; 
  char *v10; 
  int v11; 

  v10 = (char *)&(*off_C00E4230)[5847] + 2;
  v9 = dword_C00F3C88;
  for ( i = 0; i < 104; ++i )
    v10[i] = *((uint8_t *)v9 + i);
  v8 = BYTE2((*off_C00E4230)[8831]);
  BYTE2((*off_C00E4230)[8831]) = 0;
  v5 = 1;
  v6 = 0;
  LOWORD(v11) = sub_C01A04B0(0, &v5);
  v0 = (int *)off_C00E4230;
  LOBYTE(v0) = BYTE1((*off_C00E4230)[5880]);
  sub_C017EC10(v11, 0, v0, 0);
  v5 = 65;
  v6 = 0;
  LOWORD(v11) = sub_C01A04B0(20, &v5);
  v1 = (int *)off_C00E4230;
  LOBYTE(v1) = BYTE1((*off_C00E4230)[5880]);
  sub_C017EC10(v11, 20, v1, 0);
  v5 = 5;
  v6 = 0;
  LOWORD(v11) = sub_C01A04B0(41, &v5);
  v2 = (int *)off_C00E4230;
  LOBYTE(v2) = BYTE1((*off_C00E4230)[5880]);
  sub_C017EC10(v11, 41, v2, 0);
  v5 = 73;
  v6 = 0;
  LOWORD(v11) = sub_C01A04B0(80, &v5);
  v3 = (int *)off_C00E4230;
  LOBYTE(v3) = BYTE1((*off_C00E4230)[5880]);
  sub_C017EC10(v11, 80, v3, 0);
  result = v8;
  BYTE2((*off_C00E4230)[8831]) = v8;
  return result;
}
int sub_C017C9E0()
{
  int result; 
  uint16_t i; 
  uint16_t j; 
  uint16_t k; 
  uint16_t m; 
  uint16_t n; 
  char *v6; 
  int *v7; 
  char *v8; 
  char *v9; 
  char *v10; 

  v6 = (char *)&(*off_C00E4230)[5873] + 2;
  for ( i = 0; i < 0x24u; ++i )
  {
    if ( i != 8 )
      v6[i] = *((uint8_t *)dword_C00F3BC0 + i);
  }
  v7 = &(*off_C00E4230)[5497];
  for ( j = 0; j < 0xFu; ++j )
    *((uint8_t *)v7 + j) = aInitvce[j];
  v8 = (char *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]);
  for ( k = 0; k < 0x6Eu; ++k )
    v8[k] = *((uint8_t *)dword_C00F3BF8 + k);
  v9 = (char *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]);
  for ( m = 0; m < 0x1Du; ++m )
    v9[m] = *((uint8_t *)dword_C00F3C68 + m);
  v10 = (char *)&(*off_C00E4230)[5847] + 2;
  for ( n = 0; ; ++n )
  {
    result = n;
    if ( n >= 0x68u )
      break;
    v10[n] = *((uint8_t *)dword_C00F3C88 + n);
  }
  return result;
}
int sub_C017CBF0(int a1)
{
  int *v1; 
  int v2; 
  uint8_t i; 
  uint8_t j; 

  sub_C01A4060(a1);
  v1 = (int *)off_C00E4230;
  HIBYTE((*off_C00E4230)[5962]) &= 1u;
  sub_C0181330(v1);
  sub_C017FDE0(2, 5);
  for ( i = 0; i < 6u; ++i )
    sub_C0181500(2, i);
  for ( j = 0; j < 0x40u; ++j )
    sub_C0181710(1, j);
  v2 = sub_C017CCA0(32);
  sub_C01A45A0(v2);

  return 0;
}
int sub_C017CCA0(uint16_t a1)
{
  int result; 
  uint16_t ii; 
  uint16_t jj; 
  uint16_t m; 
  uint16_t n; 
  uint16_t k; 
  uint16_t j; 
  uint16_t i; 

  for ( i = 1; ; i *= 2 )
  {
    result = i;
    if ( i == 0x8000 )
      break;
    if ( (i & a1) == 0 )
      continue;
    if ( i > 4u )
    {
      if ( i > 0x10u )
      {
        if ( i > 0x40u )
        {
          if ( i == 512 || i == 1024 || i == 2048 )
          {
            for ( j = 0; (uint8_t)byte_C00E6D58[2 * j] != 255; ++j )
              *((uint8_t *)&(*off_C00E4230)[5888] + (uint8_t)byte_C00E6D58[2 * j] + 1) = byte_C00E6D59[2 * j];
          }
        }
        else if ( i == 64 )
        {
          for ( k = 0; (uint8_t)byte_C00E6D38[2 * k] != 255; ++k )
            *((uint8_t *)&(*off_C00E4230)[5888] + (uint8_t)byte_C00E6D38[2 * k] + 1) = byte_C00E6D39[2 * k];
        }
        else if ( i == 32 )
        {
          for ( m = 0; m < 0x80u; ++m )
            *((uint8_t *)&(*off_C00E4230)[5888] + m + 1) &= ~0x80u;
          for ( n = 0; (uint8_t)byte_C00E6D18[2 * n] != 255; ++n )
            *((uint8_t *)&(*off_C00E4230)[5888] + (uint8_t)byte_C00E6D18[2 * n] + 1) = byte_C00E6D19[2 * n];
        }
      }
      else if ( i == 16 || i == 8 )
      {
LABEL_6:
        for ( ii = 0; ii < 0x80u; ++ii )
          *((uint8_t *)&(*off_C00E4230)[5888] + ii + 1) = 0;
        for ( jj = 0; (uint8_t)byte_C00E6CE8[2 * jj] != 255; ++jj )
          *((uint8_t *)&(*off_C00E4230)[5888] + (uint8_t)byte_C00E6CE8[2 * jj] + 1) = byte_C00E6CE9[2 * jj];
        continue;
      }
    }
    else if ( i == 4 || i != 0 && i <= 2u )
    {
      goto LABEL_6;
    }
  }
  return result;
}
char sub_C017CFC0()
{
  char result; 
  int i; 

  for ( i = 0; i < 16; ++i )
    *((uint8_t *)&(*off_C00E4230)[5963] + i + 1) = 0;
  if ( BYTE1((*off_C00E4230)[5880]) < 0x10u )
  {
    result = *((uint8_t *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]));
    BYTE1((*off_C00E4230)[5963]) = result;
  }
  else
  {
    result = (char)off_C00E4230;
    BYTE1((*off_C00E4230)[5963]) = 0;
  }
  return result;
}
int sub_C017D060()
{
  char *v0; 
  int result; 
  char *v2; 
  char *v3; 
  uint16_t j; 
  uint16_t k; 
  uint16_t m; 
  uint16_t i; 
  uint16_t n; 

  for ( i = 0; i < 0x40u; ++i )
  {
    v3 = (char *)&(*off_C00E4230)[8] + 163 * i;
    if ( byte_C00E6910[2 * i] != 0 )
      v0 = &aVento[1550 * (uint8_t)byte_C00E6911[2 * i]];
    else
      v0 = &aMadTube[1550 * (uint8_t)byte_C00E6911[2 * i]];
    v2 = v0;
    for ( j = 0; (uint8_t)byte_C00E6AA0[2 * j] != 255; ++j )
    {
      switch ( byte_C00E6AA0[2 * j] )
      {
        case 0:
          *v3++ = *v2++;
          break;
        case 1:
          *v3++ = byte_C00E6AA1[2 * j];
          break;
        case 2:
          ++v2;
          break;
        case 3:
          *v3++ = byte_C00E6910[2 * i];
          break;
        case 4:
          *v3++ = byte_C00E6911[2 * i];
          break;
        default:
          continue;
      }
    }
    for ( k = 0; k < 0xAu; ++k )
      ++v2;
    for ( m = 0; m < 0x33u; ++m )
      *v3++ = *v2++;
  }
  for ( n = 0; ; ++n )
  {
    result = n;
    if ( n >= 0x40u )
      break;
    *((uint8_t *)&(*off_C00E4230)[11] + 163 * n + 2) += byte_C00E6990[n];
    if ( (uint8_t)byte_C00E69D0[3 * n] != 255 )
    {
      *((uint8_t *)&(*off_C00E4230)[14] + 163 * n + 3) = byte_C00E69D0[3 * n];
      *((uint8_t *)&(*off_C00E4230)[15] + 163 * n) = byte_C00E69D1[3 * n];
      *((uint8_t *)&(*off_C00E4230)[15] + 163 * n + 1) = byte_C00E69D2[3 * n];
    }
  }
  return result;
}
int sub_C017D380()
{
  int result; 
  char *v1; 
  char *v2; 
  char *v3; 
  uint16_t j; 
  uint16_t i; 

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 6u )
      break;
    v3 = (char *)&(*off_C00E4230)[2616] + 1550 * i;
    if ( byte_C00E6A90[2 * i] != 0 )
      v1 = &aVento[1550 * (uint8_t)byte_C00E6A91[2 * i]];
    else
      v1 = &aMadTube[1550 * (uint8_t)byte_C00E6A91[2 * i]];
    v2 = v1;
    for ( j = 0; j < 0x60Eu; ++j )
      *v3++ = *v2++;
  }
  return result;
}
char sub_C017D480(int a1, int a2, char a3)
{
  char result; 
  int16_t v4; 
  int16_t v5; 
  int16_t v6; 

  if ( BYTE2((*off_C00E4230)[8831]) == 1 )
  {
    *((uint8_t *)&(*off_C00E4230)[5873] + (int16_t)a2 + 2) = a1 & 0x7F;
    return a1 & 0x7F;
  }
  else
  {
    result = (char)off_C00E4230;
    if ( BYTE2((*off_C00E4230)[8831]) == 0 )
    {
      v6 = sub_C01A0100(a2);
      if ( a3 == 1 )
      {
        v4 = a1 + v6;
      }
      else if ( a3 == 0 )
      {
        v4 = a1;
      }
      if ( (int16_t)a2 == 27 )
        v4 = sub_C017D590(v4, a1);
      v5 = sub_C01A0050(v4, a2);
      if ( (int16_t)a2 != 28 )
        sub_C01A0150(a2, v5);
      sub_C017D640(a2, v5, v6);
      return sub_C017D830(a2);
    }
  }
  return result;
}
int16_t sub_C017D590(int16_t a1, int16_t a2)
{
  if ( a2 >= 0 )
  {
    if ( a1 > 15 )
      return 127;
  }
  else if ( a1 < 127 && a1 > 15 )
  {
    return 15;
  }
  return a1;
}
int16_t sub_C017D5F0()
{
  int v0; 

  if ( BYTE2((*off_C00E4230)[5880]) != 0 )
    sub_C017EF40();
  v0 = sub_C01A0100(16);
  sub_C017D760(v0);
  return sub_C017D590(BYTE1((*off_C00E4230)[5880]), 1);
}
int sub_C017D640(int16_t a1, int a2, int16_t a3)
{
  int result; 

  result = a1 - 10;
  switch ( a1 )
  {
    case 10:
      result = (int)off_C00E4230;
      if ( BYTE2((*off_C00E4230)[5880]) != 0 )
      {
        result = a3;
        if ( a3 != (int16_t)a2 )
          result = sub_C017EF40();
      }
      break;
    case 11:
      result = (int)off_C00E4230;
      if ( BYTE2((*off_C00E4230)[8831]) == 0 )
        result = sub_C017CCA0(0x800u);
      break;
    case 12:
    case 13:
    case 14:
    case 15:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
      return result;
    case 16:
      result = sub_C017D760(a2);
      break;
    case 27:
      if ( BYTE2((*off_C00E4230)[5880]) == 0 && (int16_t)a2 == 127 && a3 != (int16_t)a2 )
        sub_C017EF40();
      result = sub_C0188430();
      break;
    default:
      result = a1;
      break;
  }
  return result;
}
int *sub_C017D760(char a1)
{
  int *result; 

  HIBYTE((*off_C00E4230)[8830]) = a1;
  result = (int *)off_C00E4230;
  if ( BYTE2((*off_C00E4230)[8831]) == 0 )
    return (int *)sub_C017CCA0(0x200u);
  return result;
}
int sub_C017D7A0(int16_t a1)
{
  int v1; 
  int v3; 

  if ( a1 >= 28 )
  {
    if ( a1 > 228 )
      a1 = 228;
  }
  else
  {
    a1 = 28;
  }
  LOWORD(v3) = 2 * (5 * a1 - 640);
  sub_C017D480(v3, 0, 0);
  v1 = 3 * (uint8_t)((uint8_t*)&byte_C00F31C0)[0];
  LOWORD(v1) = (uint8_t)byte_C00F2FBC[6 * (uint8_t)((uint8_t*)&byte_C00F31C0)[0]];
  return sub_C019F880(v1, (uint16_t)v3, (char *)&(*off_C00E4230)[5967] + 1);
}
int *sub_C017D830(int16_t a1)
{
  int *result; 

  result = (int *)a1;
  if ( a1 == 4 )
  {
    result = (int *)off_C00E4230;
    LOWORD((*off_C00E4230)[5960]) |= 1u;
  }
  else if ( a1 == 27 )
  {
    result = (int *)off_C00E4230;
    LOWORD((*off_C00E4230)[5960]) |= 2u;
  }
  return result;
}
char sub_C017D8C0(int16_t a1, int a2, char a3)
{
  char result; 
  int16_t v4; 
  int16_t v5; 
  int16_t v6; 

  v4 = 0;
  if ( BYTE2((*off_C00E4230)[8831]) == 1 )
  {
    result = a2;
    if ( (int16_t)a2 != 11 )
    {
      result = a2;
      if ( (int16_t)a2 != 12 )
      {
        result = a1 & 0x7F;
        *((uint8_t *)&(*off_C00E4230)[5497] + (int16_t)a2) = a1 & 0x7F;
      }
    }
  }
  else
  {
    result = (char)off_C00E4230;
    if ( BYTE2((*off_C00E4230)[8831]) == 0 )
    {
      v6 = sub_C019FC20(a2);
      if ( a3 == 1 )
      {
        v4 = a1 + v6;
      }
      else if ( a3 == 0 )
      {
        v4 = a1;
      }
      v5 = sub_C019FB70(v4, a2);
      sub_C019FC70(a2, v5);
      sub_C017D9F0(a2, v5, v6);
      return sub_C01A42C0(a2, v5, 0);
    }
  }
  return result;
}
int sub_C017D9D0()
{
  int v0; 

  v0 = sub_C019FC20(10);
  return sub_C017DA80(v0);
}
int sub_C017D9F0(int16_t a1, int a2, int16_t a3)
{
  int result; 

  result = a1;
  if ( a1 == 10 )
  {
    result = a3;
    if ( a3 != (int16_t)a2 )
      return sub_C017DA80(a2);
  }
  else if ( a1 >= 11 && a1 <= 12 )
  {
    result = a3;
    if ( a3 != (int16_t)a2 )
      return sub_C0182450();
  }
  return result;
}
int *sub_C017DA80(char a1)
{
  int *result; 

  BYTE2((*off_C00E4230)[8830]) = a1;
  result = (int *)off_C00E4230;
  if ( BYTE2((*off_C00E4230)[8831]) == 0 )
    return (int *)sub_C0182450();
  return result;
}
char sub_C017DAC0(int16_t a1, int a2, int a3, char a4)
{
  char result; 
  int v5; 
  int v6; 
  int16_t v7; 
  int16_t v8; 
  int16_t v9; 

  if ( BYTE2((*off_C00E4230)[8831]) == 1 )
  {
    *((uint8_t *)&(*off_C00E4230)[5500] + 1387 * (uint8_t)a3 + (int16_t)a2 + 3) = a1 & 0x7F;
    return a1 & 0x7F;
  }
  else
  {
    result = (char)off_C00E4230;
    if ( BYTE2((*off_C00E4230)[8831]) == 0 )
    {
      v9 = sub_C0190C10(a2, a3);
      if ( a4 == 1 )
      {
        v7 = a1 + v9;
      }
      else if ( a4 == 0 )
      {
        v7 = a1;
      }
      HIWORD(v5) = HIWORD(off_C00E4230);
      LOWORD(v5) = BYTE1((*off_C00E4230)[8832]);
      v6 = v5;
      LOWORD(v5) = (uint8_t)a3;
      v8 = sub_C018EA90(v7, a2, v5, v6);
      sub_C0190CA0(a2, v8, a3);
      if ( v8 != v9 )
        sub_C017DC10(a2, v8, 0);
      sub_C017DC80(a2);
      return sub_C01A4210(a2, v8, a3);
    }
  }
  return result;
}
int sub_C017DC00()
{
  return sub_C017DC50();
}
int sub_C017DC10(int16_t a1, ...)
{
  int result; 

  result = a1;
  if ( a1 == 10 )
    return sub_C017DC50();
  return result;
}
int *sub_C017DC50()
{
  int *result; 

  result = (int *)off_C00E4230;
  if ( BYTE2((*off_C00E4230)[8831]) == 0 )
    return (int *)sub_C017CCA0(0x400u);
  return result;
}
int *sub_C017DC80(int16_t a1)
{
  int *result; 

  result = (int *)a1;
  if ( a1 == 10 )
  {
    result = (int *)off_C00E4230;
    LOWORD((*off_C00E4230)[5960]) |= 4u;
  }
  return result;
}
char sub_C017DCE0(int16_t a1, int a2, int a3, char a4)
{
  char result; 
  int16_t v5; 
  int16_t v6; 
  int16_t v7; 

  result = a3;
  if ( (uint8_t)a3 < 0x10u )
  {
    if ( BYTE2((*off_C00E4230)[8831]) == 1 )
    {
      *((uint8_t *)&(*off_C00E4230)[4941] + 110 * (uint8_t)a3 + (int16_t)a2) = a1 & 0x7F;
      return a1 & 0x7F;
    }
    else
    {
      result = (char)off_C00E4230;
      if ( BYTE2((*off_C00E4230)[8831]) == 0 )
      {
        v7 = sub_C019FDA0(a2, a3);
        if ( a4 == 1 )
        {
          v5 = a1 + v7;
        }
        else if ( a4 == 0 )
        {
          v5 = a1;
        }
        if ( (int16_t)a2 == 4 )
          v5 = sub_C017D590(v5, a1);
        v6 = sub_C019FCF0(v5, a2);
        sub_C019FE00(a2, v6, a3);
        result = a2;
        if ( (int16_t)a2 == 3 )
        {
          *((uint8_t *)&(*off_C00E4230)[4968] + 110 * (uint8_t)a3) = *((uint8_t *)&(*off_C00E4230)[4941]
                                                                           + 110 * (uint8_t)a3
                                                                           + 1);
          result = *((uint8_t *)&(*off_C00E4230)[4941] + 110 * (uint8_t)a3 + 2);
          *((uint8_t *)&(*off_C00E4230)[4968] + 110 * (uint8_t)a3 + 1) = result;
        }
      }
    }
  }
  return result;
}
char sub_C017DE80(int16_t a1, int a2, int a3, char a4)
{
  char result; 
  int16_t v5; 
  int16_t v6; 
  int16_t v7; 

  result = a3;
  if ( (uint8_t)a3 < 0x10u )
  {
    if ( BYTE1((*off_C00E4230)[5880]) == (uint8_t)a3 )
    {
      if ( BYTE2((*off_C00E4230)[8831]) == 1 )
      {
        *((uint8_t *)&(*off_C00E4230)[4941] + 110 * (uint8_t)a3 + (int16_t)a2) = a1 & 0x7F;
        return a1 & 0x7F;
      }
      else
      {
        result = (char)off_C00E4230;
        if ( BYTE2((*off_C00E4230)[8831]) == 0 )
        {
          v7 = sub_C019FDA0(a2, a3);
          if ( a4 == 1 )
          {
            v5 = a1 + v7;
          }
          else if ( a4 == 0 )
          {
            v5 = a1;
          }
          if ( (int16_t)a2 == 4 )
            v5 = sub_C017D590(v5, a1);
          v6 = sub_C019FCF0(v5, a2);
          sub_C019FE00(a2, v6, a3);
          sub_C017E100(a2, v6, v7, a3);
          sub_C017E4B0(a2);
          return sub_C01A4340(a2, v6, 0);
        }
      }
    }
    else
    {
      return sub_C017DCE0(a1, a2, a3, a4);
    }
  }
  return result;
}
int *sub_C017E000()
{
  int *v0; 
  int v1; 
  int *result; 

  v0 = (int *)off_C00E4230;
  LOBYTE(v0) = BYTE1((*off_C00E4230)[5880]);
  v1 = sub_C019FDA0(5, v0);
  sub_C017E470(v1);
  sub_C017D590(*((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880])), 1);
  result = (int *)off_C00E4230;
  if ( BYTE2((*off_C00E4230)[5880]) == 0 )
    return (int *)sub_C017EF40();
  return result;
}
int *sub_C017E080()
{
  int *v0; 
  int v1; 
  int *result; 

  v0 = (int *)off_C00E4230;
  LOBYTE(v0) = BYTE1((*off_C00E4230)[5880]);
  v1 = sub_C019FDA0(5, v0);
  sub_C017E470(v1);
  sub_C017D590(*((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880])), 1);
  result = (int *)off_C00E4230;
  if ( BYTE2((*off_C00E4230)[5880]) == 0 )
    return (int *)sub_C017EF70();
  return result;
}
int sub_C017E100(int a1, int a2, int16_t a3, ...)
{
  int result; 
  int *v4; 

  result = (int16_t)a1 - 3;
  switch ( (int16_t)a1 )
  {
    case 3:
      result = sub_C0187D60();
      break;
    case 4:
    case 7:
      result = a3;
      if ( a3 != (int16_t)a2 )
        result = sub_C017EF40();
      break;
    case 5:
      result = a3;
      if ( a3 != (int16_t)a2 )
        result = sub_C017E470(a2);
      break;
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 17:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 83:
    case 84:
    case 85:
    case 86:
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
    case 92:
    case 93:
    case 94:
    case 95:
    case 96:
    case 97:
    case 98:
    case 99:
    case 100:
    case 101:
      return result;
    case 14:
    case 18:
    case 19:
    case 20:
      result = sub_C01A4010();
      break;
    case 15:
    case 16:
    case 102:
    case 103:
      result = sub_C017E2A0(a1, a2);
      break;
    case 35:
      v4 = (int *)off_C00E4230;
      LOBYTE(v4) = BYTE1((*off_C00E4230)[5880]);
      result = sub_C019FE00(104, -(int16_t)a2, v4);
      break;
    default:
      result = (int16_t)a1;
      break;
  }
  return result;
}
int sub_C017E2A0(int16_t a1, int a2)
{
  int *v2; 
  int result; 
  int *v4; 
  int *v5; 
  int *v6; 
  int *v7; 
  int *v8; 
  int *v9; 
  int *v10; 

  result = a1 - 15;
  switch ( a1 )
  {
    case 15:
      v2 = (int *)off_C00E4230;
      LOBYTE(v2) = BYTE1((*off_C00E4230)[5880]);
      result = (int16_t)sub_C019FDA0(16, v2);
      if ( (int16_t)result < (int16_t)a2 )
      {
        v4 = (int *)off_C00E4230;
        LOBYTE(v4) = BYTE1((*off_C00E4230)[5880]);
        result = sub_C019FE00(16, a2, v4);
      }
      break;
    case 16:
      v5 = (int *)off_C00E4230;
      LOBYTE(v5) = BYTE1((*off_C00E4230)[5880]);
      result = (int16_t)sub_C019FDA0(15, v5);
      if ( (int16_t)result > (int16_t)a2 )
      {
        v6 = (int *)off_C00E4230;
        LOBYTE(v6) = BYTE1((*off_C00E4230)[5880]);
        result = sub_C019FE00(15, a2, v6);
      }
      break;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 83:
    case 84:
    case 85:
    case 86:
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
    case 92:
    case 93:
    case 94:
    case 95:
    case 96:
    case 97:
    case 98:
    case 99:
    case 100:
    case 101:
      return result;
    case 102:
      v7 = (int *)off_C00E4230;
      LOBYTE(v7) = BYTE1((*off_C00E4230)[5880]);
      result = (int16_t)sub_C019FDA0(103, v7);
      if ( (int16_t)result < (int16_t)a2 )
      {
        v8 = (int *)off_C00E4230;
        LOBYTE(v8) = BYTE1((*off_C00E4230)[5880]);
        result = sub_C019FE00(103, a2, v8);
      }
      break;
    case 103:
      v9 = (int *)off_C00E4230;
      LOBYTE(v9) = BYTE1((*off_C00E4230)[5880]);
      result = (int16_t)sub_C019FDA0(102, v9);
      if ( (int16_t)result > (int16_t)a2 )
      {
        v10 = (int *)off_C00E4230;
        LOBYTE(v10) = BYTE1((*off_C00E4230)[5880]);
        result = sub_C019FE00(102, a2, v10);
      }
      break;
    default:
      result = a1;
      break;
  }
  return result;
}
int *sub_C017E470(char a1)
{
  int *result; 

  HIBYTE((*off_C00E4230)[8829]) = a1;
  result = (int *)off_C00E4230;
  if ( BYTE2((*off_C00E4230)[8831]) == 0 )
    return (int *)sub_C0185E50();
  return result;
}
int sub_C017E4B0(int16_t a1)
{
  int result; 

  result = a1 - 11;
  switch ( a1 )
  {
    case 11:
      result = (int)off_C00E4230;
      LOWORD((*off_C00E4230)[5960]) |= 0x20u;
      break;
    case 12:
    case 13:
    case 15:
    case 16:
      return result;
    case 14:
      result = (int)off_C00E4230;
      LOWORD((*off_C00E4230)[5960]) |= 0x40u;
      break;
    case 17:
      result = (int)off_C00E4230;
      LOWORD((*off_C00E4230)[5960]) |= 0x10u;
      break;
    case 18:
      result = (int)off_C00E4230;
      LOWORD((*off_C00E4230)[5960]) |= 0x80u;
      break;
    case 19:
      result = (int)off_C00E4230;
      LOWORD((*off_C00E4230)[5960]) |= 0x100u;
      break;
    case 20:
      result = (int)off_C00E4230;
      LOWORD((*off_C00E4230)[5960]) |= 0x200u;
      break;
    default:
      result = a1;
      break;
  }
  return result;
}
uint8_t sub_C017E5F0(int16_t a1, int a2, int a3, char a4)
{
  uint8_t result; 
  int16_t v5; 
  int16_t v6; 
  uint8_t i; 
  uint8_t j; 
  int16_t v9; 

  result = a3;
  if ( (uint8_t)a3 < 0x10u )
  {
    if ( BYTE2((*off_C00E4230)[8831]) == 1 )
    {
      if ( (int16_t)a2 >= 23 )
      {
        for ( i = 0; ; ++i )
        {
          result = i;
          if ( i >= 0x10u )
            break;
          *((uint8_t *)&(*off_C00E4230)[5381] + 29 * i + (int16_t)a2) = a1 & 0x7F;
        }
      }
      else
      {
        *((uint8_t *)&(*off_C00E4230)[5381] + 29 * (uint8_t)a3 + (int16_t)a2) = a1 & 0x7F;
        return a1 & 0x7F;
      }
    }
    else
    {
      result = (uint8_t)off_C00E4230;
      if ( BYTE2((*off_C00E4230)[8831]) == 0 )
      {
        v9 = sub_C019FF50(a2, a3);
        if ( a4 == 1 )
        {
          v5 = a1 + v9;
        }
        else if ( a4 == 0 )
        {
          v5 = a1;
        }
        if ( (int16_t)a2 == 2 )
          v5 = sub_C017D590(v5, a1);
        v6 = sub_C019FEA0(v5, a2);
        if ( (int16_t)a2 == 27 )
        {
          sub_C017E9D0(a2, v6, a3);
        }
        else if ( (int16_t)a2 == 28 )
        {
          v6 = sub_C017E9D0(a2, v6, a3);
        }
        if ( (int16_t)a2 >= 23 )
        {
          for ( j = 0; ; ++j )
          {
            result = j;
            if ( j >= 0x10u )
              break;
            sub_C019FFB0(a2, v6, j);
          }
        }
        else
        {
          return sub_C019FFB0(a2, v6, a3);
        }
      }
    }
  }
  return result;
}
uint8_t sub_C017E800(int a1, int a2, int a3, char a4)
{
  uint8_t result; 
  int16_t v5; 
  int16_t v6; 
  int16_t v7; 

  result = a3;
  if ( (uint8_t)a3 < 0x10u )
  {
    if ( BYTE1((*off_C00E4230)[5880]) == (uint8_t)a3 )
    {
      if ( BYTE2((*off_C00E4230)[8831]) == 1 )
      {
        *((uint8_t *)&(*off_C00E4230)[5381] + 29 * (uint8_t)a3 + (int16_t)a2) = a1 & 0x7F;
        return a1 & 0x7F;
      }
      else
      {
        result = (uint8_t)off_C00E4230;
        if ( BYTE2((*off_C00E4230)[8831]) == 0 )
        {
          v7 = sub_C019FF50(a2, a3);
          if ( a4 == 1 )
          {
            v5 = a1 + v7;
          }
          else if ( a4 == 0 )
          {
            v5 = a1;
          }
          if ( (int16_t)a2 == 2 )
            v5 = sub_C017D590(v5, a1);
          v6 = sub_C019FEA0(v5, a2);
          if ( (int16_t)a2 == 27 )
          {
            sub_C017E9D0(a2, v6, a3);
          }
          else if ( (int16_t)a2 == 28 )
          {
            v6 = sub_C017E9D0(a2, v6, a3);
          }
          sub_C019FFB0(a2, v6, a3);
          sub_C017EAD0(a2, a1, a3);
          return sub_C01A43C0(a2, v6, a3);
        }
      }
    }
    else
    {
      return sub_C017E5F0(a1, a2, a3, a4);
    }
  }
  return result;
}
int16_t sub_C017E9D0(int16_t a1, uint8_t a2, uint8_t a3)
{
  if ( a1 == 27 )
  {
    if ( a2 == 2 && *((uint8_t *)&(*off_C00E4230)[5388] + 29 * a3) > 5u )
      *((uint8_t *)&(*off_C00E4230)[5388] + 29 * a3) = 5;
  }
  else if ( a1 == 28 && *((uint8_t *)&(*off_C00E4230)[5387] + 29 * a3 + 3) == 2 && a2 > 5u )
  {
    return 5;
  }
  return a2;
}
int16_t sub_C017EA90()
{
  return sub_C017D590(*((uint8_t *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]) + 2), 1);
}
int sub_C017EAD0(int16_t a1, ...)
{
  int result; 

  result = (int)off_C00E4230;
  if ( BYTE2((*off_C00E4230)[5880]) != 0 )
  {
    result = a1;
    if ( a1 >= 27 && a1 <= 28 )
      return sub_C01876D0();
  }
  return result;
}
char sub_C017EB30(int16_t a1, int a2, char a3)
{
  char result; 
  int16_t v4; 
  int16_t v5; 
  int16_t v6; 

  if ( BYTE2((*off_C00E4230)[8831]) == 1 )
  {
    *((uint8_t *)&(*off_C00E4230)[5882] + (int16_t)a2 + 2) = a1 & 0x7F;
    return a1 & 0x7F;
  }
  else
  {
    result = (char)off_C00E4230;
    if ( BYTE2((*off_C00E4230)[8831]) == 0 )
    {
      v6 = sub_C01A0270(a2);
      if ( a3 == 1 )
      {
        v4 = a1 + v6;
      }
      else if ( a3 == 0 )
      {
        v4 = a1;
      }
      v5 = sub_C01A01D0(v4, a2);
      sub_C01A02C0(a2, v5);
      return sub_C01A4440(a2, v5, 0);
    }
  }
  return result;
}
char sub_C017EC10(int16_t a1, int a2, int a3, char a4)
{
  char result; 
  int16_t v5; 
  int16_t v6; 
  int16_t v7; 

  if ( BYTE2((*off_C00E4230)[8831]) == 1 )
  {
    *((uint8_t *)&(*off_C00E4230)[5847] + (int16_t)a2 + 2) = a1 & 0x7F;
    return a1 & 0x7F;
  }
  else
  {
    result = (char)off_C00E4230;
    if ( BYTE2((*off_C00E4230)[8831]) == 0 )
    {
      v7 = sub_C01A0410((int16_t)a2);
      if ( a4 == 1 )
      {
        v5 = a1 + v7;
      }
      else if ( a4 == 0 )
      {
        v5 = a1;
      }
      if ( (int16_t)a2 == 68 || (int16_t)a2 == 92 )
        v5 = sub_C017D590(v5, a1);
      v6 = sub_C01A0340(v5, a2);
      sub_C01A0460(a2, v6);
      return sub_C01A4020(a2);
    }
  }
  return result;
}
char sub_C017ED10(char a1, int16_t a2, uint8_t a3, ...)
{
  if ( BYTE2((*off_C00E4230)[8831]) != 1 )
    return (char)off_C00E4230;
  *((uint8_t *)&(*off_C00E4230)[8] + 163 * a3 + a2) = a1 & 0x7F;
  return a1 & 0x7F;
}
char sub_C017ED80(char a1, int16_t a2, uint8_t a3, ...)
{
  if ( BYTE2((*off_C00E4230)[8831]) != 1 )
    return (char)off_C00E4230;
  *((uint8_t *)&(*off_C00E4230)[2616] + 1550 * a3 + a2) = a1 & 0x7F;
  return a1 & 0x7F;
}
int sub_C017EDF0(uint8_t *a1, uint8_t a2, uint8_t a3)
{
  unsigned int v3; 
  uint8_t i; 

  for ( i = 0; i < (unsigned int)a2; ++i )
  {
    if ( a3 + (unsigned int)i < 0x20 )
    {
      v3 = *(uint8_t *)(i + a1);
      if ( v3 <= 0x20 )
        LOBYTE(v3) = 32;
      *((uint8_t *)&(*off_C00E4230)[5928] + a3 + i + 2) = v3;
    }
  }
  return sub_C01A4050(81, 1);
}
int sub_C017EE80()
{
  int result; 
  uint8_t i; 

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 0x20u )
      break;
    *((uint8_t *)&(*off_C00E4230)[5928] + i + 2) = 32;
  }
  return result;
}
int sub_C017EEC0(uint8_t *a1, uint8_t a2, uint8_t a3)
{
  uint8_t i; 

  for ( i = 0; i < (unsigned int)a2; ++i )
  {
    if ( a3 + (unsigned int)i < 0x30 )
      *((uint8_t *)&(*off_C00E4230)[5936] + a3 + i + 2) = *(uint8_t *)(i + a1);
  }
  return sub_C01A4050(82, 1);
}
int *sub_C017EF40()
{
  int *result; 

  sub_C017B0E0();
  result = (int *)off_C00E4230;
  if ( BYTE2((*off_C00E4230)[8831]) == 0 )
    return (int *)sub_C0182450();
  return result;
}
int *sub_C017EF70()
{
  int *result; 

  result = (int *)off_C00E4230;
  if ( BYTE2((*off_C00E4230)[8831]) == 0 )
    return (int *)sub_C0182450();
  return result;
}
int *sub_C017EFA0()
{
  int *result; 
  int v1; 

  result = (int *)off_C00E4230;
  if ( ((*off_C00E4230)[9105] & 1) == 0 )
  {
    v1 = sub_C017EFF0();
    return (int *)sub_C017FAA0(v1);
  }
  return result;
}
int sub_C017EFD0()
{
  int v0; 

  v0 = sub_C017EFF0();
  return sub_C017FAA0(v0);
}
int sub_C017EFF0()
{
  int result; 
  int16_t v1; 
  int16_t v2; 
  char v3; 
  int16_t v4; 
  uint16_t v5[4]; 
  int v6; 
  int16_t v7; 
  int16_t v8; 
  int16_t v9; 
  int16_t i; 
  int v11; 
  int v12; 
  int v13; 
  int16_t v14; 
  int16_t v15; 
  int v16; 
  int v17; 
  int v18; 
  int16_t v19; 
  int16_t v20; 
  uint16_t v21[4]; 
  int16_t v22; 
  char *v23; 

  v22 = 0;
  v7 = 0x7FFF;
  result = (int)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) == 0 )
  {
    v23 = (char *)&(*off_C00E4230)[5698] + 1;
    v5[0] = (BYTE2((*off_C00E4230)[5698]) & 0x7F) + ((BYTE1((*off_C00E4230)[5698]) & 7) << 7);
    v23 = (char *)&(*off_C00E4230)[5698] + 3;
    v5[1] = ((*off_C00E4230)[5699] & 0x7F) + ((HIBYTE((*off_C00E4230)[5698]) & 7) << 7);
    v23 = (char *)&(*off_C00E4230)[5699] + 1;
    v5[2] = (BYTE2((*off_C00E4230)[5699]) & 0x7F) + ((BYTE1((*off_C00E4230)[5699]) & 7) << 7);
    v23 = (char *)&(*off_C00E4230)[5699] + 3;
    v5[3] = ((*off_C00E4230)[5700] & 0x7F) + ((HIBYTE((*off_C00E4230)[5699]) & 7) << 7);
    v16 = 160 * (127 - BYTE1((*off_C00E4230)[5700])) - 42636;
    i = 0;
    v6 = 0;
    while ( i < 4 )
    {
      LOWORD(v12) = v5[i] + 1;
      v1 = sub_C017FD10(v12);
      v21[i] = v1;
      v6 += (int16_t)v21[i];
      v13 = v16 + (int16_t)v21[i];
      if ( v13 <= 0 )
      {
        if ( (uint16_t)(-v13 >> 1) != 0 )
          v11 = word_C00E93B0[(-v13 >> 1) & 0x3FF] >> ((int16_t)(-v13 >> 1) >> 10);
        else
          v11 = 0x7FFF;
        if ( (uint16_t)v11 != 0 )
          *((uint16_t *)&(*off_C00E4230)[9999] + i) = word_C00E93B0[v11 & 0x3FF] >> ((int16_t)v11 >> 10);
        else
          *((uint16_t *)&(*off_C00E4230)[9999] + i) = 0x7FFF;
      }
      else
      {
        *((uint16_t *)&(*off_C00E4230)[9999] + i) = 0x7FFF;
      }
      v9 = 0;
      if ( (int16_t)v12 <= 0 )
      {
        *((uint16_t *)&(*off_C00E4230)[9997] + i) = 1;
        v2 = 2 * v12 - 1;
      }
      else
      {
        *((uint16_t *)&(*off_C00E4230)[9997] + i) = v12 - v9;
        v2 = v12 + v9;
      }
      *((uint16_t *)&(*off_C00E4230)[9995] + i) = v2;
      if ( i == 1 || i == 3 )
      {
        v20 = *((uint16_t *)&(*off_C00E4230)[9997] + i);
        *((uint16_t *)&(*off_C00E4230)[9997] + i) = *((uint16_t *)&(*off_C00E4230)[9995] + i);
        *((uint16_t *)&(*off_C00E4230)[9995] + i) = v20;
      }
      ++i;
    }
    v8 = v6 >> 2;
    v13 = v16 + v8;
    if ( v13 <= 0 )
    {
      if ( (uint16_t)(-v13 >> 1) != 0 )
        v11 = word_C00E93B0[(-v13 >> 1) & 0x3FF] >> ((int16_t)(-v13 >> 1) >> 10);
      else
        v11 = 0x7FFF;
      if ( (uint16_t)v11 != 0 )
        LOWORD((*off_C00E4230)[10007]) = word_C00E93B0[v11 & 0x3FF] >> ((int16_t)v11 >> 10);
      else
        LOWORD((*off_C00E4230)[10007]) = 0x7FFF;
    }
    else
    {
      LOWORD((*off_C00E4230)[10007]) = 0;
    }
    HIWORD((*off_C00E4230)[10007]) = (127 - BYTE2((*off_C00E4230)[5700])) << 6;
    if ( HIWORD((*off_C00E4230)[10007]) != 0 )
      HIWORD((*off_C00E4230)[10007]) = word_C00E93B0[HIWORD((*off_C00E4230)[10007]) & 0x3FF] >> (SHIWORD((*off_C00E4230)[10007]) >> 10);
    else
      HIWORD((*off_C00E4230)[10007]) = 0x7FFF;
    for ( i = 0; i < 4; ++i )
    {
      v15 = ((127 - BYTE2((*off_C00E4230)[5700])) << 6) + ((unsigned int)(19660 * ((int16_t)v21[i] - v8)) >> 16);
      if ( v15 <= 8128 )
      {
        if ( v15 < 0 )
          v15 = 0;
      }
      else
      {
        v15 = 0x2000;
      }
      if ( v15 != 0 )
        *((uint16_t *)&(*off_C00E4230)[10003] + i) = word_C00E93B0[v15 & 0x3FF] >> (v15 >> 10);
      else
        *((uint16_t *)&(*off_C00E4230)[10003] + i) = 0x7FFF;
    }
    for ( i = 0; i < 4; ++i )
    {
      *((uint16_t *)&(*off_C00E4230)[10001] + i) = (*((int16_t *)&(*off_C00E4230)[9999] + i)
                                               * *((int16_t *)&(*off_C00E4230)[10003] + i)) >> 15;
      *((uint16_t *)&(*off_C00E4230)[10003] + i) = 0x7FFF - *((uint16_t *)&(*off_C00E4230)[10003] + i);
    }
    v23 = (char *)&(*off_C00E4230)[5700] + 3;
    v3 = (HIBYTE((*off_C00E4230)[5700]) & 0x3F) - (HIBYTE((*off_C00E4230)[5700]) & 0x40);
    v14 = v3;
    if ( v3 >= 0 )
    {
      i = 0;
      v18 = 0;
      while ( i < 4 )
      {
        v20 = (v14 * (v22 - (int16_t)v21[i])) >> 7;
        if ( v20 != 0 )
          *((uint16_t *)&(*off_C00E4230)[10005] + i) = word_C00E93B0[v20 & 0x3FF] >> (v20 >> 10);
        else
          *((uint16_t *)&(*off_C00E4230)[10005] + i) = 0x7FFF;
        v18 += *((int16_t *)&(*off_C00E4230)[10005] + i++);
      }
    }
    else
    {
      i = 0;
      v18 = 0;
      while ( i < 4 )
      {
        v20 = -(v14 * ((int16_t)v21[i] - v7)) >> 7;
        if ( v20 != 0 )
          *((uint16_t *)&(*off_C00E4230)[10005] + i) = word_C00E93B0[v20 & 0x3FF] >> (v20 >> 10);
        else
          *((uint16_t *)&(*off_C00E4230)[10005] + i) = 0x7FFF;
        v18 += *((int16_t *)&(*off_C00E4230)[10005] + i++);
      }
    }
    v4 = sub_C017FD10(v18 << 13 >> 15);
    v18 = 30720 - (v4 + 4096);
    if ( (uint16_t)((v4 - 26624) >> 1) != 0 )
      v18 = word_C00E93B0[(-v18 >> 1) & 0x3FF] >> ((int16_t)(-v18 >> 1) >> 10);
    else
      v18 = 0x7FFF;
    i = 0;
    v17 = 0;
    while ( i < 4 )
    {
      *((uint16_t *)&(*off_C00E4230)[10005] + i) = (v18 * *((int16_t *)&(*off_C00E4230)[10005] + i)) >> 15;
      v17 += *((int16_t *)&(*off_C00E4230)[10005] + i++);
    }
    if ( v17 != 0 )
      v19 = 0x8000 - v17;
    else
      v19 = 0x7FFF;
    if ( v19 <= 0 )
    {
      for ( i = 0; ; ++i )
      {
        result = -v19;
        if ( result <= i )
          break;
        --*((uint16_t *)&(*off_C00E4230)[10005] + i % 4);
      }
    }
    else
    {
      for ( i = 0; ; ++i )
      {
        result = v19;
        if ( v19 <= i )
          break;
        ++*((uint16_t *)&(*off_C00E4230)[10005] + i % 4);
      }
    }
  }
  return result;
}
int sub_C017F8C0()
{
  return 0;
}
int *sub_C017F8F0()
{
  int *result; 
  int v1; 
  int v2; 

  result = (int *)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) == 0 )
  {
    sub_C017F970();
    HIWORD(v1) = HIWORD(off_C00E4230);
    LOWORD(v1) = (*off_C00E4230)[10008];
    sub_C019A590(LOBYTE((*off_C00E4230)[9250]), v1, 0x400000);
    HIWORD(v2) = HIWORD(off_C00E4230);
    LOWORD(v2) = HIWORD((*off_C00E4230)[10008]);
    return (int *)sub_C019A590(BYTE1((*off_C00E4230)[9250]), v2, 0x400000);
  }
  return result;
}
int sub_C017F970()
{
  int result; 
  char v1; 

  result = (int)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) == 0 )
  {
    v1 = ((*off_C00E4230)[5701] & 0x3F) - ((*off_C00E4230)[5701] & 0x40);
    if ( v1 >= 0 )
    {
      LOWORD((*off_C00E4230)[10008]) = 0x7FFF;
      HIWORD((*off_C00E4230)[10008]) = (0x7FFF * (16 - v1)) >> 4;
    }
    else
    {
      HIWORD((*off_C00E4230)[10008]) = 0x7FFF;
      LOWORD((*off_C00E4230)[10008]) = (v1 + 16) << 11;
    }
    LOWORD((*off_C00E4230)[10008]) = (SLOWORD((*off_C00E4230)[10008]) * word_C00E9CB0[LOBYTE((*off_C00E4230)[5698])]) >> 15;
    result = (SHIWORD((*off_C00E4230)[10008]) * word_C00E9CB0[LOBYTE((*off_C00E4230)[5698])]) >> 15;
    HIWORD((*off_C00E4230)[10008]) = result;
  }
  return result;
}
int *sub_C017FAA0()
{
  int *result; 
  int *v1; 
  int *v2; 

  result = (int *)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) == 0 )
  {
    v1 = (int *)off_C00E4230;
    LOBYTE(v1) = (*off_C00E4230)[9242];
    sub_C019A6C0(v1, &(*off_C00E4230)[9995]);
    v2 = (int *)off_C00E4230;
    LOBYTE(v2) = (*off_C00E4230)[9246];
    sub_C019A6C0(v2, &(*off_C00E4230)[9997]);
    sub_C019A350(4194368, SLOWORD((*off_C00E4230)[10003]));
    sub_C019A350(4194370, SLOWORD((*off_C00E4230)[10001]));
    sub_C019A350(4194374, SHIWORD((*off_C00E4230)[10003]));
    sub_C019A350(4194376, SHIWORD((*off_C00E4230)[10001]));
    sub_C019A350(4194380, SLOWORD((*off_C00E4230)[10004]));
    sub_C019A350(4194382, SLOWORD((*off_C00E4230)[10002]));
    sub_C019A350(4194386, SHIWORD((*off_C00E4230)[10004]));
    sub_C019A350(4194388, SHIWORD((*off_C00E4230)[10002]));
    sub_C019A350(4194310, BYTE2((*off_C00E4230)[9250]) | 0xAB00);
    sub_C019A350(4194368, SLOWORD((*off_C00E4230)[9999]));
    sub_C019A350(4194370, SHIWORD((*off_C00E4230)[9999]));
    sub_C019A350(4194372, SLOWORD((*off_C00E4230)[10000]));
    sub_C019A350(4194374, SHIWORD((*off_C00E4230)[10000]));
    sub_C019A350(4194310, BYTE2((*off_C00E4230)[9253]) | 0xA400);
    sub_C019A350(4194368, SLOWORD((*off_C00E4230)[10005]));
    sub_C019A350(4194370, SHIWORD((*off_C00E4230)[10005]));
    sub_C019A350(4194372, SLOWORD((*off_C00E4230)[10006]));
    sub_C019A350(4194374, SHIWORD((*off_C00E4230)[10006]));
    return (int *)sub_C019A350(4194310, BYTE2((*off_C00E4230)[9251]) | 0xA400);
  }
  return result;
}
int16_t sub_C017FD10(int16_t a1)
{
  int16_t v2; 
  int16_t v3; 

  v2 = a1;
  v3 = 0;
  while ( 1 )
  {
    v2 *= 2;
    if ( v2 < 0 )
      break;
    if ( ++v3 == 16 )
      return 0x8000;
  }
  return ((((a1 << v3) & 0x3F)
         * (word_C00E6D62[((a1 << v3) & 0x3FC0u) >> 6] - word_C00E6D60[((a1 << v3) & 0x3FC0u) >> 6])) >> 6)
       + word_C00E6D60[((a1 << v3) & 0x3FC0u) >> 6]
       - (v3 << 11);
}
int16_t sub_C017FDE0(char a1, int a2)
{
  LOWORD((*off_C00E4230)[9994]) = 0;
  if ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      sub_C017FEA0(a2);
      sub_C0180330(a2);
    }
    else if ( a1 == 2 )
    {
      sub_C017FEA0(a2);
      sub_C0180330(a2);
      if ( (uint8_t)a2 == 5 )
        sub_C0181310();
    }
  }
  else
  {
    sub_C017FEA0(a2);
  }
  return (*off_C00E4230)[9994];
}
int sub_C017FEA0(uint8_t a1)
{
  int result; 

  switch ( a1 )
  {
    case 0u:
      result = sub_C017FF30();
      break;
    case 1u:
      result = sub_C017FFA0();
      break;
    case 2u:
      result = sub_C0180030();
      break;
    case 3u:
      result = sub_C01800B0();
      break;
    case 4u:
      result = sub_C0180150();
      break;
    case 5u:
      result = sub_C01801C0();
      break;
    default:
      result = a1;
      break;
  }
  return result;
}
int sub_C017FF30()
{
  int result; 
  int *v1; 
  int16_t i; 

  v1 = &(*off_C00E4230)[5497];
  for ( i = 15; ; --i )
  {
    result = i;
    if ( i == 0 )
      break;
    if ( *(char *)v1 < 0 )
    {
      LOWORD((*off_C00E4230)[9994]) = -1;
      *(uint8_t *)v1 &= ~0x80u;
    }
    v1 = (int *)((char *)v1 + 1);
  }
  return result;
}
int sub_C017FFA0()
{
  int result; 
  char *v1; 
  int16_t i; 

  v1 = (char *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]);
  for ( i = 110; ; --i )
  {
    result = i;
    if ( i == 0 )
      break;
    if ( *v1 < 0 )
    {
      LOWORD((*off_C00E4230)[9994]) = -1;
      *v1 &= ~0x80u;
    }
    ++v1;
  }
  return result;
}
int sub_C0180030()
{
  int result; 
  char *v1; 
  int16_t i; 

  v1 = (char *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]);
  for ( i = 29; ; --i )
  {
    result = i;
    if ( i == 0 )
      break;
    if ( *v1 < 0 )
    {
      LOWORD((*off_C00E4230)[9994]) = -1;
      *v1 &= ~0x80u;
    }
    ++v1;
  }
  return result;
}
int sub_C01800B0()
{
  int result; 
  char *v1; 
  int16_t i; 

  v1 = (char *)&(*off_C00E4230)[5847] + 2;
  for ( i = 104; ; --i )
  {
    result = i;
    if ( i == 0 )
      break;
    if ( *v1 < 0 )
    {
      LOWORD((*off_C00E4230)[9994]) = -1;
      *v1 &= ~0x80u;
    }
    ++v1;
  }
  return result;
}
int sub_C0180120()
{
  return 0;
}
int sub_C0180150()
{
  int result; 
  char *v1; 
  int16_t i; 

  v1 = (char *)&(*off_C00E4230)[5500] + 3;
  for ( i = 1387; ; --i )
  {
    result = i;
    if ( i == 0 )
      break;
    if ( *v1 < 0 )
    {
      LOWORD((*off_C00E4230)[9994]) = -1;
      *v1 &= ~0x80u;
    }
    ++v1;
  }
  return result;
}
int *sub_C01801C0()
{
  int *result; 
  int16_t v1; 
  int *v2; 
  int16_t v3; 

  v1 = 0;
  while ( 2 )
  {
    result = (int *)v1;
    if ( v1 < 5 )
    {
      switch ( v1 )
      {
        case 0:
          v2 = &(*off_C00E4230)[5497];
          v3 = 15;
          goto LABEL_11;
        case 1:
          v2 = (int *)((char *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]));
          v3 = 110;
          goto LABEL_11;
        case 2:
          v2 = (int *)((char *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]));
          v3 = 29;
          goto LABEL_11;
        case 3:
          v2 = (int *)((char *)&(*off_C00E4230)[5847] + 2);
          v3 = 104;
          goto LABEL_11;
        case 4:
          v2 = (int *)((char *)&(*off_C00E4230)[5500] + 3);
          v3 = 1387;
LABEL_11:
          while ( v3 != 0 )
          {
            if ( *(char *)v2 < 0 )
            {
              LOWORD((*off_C00E4230)[9994]) = -1;
              *(uint8_t *)v2 &= ~0x80u;
            }
            --v3;
            v2 = (int *)((char *)v2 + 1);
          }
          ++v1;
          continue;
        default:
          result = (int *)off_C00E4230;
          LOWORD((*off_C00E4230)[9994]) = -1;
          return result;
      }
    }
    return result;
  }
}
int sub_C0180330(uint8_t a1)
{
  int result; 
  int v2; 
  int v3; 
  int v4; 
  int v5; 

  switch ( a1 )
  {
    case 0u:
      result = sub_C01805C0();
      break;
    case 1u:
      result = sub_C01806C0(a1);
      break;
    case 2u:
      result = sub_C0180850(a1);
      break;
    case 3u:
      result = sub_C01809E0(a1);
      break;
    case 4u:
      result = sub_C01803E0(a1);
      break;
    case 5u:
      v2 = sub_C01805C0();
      v3 = sub_C01806C0(v2);
      v4 = sub_C0180850(v3);
      v5 = sub_C01809E0(v4);
      result = sub_C01803E0(v5);
      break;
    default:
      result = a1;
      break;
  }
  return result;
}
int sub_C01803E0()
{
  int result; 
  int v1; 
  int16_t v2; 
  int16_t v3; 
  int16_t *v4; 
  char *v5; 
  char *v6; 
  int16_t i; 

  v5 = (char *)&(*off_C00E4230)[5500] + 3;
  v6 = (char *)&(*off_C00E4230)[5500] + 3;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 1387 )
      break;
    v2 = *((uint8_t *)&(*off_C00E4230)[5969] + i + 1);
    if ( *((uint8_t *)&(*off_C00E4230)[5969] + i + 1) != 0 )
    {
      switch ( i )
      {
        case 100:
          sub_C018EDD0(v6);
          v2 = *((uint8_t *)&(*off_C00E4230)[5969] + i + 1);
          break;
        case 738:
          sub_C018F1F0(v6);
          v2 = *((uint8_t *)&(*off_C00E4230)[5969] + i + 1);
          break;
        case 501:
          sub_C018EF70(v6);
          v2 = *((uint8_t *)&(*off_C00E4230)[5969] + i + 1);
          break;
        case 239:
          sub_C018EEC0(v6);
          v2 = *((uint8_t *)&(*off_C00E4230)[5969] + i + 1);
          break;
        default:
          break;
      }
      v4 = &word_C00F3CF0[3 * v2];
      v3 = sub_C0180C00(v5, v4);
      if ( v4[1] >= v3 )
      {
        if ( *v4 > v3 )
        {
          LOWORD((*off_C00E4230)[9994]) = -1;
          sub_C0180F20(v4, *(uint32_t *)v4, v5);
        }
      }
      else
      {
        LOWORD((*off_C00E4230)[9994]) = -1;
        HIWORD(v1) = HIWORD(v4);
        LOWORD(v1) = v4[1];
        sub_C0180F20(v4, v1, v5);
      }
    }
    ++v5;
  }
  return result;
}
int sub_C01805C0()
{
  int result; 
  int v1; 
  int16_t v2; 
  int16_t *v3; 
  int16_t i; 
  int *v5; 

  v5 = &(*off_C00E4230)[5497];
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 15 )
      break;
    if ( byte_C00F31E8[i] != 0 )
    {
      v3 = &word_C00F2FB8[3 * (uint8_t)byte_C00F31E8[i]];
      v2 = sub_C0180C00(v5, v3);
      if ( v3[1] >= v2 )
      {
        if ( *v3 > v2 )
        {
          LOWORD((*off_C00E4230)[9994]) = -1;
          sub_C0180F20(v3, *(uint32_t *)v3, v5);
        }
      }
      else
      {
        LOWORD((*off_C00E4230)[9994]) = -1;
        HIWORD(v1) = HIWORD(v3);
        LOWORD(v1) = v3[1];
        sub_C0180F20(v3, v1, v5);
      }
    }
    v5 = (int *)((char *)v5 + 1);
  }
  return result;
}
int sub_C01806C0()
{
  int v0; 
  int result; 
  int v2; 
  int16_t v3; 
  int16_t *v4; 
  int16_t *v5; 
  int16_t i; 
  char *v7; 
  char *v8; 

  v7 = (char *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]);
  for ( i = 0; i < 110; ++i )
  {
    if ( byte_C00F31F8[i] != 0 )
    {
      v4 = &word_C00F2FB8[3 * (uint8_t)byte_C00F31F8[i]];
      v3 = sub_C0180C00(v7, v4);
      if ( v4[1] >= v3 )
      {
        if ( *v4 > v3 )
        {
          LOWORD((*off_C00E4230)[9994]) = -1;
          sub_C0180F20(v4, *(uint32_t *)v4, v7);
        }
      }
      else
      {
        LOWORD((*off_C00E4230)[9994]) = -1;
        HIWORD(v0) = HIWORD(v4);
        LOWORD(v0) = v4[1];
        sub_C0180F20(v4, v0, v7);
      }
    }
    ++v7;
  }
  v8 = (char *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880]);
  v5 = &word_C00F2FB8[3 * (uint8_t)byte_C00F31FC];
  result = (int16_t)sub_C0180C00(v8, v5);
  if ( (int16_t)result > 15 )
  {
    HIWORD(v2) = HIWORD(v5);
    LOWORD(v2) = v5[1];
    return sub_C0180F20(v5, v2, v8);
  }
  return result;
}
int sub_C0180850()
{
  int v0; 
  int result; 
  int v2; 
  int16_t v3; 
  int16_t *v4; 
  int16_t *v5; 
  int16_t i; 
  char *v7; 
  char *v8; 

  v7 = (char *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]);
  for ( i = 0; i < 29; ++i )
  {
    if ( byte_C00F3268[i] != 0 )
    {
      v4 = &word_C00F2FB8[3 * (uint8_t)byte_C00F3268[i]];
      v3 = sub_C0180C00(v7, v4);
      if ( v4[1] >= v3 )
      {
        if ( *v4 > v3 )
        {
          LOWORD((*off_C00E4230)[9994]) = -1;
          sub_C0180F20(v4, *(uint32_t *)v4, v7);
        }
      }
      else
      {
        LOWORD((*off_C00E4230)[9994]) = -1;
        HIWORD(v0) = HIWORD(v4);
        LOWORD(v0) = v4[1];
        sub_C0180F20(v4, v0, v7);
      }
    }
    ++v7;
  }
  v8 = (char *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]) + 2;
  v5 = &word_C00F2FB8[3 * (uint8_t)byte_C00F31FA];
  result = (int16_t)sub_C0180C00(v8, v5);
  if ( (int16_t)result > 15 )
  {
    HIWORD(v2) = HIWORD(v5);
    LOWORD(v2) = v5[1];
    return sub_C0180F20(v5, v2, v8);
  }
  return result;
}
int sub_C01809E0()
{
  int v0; 
  int v1; 
  int result; 
  int v3; 
  int16_t v4; 
  int16_t *v5; 
  int16_t *v6; 
  int16_t *v7; 
  int16_t i; 
  char *v9; 
  char *v10; 
  char *v11; 

  sub_C01A0950((char *)&(*off_C00E4230)[5847] + 2);
  sub_C01A0A40((char *)&(*off_C00E4230)[5852] + 2);
  sub_C01A0B50((char *)&(*off_C00E4230)[5857] + 3);
  sub_C01A0DD0((char *)&(*off_C00E4230)[5867] + 2);
  v9 = (char *)&(*off_C00E4230)[5847] + 2;
  for ( i = 0; i < 104; ++i )
  {
    if ( *((uint8_t *)&(*off_C00E4230)[9115] + i + 2) != 0 )
    {
      v5 = &word_C00F2FB8[3 * *((uint8_t *)&(*off_C00E4230)[9115] + i + 2)];
      v4 = sub_C0180C00(v9, v5);
      if ( v5[1] >= v4 )
      {
        if ( *v5 > v4 )
        {
          LOWORD((*off_C00E4230)[9994]) = -1;
          sub_C0180F20(v5, *(uint32_t *)v5, v9);
        }
      }
      else
      {
        LOWORD((*off_C00E4230)[9994]) = -1;
        HIWORD(v0) = HIWORD(v5);
        LOWORD(v0) = v5[1];
        sub_C0180F20(v5, v0, v9);
      }
    }
    ++v9;
  }
  v10 = (char *)&(*off_C00E4230)[5864] + 2;
  v6 = &word_C00F2FB8[3 * BYTE2((*off_C00E4230)[9132])];
  if ( (int16_t)sub_C0180C00((uint8_t *)&(*off_C00E4230)[5864] + 2, (uint8_t *)v6) > 15 )
  {
    HIWORD(v1) = HIWORD(v6);
    LOWORD(v1) = v6[1];
    sub_C0180F20((uint8_t *)v6, v1, (uint8_t *)v10);
  }
  v11 = (char *)&(*off_C00E4230)[5870] + 2;
  v7 = &word_C00F2FB8[3 * BYTE2((*off_C00E4230)[9138])];
  result = (int16_t)sub_C0180C00((uint8_t *)&(*off_C00E4230)[5870] + 2, (uint8_t *)v7);
  if ( (int16_t)result > 15 )
  {
    HIWORD(v3) = HIWORD(v7);
    LOWORD(v3) = v7[1];
    return sub_C0180F20((uint8_t *)v7, v3, (uint8_t *)v11);
  }
  return result;
}
int16_t sub_C0180C00(uint8_t *a1, uint8_t *a2)
{
  int16_t v3; 

  switch ( *(uint8_t *)(a2 + 4) )
  {
    case 1:
      v3 = *a1 & 0x7F;
      break;
    case 2:
      v3 = (char)((*a1 & 0x3F) - (*a1 & 0x40));
      break;
    case 3:
      v3 = (char)((*a1 & 0x7F) - 64);
      break;
    case 4:
      v3 = (a1[1] & 0xF) + 16 * (*a1 & 0xF) - 128;
      break;
    case 5:
      v3 = (uint8_t)((a1[1] & 0x7F) + ((*a1 & 1) << 7));
      break;
    case 6:
      v3 = (char)((a1[1] & 0x7F) - ((*a1 & 1) << 7));
      break;
    case 7:
      v3 = (a1[1] & 0x7F) + ((*a1 & 1) << 7) - ((*a1 & 2) << 7);
      break;
    case 8:
      v3 = (a1[1] & 0x7F) + ((*a1 & 7) << 7);
      break;
    case 9:
      v3 = (a1[1] & 0x7F) + ((*a1 & 3) << 7) - ((*a1 & 4) << 7);
      break;
    case 0xA:
      v3 = (a1[1] & 0x7F) + ((*a1 & 0x7F) << 7);
      break;
    case 0xB:
      v3 = (a1[1] & 0x7F) + ((*a1 & 0xF) << 7) - 1024;
      break;
    case 0x14:
      v3 = ((*a1 & 0xF) << 12) + (a1[3] & 0xF) + ((a1[1] & 0xF) << 8) + 16 * (a1[2] & 0xF) - 1024;
      break;
    case 0x15:
      v3 = sub_C01A0610(a1);
      break;
    case 0x16:
      v3 = sub_C01A06D0(a1);
      break;
    case 0x17:
      v3 = sub_C01A0790(a1);
      break;
    case 0x18:
      v3 = sub_C01A0910(a1);
      break;
    case 0x19:
      v3 = (a1[1] & 0x7F) - 64;
      break;
    case 0x1A:
      v3 = a1[1] & 0x7F;
      break;
    default:
      return v3;
  }
  return v3;
}
char sub_C0180F20(uint8_t *a1, int a2, uint8_t *a3)
{
  char result; 

  result = *(uint8_t *)(a1 + 4) - 1;
  switch ( *(uint8_t *)(a1 + 4) )
  {
    case 1:
    case 2:
      *a3 = a2 & 0x7F;
      result = a2 & 0x7F;
      break;
    case 3:
      result = (a2 - 64) & 0x7F;
      *a3 = result;
      break;
    case 4:
      a3[1] = a2 & 0xF;
      result = ((unsigned int)((int16_t)a2 + 128) >> 4) & 0xF;
      *a3 = result;
      break;
    case 5:
    case 6:
      a3[1] = a2 & 0x7F;
      result = (a2 & 0x80) != 0;
      *a3 = result;
      break;
    case 7:
      a3[1] = a2 & 0x7F;
      result = ((unsigned int)(int16_t)a2 >> 7) & 3;
      *a3 = result;
      break;
    case 8:
    case 9:
      a3[1] = a2 & 0x7F;
      result = ((unsigned int)(int16_t)a2 >> 7) & 7;
      *a3 = result;
      break;
    case 0xA:
      a3[1] = a2 & 0x7F;
      result = ((unsigned int)(int16_t)a2 >> 7) & 0x7F;
      *a3 = result;
      break;
    case 0xB:
      a3[1] = a2 & 0x7F;
      result = ((unsigned int)((int16_t)a2 + 1024) >> 7) & 0xF;
      *a3 = result;
      break;
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
      return result;
    case 0x14:
      a3[3] = a2 & 0xF;
      a3[2] = ((unsigned int)((int16_t)a2 + 1024) >> 4) & 0xF;
      a3[1] = ((uint16_t)(a2 + 1024) >> 8) & 0xF;
      result = ((unsigned int)((int16_t)a2 + 1024) >> 12) & 0xF;
      *a3 = result;
      break;
    case 0x15:
      sub_C01A0550(a3, a2);
      result = sub_C01A0950((char *)&(*off_C00E4230)[5847] + 2);
      break;
    case 0x16:
      sub_C01A0580(a3, a2);
      result = sub_C01A0A40((char *)&(*off_C00E4230)[5852] + 2);
      break;
    case 0x17:
      sub_C01A05B0(a3, a2);
      result = sub_C01A0B50((char *)&(*off_C00E4230)[5857] + 3);
      break;
    case 0x18:
      sub_C01A05E0(a3, a2);
      result = sub_C01A0DD0((char *)&(*off_C00E4230)[5867] + 2);
      break;
    case 0x19:
      a3[1] = (a2 - 64) & 0x7F;
      *a3 = 0;
      result = (char)a3;
      break;
    case 0x1A:
      a3[1] = a2 & 0x7F;
      result = a2 & 0x7F;
      break;
    default:
      result = a1;
      break;
  }
  return result;
}
int sub_C0181220(uint8_t *a1)
{
  int result; 
  int16_t j; 
  int16_t i; 
  int16_t v4; 
  int16_t v5; 
  uint8_t *v6; 
  uint8_t *v7; 

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 69 )
      break;
    v7 = (uint8_t *)(a1 + (int16_t)(word_C00E7068[4 * i] + word_C00E706A[4 * i]));
    v5 = *v7;
    for ( j = 1; word_C00E706E[4 * i] > j; ++j )
    {
      v6 = &v7[word_C00E706C[4 * i]];
      v4 = *v6;
      if ( v5 > (int)*v6 )
      {
        v4 = v5;
        *v6 = v5;
        LOWORD((*off_C00E4230)[9994]) = -1;
      }
      v7 = v6;
      v5 = v4;
    }
  }
  return result;
}
int sub_C0181310()
{
  return sub_C0181220((uint8_t *)&(*off_C00E4230)[5500] + 3);
}
int16_t sub_C0181330()
{
  int v0; 
  int v1; 
  int16_t v3; 
  int16_t *v4; 
  int16_t *v5; 
  int16_t j; 
  char *v7; 
  uint8_t *v8; 
  uint8_t *v9; 
  int16_t i; 

  LOWORD((*off_C00E4230)[9994]) = 0;
  v7 = (char *)&(*off_C00E4230)[5873] + 2;
  for ( i = 36; i != 0; --i )
  {
    if ( *v7 < 0 )
    {
      LOWORD((*off_C00E4230)[9994]) = -1;
      *v7 &= ~0x80u;
    }
    ++v7;
  }
  v8 = (char *)&(*off_C00E4230)[5873] + 2;
  for ( j = 0; j < 36; ++j )
  {
    if ( ((uint8_t*)&byte_C00F31C0)[j] != 0 )
    {
      v4 = &word_C00F2FB8[3 * (uint8_t)((uint8_t*)&byte_C00F31C0)[j]];
      v3 = sub_C0180C00(v8, (uint8_t *)v4);
      if ( v4[1] >= v3 )
      {
        if ( *v4 > v3 )
        {
          LOWORD((*off_C00E4230)[9994]) = -1;
          sub_C0180F20((uint8_t *)v4, *(uint32_t *)v4, v8);
        }
      }
      else
      {
        LOWORD((*off_C00E4230)[9994]) = -1;
        HIWORD(v0) = HIWORD(v4);
        LOWORD(v0) = v4[1];
        sub_C0180F20((uint8_t *)v4, v0, v8);
      }
    }
    ++v8;
  }
  v9 = (char *)&(*off_C00E4230)[5880] + 1;
  v5 = &word_C00F2FB8[3 * (uint8_t)byte_C00F31DB];
  if ( sub_C0180C00((uint8_t *)&(*off_C00E4230)[5880] + 1, (uint8_t *)v5) > 15 )
  {
    HIWORD(v1) = HIWORD(v5);
    LOWORD(v1) = v5[1];
    sub_C0180F20((uint8_t *)v5, v1, (uint8_t *)v9);
  }
  return (*off_C00E4230)[9994];
}
int16_t sub_C0181500(char a1, int a2)
{
  LOWORD((*off_C00E4230)[9994]) = 0;
  if ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      sub_C01817E0(a2);
      sub_C01819E0(a2);
    }
    else if ( a1 == 2 )
    {
      sub_C01817E0(a2);
      sub_C01819E0(a2);
      sub_C01817A0(a2);
    }
  }
  else
  {
    sub_C01817E0(a2);
  }
  return (*off_C00E4230)[9994];
}
int16_t sub_C01815C0(char a1, int a2)
{
  LOWORD((*off_C00E4230)[9994]) = 0;
  if ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      sub_C0181860(a2);
      sub_C0181A10(a2);
    }
  }
  else
  {
    sub_C0181860(a2);
  }
  return (*off_C00E4230)[9994];
}
int16_t sub_C0181650(char a1, int a2)
{
  LOWORD((*off_C00E4230)[9994]) = 0;
  if ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      sub_C01818E0(a2);
      sub_C0181C50(a2);
    }
    else if ( a1 == 2 )
    {
      sub_C01818E0(a2);
      sub_C0181C50(a2);
      sub_C01817A0(a2);
    }
  }
  else
  {
    sub_C01818E0(a2);
  }
  return (*off_C00E4230)[9994];
}
int16_t sub_C0181710(char a1, int a2)
{
  LOWORD((*off_C00E4230)[9994]) = 0;
  if ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      sub_C0181960(a2);
      sub_C0181E40(a2);
    }
  }
  else
  {
    sub_C0181960(a2);
  }
  return (*off_C00E4230)[9994];
}
int sub_C01817A0(uint8_t a1)
{
  return sub_C0181220((uint8_t *)&(*off_C00E4230)[2656] + 1550 * a1 + 3);
}
int sub_C01817E0(uint8_t a1)
{
  int result; 
  char *v2; 
  int16_t i; 

  v2 = (char *)&(*off_C00E4230)[2616] + 1550 * a1;
  for ( i = 1550; ; --i )
  {
    result = i;
    if ( i == 0 )
      break;
    if ( *v2 < 0 )
    {
      LOWORD((*off_C00E4230)[9994]) = -1;
      *v2 &= ~0x80u;
    }
    ++v2;
  }
  return result;
}
int sub_C0181860(uint8_t a1)
{
  int result; 
  char *v2; 
  int16_t i; 

  v2 = (char *)&(*off_C00E4230)[2616] + 1550 * a1;
  for ( i = 163; ; --i )
  {
    result = i;
    if ( i == 0 )
      break;
    if ( *v2 < 0 )
    {
      LOWORD((*off_C00E4230)[9994]) = -1;
      *v2 &= ~0x80u;
    }
    ++v2;
  }
  return result;
}
int sub_C01818E0(uint8_t a1)
{
  int result; 
  char *v2; 
  int16_t i; 

  v2 = (char *)&(*off_C00E4230)[2656] + 1550 * a1 + 3;
  for ( i = 1387; ; --i )
  {
    result = i;
    if ( i == 0 )
      break;
    if ( *v2 < 0 )
    {
      LOWORD((*off_C00E4230)[9994]) = -1;
      *v2 &= ~0x80u;
    }
    ++v2;
  }
  return result;
}
int sub_C0181960(uint8_t a1)
{
  int result; 
  char *v2; 
  int16_t i; 

  v2 = (char *)&(*off_C00E4230)[8] + 163 * a1;
  for ( i = 163; ; --i )
  {
    result = i;
    if ( i == 0 )
      break;
    if ( *v2 < 0 )
    {
      LOWORD((*off_C00E4230)[9994]) = -1;
      *v2 &= ~0x80u;
    }
    ++v2;
  }
  return result;
}
int sub_C01819E0(int a1)
{
  sub_C0181A10(a1);
  return sub_C0181C50(a1);
}
char sub_C0181A10(int a1)
{
  int v1; 
  int v2; 
  int16_t v3; 
  int v4; 
  int16_t v6; 
  int16_t *v7; 
  int16_t *v8; 
  int16_t *v9; 
  int16_t i; 
  uint8_t *v11; 
  uint8_t *v12; 
  uint8_t *v13; 

  sub_C01A0EB0(a1);
  v11 = (char *)&(*off_C00E4230)[2616] + 1550 * (uint8_t)a1;
  for ( i = 0; i < 163; ++i )
  {
    if ( *((uint8_t *)&(*off_C00E4230)[9141] + i + 2) != 0 )
    {
      v7 = &word_C00F2FB8[3 * *((uint8_t *)&(*off_C00E4230)[9141] + i + 2)];
      v6 = sub_C0180C00(v11, (uint8_t *)v7);
      if ( v7[1] >= v6 )
      {
        if ( *v7 > v6 )
        {
          LOWORD((*off_C00E4230)[9994]) = -1;
          sub_C0180F20((uint8_t *)v7, *(uint32_t *)v7, v11);
        }
      }
      else
      {
        LOWORD((*off_C00E4230)[9994]) = -1;
        HIWORD(v1) = HIWORD(v7);
        LOWORD(v1) = v7[1];
        sub_C0180F20((uint8_t *)v7, v1, v11);
      }
    }
    ++v11;
  }
  v12 = (char *)&(*off_C00E4230)[2649] + 1550 * (uint8_t)a1 + 1;
  v8 = &word_C00F2FB8[3 * HIBYTE((*off_C00E4230)[9174])];
  if ( sub_C0180C00(v12, (uint8_t *)v8) > 15 )
  {
    HIWORD(v2) = HIWORD(v8);
    LOWORD(v2) = v8[1];
    sub_C0180F20((uint8_t *)v8, v2, v12);
  }
  v13 = (char *)&(*off_C00E4230)[2654] + 1550 * (uint8_t)a1 + 2;
  v9 = &word_C00F2FB8[3 * LOBYTE((*off_C00E4230)[9180])];
  v3 = sub_C0180C00(v13, (uint8_t *)v9);
  if ( v3 > 15 )
  {
    HIWORD(v4) = HIWORD(v9);
    LOWORD(v4) = v9[1];
    LOBYTE(v3) = sub_C0180F20((uint8_t *)v9, v4, v13);
  }
  return v3;
}
int sub_C0181C50(uint8_t a1)
{
  int result; 
  int v2; 
  int16_t v3; 
  int16_t v4; 
  int16_t *v5; 
  uint8_t *v6; 
  uint8_t *v7; 
  int16_t i; 

  v6 = (char *)&(*off_C00E4230)[2656] + 1550 * a1 + 3;
  v7 = v6;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 1387 )
      break;
    v3 = *((uint8_t *)&(*off_C00E4230)[5969] + i + 1);
    if ( *((uint8_t *)&(*off_C00E4230)[5969] + i + 1) != 0 )
    {
      switch ( i )
      {
        case 100:
          sub_C018EDD0(v7);
          v3 = *((uint8_t *)&(*off_C00E4230)[5969] + i + 1);
          break;
        case 738:
          sub_C018F1F0(v7);
          v3 = *((uint8_t *)&(*off_C00E4230)[5969] + i + 1);
          break;
        case 501:
          sub_C018EF70(v7);
          v3 = *((uint8_t *)&(*off_C00E4230)[5969] + i + 1);
          break;
        case 239:
          sub_C018EEC0(v7);
          v3 = *((uint8_t *)&(*off_C00E4230)[5969] + i + 1);
          break;
        default:
          break;
      }
      v5 = &word_C00F3CF0[3 * v3];
      v4 = sub_C0180C00(v6, (uint8_t *)v5);
      if ( v5[1] >= v4 )
      {
        if ( *v5 > v4 )
        {
          LOWORD((*off_C00E4230)[9994]) = -1;
          sub_C0180F20((uint8_t *)v5, *(uint32_t *)v5, v6);
        }
      }
      else
      {
        LOWORD((*off_C00E4230)[9994]) = -1;
        HIWORD(v2) = HIWORD(v5);
        LOWORD(v2) = v5[1];
        sub_C0180F20((uint8_t *)v5, v2, v6);
      }
    }
    ++v6;
  }
  return result;
}
int sub_C0181E40(int a1)
{
  int v1; 
  int v2; 
  int v3; 
  int16_t v5; 
  int16_t *v6; 
  int16_t *v7; 
  int16_t *v8; 
  int16_t i; 
  uint8_t *v10; 
  uint8_t *v11; 
  uint8_t *v12; 

  sub_C01A1550(a1);
  v10 = (char *)&(*off_C00E4230)[8] + 163 * (uint8_t)a1;
  for ( i = 0; i < 112; ++i )
  {
    if ( *((uint8_t *)&(*off_C00E4230)[9182] + i + 1) != 0 )
    {
      v6 = &word_C00F2FB8[3 * *((uint8_t *)&(*off_C00E4230)[9182] + i + 1)];
      v5 = sub_C0180C00(v10, (uint8_t *)v6);
      if ( v6[1] >= v5 )
      {
        if ( *v6 > v5 )
        {
          LOWORD((*off_C00E4230)[9994]) = -1;
          sub_C0180F20((uint8_t *)v6, *(uint32_t *)v6, v10);
        }
      }
      else
      {
        LOWORD((*off_C00E4230)[9994]) = -1;
        HIWORD(v1) = HIWORD(v6);
        LOWORD(v1) = v6[1];
        sub_C0180F20((uint8_t *)v6, v1, v10);
      }
    }
    ++v10;
  }
  v11 = (char *)&(*off_C00E4230)[32] + 163 * (uint8_t)a1 + 2;
  v7 = &word_C00F2FB8[3 * HIBYTE((*off_C00E4230)[9206])];
  if ( sub_C0180C00(v11, (uint8_t *)v7) > 15 )
  {
    HIWORD(v2) = HIWORD(v7);
    LOWORD(v2) = v7[1];
    sub_C0180F20((uint8_t *)v7, v2, v11);
  }
  v12 = (char *)&(*off_C00E4230)[35] + 163 * (uint8_t)a1 + 1;
  v8 = &word_C00F2FB8[3 * BYTE2((*off_C00E4230)[9209])];
  if ( sub_C0180C00(v12, (uint8_t *)v8) > 15 )
  {
    HIWORD(v3) = HIWORD(v8);
    LOWORD(v3) = v8[1];
    sub_C0180F20((uint8_t *)v8, v3, v12);
  }
  return sub_C0182080(a1);
}
int sub_C0182080(uint8_t a1)
{
  int result; 
  int v2; 
  int16_t v3; 
  int16_t *v4; 
  uint8_t *v5; 
  int16_t i; 

  v5 = (char *)&(*off_C00E4230)[36] + 163 * a1;
  for ( i = 10; ; ++i )
  {
    result = i;
    if ( i >= 61 )
      break;
    if ( *((uint8_t *)&(*off_C00E4230)[5969] + i + 1) != 0 )
    {
      v4 = &word_C00F3CF0[3 * *((uint8_t *)&(*off_C00E4230)[5969] + i + 1)];
      v3 = sub_C0180C00(v5, (uint8_t *)v4);
      if ( v4[1] >= v3 )
      {
        if ( *v4 > v3 )
        {
          LOWORD((*off_C00E4230)[9994]) = -1;
          sub_C0180F20((uint8_t *)v4, *(uint32_t *)v4, v5);
        }
      }
      else
      {
        LOWORD((*off_C00E4230)[9994]) = -1;
        HIWORD(v2) = HIWORD(v4);
        LOWORD(v2) = v4[1];
        sub_C0180F20((uint8_t *)v4, v2, v5);
      }
    }
    ++v5;
  }
  return result;
}
int sub_C01821A0()
{
  LOWORD((*off_C00E4230)[9929]) = 0;
  LOWORD((*off_C00E4230)[9260]) = 255;
  BYTE1((*off_C00E4230)[9931]) = -1;
  BYTE2((*off_C00E4230)[9931]) = -1;
  HIWORD((*off_C00E4230)[9937]) = 0;
  HIWORD((*off_C00E4230)[9941]) = 2;
  return 0;
}
int sub_C0182220()
{
  int16_t i; 
  int16_t j; 
  int16_t k; 

  LOWORD((*off_C00E4230)[9929]) = 0;
  HIWORD((*off_C00E4230)[9929]) = 0;
  LOBYTE((*off_C00E4230)[9259]) = 0;
  BYTE1((*off_C00E4230)[9259]) = 0;
  BYTE2((*off_C00E4230)[9259]) = 0;
  LOWORD((*off_C00E4230)[9260]) = 255;
  LOBYTE((*off_C00E4230)[9930]) = 1;
  for ( i = 0; i < 2; ++i )
    *((uint8_t *)&(*off_C00E4230)[9930] + i + 1) = 1;
  sub_C0182470();
  HIBYTE((*off_C00E4230)[9930]) = 0;
  BYTE1((*off_C00E4230)[9931]) = -1;
  for ( j = 0; j < 1; ++j )
    *((uint16_t *)&(*off_C00E4230)[9932] + j) = 0;
  for ( k = 0; k < 8; ++k )
    *((uint16_t *)&(*off_C00E4230)[9932] + k + 1) = 0;
  HIWORD((*off_C00E4230)[9936]) = 0;
  LOWORD((*off_C00E4230)[9937]) = 0;
  HIWORD((*off_C00E4230)[9937]) = 0;
  LOWORD((*off_C00E4230)[9938]) = 0;
  HIWORD((*off_C00E4230)[9941]) = 1;
  return sub_C0182390();
}
int sub_C0182390()
{
  int result; 
  int *v1; 
  int16_t i; 

  sub_C0182470();
  v1 = &(*off_C00E4230)[9939];
  sub_C0182430();
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 1 )
      break;
    *((uint16_t *)v1 + 5 * i) = 255;
    *((uint16_t *)v1 + 5 * i + 1) = -1;
    *((uint16_t *)v1 + 5 * i + 2) = 255;
    *((uint16_t *)v1 + 5 * i + 3) = 255;
    *((uint16_t *)v1 + 5 * i + 4) = 255;
  }
  return result;
}
int *sub_C0182430()
{
  int *result; 

  result = (int *)off_C00E4230;
  HIWORD((*off_C00E4230)[9941]) = 1;
  return result;
}
int sub_C0182450()
{
  sub_C0182220();
  return sub_C01A4170(0, 0);
}
int sub_C0182470()
{
  int result; 
  int16_t i; 

  LOWORD((*off_C00E4230)[9990]) = -1;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 32 )
      break;
    *((uint16_t *)&(*off_C00E4230)[9942] + 3 * i + 1) = -1;
    *((uint16_t *)&(*off_C00E4230)[9942] + 3 * i) = *((uint16_t *)&(*off_C00E4230)[9942] + 3 * i + 1);
    *((uint16_t *)&(*off_C00E4230)[9943] + 3 * i) = 0;
  }
  return result;
}
int sub_C0182510()
{
  int result; 
  int16_t i; 
  uint8_t v2; 

  v2 = HIBYTE((*off_C00E4230)[5499]);
  result = v2;
  if ( v2 != 0 )
  {
    for ( i = 0; ; ++i )
    {
      result = v2 + 1;
      if ( result <= i )
        break;
      if ( *((uint16_t *)&(*off_C00E4230)[9943] + 3 * i) == 1 )
      {
        *((uint16_t *)&(*off_C00E4230)[9942] + 3 * i) = -1;
        sub_C01825E0(i);
        *((uint16_t *)&(*off_C00E4230)[9942] + 3 * i + 1) = -1;
        *((uint16_t *)&(*off_C00E4230)[9943] + 3 * i) = 0;
        --LOWORD((*off_C00E4230)[9990]);
      }
    }
  }
  return result;
}
unsigned int sub_C01825E0(uint8_t a1)
{
  unsigned int result; 
  uint8_t i; 
  uint8_t v3; 

  v3 = HIBYTE((*off_C00E4230)[5499]);
  for ( i = 0; ; ++i )
  {
    result = v3 + 1;
    if ( result <= i )
      break;
    if ( *((int16_t *)&(*off_C00E4230)[9942] + 3 * i + 1) > *((int16_t *)&(*off_C00E4230)[9942] + 3 * a1 + 1) )
      --*((uint16_t *)&(*off_C00E4230)[9942] + 3 * i + 1);
  }
  return result;
}
int sub_C0182690()
{
  return sub_C0182DF0();
}
int sub_C01826A0()
{
  return sub_C0183210();
}
int sub_C01826B0()
{
  int *v0; 
  int result; 

  if ( LOBYTE((*off_C00E4230)[8831]) != 0 )
    return sub_C0182AF0();
  if ( HIBYTE((*off_C00E4230)[5499]) == 0 )
    return sub_C0182DF0();
  v0 = (int *)off_C00E4230;
  LOBYTE(v0) = BYTE1((*off_C00E4230)[9259]);
  result = (int16_t)sub_C0182730(v0);
  if ( (int16_t)result == 1 )
    return sub_C0182DF0();
  return result;
}
int16_t sub_C0182730(uint8_t a1)
{
  uint8_t v2; 
  uint8_t v3; 

  v2 = sub_C0182870();
  if ( v2 == 255 )
  {
    v3 = sub_C01828F0();
    if ( v3 == -1 )
      return -1;
    *((uint16_t *)&(*off_C00E4230)[9942] + 3 * v3) = a1;
    *((uint16_t *)&(*off_C00E4230)[9942] + 3 * v3 + 1) = (*off_C00E4230)[9990];
    *((uint16_t *)&(*off_C00E4230)[9943] + 3 * v3) = 0;
    sub_C0182A10(v3);
    return sub_C0182AB0(v3);
  }
  else
  {
    ++LOWORD((*off_C00E4230)[9990]);
    *((uint16_t *)&(*off_C00E4230)[9942] + 3 * v2) = a1;
    *((uint16_t *)&(*off_C00E4230)[9942] + 3 * v2 + 1) = (*off_C00E4230)[9990];
    *((uint16_t *)&(*off_C00E4230)[9943] + 3 * v2) = 0;
    return sub_C0182AB0(v2);
  }
}
int16_t sub_C0182870()
{
  uint8_t i; 

  for ( i = 0; (unsigned int)HIBYTE((*off_C00E4230)[5499]) + 1 > i; ++i )
  {
    if ( *((int16_t *)&(*off_C00E4230)[9942] + 3 * i) == -1 )
      return i;
  }
  return 255;
}
int16_t sub_C01828F0()
{
  int16_t v1; 
  uint8_t i; 
  uint8_t j; 
  int16_t v4; 
  uint8_t v5; 

  v1 = 127;
  v4 = -1;
  v5 = HIBYTE((*off_C00E4230)[5499]);
  for ( i = 0; (unsigned int)v5 + 1 > i; ++i )
  {
    if ( *((uint16_t *)&(*off_C00E4230)[9943] + 3 * i) == 1 && *((int16_t *)&(*off_C00E4230)[9942] + 3 * i + 1) < v1 )
    {
      v1 = *((uint16_t *)&(*off_C00E4230)[9942] + 3 * i + 1);
      v4 = i;
    }
  }
  if ( v4 != -1 )
    return v4;
  for ( j = 0; (unsigned int)v5 + 1 > j; ++j )
  {
    if ( *((uint16_t *)&(*off_C00E4230)[9942] + 3 * j + 1) == 0 )
      return j;
  }
  return -1;
}
unsigned int sub_C0182A10(uint8_t a1)
{
  unsigned int result; 
  uint8_t i; 
  uint8_t v3; 

  v3 = HIBYTE((*off_C00E4230)[5499]);
  for ( i = 0; ; ++i )
  {
    result = v3 + 1;
    if ( result <= i )
      break;
    if ( i != a1 && *((int16_t *)&(*off_C00E4230)[9942] + 3 * i + 1) > 0 )
      --*((uint16_t *)&(*off_C00E4230)[9942] + 3 * i + 1);
  }
  return result;
}
int16_t sub_C0182AB0(char a1)
{
  if ( a1 == LOBYTE((*off_C00E4230)[5500]) )
    return 1;
  else
    return -1;
}
int sub_C0182AF0()
{
  return sub_C0182DF0();
}
int sub_C0182B20()
{
  int *v0; 

  if ( LOBYTE((*off_C00E4230)[8831]) != 0 )
    return sub_C0182DB0();
  if ( HIBYTE((*off_C00E4230)[5499]) != 0 )
  {
    v0 = (int *)off_C00E4230;
    LOBYTE(v0) = BYTE1((*off_C00E4230)[9259]);
    sub_C0182B90(v0);
  }
  return sub_C0183210();
}
int sub_C0182B90(int a1)
{
  int result; 
  int16_t v2; 

  if ( BYTE2((*off_C00E4230)[8832]) != 1 || HIBYTE((*off_C00E4230)[9930]) != 1 && LOBYTE((*off_C00E4230)[9931]) != 1 )
    return sub_C0182D20(a1);
  v2 = sub_C0182C40(a1);
  result = v2;
  if ( v2 != 255 )
  {
    result = 3 * v2;
    *((uint16_t *)&(*off_C00E4230)[9943] + 3 * v2) = 1;
  }
  return result;
}
int16_t sub_C0182C40(uint8_t a1)
{
  int16_t v2; 
  int16_t i; 
  int16_t v4; 

  v2 = 127;
  v4 = 255;
  for ( i = 0; HIBYTE((*off_C00E4230)[5499]) + 1 > i; ++i )
  {
    if ( *((uint16_t *)&(*off_C00E4230)[9942] + 3 * i) == a1
      && *((uint16_t *)&(*off_C00E4230)[9943] + 3 * i) == 0
      && *((int16_t *)&(*off_C00E4230)[9942] + 3 * i + 1) < v2 )
    {
      v2 = *((uint16_t *)&(*off_C00E4230)[9942] + 3 * i + 1);
      v4 = i;
    }
  }
  return v4;
}
int *sub_C0182D20(uint8_t a1)
{
  int *result; 
  int16_t v2; 

  v2 = sub_C0182C40(a1);
  result = (int *)v2;
  if ( v2 != 255 )
  {
    *((uint16_t *)&(*off_C00E4230)[9942] + 3 * v2) = -1;
    sub_C01825E0(v2);
    *((uint16_t *)&(*off_C00E4230)[9942] + 3 * v2 + 1) = -1;
    *((uint16_t *)&(*off_C00E4230)[9943] + 3 * v2) = 0;
    result = (int *)off_C00E4230;
    --LOWORD((*off_C00E4230)[9990]);
  }
  return result;
}
int sub_C0182DB0()
{
  sub_C0183B90();
  return sub_C0183210();
}
int sub_C0182DF0()
{
  int *v0; 
  int result; 
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  int v11; 
  int v12; 
  char v13; 
  char v14; 

  v14 = BYTE1((*off_C00E4230)[5500]);
  v13 = HIBYTE((*off_C00E4230)[5499]);
  v0 = (int *)off_C00E4230;
  LOBYTE(v0) = BYTE1((*off_C00E4230)[9259]);
  result = (int16_t)sub_C0185CE0(v0);
  if ( (int16_t)result != -1 )
  {
    sub_C01830E0();
    HIWORD(v2) = HIWORD(off_C00E4230);
    LOWORD(v2) = BYTE1((*off_C00E4230)[9259]);
    if ( (uint16_t)sub_C01839A0((char *)&(*off_C00E4230)[9932] + 2, v2) != 0 )
      --HIWORD((*off_C00E4230)[9936]);
    HIWORD(v3) = HIWORD(off_C00E4230);
    LOWORD(v3) = BYTE1((*off_C00E4230)[9259]);
    sub_C01838E0((char *)&(*off_C00E4230)[9932] + 2, v3);
    if ( (int16_t)++HIWORD((*off_C00E4230)[9936]) > 1 && (HIBYTE((*off_C00E4230)[8829]) != 1 || v13 == 0) )
    {
      if ( BYTE2((*off_C00E4230)[8830]) != 0 )
      {
        if ( BYTE2((*off_C00E4230)[8830]) == 1 )
        {
          result = SHIWORD((*off_C00E4230)[9938]);
          if ( result > BYTE1((*off_C00E4230)[9259]) )
            return result;
        }
      }
      else
      {
        result = SHIWORD((*off_C00E4230)[9938]);
        if ( result < BYTE1((*off_C00E4230)[9259]) )
          return result;
      }
    }
    if ( LOWORD((*off_C00E4230)[9937]) != 0 || v14 != 1 )
    {
      v12 = sub_C0183E50();
      HIWORD(v5) = HIWORD(off_C00E4230);
      LOWORD(v5) = HIWORD((*off_C00E4230)[9937]);
      v11 = v5;
      HIWORD(v5) = HIWORD(off_C00E4230);
      LOWORD(v5) = BYTE2((*off_C00E4230)[9259]);
      v9 = v5;
      HIWORD(v5) = HIWORD(off_C00E4230);
      LOWORD(v5) = BYTE1((*off_C00E4230)[9259]);
      v7 = v5;
      HIWORD(v5) = HIWORD(off_C00E4230);
      LOWORD(v5) = HIWORD((*off_C00E4230)[9937]);
      sub_C0183630(v5, v7, v9, v11, v12);
    }
    else
    {
      HIWORD(v4) = HIWORD(off_C00E4230);
      LOWORD(v4) = HIWORD((*off_C00E4230)[9937]);
      v10 = v4;
      HIWORD(v4) = HIWORD(off_C00E4230);
      LOWORD(v4) = BYTE2((*off_C00E4230)[9259]);
      v8 = v4;
      HIWORD(v4) = HIWORD(off_C00E4230);
      LOWORD(v4) = BYTE1((*off_C00E4230)[9259]);
      v6 = v4;
      HIWORD(v4) = HIWORD(off_C00E4230);
      LOWORD(v4) = HIWORD((*off_C00E4230)[9937]);
      sub_C0183630(v4, v6, v8, v10, 0);
    }
    LOWORD((*off_C00E4230)[9937]) = 1;
    HIWORD((*off_C00E4230)[9938]) = BYTE1((*off_C00E4230)[9259]);
    LOWORD((*off_C00E4230)[9939]) = BYTE1((*off_C00E4230)[9259]);
    HIWORD((*off_C00E4230)[9939]) = HIWORD((*off_C00E4230)[9937]);
    LOWORD((*off_C00E4230)[9940]) = 255;
    BYTE1((*off_C00E4230)[9931]) = -1;
    LOWORD((*off_C00E4230)[9938]) = BYTE2((*off_C00E4230)[9259]);
    *((uint16_t *)&(*off_C00E4230)[9932] + SHIWORD((*off_C00E4230)[9937])) = 1;
    *((uint8_t *)&(*off_C00E4230)[9930] + SHIWORD((*off_C00E4230)[9937]) + 1) = 0;
    return sub_C01831A0();
  }
  return result;
}
int16_t sub_C0183210()
{
  int v0; 
  int v1; 
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  int v11; 
  int16_t v12; 

  HIWORD(v0) = HIWORD(off_C00E4230);
  LOWORD(v0) = BYTE1((*off_C00E4230)[9259]);
  LOWORD(v1) = sub_C01839A0((char *)&(*off_C00E4230)[9932] + 2, v0);
  if ( (uint16_t)v1 != 0 )
  {
    if ( (int16_t)--HIWORD((*off_C00E4230)[9936]) <= 0 )
    {
      if ( BYTE2((*off_C00E4230)[8830]) != 0 )
      {
        if ( BYTE2((*off_C00E4230)[8830]) == 1 )
          HIWORD((*off_C00E4230)[9938]) = 0;
      }
      else
      {
        HIWORD((*off_C00E4230)[9938]) = 127;
      }
    }
    HIWORD(v2) = HIWORD(off_C00E4230);
    LOWORD(v2) = BYTE1((*off_C00E4230)[9259]);
    sub_C0183940((char *)&(*off_C00E4230)[9932] + 2, v2);
    sub_C01830E0();
    v1 = SLOWORD((*off_C00E4230)[9939]);
    if ( v1 == BYTE1((*off_C00E4230)[9259]) )
    {
      HIWORD(v3) = HIWORD(off_C00E4230);
      LOWORD(v3) = BYTE1((*off_C00E4230)[9259]);
      v12 = sub_C01835A0((char *)&(*off_C00E4230)[9932] + 2, v3);
      if ( v12 == 255 || HIBYTE((*off_C00E4230)[8829]) == 1 )
      {
        if ( HIBYTE((*off_C00E4230)[9930]) == 1 )
        {
          *((uint16_t *)&(*off_C00E4230)[9932] + SHIWORD((*off_C00E4230)[9937])) = 0;
          LOWORD((*off_C00E4230)[9939]) = 255;
          HIWORD((*off_C00E4230)[9939]) = -1;
          LOWORD((*off_C00E4230)[9940]) = BYTE1((*off_C00E4230)[9259]);
          BYTE1((*off_C00E4230)[9931]) = BYTE1((*off_C00E4230)[9259]);
          LOWORD((*off_C00E4230)[9937]) = 0;
          if ( BYTE2((*off_C00E4230)[8830]) != 0 )
          {
            LOWORD(v1) = (uint16_t)off_C00E4230;
            if ( BYTE2((*off_C00E4230)[8830]) == 1 )
            {
              LOWORD(v1) = (uint16_t)off_C00E4230;
              HIWORD((*off_C00E4230)[9938]) = 0;
            }
          }
          else
          {
            LOWORD(v1) = (uint16_t)off_C00E4230;
            HIWORD((*off_C00E4230)[9938]) = 127;
          }
        }
        else
        {
          *((uint16_t *)&(*off_C00E4230)[9932] + SHIWORD((*off_C00E4230)[9937])) = 0;
          LOWORD((*off_C00E4230)[9939]) = 255;
          HIWORD((*off_C00E4230)[9939]) = -1;
          LOWORD((*off_C00E4230)[9940]) = 255;
          BYTE1((*off_C00E4230)[9931]) = -1;
          if ( BYTE2((*off_C00E4230)[8830]) != 0 )
          {
            if ( BYTE2((*off_C00E4230)[8830]) == 1 )
              HIWORD((*off_C00E4230)[9938]) = 0;
          }
          else
          {
            HIWORD((*off_C00E4230)[9938]) = 127;
          }
          HIWORD(v4) = HIWORD(off_C00E4230);
          LOWORD(v4) = HIWORD((*off_C00E4230)[9937]);
          v10 = v4;
          HIWORD(v4) = HIWORD(off_C00E4230);
          LOWORD(v4) = BYTE1((*off_C00E4230)[9259]);
          v8 = v4;
          HIWORD(v4) = HIWORD(off_C00E4230);
          LOWORD(v4) = HIWORD((*off_C00E4230)[9937]);
          sub_C0183880(v4, v8, v10);
          LOWORD((*off_C00E4230)[9937]) = 0;
          v1 = SHIWORD((*off_C00E4230)[9937]);
          *((uint8_t *)&(*off_C00E4230)[9930] + v1 + 1) = 1;
        }
      }
      else
      {
        v11 = sub_C0183E50();
        HIWORD(v5) = HIWORD(off_C00E4230);
        LOWORD(v5) = HIWORD((*off_C00E4230)[9937]);
        v9 = v5;
        HIWORD(v5) = HIWORD(off_C00E4230);
        LOWORD(v5) = (*off_C00E4230)[9938];
        v7 = v5;
        HIWORD(v5) = HIWORD(off_C00E4230);
        LOWORD(v5) = HIWORD((*off_C00E4230)[9937]);
        sub_C0183630(v5, v12, v7, v9, v11);
        LOWORD((*off_C00E4230)[9939]) = v12;
        LOWORD((*off_C00E4230)[9940]) = 255;
        BYTE1((*off_C00E4230)[9931]) = -1;
        HIWORD((*off_C00E4230)[9938]) = v12;
        LOWORD(v1) = v12;
      }
    }
  }
  return v1;
}
int16_t sub_C01835A0(uint8_t *a1, int16_t a2)
{
  int16_t v3; 
  int16_t v4; 

  v4 = sub_C01839F0(a1, 0);
  if ( v4 == 255 )
    return 255;
  v3 = sub_C0183AC0(a1, 0);
  if ( v4 < a2 )
    return v4;
  if ( v3 <= a2 )
    return v4;
  return v3;
}
int sub_C0183630(int a1, int a2, int a3, int a4, char a5)
{
  int v5; 
  int v7; 
  char *v8; 

  LOWORD(a3) = sub_C0185D80(a3);
  if ( BYTE2((*off_C00E4230)[5877]) == 2 && (uint16_t)a3 != 0 )
  {
    sub_C0183780(a3, a1);
  }
  else if ( BYTE2((*off_C00E4230)[5877]) == 1 && (uint16_t)a3 != 0 )
  {
    v5 = sub_C019F040(a3);
    sub_C0183860(v5);
  }
  v8 = (char *)&(*off_C00E4230)[9990] + 2;
  v7 = sub_C01A60C0(a2);
  *v8 = (1 << a1) | 0x91;
  v8[1] = BYTE2(v7);
  v8[2] = a5 | ((unsigned int)(int16_t)v7 >> 7) & 7;
  v8[3] = v7 & 0x7F;
  v8[4] = a3;
  BYTE2((*off_C00E4230)[5912]) = a3;
  sub_C01A40D0(v8, 5);
  (*off_C00E4230)[1] = SHIWORD(v7) + ((int16_t)a3 << 8);
  return sub_C01A9718((*off_C00E4230)[0], 2, 1);
}
int sub_C0183780(int a1, uint8_t a2)
{
  int result; 
  int *v3; 
  int *v4; 
  int *v5; 
  bool v6; 

  v6 = HIBYTE((*off_C00E4230)[8829]) != 0
    || *((uint8_t *)&(*off_C00E4230)[4965] + 110 * BYTE1((*off_C00E4230)[5880])) != 1;
  if ( v6 || (result = a2, *((uint8_t *)&(*off_C00E4230)[9930] + a2 + 1) != 0) )
  {
    LOBYTE(a1) = sub_C019F040(a1);
    sub_C0183860(a1);
    sub_C019ED10(a1);
    v3 = (int *)off_C00E4230;
    LOBYTE(v3) = HIBYTE((*off_C00E4230)[5888]);
    v5 = v3;
    v4 = (int *)off_C00E4230;
    LOBYTE(v4) = BYTE1((*off_C00E4230)[5912]);
    return sub_C019EFA0(v4, v5);
  }
  return result;
}
char sub_C0183860(char a1)
{
  HIBYTE((*off_C00E4230)[5888]) = a1;
  return a1;
}
int sub_C0183880(char a1, int16_t a2, ...)
{
  char *v3; 

  v3 = (char *)&(*off_C00E4230)[9990] + 2;
  BYTE2((*off_C00E4230)[9990]) = (1 << a1) | 0x80;
  sub_C01A40D0(v3, 1);
  (*off_C00E4230)[1] = a2;
  return sub_C01A9718((*off_C00E4230)[0], 2, 0);
}
int sub_C01838E0(uint8_t *a1, char a2)
{
  int result; 

  result = (uint16_t)(1 << (a2 & 0xF)) | *(int16_t *)(a1 + 2 * ((uint8_t)(a2 & 0x70) >> 4));
  *(uint16_t *)(a1 + 2 * ((uint8_t)(a2 & 0x70) >> 4)) = result;
  return result;
}
int sub_C0183940(uint8_t *a1, char a2)
{
  int result; 

  result = ~(uint16_t)(1 << (a2 & 0xF)) & *(int16_t *)(a1 + 2 * ((uint8_t)(a2 & 0x70) >> 4));
  *(uint16_t *)(a1 + 2 * ((uint8_t)(a2 & 0x70) >> 4)) = result;
  return result;
}
int sub_C01839A0(uint8_t *a1, char a2)
{
  return (uint16_t)(1 << (a2 & 0xF)) & *(int16_t *)(a1 + 2 * ((uint8_t)(a2 & 0x70) >> 4));
}
int16_t sub_C01839F0(uint8_t *a1, int16_t a2)
{
  uint16_t v3; 
  int16_t v4; 
  int16_t v5; 
  int16_t v6; 

  v5 = 7;
  v6 = 0;
  while ( v5 >= 0 )
  {
    if ( *(uint16_t *)(a1 + 2 * v5) != 0 )
    {
      v4 = 15;
      v3 = 0x8000;
      while ( v4 >= 0 )
      {
        if ( (*(uint16_t *)(a1 + 2 * v5) & v3) != 0 )
        {
          if ( a2 == v6 )
            return v4 + 16 * v5;
          ++v6;
        }
        --v4;
        v3 >>= 1;
      }
    }
    --v5;
  }
  return 255;
}
int16_t sub_C0183AC0(uint8_t *a1, int16_t a2)
{
  int16_t v3; 
  int16_t v4; 
  int16_t v5; 
  int16_t v6; 

  v5 = 0;
  v6 = 0;
  while ( v5 <= 7 )
  {
    if ( *(uint16_t *)(a1 + 2 * v5) != 0 )
    {
      v4 = 0;
      v3 = 1;
      while ( v4 <= 15 )
      {
        if ( (*(uint16_t *)(a1 + 2 * v5) & (uint16_t)v3) != 0 )
        {
          if ( a2 == v6 )
            return v4 + 16 * v5;
          ++v6;
        }
        ++v4;
        v3 *= 2;
      }
    }
    ++v5;
  }
  return 255;
}
char sub_C0183B90()
{
  char result; 

  LOBYTE((*off_C00E4230)[9931]) = 0;
  result = (*off_C00E4230)[9931];
  HIBYTE((*off_C00E4230)[9930]) = result;
  return result;
}
int *sub_C0183BC0(int a1)
{
  int *result; 

  if ( HIBYTE((*off_C00E4230)[8829]) != 0 && HIBYTE((*off_C00E4230)[8829]) != 1 )
  {
    sub_C0183C60(0, a1);
    sub_C0183C60(1, a1);
  }
  else
  {
    sub_C0183C60(0, a1);
  }
  result = (int *)off_C00E4230;
  if ( BYTE2((*off_C00E4230)[8832]) == 1 )
  {
    result = (int *)off_C00E4230;
    if ( BYTE1((*off_C00E4230)[5904]) <= 0x3Fu )
      return (int *)sub_C0182510();
  }
  return result;
}
int sub_C0183C60(uint8_t a1, char a2)
{
  int result; 

  result = a1;
  if ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      result = (int)off_C00E4230;
      if ( BYTE2((*off_C00E4230)[8832]) == 1 )
      {
        if ( a2 <= 63 )
        {
          LOBYTE((*off_C00E4230)[9931]) = 0;
          return sub_C0183D40(1);
        }
        else
        {
          result = (int)off_C00E4230;
          LOBYTE((*off_C00E4230)[9931]) = 1;
        }
      }
    }
  }
  else
  {
    result = (int)off_C00E4230;
    if ( BYTE2((*off_C00E4230)[8832]) == 1 )
    {
      if ( a2 <= 63 )
      {
        HIBYTE((*off_C00E4230)[9930]) = 0;
        return sub_C0183D40(0);
      }
      else
      {
        result = (int)off_C00E4230;
        HIBYTE((*off_C00E4230)[9930]) = 1;
      }
    }
  }
  return result;
}
int sub_C0183D40(uint8_t a1)
{
  int result; 
  int v2; 

  result = a1;
  if ( a1 == 0 )
  {
    result = (int)off_C00E4230;
    if ( HIBYTE((*off_C00E4230)[8829]) <= 1u )
    {
      HIWORD(v2) = HIWORD(off_C00E4230);
      LOWORD(v2) = HIWORD((*off_C00E4230)[9937]);
      return sub_C0183DD0((char *)&(*off_C00E4230)[9932] + 2, v2);
    }
  }
  return result;
}
int *sub_C0183DD0(uint8_t *a1, char a2)
{
  int *result; 

  result = (int *)off_C00E4230;
  if ( BYTE1((*off_C00E4230)[9931]) != 255 )
  {
    if ( (uint16_t)sub_C01839A0(a1, BYTE1((*off_C00E4230)[9931])) == 0 )
      sub_C0183880(a2, BYTE1((*off_C00E4230)[9931]));
    result = (int *)off_C00E4230;
    BYTE1((*off_C00E4230)[9931]) = -1;
  }
  return result;
}
char sub_C0183E50()
{
  if ( *((uint8_t *)&(*off_C00E4230)[4965] + 110 * BYTE1((*off_C00E4230)[5880])) != 0 )
    return 32;
  else
    return 0;
}
int sub_C0183EB0()
{
  int *v0; 
  int v1; 
  int *v2; 
  int *v3; 
  int v5; 
  int16_t i; 
  int16_t j; 
  int16_t v8; 
  int16_t k; 
  int16_t m; 
  int16_t n; 
  int16_t ii; 
  int16_t jj; 
  int16_t kk; 
  char *v15; 

  if ( BYTE1((*off_C00E4230)[9259]) < 0x60u )
  {
    v15 = (char *)&(*off_C00E4230)[5888] + 1;
    switch ( BYTE1((*off_C00E4230)[9259]) )
    {
      case 0:
        LOWORD(v5) = 0;
        while ( (int16_t)v5 < 16 )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * (int16_t)v5) == ((*off_C00E4230)[9259] & 0xF) )
          {
            if ( BYTE1((*off_C00E4230)[5880]) == (int16_t)v5 )
            {
              if ( *((uint8_t *)&(*off_C00E4230)[4955] + 110 * (int16_t)v5 + 1) != 0 )
              {
                v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
                sub_C017DE80(BYTE2((*off_C00E4230)[9259]), 1, v5, 0);
                if ( BYTE2((*off_C00E4230)[9259]) == 127 )
                  sub_C017DE80(1, 7, v5, 0);
                else
                  sub_C017DE80(0, 7, v5, 0);
              }
            }
            else if ( *((uint8_t *)&(*off_C00E4230)[4955] + 110 * (int16_t)v5 + 1) != 0 )
            {
              sub_C017DCE0(BYTE2((*off_C00E4230)[9259]), 1, (uint8_t)v5, 0);
              if ( BYTE2((*off_C00E4230)[9259]) == 127 )
                sub_C017DCE0(1, 7, (uint8_t)v5, 0);
              else
                sub_C017DCE0(0, 7, (uint8_t)v5, 0);
            }
          }
          LOWORD(v5) = v5 + 1;
        }
        return sub_C01831A0();
      case 1:
        if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880])) == ((*off_C00E4230)[9259] & 0xF)
          && *((uint8_t *)&(*off_C00E4230)[4953] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) != 0 )
        {
          v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
        }
        return sub_C01831A0();
      case 2:
        if ( BYTE1((*off_C00E4230)[5876]) != 0 )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880])) == ((*off_C00E4230)[9259] & 0xF)
            && *((uint8_t *)&(*off_C00E4230)[4954] + 110 * BYTE1((*off_C00E4230)[5880])) != 0 )
          {
            if ( BYTE1((*off_C00E4230)[5503]) != 0 || BYTE2((*off_C00E4230)[5877]) != 0 )
              LOBYTE((*off_C00E4230)[5891]) = BYTE2((*off_C00E4230)[9259]);
            v15[2] = BYTE2((*off_C00E4230)[9259]);
            LOWORD((*off_C00E4230)[5960]) |= 4u;
          }
        }
        else if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880])) == ((*off_C00E4230)[9259] & 0xF)
               && BYTE2((*off_C00E4230)[5877]) == 0 )
        {
          v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
        }
        return sub_C01831A0();
      case 5:
        LOWORD(v5) = 0;
        while ( (int16_t)v5 < 16 )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * (int16_t)v5) == ((*off_C00E4230)[9259] & 0xF) )
          {
            if ( BYTE1((*off_C00E4230)[5880]) == (int16_t)v5 )
            {
              v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
              sub_C017DE80(BYTE2((*off_C00E4230)[9259]), 97, v5, 0);
            }
            else
            {
              sub_C017DCE0(BYTE2((*off_C00E4230)[9259]), 97, (uint8_t)v5, 0);
            }
          }
          LOWORD(v5) = v5 + 1;
        }
        return sub_C01831A0();
      case 6:
        for ( i = 0; i < 16; ++i )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * i) == ((*off_C00E4230)[9259] & 0xF) )
          {
            if ( BYTE1((*off_C00E4230)[5880]) == i )
              v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
            v0 = (int *)off_C00E4230;
            LOBYTE(v0) = BYTE2((*off_C00E4230)[9259]);
            sub_C01A1E60(v0, i);
          }
        }
        return sub_C01831A0();
      case 7:
        for ( j = 0; j < 16; ++j )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * j) == ((*off_C00E4230)[9259] & 0xF) )
          {
            if ( BYTE1((*off_C00E4230)[5880]) == j )
            {
              if ( *((uint8_t *)&(*off_C00E4230)[4953] + 110 * j + 2) != 0 )
              {
                v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
                sub_C017DCE0(BYTE2((*off_C00E4230)[9259]), 11, j, 0);
              }
            }
            else if ( *((uint8_t *)&(*off_C00E4230)[4953] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) != 0 )
            {
              sub_C017DCE0(BYTE2((*off_C00E4230)[9259]), 11, j, 0);
            }
          }
        }
        return sub_C01831A0();
      case 0xA:
        v8 = 0;
        break;
      case 0xB:
        if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880])) == ((*off_C00E4230)[9259] & 0xF)
          && *((uint8_t *)&(*off_C00E4230)[4954] + 110 * BYTE1((*off_C00E4230)[5880])) != 0 )
        {
          if ( BYTE1((*off_C00E4230)[5503]) == 0 && BYTE2((*off_C00E4230)[5877]) == 0 )
            HIBYTE((*off_C00E4230)[5888]) = BYTE2((*off_C00E4230)[9259]);
          v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
          LOWORD((*off_C00E4230)[5960]) |= 4u;
        }
        return sub_C01831A0();
      case 0x20:
        LOWORD(v5) = 0;
        while ( (int16_t)v5 < 16 )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * (int16_t)v5) == ((*off_C00E4230)[9259] & 0xF) )
          {
            if ( BYTE1((*off_C00E4230)[5880]) == (int16_t)v5 )
            {
              if ( *((uint8_t *)&(*off_C00E4230)[4955] + 110 * (int16_t)v5 + 1) != 0 )
              {
                v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
                sub_C017DE80(BYTE2((*off_C00E4230)[9259]), 2, v5, 0);
              }
            }
            else if ( *((uint8_t *)&(*off_C00E4230)[4955] + 110 * (int16_t)v5 + 1) != 0 )
            {
              sub_C017DCE0(BYTE2((*off_C00E4230)[9259]), 2, (uint8_t)v5, 0);
            }
          }
          LOWORD(v5) = v5 + 1;
        }
        return sub_C01831A0();
      case 0x40:
        if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880])) == ((*off_C00E4230)[9259] & 0xF)
          && *((uint8_t *)&(*off_C00E4230)[4954] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) != 0 )
        {
          v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
          v1 = (int)v15;
          LOBYTE(v1) = v15[64];
          sub_C0183BC0(v1);
        }
        return sub_C01831A0();
      case 0x41:
        LOWORD(v5) = 0;
        while ( (int16_t)v5 < 16 )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * (int16_t)v5) == ((*off_C00E4230)[9259] & 0xF) )
          {
            if ( BYTE1((*off_C00E4230)[5880]) == (int16_t)v5 )
            {
              if ( *((uint8_t *)&(*off_C00E4230)[4954] + 110 * (int16_t)v5 + 2) != 0 )
              {
                v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
                if ( BYTE2((*off_C00E4230)[9259]) > 0x3Fu )
                  sub_C017DE80(1, 96, v5, 0);
                else
                  sub_C017DE80(0, 96, v5, 0);
              }
            }
            else if ( *((uint8_t *)&(*off_C00E4230)[4954] + 110 * (int16_t)v5 + 2) != 0 )
            {
              if ( BYTE2((*off_C00E4230)[9259]) > 0x3Fu )
                sub_C017DCE0(1, 96, (int16_t)v5, 0);
              else
                sub_C017DCE0(0, 96, (int16_t)v5, 0);
            }
          }
          LOWORD(v5) = v5 + 1;
        }
        return sub_C01831A0();
      case 0x42:
        if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880])) == ((*off_C00E4230)[9259] & 0xF)
          && *((uint8_t *)&(*off_C00E4230)[4954] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) != 0 )
        {
          v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
        }
        return sub_C01831A0();
      case 0x43:
        if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880])) == ((*off_C00E4230)[9259] & 0xF)
          && *((uint8_t *)&(*off_C00E4230)[4955] + 110 * BYTE1((*off_C00E4230)[5880])) != 0 )
        {
          v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
        }
        return sub_C01831A0();
      case 0x47:
        LOWORD(v5) = 0;
        while ( (int16_t)v5 < 16 )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * (int16_t)v5) == ((*off_C00E4230)[9259] & 0xF) )
          {
            if ( BYTE1((*off_C00E4230)[5880]) == (int16_t)v5 )
            {
              v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
              sub_C017DE80(BYTE2((*off_C00E4230)[9259]) - 64, 25, v5, 0);
            }
            else
            {
              sub_C017DCE0(BYTE2((*off_C00E4230)[9259]) - 64, 25, (uint8_t)v5, 0);
            }
          }
          LOWORD(v5) = v5 + 1;
        }
        return sub_C01831A0();
      case 0x48:
        LOWORD(v5) = 0;
        while ( (int16_t)v5 < 16 )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * (int16_t)v5) == ((*off_C00E4230)[9259] & 0xF) )
          {
            if ( BYTE1((*off_C00E4230)[5880]) == (int16_t)v5 )
            {
              v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
              sub_C017DE80(BYTE2((*off_C00E4230)[9259]) - 64, 28, v5, 0);
            }
            else
            {
              sub_C017DCE0(BYTE2((*off_C00E4230)[9259]) - 64, 28, (uint8_t)v5, 0);
            }
          }
          LOWORD(v5) = v5 + 1;
        }
        return sub_C01831A0();
      case 0x49:
        LOWORD(v5) = 0;
        while ( (int16_t)v5 < 16 )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * (int16_t)v5) == ((*off_C00E4230)[9259] & 0xF) )
          {
            if ( BYTE1((*off_C00E4230)[5880]) == (int16_t)v5 )
            {
              v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
              sub_C017DE80(BYTE2((*off_C00E4230)[9259]) - 64, 26, v5, 0);
            }
            else
            {
              sub_C017DCE0(BYTE2((*off_C00E4230)[9259]) - 64, 26, (uint8_t)v5, 0);
            }
          }
          LOWORD(v5) = v5 + 1;
        }
        return sub_C01831A0();
      case 0x4A:
        LOWORD(v5) = 0;
        while ( (int16_t)v5 < 16 )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * (int16_t)v5) == ((*off_C00E4230)[9259] & 0xF) )
          {
            if ( BYTE1((*off_C00E4230)[5880]) == (int16_t)v5 )
            {
              v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
              sub_C017DE80(BYTE2((*off_C00E4230)[9259]) - 64, 24, v5, 0);
            }
            else
            {
              sub_C017DCE0(BYTE2((*off_C00E4230)[9259]) - 64, 24, (uint8_t)v5, 0);
            }
          }
          LOWORD(v5) = v5 + 1;
        }
        return sub_C01831A0();
      case 0x5B:
        LOWORD(v5) = 0;
        while ( (int16_t)v5 < 16 )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * (int16_t)v5) == ((*off_C00E4230)[9259] & 0xF) )
          {
            if ( BYTE1((*off_C00E4230)[5880]) == (int16_t)v5 )
            {
              v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
              sub_C017DE80(BYTE2((*off_C00E4230)[9259]), 19, v5, 0);
            }
            else
            {
              sub_C017DE80(BYTE2((*off_C00E4230)[9259]), 19, v5, 0);
            }
          }
          LOWORD(v5) = v5 + 1;
        }
        return sub_C01831A0();
      case 0x5D:
        LOWORD(v5) = 0;
        while ( (int16_t)v5 < 16 )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * (int16_t)v5) == ((*off_C00E4230)[9259] & 0xF) )
          {
            if ( BYTE1((*off_C00E4230)[5880]) == (int16_t)v5 )
            {
              v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
              sub_C017DE80(BYTE2((*off_C00E4230)[9259]), 18, v5, 0);
            }
            else
            {
              sub_C017DCE0(BYTE2((*off_C00E4230)[9259]), 18, (uint8_t)v5, 0);
            }
          }
          LOWORD(v5) = v5 + 1;
        }
        return sub_C01831A0();
      case 0x5E:
        LOWORD(v5) = 0;
        while ( (int16_t)v5 < 16 )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * (int16_t)v5) == ((*off_C00E4230)[9259] & 0xF) )
          {
            if ( BYTE1((*off_C00E4230)[5880]) == (int16_t)v5 )
            {
              v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
              sub_C017DE80(BYTE2((*off_C00E4230)[9259]), 20, v5, 0);
            }
            else
            {
              sub_C017DE80(BYTE2((*off_C00E4230)[9259]), 20, v5, 0);
            }
          }
          LOWORD(v5) = v5 + 1;
        }
        return sub_C01831A0();
      default:
        if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880])) == ((*off_C00E4230)[9259] & 0xF) )
          v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
        return sub_C01831A0();
    }
    while ( 1 )
    {
      if ( v8 >= 16 )
        return sub_C01831A0();
      if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * v8) == ((*off_C00E4230)[9259] & 0xF) )
      {
        if ( BYTE1((*off_C00E4230)[5880]) == v8 )
        {
          if ( *((uint8_t *)&(*off_C00E4230)[4953] + 110 * v8 + 3) != 0 )
          {
            v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
            if ( BYTE2((*off_C00E4230)[9259]) == 0 )
              goto LABEL_71;
            sub_C017DCE0(BYTE2((*off_C00E4230)[9259]) - 64, 14, v8, 0);
          }
        }
        else if ( *((uint8_t *)&(*off_C00E4230)[4953] + 110 * v8 + 3) != 0 )
        {
          v15[BYTE1((*off_C00E4230)[9259])] = BYTE2((*off_C00E4230)[9259]);
          if ( BYTE2((*off_C00E4230)[9259]) == 0 )
          {
LABEL_71:
            sub_C017DCE0(-63, 14, v8, 0);
            goto LABEL_65;
          }
          sub_C017DCE0(BYTE2((*off_C00E4230)[9259]) - 64, 14, v8, 0);
        }
      }
LABEL_65:
      ++v8;
    }
  }
  switch ( BYTE1((*off_C00E4230)[9259]) )
  {
    case '`':
    case 'a':
      for ( k = 0; k < 16; ++k )
      {
        if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * k) == ((*off_C00E4230)[9259] & 0xF) )
        {
          v2 = (int *)off_C00E4230;
          LOBYTE(v2) = BYTE1((*off_C00E4230)[9259]);
          sub_C01A27E0(v2, k);
        }
      }
      break;
    case 'b':
      for ( m = 0; m < 16; ++m )
      {
        if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * m) == ((*off_C00E4230)[9259] & 0xF)
          && *((uint8_t *)&(*off_C00E4230)[4953] + 110 * m) != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[8861] + m) = BYTE2((*off_C00E4230)[9259]);
          sub_C01A2F30(m);
        }
      }
      break;
    case 'c':
      for ( n = 0; n < 16; ++n )
      {
        if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * n) == ((*off_C00E4230)[9259] & 0xF)
          && *((uint8_t *)&(*off_C00E4230)[4953] + 110 * n) != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[8865] + n) = BYTE2((*off_C00E4230)[9259]);
          sub_C01A2FA0(n);
        }
      }
      break;
    case 'd':
      for ( ii = 0; ii < 16; ++ii )
      {
        if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * ii) == ((*off_C00E4230)[9259] & 0xF)
          && *((uint8_t *)&(*off_C00E4230)[4952] + 110 * ii + 3) != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[8869] + ii) = BYTE2((*off_C00E4230)[9259]);
          sub_C01A3010(ii);
        }
      }
      break;
    case 'e':
      for ( jj = 0; jj < 16; ++jj )
      {
        if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * jj) == ((*off_C00E4230)[9259] & 0xF)
          && *((uint8_t *)&(*off_C00E4230)[4952] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) != 0 )
        {
          *((uint8_t *)&(*off_C00E4230)[8873] + jj) = BYTE2((*off_C00E4230)[9259]);
          sub_C01A3080(jj);
        }
      }
      break;
    case 'x':
      if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880])) == ((*off_C00E4230)[9259] & 0xF) )
        sub_C0185E50();
      break;
    case 'y':
      if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880])) == ((*off_C00E4230)[9259] & 0xF) )
        sub_C0185EA0((int *)off_C00E4230);
      break;
    case '{':
      if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880])) == ((*off_C00E4230)[9259] & 0xF) )
        sub_C0185F20();
      break;
    case '|':
      if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880])) == ((*off_C00E4230)[9259] & 0xF) )
        sub_C0185FC0();
      break;
    case '}':
      if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880])) == ((*off_C00E4230)[9259] & 0xF) )
        sub_C0185FD0();
      break;
    case '~':
      LOWORD(v5) = 0;
      while ( (int16_t)v5 < 16 )
      {
        if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * (int16_t)v5) == ((*off_C00E4230)[9259] & 0xF) )
        {
          if ( BYTE1((*off_C00E4230)[5880]) == (int16_t)v5 )
          {
            if ( BYTE2((*off_C00E4230)[9259]) <= 0x10u )
            {
              sub_C017DE80(0, 5, v5, 0);
              sub_C0174360();
              sub_C0182450();
            }
          }
          else if ( BYTE2((*off_C00E4230)[9259]) <= 0x10u )
          {
            sub_C017DCE0(0, 5, (int16_t)v5, 0);
          }
        }
        LOWORD(v5) = v5 + 1;
      }
      break;
    case '\x7F':
      for ( kk = 0; kk < 16; ++kk )
      {
        if ( *((uint8_t *)&(*off_C00E4230)[4942] + 110 * kk) == ((*off_C00E4230)[9259] & 0xF) )
        {
          if ( BYTE1((*off_C00E4230)[5880]) == kk )
          {
            if ( BYTE2((*off_C00E4230)[9259]) == 0 )
            {
              v3 = (int *)off_C00E4230;
              LOBYTE(v3) = BYTE1((*off_C00E4230)[5880]);
              sub_C017DE80(1, 5, (int)v3, 0);
              sub_C0174360();
              sub_C0182450();
            }
          }
          else if ( BYTE2((*off_C00E4230)[9259]) == 0 )
          {
            sub_C017DCE0(1, 5, BYTE1((*off_C00E4230)[5880]), 0);
          }
        }
      }
      break;
    default:
      return sub_C01831A0();
  }
  return sub_C01831A0();
}
int *sub_C0185AD0()
{
  int *result; 
  int *v1; 
  int *v2; 
  int *v3; 

  BYTE1((*off_C00E4230)[5912]) = BYTE2((*off_C00E4230)[9259]);
  result = (int *)off_C00E4230;
  if ( BYTE2((*off_C00E4230)[5877]) == 2 )
  {
    v1 = (int *)off_C00E4230;
    LOBYTE(v1) = HIBYTE((*off_C00E4230)[5888]);
    v3 = v1;
    v2 = (int *)off_C00E4230;
    LOBYTE(v2) = BYTE1((*off_C00E4230)[5912]);
    result = (int *)sub_C019EFA0(v2, v3);
  }
  sub_C01830E0();
  return result;
}
char sub_C0185B40()
{
  char result; 
  char *v1; 

  v1 = (char *)&(*off_C00E4230)[5888] + 1;
  if ( BYTE2((*off_C00E4230)[5962]) != 0 && BYTE1((*off_C00E4230)[5877]) != 0 && LOWORD((*off_C00E4230)[9260]) != 1 )
  {
    BYTE2((*off_C00E4230)[8828]) = byte_C00F4660[BYTE2((*off_C00E4230)[9259])];
    result = (*off_C00E4230)[9259];
    BYTE1((*off_C00E4230)[8829]) = result;
  }
  else
  {
    HIBYTE((*off_C00E4230)[9991]) = (*off_C00E4230)[9260];
    LOBYTE((*off_C00E4230)[9992]) = BYTE2((*off_C00E4230)[9259]);
    v1[99] = BYTE1((*off_C00E4230)[9259]);
    result = BYTE2((*off_C00E4230)[9259]);
    v1[98] = result;
  }
  return result;
}
int16_t sub_C0185C30(uint8_t *a1, int16_t a2)
{
  LOBYTE((*off_C00E4230)[9259]) = *a1;
  BYTE1((*off_C00E4230)[9259]) = a1[1];
  BYTE2((*off_C00E4230)[9259]) = a1[2];
  LOWORD((*off_C00E4230)[9260]) = a2;
  sub_C01830E0();
  return a2;
}
int16_t sub_C0185C90(uint8_t *a1, int16_t a2)
{
  LOBYTE((*off_C00E4230)[9259]) = *a1;
  BYTE1((*off_C00E4230)[9259]) = 0;
  BYTE2((*off_C00E4230)[9259]) = a1[1];
  LOWORD((*off_C00E4230)[9260]) = a2;
  sub_C01830E0();
  return a2;
}
int16_t sub_C0185CE0(uint8_t a1)
{
  if ( *((uint8_t *)&(*off_C00E4230)[4944] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) > (unsigned int)a1
    || *((uint8_t *)&(*off_C00E4230)[4945] + 110 * BYTE1((*off_C00E4230)[5880])) < (unsigned int)a1 )
  {
    return -1;
  }
  else
  {
    return 0;
  }
}
int16_t sub_C0185D80(int16_t a1)
{
  int16_t v2; 

  v2 = a1 * *((uint8_t *)&(*off_C00E4230)[4944] + 110 * BYTE1((*off_C00E4230)[5880])) / 64
     + 2 * *((uint8_t *)&(*off_C00E4230)[4944] + 110 * BYTE1((*off_C00E4230)[5880]) + 1)
     - 128;
  if ( v2 <= 0 )
    return 1;
  if ( v2 >= 128 )
    return 127;
  return v2;
}
char sub_C0185E50()
{
  char result; 
  char v1; 

  result = (char)off_C00E4230;
  if ( BYTE2((*off_C00E4230)[9259]) == 0 )
  {
    v1 = HIBYTE((*off_C00E4230)[9930]);
    sub_C0182450();
    HIBYTE((*off_C00E4230)[9930]) = v1;
    return v1;
  }
  return result;
}
int *sub_C0185EA0()
{
  int *result; 
  int v1; 
  int *v2; 

  result = (int *)off_C00E4230;
  if ( BYTE2((*off_C00E4230)[9259]) == 0 )
  {
    v1 = sub_C017CCA0(0x40u);
    sub_C01A1CC0(v1);
    if ( BYTE1((*off_C00E4230)[5880]) < 0x10u )
      *((uint8_t *)&(*off_C00E4230)[4965] + 110 * BYTE1((*off_C00E4230)[5880])) = 0;
    v2 = (int *)off_C00E4230;
    LOBYTE(v2) = BYTE1((*off_C00E4230)[5904]);
    return sub_C0183BC0((int)v2);
  }
  return result;
}
int *sub_C0185F20()
{
  int *result; 

  result = (int *)off_C00E4230;
  if ( BYTE2((*off_C00E4230)[9259]) == 0 )
    return (int *)sub_C0185F50();
  return result;
}
int sub_C0185F50()
{
  int result; 

  result = SLOWORD((*off_C00E4230)[9939]);
  if ( result != 255 )
  {
    result = (int)off_C00E4230;
    if ( HIBYTE((*off_C00E4230)[9930]) == 0 )
      return sub_C0183880(HIWORD((*off_C00E4230)[9939]), (*off_C00E4230)[9939]);
  }
  return result;
}
int *sub_C0185FC0()
{
  return sub_C0185F20();
}
int *sub_C0185FD0()
{
  return sub_C0185F20();
}
int sub_C0185FE0(uint8_t a1)
{
  int result; 

  result = a1;
  if ( a1 == 1 )
    sub_C0186040();
  if ( a1 == 2 )
    sub_C01860A0();
  return result;
}
int sub_C0186040()
{
  sub_C018CF70();
  LOBYTE((*off_C00E4230)[9925]) = (*off_C00E4230)[6326];
  sub_C019EAD0(dword_C00F2170, 0x400000, 0);
  sub_C01A4690(2);
  sub_C01A6880(1);

  return 0;
}
int sub_C01860A0()
{
  sub_C018CF70();
  sub_C019EAD0(dword_C00F2170, 0x400000, 0);
  sub_C01A6880(0);

  return 0;
}
int sub_C01860E0()
{
  LOBYTE((*off_C00E4230)[9926]) = 0;
  return 0;
}
int sub_C0186110(uint8_t a1, int a2)
{
  int v2; 
  int v4; 

  if ( a2 - 128 <= 0xFFFF )
  {
    v2 = a2 - 128;
    if ( a2 - 128 <= 0 )
      v2 = 0;
    v4 = v2;
  }
  else
  {
    v4 = 0xFFFF;
  }
  sub_C019A350(4194368, (v4 & 1) << 14);
  sub_C019A350(4194370, (v4 >> 1) & 0x7FFF);
  return sub_C019A350(4194310, *((uint8_t *)&(*off_C00E4230)[6326] + a1 + 3) | 0xA200);
}
int sub_C01861C0(int a1, uint8_t a2)
{
  unsigned int v3; 

  (*off_C00E4230)[9921] = pvl_guest_ptr(&(*off_C00E4230)[3 * a2 + 8877]);
  LOBYTE((*off_C00E4230)[9922]) = *((uint8_t *)&(*off_C00E4230)[9084] + a2);
  BYTE1((*off_C00E4230)[9922]) = byte_C00E7AE0[8 * LOBYTE((*off_C00E4230)[9922])];
  BYTE2((*off_C00E4230)[9922]) = byte_C00E7AE1[8 * LOBYTE((*off_C00E4230)[9922])];
  HIBYTE((*off_C00E4230)[9922]) = byte_C00E7AE2[8 * LOBYTE((*off_C00E4230)[9922])];
  HIWORD((*off_C00E4230)[9923]) = word_C00E7AE4[4 * LOBYTE((*off_C00E4230)[9922])];
  LOWORD((*off_C00E4230)[9923]) = word_C00E7AE6[4 * LOBYTE((*off_C00E4230)[9922])];
  v3 = LOBYTE((*off_C00E4230)[9922]);
  if ( v3 <= 0xE )
  {
    switch ( byte_C018638E[v3] )
    {
      case 0:
        (*off_C00E4230)[9924] = (int)pvl_low_function_thunk((void *)&sub_C0187060);
        return sub_C01863B0(a1);
      case 1:
        (*off_C00E4230)[9924] = (int)pvl_low_function_thunk((void *)&sub_C0187060);
        return sub_C01868C0(a1);
      case 2:
      case 4:
        (*off_C00E4230)[9924] = (int)pvl_low_function_thunk((void *)&sub_C0187220);
        return sub_C01863B0(a1);
      case 3:
      case 5:
        (*off_C00E4230)[9924] = (int)pvl_low_function_thunk((void *)&sub_C0187220);
        return sub_C01868C0(a1);
      case 6:
        return sub_C01876B0(0);
      default:
        abort();
    }
  }
  return sub_C01876B0(0);
}
int sub_C01863B0(int16_t a1)
{
  char *v2; 
  int16_t v3; 
  int16_t v4; 

  if ( ((*off_C00E4230)[9105] & 1) != 0 )
    return sub_C01866F0();
  if ( ((*off_C00E4230)[9105] & 2) != 0 )
    return sub_C01866F0();
  v3 = HIBYTE((*off_C00E4230)[9922]) + *(uint16_t *)PVL_T9921;
  if ( v3 > a1 )
    return sub_C01866F0();
  if ( v3 + BYTE2((*off_C00E4230)[9922]) > a1 )
    return sub_C0186580((char *)&(*off_C00E4230)[5500] + v3 + 3, 0);
  v4 = v3 + BYTE2((*off_C00E4230)[9922]) * (*(uint8_t *)(PVL_T9921 + 3) - 1);
  if ( v4 <= a1 )
    return sub_C0186580((char *)&(*off_C00E4230)[5500] + v4 + 3, 1);
  if ( (a1 - v3) % BYTE2((*off_C00E4230)[9922]) != 0 )
    v2 = (char *)&(*off_C00E4230)[5500] + a1 + 2;
  else
    v2 = (char *)&(*off_C00E4230)[5500] + a1 + 3;
  return sub_C0186580(v2, 2);
}
int sub_C0186550()
{
  return 0;
}
int sub_C0186580(char *a1, int16_t a2)
{
  uint8_t v3; 
  char v4; 
  int16_t v5; 
  int16_t v6; 
  int16_t v7; 
  char v8; 
  char v9; 
  uintptr_t v10;
  int16_t v11; 

  v11 = sub_C01873F0((char *)&(*off_C00E4230)[5500] + *(int16_t *)PVL_T9921 + 3);
  v8 = *a1;
  v5 = sub_C0187580(a1 + 1);
  if ( a2 != 0 )
  {
    v3 = a1[-BYTE2((*off_C00E4230)[9922])];
    v6 = sub_C0187580(&a1[-BYTE1((*off_C00E4230)[9922])]);
  }
  else
  {
    v6 = v5;
    v3 = 0;
  }
  v10 = ((uintptr_t (*)(int16_t, uint8_t, char, int16_t, int16_t, uintptr_t))pvl_fn_ptr((*off_C00E4230)[9924]))(
          v11,
          v3,
          v8,
          v6,
          v5,
          (uintptr_t)((uint8_t *)pvl_host_ptr(*(uint32_t *)(PVL_T9921 + 8)) + v3));
  v7 = v5;
  v4 = v8;
  if ( a2 == 1 )
  {
    v9 = 0x80;
  }
  else
  {
    v9 = a1[BYTE2((*off_C00E4230)[9922])];
    v5 = sub_C0187580(&a1[BYTE2((*off_C00E4230)[9922]) + 1]);
  }
  return ((uintptr_t (*)(int16_t, char, char, int16_t, int16_t, uintptr_t))pvl_fn_ptr((*off_C00E4230)[9924]))(v11, v4, v9, v7, v5, v10);
}
int sub_C01866F0()
{
  char *v1; 
  char *v2; 
  uint8_t *v3; 
  char v4; 
  uint8_t v5; 
  int16_t v6; 
  int16_t i; 
  int16_t v8; 
  int16_t v9; 
  char v10; 
  uint8_t v11; 
  char v12; 
  uintptr_t v13;
  int16_t v14; 

  v1 = (char *)&(*off_C00E4230)[5500] + *(int16_t *)PVL_T9921 + 3;
  v14 = sub_C01873F0(v1);
  v2 = &v1[HIBYTE((*off_C00E4230)[9922])];
  v4 = 0;
  v10 = *v2;
  if ( (uint8_t)*v2 >= 0x80u )
    v10 = 0x80;
  v6 = sub_C0187580(v2 + 1);
  v8 = v6;
  v13 = ((uintptr_t (*)(int16_t, char, char, int16_t, int16_t, uintptr_t))pvl_fn_ptr((*off_C00E4230)[9924]))(
          v14,
          v4,
          v10,
          v8,
          v6,
          (uintptr_t)pvl_host_ptr(*(uint32_t *)(PVL_T9921 + 8)));
  v3 = (uint8_t *)&v2[BYTE2((*off_C00E4230)[9922])];
  v5 = v10;
  v9 = v6;
  for ( i = 1; *(uint8_t *)(PVL_T9921 + 3) > i; ++i )
  {
    if ( *v3 >= (unsigned int)v5 && *v3 < 0x80u )
    {
      v11 = *v3;
      v6 = sub_C0187580(v3 + 1);
      v13 = ((uintptr_t (*)(int16_t, uint8_t, uint8_t, int16_t, int16_t, uintptr_t))pvl_fn_ptr((*off_C00E4230)[9924]))(
              v14,
              v5,
              v11,
              v9,
              v6,
              v13);
      v5 = v11;
      v9 = v6;
    }
    v3 += BYTE2((*off_C00E4230)[9922]);
  }
  v12 = 0x80;
  return ((uintptr_t (*)(int16_t, uint8_t, char, int16_t, int16_t, uintptr_t))pvl_fn_ptr((*off_C00E4230)[9924]))(
           v14,
           v5,
           v12,
           v9,
           v6,
           v13);
}
int sub_C01868C0(int16_t a1)
{
  char *v2; 
  int16_t v3; 
  int16_t v4; 
  int16_t v5; 

  if ( ((*off_C00E4230)[9105] & 1) != 0 )
    return sub_C0186D70();
  if ( ((*off_C00E4230)[9105] & 2) != 0 )
    return sub_C0186D70();
  v4 = HIBYTE((*off_C00E4230)[9922]) + *(uint16_t *)PVL_T9921;
  if ( a1 < v4 )
    return sub_C0186D70();
  if ( v4 + BYTE2((*off_C00E4230)[9922]) > a1 )
    return sub_C0186AC0((char *)&(*off_C00E4230)[5500] + *(int16_t *)PVL_T9921 + 3, 0);
  v5 = v4 + BYTE2((*off_C00E4230)[9922]) * (*(uint8_t *)(PVL_T9921 + 3) - 1);
  if ( a1 >= v5 )
    return sub_C0186AC0((char *)&(*off_C00E4230)[5500] + v5 + 3, 1);
  v3 = (a1 - v4) % BYTE2((*off_C00E4230)[9922]);
  if ( v3 == 1 )
    return sub_C0186AC0((char *)&(*off_C00E4230)[5500] + a1 + 2, 2);
  if ( BYTE1((*off_C00E4230)[9922]) + 1 == v3 )
    v2 = (char *)&(*off_C00E4230)[5500] + a1 - BYTE1((*off_C00E4230)[9922]) + 2;
  else
    v2 = (char *)&(*off_C00E4230)[5500] + a1 + 3;
  return sub_C0186AC0(v2, 2);
}
int sub_C0186AC0(char *a1, int16_t a2)
{
  uint8_t v3; 
  char v4; 
  int16_t v5; 
  int16_t v6; 
  uintptr_t v7;
  uintptr_t v8;
  int16_t v9; 
  int16_t v10; 
  uintptr_t v11;
  uintptr_t v12;
  char v13; 
  char v14; 
  int16_t v15; 
  int16_t v16; 
  int16_t v17; 
  int16_t v18; 

  v6 = sub_C01873F0((char *)&(*off_C00E4230)[5500] + *(int16_t *)PVL_T9921 + 3);
  v10 = sub_C01873F0((char *)&(*off_C00E4230)[5500] + BYTE1((*off_C00E4230)[9922])
                                                    + *(int16_t *)PVL_T9921
                                                    + 3);
  v13 = *a1;
  v5 = sub_C0187580(a1 + 1);
  v9 = sub_C0187580(&a1[BYTE1((*off_C00E4230)[9922]) + 1]);
  if ( a2 != 0 )
  {
    v3 = a1[-BYTE2((*off_C00E4230)[9922])];
    v15 = sub_C0187580(&a1[-BYTE2((*off_C00E4230)[9922]) + 1]);
    v17 = sub_C0187580(&a1[-BYTE1((*off_C00E4230)[9922])]);
  }
  else
  {
    v15 = v5;
    v17 = v9;
    v3 = 0;
  }
  v7 = (uintptr_t)pvl_host_ptr(*(uint32_t *)(PVL_T9921 + 8)) + v3;
  if ( LOBYTE((*off_C00E4230)[9922]) < 8u )
    v11 = v7 + 128;
  else
    v11 = v7 + 256;
  v8 = ((uintptr_t (*)(int16_t, uint8_t, char, int16_t, int16_t, uintptr_t))pvl_fn_ptr((*off_C00E4230)[9924]))(
         v6,
         v3,
         v13,
         v15,
         v5,
         v7);
  v12 = ((uintptr_t (*)(int16_t, uint8_t, char, int16_t, int16_t, uintptr_t))pvl_fn_ptr((*off_C00E4230)[9924]))(
          v10,
          v3,
          v13,
          v17,
          v9,
          v11);
  v16 = v5;
  v18 = v9;
  v4 = v13;
  if ( a2 == 1 )
  {
    v14 = 0x80;
  }
  else
  {
    v14 = a1[BYTE2((*off_C00E4230)[9922])];
    v5 = sub_C0187580(&a1[BYTE2((*off_C00E4230)[9922]) + 1]);
    v9 = sub_C0187580(&a1[BYTE2((*off_C00E4230)[9922]) + 1 + BYTE1((*off_C00E4230)[9922])]);
  }
  ((void (*)(int16_t, char, char, int16_t, int16_t, uintptr_t))pvl_fn_ptr((*off_C00E4230)[9924]))(v6, v4, v14, v16, v5, v8);
  return ((uintptr_t (*)(int16_t, char, char, int16_t, int16_t, uintptr_t))pvl_fn_ptr((*off_C00E4230)[9924]))(
           v10,
           v4,
           v14,
           v18,
           v9,
           v12);
}
int sub_C0186D70()
{
  char *v1; 
  char *v2; 
  uint8_t *v3; 
  int16_t v4; 
  int16_t v5; 
  int16_t v6; 
  int16_t v7; 
  uintptr_t v8;
  uintptr_t v9;
  int16_t v10; 
  int16_t i; 
  int16_t v12; 
  uintptr_t v13;
  uintptr_t v14;
  int16_t v15; 
  int16_t v16; 
  int16_t v17; 
  int16_t v18; 
  int16_t v19; 
  int16_t v20; 
  int16_t v21; 

  v1 = (char *)&(*off_C00E4230)[5500] + *(int16_t *)PVL_T9921 + 3;
  v7 = sub_C01873F0(v1);
  v12 = sub_C01873F0(&v1[BYTE1((*off_C00E4230)[9922])]);
  v2 = &v1[HIBYTE((*off_C00E4230)[9922])];
  v4 = 0;
  v15 = (uint8_t)*v2;
  if ( (uint8_t)*v2 >= 0x80u )
    v15 = 128;
  v6 = sub_C0187580(v2 + 1);
  v18 = v6;
  v10 = sub_C0187580(&v2[BYTE1((*off_C00E4230)[9922]) + 1]);
  v20 = v10;
  v8 = (uintptr_t)pvl_host_ptr(*(uint32_t *)(PVL_T9921 + 8));
  if ( LOBYTE((*off_C00E4230)[9922]) < 8u )
    v13 = v8 + 128;
  else
    v13 = v8 + 256;
  v9 = ((uintptr_t (*)(int16_t, int16_t, int16_t, int16_t, int16_t, uintptr_t))pvl_fn_ptr((*off_C00E4230)[9924]))(
         v7,
         v4,
         v15,
         v18,
         v6,
         v8);
  v14 = ((uintptr_t (*)(int16_t, int16_t, int16_t, int16_t, int16_t, uintptr_t))pvl_fn_ptr((*off_C00E4230)[9924]))(
          v12,
          v4,
          v15,
          v20,
          v10,
          v13);
  v3 = (uint8_t *)&v2[BYTE2((*off_C00E4230)[9922])];
  v5 = v15;
  v19 = v6;
  v21 = v10;
  for ( i = 1; *(uint8_t *)(PVL_T9921 + 3) > i; ++i )
  {
    if ( *v3 >= v5 && *v3 < 0x80u )
    {
      v16 = *v3;
      v6 = sub_C0187580(v3 + 1);
      v10 = sub_C0187580(&v3[BYTE1((*off_C00E4230)[9922]) + 1]);
      v9 = ((uintptr_t (*)(int16_t, int16_t, int16_t, int16_t, int16_t, uintptr_t))pvl_fn_ptr((*off_C00E4230)[9924]))(
             v7,
             v5,
             v16,
             v19,
             v6,
             v9);
      v14 = ((uintptr_t (*)(int16_t, int16_t, int16_t, int16_t, int16_t, uintptr_t))pvl_fn_ptr((*off_C00E4230)[9924]))(
              v12,
              v5,
              v16,
              v21,
              v10,
              v14);
      v5 = v16;
      v19 = v6;
      v21 = v10;
    }
    v3 += BYTE2((*off_C00E4230)[9922]);
  }
  v17 = 128;
  ((void (*)(int16_t, int16_t, int16_t, int16_t, int16_t, uintptr_t))pvl_fn_ptr((*off_C00E4230)[9924]))(v7, v5, v17, v19, v6, v9);
  return ((uintptr_t (*)(int16_t, int16_t, int16_t, int16_t, int16_t, uintptr_t))pvl_fn_ptr((*off_C00E4230)[9924]))(
           v12,
           v5,
           v17,
           v21,
           v10,
           v14);
}
uint8_t *sub_C0187060(int16_t a1, char a2, char a3, int16_t a4, int16_t a5, uint8_t *a6)
{
  int v7; 
  int v8; 
  int v9; 
  int16_t v10; 
  int v11; 
  uint8_t i; 
  uint8_t j; 
  uint8_t v14; 
  int16_t v15; 
  int16_t v16; 
  int16_t v17; 

  v11 = 0;
  v14 = a3 - a2;
  if ( a3 == a2 )
    return a6;
  v10 = a1 + a4;
  v15 = a5 - a4;
  if ( a5 == a4 )
  {
    if ( SLOWORD((*off_C00E4230)[9923]) >= v10 )
    {
      v7 = SHIWORD((*off_C00E4230)[9923]);
      if ( v7 <= v10 )
        LOBYTE(v7) = a1 + a4;
      LOBYTE(v16) = v7;
    }
    else
    {
      v16 = (*off_C00E4230)[9923];
    }
    for ( i = 0; i < (unsigned int)v14; ++i )
      *a6++ = v16;
  }
  else
  {
    if ( v15 < 0 )
      v9 = -(-(v15 * (uint16_t)word_C00E7B58[v14]) >> 8);
    else
      v9 = (v15 * (uint16_t)word_C00E7B58[v14]) >> 8;
    for ( j = 0; j < (unsigned int)v14; ++j )
    {
      v17 = v10 + (v11 >> 7);
      if ( SLOWORD((*off_C00E4230)[9923]) >= v17 )
      {
        v8 = SHIWORD((*off_C00E4230)[9923]);
        if ( v8 <= v17 )
          LOBYTE(v8) = v10 + (v11 >> 7);
        *a6 = v8;
      }
      else
      {
        *a6 = (*off_C00E4230)[9923];
      }
      v11 += v9;
      ++a6;
    }
  }
  return a6;
}
uint16_t *sub_C0187220(int16_t a1, char a2, char a3, int16_t a4, int16_t a5, uint16_t *a6)
{
  int v7; 
  int v8; 
  int v9; 
  int16_t v10; 
  int v11; 
  uint16_t *v12; 
  uint8_t i; 
  uint8_t j; 
  uint8_t v15; 
  int16_t v16; 
  int16_t v17; 
  int16_t v18; 

  v11 = 0;
  v12 = a6;
  v15 = a3 - a2;
  if ( a3 == a2 )
    return a6;
  v10 = a4 + a1;
  v16 = a5 - a4;
  if ( a5 == a4 )
  {
    if ( SLOWORD((*off_C00E4230)[9923]) >= v10 )
    {
      v7 = SHIWORD((*off_C00E4230)[9923]);
      if ( v7 <= v10 )
        LOWORD(v7) = a4 + a1;
      v17 = v7;
    }
    else
    {
      v17 = (*off_C00E4230)[9923];
    }
    for ( i = 0; i < (unsigned int)v15; ++i )
      *v12++ = v17;
  }
  else
  {
    if ( v16 < 0 )
      v9 = -(-(v16 * (uint16_t)word_C00E7B58[v15]) >> 8);
    else
      v9 = (v16 * (uint16_t)word_C00E7B58[v15]) >> 8;
    for ( j = 0; j < (unsigned int)v15; ++j )
    {
      v18 = v10 + (v11 >> 7);
      if ( SLOWORD((*off_C00E4230)[9923]) >= v18 )
      {
        v8 = SHIWORD((*off_C00E4230)[9923]);
        if ( v8 <= v18 )
          LOWORD(v8) = v10 + (v11 >> 7);
        *v12 = v8;
      }
      else
      {
        *v12 = (*off_C00E4230)[9923];
      }
      v11 += v9;
      ++v12;
    }
  }
  return v12;
}
int16_t sub_C01873F0(uint8_t *a1)
{
  int16_t result; 

  switch ( LOBYTE((*off_C00E4230)[9922]) )
  {
    case 0:
    case 4:
      result = *a1 & 0x7F;
      break;
    case 1:
    case 5:
      result = (char)((*a1 & 0x3F) - (*a1 & 0x40));
      break;
    case 2:
    case 6:
    case 0xD:
      result = (uint8_t)((a1[1] & 0x7F) + ((*a1 & 1) << 7));
      break;
    case 3:
    case 7:
    case 0xE:
      result = (char)((a1[1] & 0x7F) - ((*a1 & 1) << 7));
      break;
    case 8:
    case 0xA:
      result = (a1[1] & 0x7F) + ((*a1 & 7) << 7);
      break;
    case 9:
    case 0xB:
      result = (a1[1] & 0x7F) + ((*a1 & 3) << 7) - ((*a1 & 4) << 7);
      break;
    case 0xC:
      result = (a1[1] & 0x7F) + ((*a1 & 1) << 7) - ((*a1 & 2) << 7);
      break;
    default:
      result = sub_C01876B0(0);
      break;
  }
  return result;
}
int16_t sub_C0187580(uint8_t *a1)
{
  unsigned int v2; 

  v2 = LOBYTE((*off_C00E4230)[9922]);
  if ( v2 <= 0xE )
  {
    switch ( byte_C0187698[v2] )
    {
      case 0:
      case 2:
        return (char)((*a1 & 0x3F) - (*a1 & 0x40));
      case 1:
      case 3:
      case 6:
        return (char)((a1[1] & 0x7F) - ((*a1 & 1) << 7));
      case 4:
        return (a1[1] & 0x7F) + -128 * (*a1 & 4) + ((*a1 & 3) << 7);
      case 5:
        return (a1[1] & 0x7F) + ((*a1 & 1) << 7) - ((*a1 & 2) << 7);
      case 7:
        return sub_C01876B0(0);
      default:
        abort();
    }
  }
  return sub_C01876B0(0);
}
int sub_C01876B0()
{
  return sub_C01A40A0(aVlslave1KscTab);
}
int sub_C01876D0()
{
  int result; 
  int v1; 
  int16_t i; 
  int16_t v3; 
  char *v4; 
  char *v5; 

  result = 29 * BYTE1((*off_C00E4230)[5880]);
  v1 = *((uint8_t *)&(*off_C00E4230)[5387] + result + 3);
  if ( *((uint8_t *)&(*off_C00E4230)[5387] + result + 3) != 0 )
  {
    if ( v1 == 1 )
    {
      v5 = &aVento[1550 * *((uint8_t *)&(*off_C00E4230)[5388] + 29 * BYTE1((*off_C00E4230)[5880]))];
    }
    else
    {
      if ( v1 != 2 )
        return result;
      v5 = (char *)&(*off_C00E4230)[2616]
         + 1550 * *((uint8_t *)&(*off_C00E4230)[5388] + 29 * BYTE1((*off_C00E4230)[5880]));
    }
  }
  else
  {
    v5 = &aMadTube[1550 * *((uint8_t *)&(*off_C00E4230)[5388] + 29 * BYTE1((*off_C00E4230)[5880]))];
  }
  sub_C0188700();
  *((uint8_t *)&(*off_C00E4230)[4948] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) = v5[29];
  *((uint8_t *)&(*off_C00E4230)[4948] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) = v5[30];
  *((uint8_t *)&(*off_C00E4230)[4948] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = v5[31];
  *((uint8_t *)&(*off_C00E4230)[4950] + 110 * BYTE1((*off_C00E4230)[5880])) = v5[35];
  *((uint8_t *)&(*off_C00E4230)[4950] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) = v5[36];
  *((uint8_t *)&(*off_C00E4230)[4950] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = v5[38];
  *((uint8_t *)&(*off_C00E4230)[4955] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) = v5[39];
  *((uint8_t *)&(*off_C00E4230)[4955] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = v5[40];
  *((uint8_t *)&(*off_C00E4230)[4956] + 110 * BYTE1((*off_C00E4230)[5880])) = v5[41];
  *((uint8_t *)&(*off_C00E4230)[4956] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) = v5[42];
  *((uint8_t *)&(*off_C00E4230)[4956] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) = v5[43];
  *((uint8_t *)&(*off_C00E4230)[4956] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = v5[44];
  *((uint8_t *)&(*off_C00E4230)[4957] + 110 * BYTE1((*off_C00E4230)[5880])) = v5[45];
  *((uint8_t *)&(*off_C00E4230)[4957] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) = v5[46];
  *((uint8_t *)&(*off_C00E4230)[4957] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) = v5[47];
  *((uint8_t *)&(*off_C00E4230)[4957] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = v5[48];
  *((uint8_t *)&(*off_C00E4230)[4958] + 110 * BYTE1((*off_C00E4230)[5880])) = v5[49];
  *((uint8_t *)&(*off_C00E4230)[4958] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) = v5[50];
  *((uint8_t *)&(*off_C00E4230)[4958] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) = v5[51];
  *((uint8_t *)&(*off_C00E4230)[4959] + 110 * BYTE1((*off_C00E4230)[5880])) = v5[53];
  *((uint8_t *)&(*off_C00E4230)[4959] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) = v5[54];
  *((uint8_t *)&(*off_C00E4230)[4959] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) = v5[55];
  *((uint8_t *)&(*off_C00E4230)[4961] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = v5[57];
  *((uint8_t *)&(*off_C00E4230)[4962] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = v5[61];
  HIBYTE((*off_C00E4230)[5500]) = *v5;
  LOBYTE((*off_C00E4230)[5501]) = v5[1];
  BYTE1((*off_C00E4230)[5501]) = v5[2];
  BYTE2((*off_C00E4230)[5501]) = v5[3];
  HIBYTE((*off_C00E4230)[5501]) = v5[4];
  LOBYTE((*off_C00E4230)[5502]) = v5[5];
  BYTE1((*off_C00E4230)[5502]) = v5[6];
  BYTE2((*off_C00E4230)[5502]) = v5[7];
  HIBYTE((*off_C00E4230)[5502]) = v5[8];
  LOBYTE((*off_C00E4230)[5503]) = v5[9];
  v4 = (char *)&(*off_C00E4230)[5500] + 3;
  v3 = 61;
  for ( i = 224; i < 1550; ++i )
    v4[v3++] = v5[i];
  return sub_C0188740(i);
}
int sub_C0187D60()
{
  int v0; 
  int v1; 
  int *v2; 
  int *v3; 
  int *v4; 
  int *v5; 
  int *v6; 
  int *v7; 
  int *v8; 
  int *v9; 
  int v10; 

  v0 = sub_C01A30F0();
  v1 = sub_C0188700(v0);
  sub_C0188020(v1);
  if ( BYTE2((*off_C00E4230)[5880]) != 0 )
  {
    switch ( HIBYTE((*off_C00E4230)[5968]) )
    {
      case 0:
        v6 = (int *)off_C00E4230;
        LOBYTE(v6) = (*off_C00E4230)[5969];
        sub_C01889E0(v6, 0);
        *((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880]) + 3) = 0;
        *((uint8_t *)&(*off_C00E4230)[5388] + 29 * BYTE1((*off_C00E4230)[5880])) = (*off_C00E4230)[5969];
        break;
      case 1:
        v7 = (int *)off_C00E4230;
        LOBYTE(v7) = (*off_C00E4230)[5969];
        sub_C01889E0(v7, 1);
        *((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880]) + 3) = 1;
        *((uint8_t *)&(*off_C00E4230)[5388] + 29 * BYTE1((*off_C00E4230)[5880])) = (*off_C00E4230)[5969];
        break;
      case 2:
        v8 = (int *)off_C00E4230;
        LOBYTE(v8) = (*off_C00E4230)[5969];
        sub_C0188990(v8);
        *((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880]) + 3) = 2;
        *((uint8_t *)&(*off_C00E4230)[5388] + 29 * BYTE1((*off_C00E4230)[5880])) = (*off_C00E4230)[5969];
        break;
      case 3:
        v9 = (int *)off_C00E4230;
        LOBYTE(v9) = (*off_C00E4230)[5969];
        sub_C0188A40(v9);
        break;
      default:
        break;
    }
  }
  else if ( HIBYTE((*off_C00E4230)[5968]) == 255 )
  {
    sub_C01887D0();
  }
  else
  {
    switch ( HIBYTE((*off_C00E4230)[5968]) )
    {
      case 0:
        v2 = (int *)off_C00E4230;
        LOBYTE(v2) = (*off_C00E4230)[5969];
        sub_C01888D0(v2, 0);
        break;
      case 1:
        v3 = (int *)off_C00E4230;
        LOBYTE(v3) = (*off_C00E4230)[5969];
        sub_C01888D0(v3, 1);
        break;
      case 2:
        v4 = (int *)off_C00E4230;
        LOBYTE(v4) = (*off_C00E4230)[5969];
        sub_C01888A0(v4);
        break;
      case 3:
        v5 = (int *)off_C00E4230;
        LOBYTE(v5) = (*off_C00E4230)[5969];
        sub_C0188900(v5);
        break;
      default:
        break;
    }
  }
  v10 = sub_C01880E0();
  return sub_C0188740(v10);
}
int sub_C0188150()
{
  return 0;
}
int sub_C0188180()
{
  int v0; 
  int *v1; 
  int *v2; 
  int *v3; 
  int *v4; 
  int *v5; 
  int *v6; 
  int *v7; 
  int *v8; 
  int *v9; 

  v0 = sub_C01A30F0();
  sub_C0188700(v0);
  if ( BYTE2((*off_C00E4230)[5880]) != 0 )
  {
    switch ( HIBYTE((*off_C00E4230)[5968]) )
    {
      case 0:
        v6 = (int *)off_C00E4230;
        LOBYTE(v6) = (*off_C00E4230)[5969];
        sub_C01889E0(v6, 0);
        *((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880]) + 3) = 0;
        v2 = (int *)off_C00E4230;
        LOBYTE(v2) = (*off_C00E4230)[5969];
        *((uint8_t *)&(*off_C00E4230)[5388] + 29 * BYTE1((*off_C00E4230)[5880])) = (uint8_t)v2;
        break;
      case 1:
        v7 = (int *)off_C00E4230;
        LOBYTE(v7) = (*off_C00E4230)[5969];
        sub_C01889E0(v7, 1);
        *((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880]) + 3) = 1;
        v2 = (int *)off_C00E4230;
        LOBYTE(v2) = (*off_C00E4230)[5969];
        *((uint8_t *)&(*off_C00E4230)[5388] + 29 * BYTE1((*off_C00E4230)[5880])) = (uint8_t)v2;
        break;
      case 2:
        v8 = (int *)off_C00E4230;
        LOBYTE(v8) = (*off_C00E4230)[5969];
        sub_C0188990(v8);
        *((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880]) + 3) = 2;
        v2 = (int *)off_C00E4230;
        LOBYTE(v2) = (*off_C00E4230)[5969];
        *((uint8_t *)&(*off_C00E4230)[5388] + 29 * BYTE1((*off_C00E4230)[5880])) = (uint8_t)v2;
        break;
      case 3:
        v9 = (int *)off_C00E4230;
        LOBYTE(v9) = (*off_C00E4230)[5969];
        v2 = (int *)sub_C0188A40(v9);
        break;
      default:
        v2 = (int *)off_C00E4230;
        break;
    }
  }
  else if ( HIBYTE((*off_C00E4230)[5968]) == 255 )
  {
    v2 = (int *)sub_C01887D0();
  }
  else
  {
    switch ( HIBYTE((*off_C00E4230)[5968]) )
    {
      case 0:
        v1 = (int *)off_C00E4230;
        LOBYTE(v1) = (*off_C00E4230)[5969];
        v2 = (int *)sub_C01888D0(v1, 0);
        break;
      case 1:
        v3 = (int *)off_C00E4230;
        LOBYTE(v3) = (*off_C00E4230)[5969];
        v2 = (int *)sub_C01888D0(v3, 1);
        break;
      case 2:
        v4 = (int *)off_C00E4230;
        LOBYTE(v4) = (*off_C00E4230)[5969];
        v2 = (int *)sub_C01888A0(v4);
        break;
      case 3:
        v5 = (int *)off_C00E4230;
        LOBYTE(v5) = (*off_C00E4230)[5969];
        v2 = (int *)sub_C0188900(v5);
        break;
      default:
        v2 = (int *)off_C00E4230;
        break;
    }
  }
  return sub_C0188740(v2);
}
int *sub_C0188430()
{
  int *result; 
  int v1; 
  int *v2; 
  int *v3; 
  int *v4; 
  int *v5; 
  int *v6; 
  int *v7; 
  int *v8; 
  int *v9; 
  int *v10; 

  result = (int *)off_C00E4230;
  if ( BYTE1((*off_C00E4230)[5880]) < 0x10u )
  {
    v1 = sub_C01A38D0();
    sub_C0188700(v1);
    if ( BYTE2((*off_C00E4230)[5880]) != 0 )
    {
      switch ( HIBYTE((*off_C00E4230)[5968]) )
      {
        case 0:
          v7 = (int *)off_C00E4230;
          LOBYTE(v7) = (*off_C00E4230)[5969];
          sub_C01889E0(v7, 0);
          *((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880]) + 3) = 0;
          v3 = (int *)off_C00E4230;
          LOBYTE(v3) = (*off_C00E4230)[5969];
          *((uint8_t *)&(*off_C00E4230)[5388] + 29 * BYTE1((*off_C00E4230)[5880])) = (uint8_t)v3;
          break;
        case 1:
          v8 = (int *)off_C00E4230;
          LOBYTE(v8) = (*off_C00E4230)[5969];
          sub_C01889E0(v8, 1);
          *((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880]) + 3) = 1;
          v3 = (int *)off_C00E4230;
          LOBYTE(v3) = (*off_C00E4230)[5969];
          *((uint8_t *)&(*off_C00E4230)[5388] + 29 * BYTE1((*off_C00E4230)[5880])) = (uint8_t)v3;
          break;
        case 2:
          v9 = (int *)off_C00E4230;
          LOBYTE(v9) = (*off_C00E4230)[5969];
          sub_C0188990(v9);
          *((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880]) + 3) = 2;
          v3 = (int *)off_C00E4230;
          LOBYTE(v3) = (*off_C00E4230)[5969];
          *((uint8_t *)&(*off_C00E4230)[5388] + 29 * BYTE1((*off_C00E4230)[5880])) = (uint8_t)v3;
          break;
        case 3:
          v10 = (int *)off_C00E4230;
          LOBYTE(v10) = (*off_C00E4230)[5969];
          v3 = (int *)sub_C0188A40(v10);
          break;
        default:
          v3 = (int *)off_C00E4230;
          break;
      }
    }
    else if ( HIBYTE((*off_C00E4230)[5968]) == 255 )
    {
      v3 = (int *)sub_C01887D0();
    }
    else
    {
      switch ( HIBYTE((*off_C00E4230)[5968]) )
      {
        case 0:
          v2 = (int *)off_C00E4230;
          LOBYTE(v2) = (*off_C00E4230)[5969];
          v3 = (int *)sub_C01888D0(v2, 0);
          break;
        case 1:
          v4 = (int *)off_C00E4230;
          LOBYTE(v4) = (*off_C00E4230)[5969];
          v3 = (int *)sub_C01888D0(v4, 1);
          break;
        case 2:
          v5 = (int *)off_C00E4230;
          LOBYTE(v5) = (*off_C00E4230)[5969];
          v3 = (int *)sub_C01888A0(v5);
          break;
        case 3:
          v6 = (int *)off_C00E4230;
          LOBYTE(v6) = (*off_C00E4230)[5969];
          v3 = (int *)sub_C0188900(v6);
          break;
        default:
          v3 = (int *)off_C00E4230;
          break;
      }
    }
    return (int *)sub_C0188740(v3);
  }
  return result;
}
int sub_C0188700()
{
  BYTE2((*off_C00E4230)[8831]) = 1;
  BYTE1((*off_C00E4230)[5959]) |= 2u;
  return sub_C0182450();
}
int *sub_C0188740()
{
  int *result; 

  sub_C01A04F0();
  sub_C018E9E0((char *)&(*off_C00E4230)[5500] + 3);
  sub_C017D9D0();
  sub_C017E000();
  sub_C017EA90();
  sub_C017DC00();
  sub_C01A4130(0);
  if ( BYTE2((*off_C00E4230)[5880]) != 0 )
    sub_C01A4000((int *)off_C00E4230);
  BYTE1((*off_C00E4230)[5959]) &= ~2u;
  result = (int *)off_C00E4230;
  BYTE2((*off_C00E4230)[8831]) = 0;
  return result;
}
int16_t sub_C01887D0()
{
  int16_t i; 
  char *v2; 

  LOBYTE((*off_C00E4230)[5497]) = 83;
  BYTE1((*off_C00E4230)[5497]) = 105;
  BYTE2((*off_C00E4230)[5497]) = 108;
  HIBYTE((*off_C00E4230)[5497]) = 101;
  LOBYTE((*off_C00E4230)[5498]) = 110;
  BYTE1((*off_C00E4230)[5498]) = 99;
  BYTE2((*off_C00E4230)[5498]) = 101;
  HIBYTE((*off_C00E4230)[5498]) = 32;
  v2 = (char *)&(*off_C00E4230)[5500] + 3;
  for ( i = 0; i < 1387; ++i )
    v2[i] = aSilencev[i];
  return sub_C017FDE0(2, 4);
}
int sub_C01888A0(int a1)
{
  int v1; 

  v1 = sub_C0188B10(a1);
  sub_C0189220(v1);
  return sub_C0189820(a1);
}
int sub_C01888D0(int a1, int a2)
{
  int v2; 

  v2 = sub_C0188BB0(a1, a2);
  sub_C0189220(v2);
  return sub_C01898A0(a1, a2);
}
int sub_C0188900(int a1)
{
  char v2; 
  char v3; 

  sub_C0188C80(a1);
  sub_C01892E0(a1);
  v3 = *((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880]) + 3);
  v2 = *((uint8_t *)&(*off_C00E4230)[5388] + 29 * BYTE1((*off_C00E4230)[5880]));
  sub_C01898A0(v2, v3);
  return sub_C0189990(a1);
}
int sub_C0188990(int a1)
{
  int v1; 
  int v2; 

  sub_C0188B10(a1);
  v1 = sub_C0188D20(a1);
  v2 = sub_C0188ED0(v1);
  sub_C0189220(v2);
  sub_C0189380(a1);
  return sub_C0189820(a1);
}
int sub_C01889E0(int a1, int a2)
{
  int v2; 
  int v3; 

  sub_C0188BB0(a1, a2);
  v2 = sub_C0188DC0(a1, a2);
  v3 = sub_C0188ED0(v2);
  sub_C0189220(v3);
  sub_C0189450(a1, a2);
  return sub_C01898A0(a1, a2);
}
int sub_C0188A40(int a1)
{
  char v2; 
  char v3; 
  char v4; 
  char v5; 

  v4 = 0;
  v2 = 0;
  sub_C0188C80(a1);
  sub_C0188DC0(v2, v4);
  sub_C0189180(a1);
  sub_C01892E0(a1);
  v5 = *((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880]) + 3);
  v3 = *((uint8_t *)&(*off_C00E4230)[5388] + 29 * BYTE1((*off_C00E4230)[5880]));
  sub_C0189550(a1);
  sub_C0189750(a1);
  sub_C01898A0(v3, v5);
  return sub_C0189990(a1);
}
int sub_C0188B10(uint8_t a1)
{
  int result; 
  char *v2; 
  int16_t i; 

  v2 = (char *)&(*off_C00E4230)[2616] + 1550 * a1;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 15 )
      break;
    if ( byte_C00E8220[i] != 11 && byte_C00E8220[i] != 12 )
      *((uint8_t *)&(*off_C00E4230)[5497] + (uint8_t)byte_C00E8220[i]) = v2[i];
  }
  return result;
}
int sub_C0188BB0(uint8_t a1, char a2)
{
  char *v2; 
  int result; 
  int16_t i; 
  char *v5; 

  if ( a2 != 0 )
    v2 = &aVento[1550 * a1];
  else
    v2 = &aMadTube[1550 * a1];
  v5 = v2;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 15 )
      break;
    if ( byte_C00E8220[i] != 11 && byte_C00E8220[i] != 12 )
      *((uint8_t *)&(*off_C00E4230)[5497] + (uint8_t)byte_C00E8220[i]) = v5[i];
  }
  return result;
}
int sub_C0188C80(uint8_t a1)
{
  int result; 
  int16_t i; 
  char *v3; 

  v3 = (char *)&(*off_C00E4230)[8] + 163 * a1;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 13 )
      break;
    if ( byte_C00E82D0[i] != 11 && byte_C00E82D0[i] != 12 )
      *((uint8_t *)&(*off_C00E4230)[5497] + (uint8_t)byte_C00E82D0[i]) = v3[i];
  }
  return result;
}
int sub_C0188D20(uint8_t a1)
{
  int result; 
  int16_t i; 
  char *v3; 
  int16_t v4; 

  v3 = (char *)&(*off_C00E4230)[2616] + 1550 * a1;
  v4 = 15;
  for ( i = 0; ; ++i )
  {
    result = v4;
    if ( v4 >= 65 )
      break;
    *((uint8_t *)&(*off_C00E4230)[4941]
    + 111 * BYTE1((*off_C00E4230)[5880])
    + (uint8_t)byte_C00E8230[i]
    - BYTE1((*off_C00E4230)[5880])) = v3[v4++];
  }
  return result;
}
int sub_C0188DC0(uint8_t a1, uint8_t a2)
{
  int result; 
  int16_t i; 
  int16_t v4; 
  char *v5; 

  if ( a2 != 0 )
  {
    if ( a2 == 1 )
    {
      v5 = &aVento[1550 * a1];
    }
    else
    {
      result = a2;
      if ( a2 != 2 )
        return result;
      v5 = (char *)&(*off_C00E4230)[2616] + 1550 * a1;
    }
  }
  else
  {
    v5 = &aMadTube[1550 * a1];
  }
  v4 = 15;
  for ( i = 0; ; ++i )
  {
    result = v4;
    if ( v4 >= 65 )
      break;
    *((uint8_t *)&(*off_C00E4230)[4941]
    + 111 * BYTE1((*off_C00E4230)[5880])
    + (uint8_t)byte_C00E8230[i]
    - BYTE1((*off_C00E4230)[5880])) = v5[v4++];
  }
  return result;
}
char sub_C0188ED0()
{
  char result; 

  *((uint8_t *)&(*off_C00E4230)[4946] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) = byte_C00F3C0D;
  *((uint8_t *)&(*off_C00E4230)[4946] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) = byte_C00F3C0E;
  *((uint8_t *)&(*off_C00E4230)[4946] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = byte_C00F3C0F;
  *((uint8_t *)&(*off_C00E4230)[4947] + 110 * BYTE1((*off_C00E4230)[5880])) = byte_C00F3C10;
  *((uint8_t *)&(*off_C00E4230)[4947] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) = byte_C00F3C11;
  *((uint8_t *)&(*off_C00E4230)[4947] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) = byte_C00F3C12;
  *((uint8_t *)&(*off_C00E4230)[4947] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = byte_C00F3C13;
  *((uint8_t *)&(*off_C00E4230)[4948] + 110 * BYTE1((*off_C00E4230)[5880])) = byte_C00F3C14;
  *((uint8_t *)&(*off_C00E4230)[4965] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) = byte_C00F3C5A;
  *((uint8_t *)&(*off_C00E4230)[4965] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = byte_C00F3C5B;
  *((uint8_t *)&(*off_C00E4230)[4966] + 110 * BYTE1((*off_C00E4230)[5880])) = byte_C00F3C5C;
  *((uint8_t *)&(*off_C00E4230)[4966] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) = byte_C00F3C5D;
  *((uint8_t *)&(*off_C00E4230)[4967] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) = byte_C00F3C61;
  *((uint8_t *)&(*off_C00E4230)[4967] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) = byte_C00F3C62;
  result = byte_C00F3C63;
  *((uint8_t *)&(*off_C00E4230)[4967] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = byte_C00F3C63;
  return result;
}
int sub_C0189180(uint8_t a1)
{
  int result; 
  int16_t i; 
  int16_t v3; 
  char *v4; 

  v4 = (char *)&(*off_C00E4230)[8] + 163 * a1;
  v3 = 13;
  for ( i = 0; ; ++i )
  {
    result = v3;
    if ( v3 >= 55 )
      break;
    *((uint8_t *)&(*off_C00E4230)[4941]
    + 111 * BYTE1((*off_C00E4230)[5880])
    + (uint8_t)byte_C00E82E0[i]
    - BYTE1((*off_C00E4230)[5880])) = v4[v3++];
  }
  return result;
}
char sub_C0189220()
{
  char result; 

  *((uint8_t *)&(*off_C00E4230)[5386] + 29 * BYTE1((*off_C00E4230)[5880]) + 3) = byte_C00F3C7F;
  *((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880])) = byte_C00F3C80;
  *((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880]) + 1) = byte_C00F3C81;
  result = byte_C00F3C82;
  *((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880]) + 2) = byte_C00F3C82;
  return result;
}
int sub_C01892E0(uint8_t a1)
{
  int result; 
  int16_t i; 
  int16_t v3; 
  char *v4; 

  v4 = (char *)&(*off_C00E4230)[8] + 163 * a1;
  v3 = 55;
  for ( i = 0; ; ++i )
  {
    result = v3;
    if ( v3 >= 61 )
      break;
    *((uint8_t *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]) + (uint8_t)byte_C00E8310[i]) = v4[v3++];
  }
  return result;
}
int sub_C0189380(uint8_t a1)
{
  int result; 
  int16_t v2; 
  int16_t i; 
  char *v4; 
  int16_t v5; 
  int16_t v6; 

  v4 = (char *)&(*off_C00E4230)[2616] + 1550 * a1;
  v5 = 65;
  v2 = 0;
  while ( v5 < 142 )
    *((uint8_t *)&(*off_C00E4230)[5847] + (uint8_t)byte_C00E8268[v2++] + 2) = v4[v5++];
  v6 = 142;
  for ( i = 0; ; ++i )
  {
    result = v6;
    if ( v6 >= 163 )
      break;
    *((uint8_t *)&(*off_C00E4230)[5847] + (uint8_t)byte_C00E82B8[i] + 2) = v4[v6++];
  }
  return result;
}
int sub_C0189450(uint8_t a1, char a2)
{
  char *v2; 
  int result; 
  int16_t v4; 
  int16_t i; 
  int16_t v6; 
  int16_t v7; 
  char *v8; 

  if ( a2 != 0 )
    v2 = &aVento[1550 * a1];
  else
    v2 = &aMadTube[1550 * a1];
  v8 = v2;
  v6 = 65;
  v4 = 0;
  while ( v6 < 142 )
    *((uint8_t *)&(*off_C00E4230)[5847] + (uint8_t)byte_C00E8268[v4++] + 2) = v2[v6++];
  v7 = 142;
  for ( i = 0; ; ++i )
  {
    result = v7;
    if ( v7 >= 163 )
      break;
    *((uint8_t *)&(*off_C00E4230)[5847] + (uint8_t)byte_C00E82B8[i] + 2) = v8[v7++];
  }
  return result;
}
char sub_C0189550(uint8_t a1)
{
  int *v1; 
  int *v2; 
  int *v3; 
  int *v4; 
  char v6; 
  char *v7; 
  int16_t v8; 
  int16_t v9; 
  int16_t v10; 
  int16_t v11; 

  v6 = BYTE2((*off_C00E4230)[8831]);
  BYTE2((*off_C00E4230)[8831]) = 0;
  v7 = (char *)&(*off_C00E4230)[8] + 163 * a1;
  LOBYTE((*off_C00E4230)[9920]) = *((uint8_t *)&(*off_C00E4230)[23] + 163 * a1 + 1);
  BYTE1((*off_C00E4230)[9920]) = v7[62];
  v8 = sub_C01A04B0(0, &(*off_C00E4230)[9920]);
  v1 = (int *)off_C00E4230;
  LOBYTE(v1) = BYTE1((*off_C00E4230)[5880]);
  sub_C017EC10(v8, 0, (int)v1, 0);
  LOBYTE((*off_C00E4230)[9920]) = v7[70];
  BYTE1((*off_C00E4230)[9920]) = v7[71];
  v9 = sub_C01A04B0(20, &(*off_C00E4230)[9920]);
  v2 = (int *)off_C00E4230;
  LOBYTE(v2) = BYTE1((*off_C00E4230)[5880]);
  sub_C017EC10(v9, 20, (int)v2, 0);
  LOBYTE((*off_C00E4230)[9920]) = v7[79];
  BYTE1((*off_C00E4230)[9920]) = v7[80];
  v10 = sub_C01A04B0(41, &(*off_C00E4230)[9920]);
  v3 = (int *)off_C00E4230;
  LOBYTE(v3) = BYTE1((*off_C00E4230)[5880]);
  sub_C017EC10(v10, 41, (int)v3, 0);
  LOBYTE((*off_C00E4230)[9920]) = v7[101];
  BYTE1((*off_C00E4230)[9920]) = v7[102];
  v11 = sub_C01A04B0(80, &(*off_C00E4230)[9920]);
  v4 = (int *)off_C00E4230;
  LOBYTE(v4) = BYTE1((*off_C00E4230)[5880]);
  sub_C017EC10(v11, 80, (int)v4, 0);
  BYTE2((*off_C00E4230)[8831]) = v6;
  return v6;
}
int sub_C0189750(uint8_t a1)
{
  int result; 
  int16_t v2; 
  int16_t i; 
  int16_t v4; 
  int16_t v5; 
  char *v6; 

  v6 = (char *)&(*off_C00E4230)[8] + 163 * a1;
  v4 = 61;
  v2 = 0;
  while ( v4 < 101 )
    *((uint8_t *)&(*off_C00E4230)[5847] + (uint8_t)byte_C00E8318[v2++] + 2) = v6[v4++];
  v5 = 101;
  for ( i = 0; ; ++i )
  {
    result = v5;
    if ( v5 >= 112 )
      break;
    *((uint8_t *)&(*off_C00E4230)[5847] + (uint8_t)byte_C00E8340[i] + 2) = v6[v5++];
  }
  return result;
}
int sub_C0189820(uint8_t a1)
{
  int result; 
  int16_t i; 
  char *v3; 
  int16_t v4; 

  v3 = (char *)&(*off_C00E4230)[2616] + 1550 * a1;
  v4 = 163;
  for ( i = 0; ; ++i )
  {
    result = v4;
    if ( v4 >= 1550 )
      break;
    *((uint8_t *)&(*off_C00E4230)[5500] + i + 3) = v3[v4++];
  }
  return result;
}
int sub_C01898A0(uint8_t a1, uint8_t a2)
{
  int result; 
  int16_t i; 
  int16_t v4; 
  char *v5; 

  if ( a2 != 0 )
  {
    if ( a2 == 1 )
    {
      v5 = &aVento[1550 * a1];
    }
    else
    {
      result = a2;
      if ( a2 != 2 )
        return result;
      v5 = (char *)&(*off_C00E4230)[2616] + 1550 * a1;
    }
  }
  else
  {
    v5 = &aMadTube[1550 * a1];
  }
  v4 = 163;
  for ( i = 0; ; ++i )
  {
    result = v4;
    if ( v4 >= 1550 )
      break;
    *((uint8_t *)&(*off_C00E4230)[5500] + i + 3) = v5[v4++];
  }
  return result;
}
int sub_C0189990(uint8_t a1)
{
  int result; 
  int16_t i; 
  int16_t v3; 
  char *v4; 

  v4 = (char *)&(*off_C00E4230)[8] + 163 * a1;
  v3 = 112;
  for ( i = 0; ; ++i )
  {
    result = v3;
    if ( v3 >= 163 )
      break;
    *((uint8_t *)&(*off_C00E4230)[5500] + (uint8_t)byte_C00E8350[i] + 3) = v4[v3++];
  }
  return result;
}
int *sub_C0189A10()
{
  int *result; 

  memcpy(&(*off_C00E4230)[8877], asc_C00E8388, 0x33Cu);
  (*off_C00E4230)[8879] = (int)&(*off_C00E4230)[6330];
  (*off_C00E4230)[8882] = (int)&(*off_C00E4230)[6362];
  (*off_C00E4230)[8885] = (int)&(*off_C00E4230)[6394];
  (*off_C00E4230)[8888] = (int)&(*off_C00E4230)[6426];
  (*off_C00E4230)[8891] = (int)&(*off_C00E4230)[6458];
  (*off_C00E4230)[8894] = (int)&(*off_C00E4230)[6490];
  (*off_C00E4230)[8897] = (int)&(*off_C00E4230)[6522];
  (*off_C00E4230)[8900] = (int)&(*off_C00E4230)[6554];
  (*off_C00E4230)[8903] = (int)&(*off_C00E4230)[6586];
  (*off_C00E4230)[8906] = (int)&(*off_C00E4230)[6618];
  (*off_C00E4230)[8909] = (int)&(*off_C00E4230)[6650];
  (*off_C00E4230)[8912] = (int)&(*off_C00E4230)[6682];
  (*off_C00E4230)[8915] = (int)&(*off_C00E4230)[6714];
  (*off_C00E4230)[8918] = (int)&(*off_C00E4230)[6746];
  (*off_C00E4230)[8921] = (int)&(*off_C00E4230)[6778];
  (*off_C00E4230)[8924] = (int)&(*off_C00E4230)[6810];
  (*off_C00E4230)[8927] = (int)&(*off_C00E4230)[6874];
  (*off_C00E4230)[8930] = (int)&(*off_C00E4230)[6938];
  (*off_C00E4230)[8933] = (int)&(*off_C00E4230)[6906];
  (*off_C00E4230)[8936] = (int)&(*off_C00E4230)[6970];
  (*off_C00E4230)[8939] = (int)&(*off_C00E4230)[7002];
  (*off_C00E4230)[8942] = (int)&(*off_C00E4230)[7034];
  (*off_C00E4230)[8945] = (int)&(*off_C00E4230)[7066];
  (*off_C00E4230)[8948] = (int)&(*off_C00E4230)[7098];
  (*off_C00E4230)[8951] = (int)&(*off_C00E4230)[7162];
  (*off_C00E4230)[8954] = (int)&(*off_C00E4230)[7226];
  (*off_C00E4230)[8957] = (int)&(*off_C00E4230)[7290];
  (*off_C00E4230)[8960] = (int)&(*off_C00E4230)[7418];
  (*off_C00E4230)[8963] = (int)&(*off_C00E4230)[7482];
  (*off_C00E4230)[8966] = (int)&(*off_C00E4230)[7514];
  (*off_C00E4230)[8969] = (int)&(*off_C00E4230)[7578];
  (*off_C00E4230)[8972] = (int)&(*off_C00E4230)[7546];
  (*off_C00E4230)[8975] = (int)&(*off_C00E4230)[7610];
  (*off_C00E4230)[8978] = (int)&(*off_C00E4230)[7642];
  (*off_C00E4230)[8981] = (int)&(*off_C00E4230)[7706];
  (*off_C00E4230)[8984] = (int)&(*off_C00E4230)[7738];
  (*off_C00E4230)[8987] = (int)&(*off_C00E4230)[7674];
  (*off_C00E4230)[8990] = (int)&(*off_C00E4230)[7770];
  (*off_C00E4230)[8993] = (int)&(*off_C00E4230)[7802];
  (*off_C00E4230)[8996] = (int)&(*off_C00E4230)[7834];
  (*off_C00E4230)[8999] = (int)&(*off_C00E4230)[7866];
  (*off_C00E4230)[9002] = (int)&(*off_C00E4230)[7898];
  (*off_C00E4230)[9005] = (int)&(*off_C00E4230)[7930];
  (*off_C00E4230)[9008] = (int)&(*off_C00E4230)[7962];
  (*off_C00E4230)[9011] = (int)&(*off_C00E4230)[7994];
  (*off_C00E4230)[9014] = (int)&(*off_C00E4230)[8026];
  (*off_C00E4230)[9017] = (int)&(*off_C00E4230)[8058];
  (*off_C00E4230)[9020] = (int)&(*off_C00E4230)[8090];
  (*off_C00E4230)[9023] = (int)&(*off_C00E4230)[8122];
  (*off_C00E4230)[9026] = (int)&(*off_C00E4230)[8154];
  (*off_C00E4230)[9029] = (int)&(*off_C00E4230)[8186];
  (*off_C00E4230)[9032] = (int)&(*off_C00E4230)[8218];
  (*off_C00E4230)[9035] = (int)&(*off_C00E4230)[8250];
  (*off_C00E4230)[9038] = (int)&(*off_C00E4230)[8282];
  (*off_C00E4230)[9041] = (int)&(*off_C00E4230)[8314];
  (*off_C00E4230)[9044] = (int)&(*off_C00E4230)[8346];
  (*off_C00E4230)[9047] = (int)&(*off_C00E4230)[8378];
  (*off_C00E4230)[9050] = (int)&(*off_C00E4230)[8410];
  (*off_C00E4230)[9053] = (int)&(*off_C00E4230)[8634];
  (*off_C00E4230)[9056] = (int)&(*off_C00E4230)[8666];
  (*off_C00E4230)[9059] = (int)&(*off_C00E4230)[8698];
  (*off_C00E4230)[9062] = (int)&(*off_C00E4230)[8730];
  (*off_C00E4230)[9065] = (int)&(*off_C00E4230)[8442];
  (*off_C00E4230)[9068] = (int)&(*off_C00E4230)[8474];
  (*off_C00E4230)[9071] = (int)&(*off_C00E4230)[8506];
  (*off_C00E4230)[9074] = (int)&(*off_C00E4230)[8538];
  (*off_C00E4230)[9077] = (int)&(*off_C00E4230)[8570];
  (*off_C00E4230)[9080] = (int)&(*off_C00E4230)[8602];
  result = &(*off_C00E4230)[8762];
  (*off_C00E4230)[9083] = (int)&(*off_C00E4230)[8762];
  return result;
}
int sub_C018A030()
{
  HIWORD((*off_C00E4230)[9919]) = 0;
  return 0;
}
int sub_C018A060()
{
  int v0; 
  int v1; 
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  int v11; 
  int v12; 
  int v13; 
  int v14; 
  int v15; 
  int v16; 
  int v17; 
  int v18; 
  int v19; 
  int v20; 
  int v21; 
  int v22; 
  int v23; 
  int v24; 
  int v25; 
  int v26; 
  int v27; 
  int v28; 
  int v29; 
  int v30; 
  int v31; 
  int v32; 
  int v33; 
  int v34; 
  int v35; 
  int v36; 
  int v37; 
  int v38; 
  int v39; 
  int v40; 
  int v41; 
  int v42; 
  int v43; 
  int v44; 
  int v45; 
  int v46; 
  int v47; 
  int v48; 
  int v49; 

  v0 = sub_C018B210();
  v1 = sub_C018B400(v0);
  v2 = sub_C018B560(v1);
  v3 = sub_C018B5C0(v2);
  v4 = sub_C018B720(v3);
  v5 = sub_C018BA20(v4);
  v6 = sub_C018BAE0(v5);
  v7 = sub_C018BBF0(v6);
  v8 = sub_C018BCA0(v7);
  v9 = sub_C018B630(v8);
  v10 = sub_C018B690(v9);
  v11 = sub_C018B7B0(v10);
  v12 = sub_C018B800(v11);
  v13 = sub_C018B850(v12);
  v14 = sub_C018B980(v13);
  v15 = sub_C018B9D0(v14);
  v16 = sub_C018A170(v15);
  v17 = sub_C018A6A0(v16);
  v18 = sub_C018A740(v17);
  v19 = sub_C018A7D0(v18);
  v20 = sub_C018A860(v19);
  v21 = sub_C018A8F0(v20);
  v22 = sub_C018A940(v21);
  v23 = sub_C018AA80(v22);
  v24 = sub_C018AC80(v23);
  v25 = sub_C018ACF0(v24);
  v26 = sub_C018ADA0(v25);
  v27 = sub_C018AE50(v26);
  v28 = sub_C018AEB0(v27);
  v29 = sub_C018B020(v28);
  v30 = sub_C018AF10(v29);
  v31 = sub_C018BD60(v30);
  v32 = sub_C018C380(v31);
  v33 = sub_C018C2F0(v32);
  v34 = sub_C018C7A0(v33);
  v35 = sub_C018C6F0(v34);
  v36 = sub_C018C870(v35);
  v37 = sub_C018C240(v36);
  v38 = sub_C018C630(v37);
  v39 = sub_C018C8E0(v38);
  v40 = sub_C018CE40(v39);
  v41 = sub_C018CD40(v40);
  v42 = sub_C0193D90(v41);
  v43 = sub_C01941A0(v42);
  v44 = sub_C01942D0(v43);
  v45 = sub_C01943B0(v44);
  v46 = sub_C0194440(v45);
  v47 = sub_C0194520(v46);
  v48 = sub_C0193FE0(v47);
  v49 = sub_C0193F10(v48);
  return sub_C0193EC0(v49);
}
int sub_C018A230(int a1)
{
  int v1; 
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  int v11; 
  int v12; 
  int v13; 
  int v14; 
  int v15; 
  int v16; 
  int v17; 
  int v18; 
  int v19; 
  int v20; 
  int v21; 
  int v22; 
  int v23; 
  int v24; 
  int v25; 
  int v26; 
  int v27; 
  int v28; 
  int v29; 

  v1 = sub_C018A740(a1);
  v2 = sub_C018A7D0(v1);
  v3 = sub_C018A860(v2);
  v4 = sub_C018AA80(v3);
  v5 = sub_C018AC80(v4);
  v6 = sub_C018ACF0(v5);
  v7 = sub_C018ADA0(v6);
  v8 = sub_C018AE50(v7);
  v9 = sub_C018AEB0(v8);
  v10 = sub_C018AF10(v9);
  v11 = sub_C018B020(v10);
  v12 = sub_C018B210(v11);
  v13 = sub_C018B400(v12);
  v14 = sub_C018B560(v13);
  v15 = sub_C018B5C0(v14);
  v16 = sub_C018B720(v15);
  v17 = sub_C018BA20(v16);
  v18 = sub_C018BAE0(v17);
  v19 = sub_C018BBF0(v18);
  v20 = sub_C018BCA0(v19);
  v21 = sub_C018C240(v20);
  v22 = sub_C018C2F0(v21);
  v23 = sub_C018C200(v22);
  v24 = sub_C018C7A0(v23);
  v25 = sub_C018C630(v24);
  v26 = sub_C018C6F0(v25);
  v27 = sub_C018C870(v26);
  v28 = sub_C018CE40(v27);
  v29 = sub_C0193FE0(v28);
  return sub_C0193F10(v29);
}
int sub_C018A2E0()
{
  int *v0; 

  sub_C017EFD0();
  v0 = sub_C017F8F0();
  sub_C018A170();
  return sub_C01A69E0(v0);
}
int sub_C018A300()
{
  int v0; 
  int v1; 

  v0 = sub_C018A9F0();
  sub_C018A170();
  v1 = sub_C018B8A0(v0);
  return sub_C018CDB0(v1);
}
int sub_C018A320()
{
  sub_C019A590(BYTE2((*off_C00E4230)[9216]), 0x4000, 0x400000);
  sub_C019A590(BYTE1((*off_C00E4230)[9216]), 0x4000, 0x400000);
  sub_C019A590(LOBYTE((*off_C00E4230)[9238]), 0x4000, 0x400000);
  sub_C019A590(LOBYTE((*off_C00E4230)[9216]), 0x7FFF, 0x400000);
  sub_C019A590(HIBYTE((*off_C00E4230)[9215]), 0x7FFF, 0x400000);
  sub_C019A590(BYTE1((*off_C00E4230)[9224]), 0, 0x400000);
  sub_C019A590(BYTE2((*off_C00E4230)[9224]), 0x7FFF, 0x400000);
  sub_C019A7B0(28, 17, 0x400000);
  return sub_C019A7B0(30, 17, 0x400000);
}
void sub_C018A430()
{
  sub_C018A170();
}
void sub_C018A440()
{
  sub_C018A170();
}
int *sub_C018A450()
{
  int *result; 
  int16_t v1; 
  int v2; 
  int16_t v3; 

  if ( ((*off_C00E4230)[9105] & 1) == 0 )
    sub_C018D020();
  switch ( HIBYTE((*off_C00E4230)[5668]) )
  {
    case 0:
      LOBYTE((*off_C00E4230)[9106]) = 0;
      sub_C01A4690(1);
      break;
    case 1:
      LOBYTE((*off_C00E4230)[9106]) = 0;
      sub_C01A4690(0);
      break;
    case 2:
      LOBYTE((*off_C00E4230)[9106]) = 1;
      sub_C01A4690(1);
      break;
    case 3:
      LOBYTE((*off_C00E4230)[9106]) = 1;
      sub_C01A4690(0);
      break;
    default:
      break;
  }
  result = (int *)off_C00E4230;
  if ( ((*off_C00E4230)[9105] & 1) == 0 )
  {
    v1 = (*off_C00E4230)[9105];
    LOBYTE(v1) = v1 | 1;
    LOWORD((*off_C00E4230)[9105]) = v1;
    v3 = *((uint8_t *)&(*off_C00E4230)[5751] + 2 * LOBYTE((*off_C00E4230)[9104]) + 3)
       | (*((uint8_t *)&(*off_C00E4230)[5751] + 2 * LOBYTE((*off_C00E4230)[9104]) + 2) << 7);
    if ( v3 != 0 )
      v2 = word_C00E93B0[v3 & 0x3FF] << 16 >> (v3 >> 10);
    else
      v2 = 0x7FFFFFFF;
    (*off_C00E4230)[9102] = v2 >> 15;
    sub_C018A320();
    sub_C018A060();
    sub_C018A2E0();
    result = (int *)off_C00E4230;
    LOWORD((*off_C00E4230)[9105]) &= ~1u;
  }
  return result;
}
int sub_C018A600()
{
  int v0; 

  LOWORD((*off_C00E4230)[6329]) = (int)BYTE1((*off_C00E4230)[5518]) >> 1;
  HIWORD(v0) = HIWORD(off_C00E4230);
  LOWORD(v0) = (*off_C00E4230)[6329];
  return sub_C019A7B0(26, v0, 0x400000);
}
int sub_C018A650()
{
  int16_t v1; 

  v1 = (int)BYTE2((*off_C00E4230)[5518]) >> 1;
  sub_C019A7B0(18, v1, 0x400000);
  return sub_C019A7B0(22, v1, 0x400000);
}
int sub_C018A6A0()
{
  int16_t v1; 
  int16_t v2; 
  int16_t v3; 

  v3 = 2 * BYTE2((*off_C00E4230)[5524]);
  v1 = word_C00E8B50[v3];
  v2 = word_C00E8B52[v3];
  sub_C019A590(BYTE1((*off_C00E4230)[9239]), v1, 0x400000);
  sub_C019A590(BYTE2((*off_C00E4230)[9239]), v2, 0x400000);
  return sub_C019A350(4194354, 2);
}
int sub_C018A740()
{
  int16_t v1; 

  if ( LOBYTE((*off_C00E4230)[9106]) != 0 )
    return sub_C019A590(LOBYTE((*off_C00E4230)[9239]), 0, 0x400000);
  v1 = word_C00E9CB0[*((uint8_t *)&(*off_C00E4230)[6330] + LOBYTE((*off_C00E4230)[9104]))];
  return sub_C019A590(LOBYTE((*off_C00E4230)[9239]), v1, 0x400000);
}
int sub_C018A7D0()
{
  int16_t v1; 
  int16_t v2; 

  v1 = (127 - *((uint8_t *)&(*off_C00E4230)[6362] + LOBYTE((*off_C00E4230)[9104]))) << 6;
  if ( v1 != 0 )
    v2 = word_C00E93B0[v1 & 0x3FF] >> (v1 >> 10);
  else
    v2 = 0x7FFF;
  return sub_C019A590(BYTE2((*off_C00E4230)[9237]), v2, 0x400000);
}
int sub_C018A860()
{
  int16_t v1; 
  int16_t v2; 

  v1 = (127 - *((uint8_t *)&(*off_C00E4230)[6394] + LOBYTE((*off_C00E4230)[9104]))) << 6;
  if ( v1 != 0 )
    v2 = word_C00E93B0[v1 & 0x3FF] >> (v1 >> 10);
  else
    v2 = 0x7FFF;
  return sub_C019A590(HIBYTE((*off_C00E4230)[9237]), v2, 0x400000);
}
int sub_C018A8F0()
{
  int16_t v1; 

  v1 = 258 * LOBYTE((*off_C00E4230)[5525]);
  return sub_C019A590(BYTE1((*off_C00E4230)[9238]), v1, 0x400000);
}
int sub_C018A940()
{
  char v0; 
  int v1; 
  int16_t v3; 
  int16_t v4; 

  v0 = (BYTE1((*off_C00E4230)[5525]) & 0x3F) - (BYTE1((*off_C00E4230)[5525]) & 0x40);
  if ( 2 * v0 + 128 <= 127 )
  {
    v1 = 2 * v0 + 128;
    if ( v1 <= 0 )
      LOWORD(v1) = 0;
    v3 = v1;
  }
  else
  {
    v3 = 127;
  }
  v4 = 258 * v3;
  return sub_C019A590(BYTE2((*off_C00E4230)[9238]), v4, 0x400000);
}
int *sub_C018A9F0()
{
  int *result; 
  int16_t v1; 
  int *v2; 

  if ( BYTE2((*off_C00E4230)[5525]) == 1 )
    HIBYTE((*off_C00E4230)[9084]) = 3;
  else
    HIBYTE((*off_C00E4230)[9084]) = 2;
  result = (int *)off_C00E4230;
  if ( ((*off_C00E4230)[9105] & 1) == 0 )
  {
    v1 = (*off_C00E4230)[9105];
    LOBYTE(v1) = v1 | 2;
    LOWORD((*off_C00E4230)[9105]) = v1;
    sub_C01861C0(0, 3u);
    v2 = (int *)off_C00E4230;
    LOWORD((*off_C00E4230)[9105]) &= ~2u;
    return (int *)sub_C018AA80(v2);
  }
  return result;
}
int *sub_C018AA80()
{
  int *result; 
  int16_t v1; 
  int16_t v2; 
  int v3; 
  int v4; 
  int16_t v5; 

  result = (int *)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) != 0 )
  {
    if ( BYTE2((*off_C00E4230)[5525]) == 1 )
    {
      v5 = 16 * *((char *)&(*off_C00E4230)[6426] + LOBYTE((*off_C00E4230)[9104])) + 2048;
      v1 = v5 + sub_C018D070((*off_C00E4230)[9102]);
      if ( v1 <= 0 )
        v1 = 0;
      if ( v1 != 0 )
        v4 = word_C00E93B0[v1 & 0x3FF] << 16 >> (v1 >> 10);
      else
        v4 = 0x7FFFFFFF;
      (*off_C00E4230)[6318] = v4 >> 13;
    }
    else
    {
      v2 = LOWORD((*off_C00E4230)[9103])
         + (*((uint8_t *)&(*off_C00E4230)[6426] + LOBYTE((*off_C00E4230)[9104])) << 6);
      if ( v2 <= 0 )
        v2 = 0;
      if ( v2 != 0 )
        v3 = word_C00E93B0[v2 & 0x3FF] << 16 >> (v2 >> 10);
      else
        v3 = 0x7FFFFFFF;
      (*off_C00E4230)[6318] = v3 >> 15;
    }
    if ( (*off_C00E4230)[6318] < 32 )
      (*off_C00E4230)[6318] = 32;
    return (int *)sub_C019A590(
                    BYTE2((*off_C00E4230)[9256]),
                    ((unsigned int)(*off_C00E4230)[6318] >> 1) & 0x7FFF,
                    0x400000);
  }
  return result;
}
int *sub_C018AC80()
{
  int *result; 
  int16_t v1; 

  result = (int *)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) != 0 )
  {
    v1 = 508 * *((char *)&(*off_C00E4230)[6490] + LOBYTE((*off_C00E4230)[9104]));
    return (int *)sub_C019A590(LOBYTE((*off_C00E4230)[9257]), v1, 0x400000);
  }
  return result;
}
int *sub_C018ACF0()
{
  int *result; 
  int16_t v1; 
  int16_t v2; 

  result = (int *)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) != 0 )
  {
    v1 = (127 - *((uint8_t *)&(*off_C00E4230)[6522] + LOBYTE((*off_C00E4230)[9104]))) << 6;
    if ( v1 != 0 )
      v2 = word_C00E93B0[v1 & 0x3FF] >> (v1 >> 10);
    else
      v2 = 0x7FFF;
    return (int *)sub_C019A590(LOBYTE((*off_C00E4230)[9256]), v2, 0x400000);
  }
  return result;
}
int *sub_C018ADA0()
{
  int *result; 
  int16_t v1; 
  int16_t v2; 

  result = (int *)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) != 0 )
  {
    v1 = (127 - *((uint8_t *)&(*off_C00E4230)[6554] + LOBYTE((*off_C00E4230)[9104]))) << 6;
    if ( v1 != 0 )
      v2 = word_C00E93B0[v1 & 0x3FF] >> (v1 >> 10);
    else
      v2 = 0x7FFF;
    return (int *)sub_C019A590(BYTE1((*off_C00E4230)[9256]), v2, 0x400000);
  }
  return result;
}
int sub_C018AE50()
{
  int16_t v1; 

  v1 = word_C00E9CB0[*((uint8_t *)&(*off_C00E4230)[6586] + BYTE1((*off_C00E4230)[9104]))];
  return sub_C019A590(HIBYTE((*off_C00E4230)[9216]), v1, 0x400000);
}
int sub_C018AEB0()
{
  int16_t v1; 

  v1 = word_C00E9CB0[*((uint8_t *)&(*off_C00E4230)[6618] + BYTE1((*off_C00E4230)[9104]))];
  return sub_C019A590(LOBYTE((*off_C00E4230)[9217]), v1, 0x400000);
}
int sub_C018AF10()
{
  int v1; 
  int16_t v2; 

  v2 = word_C00E9CB0[*((uint8_t *)&(*off_C00E4230)[6650] + BYTE1((*off_C00E4230)[9104]))];
  if ( BYTE2((*off_C00E4230)[5551]) != 0 )
  {
    if ( BYTE1((*off_C00E4230)[5551]) == 0 )
      v2 = -v2;
    sub_C019A590(BYTE2((*off_C00E4230)[9217]), v2, 0x400000);
    v1 = sub_C019A590(BYTE1((*off_C00E4230)[9217]), 0, 0x400000);
    return sub_C018B020(v1);
  }
  else
  {
    if ( BYTE1((*off_C00E4230)[5551]) == 1 )
      v2 = -v2;
    sub_C019A590(BYTE2((*off_C00E4230)[9217]), 0, 0x400000);
    return sub_C019A590(BYTE1((*off_C00E4230)[9217]), v2, 0x400000);
  }
}
int sub_C018B020()
{
  int result; 
  int16_t v1; 
  int v2; 
  int v3; 
  int16_t v4; 
  int16_t v5; 
  int16_t v6; 

  result = BYTE2((*off_C00E4230)[5551]);
  if ( BYTE2((*off_C00E4230)[5551]) != 0 )
  {
    if ( BYTE2((*off_C00E4230)[5551]) == 2 || BYTE2((*off_C00E4230)[5551]) == 4 )
    {
      v3 = ((*off_C00E4230)[9102] * *((uint8_t *)&(*off_C00E4230)[6682] + LOBYTE((*off_C00E4230)[9104]))) >> 7;
    }
    else if ( *((uint8_t *)&(*off_C00E4230)[6682] + LOBYTE((*off_C00E4230)[9104])) >= 0x10u )
    {
      v4 = 101 * (127 - *((uint8_t *)&(*off_C00E4230)[6682] + LOBYTE((*off_C00E4230)[9104])));
      if ( v4 != 0 )
        v2 = word_C00E93B0[v4 & 0x3FF] << 16 >> (v4 >> 10);
      else
        v2 = 0x7FFFFFFF;
      v3 = v2 >> 15;
    }
    else
    {
      v3 = 2 * *((uint8_t *)&(*off_C00E4230)[6682] + LOBYTE((*off_C00E4230)[9104]));
    }
    if ( v3 >= 32 )
    {
      if ( (*off_C00E4230)[9102] - 128 >= v3 )
      {
        v1 = sub_C018D070(v3 - 32);
        v5 = v1 - sub_C018D070((*off_C00E4230)[9102] - 128);
        if ( v5 != 0 )
          v6 = word_C00E93B0[v5 & 0x3FF] >> (v5 >> 10);
        else
          v6 = 0x7FFF;
      }
      else
      {
        v6 = 0x7FFF;
      }
    }
    else
    {
      v6 = 0;
    }
    return sub_C019A590(*((uint8_t *)&(*off_C00E4230)[6327] + BYTE2((*off_C00E4230)[9104]) + 3), v6, 0x400000);
  }
  return result;
}
int sub_C018B210()
{
  int16_t v0; 
  int16_t v1; 
  int16_t v2; 
  int v4; 
  int16_t v5; 
  int16_t v6; 
  int16_t v7; 

  if ( BYTE1((*off_C00E4230)[5560]) == 1 )
  {
    v4 = ((*off_C00E4230)[9102] * *((uint8_t *)&(*off_C00E4230)[6746] + LOBYTE((*off_C00E4230)[9104]))) >> 9;
  }
  else
  {
    v0 = LOWORD((*off_C00E4230)[9103])
       + ((255 - *((uint8_t *)&(*off_C00E4230)[6746] + LOBYTE((*off_C00E4230)[9104]))) << 6);
    if ( v0 <= 0 )
      v0 = 0;
    if ( v0 != 0 )
      v4 = word_C00E93B0[v0 & 0x3FF] >> (v0 >> 10);
    else
      v4 = 0x7FFF;
  }
  if ( v4 >= 32 )
  {
    if ( ((*off_C00E4230)[9102] >> 1) - 64 >= v4 )
    {
      v1 = sub_C018D070(v4 - 32);
      v5 = v1 - sub_C018D070((*off_C00E4230)[9102] - 128);
      if ( v5 != 0 )
        v6 = word_C00E93B0[v5 & 0x3FF] >> (v5 >> 10);
      else
        v6 = 0x7FFF;
      if ( v6 <= 0x3FFF )
      {
        v2 = v6;
        if ( v6 <= 0 )
          v2 = 0;
        v7 = v2;
      }
      else
      {
        v7 = 0x3FFF;
      }
    }
    else
    {
      v7 = 0x4000;
    }
  }
  else
  {
    v7 = 0;
  }
  return sub_C019A590(*((uint8_t *)&(*off_C00E4230)[6327] + BYTE2((*off_C00E4230)[9104]) + 1), v7, 0x400000);
}
int sub_C018B400()
{
  int16_t v1; 
  int16_t v2; 

  if ( BYTE2((*off_C00E4230)[5582]) > (unsigned int)LOBYTE((*off_C00E4230)[9104]) )
  {
    v2 = 0;
  }
  else if ( *((uint8_t *)&(*off_C00E4230)[6874] + LOBYTE((*off_C00E4230)[9104])) == 127 )
  {
    v2 = 32766;
  }
  else
  {
    v1 = *((uint8_t *)&(*off_C00E4230)[6874] + LOBYTE((*off_C00E4230)[9104]));
    v2 = 129 * ((v1 * (v1 + 131)) >> 7);
  }
  if ( LOBYTE((*off_C00E4230)[6326]) == 1 )
  {
    sub_C019A350(4194368, 0x7FFF - v2);
    sub_C019A350(4194370, -v2);
    return sub_C019A350(4194310, BYTE2((*off_C00E4230)[9215]) | 0xA200);
  }
  else
  {
    sub_C019A350(4194368, -v2);
    sub_C019A350(4194370, 0x7FFF - v2);
    return sub_C019A350(4194310, BYTE1((*off_C00E4230)[9215]) | 0xA200);
  }
}
int sub_C018B560()
{
  int16_t v1; 

  v1 = word_C00E9D30[*((char *)&(*off_C00E4230)[6938] + LOBYTE((*off_C00E4230)[9104]))];
  return sub_C019A590(HIBYTE((*off_C00E4230)[9221]), v1, 0x400000);
}
int sub_C018B5C0()
{
  int16_t v1; 

  v1 = 258 * *((uint8_t *)&(*off_C00E4230)[6906] + LOBYTE((*off_C00E4230)[9104]));
  return sub_C019A590(BYTE2((*off_C00E4230)[9222]), v1, 0x400000);
}
int sub_C018B630()
{
  int16_t v1; 

  if ( LOBYTE((*off_C00E4230)[5592]) != 0 )
    v1 = 0x7FFF;
  else
    v1 = 0x8000;
  return sub_C019A590(LOBYTE((*off_C00E4230)[9223]), v1, 0x400000);
}
int sub_C018B690()
{
  char v0; 
  int16_t v2; 

  v0 = (BYTE1((*off_C00E4230)[5592]) & 0x3F) - (BYTE1((*off_C00E4230)[5592]) & 0x40);
  if ( 2 * v0 <= 0 )
    v2 = v0 << 9;
  else
    v2 = 516 * v0;
  return sub_C019A590(HIBYTE((*off_C00E4230)[9222]), v2, 0x400000);
}
int sub_C018B720()
{
  int16_t v1; 
  int16_t v2; 

  v1 = 32 * (63 - *((char *)&(*off_C00E4230)[6970] + LOBYTE((*off_C00E4230)[9104])));
  if ( v1 != 0 )
    v2 = word_C00E93B0[v1 & 0x3FF] >> (v1 >> 10);
  else
    v2 = 0x7FFF;
  return sub_C019A590(HIBYTE((*off_C00E4230)[9219]), v2, 0x400000);
}
int sub_C018B7B0()
{
  int16_t v1; 

  v1 = 258 * BYTE2((*off_C00E4230)[5598]);
  return sub_C019A590(LOBYTE((*off_C00E4230)[9222]), v1, 0x400000);
}
int sub_C018B800()
{
  int16_t v1; 

  v1 = 258 * HIBYTE((*off_C00E4230)[5598]);
  return sub_C019A590(BYTE2((*off_C00E4230)[9220]), v1, 0x400000);
}
int sub_C018B850()
{
  int16_t v1; 

  v1 = 258 * LOBYTE((*off_C00E4230)[5599]);
  return sub_C019A590(HIBYTE((*off_C00E4230)[9220]), v1, 0x400000);
}
int *sub_C018B8A0()
{
  int *result; 
  int16_t v1; 

  if ( BYTE1((*off_C00E4230)[5599]) == 1 )
  {
    if ( HIBYTE((*off_C00E4230)[5625]) != 0 )
      BYTE2((*off_C00E4230)[9090]) = 11;
    else
      BYTE2((*off_C00E4230)[9090]) = 14;
  }
  else if ( HIBYTE((*off_C00E4230)[5625]) != 0 )
  {
    BYTE2((*off_C00E4230)[9090]) = 10;
  }
  else
  {
    BYTE2((*off_C00E4230)[9090]) = 13;
  }
  result = (int *)off_C00E4230;
  if ( ((*off_C00E4230)[9105] & 1) == 0 )
  {
    v1 = (*off_C00E4230)[9105];
    LOBYTE(v1) = v1 | 2;
    LOWORD((*off_C00E4230)[9105]) = v1;
    sub_C01861C0(0, 0x1Au);
    result = (int *)off_C00E4230;
    LOWORD((*off_C00E4230)[9105]) &= ~2u;
  }
  return result;
}
int sub_C018B980()
{
  int16_t v1; 

  v1 = 258 * HIBYTE((*off_C00E4230)[5599]);
  return sub_C019A590(BYTE1((*off_C00E4230)[9222]), v1, 0x400000);
}
int sub_C018B9D0()
{
  int16_t v1; 

  v1 = 258 * LOBYTE((*off_C00E4230)[5600]);
  return sub_C019A590(BYTE1((*off_C00E4230)[9223]), v1, 0x400000);
}
int sub_C018BA20()
{
  int16_t v0; 
  int v2; 

  v0 = ((127 - *((uint8_t *)&(*off_C00E4230)[7034] + LOBYTE((*off_C00E4230)[9104]))) << 6)
     - HIWORD((*off_C00E4230)[6328]);
  if ( v0 <= 0 )
    v0 = 0;
  if ( v0 != 0 )
    v2 = word_C00E93B0[v0 & 0x3FF] >> (v0 >> 10);
  else
    v2 = 0x7FFF;
  return sub_C019A590(BYTE2((*off_C00E4230)[9223]), (uint16_t)(v2 >> 1), 0x400000);
}
int sub_C018BAE0()
{
  int16_t v1; 

  if ( (int16_t)(2 * *((char *)&(*off_C00E4230)[7066] + LOBYTE((*off_C00E4230)[9104]))) <= 0 )
    v1 = *((char *)&(*off_C00E4230)[7066] + LOBYTE((*off_C00E4230)[9104])) << 9;
  else
    v1 = 516 * *((char *)&(*off_C00E4230)[7066] + LOBYTE((*off_C00E4230)[9104]));
  return sub_C019A590(HIBYTE((*off_C00E4230)[9223]), v1, 0x400000);
}
int *sub_C018BB60()
{
  int *result; 

  if ( BYTE1((*off_C00E4230)[5599]) == 1 )
  {
    result = (int *)off_C00E4230;
    if ( HIBYTE((*off_C00E4230)[5625]) != 0 )
      BYTE2((*off_C00E4230)[9090]) = 11;
    else
      BYTE2((*off_C00E4230)[9090]) = 14;
  }
  else
  {
    result = (int *)off_C00E4230;
    if ( HIBYTE((*off_C00E4230)[5625]) != 0 )
      BYTE2((*off_C00E4230)[9090]) = 10;
    else
      BYTE2((*off_C00E4230)[9090]) = 13;
  }
  return result;
}
int sub_C018BBF0()
{
  int16_t v1; 

  if ( *((char *)&(*off_C00E4230)[7482] + LOBYTE((*off_C00E4230)[9104])) < 0 )
    v1 = -word_C00E9CAE[-2 * *((char *)&(*off_C00E4230)[7482] + LOBYTE((*off_C00E4230)[9104]))];
  else
    v1 = word_C00E9CB0[2 * *((char *)&(*off_C00E4230)[7482] + LOBYTE((*off_C00E4230)[9104]))];
  return sub_C019A590(BYTE1((*off_C00E4230)[9221]), v1, 0x400000);
}
int sub_C018BCA0()
{
  int16_t v0; 
  int16_t v2; 

  v0 = ((127 - *((uint8_t *)&(*off_C00E4230)[7514] + LOBYTE((*off_C00E4230)[9104]))) << 6)
     - HIWORD((*off_C00E4230)[6328]);
  if ( v0 <= 0 )
    v0 = 0;
  if ( v0 != 0 )
    v2 = word_C00E93B0[v0 & 0x3FF] >> (v0 >> 10);
  else
    v2 = 0x7FFF;
  return sub_C019A590(LOBYTE((*off_C00E4230)[9221]), v2, 0x400000);
}
int16_t sub_C018BD60()
{
  int16_t result; 

  if ( ((*off_C00E4230)[9105] & 1) != 0 )
    return sub_C018C050();
  result = (*off_C00E4230)[9105];
  LOBYTE(result) = result | 0x40;
  LOWORD((*off_C00E4230)[9105]) = result;
  return result;
}
int sub_C018BDB0()
{
  int result; 

  switch ( LOWORD((*off_C00E4230)[9917]) )
  {
    case 0:
    case 3:
      result = 258 * *((uint8_t *)&(*off_C00E4230)[7674] + LOBYTE((*off_C00E4230)[9104]));
      HIWORD((*off_C00E4230)[9917]) = result;
      break;
    case 1:
    case 2:
    case 4:
    case 5:
      result = (258 * *((uint8_t *)&(*off_C00E4230)[7674] + LOBYTE((*off_C00E4230)[9104]))) >> 1;
      HIWORD((*off_C00E4230)[9917]) = result;
      break;
    default:
      result = SLOWORD((*off_C00E4230)[9917]);
      break;
  }
  return result;
}
int sub_C018BEB0()
{
  int result; 
  int *v1; 
  int *v2; 
  int *v3; 
  int *v4; 
  int *v5; 
  int *v6; 
  int v7; 

  result = SLOWORD((*off_C00E4230)[9917]);
  switch ( LOWORD((*off_C00E4230)[9917]) )
  {
    case 0:
      v1 = (int *)off_C00E4230;
      LOBYTE(v1) = BYTE1((*off_C00E4230)[9234]);
      sub_C019E7F0((*off_C00E4230)[6325], v1, 63, 0x400000);
      goto LABEL_9;
    case 1:
      v2 = (int *)off_C00E4230;
      LOBYTE(v2) = BYTE1((*off_C00E4230)[9234]);
      sub_C019E7F0((*off_C00E4230)[6325], v2, 159, 0x400000);
      goto LABEL_9;
    case 2:
      v3 = (int *)off_C00E4230;
      LOBYTE(v3) = BYTE1((*off_C00E4230)[9234]);
      sub_C019E7F0((*off_C00E4230)[6325], v3, 158, 0x400000);
      goto LABEL_9;
    case 3:
      v4 = (int *)off_C00E4230;
      LOBYTE(v4) = BYTE1((*off_C00E4230)[9234]);
      sub_C019E7F0((*off_C00E4230)[6325], v4, 62, 0x400000);
      goto LABEL_9;
    case 4:
      v5 = (int *)off_C00E4230;
      LOBYTE(v5) = BYTE1((*off_C00E4230)[9234]);
      sub_C019E7F0((*off_C00E4230)[6325], v5, 157, 0x400000);
      goto LABEL_9;
    case 5:
      v6 = (int *)off_C00E4230;
      LOBYTE(v6) = BYTE1((*off_C00E4230)[9234]);
      sub_C019E7F0((*off_C00E4230)[6325], v6, 61, 0x400000);
LABEL_9:
      HIWORD(v7) = HIWORD(off_C00E4230);
      LOWORD(v7) = HIWORD((*off_C00E4230)[9917]);
      result = sub_C019A590(BYTE1((*off_C00E4230)[9234]), v7, 0x400000);
      break;
    default:
      return result;
  }
  return result;
}
int sub_C018C050()
{
  int v0; 
  int result; 
  int v2; 
  int v3; 

  LOWORD((*off_C00E4230)[9917]) = LOBYTE((*off_C00E4230)[5669]);
  if ( SLOWORD((*off_C00E4230)[9917]) <= 5 )
  {
    v0 = SLOWORD((*off_C00E4230)[9917]);
    if ( v0 <= 0 )
      LOWORD(v0) = 0;
    LOWORD((*off_C00E4230)[9917]) = v0;
  }
  else
  {
    LOWORD((*off_C00E4230)[9917]) = 5;
  }
  HIWORD((*off_C00E4230)[9919]) = LOWORD((*off_C00E4230)[9917]) == 1
                               || LOWORD((*off_C00E4230)[9917]) == 4
                               || LOWORD((*off_C00E4230)[9917]) == 5;
  sub_C018BDB0();
  if ( ((*off_C00E4230)[9105] & 1) == 0 && ((*off_C00E4230)[9105] & 0x200) == 0 )
  {
    sub_C018CF70();
    sub_C019A590(HIBYTE((*off_C00E4230)[9234]), 0x7FFF, 0x400000);
    sub_C019A7B0(30, 0, 0x400000);
  }
  sub_C018BEB0();
  result = (int)off_C00E4230;
  if ( ((*off_C00E4230)[9105] & 1) == 0 )
  {
    result = ((*off_C00E4230)[9105] & 0x200) != 0;
    if ( ((*off_C00E4230)[9105] & 0x200) == 0 )
    {
      v2 = sub_C01A4090(20);
      v3 = sub_C018C240(v2);
      sub_C018CF60(v3);
      return sub_C019A7B0(30, 17, 0x400000);
    }
  }
  return result;
}
int sub_C018C200()
{
  int v0; 

  sub_C018BDB0();
  HIWORD(v0) = HIWORD(off_C00E4230);
  LOWORD(v0) = HIWORD((*off_C00E4230)[9917]);
  return sub_C019A590(BYTE1((*off_C00E4230)[9234]), v0, 0x400000);
}
int sub_C018C240()
{
  int16_t v0; 
  int16_t v2; 

  v0 = *((uint8_t *)&(*off_C00E4230)[7706] + LOBYTE((*off_C00E4230)[9104]));
  if ( 68 * (127 - v0) == 0xFE80 )
    v2 = 0x7FFF;
  else
    v2 = word_C00E93B0[(68 * (127 - v0) + 384) & 0x3FF] >> ((int16_t)(68 * (127 - v0) + 384) >> 10);
  return sub_C019A590(HIBYTE((*off_C00E4230)[9234]), v2, 0x400000);
}
int sub_C018C2F0()
{
  int16_t v1; 
  int16_t v2; 

  v1 = (63 - *((char *)&(*off_C00E4230)[7738] + LOBYTE((*off_C00E4230)[9104]))) << 6;
  if ( v1 != 0 )
    v2 = word_C00E93B0[v1 & 0x3FF] >> (v1 >> 10);
  else
    v2 = 0x7FFF;
  return sub_C019A590(LOBYTE((*off_C00E4230)[9235]), v2, 0x400000);
}
int16_t sub_C018C380()
{
  int16_t result; 

  if ( ((*off_C00E4230)[9105] & 1) != 0 )
    return sub_C018C3D0();
  result = (*off_C00E4230)[9105];
  LOBYTE(result) = result | 0x80;
  LOWORD((*off_C00E4230)[9105]) = result;
  return result;
}
int sub_C018C3D0()
{
  int result; 
  int *v1; 
  int *v2; 
  int *v3; 
  int *v4; 
  int *v5; 
  int *v6; 
  int16_t v7; 

  result = (int)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) != 0 )
  {
    if ( ((*off_C00E4230)[9105] & 1) == 0 && ((*off_C00E4230)[9105] & 0x200) == 0 )
    {
      sub_C018CF70();
      sub_C019A7B0(30, 0, 0x400000);
    }
    switch ( LOBYTE((*off_C00E4230)[5677]) )
    {
      case 0:
        v1 = (int *)off_C00E4230;
        LOBYTE(v1) = BYTE2((*off_C00E4230)[9254]);
        sub_C019E7F0((*off_C00E4230)[6325], v1, 63, 0x400000);
        v7 = 0x7FFF;
        goto LABEL_14;
      case 1:
        v2 = (int *)off_C00E4230;
        LOBYTE(v2) = BYTE2((*off_C00E4230)[9254]);
        sub_C019E7F0((*off_C00E4230)[6325], v2, 159, 0x400000);
        v7 = 0x4000;
        goto LABEL_14;
      case 2:
        v3 = (int *)off_C00E4230;
        LOBYTE(v3) = BYTE2((*off_C00E4230)[9254]);
        sub_C019E7F0((*off_C00E4230)[6325], v3, 158, 0x400000);
        v7 = 0x4000;
        goto LABEL_14;
      case 3:
        v4 = (int *)off_C00E4230;
        LOBYTE(v4) = BYTE2((*off_C00E4230)[9254]);
        sub_C019E7F0((*off_C00E4230)[6325], v4, 62, 0x400000);
        v7 = 0x7FFF;
        goto LABEL_14;
      case 4:
        v5 = (int *)off_C00E4230;
        LOBYTE(v5) = BYTE2((*off_C00E4230)[9254]);
        sub_C019E7F0((*off_C00E4230)[6325], v5, 157, 0x400000);
        v7 = 0x4000;
        goto LABEL_14;
      case 5:
        v6 = (int *)off_C00E4230;
        LOBYTE(v6) = BYTE2((*off_C00E4230)[9254]);
        sub_C019E7F0((*off_C00E4230)[6325], v6, 61, 0x400000);
        v7 = 0x4000;
LABEL_14:
        sub_C019A590(BYTE2((*off_C00E4230)[9254]), v7, 0x400000);
        result = (int)off_C00E4230;
        if ( ((*off_C00E4230)[9105] & 1) == 0 )
        {
          result = ((*off_C00E4230)[9105] & 0x200) != 0;
          if ( ((*off_C00E4230)[9105] & 0x200) == 0 )
            result = sub_C019A7B0(30, 17, 0x400000);
        }
        break;
      default:
        result = (int)off_C00E4230;
        break;
    }
  }
  return result;
}
int *sub_C018C630()
{
  int *result; 
  int16_t v1; 
  int16_t v2; 

  result = (int *)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) != 0 )
  {
    v1 = *((uint8_t *)&(*off_C00E4230)[7770] + LOBYTE((*off_C00E4230)[9104]));
    if ( 68 * (127 - v1) == 0xFE80 )
      v2 = 0x7FFF;
    else
      v2 = word_C00E93B0[(68 * (127 - v1) + 384) & 0x3FF] >> ((int16_t)(68 * (127 - v1) + 384) >> 10);
    return (int *)sub_C019A590(BYTE1((*off_C00E4230)[9255]), v2, 0x400000);
  }
  return result;
}
int *sub_C018C6F0()
{
  int *result; 
  int16_t v1; 
  int16_t v2; 

  result = (int *)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) != 0 )
  {
    v1 = (63 - *((char *)&(*off_C00E4230)[7802] + LOBYTE((*off_C00E4230)[9104]))) << 6;
    if ( v1 != 0 )
      v2 = word_C00E93B0[v1 & 0x3FF] >> (v1 >> 10);
    else
      v2 = 0x7FFF;
    return (int *)sub_C019A590(BYTE2((*off_C00E4230)[9255]), v2, 0x400000);
  }
  return result;
}
int *sub_C018C7A0()
{
  int *result; 
  int v1; 
  int v2; 
  int16_t v3; 

  result = (int *)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) != 0 )
  {
    v1 = word_C00E9BB0[LOBYTE((*off_C00E4230)[9104])];
    if ( v1 <= (int16_t)(258 * (127 - HIBYTE((*off_C00E4230)[5679]))) )
      LOWORD(v1) = 258 * (127 - HIBYTE((*off_C00E4230)[5679]));
    v3 = v1;
    HIWORD(v2) = HIWORD(off_C00E4230);
    LOWORD(v2) = word_C00EA020[LOBYTE((*off_C00E4230)[9104])];
    sub_C019A590(HIBYTE((*off_C00E4230)[9254]), v2, 0x400000);
    return (int *)sub_C019A590(LOBYTE((*off_C00E4230)[9255]), v3, 0x400000);
  }
  return result;
}
int *sub_C018C870()
{
  int *result; 
  int16_t v1; 

  result = (int *)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) != 0 )
  {
    v1 = word_C00E9CB0[*((uint8_t *)&(*off_C00E4230)[7834] + LOBYTE((*off_C00E4230)[9104]))];
    return (int *)sub_C019A590(HIBYTE((*off_C00E4230)[9255]), v1, 0x400000);
  }
  return result;
}
int16_t sub_C018C8E0()
{
  int v0; 
  int16_t result; 

  if ( ((*off_C00E4230)[9105] & 1) != 0 )
  {
    v0 = sub_C018CB80();
    return sub_C018CA90(v0);
  }
  else
  {
    result = (*off_C00E4230)[9105];
    HIBYTE(result) |= 1u;
    LOWORD((*off_C00E4230)[9105]) = result;
  }
  return result;
}
int sub_C018C930()
{
  int v0; 

  if ( SLOWORD((*off_C00E4230)[9918]) <= 3 )
  {
    v0 = SLOWORD((*off_C00E4230)[9918]);
    if ( v0 <= 0 )
      LOWORD(v0) = 0;
    LOWORD((*off_C00E4230)[9918]) = v0;
  }
  else
  {
    LOWORD((*off_C00E4230)[9918]) = 3;
  }
  sub_C019A350(4194368, 0);
  sub_C019A350(4194370, 0);
  sub_C019A350(4194372, 0);
  sub_C019A350(4194374, SHIWORD((*off_C00E4230)[9918]));
  sub_C019A350(4194376, 0);
  if ( LOWORD((*off_C00E4230)[9918]) == 3 )
  {
    sub_C019A350(4194368, SLOWORD((*off_C00E4230)[9919]));
    sub_C019A350(4194376, SLOWORD((*off_C00E4230)[9919]));
  }
  else
  {
    sub_C019A350(
      (uint16_t)word_C00F20D0[2 - SLOWORD((*off_C00E4230)[9918])] | 0x400000,
      SLOWORD((*off_C00E4230)[9919]));
  }
  return sub_C019A350(4194310, LOBYTE((*off_C00E4230)[9237]) | 0xA500);
}
int sub_C018CA90()
{
  int v0; 
  int result; 

  LOWORD((*off_C00E4230)[9918]) = BYTE2((*off_C00E4230)[5684]);
  if ( SLOWORD((*off_C00E4230)[9918]) <= 3 )
  {
    v0 = SLOWORD((*off_C00E4230)[9918]);
    if ( v0 <= 0 )
      LOWORD(v0) = 0;
    LOWORD((*off_C00E4230)[9918]) = v0;
  }
  else
  {
    LOWORD((*off_C00E4230)[9918]) = 3;
  }
  result = ((*off_C00E4230)[9105] & 0x400) != 0;
  if ( result != 1 )
  {
    if ( ((*off_C00E4230)[9105] & 1) == 0 )
    {
      sub_C018CF70();
      sub_C019A7B0(30, 0, 0x400000);
    }
    sub_C018C930();
    result = (int)off_C00E4230;
    if ( ((*off_C00E4230)[9105] & 1) == 0 )
      return sub_C019A7B0(30, 17, 0x400000);
  }
  return result;
}
int sub_C018CB80()
{
  int v0; 
  int v1; 
  int v2; 
  int v3; 
  int result; 
  int16_t v5; 
  int16_t v6; 
  int16_t v7; 
  int16_t v8; 
  int16_t v9; 

  v9 = (char)((HIBYTE((*off_C00E4230)[5688]) & 0x3F) - (HIBYTE((*off_C00E4230)[5688]) & 0x40));
  if ( 2 * (64 - v9 - (v9 >> 5)) <= 127 )
  {
    v0 = 2 * (64 - v9 - (v9 >> 5));
    if ( v0 <= 0 )
      LOWORD(v0) = 0;
    v8 = v0;
  }
  else
  {
    v8 = 127;
  }
  if ( 2 * (64 - v9 - (v9 >> 5)) <= 127 )
  {
    v1 = 2 * (64 - v9 - (v9 >> 5));
    if ( v1 <= 0 )
      LOWORD(v1) = 0;
    v7 = v1;
  }
  else
  {
    v7 = 127;
  }
  HIWORD((*off_C00E4230)[9918]) = (v8 << 8) + 2 * v7;
  if ( 2 * v9 + 128 <= 127 )
  {
    v2 = 2 * v9 + 128;
    if ( v2 <= 0 )
      LOWORD(v2) = 0;
    v6 = v2;
  }
  else
  {
    v6 = 127;
  }
  if ( 2 * v9 + 128 <= 127 )
  {
    v3 = 2 * v9 + 128;
    if ( v3 <= 0 )
      LOWORD(v3) = 0;
    v5 = v3;
  }
  else
  {
    v5 = 127;
  }
  LOWORD((*off_C00E4230)[9919]) = (v6 << 8) + 2 * v5;
  result = ((*off_C00E4230)[9105] & 0x400) != 0;
  if ( result != 1 )
  {
    result = (int)off_C00E4230;
    if ( ((*off_C00E4230)[9105] & 1) == 0 )
      return sub_C018C930();
  }
  return result;
}
int sub_C018CD40()
{
  int result; 
  int16_t v1; 

  result = ((*off_C00E4230)[9105] & 0x400) != 0;
  if ( result != 1 )
  {
    v1 = word_C00E9CB0[HIBYTE((*off_C00E4230)[5684])];
    return sub_C019A590(BYTE2((*off_C00E4230)[9235]), v1, 0x400000);
  }
  return result;
}
int *sub_C018CDB0()
{
  int *result; 
  int16_t v1; 

  BYTE1((*off_C00E4230)[9094]) = LOBYTE((*off_C00E4230)[5685]) == 1;
  result = (int *)off_C00E4230;
  if ( ((*off_C00E4230)[9105] & 1) == 0 )
  {
    v1 = (*off_C00E4230)[9105];
    LOBYTE(v1) = v1 | 2;
    LOWORD((*off_C00E4230)[9105]) = v1;
    sub_C01861C0(0, 0x29u);
    result = (int *)off_C00E4230;
    LOWORD((*off_C00E4230)[9105]) &= ~2u;
  }
  return result;
}
int sub_C018CE40()
{
  char v0; 
  int16_t v1; 
  int16_t v3; 
  int16_t v4; 
  int16_t v5; 

  v3 = *((uint8_t *)&(*off_C00E4230)[7930] + LOBYTE((*off_C00E4230)[9104]));
  v0 = (*((uint8_t *)&(*off_C00E4230)[4947] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) & 0x7F) - 64;
  if ( v0 >= 0 )
  {
    if ( v0 > 0
      && (int16_t)(2 * v0 - 16) > (int)*((uint8_t *)&(*off_C00E4230)[7930] + LOBYTE((*off_C00E4230)[9104])) )
    {
      v3 = 2 * v0 - 16;
    }
  }
  else
  {
    v1 = v3 + 2 * v0;
    if ( v1 <= 0 )
      v1 = 0;
    v3 = v1;
  }
  v4 = 32 * v3;
  if ( v4 != 0 )
    v5 = word_C00E93B0[v4 & 0x3FF] >> (v4 >> 10);
  else
    v5 = 0x7FFF;
  return sub_C019A590(LOBYTE((*off_C00E4230)[9236]), v5, 0x400000);
}
void sub_C018CF60()
{
  ;
}
int sub_C018CF70()
{
  int16_t i; 

  sub_C019A7B0(30, 36, 0x400000);
  sub_C019A590(HIBYTE((*off_C00E4230)[9217]), 0, 0x400000);
  for ( i = 36; i > 17; i -= 4 )
  {
    sub_C019A7B0(30, i, 0x400000);
    sub_C01A4090(20);
  }
  sub_C01A4090(50);
  sub_C019A7B0(30, 0, 0x400000);
  return sub_C019A7B0(30, 17, 0x400000);
}
int *sub_C018D020()
{
  int *result; 

  sub_C019A7B0(18, 23, 0x400000);
  sub_C019A590(HIBYTE((*off_C00E4230)[9224]), 0, 0x400000);
  result = (int *)off_C00E4230;
  LOWORD((*off_C00E4230)[9105]) &= ~0x20u;
  return result;
}
int sub_C018D070(int a1)
{
  int16_t v2; 
  int16_t i; 

  for ( i = 0; i <= 16 && ((0x8000 >> i) & a1) == 0; ++i )
    ;
  if ( i < 6 )
    v2 = word_C00E8BB0[(a1 >> (5 - i)) & 0x3FF];
  else
    v2 = word_C00E8BB0[(a1 << (i - 5)) & 0x3FF];
  return v2 | (i << 10);
}
int sub_C018D120(int16_t a1)
{
  int16_t v2; 
  int16_t v3; 
  int16_t v4; 

  v3 = 0;
  v4 = 15;
  while ( v3 <= 15 && ((0x4000 >> v3) & a1) == 0 )
  {
    ++v3;
    --v4;
  }
  if ( v4 <= 10 )
    v2 = word_C00E8BB0[(a1 << (11 - v4)) & 0x3FF];
  else
    v2 = word_C00E8BB0[(a1 >> (v4 - 11)) & 0x3FF];
  return v2 | (v3 << 10);
}
int sub_C018D1E0()
{
  int *v0; 

  sub_C018D760();
  v0 = (int *)off_C00E4230;
  LOBYTE(v0) = (*off_C00E4230)[5887];
  return sub_C018D210(v0);
}
int sub_C018D210(uint8_t a1)
{
  int result; 
  int16_t v2; 

  result = a1;
  if ( (a1 & 1) != 0 )
  {
    switch ( a1 & 0xF0 )
    {
      case 0x80:
        result = (int)off_C00E4230;
        if ( HIBYTE((*off_C00E4230)[9105]) == 0 )
          result = sub_C018D400();
        break;
      case 0x90:
        result = (int)off_C00E4230;
        if ( HIBYTE((*off_C00E4230)[9105]) == 0 )
        {
          v2 = (*off_C00E4230)[9105];
          LOBYTE(v2) = v2 | 4;
          LOWORD((*off_C00E4230)[9105]) = v2;
          sub_C018D430();
          result = (int)off_C00E4230;
          LOWORD((*off_C00E4230)[9105]) &= ~4u;
        }
        break;
      case 0xA0:
        result = (int)off_C00E4230;
        if ( HIBYTE((*off_C00E4230)[9105]) == 0 )
          result = sub_C018E100();
        break;
      case 0xC0:
        result = sub_C018E120();
        break;
      case 0xD0:
        result = (int)off_C00E4230;
        if ( HIBYTE((*off_C00E4230)[9105]) == 0 )
          result = sub_C018E140();
        break;
      case 0xE0:
        result = (int)off_C00E4230;
        if ( HIBYTE((*off_C00E4230)[9105]) == 0 )
          result = sub_C018E1E0();
        break;
      case 0xF0:
        result = sub_C018E520();
        break;
      default:
        result = sub_C018E6D0(1);
        break;
    }
  }
  return result;
}
int *sub_C018D400()
{
  int v0; 
  int *result; 

  v0 = sub_C018E050();
  sub_C019A160(v0);
  result = (int *)off_C00E4230;
  LOWORD((*off_C00E4230)[9105]) &= ~8u;
  return result;
}
int *sub_C018D430()
{
  int *result; 
  int16_t v1; 
  int16_t v2; 
  int16_t v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  int v11; 
  int v12; 
  int v13; 
  int v14; 
  int v15; 
  int v16; 
  uint8_t v17; 
  char v18; 

  result = (int *)off_C00E4230;
  if ( HIBYTE((*off_C00E4230)[6329]) == 0 )
  {
    result = (int *)off_C00E4230;
    if ( ((*off_C00E4230)[9105] & 1) == 0 )
    {
      if ( ((*off_C00E4230)[6329] & 0x10000) != 0 )
        sub_C01A40B0(5, 1);
      if ( ((*off_C00E4230)[5887] & 0x100000) != 0 )
      {
        v1 = (*off_C00E4230)[9105];
        LOBYTE(v1) = v1 | 0x10;
        LOWORD((*off_C00E4230)[9105]) = v1;
      }
      else
      {
        LOWORD((*off_C00E4230)[9105]) &= ~0x10u;
      }
      v17 = (*off_C00E4230)[5888];
      result = (int *)v17;
      if ( v17 != 0 )
      {
        BYTE2((*off_C00E4230)[9105]) = BYTE2((*off_C00E4230)[5887]) & 0x60;
        v18 = sub_C018D950();
        if ( v18 == 1 )
          sub_C0198750();
        v2 = (*off_C00E4230)[9105];
        LOBYTE(v2) = v2 | 8;
        LOWORD((*off_C00E4230)[9105]) = v2;
        v3 = (*off_C00E4230)[9105];
        LOBYTE(v3) = v3 | 0x20;
        LOWORD((*off_C00E4230)[9105]) = v3;
        sub_C018E0B0();
        BYTE1((*off_C00E4230)[9104]) = BYTE1((*off_C00E4230)[5887]);
        HIWORD(v4) = HIWORD(off_C00E4230);
        LOWORD(v4) = BYTE1((*off_C00E4230)[9104]);
        LOBYTE((*off_C00E4230)[9104]) = sub_C018D820(v4);
        LOWORD((*off_C00E4230)[9695]) = (HIBYTE((*off_C00E4230)[5887]) & 0x7F)
                                      + -128 * (BYTE2((*off_C00E4230)[5887]) & 4)
                                      + ((BYTE2((*off_C00E4230)[5887]) & 3) << 7);
        BYTE2((*off_C00E4230)[5912]) = v17;
        v5 = sub_C018D9F0();
        v6 = sub_C0199660(v5);
        v7 = sub_C019A160(v6);
        v8 = sub_C018DB10(v7);
        v9 = sub_C018A230(v8);
        v10 = sub_C018E830(v9);
        sub_C01934C0(v10);
        if ( v18 == 1 )
          sub_C018E070(v17);
        v11 = sub_C0192FE0();
        sub_C0199B10(v11);
        v12 = sub_C018A650();
        v13 = sub_C0198670(v12);
        v14 = sub_C01957C0(v13);
        v15 = sub_C01964F0(v14);
        v16 = sub_C0196B20(v15);
        sub_C01955A0(v16);
        {
          uint8_t *vb = (uint8_t *)(uintptr_t)(*off_C00E4230);
          sub_C0199910();
          sub_C019A590(*(uint8_t *)(vb + 0x9009u), (int16_t)v14);
          sub_C0198F00();
          sub_C019F110();
          sub_C01991D0();
          sub_C0198DB0();
          sub_C0199330();
          if ( LOBYTE((*off_C00E4230)[6326]) != 2 )
          {
            sub_C019A7B0(26, (int16_t)*(uint16_t *)(vb + 0x62e4u), 0x400000);
            sub_C019A590(*(uint8_t *)(vb + 0x8ff4u),
                         (int)*(uint8_t *)(vb + 0x8e42u) * 32767);
          }
          if ( v18 == 1 )
            sub_C018DC50(v17);
          sub_C0197FA0();
          sub_C0197A90();
          sub_C0197BB0();
          sub_C0197E70();
          if ( BYTE2((*off_C00E4230)[6329]) & 1 )
            sub_C01A40B0(5, 0);
        }
      }
    }
  }
  return result;
}
char sub_C018D820(int16_t a1)
{
  if ( BYTE2((*off_C00E4230)[5517]) >= a1 )
  {
    if ( BYTE1((*off_C00E4230)[5517]) > a1 )
    {
      if ( BYTE2((*off_C00E4230)[5517]) - BYTE1((*off_C00E4230)[5517]) < 11 )
      {
        LOBYTE(a1) = BYTE1((*off_C00E4230)[5517]);
      }
      else
      {
        do
          a1 += 12;
        while ( BYTE1((*off_C00E4230)[5517]) > a1 );
      }
    }
  }
  else if ( BYTE2((*off_C00E4230)[5517]) - BYTE1((*off_C00E4230)[5517]) < 11 )
  {
    LOBYTE(a1) = BYTE2((*off_C00E4230)[5517]);
  }
  else
  {
    do
      a1 -= 12;
    while ( BYTE2((*off_C00E4230)[5517]) < a1 );
  }
  return a1;
}
int sub_C018D920()
{
  BYTE2((*off_C00E4230)[9695]) = 60;
  return 0;
}
bool sub_C018D950()
{
  if ( ((*off_C00E4230)[9105] & 8) == 0 )
    return true;
  if ( BYTE2((*off_C00E4230)[9105]) != 0 )
    return *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) == 1;
  return true;
}
int *sub_C018D9F0()
{
  int v0; 
  int *result; 
  char v2; 
  int16_t v3; 

  if ( BYTE2((*off_C00E4230)[9105]) == 32 )
    HIWORD((*off_C00E4230)[9103]) = *((uint8_t *)&(*off_C00E4230)[4965] + 110 * BYTE1((*off_C00E4230)[5880]) + 1);
  else
    HIWORD((*off_C00E4230)[9103]) = 0;
  if ( HIWORD((*off_C00E4230)[9103]) != 0 )
  {
    v2 = 0;
  }
  else
  {
    v2 = 1;
    if ( LOBYTE((*off_C00E4230)[6326]) != 2 )
    {
      v0 = SLOWORD((*off_C00E4230)[6329]);
      if ( v0 >= 10 )
        LOWORD(v0) = 10;
      v3 = v0;
      sub_C019A7B0(26, v3, 0x400000);
    }
  }
  result = (int *)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) == 2 )
    BYTE2((*off_C00E4230)[9104]) = 1;
  else
    BYTE2((*off_C00E4230)[9104]) ^= v2;
  return result;
}
int sub_C018DB10()
{
  int16_t v0; 
  int v2; 
  int16_t v3; 

  v3 = *((uint8_t *)&(*off_C00E4230)[5751] + 2 * LOBYTE((*off_C00E4230)[9104]) + 3)
     | (*((uint8_t *)&(*off_C00E4230)[5751] + 2 * LOBYTE((*off_C00E4230)[9104]) + 2) << 7);
  if ( LOWORD((*off_C00E4230)[9695]) != 0 )
  {
    LOWORD((*off_C00E4230)[9103]) = (21843 * SLOWORD((*off_C00E4230)[9695])) >> 15;
    v3 += (SLOWORD((*off_C00E4230)[9695])
         * *((uint8_t *)&(*off_C00E4230)[5815] + LOBYTE((*off_C00E4230)[9104]) + 2)) >> 6;
  }
  else
  {
    LOWORD((*off_C00E4230)[9103]) = 0;
  }
  v0 = v3;
  if ( v3 <= 0 )
    v0 = 0;
  if ( v0 != 0 )
    v2 = word_C00E93B0[v0 & 0x3FF] << 16 >> (v0 >> 10);
  else
    v2 = 0x7FFFFFFF;
  (*off_C00E4230)[9102] = v2 >> 15;
  return v2 >> 15;
}
int *sub_C018DC50(uint8_t a1)
{
  int16_t v1; 
  int16_t v2; 
  char v3; 
  int *result; 
  int v5; 
  int v6; 
  int v7; 
  int16_t v8; 
  int16_t v9; 
  int16_t v10; 
  int16_t v11; 
  int16_t v12; 
  int16_t v13; 
  int16_t v14; 

  v1 = 3 * (127 - a1) * BYTE2((*off_C00E4230)[5666])
     + ((127 - *((uint8_t *)&(*off_C00E4230)[7610] + LOBYTE((*off_C00E4230)[9104]))) << 6);
  if ( v1 <= 0 )
    v1 = 0;
  if ( v1 != 0 )
    v9 = word_C00E93B0[v1 & 0x3FF] >> (v1 >> 10);
  else
    v9 = 0x7FFF;
  v14 = (int16_t)(2032 - (127 - a1) * BYTE1((*off_C00E4230)[5666])) >> 4;
  v12 = *((char *)&(*off_C00E4230)[7578] + LOBYTE((*off_C00E4230)[9104]));
  if ( *((char *)&(*off_C00E4230)[7578] + LOBYTE((*off_C00E4230)[9104])) < 0 )
    v7 = -((int16_t)-(int16_t)(v12 * (131 - v12)) >> 8);
  else
    v7 = (int16_t)(v12 * (v12 + 131)) >> 8;
  if ( LOBYTE((*off_C00E4230)[9106]) == 1 )
  {
    v13 = *((char *)&(*off_C00E4230)[7546] + LOBYTE((*off_C00E4230)[9104]));
    if ( *((char *)&(*off_C00E4230)[7546] + LOBYTE((*off_C00E4230)[9104])) < 0 )
      v6 = -((int16_t)-(int16_t)(v13 * (131 - v13)) >> 8);
    else
      v6 = (int16_t)(v13 * (v13 + 131)) >> 8;
    v8 = v6 * v14;
  }
  else
  {
    v8 = 0;
  }
  v2 = HIWORD((*off_C00E4230)[6328])
     + LOWORD((*off_C00E4230)[9103])
     + sub_C018D120(word_C00EA020[LOBYTE((*off_C00E4230)[9104])]);
  if ( v2 <= 0 )
    v2 = 0;
  v11 = *((uint8_t *)&(*off_C00E4230)[7642] + LOBYTE((*off_C00E4230)[9104]));
  v3 = (HIBYTE((*off_C00E4230)[5666]) & 0x3F) - (HIBYTE((*off_C00E4230)[5666]) & 0x40);
  if ( v3 <= 0 )
    v10 = v11 - ((int16_t)((a1 + 1) * ((int16_t)(v11 * -v3) >> 4)) >> 7);
  else
    v10 = v11 + ((int16_t)((a1 + 1) * ((int16_t)(v3 * (127 - v11)) >> 4)) >> 7);
  if ( v2 != 0 )
    v5 = word_C00E93B0[v2 & 0x3FF] >> (v2 >> 10);
  else
    v5 = 0x7FFF;
  sub_C019A590(HIBYTE((*off_C00E4230)[9239]), v8, 0x400000);
  sub_C019A590(LOBYTE((*off_C00E4230)[9240]), (uint16_t)v7 * v14, 0x400000);
  sub_C019A590(BYTE1((*off_C00E4230)[9240]), v9, 0x400000);
  sub_C019A590(BYTE2((*off_C00E4230)[9240]), (uint16_t)((v5 * v10) >> 7), 0x400000);
  sub_C019A350(4194354, 1);
  result = (int *)off_C00E4230;
  if ( HIBYTE((*off_C00E4230)[5524]) != 0 )
    return (int *)sub_C019A350(4194354, 2);
  return result;
}
int sub_C018E050()
{
  int v0; 
  int v1; 
  int v2; 

  v0 = sub_C0191DF0();
  v1 = sub_C0192790(v0);
  v2 = sub_C0192FC0(v1);
  return sub_C01933B0(v2);
}
int16_t sub_C018E070(uint8_t a1)
{
  int v1; 
  int v2; 

  HIWORD(v1) = (unsigned int)sub_C0191530(a1) >> 16;
  LOWORD(v1) = a1;
  HIWORD(v2) = (unsigned int)sub_C0191E10(v1) >> 16;
  LOWORD(v2) = a1;
  return sub_C0192850(v2);
}
int16_t sub_C018E0B0()
{
  int16_t result; 

  if ( LOBYTE((*off_C00E4230)[5905]) < 0x40u )
  {
    result = (int16_t)off_C00E4230;
    LOWORD((*off_C00E4230)[9105]) &= ~0x2000u;
  }
  else
  {
    result = (*off_C00E4230)[9105];
    HIBYTE(result) |= 0x20u;
    LOWORD((*off_C00E4230)[9105]) = result;
  }
  return result;
}
int sub_C018E100()
{
  return sub_C0185FE0(BYTE1((*off_C00E4230)[5887]));
}
int *sub_C018E120()
{
  int *result; 

  result = (int *)off_C00E4230;
  HIBYTE((*off_C00E4230)[9105]) = 1;
  return result;
}
int *sub_C018E140()
{
  int *result; 

  if ( BYTE1((*off_C00E4230)[5887]) != 0 )
    return (int *)sub_C01A40A0(aVlslave1Functi);
  if ( BYTE2((*off_C00E4230)[6329]) == 64 )
    sub_C01A40B0(5, 1);
  sub_C018D020();
  result = (int *)off_C00E4230;
  if ( BYTE2((*off_C00E4230)[6329]) == 64 )
    return (int *)sub_C01A40B0(5, 0);
  return result;
}
int sub_C018E1E0()
{
  int v0; 
  int16_t v2; 

  v2 = ((HIBYTE((*off_C00E4230)[5887]) & 0x7F) << 7) | (*off_C00E4230)[5888] & 0x7F;
  v0 = BYTE1((*off_C00E4230)[5887]);
  switch ( BYTE1((*off_C00E4230)[5887]) )
  {
    case 0:
      sub_C018A430();
      break;
    case 1:
      sub_C018A440();
      break;
    case 2:
    case 4:
      return sub_C019A160(v0);
    case 3:
      v0 = sub_C018E2C0(v2);
      break;
    case 6:
      v0 = sub_C018E4F0(v2);
      break;
    default:
      v0 = sub_C018E6F0(0);
      break;
  }
  return sub_C019A160(v0);
}
int *sub_C018E2C0(int a1)
{
  int v2; 
  int v3; 
  uint8_t v4; 
  int16_t v5; 
  int16_t v6; 

  if ( (unsigned int)(int16_t)a1 >= 0x56C )
    return (int *)sub_C018E6F0(2);
  if ( (int16_t)a1 < 1259 )
  {
    if ( (int16_t)a1 < 1003 )
    {
      if ( byte_C00E86C8[(int16_t)a1] >= 0 )
      {
        return (int *)((int (*)())pvl_fn_ptr(off_C00E8AB8[byte_C00E86C8[(int16_t)a1] & 0x7F]))();
      }
      else
      {
        v4 = byte_C00E86C8[(int16_t)a1] & 0x7F;
        sub_C01861C0(a1, v4);
        return (int *)((int (*)(void))pvl_fn_ptr((*off_C00E4230)[3 * v4 + 8878]))();
      }
    }
    else
    {
      v6 = *((uint8_t *)&(*off_C00E4230)[5751] + 2 * LOBYTE((*off_C00E4230)[9104]) + 3)
         | (*((uint8_t *)&(*off_C00E4230)[5751] + 2 * LOBYTE((*off_C00E4230)[9104]) + 2) << 7);
      if ( v6 != 0 )
        v2 = word_C00E93B0[v6 & 0x3FF] << 16 >> (v6 >> 10);
      else
        v2 = 0x7FFFFFFF;
      (*off_C00E4230)[9102] = v2 >> 15;
      sub_C018B210();
      sub_C018B020();
      return sub_C018AA80();
    }
  }
  else
  {
    v5 = (*((uint8_t *)&(*off_C00E4230)[5751] + 2 * LOBYTE((*off_C00E4230)[9104]) + 3)
        | (*((uint8_t *)&(*off_C00E4230)[5751] + 2 * LOBYTE((*off_C00E4230)[9104]) + 2) << 7))
       + *((uint8_t *)&(*off_C00E4230)[5815] + LOBYTE((*off_C00E4230)[9104]) + 2);
    if ( v5 != 0 )
      v3 = word_C00E93B0[v5 & 0x3FF] << 16 >> (v5 >> 10);
    else
      v3 = 0x7FFFFFFF;
    (*off_C00E4230)[9102] = v3 >> 15;
    sub_C018B210();
    sub_C018B020();
    return sub_C018AA80();
  }
}
int sub_C018E4F0(int16_t a1)
{
  int result; 

  if ( a1 > 18 )
    return sub_C018E6F0(4);
  result = a1;
  if ( a1 < 0 )
    return sub_C018E6F0(4);
  return result;
}
int sub_C018E520()
{
  int v0; 
  unsigned int v2; 
  int16_t v3; 

  v2 = BYTE1((*off_C00E4230)[5887]);
  if ( v2 <= 6 )
  {
    v0 = BYTE1((*off_C00E4230)[5887]);
    switch ( byte_C018E5BD[v2] )
    {
      case 0:
      case 2:
        return sub_C019A160(v0);
      case 1:
        v3 = HIBYTE((*off_C00E4230)[5887]) & 0x7F | ((BYTE2((*off_C00E4230)[5887]) & 0x7F) << 7);
        v0 = sub_C018E5D0(v3);
        return sub_C019A160(v0);
      case 3:
        break;
      default:
        abort();
    }
  }
  v0 = sub_C018E710(0);
  return sub_C019A160(v0);
}
int *sub_C018E5D0(int a1)
{
  int *result; 
  int16_t v2; 
  uint8_t v3; 

  if ( (unsigned int)(int16_t)a1 >= 0x3EC )
    return (int *)sub_C018E710(10);
  if ( (uint16_t)a1 != 0 )
  {
    if ( (int16_t)a1 == 1003 )
    {
      return (int *)sub_C018DB10();
    }
    else if ( byte_C00E86C8[(int16_t)a1] >= 0 )
    {
      return (int *)sub_C01A40A0(aBulkOffsetErro);
    }
    else
    {
      v3 = byte_C00E86C8[(int16_t)a1] & 0x7F;
      v2 = (*off_C00E4230)[9105];
      LOBYTE(v2) = v2 | 1;
      LOWORD((*off_C00E4230)[9105]) = v2;
      sub_C01861C0(a1, v3);
      ((void (*)(void))pvl_fn_ptr((*off_C00E4230)[3 * v3 + 8878]))();
      result = (int *)off_C00E4230;
      LOWORD((*off_C00E4230)[9105]) &= ~1u;
    }
  }
  else
  {
    result = (int *)off_C00E4230;
    HIBYTE((*off_C00E4230)[9105]) = 1;
  }
  return result;
}
int sub_C018E6D0()
{
  return sub_C01A40A0(aVlslave1Status);
}
int sub_C018E6F0()
{
  return sub_C01A40A0(aVlslave1Parame);
}
int sub_C018E710()
{
  return sub_C01A40A0(aVlslave1BulkDu);
}
int sub_C018E730(char a1)
{
  int result; 
  int16_t v2; 
  int16_t v3; 
  int16_t v4; 

  v3 = ((int16_t)(a1 * LOBYTE((*off_C00E4230)[5731])) >> 2)
     + 8 * *((uint8_t *)&(*off_C00E4230)[8698] + LOBYTE((*off_C00E4230)[9104]))
     + 341;
  v4 = sub_C018E8F0(v3);
  result = SLOWORD((*off_C00E4230)[9694]);
  if ( result != v4 )
  {
    LOWORD((*off_C00E4230)[9694]) = v4;
    v2 = v4;
    if ( v4 >= 1364 )
      v2 = 1364;
    LOWORD((*off_C00E4230)[9693]) = word_C00EA1B8[v2];
    result = SLOWORD((*off_C00E4230)[9693]) << 11 >> 10;
    if ( result >= 32547 )
      result = 32547;
    LOWORD((*off_C00E4230)[9693]) = result;
  }
  return result;
}
int *sub_C018E830()
{
  int *result; 

  HIWORD((*off_C00E4230)[9693]) = 0;
  HIWORD((*off_C00E4230)[6323]) = 0;
  LOWORD((*off_C00E4230)[6323]) = HIWORD((*off_C00E4230)[6323]);
  result = (int *)off_C00E4230;
  LOWORD((*off_C00E4230)[6324]) = 127;
  return result;
}
int16_t sub_C018E880()
{
  HIWORD((*off_C00E4230)[9693]) += LOWORD((*off_C00E4230)[9693]);
  return byte_C00EAC68[((unsigned int)SHIWORD((*off_C00E4230)[9693]) >> 4) & 0xFFF];
}
int16_t sub_C018E8F0(int16_t a1)
{
  if ( *((uint8_t *)&(*off_C00E4230)[4946] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) >= 0x40u )
  {
    if ( *((uint8_t *)&(*off_C00E4230)[4946] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) > 0x40u
      && word_C00EBC68[*((uint8_t *)&(*off_C00E4230)[4946] + 110 * BYTE1((*off_C00E4230)[5880]) + 1)] > a1 )
    {
      return word_C00EBC68[*((uint8_t *)&(*off_C00E4230)[4946] + 110 * BYTE1((*off_C00E4230)[5880]) + 1)];
    }
  }
  else if ( word_C00EBC68[*((uint8_t *)&(*off_C00E4230)[4946] + 110 * BYTE1((*off_C00E4230)[5880]) + 1)] < a1 )
  {
    return word_C00EBC68[*((uint8_t *)&(*off_C00E4230)[4946] + 110 * BYTE1((*off_C00E4230)[5880]) + 1)];
  }
  return a1;
}
int sub_C018E9B0()
{
  return 0;
}
int sub_C018E9E0(uint8_t *a1)
{
  int v1; 

  HIWORD(v1) = HIWORD(a1);
  LOWORD(v1) = (char)((a1[127] & 0x7F) + ((a1[126] & 1) << 7));
  sub_C018EE20(a1[99] & 0x7F, v1);
  sub_C018EEF0(a1[238] & 0x7F);
  sub_C018EFB0(a1[394] & 0x7F, a1[500] & 0x7F);
  return sub_C018F220(a1[737] & 0x7F);
}
int16_t sub_C018EA90(int a1, int a2, int16_t a3, int16_t a4)
{
  int v5; 
  int16_t v6; 
  int16_t v7; 
  int16_t v8; 
  int16_t v9; 

  if ( *((uint8_t *)&(*off_C00E4230)[5969] + (int16_t)a2 + 1) == 56 )
  {
    sub_C018F290(a2);
    sub_C0190340((char *)&(*off_C00E4230)[5500] + 1387 * a3 + 3);
    v8 = sub_C0190AF0(a2);
    v6 = sub_C01909D0(a2);
    if ( v6 <= (int16_t)a1 )
    {
      if ( v8 >= (int16_t)a1 )
        return a1;
      else
        return v8;
    }
    else
    {
      return v6;
    }
  }
  else
  {
    if ( (int16_t)a2 < 1259 )
      v9 = word_C00F3CF2[3 * *((uint8_t *)&(*off_C00E4230)[5969] + (int16_t)a2 + 1)];
    else
      v9 = 127;
    if ( (int16_t)a2 < 1259 )
      v7 = word_C00F3CF0[3 * *((uint8_t *)&(*off_C00E4230)[5969] + (int16_t)a2 + 1)];
    else
      v7 = 0;
    if ( v7 <= (int16_t)a1 )
    {
      if ( v9 < (int16_t)a1 )
        LOWORD(a1) = v9;
    }
    else
    {
      LOWORD(a1) = v7;
    }
    if ( a3 == a4 )
    {
      if ( (int16_t)a2 > 126 )
      {
        if ( (int16_t)a2 > 394 )
        {
          if ( (int16_t)a2 == 500 )
          {
            sub_C018EFB0(*((uint8_t *)&(*off_C00E4230)[5599] + 1387 * a4 + 1) & 0x7F, a1);
          }
          else if ( (int16_t)a2 == 737 )
          {
            sub_C018F220(a1);
          }
        }
        else if ( (int16_t)a2 == 394 )
        {
          sub_C018EFB0(a1, *((uint8_t *)&(*off_C00E4230)[5625] + 1387 * a4 + 3) & 0x7F);
        }
        else if ( (int16_t)a2 == 238 )
        {
          sub_C018EEF0(a1);
        }
      }
      else if ( (int16_t)a2 == 126 )
      {
        sub_C018EE20(*((uint8_t *)&(*off_C00E4230)[5525] + 1387 * a4 + 2) & 0x7F, a1);
      }
      else if ( (int16_t)a2 == 99 )
      {
        HIWORD(v5) = ((unsigned int)&(*off_C00E4230)[5500] + 1387 * a4 + 3) >> 16;
        LOWORD(v5) = (char)((*((uint8_t *)&(*off_C00E4230)[5532] + 1387 * a4 + 2) & 0x7F)
                          - ((*((uint8_t *)&(*off_C00E4230)[5532] + 1387 * a4 + 1) & 1) << 7));
        sub_C018EE20(a1, v5);
      }
      return a1;
    }
    else
    {
      return a1;
    }
  }
}
int sub_C018ED90()
{
  LOBYTE((*off_C00E4230)[9675]) = 1;
  HIWORD((*off_C00E4230)[9675]) = 2;
  return 0;
}
int sub_C018EDD0(uint8_t *a1)
{
  int v1; 

  HIWORD(v1) = HIWORD(a1);
  LOWORD(v1) = (char)(((a1[126] & 1) << 7) + (a1[127] & 0x7F));
  return sub_C018EE20(a1[99] & 0x7F, v1);
}
int *sub_C018EE20(int16_t a1, int16_t a2)
{
  int *result; 

  if ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      result = (int *)off_C00E4230;
      BYTE1((*off_C00E4230)[5994]) = 14;
    }
    else
    {
      BYTE1((*off_C00E4230)[5994]) = 0;
      result = (int *)off_C00E4230;
      BYTE2((*off_C00E4230)[5994]) = 0;
    }
  }
  else
  {
    result = (int *)off_C00E4230;
    if ( a2 < 0 )
      BYTE1((*off_C00E4230)[5994]) = 13;
    else
      BYTE1((*off_C00E4230)[5994]) = 12;
  }
  return result;
}
int sub_C018EEC0(const uint8_t *a1)
{
  return sub_C018EEF0(*(uint8_t *)(a1 + 238) & 0x7F);
}
int *sub_C018EEF0(int16_t a1)
{
  int *result; 

  if ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      result = (int *)off_C00E4230;
      LOBYTE((*off_C00E4230)[6029]) = 17;
    }
    else
    {
      LOBYTE((*off_C00E4230)[6029]) = 0;
      result = (int *)off_C00E4230;
      BYTE1((*off_C00E4230)[6029]) = 0;
    }
  }
  else
  {
    result = (int *)off_C00E4230;
    LOBYTE((*off_C00E4230)[6029]) = 16;
  }
  return result;
}
int sub_C018EF70(const uint8_t *a1)
{
  return sub_C018EFB0(*(uint8_t *)(a1 + 394) & 0x7F, *(uint8_t *)(a1 + 500) & 0x7F);
}
int sub_C018EFB0(int16_t a1, int16_t a2)
{
  int result; 
  int j; 
  int i; 

  if ( a2 != 0 )
  {
    if ( a2 == 1 )
    {
      if ( a1 != 0 )
      {
        if ( a1 == 1 )
        {
          BYTE2((*off_C00E4230)[6094]) = 20;
          result = (int)off_C00E4230;
          LOBYTE((*off_C00E4230)[6095]) = 20;
        }
        else
        {
          BYTE2((*off_C00E4230)[6094]) = 0;
          HIBYTE((*off_C00E4230)[6094]) = 0;
          LOBYTE((*off_C00E4230)[6095]) = 0;
          result = (int)off_C00E4230;
          BYTE1((*off_C00E4230)[6095]) = 0;
        }
      }
      else
      {
        BYTE2((*off_C00E4230)[6094]) = 19;
        result = (int)off_C00E4230;
        LOBYTE((*off_C00E4230)[6095]) = 19;
      }
      for ( i = 0; i < 12; ++i )
      {
        *((uint8_t *)&(*off_C00E4230)[6095] + 5 * i + 3) = 39;
        result = 5 * i;
        *((uint8_t *)&(*off_C00E4230)[6096] + 5 * i + 1) = 39;
      }
    }
    else
    {
      BYTE2((*off_C00E4230)[6094]) = 0;
      HIBYTE((*off_C00E4230)[6094]) = 0;
      LOBYTE((*off_C00E4230)[6095]) = 0;
      result = (int)off_C00E4230;
      BYTE1((*off_C00E4230)[6095]) = 0;
    }
  }
  else
  {
    if ( a1 != 0 )
    {
      if ( a1 == 1 )
      {
        BYTE2((*off_C00E4230)[6094]) = 22;
        result = (int)off_C00E4230;
        LOBYTE((*off_C00E4230)[6095]) = 22;
      }
      else
      {
        BYTE2((*off_C00E4230)[6094]) = 0;
        HIBYTE((*off_C00E4230)[6094]) = 0;
        LOBYTE((*off_C00E4230)[6095]) = 0;
        result = (int)off_C00E4230;
        BYTE1((*off_C00E4230)[6095]) = 0;
      }
    }
    else
    {
      BYTE2((*off_C00E4230)[6094]) = 21;
      result = (int)off_C00E4230;
      LOBYTE((*off_C00E4230)[6095]) = 21;
    }
    for ( j = 0; j < 12; ++j )
    {
      *((uint8_t *)&(*off_C00E4230)[6095] + 5 * j + 3) = 37;
      result = 5 * j;
      *((uint8_t *)&(*off_C00E4230)[6096] + 5 * j + 1) = 37;
    }
  }
  return result;
}
int sub_C018F1F0(const uint8_t *a1)
{
  return sub_C018F220(*(uint8_t *)(a1 + 737) & 0x7F);
}
int *sub_C018F220(int16_t a1)
{
  int *result; 

  if ( a1 != 0 )
  {
    result = (int *)off_C00E4230;
    if ( a1 == 1 )
      HIBYTE((*off_C00E4230)[6153]) = 55;
    else
      HIBYTE((*off_C00E4230)[6153]) = 0;
  }
  else
  {
    result = (int *)off_C00E4230;
    HIBYTE((*off_C00E4230)[6153]) = 54;
  }
  return result;
}
int sub_C018F290(int16_t a1)
{
  int *v1; 
  int *v2; 
  int result; 

  result = a1 - 73;
  switch ( a1 )
  {
    case 73:
    case 75:
    case 77:
    case 79:
    case 81:
    case 83:
      sub_C01902F0(1, 6, 72);
      goto LABEL_51;
    case 74:
    case 76:
    case 78:
    case 80:
    case 82:
    case 84:
    case 85:
    case 87:
    case 89:
    case 90:
    case 92:
    case 94:
    case 95:
    case 96:
    case 97:
    case 98:
    case 99:
    case 100:
    case 101:
    case 103:
    case 104:
    case 106:
    case 107:
    case 109:
    case 110:
    case 112:
    case 113:
    case 115:
    case 116:
    case 118:
    case 119:
    case 121:
    case 122:
    case 124:
    case 125:
    case 126:
    case 127:
    case 129:
    case 130:
    case 132:
    case 133:
    case 135:
    case 136:
    case 138:
    case 139:
    case 140:
    case 142:
    case 144:
    case 146:
    case 148:
    case 149:
    case 151:
    case 153:
    case 155:
    case 156:
    case 158:
    case 160:
    case 162:
    case 163:
    case 165:
    case 167:
    case 169:
    case 171:
    case 173:
    case 175:
    case 176:
    case 178:
    case 180:
    case 182:
    case 184:
    case 186:
    case 188:
    case 189:
    case 191:
    case 193:
    case 195:
    case 197:
    case 199:
    case 201:
    case 202:
    case 203:
    case 204:
    case 206:
    case 208:
    case 210:
    case 212:
    case 214:
    case 216:
    case 218:
    case 220:
    case 221:
    case 223:
    case 225:
    case 227:
    case 229:
    case 231:
    case 233:
    case 235:
    case 237:
    case 238:
    case 239:
    case 240:
    case 242:
    case 243:
    case 245:
    case 246:
    case 248:
    case 249:
    case 251:
    case 252:
    case 254:
    case 255:
    case 257:
    case 258:
    case 260:
    case 261:
    case 263:
    case 264:
    case 266:
    case 267:
    case 269:
    case 270:
    case 272:
    case 273:
    case 275:
    case 276:
    case 278:
    case 279:
    case 281:
    case 282:
    case 284:
    case 285:
    case 287:
    case 288:
    case 289:
    case 290:
    case 292:
    case 294:
    case 296:
    case 298:
    case 300:
    case 302:
    case 304:
    case 306:
    case 307:
    case 308:
    case 310:
    case 311:
    case 313:
    case 314:
    case 316:
    case 317:
    case 319:
    case 320:
    case 322:
    case 323:
    case 325:
    case 326:
    case 327:
    case 328:
    case 330:
    case 332:
    case 334:
    case 336:
    case 337:
    case 339:
    case 341:
    case 343:
    case 345:
    case 347:
    case 349:
    case 351:
    case 353:
    case 354:
    case 356:
    case 358:
    case 360:
    case 362:
    case 364:
    case 365:
    case 366:
    case 367:
    case 368:
    case 370:
    case 372:
    case 374:
    case 376:
    case 378:
    case 379:
    case 380:
    case 382:
    case 384:
    case 386:
    case 388:
    case 390:
    case 391:
    case 392:
    case 393:
    case 394:
    case 395:
    case 396:
    case 397:
    case 398:
    case 400:
    case 402:
    case 404:
    case 406:
    case 408:
    case 409:
    case 411:
    case 413:
    case 415:
    case 417:
    case 419:
    case 420:
    case 421:
    case 422:
    case 423:
    case 425:
    case 426:
    case 428:
    case 429:
    case 431:
    case 432:
    case 434:
    case 435:
    case 437:
    case 438:
    case 440:
    case 441:
    case 443:
    case 444:
    case 446:
    case 447:
    case 448:
    case 449:
    case 451:
    case 452:
    case 454:
    case 455:
    case 457:
    case 458:
    case 460:
    case 461:
    case 463:
    case 464:
    case 466:
    case 467:
    case 469:
    case 470:
    case 472:
    case 473:
    case 474:
    case 475:
    case 477:
    case 478:
    case 480:
    case 481:
    case 483:
    case 484:
    case 486:
    case 487:
    case 489:
    case 490:
    case 492:
    case 493:
    case 495:
    case 496:
    case 498:
    case 499:
    case 500:
    case 501:
    case 502:
    case 503:
    case 504:
    case 506:
    case 507:
    case 508:
    case 509:
    case 511:
    case 512:
    case 513:
    case 514:
    case 516:
    case 517:
    case 518:
    case 519:
    case 521:
    case 522:
    case 523:
    case 524:
    case 526:
    case 527:
    case 528:
    case 529:
    case 531:
    case 532:
    case 533:
    case 534:
    case 536:
    case 537:
    case 538:
    case 539:
    case 541:
    case 542:
    case 543:
    case 544:
    case 546:
    case 547:
    case 548:
    case 549:
    case 551:
    case 552:
    case 553:
    case 554:
    case 556:
    case 557:
    case 558:
    case 559:
    case 561:
    case 562:
    case 563:
    case 564:
    case 565:
    case 566:
    case 568:
    case 569:
    case 571:
    case 572:
    case 574:
    case 575:
    case 577:
    case 578:
    case 580:
    case 581:
    case 583:
    case 584:
    case 586:
    case 587:
    case 589:
    case 590:
    case 592:
    case 593:
    case 595:
    case 596:
    case 598:
    case 599:
    case 601:
    case 602:
    case 603:
    case 605:
    case 607:
    case 609:
    case 611:
    case 613:
    case 615:
    case 617:
    case 619:
    case 620:
    case 622:
    case 624:
    case 626:
    case 628:
    case 630:
    case 632:
    case 633:
    case 634:
    case 636:
    case 637:
    case 639:
    case 640:
    case 642:
    case 643:
    case 644:
    case 645:
    case 647:
    case 648:
    case 650:
    case 651:
    case 653:
    case 654:
    case 655:
    case 657:
    case 659:
    case 661:
    case 662:
    case 663:
    case 664:
    case 665:
    case 667:
    case 669:
    case 671:
    case 672:
    case 673:
    case 674:
    case 676:
    case 678:
    case 680:
    case 682:
    case 683:
    case 685:
    case 687:
    case 689:
    case 691:
    case 692:
    case 694:
    case 696:
    case 698:
    case 700:
    case 702:
    case 704:
    case 705:
    case 706:
    case 708:
    case 710:
    case 711:
    case 713:
    case 715:
    case 716:
    case 717:
    case 719:
    case 721:
    case 723:
    case 725:
    case 726:
    case 728:
    case 730:
    case 732:
    case 734:
    case 735:
    case 736:
    case 737:
    case 738:
    case 740:
    case 742:
    case 744:
    case 745:
    case 747:
    case 749:
    case 751:
    case 752:
    case 753:
    case 754:
    case 756:
    case 758:
    case 760:
    case 762:
    case 763:
    case 765:
    case 767:
    case 769:
    case 771:
    case 772:
    case 773:
    case 774:
    case 775:
    case 776:
    case 777:
    case 778:
    case 779:
    case 780:
    case 781:
    case 782:
    case 783:
    case 784:
    case 785:
    case 786:
    case 787:
    case 788:
    case 789:
    case 790:
    case 791:
    case 792:
    case 793:
    case 794:
    case 795:
    case 796:
    case 797:
    case 798:
    case 799:
    case 800:
    case 801:
    case 802:
    case 803:
    case 804:
    case 805:
    case 806:
    case 808:
    case 810:
    case 812:
    case 814:
    case 815:
    case 817:
    case 819:
    case 821:
      return result;
    case 86:
    case 88:
      sub_C01902F0(1, 2, 85);
      goto LABEL_51;
    case 91:
    case 93:
      sub_C01902F0(1, 2, 90);
      goto LABEL_51;
    case 102:
    case 105:
    case 108:
    case 111:
    case 114:
    case 117:
    case 120:
    case 123:
      v1 = (int *)off_C00E4230;
      LOBYTE(v1) = BYTE1((*off_C00E4230)[8832]);
      sub_C0190C10(99, v1);
      sub_C01902F0(5, 8, 100);
      goto LABEL_51;
    case 128:
    case 131:
    case 134:
    case 137:
      sub_C01902F0(6, 4, 126);
      goto LABEL_51;
    case 141:
    case 143:
    case 145:
    case 147:
      sub_C01902F0(2, 4, 140);
      goto LABEL_51;
    case 150:
    case 152:
    case 154:
      sub_C01902F0(1, 3, 149);
      goto LABEL_51;
    case 157:
    case 159:
    case 161:
      sub_C01902F0(1, 3, 156);
      goto LABEL_51;
    case 164:
    case 166:
    case 168:
    case 170:
    case 172:
    case 174:
      sub_C01902F0(1, 6, 163);
      goto LABEL_51;
    case 177:
    case 179:
    case 181:
    case 183:
    case 185:
    case 187:
      sub_C01902F0(1, 6, 176);
      goto LABEL_51;
    case 190:
    case 192:
    case 194:
    case 196:
    case 198:
    case 200:
      sub_C01902F0(1, 6, 189);
      goto LABEL_51;
    case 205:
    case 207:
    case 209:
    case 211:
    case 213:
    case 215:
    case 217:
    case 219:
      sub_C01902F0(1, 8, 204);
      goto LABEL_51;
    case 222:
    case 224:
    case 226:
    case 228:
    case 230:
    case 232:
    case 234:
    case 236:
      sub_C01902F0(1, 8, 221);
      goto LABEL_51;
    case 241:
    case 244:
    case 247:
    case 250:
    case 253:
    case 256:
    case 259:
    case 262:
    case 265:
    case 268:
    case 271:
    case 274:
    case 277:
    case 280:
    case 283:
    case 286:
      v2 = (int *)off_C00E4230;
      LOBYTE(v2) = BYTE1((*off_C00E4230)[8832]);
      sub_C0190C10(238, v2);
      sub_C01902F0(5, 16, 239);
      goto LABEL_51;
    case 291:
    case 293:
    case 295:
    case 297:
    case 299:
    case 301:
    case 303:
    case 305:
      sub_C01902F0(1, 8, 290);
      goto LABEL_51;
    case 309:
    case 312:
    case 315:
    case 318:
    case 321:
    case 324:
      sub_C01902F0(1, 6, 307);
      goto LABEL_51;
    case 329:
    case 331:
    case 333:
    case 335:
      sub_C01902F0(1, 4, 328);
      goto LABEL_51;
    case 338:
    case 340:
    case 342:
    case 344:
    case 346:
    case 348:
    case 350:
    case 352:
      sub_C01902F0(2, 8, 337);
      goto LABEL_51;
    case 355:
    case 357:
    case 359:
    case 361:
    case 363:
      sub_C01902F0(1, 5, 354);
      goto LABEL_51;
    case 369:
    case 371:
    case 373:
    case 375:
    case 377:
      sub_C01902F0(2, 5, 368);
      goto LABEL_51;
    case 381:
    case 383:
    case 385:
    case 387:
    case 389:
      sub_C01902F0(2, 5, 380);
      goto LABEL_51;
    case 399:
    case 401:
    case 403:
    case 405:
    case 407:
      sub_C01902F0(1, 5, 398);
      goto LABEL_51;
    case 410:
    case 412:
    case 414:
    case 416:
    case 418:
      sub_C01902F0(2, 5, 409);
      goto LABEL_51;
    case 424:
    case 427:
    case 430:
    case 433:
    case 436:
    case 439:
    case 442:
    case 445:
      sub_C01902F0(1, 8, 422);
      goto LABEL_51;
    case 450:
    case 453:
    case 456:
    case 459:
    case 462:
    case 465:
    case 468:
    case 471:
      sub_C01902F0(1, 8, 448);
      goto LABEL_51;
    case 476:
    case 479:
    case 482:
    case 485:
    case 488:
    case 491:
    case 494:
    case 497:
      sub_C01902F0(1, 8, 474);
      goto LABEL_51;
    case 505:
    case 510:
    case 515:
    case 520:
    case 525:
    case 530:
    case 535:
    case 540:
    case 545:
    case 550:
    case 555:
    case 560:
      sub_C01902F0(8, 12, 501);
      goto LABEL_51;
    case 567:
    case 570:
    case 573:
    case 576:
    case 579:
    case 582:
    case 585:
    case 588:
    case 591:
    case 594:
    case 597:
    case 600:
      sub_C01902F0(1, 12, 565);
      goto LABEL_51;
    case 604:
    case 606:
    case 608:
    case 610:
    case 612:
    case 614:
    case 616:
    case 618:
      sub_C01902F0(2, 8, 603);
      goto LABEL_51;
    case 621:
    case 623:
    case 625:
    case 627:
    case 629:
    case 631:
      sub_C01902F0(1, 6, 620);
      goto LABEL_51;
    case 635:
    case 638:
    case 641:
      sub_C01902F0(6, 3, 633);
      goto LABEL_51;
    case 646:
    case 649:
    case 652:
      sub_C01902F0(6, 3, 644);
      goto LABEL_51;
    case 656:
    case 658:
    case 660:
      sub_C01902F0(1, 3, 655);
      goto LABEL_51;
    case 666:
    case 668:
    case 670:
      sub_C01902F0(1, 3, 665);
      goto LABEL_51;
    case 675:
    case 677:
    case 679:
    case 681:
      sub_C01902F0(1, 4, 674);
      goto LABEL_51;
    case 684:
    case 686:
    case 688:
    case 690:
      sub_C01902F0(2, 4, 683);
      goto LABEL_51;
    case 693:
    case 695:
    case 697:
    case 699:
    case 701:
    case 703:
      sub_C01902F0(1, 6, 692);
      goto LABEL_51;
    case 707:
    case 709:
      sub_C01902F0(1, 2, 706);
      goto LABEL_51;
    case 712:
    case 714:
      sub_C01902F0(2, 2, 711);
      goto LABEL_51;
    case 718:
    case 720:
    case 722:
    case 724:
      sub_C01902F0(1, 4, 717);
      goto LABEL_51;
    case 727:
    case 729:
    case 731:
    case 733:
      sub_C01902F0(2, 4, 726);
      goto LABEL_51;
    case 739:
    case 741:
    case 743:
      sub_C01902F0(2, 3, 738);
      goto LABEL_51;
    case 746:
    case 748:
    case 750:
      sub_C01902F0(1, 3, 745);
      goto LABEL_51;
    case 755:
    case 757:
    case 759:
    case 761:
      sub_C01902F0(1, 4, 754);
      goto LABEL_51;
    case 764:
    case 766:
    case 768:
    case 770:
      sub_C01902F0(1, 4, 763);
      goto LABEL_51;
    case 807:
    case 809:
    case 811:
    case 813:
      sub_C01902F0(1, 4, 806);
      goto LABEL_51;
    case 816:
    case 818:
    case 820:
    case 822:
      sub_C01902F0(1, 4, 815);
LABEL_51:
      result = 1;
      break;
    default:
      result = a1;
      break;
  }
  return result;
}
int sub_C018FF10(int16_t a1)
{
  int result; 

  result = a1 - 825;
  switch ( a1 )
  {
    case 825:
    case 827:
    case 829:
    case 831:
      result = sub_C01902F0(1, 4, 824);
      break;
    case 826:
    case 828:
    case 830:
    case 832:
    case 833:
    case 835:
    case 837:
    case 839:
    case 841:
    case 842:
    case 844:
    case 846:
    case 848:
    case 850:
    case 851:
    case 853:
    case 855:
    case 857:
    case 859:
    case 860:
    case 861:
    case 862:
    case 863:
    case 865:
    case 867:
    case 868:
    case 870:
    case 872:
    case 873:
    case 875:
    case 877:
    case 878:
    case 880:
    case 882:
    case 883:
    case 885:
    case 887:
    case 888:
    case 890:
    case 892:
    case 893:
    case 895:
    case 897:
    case 898:
    case 899:
    case 900:
    case 902:
    case 904:
    case 905:
    case 907:
    case 909:
    case 910:
    case 911:
    case 912:
    case 913:
    case 914:
    case 915:
    case 916:
    case 918:
    case 920:
    case 921:
    case 922:
    case 923:
    case 924:
    case 925:
    case 927:
    case 929:
    case 930:
    case 931:
    case 932:
    case 934:
    case 936:
    case 937:
    case 939:
    case 941:
    case 942:
    case 944:
    case 946:
    case 947:
    case 949:
    case 951:
    case 952:
    case 954:
    case 956:
    case 957:
    case 959:
    case 961:
    case 962:
    case 963:
    case 964:
    case 965:
    case 966:
    case 968:
    case 969:
    case 971:
    case 972:
    case 974:
    case 975:
    case 977:
    case 978:
    case 980:
    case 981:
    case 983:
    case 984:
    case 986:
    case 987:
    case 989:
    case 990:
    case 992:
    case 993:
    case 995:
    case 996:
    case 998:
    case 999:
      return result;
    case 834:
    case 836:
    case 838:
    case 840:
      result = sub_C01902F0(1, 4, 833);
      break;
    case 843:
    case 845:
    case 847:
    case 849:
      result = sub_C01902F0(1, 4, 842);
      break;
    case 852:
    case 854:
    case 856:
    case 858:
      result = sub_C01902F0(1, 4, 851);
      break;
    case 864:
    case 866:
      result = sub_C01902F0(1, 2, 863);
      break;
    case 869:
    case 871:
      result = sub_C01902F0(2, 2, 868);
      break;
    case 874:
    case 876:
      result = sub_C01902F0(1, 2, 873);
      break;
    case 879:
    case 881:
      result = sub_C01902F0(2, 2, 878);
      break;
    case 884:
    case 886:
      result = sub_C01902F0(1, 2, 883);
      break;
    case 889:
    case 891:
      result = sub_C01902F0(1, 2, 888);
      break;
    case 894:
    case 896:
      result = sub_C01902F0(2, 2, 893);
      break;
    case 901:
    case 903:
      result = sub_C01902F0(1, 2, 900);
      break;
    case 906:
    case 908:
      result = sub_C01902F0(1, 2, 905);
      break;
    case 917:
    case 919:
      result = sub_C01902F0(1, 2, 916);
      break;
    case 926:
    case 928:
      result = sub_C01902F0(1, 2, 925);
      break;
    case 933:
    case 935:
      result = sub_C01902F0(1, 2, 932);
      break;
    case 938:
    case 940:
      result = sub_C01902F0(1, 2, 937);
      break;
    case 943:
    case 945:
      result = sub_C01902F0(1, 2, 942);
      break;
    case 948:
    case 950:
      result = sub_C01902F0(1, 2, 947);
      break;
    case 953:
    case 955:
      result = sub_C01902F0(1, 2, 952);
      break;
    case 958:
    case 960:
      result = sub_C01902F0(1, 2, 957);
      break;
    case 967:
    case 970:
    case 973:
    case 976:
    case 979:
    case 982:
    case 985:
    case 988:
    case 991:
    case 994:
    case 997:
    case 1000:
      result = sub_C01902F0(7, 12, 965);
      break;
    default:
      result = a1;
      break;
  }
  return result;
}
int16_t sub_C01902F0(char a1, int16_t a2, int16_t a3)
{
  LOBYTE((*off_C00E4230)[9675]) = a1;
  HIWORD((*off_C00E4230)[9675]) = a2;
  LOWORD((*off_C00E4230)[9676]) = a3;
  return a3;
}
int sub_C0190340(uint8_t *a1)
{
  int result; 
  int16_t i; 
  int16_t j; 
  int16_t k; 
  int16_t m; 
  int16_t n; 

  switch ( LOBYTE((*off_C00E4230)[9675]) )
  {
    case 1:
    case 2:
      HIWORD((*off_C00E4230)[9676]) = 0;
      HIWORD((*off_C00E4230)[9684]) = *(uint8_t *)(SLOWORD((*off_C00E4230)[9676]) + a1 + 3) & 0x7F;
      for ( i = 1; SHIWORD((*off_C00E4230)[9675]) - 1 > i; ++i )
      {
        *((uint16_t *)&(*off_C00E4230)[9676] + i + 1) = *(uint8_t *)(SLOWORD((*off_C00E4230)[9676]) + 2 * i + a1 - 1) & 0x7F;
        *((uint16_t *)&(*off_C00E4230)[9684] + i + 1) = *(uint8_t *)(SLOWORD((*off_C00E4230)[9676]) + 2 * i + a1 + 3) & 0x7F;
      }
      *((uint16_t *)&(*off_C00E4230)[9676] + i + 1) = *(uint8_t *)(SLOWORD((*off_C00E4230)[9676])
                                                            + 2 * SHIWORD((*off_C00E4230)[9675])
                                                            + a1
                                                            - 3)
                                                 & 0x7F;
      *((uint16_t *)&(*off_C00E4230)[9684] + i + 1) = 127;
      break;
    case 5:
    case 6:
      HIWORD((*off_C00E4230)[9676]) = 0;
      HIWORD((*off_C00E4230)[9684]) = *(uint8_t *)(SLOWORD((*off_C00E4230)[9676]) + a1 + 5) & 0x7F;
      for ( j = 1; SHIWORD((*off_C00E4230)[9675]) - 1 > j; ++j )
      {
        *((uint16_t *)&(*off_C00E4230)[9676] + j + 1) = *(uint8_t *)(3 * j + SLOWORD((*off_C00E4230)[9676]) + a1 - 1) & 0x7F;
        *((uint16_t *)&(*off_C00E4230)[9684] + j + 1) = *(uint8_t *)(3 * j + SLOWORD((*off_C00E4230)[9676]) + a1 + 5) & 0x7F;
      }
      *((uint16_t *)&(*off_C00E4230)[9676] + j + 1) = *(uint8_t *)(SLOWORD((*off_C00E4230)[9676])
                                                            + 3 * SHIWORD((*off_C00E4230)[9675])
                                                            + a1
                                                            - 4)
                                                 & 0x7F;
      *((uint16_t *)&(*off_C00E4230)[9684] + j + 1) = 127;
      break;
    case 0xC:
    case 0xD:
      HIWORD((*off_C00E4230)[9676]) = 0;
      HIWORD((*off_C00E4230)[9684]) = *(uint8_t *)(SLOWORD((*off_C00E4230)[9676]) + a1 + 5) & 0x7F;
      for ( k = 1; SHIWORD((*off_C00E4230)[9675]) - 1 > k; ++k )
      {
        *((uint16_t *)&(*off_C00E4230)[9676] + k + 1) = *(uint8_t *)(3 * k + SLOWORD((*off_C00E4230)[9676]) + a1 - 1) & 0x7F;
        *((uint16_t *)&(*off_C00E4230)[9684] + k + 1) = *(uint8_t *)(3 * k + SLOWORD((*off_C00E4230)[9676]) + a1 + 5) & 0x7F;
      }
      *((uint16_t *)&(*off_C00E4230)[9676] + k + 1) = *(uint8_t *)(SLOWORD((*off_C00E4230)[9676])
                                                            + 3 * SHIWORD((*off_C00E4230)[9675])
                                                            + a1
                                                            - 4)
                                                 & 0x7F;
      *((uint16_t *)&(*off_C00E4230)[9684] + k + 1) = 127;
      break;
    case 0xE:
    case 0xF:
      HIWORD((*off_C00E4230)[9676]) = 0;
      HIWORD((*off_C00E4230)[9684]) = *(uint8_t *)(SLOWORD((*off_C00E4230)[9676]) + a1 + 9) & 0x7F;
      for ( m = 1; SHIWORD((*off_C00E4230)[9675]) - 1 > m; ++m )
      {
        *((uint16_t *)&(*off_C00E4230)[9676] + m + 1) = *(uint8_t *)(5 * m + SLOWORD((*off_C00E4230)[9676]) + a1 - 1) & 0x7F;
        *((uint16_t *)&(*off_C00E4230)[9684] + m + 1) = *(uint8_t *)(5 * m + SLOWORD((*off_C00E4230)[9676]) + a1 + 9) & 0x7F;
      }
      *((uint16_t *)&(*off_C00E4230)[9676] + m + 1) = *(uint8_t *)(SLOWORD((*off_C00E4230)[9676])
                                                            + 5 * SHIWORD((*off_C00E4230)[9675])
                                                            + a1
                                                            - 6)
                                                 & 0x7F;
      *((uint16_t *)&(*off_C00E4230)[9684] + m + 1) = 127;
      break;
    default:
      break;
  }
  for ( n = 0; ; ++n )
  {
    result = SHIWORD((*off_C00E4230)[9675]);
    if ( result <= n )
      break;
    if ( *((int16_t *)&(*off_C00E4230)[9676] + n + 1) >= 0 )
    {
      if ( *((int16_t *)&(*off_C00E4230)[9676] + n + 1) >= 128 )
        *((uint16_t *)&(*off_C00E4230)[9676] + n + 1) = 127;
    }
    else
    {
      *((uint16_t *)&(*off_C00E4230)[9676] + n + 1) = 0;
    }
    if ( *((int16_t *)&(*off_C00E4230)[9684] + n + 1) >= 0 )
    {
      if ( *((int16_t *)&(*off_C00E4230)[9684] + n + 1) >= 128 )
        *((uint16_t *)&(*off_C00E4230)[9684] + n + 1) = 127;
    }
    else
    {
      *((uint16_t *)&(*off_C00E4230)[9684] + n + 1) = 0;
    }
    if ( *((int16_t *)&(*off_C00E4230)[9676] + n + 1) > *((int16_t *)&(*off_C00E4230)[9684] + n + 1) )
    {
      *((uint16_t *)&(*off_C00E4230)[9684] + n + 1) = (*((int16_t *)&(*off_C00E4230)[9684] + n + 1)
                                                  + *((int16_t *)&(*off_C00E4230)[9676] + n + 1)) >> 1;
      *((uint16_t *)&(*off_C00E4230)[9676] + n + 1) = *((uint16_t *)&(*off_C00E4230)[9684] + n + 1);
    }
  }
  return result;
}
int16_t sub_C01909D0(int16_t a1)
{
  int16_t result; 
  int16_t v2; 

  v2 = a1 - LOWORD((*off_C00E4230)[9676]);
  switch ( LOBYTE((*off_C00E4230)[9675]) )
  {
    case 1:
    case 2:
      result = *(uint16_t *)((char *)&(*off_C00E4230)[9676] + ((v2 - 1) & 0xFFFFFFFE) + 2);
      break;
    case 5:
    case 6:
    case 0xC:
    case 0xD:
      result = *((uint16_t *)&(*off_C00E4230)[9676] + (v2 - 2) / 3 + 1);
      break;
    case 0xE:
    case 0xF:
      result = *((uint16_t *)&(*off_C00E4230)[9676] + (v2 - 4) / 5 + 1);
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
int16_t sub_C0190AF0(int16_t a1)
{
  int16_t result; 
  int16_t v2; 

  v2 = a1 - LOWORD((*off_C00E4230)[9676]);
  switch ( LOBYTE((*off_C00E4230)[9675]) )
  {
    case 1:
    case 2:
      result = *(uint16_t *)((char *)&(*off_C00E4230)[9684] + ((v2 - 1) & 0xFFFFFFFE) + 2);
      break;
    case 5:
    case 6:
    case 0xC:
    case 0xD:
      result = *((uint16_t *)&(*off_C00E4230)[9684] + (v2 - 2) / 3 + 1);
      break;
    case 0xE:
    case 0xF:
      result = *((uint16_t *)&(*off_C00E4230)[9684] + (v2 - 4) / 5 + 1);
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
int sub_C0190C10(int16_t a1, uint8_t a2)
{
  if ( a1 <= 1386 )
    return sub_C019F550(
             (uint8_t)byte_C00F3CF4[6 * *((uint8_t *)&(*off_C00E4230)[5969] + a1 + 1)],
             (char *)&(*off_C00E4230)[5500] + 1387 * a2 + a1 + 3);
  else
    return sub_C019F550(0, (char *)&(*off_C00E4230)[5500] + 1387 * a2 + a1 + 3);
}
int sub_C0190CA0(int16_t a1, int a2, uint8_t a3)
{
  if ( a1 <= 1386 )
    return sub_C019F880(
             (uint8_t)byte_C00F3CF4[6 * *((uint8_t *)&(*off_C00E4230)[5969] + a1 + 1)],
             a2,
             (char *)&(*off_C00E4230)[5500] + 1387 * a3 + a1 + 3);
  else
    return sub_C019F880(0, a2, (char *)&(*off_C00E4230)[5500] + 1387 * a3 + a1 + 3);
}
int sub_C0190D30(int16_t a1, uint8_t *a2)
{
  if ( a1 <= 1386 )
    return sub_C019F550((uint8_t)byte_C00F3CF4[6 * *((uint8_t *)&(*off_C00E4230)[5969] + a1 + 1)], a2);
  else
    return sub_C019F550(0, a2);
}
int sub_C0190D90(int a1)
{
  return sub_C0190DB0(a1);
}
int16_t sub_C0190DB0(int16_t a1)
{
  int16_t v2; 

  v2 = -1;
  if ( a1 > 85 )
  {
    switch ( a1 )
    {
      case 90:
      case 706:
        return 5;
      case 100:
      case 422:
      case 448:
      case 474:
        return 26;
      case 126:
        return 14;
      case 140:
      case 328:
      case 674:
      case 683:
        return 9;
      case 149:
      case 156:
      case 655:
      case 665:
        return 7;
      case 163:
      case 176:
      case 189:
      case 620:
      case 692:
        return 13;
      case 204:
      case 221:
      case 290:
      case 337:
      case 603:
        return 17;
      case 239:
        return 50;
      case 307:
        return 20;
      case 354:
      case 368:
      case 380:
      case 398:
      case 409:
      case 633:
      case 644:
        return 11;
      case 501:
        return 64;
      case 565:
        return 38;
      case 711:
      case 863:
      case 868:
      case 873:
      case 878:
      case 883:
      case 888:
      case 893:
      case 900:
      case 905:
      case 916:
      case 925:
      case 932:
      case 937:
      case 942:
      case 947:
      case 952:
      case 957:
        v2 = 5;
        break;
      case 717:
      case 726:
      case 754:
      case 763:
      case 806:
      case 815:
      case 824:
      case 833:
      case 842:
      case 851:
        v2 = 9;
        break;
      case 738:
      case 745:
        v2 = 7;
        break;
      case 965:
        v2 = 38;
        break;
      default:
        return v2;
    }
  }
  else if ( a1 == 85 )
  {
    return 5;
  }
  else if ( a1 == 72 )
  {
    return 13;
  }
  return v2;
}
int *sub_C0191530(int16_t a1)
{
  int v1; 
  int v2; 
  int16_t v3; 
  int v4; 
  int16_t v5; 
  int v6; 
  int16_t v7; 
  int v8; 
  int16_t v9; 
  int *result; 
  int16_t v11; 
  int16_t v12; 
  int16_t v13; 
  int16_t v14; 
  int16_t v15; 
  int16_t v16; 
  int16_t v17; 
  int16_t v18; 
  int16_t v19; 
  int16_t v20; 
  int16_t v21; 
  int16_t v22; 
  int16_t v23; 
  int16_t v24; 
  int16_t v25; 
  int16_t v26; 
  int16_t v27; 
  int16_t v28; 
  int16_t v29; 

  v29 = *((uint8_t *)&(*off_C00E4230)[8026] + LOBYTE((*off_C00E4230)[9104]));
  v15 = *((uint8_t *)&(*off_C00E4230)[8058] + LOBYTE((*off_C00E4230)[9104]));
  v27 = *((uint8_t *)&(*off_C00E4230)[8090] + LOBYTE((*off_C00E4230)[9104]));
  v14 = *((uint8_t *)&(*off_C00E4230)[8122] + LOBYTE((*off_C00E4230)[9104]));
  v11 = *((uint8_t *)&(*off_C00E4230)[8154] + LOBYTE((*off_C00E4230)[9104]));
  v28 = *((uint8_t *)&(*off_C00E4230)[8186] + LOBYTE((*off_C00E4230)[9104]));
  v13 = HIBYTE((*off_C00E4230)[5701]);
  v12 = LOBYTE((*off_C00E4230)[5702]);
  if ( HIBYTE((*off_C00E4230)[5715]) == 2 )
  {
    (*off_C00E4230)[9633] = (int16_t)(v15 * (v15 + 131)) << 15;
    (*off_C00E4230)[9634] = 1073709056;
    (*off_C00E4230)[9630] = 0x3FFFFFFF;
  }
  else
  {
    if ( *((uint8_t *)&(*off_C00E4230)[8154] + LOBYTE((*off_C00E4230)[9104])) >= (int)*((uint8_t *)&(*off_C00E4230)[8058]
                                                                                              + LOBYTE((*off_C00E4230)[9104])) )
      v1 = (int16_t)(v15 * (v15 + 131));
    else
      v1 = (int16_t)((v11 + (((v15 - v11) * ((2032 - HIBYTE((*off_C00E4230)[5701]) * (127 - a1)) >> 4)) >> 7))
                   * (v11 + (((v15 - v11) * ((2032 - HIBYTE((*off_C00E4230)[5701]) * (127 - a1)) >> 4)) >> 7) + 131));
    (*off_C00E4230)[9633] = v1 << 15;
    (*off_C00E4230)[9634] = (int16_t)((v11 + (((127 - v11) * ((2032 - v13 * (127 - a1)) >> 4)) >> 7))
                                    * (v11 + (((127 - v11) * ((2032 - v13 * (127 - a1)) >> 4)) >> 7) + 131)) << 15;
    (*off_C00E4230)[9630] = 1698634555;
  }
  (*off_C00E4230)[9629] = 1698634555;
  v16 = ((127 - v29) << 6) + 32 * (127 - v29) + 3 * v12 * (127 - a1) - 1024;
  HIWORD((*off_C00E4230)[9638]) = v16;
  HIWORD(v2) = HIWORD(off_C00E4230);
  LOWORD(v2) = (char)((*((uint8_t *)&(*off_C00E4230)[4947] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F) - 64);
  v17 = sub_C0193570(v16, v2);
  if ( v17 <= 14336 )
  {
    v3 = v17;
    if ( v17 <= 0 )
      v3 = 0;
    v18 = v3;
  }
  else
  {
    v18 = 14336;
  }
  if ( v18 != 0 )
    LOWORD((*off_C00E4230)[9627]) = word_C00E93B0[v18 & 0x3FF] >> (v18 >> 10);
  else
    LOWORD((*off_C00E4230)[9627]) = 0x7FFF;
  v19 = ((127 - v27) << 6) + 32 * (127 - v27) + 3 * v12 * (127 - a1) - 1024;
  LOWORD((*off_C00E4230)[9639]) = v19;
  HIWORD(v4) = HIWORD(off_C00E4230);
  LOWORD(v4) = (char)((*((uint8_t *)&(*off_C00E4230)[4947] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F) - 64);
  v20 = sub_C0193570(v19, v4);
  if ( v20 <= 14336 )
  {
    v5 = v20;
    if ( v20 <= 0 )
      v5 = 0;
    v21 = v5;
  }
  else
  {
    v21 = 14336;
  }
  if ( v21 != 0 )
    HIWORD((*off_C00E4230)[9627]) = word_C00E93B0[v21 & 0x3FF] >> (v21 >> 10);
  else
    HIWORD((*off_C00E4230)[9627]) = 0x7FFF;
  (*off_C00E4230)[9636] = 1073709056;
  (*off_C00E4230)[9635] = (*off_C00E4230)[9636];
  HIWORD(v6) = HIWORD(off_C00E4230);
  LOWORD(v6) = (char)((*((uint8_t *)&(*off_C00E4230)[4947] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) & 0x7F) - 64);
  v22 = sub_C01935E0(96 * (127 - v14) - 1024, v6);
  if ( v22 <= 14336 )
  {
    v7 = v22;
    if ( v22 <= 0 )
      v7 = 0;
    v23 = v7;
  }
  else
  {
    v23 = 14336;
  }
  if ( v23 != 0 )
    LOWORD((*off_C00E4230)[9628]) = word_C00E93B0[v23 & 0x3FF] >> (v23 >> 10);
  else
    LOWORD((*off_C00E4230)[9628]) = 0x7FFF;
  (*off_C00E4230)[9632] = 0;
  v24 = 96 * (127 - v28) - 1024;
  HIWORD((*off_C00E4230)[9639]) = v24;
  HIWORD(v8) = HIWORD(off_C00E4230);
  LOWORD(v8) = (char)((*((uint8_t *)&(*off_C00E4230)[4948] + 110 * BYTE1((*off_C00E4230)[5880])) & 0x7F) - 64);
  v25 = sub_C0193640(v24, v8);
  if ( v25 <= 14336 )
  {
    v9 = v25;
    if ( v25 <= 0 )
      v9 = 0;
    v26 = v9;
  }
  else
  {
    v26 = 14336;
  }
  if ( v26 != 0 )
    HIWORD((*off_C00E4230)[9628]) = word_C00E93B0[v26 & 0x3FF] >> (v26 >> 10);
  else
    HIWORD((*off_C00E4230)[9628]) = 0x7FFF;
  result = (int *)off_C00E4230;
  LOWORD((*off_C00E4230)[9638]) = (*off_C00E4230)[9633] < (*off_C00E4230)[9637];
  return result;
}
int sub_C0191BD0()
{
  LOWORD((*off_C00E4230)[9638]) = 3;
  HIWORD((*off_C00E4230)[9638]) = 0x7FFF;
  LOWORD((*off_C00E4230)[9639]) = 0x7FFF;
  HIWORD((*off_C00E4230)[9639]) = 0x7FFF;
  LOWORD((*off_C00E4230)[9651]) = 3;
  LOWORD((*off_C00E4230)[9664]) = 3;
  HIWORD((*off_C00E4230)[9664]) = 0x7FFF;
  LOWORD((*off_C00E4230)[9665]) = 0x7FFF;
  HIWORD((*off_C00E4230)[9665]) = 0x7FFF;
  LOWORD((*off_C00E4230)[9673]) = 3;
  return 0;
}
int *sub_C0191DF0()
{
  int *result; 

  result = (int *)off_C00E4230;
  LOWORD((*off_C00E4230)[9638]) = 3;
  return result;
}
int *sub_C0191E10(int16_t a1)
{
  int v1; 
  int v2; 
  int16_t v3; 
  int v4; 
  int16_t v5; 
  int v6; 
  int v7; 
  int16_t v8; 
  int *result; 
  int16_t v10; 
  int16_t v11; 
  int16_t v12; 
  int16_t v13; 
  int16_t v14; 
  int16_t v15; 
  int16_t v16; 
  int16_t v17; 
  int v18; 
  int v19; 
  int16_t v20; 
  int16_t v21; 
  int16_t v22; 
  int16_t v23; 
  int16_t v24; 
  int16_t v25; 
  int16_t v26; 

  v14 = *((uint8_t *)&(*off_C00E4230)[8218] + LOBYTE((*off_C00E4230)[9104]));
  v16 = *((char *)&(*off_C00E4230)[8250] + LOBYTE((*off_C00E4230)[9104]));
  v10 = *((uint8_t *)&(*off_C00E4230)[8282] + LOBYTE((*off_C00E4230)[9104]));
  v17 = *((char *)&(*off_C00E4230)[8314] + LOBYTE((*off_C00E4230)[9104]));
  v15 = *((uint8_t *)&(*off_C00E4230)[8346] + LOBYTE((*off_C00E4230)[9104]));
  v26 = *((uint8_t *)&(*off_C00E4230)[8378] + LOBYTE((*off_C00E4230)[9104]));
  v13 = *((char *)&(*off_C00E4230)[8410] + LOBYTE((*off_C00E4230)[9104]));
  v12 = LOBYTE((*off_C00E4230)[5716]);
  v11 = (char)((BYTE1((*off_C00E4230)[5716]) & 0x3F) - (BYTE1((*off_C00E4230)[5716]) & 0x40));
  HIWORD((*off_C00E4230)[9651]) = (int)(16 * ((int16_t)(v14 * (v14 + 75)) & 0xFFFFFFE0)) >> 10;
  HIWORD(v1) = HIWORD(off_C00E4230);
  LOWORD(v1) = (char)((*((uint8_t *)&(*off_C00E4230)[4965] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F) - 64);
  if ( v17 >= 0 )
  {
    (*off_C00E4230)[9642] = (v16 * ((2032 - v12 * (127 - a1)) >> 3) + (int16_t)sub_C0193D40(v1)) << 14;
    (*off_C00E4230)[9650] = (*off_C00E4230)[9642];
    (*off_C00E4230)[9647] = v17 * (((2032 - v12 * (127 - a1)) & 0xFFFFFFF8) << 11);
    v19 = (*off_C00E4230)[9647] - (*off_C00E4230)[9650];
    (*off_C00E4230)[9643] = v19 + (v19 >> 1) + (v19 >> 4) + (*off_C00E4230)[9650];
    LOWORD((*off_C00E4230)[9652]) = 0;
  }
  else
  {
    (*off_C00E4230)[9642] = (-(v16 * ((2032 - v12 * (127 - a1)) >> 3)) - (int16_t)sub_C0193D40(v1)) << 14;
    (*off_C00E4230)[9650] = (*off_C00E4230)[9642];
    (*off_C00E4230)[9647] = -16384 * v17 * ((2032 - v12 * (127 - a1)) >> 3);
    v18 = (*off_C00E4230)[9647] - (*off_C00E4230)[9650];
    (*off_C00E4230)[9643] = v18 + (v18 >> 1) + (v18 >> 4) + (*off_C00E4230)[9650];
    LOWORD((*off_C00E4230)[9652]) = 1;
  }
  HIWORD(v2) = HIWORD(off_C00E4230);
  LOWORD(v2) = (char)((*((uint8_t *)&(*off_C00E4230)[4965] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) & 0x7F) - 64);
  v20 = sub_C0193570(((127 - v10) << 6) + 32 * (127 - v10) + 2 * v11 * (127 - a1) - 1024, v2);
  if ( v20 <= 14336 )
  {
    v3 = v20;
    if ( v20 <= 0 )
      v3 = 0;
    v21 = v3;
  }
  else
  {
    v21 = 14336;
  }
  if ( v21 != 0 )
    HIWORD((*off_C00E4230)[9640]) = word_C00E93B0[v21 & 0x3FF] >> (v21 >> 10);
  else
    HIWORD((*off_C00E4230)[9640]) = 0x7FFF;
  (*off_C00E4230)[9644] = 0;
  HIWORD(v4) = HIWORD(off_C00E4230);
  LOWORD(v4) = (char)((*((uint8_t *)&(*off_C00E4230)[4965] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) & 0x7F) - 64);
  v22 = sub_C0193570(((127 - v15) << 6) + 32 * (127 - v15) + 2 * v11 * (127 - a1) - 1024, v4);
  if ( v22 <= 14336 )
  {
    v5 = v22;
    if ( v22 <= 0 )
      v5 = 0;
    v23 = v5;
  }
  else
  {
    v23 = 14336;
  }
  if ( v23 != 0 )
    LOWORD((*off_C00E4230)[9641]) = word_C00E93B0[v23 & 0x3FF] >> (v23 >> 10);
  else
    LOWORD((*off_C00E4230)[9641]) = 0x7FFF;
  HIWORD(v6) = HIWORD(off_C00E4230);
  LOWORD(v6) = (char)((*((uint8_t *)&(*off_C00E4230)[4966] + 110 * BYTE1((*off_C00E4230)[5880])) & 0x7F) - 64);
  (*off_C00E4230)[9645] = (v13 << 22) + ((int16_t)sub_C0193D40(v6) << 14);
  HIWORD(v7) = HIWORD(off_C00E4230);
  LOWORD(v7) = (char)((*((uint8_t *)&(*off_C00E4230)[4966] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) & 0x7F) - 64);
  v24 = sub_C0193640(96 * (127 - v26) - 1024, v7);
  if ( v24 <= 14336 )
  {
    v8 = v24;
    if ( v24 <= 0 )
      v8 = 0;
    v25 = v8;
  }
  else
  {
    v25 = 14336;
  }
  if ( v25 != 0 )
    HIWORD((*off_C00E4230)[9641]) = word_C00E93B0[v25 & 0x3FF] >> (v25 >> 10);
  else
    HIWORD((*off_C00E4230)[9641]) = 0x7FFF;
  result = (int *)off_C00E4230;
  LOWORD((*off_C00E4230)[9651]) = 0;
  return result;
}
int sub_C01924E0()
{
  int v0; 
  int16_t v2; 

  switch ( LOWORD((*off_C00E4230)[9651]) )
  {
    case 0:
      v2 = HIWORD((*off_C00E4230)[9651]);
      HIWORD((*off_C00E4230)[9651]) = v2 - 1;
      if ( v2 < 0 )
        LOWORD((*off_C00E4230)[9651]) = 1;
      break;
    case 1:
      (*off_C00E4230)[9650] += *((int16_t *)&(*off_C00E4230)[9640] + SLOWORD((*off_C00E4230)[9651]))
                             * (((*off_C00E4230)[SLOWORD((*off_C00E4230)[9651]) + 9642] - (*off_C00E4230)[9650]) >> 15);
      if ( (*off_C00E4230)[9647] <= (*off_C00E4230)[9642] )
      {
        if ( (*off_C00E4230)[SLOWORD((*off_C00E4230)[9651]) + 9646] >= (*off_C00E4230)[9650] )
        {
          (*off_C00E4230)[9650] = (*off_C00E4230)[SLOWORD((*off_C00E4230)[9651]) + 9646];
          LOWORD((*off_C00E4230)[9651]) = 2;
        }
      }
      else if ( (*off_C00E4230)[SLOWORD((*off_C00E4230)[9651]) + 9646] <= (*off_C00E4230)[9650] )
      {
        (*off_C00E4230)[9650] = (*off_C00E4230)[SLOWORD((*off_C00E4230)[9651]) + 9646];
        LOWORD((*off_C00E4230)[9651]) = 2;
      }
      break;
    case 2:
    case 3:
      (*off_C00E4230)[9650] += *((int16_t *)&(*off_C00E4230)[9640] + SLOWORD((*off_C00E4230)[9651]))
                             * (((*off_C00E4230)[SLOWORD((*off_C00E4230)[9651]) + 9642] - (*off_C00E4230)[9650]) >> 15);
      break;
    default:
      break;
  }
  if ( SLOWORD((*off_C00E4230)[9651]) >= 2 )
  {
    v0 = (*off_C00E4230)[SLOWORD((*off_C00E4230)[9651]) + 9642];
    if ( v0 <= (*off_C00E4230)[9650] )
      v0 = (*off_C00E4230)[9650];
    (*off_C00E4230)[9650] = v0;
  }
  if ( LOWORD((*off_C00E4230)[9652]) == 1 )
    return -(int16_t)((*off_C00E4230)[9650] >> 15);
  else
    return (*off_C00E4230)[9650] >> 15;
}
int sub_C0192790()
{
  int result; 

  LOWORD((*off_C00E4230)[9651]) = 3;
  if ( LOWORD((*off_C00E4230)[9652]) == 1 )
    (*off_C00E4230)[9650] = -(*off_C00E4230)[9650];
  if ( (*off_C00E4230)[9645] <= (*off_C00E4230)[9650] )
  {
    result = (int)off_C00E4230;
    LOWORD((*off_C00E4230)[9652]) = 0;
  }
  else
  {
    LOWORD((*off_C00E4230)[9652]) = 1;
    (*off_C00E4230)[9650] = -(*off_C00E4230)[9650];
    result = -(*off_C00E4230)[9645];
    (*off_C00E4230)[9645] = result;
  }
  return result;
}
int *sub_C0192850(int a1)
{
  int v1; 
  int v2; 
  int16_t v3; 
  int v4; 
  int16_t v5; 
  int v6; 
  int16_t v7; 
  int v8; 
  int16_t v9; 
  int *result; 
  int16_t v11; 
  int16_t v12; 
  int16_t v13; 
  int16_t v14; 
  int16_t v15; 
  int16_t v16; 
  int16_t v17; 
  int16_t v18; 
  int16_t v19; 
  int16_t v20; 
  int16_t v21; 
  int16_t v22; 
  int16_t v23; 
  int16_t v24; 
  int16_t v25; 
  int16_t v26; 
  int16_t v27; 
  int16_t v28; 
  int16_t v29; 
  int16_t v30; 

  v29 = *((uint8_t *)&(*off_C00E4230)[8442] + BYTE1((*off_C00E4230)[9104]));
  v15 = *((uint8_t *)&(*off_C00E4230)[8474] + BYTE1((*off_C00E4230)[9104]));
  v27 = *((uint8_t *)&(*off_C00E4230)[8506] + BYTE1((*off_C00E4230)[9104]));
  v14 = *((uint8_t *)&(*off_C00E4230)[8538] + BYTE1((*off_C00E4230)[9104]));
  v11 = *((uint8_t *)&(*off_C00E4230)[8570] + BYTE1((*off_C00E4230)[9104]));
  v28 = *((uint8_t *)&(*off_C00E4230)[8602] + BYTE1((*off_C00E4230)[9104]));
  v13 = BYTE1((*off_C00E4230)[5733]);
  v12 = BYTE2((*off_C00E4230)[5733]);
  v30 = sub_C01936B0(a1);
  if ( v11 >= v15 )
    v1 = (int16_t)(v15 * (v15 + 131));
  else
    v1 = (int16_t)((v11 + (((v15 - v11) * ((2032 - v13 * (127 - v30)) >> 4)) >> 7))
                 * (v11 + (((v15 - v11) * ((2032 - v13 * (127 - v30)) >> 4)) >> 7) + 131));
  (*off_C00E4230)[9659] = v1 << 15;
  (*off_C00E4230)[9660] = (int16_t)((v11 + (((127 - v11) * ((2032 - v13 * (127 - v30)) >> 4)) >> 7))
                                  * (v11 + (((127 - v11) * ((2032 - v13 * (127 - v30)) >> 4)) >> 7) + 131)) << 15;
  (*off_C00E4230)[9662] = 1073709056;
  (*off_C00E4230)[9661] = (*off_C00E4230)[9662];
  (*off_C00E4230)[9656] = 1698634555;
  (*off_C00E4230)[9655] = (*off_C00E4230)[9656];
  (*off_C00E4230)[9658] = 0;
  v16 = ((127 - v29) << 6) + 32 * (127 - v29) + 3 * v12 * (127 - v30) - 1024;
  HIWORD((*off_C00E4230)[9664]) = v16;
  HIWORD(v2) = HIWORD(off_C00E4230);
  LOWORD(v2) = (char)((*((uint8_t *)&(*off_C00E4230)[4947] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F) - 64);
  v17 = sub_C0193570(v16, v2);
  if ( v17 <= 14336 )
  {
    v3 = v17;
    if ( v17 <= 0 )
      v3 = 0;
    v18 = v3;
  }
  else
  {
    v18 = 14336;
  }
  if ( v18 != 0 )
    HIWORD((*off_C00E4230)[9652]) = word_C00E93B0[v18 & 0x3FF] >> (v18 >> 10);
  else
    HIWORD((*off_C00E4230)[9652]) = 0x7FFF;
  v19 = ((127 - v27) << 6) + 32 * (127 - v27) + 3 * v12 * (127 - v30) - 1024;
  LOWORD((*off_C00E4230)[9665]) = v19;
  HIWORD(v4) = HIWORD(off_C00E4230);
  LOWORD(v4) = (char)((*((uint8_t *)&(*off_C00E4230)[4947] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F) - 64);
  v20 = sub_C0193570(v19, v4);
  if ( v20 <= 14336 )
  {
    v5 = v20;
    if ( v20 <= 0 )
      v5 = 0;
    v21 = v5;
  }
  else
  {
    v21 = 14336;
  }
  if ( v21 != 0 )
    LOWORD((*off_C00E4230)[9653]) = word_C00E93B0[v21 & 0x3FF] >> (v21 >> 10);
  else
    LOWORD((*off_C00E4230)[9653]) = 0x7FFF;
  HIWORD(v6) = HIWORD(off_C00E4230);
  LOWORD(v6) = (char)((*((uint8_t *)&(*off_C00E4230)[4947] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) & 0x7F) - 64);
  v22 = sub_C01935E0(96 * (127 - v14) - 1024, v6);
  if ( v22 <= 14336 )
  {
    v7 = v22;
    if ( v22 <= 0 )
      v7 = 0;
    v23 = v7;
  }
  else
  {
    v23 = 14336;
  }
  if ( v23 != 0 )
    HIWORD((*off_C00E4230)[9653]) = word_C00E93B0[v23 & 0x3FF] >> (v23 >> 10);
  else
    HIWORD((*off_C00E4230)[9653]) = 0x7FFF;
  v24 = 96 * (127 - v28) - 1024;
  HIWORD((*off_C00E4230)[9665]) = v24;
  HIWORD(v8) = HIWORD(off_C00E4230);
  LOWORD(v8) = (char)((*((uint8_t *)&(*off_C00E4230)[4948] + 110 * BYTE1((*off_C00E4230)[5880])) & 0x7F) - 64);
  v25 = sub_C0193640(v24, v8);
  if ( v25 <= 14336 )
  {
    v9 = v25;
    if ( v25 <= 0 )
      v9 = 0;
    v26 = v9;
  }
  else
  {
    v26 = 14336;
  }
  if ( v26 != 0 )
    LOWORD((*off_C00E4230)[9654]) = word_C00E93B0[v26 & 0x3FF] >> (v26 >> 10);
  else
    LOWORD((*off_C00E4230)[9654]) = 0x7FFF;
  LOWORD((*off_C00E4230)[9664]) = 0;
  result = (int *)off_C00E4230;
  (*off_C00E4230)[9663] = 0;
  return result;
}
int sub_C0192E90()
{
  int v0; 

  (*off_C00E4230)[9663] += *((int16_t *)&(*off_C00E4230)[9652] + SLOWORD((*off_C00E4230)[9664]) + 1)
                         * (((*off_C00E4230)[SLOWORD((*off_C00E4230)[9664]) + 9655] - (*off_C00E4230)[9663]) >> 15);
  if ( (*off_C00E4230)[SLOWORD((*off_C00E4230)[9664]) + 9659] <= (*off_C00E4230)[9663] )
  {
    (*off_C00E4230)[9663] = (*off_C00E4230)[SLOWORD((*off_C00E4230)[9664]) + 9659];
    if ( SLOWORD((*off_C00E4230)[9664]) <= 1 )
      ++LOWORD((*off_C00E4230)[9664]);
  }
  if ( (*off_C00E4230)[9663] <= 1073709056 )
  {
    v0 = (*off_C00E4230)[9663];
    if ( v0 <= 0 )
      v0 = 0;
    (*off_C00E4230)[9663] = v0;
  }
  else
  {
    (*off_C00E4230)[9663] = 1073709056;
  }
  return (*off_C00E4230)[9663] >> 15;
}
int *sub_C0192FC0()
{
  int *result; 

  result = (int *)off_C00E4230;
  LOWORD((*off_C00E4230)[9664]) = 3;
  return result;
}
int *sub_C0192FE0()
{
  int16_t v0; 
  int *result; 
  int16_t v2; 
  int16_t v3; 
  int16_t v4; 
  int16_t v5; 

  v3 = *((uint8_t *)&(*off_C00E4230)[8634] + LOBYTE((*off_C00E4230)[9104]));
  v2 = *((uint8_t *)&(*off_C00E4230)[8666] + LOBYTE((*off_C00E4230)[9104]));
  HIWORD((*off_C00E4230)[9673]) = sub_C0193840((uint16_t)((int)(16 * ((int16_t)(v3 * (v3 + 75)) & 0xFFFFFFE0)) >> 10));
  LOWORD((*off_C00E4230)[9674]) = HIWORD((*off_C00E4230)[9673]);
  if ( LOBYTE((*off_C00E4230)[6326]) == 2 )
    (*off_C00E4230)[9670] = 0;
  else
    (*off_C00E4230)[9670] = (int16_t)sub_C0193760((int16_t)(v2 * (v2 + 131)) >> 8) << 23;
  (*off_C00E4230)[9671] = 0;
  v4 = 96 * (127 - (96 - (v3 >> 1))) - 1024;
  if ( v4 <= 14336 )
  {
    v0 = 96 * (127 - (96 - (v3 >> 1))) - 1024;
    if ( v4 <= 0 )
      v0 = 0;
    v5 = v0;
  }
  else
  {
    v5 = 14336;
  }
  if ( v5 != 0 )
    LOWORD((*off_C00E4230)[9667]) = word_C00E93B0[v5 & 0x3FF] >> (v5 >> 10);
  else
    LOWORD((*off_C00E4230)[9667]) = 0x7FFF;
  HIWORD((*off_C00E4230)[9667]) = 0x2000;
  (*off_C00E4230)[9672] = 0;
  result = (int *)off_C00E4230;
  LOWORD((*off_C00E4230)[9673]) = 0;
  return result;
}
int sub_C01931D0()
{
  int v0; 
  int v2; 
  int16_t v3; 

  v2 = SLOWORD((*off_C00E4230)[9673]);
  if ( v2 < 0 )
  {
LABEL_7:
    (*off_C00E4230)[9672] += *((int16_t *)&(*off_C00E4230)[9666] + SLOWORD((*off_C00E4230)[9673]))
                           * (((*off_C00E4230)[SLOWORD((*off_C00E4230)[9673]) + 9668] - (*off_C00E4230)[9672]) >> 15);
    goto LABEL_12;
  }
  if ( v2 > 1 )
  {
    if ( v2 == 3 )
    {
      (*off_C00E4230)[9672] += *((int16_t *)&(*off_C00E4230)[9666] + SLOWORD((*off_C00E4230)[9673]))
                             * (((*off_C00E4230)[SLOWORD((*off_C00E4230)[9673]) + 9668] - (*off_C00E4230)[9672]) >> 15);
      if ( (*off_C00E4230)[9672] <= 0 )
      {
        LOWORD((*off_C00E4230)[9673]) = 0;
        (*off_C00E4230)[9672] = 0;
        LOWORD((*off_C00E4230)[9674]) = HIWORD((*off_C00E4230)[9673]);
      }
    }
    goto LABEL_7;
  }
  v3 = (*off_C00E4230)[9674];
  LOWORD((*off_C00E4230)[9674]) = v3 - 1;
  if ( v3 < 0 )
    LOWORD((*off_C00E4230)[9673]) = 2;
LABEL_12:
  if ( (*off_C00E4230)[9672] <= 1073709056 )
  {
    v0 = (*off_C00E4230)[9672];
    if ( v0 <= 0 )
      v0 = 0;
    (*off_C00E4230)[9672] = v0;
  }
  else
  {
    (*off_C00E4230)[9672] = 1073709056;
  }
  return (*off_C00E4230)[9672] >> 23;
}
int sub_C01933B0()
{
  ;

  return 0;
}
int *sub_C01933C0()
{
  int *result; 

  result = (int *)off_C00E4230;
  LOWORD((*off_C00E4230)[9673]) = 3;
  return result;
}
int *sub_C01933E0()
{
  int *result; 

  LOWORD((*off_C00E4230)[9638]) = 3;
  LOWORD((*off_C00E4230)[9651]) = 3;
  LOWORD((*off_C00E4230)[9664]) = 3;
  LOWORD((*off_C00E4230)[9673]) = 3;
  (*off_C00E4230)[9632] = 0;
  (*off_C00E4230)[9645] = 0;
  (*off_C00E4230)[9671] = 0;
  (*off_C00E4230)[9658] = 0;
  (*off_C00E4230)[9637] = 0;
  HIWORD((*off_C00E4230)[9651]) = 0;
  (*off_C00E4230)[9650] = 0;
  (*off_C00E4230)[9663] = 0;
  HIWORD((*off_C00E4230)[9673]) = 0;
  result = (int *)off_C00E4230;
  (*off_C00E4230)[9672] = 0;
  return result;
}
int sub_C01934C0()
{
  int result; 

  (*off_C00E4230)[9631] = (int16_t)(*((uint8_t *)&(*off_C00E4230)[8154] + LOBYTE((*off_C00E4230)[9104]))
                                  * (*((uint8_t *)&(*off_C00E4230)[8154] + LOBYTE((*off_C00E4230)[9104])) + 131)) << 15;
  result = 8454144 * *((uint8_t *)&(*off_C00E4230)[8570] + LOBYTE((*off_C00E4230)[9104]));
  (*off_C00E4230)[9657] = result;
  return result;
}
int16_t sub_C0193570(int16_t a1, int16_t a2)
{
  int16_t v3; 

  if ( a2 >= 0 )
  {
    if ( a2 > 0 )
    {
      v3 = word_C00EBD68[a2];
      if ( v3 > a1 )
        return v3;
    }
  }
  else
  {
    a1 += a2 << 7;
  }
  return a1;
}
int16_t sub_C01935E0(int16_t a1, int16_t a2)
{
  if ( a2 >= 0 )
  {
    if ( a2 > 0 )
      a1 += 112 * a2;
  }
  else
  {
    a1 += a2 << 6;
  }
  return a1;
}
int16_t sub_C0193640(int16_t a1, int16_t a2)
{
  int16_t v3; 

  if ( a2 >= 0 )
  {
    if ( a2 > 0 )
    {
      v3 = word_C00EBDE8[a2];
      if ( v3 > a1 )
        return v3;
    }
  }
  else
  {
    a1 += a2 << 7;
  }
  return a1;
}
int16_t sub_C01936B0(int16_t a1)
{
  int16_t v2; 

  if ( ((*off_C00E4230)[9105] & 0x2000) == 0 )
    return a1;
  if ( (char)(((BYTE2((*off_C00E4230)[5741]) & 1) << 7) + (HIBYTE((*off_C00E4230)[5741]) & 0x7F)) <= 0 )
    return a1;
  v2 = a1 - 32;
  if ( v2 <= 0 )
    return 1;
  return v2;
}
int16_t sub_C0193760(int16_t a1)
{
  int16_t result; 
  int16_t v2; 

  if ( (*((uint8_t *)&(*off_C00E4230)[4946] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F) != 0x40 )
  {
    v2 = (BYTE1((*off_C00E4230)[5728])
        * word_C00EBEE8[(char)((*((uint8_t *)&(*off_C00E4230)[4946] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F) - 64)]) >> 5;
    if ( v2 <= 0 )
    {
      a1 += v2 >> 1;
    }
    else if ( v2 > a1 )
    {
      a1 = (BYTE1((*off_C00E4230)[5728])
          * word_C00EBEE8[(char)((*((uint8_t *)&(*off_C00E4230)[4946] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F)
                               - 64)]) >> 5;
    }
  }
  if ( a1 > 127 )
    return 127;
  result = a1;
  if ( a1 <= 0 )
    return 0;
  return result;
}
int16_t sub_C0193840(int16_t a1)
{
  char v1; 

  v1 = (*((uint8_t *)&(*off_C00E4230)[4946] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) & 0x7F) - 64;
  if ( v1 <= 0 )
  {
    if ( v1 < 0 && (int16_t)(4 * (uint8_t)byte_C00EBFA8[v1]) < a1 )
      return 4 * (uint8_t)byte_C00EBFA8[v1];
  }
  else if ( (int16_t)(4 * (uint8_t)byte_C00EBFA8[v1]) > a1 )
  {
    return 4 * (uint8_t)byte_C00EBFA8[v1];
  }
  return a1;
}
char sub_C0193910()
{
  int16_t v0; 
  int16_t v1; 
  int16_t v2; 
  int16_t v3; 
  int v4; 
  int16_t v5; 
  int16_t v6; 
  char v8; 
  char v9; 
  int16_t v10; 
  int16_t v11; 
  int16_t v12; 
  int16_t v13; 
  int16_t v14; 
  int16_t v15; 
  int16_t v16; 
  int16_t v17; 
  int16_t v18; 
  int16_t v19; 
  int16_t v20; 
  int16_t v21; 

  v8 = (*((uint8_t *)&(*off_C00E4230)[4947] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F) - 64;
  if ( SBYTE2((*off_C00E4230)[9674]) != v8 )
  {
    v10 = sub_C0193570(HIWORD((*off_C00E4230)[9638]), v8);
    if ( v10 <= 14336 )
    {
      v0 = v10;
      if ( v10 <= 0 )
        v0 = 0;
      v11 = v0;
    }
    else
    {
      v11 = 14336;
    }
    if ( v11 != 0 )
      LOWORD((*off_C00E4230)[9627]) = word_C00E93B0[v11 & 0x3FF] >> (v11 >> 10);
    else
      LOWORD((*off_C00E4230)[9627]) = 0x7FFF;
    v12 = sub_C0193570((*off_C00E4230)[9639], v8);
    if ( v12 <= 14336 )
    {
      v1 = v12;
      if ( v12 <= 0 )
        v1 = 0;
      v13 = v1;
    }
    else
    {
      v13 = 14336;
    }
    if ( v13 != 0 )
      HIWORD((*off_C00E4230)[9627]) = word_C00E93B0[v13 & 0x3FF] >> (v13 >> 10);
    else
      HIWORD((*off_C00E4230)[9627]) = 0x7FFF;
    v14 = sub_C0193570(HIWORD((*off_C00E4230)[9664]), v8);
    if ( v14 <= 14336 )
    {
      v2 = v14;
      if ( v14 <= 0 )
        v2 = 0;
      v15 = v2;
    }
    else
    {
      v15 = 14336;
    }
    if ( v15 != 0 )
      HIWORD((*off_C00E4230)[9652]) = word_C00E93B0[v15 & 0x3FF] >> (v15 >> 10);
    else
      HIWORD((*off_C00E4230)[9652]) = 0x7FFF;
    v16 = sub_C0193570((*off_C00E4230)[9665], v8);
    if ( v16 <= 14336 )
    {
      v3 = v16;
      if ( v16 <= 0 )
        v3 = 0;
      v17 = v3;
    }
    else
    {
      v17 = 14336;
    }
    if ( v17 != 0 )
      LOWORD((*off_C00E4230)[9653]) = word_C00E93B0[v17 & 0x3FF] >> (v17 >> 10);
    else
      LOWORD((*off_C00E4230)[9653]) = 0x7FFF;
    BYTE2((*off_C00E4230)[9674]) = v8;
  }
  v9 = (*((uint8_t *)&(*off_C00E4230)[4948] + 110 * BYTE1((*off_C00E4230)[5880])) & 0x7F) - 64;
  v4 = SHIBYTE((*off_C00E4230)[9674]);
  if ( v4 != v9 )
  {
    v18 = sub_C0193640(HIWORD((*off_C00E4230)[9639]), v9);
    if ( v18 <= 14336 )
    {
      v5 = v18;
      if ( v18 <= 0 )
        v5 = 0;
      v19 = v5;
    }
    else
    {
      v19 = 14336;
    }
    if ( v19 != 0 )
      HIWORD((*off_C00E4230)[9628]) = word_C00E93B0[v19 & 0x3FF] >> (v19 >> 10);
    else
      HIWORD((*off_C00E4230)[9628]) = 0x7FFF;
    v20 = sub_C0193640(HIWORD((*off_C00E4230)[9665]), v9);
    if ( v20 <= 14336 )
    {
      v6 = v20;
      if ( v20 <= 0 )
        v6 = 0;
      v21 = v6;
    }
    else
    {
      v21 = 14336;
    }
    if ( v21 != 0 )
      LOWORD((*off_C00E4230)[9654]) = word_C00E93B0[v21 & 0x3FF] >> (v21 >> 10);
    else
      LOWORD((*off_C00E4230)[9654]) = 0x7FFF;
    HIBYTE((*off_C00E4230)[9674]) = v9;
    LOBYTE(v4) = v9;
  }
  return v4;
}
int16_t sub_C0193D40(int16_t a1)
{
  if ( a1 == 0 )
    return 0;
  if ( a1 <= 0 )
    return a1 << 8;
  return (a1 + 1) << 8;
}
int sub_C0193D90()
{
  int16_t v0; 
  int16_t v2; 

  if ( ((*off_C00E4230)[9105] & 0x800) != 0 )
  {
    sub_C019A590(BYTE1((*off_C00E4230)[9224]), 0x2000, 0x400000);
    return sub_C019A590(BYTE2((*off_C00E4230)[9224]), 0, 0x400000);
  }
  else
  {
    v0 = ((8 - (char)((HIBYTE((*off_C00E4230)[5693]) & 0x3F) - (HIBYTE((*off_C00E4230)[5693]) & 0x40))) << 8) - 1;
    if ( v0 <= 0 )
      v0 = 0;
    if ( v0 != 0 )
      v2 = word_C00E93B0[v0 & 0x3FF] >> (v0 >> 10);
    else
      v2 = 0x7FFF;
    sub_C019A590(BYTE1((*off_C00E4230)[9224]), 0, 0x400000);
    return sub_C019A590(BYTE2((*off_C00E4230)[9224]), v2, 0x400000);
  }
}
int sub_C0193EC0()
{
  int16_t v1; 

  v1 = word_C00E9CB0[LOBYTE((*off_C00E4230)[5689])] >> 4;
  return sub_C019A590(LOBYTE((*off_C00E4230)[9224]), v1, 0x400000);
}
int sub_C0193F10()
{
  int16_t v0; 
  int16_t v2; 
  int16_t v3; 
  int16_t v4; 
  int16_t v5; 

  v2 = SLOBYTE((*off_C00E4230)[9619]) + *((uint8_t *)&(*off_C00E4230)[7994] + LOBYTE((*off_C00E4230)[9104]));
  if ( v2 <= 127 )
  {
    v0 = SLOBYTE((*off_C00E4230)[9619]) + *((uint8_t *)&(*off_C00E4230)[7994] + LOBYTE((*off_C00E4230)[9104]));
    if ( v2 <= 0 )
      v0 = 0;
    v3 = v0;
  }
  else
  {
    v3 = 127;
  }
  v4 = (127 - v3) << 6;
  if ( v4 != 0 )
    v5 = word_C00E93B0[v4 & 0x3FF] >> (v4 >> 10);
  else
    v5 = 0x7FFF;
  return sub_C019A590(BYTE1((*off_C00E4230)[9225]), v5, 0x400000);
}
int sub_C0193FE0()
{
  int16_t v0; 
  int16_t v2; 
  int16_t v3; 
  int16_t v4; 
  int16_t v5; 

  v2 = *((uint8_t *)&(*off_C00E4230)[7962] + LOBYTE((*off_C00E4230)[9104])) - SBYTE1((*off_C00E4230)[9619]);
  if ( v2 <= 127 )
  {
    v0 = *((uint8_t *)&(*off_C00E4230)[7962] + LOBYTE((*off_C00E4230)[9104])) - SBYTE1((*off_C00E4230)[9619]);
    if ( v2 <= 0 )
      v0 = 0;
    v3 = v0;
  }
  else
  {
    v3 = 127;
  }
  v4 = 68 * (127 - v3) + 384;
  if ( v4 != 0 )
    v5 = word_C00E93B0[v4 & 0x3FF] >> (v4 >> 10);
  else
    v5 = 0x7FFF;
  return sub_C019A590(LOBYTE((*off_C00E4230)[9225]), v5, 0x400000);
}
int sub_C01940C0()
{
  int v0; 
  int v1; 
  int result; 
  int v3; 
  char v4; 
  char v5; 

  v4 = (*((uint8_t *)&(*off_C00E4230)[4967] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) & 0x7F) - 64;
  v0 = SLOBYTE((*off_C00E4230)[9619]);
  if ( v0 != v4 )
  {
    LOBYTE(v0) = (*((uint8_t *)&(*off_C00E4230)[4967] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) & 0x7F) - 64;
    LOBYTE((*off_C00E4230)[9619]) = v4;
    v1 = sub_C0194440(v0);
    sub_C0194520(v1);
    sub_C0193F10();
  }
  v5 = (*((uint8_t *)&(*off_C00E4230)[4967] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F) - 64;
  result = SBYTE1((*off_C00E4230)[9619]);
  if ( result != v5 )
  {
    LOBYTE(result) = (*((uint8_t *)&(*off_C00E4230)[4967] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F) - 64;
    BYTE1((*off_C00E4230)[9619]) = v5;
    v3 = sub_C01942D0(result);
    sub_C01941A0(v3);
    return sub_C0193FE0();
  }
  return result;
}
int sub_C01941A0()
{
  int v0; 
  int v1; 

  HIWORD((*off_C00E4230)[9619]) = LOBYTE((*off_C00E4230)[5694]);
  LOWORD((*off_C00E4230)[9620]) = BYTE1((*off_C00E4230)[5694]);
  HIWORD((*off_C00E4230)[9620]) = (SBYTE1((*off_C00E4230)[9619]) >> 1)
                                + (char)((BYTE2((*off_C00E4230)[5694]) & 0x3F) - (BYTE2((*off_C00E4230)[5694]) & 0x40))
                                + 64;
  if ( SHIWORD((*off_C00E4230)[9620]) <= 127 )
  {
    v0 = SHIWORD((*off_C00E4230)[9620]);
    if ( v0 <= 0 )
      LOWORD(v0) = 0;
    HIWORD((*off_C00E4230)[9620]) = v0;
  }
  else
  {
    HIWORD((*off_C00E4230)[9620]) = 127;
  }
  LOWORD((*off_C00E4230)[9626]) = HIWORD((*off_C00E4230)[9620]);
  v1 = sub_C0194A60();
  return sub_C0194600(v1);
}
int sub_C01942A0()
{
  return 0;
}
int sub_C01942D0()
{
  int v0; 
  int v1; 

  HIWORD((*off_C00E4230)[9619]) = HIBYTE((*off_C00E4230)[5694]);
  LOWORD((*off_C00E4230)[9620]) = LOBYTE((*off_C00E4230)[5695]);
  HIWORD((*off_C00E4230)[9620]) = (SBYTE1((*off_C00E4230)[9619]) >> 2)
                                + (char)((BYTE1((*off_C00E4230)[5695]) & 0x3F) - (BYTE1((*off_C00E4230)[5695]) & 0x40))
                                + 64;
  if ( SHIWORD((*off_C00E4230)[9620]) <= 127 )
  {
    v0 = SHIWORD((*off_C00E4230)[9620]);
    if ( v0 <= 0 )
      LOWORD(v0) = 0;
    HIWORD((*off_C00E4230)[9620]) = v0;
  }
  else
  {
    HIWORD((*off_C00E4230)[9620]) = 127;
  }
  v1 = sub_C0194A60();
  return sub_C01946E0(v1);
}
int sub_C01943B0()
{
  int v0; 

  HIWORD((*off_C00E4230)[9619]) = BYTE2((*off_C00E4230)[5695]);
  LOWORD((*off_C00E4230)[9620]) = HIBYTE((*off_C00E4230)[5695]);
  HIWORD((*off_C00E4230)[9620]) = (char)(((*off_C00E4230)[5696] & 0x3F) - ((*off_C00E4230)[5696] & 0x40)) + 64;
  v0 = sub_C0194A60();
  return sub_C01947C0(v0);
}
int sub_C0194440()
{
  int v0; 
  int v1; 

  HIWORD((*off_C00E4230)[9619]) = BYTE1((*off_C00E4230)[5696]);
  LOWORD((*off_C00E4230)[9620]) = BYTE2((*off_C00E4230)[5696]);
  HIWORD((*off_C00E4230)[9620]) = (SLOBYTE((*off_C00E4230)[9619]) >> 2)
                                + (char)((HIBYTE((*off_C00E4230)[5696]) & 0x3F) - (HIBYTE((*off_C00E4230)[5696]) & 0x40))
                                + 64;
  if ( SHIWORD((*off_C00E4230)[9620]) <= 127 )
  {
    v0 = SHIWORD((*off_C00E4230)[9620]);
    if ( v0 <= 0 )
      LOWORD(v0) = 0;
    HIWORD((*off_C00E4230)[9620]) = v0;
  }
  else
  {
    HIWORD((*off_C00E4230)[9620]) = 127;
  }
  v1 = sub_C0194A60();
  return sub_C01948A0(v1);
}
int sub_C0194520()
{
  int v0; 
  int v1; 

  HIWORD((*off_C00E4230)[9619]) = LOBYTE((*off_C00E4230)[5697]);
  LOWORD((*off_C00E4230)[9620]) = BYTE1((*off_C00E4230)[5697]);
  HIWORD((*off_C00E4230)[9620]) = (SLOBYTE((*off_C00E4230)[9619]) >> 1)
                                + (char)((BYTE2((*off_C00E4230)[5697]) & 0x3F) - (BYTE2((*off_C00E4230)[5697]) & 0x40))
                                + 64;
  if ( SHIWORD((*off_C00E4230)[9620]) <= 127 )
  {
    v0 = SHIWORD((*off_C00E4230)[9620]);
    if ( v0 <= 0 )
      LOWORD(v0) = 0;
    HIWORD((*off_C00E4230)[9620]) = v0;
  }
  else
  {
    HIWORD((*off_C00E4230)[9620]) = 127;
  }
  v1 = sub_C0194A60();
  return sub_C0194980(v1);
}
int sub_C0194600()
{
  sub_C019A680(HIBYTE((*off_C00E4230)[9225]), (*off_C00E4230)[9621], 0x400000);
  sub_C019A680(BYTE1((*off_C00E4230)[9226]), -(*off_C00E4230)[9622], 0x400000);
  sub_C019A680(HIBYTE((*off_C00E4230)[9226]), (*off_C00E4230)[9623], 0x400000);
  sub_C019A680(BYTE1((*off_C00E4230)[9227]), (*off_C00E4230)[9624], 0x400000);
  return sub_C019A680(HIBYTE((*off_C00E4230)[9227]), -(*off_C00E4230)[9625] >> 3, 0x400000);
}
int sub_C01946E0()
{
  sub_C019A680(BYTE1((*off_C00E4230)[9228]), (*off_C00E4230)[9621], 0x400000);
  sub_C019A680(HIBYTE((*off_C00E4230)[9228]), -(*off_C00E4230)[9622], 0x400000);
  sub_C019A680(BYTE1((*off_C00E4230)[9229]), (*off_C00E4230)[9623], 0x400000);
  sub_C019A680(HIBYTE((*off_C00E4230)[9229]), (*off_C00E4230)[9624], 0x400000);
  return sub_C019A680(BYTE1((*off_C00E4230)[9230]), -(*off_C00E4230)[9625] >> 3, 0x400000);
}
int sub_C01947C0()
{
  sub_C019A680(BYTE2((*off_C00E4230)[9230]), (*off_C00E4230)[9621], 0x400000);
  sub_C019A680(HIBYTE((*off_C00E4230)[9230]), -(*off_C00E4230)[9622], 0x400000);
  sub_C019A680(LOBYTE((*off_C00E4230)[9231]), (*off_C00E4230)[9623], 0x400000);
  sub_C019A680(BYTE1((*off_C00E4230)[9231]), (*off_C00E4230)[9624], 0x400000);
  return sub_C019A680(BYTE2((*off_C00E4230)[9231]), -(*off_C00E4230)[9625] >> 3, 0x400000);
}
int sub_C01948A0()
{
  sub_C019A680(HIBYTE((*off_C00E4230)[9231]), (*off_C00E4230)[9621], 0x400000);
  sub_C019A680(LOBYTE((*off_C00E4230)[9232]), -(*off_C00E4230)[9622], 0x400000);
  sub_C019A680(BYTE1((*off_C00E4230)[9232]), (*off_C00E4230)[9623], 0x400000);
  sub_C019A680(BYTE2((*off_C00E4230)[9232]), (*off_C00E4230)[9624], 0x400000);
  return sub_C019A680(HIBYTE((*off_C00E4230)[9232]), -(*off_C00E4230)[9625] >> 3, 0x400000);
}
int sub_C0194980()
{
  sub_C019A680(LOBYTE((*off_C00E4230)[9233]), (*off_C00E4230)[9621], 0x400000);
  sub_C019A680(BYTE1((*off_C00E4230)[9233]), -(*off_C00E4230)[9622], 0x400000);
  sub_C019A680(BYTE2((*off_C00E4230)[9233]), (*off_C00E4230)[9623], 0x400000);
  sub_C019A680(HIBYTE((*off_C00E4230)[9233]), (*off_C00E4230)[9624], 0x400000);
  return sub_C019A680(LOBYTE((*off_C00E4230)[9234]), -(*off_C00E4230)[9625] >> 3, 0x400000);
}
unsigned int sub_C0194A60()
{
  unsigned int v0; 
  unsigned int result; 
  uint16_t v2; 
  unsigned int v3; 
  int v4; 
  int v5; 
  unsigned int v6; 
  unsigned int v7; 
  unsigned int v8; 
  unsigned int v9; 
  unsigned int v10; 
  int16_t v11; 
  int16_t v12; 
  int v13; 
  unsigned int v14; 
  unsigned int v15; 
  unsigned int v16; 
  uint16_t v17; 
  int16_t v18; 
  int16_t v19; 
  int16_t v20; 
  int16_t v21; 
  unsigned int v22; 

  if ( 43 * SLOWORD((*off_C00E4230)[9620]) != 0 )
    v2 = word_C00E93B0[(43 * LOWORD((*off_C00E4230)[9620])) & 0x3FF] >> ((43 * SLOWORD((*off_C00E4230)[9620])) >> 10);
  else
    v2 = 0x7FFF;
  if ( (unsigned int)dword_C0095F00 <= 0x5DC0 )
    v22 = dword_C00EEAE8[SHIWORD((*off_C00E4230)[9619])];
  else
    v22 = dword_C00EBFE8[SHIWORD((*off_C00E4230)[9619])];
  v17 = word_C00EC1E8[SHIWORD((*off_C00E4230)[9620])];
  v6 = (((uint16_t)v22 * (unsigned int)v2) >> 15) + v2 * ((v22 >> 15) & 0x1FFFE);
  v3 = (((uint16_t)v22 * (unsigned int)HIWORD(v22)) >> 15)
     + HIWORD(v22) * ((v22 >> 15) & 0x1FFFE)
     + (((((uint16_t)v22 * (unsigned int)(uint16_t)v22) >> 15)
       + (uint16_t)v22 * ((v22 >> 15) & 0x1FFFE)) >> 16);
  if ( SHIWORD((*off_C00E4230)[9620]) < 64 )
  {
    v21 = ((v3 >> 4) + 2 * ((((uint16_t)v6 * (unsigned int)v17) >> 15) + v17 * ((v6 >> 15) & 0x1FFFE))) >> 23;
    v5 = dword_C00ED6E8[v21];
    v15 = 16
        * ((v3 >> 4)
         + 2 * ((((uint16_t)v6 * (unsigned int)v17) >> 15) + v17 * ((v6 >> 15) & 0x1FFFE))
         - (v21 << 23));
    v10 = v15;
    v19 = 1;
    v12 = -1;
    while ( v19 < 8 )
    {
      v5 += v12
          * (HIWORD(v10) * (((unsigned int)dword_C00ED6E8[256 * v19 + v21] >> 15) & 0x1FFFE)
           + ((HIWORD(v10) * (unsigned int)(uint16_t)dword_C00ED6E8[256 * v19 + v21]) >> 15)
           + (((((uint16_t)v10 * (unsigned int)(uint16_t)dword_C00ED6E8[256 * v19 + v21]) >> 15)
             + (uint16_t)v10 * (((unsigned int)dword_C00ED6E8[256 * v19 + v21] >> 15) & 0x1FFFE)) >> 16));
      ++v19;
      v12 = -v12;
      v10 = (((uint16_t)v10 * (unsigned int)HIWORD(v15)) >> 15)
          + ((v10 >> 15) & 0x1FFFE) * HIWORD(v15)
          + (((((uint16_t)v15 * (unsigned int)(uint16_t)v10) >> 15)
            + (uint16_t)v15 * ((v10 >> 15) & 0x1FFFE)) >> 16);
    }
    (*off_C00E4230)[9621] = ((((v6 >> 3) + (v3 >> 4) + 0x8000000) >> 15) & 0xFFFE) * HIWORD(v5)
                          + (((uint16_t)((v6 >> 3) + (v3 >> 4)) * (unsigned int)HIWORD(v5)) >> 15)
                          + (((((uint16_t)v5 * (unsigned int)(uint16_t)((v6 >> 3) + (v3 >> 4))) >> 15)
                            + (uint16_t)v5 * ((((v6 >> 3) + (v3 >> 4) + 0x8000000) >> 15) & 0xFFFE)) >> 16);
    (*off_C00E4230)[9623] = ((((v3 >> 4) + 0x8000000 - (v6 >> 3)) >> 15) & 0x1FFFE) * HIWORD(v5)
                          + (((uint16_t)((v3 >> 4) - (v6 >> 3)) * (unsigned int)HIWORD(v5)) >> 15)
                          + (((((uint16_t)v5 * (unsigned int)(uint16_t)((v3 >> 4) - (v6 >> 3))) >> 15)
                            + (uint16_t)v5 * ((((v3 >> 4) + 0x8000000 - (v6 >> 3)) >> 15) & 0x1FFFE)) >> 16);
    (*off_C00E4230)[9622] = ((((0x80000000 - v3) >> 15) & 0x1FFFE) * HIWORD(v5)
                           + (((uint16_t)-(int16_t)v3 * (unsigned int)HIWORD(v5)) >> 15)
                           + (((((uint16_t)v5 * (unsigned int)(uint16_t)-(int16_t)v3) >> 15)
                             + (uint16_t)v5 * (((0x80000000 - v3) >> 15) & 0x1FFFE)) >> 16)) >> 3;
    (*off_C00E4230)[9624] = (*off_C00E4230)[9622];
    v7 = (v3 >> 4) + 0x8000000;
    v16 = 2 * ((((uint16_t)v6 * (unsigned int)v17) >> 15) + v17 * ((v6 >> 15) & 0x1FFFE));
    if ( v7 < v16 )
      result = -8
             * ((((v16 - v7) >> 15) & 0x1FFFE) * HIWORD(v5)
              + (((uint16_t)(v16 - v7) * (unsigned int)HIWORD(v5)) >> 15)
              + (((((uint16_t)v5 * (unsigned int)(uint16_t)(v16 - v7)) >> 15)
                + (uint16_t)v5 * (((v16 - v7) >> 15) & 0x1FFFE)) >> 16));
    else
      result = 8
             * ((((v7 - v16) >> 15) & 0x1FFFE) * HIWORD(v5)
              + (((uint16_t)(v7 - v16) * (unsigned int)HIWORD(v5)) >> 15)
              + (((((uint16_t)v5 * (unsigned int)(uint16_t)(v7 - v16)) >> 15)
                + (uint16_t)v5 * (((v7 - v16) >> 15) & 0x1FFFE)) >> 16));
    (*off_C00E4230)[9625] = result;
  }
  else
  {
    v20 = ((v6 >> 1) + (v3 >> 2)) >> 23;
    v4 = dword_C00EC2E8[v20];
    v13 = 4 * ((v6 >> 1) + (v3 >> 2) - (v20 << 23));
    v8 = v13;
    v18 = 1;
    v11 = -1;
    while ( v18 < 5 )
    {
      v4 += v11
          * (((HIWORD(v8) * (unsigned int)(uint16_t)dword_C00EC2E8[256 * v18 + v20]) >> 15)
           + HIWORD(v8) * (((unsigned int)dword_C00EC2E8[256 * v18 + v20] >> 15) & 0x1FFFE)
           + (((((uint16_t)v8 * (unsigned int)(uint16_t)dword_C00EC2E8[256 * v18 + v20]) >> 15)
             + (uint16_t)v8 * (((unsigned int)dword_C00EC2E8[256 * v18 + v20] >> 15) & 0x1FFFE)) >> 16));
      ++v18;
      v11 = -v11;
      v8 = (((uint16_t)v8 * (unsigned int)HIWORD(v13)) >> 15)
         + ((v8 >> 15) & 0x1FFFE) * HIWORD(v13)
         + (((((uint16_t)v13 * (unsigned int)(uint16_t)v8) >> 15)
           + (uint16_t)v13 * ((v8 >> 15) & 0x1FFFE)) >> 16);
    }
    v9 = 2 * ((((uint16_t)v6 * (unsigned int)v17) >> 15) + v17 * ((v6 >> 15) & 0x1FFFE));
    (*off_C00E4230)[9621] = (((v9 + (v3 >> 4) + 0x8000000) >> 15) & 0x1FFFE) * HIWORD(v4)
                          + (((uint16_t)(v9 + (v3 >> 4)) * (unsigned int)HIWORD(v4)) >> 15)
                          + (((((uint16_t)v4 * (unsigned int)(uint16_t)(v9 + (v3 >> 4))) >> 15)
                            + (uint16_t)v4 * (((v9 + (v3 >> 4) + 0x8000000) >> 15) & 0x1FFFE)) >> 16);
    v14 = (v3 >> 4) + 0x8000000;
    if ( v9 > v14 )
      v0 = -((((uint16_t)(v9 - v14) * (unsigned int)HIWORD(v4)) >> 15)
           + (((v9 - v14) >> 15) & 0x1FFFE) * HIWORD(v4)
           + (((((uint16_t)v4 * (unsigned int)(uint16_t)(v9 - v14)) >> 15)
             + (uint16_t)v4 * (((v9 - v14) >> 15) & 0x1FFFE)) >> 16));
    else
      v0 = (((uint16_t)(v14 - v9) * (unsigned int)HIWORD(v4)) >> 15)
         + (((v14 - v9) >> 15) & 0x1FFFE) * HIWORD(v4)
         + (((((uint16_t)v4 * (unsigned int)(uint16_t)(v14 - v9)) >> 15)
           + (uint16_t)v4 * (((v14 - v9) >> 15) & 0x1FFFE)) >> 16);
    (*off_C00E4230)[9623] = v0;
    (*off_C00E4230)[9622] = ((((0x80000000 - v3) >> 15) & 0x1FFFE) * HIWORD(v4)
                           + (((uint16_t)-(int16_t)v3 * (unsigned int)HIWORD(v4)) >> 15)
                           + (((((uint16_t)v4 * (unsigned int)(uint16_t)-(int16_t)v3) >> 15)
                             + (uint16_t)v4 * (((0x80000000 - v3) >> 15) & 0x1FFFE)) >> 16)) >> 3;
    (*off_C00E4230)[9624] = (*off_C00E4230)[9622];
    result = ((((v3 >> 1) - v6 + 0x40000000) >> 15) & 0x1FFFE) * HIWORD(v4)
           + (((uint16_t)((v3 >> 1) - v6) * (unsigned int)HIWORD(v4)) >> 15)
           + (((((uint16_t)v4 * (unsigned int)(uint16_t)((v3 >> 1) - v6)) >> 15)
             + (uint16_t)v4 * ((((v3 >> 1) - v6 + 0x40000000) >> 15) & 0x1FFFE)) >> 16);
    (*off_C00E4230)[9625] = result;
  }
  return result;
}
int sub_C0195610(int a1)
{
  if ( a1 != 0 )
    dword_C00F20B8 = a1;
  return dword_C00F20B8;
}
int sub_C0195640(int a1, int a2, int a3, int a4)
{
  unsigned int v4; 
  int result; 
  unsigned int i; 
  unsigned int j; 

  if ( a3 != 0 )
  {
    v4 = pvl_readeflags();
    dword_C00F20C4 = v4;
    pvl_disable();
    dword_C00F20C8 = sub_C0195610(0);
    for ( i = 0; i < dword_C00F20B4; ++i )
      *(uint32_t *)(dword_C00F20C8 + 4 * i) = sub_C0195750((*off_C00F20CC)[i], i);
  }
  result = sub_C0195720(a1, a2, dword_C00F20C8);
  if ( a4 != 0 )
  {
    for ( j = 0; j < dword_C00F20B4; ++j )
      *(uint32_t *)(dword_C00F20C8 + 4 * j) = (*off_C00F20CC)[j];
    result = dword_C00F20C4;
    pvl_writeeflags(dword_C00F20C4);
  }
  return result;
}
int sub_C0195720(int a1, int a2, int a3)
{
  return (((int (*)())pvl_fn_ptr(dword_C00F20B8)))(a2, a1, a3);
}
int sub_C0195750(int a1, int a2)
{
  if ( a1 == 0 )
    return dword_C01A6B88[a2];
  dword_C00F20C0 = dword_C00F2088[a2];
  if ( dword_C00F20C0 != 0 )
    return dword_C00F20C0 + a1;
  else
    return a1 * dword_C01A6B2C[a2];
}
int sub_C01958A0()
{
  LOBYTE((*off_C00E4230)[9618]) = 64;
  return 0;
}
int sub_C0195B00(int a1)
{
  int v;
  sub_C019A160(a1);
  sub_C0195B90();
  sub_C0193910();
  sub_C0199B10();
  sub_C0199CA0();
  sub_C019A000();
  sub_C0199660();
  sub_C01957C0();
  sub_C01964F0();
  sub_C0196B20();
  sub_C01955A0(0);
  sub_C01969B0();
  sub_C0199910();
  v = sub_C0198F00();
  *(uint16_t *)((uint8_t *)(uintptr_t)(*off_C00E4230) + 0x960au) = (uint16_t)v;
  sub_C01991D0();
  sub_C0197A90();
  sub_C0197FA0();
  sub_C0197BB0();
  sub_C0197E70();
  sub_C0198DB0();
  sub_C0199330();
  sub_C01940C0();
  sub_C019A160(0);
  return 0;
}
int *sub_C0195B90()
{
  int *result; 

  LOWORD((*off_C00E4230)[9604]) = BYTE2((*off_C00E4230)[5888]);
  HIWORD((*off_C00E4230)[9604]) = BYTE1((*off_C00E4230)[5912]);
  LOWORD((*off_C00E4230)[9605]) = *((uint8_t *)&(*off_C00E4230)[5888]
                                  + *((uint8_t *)&(*off_C00E4230)[4961] + 110 * BYTE1((*off_C00E4230)[5880]) + 2)
                                  + 1);
  result = (int *)off_C00E4230;
  HIWORD((*off_C00E4230)[9605]) = ((*off_C00E4230)[5913] & 0x7F)
                                + ((HIBYTE((*off_C00E4230)[5912]) & 0x7F) << 7)
                                - 0x2000;
  return result;
}
char sub_C0195C50(int16_t a1, int16_t a2)
{
  char v2; 
  int16_t v4; 
  int16_t v5; 
  int16_t v6; 
  int16_t v7; 
  int16_t v8; 
  int16_t v9; 
  int16_t v10; 
  int16_t v11; 
  int16_t v12; 
  int16_t v13; 

  if ( *((uint8_t *)&(*off_C00E4230)[5500] + a1 + 3) != 0 && *((uint8_t *)&(*off_C00E4230)[5500] + a1 + 3) != 32 )
  {
    switch ( a2 )
    {
      case 1:
        v6 = (char)((*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 1) & 0x7F)
                  + ((*((uint8_t *)&(*off_C00E4230)[5501] + a1) & 1) << 7));
        v4 = (char)((*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 2) & 0x3F)
                  - (*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 2) & 0x40));
        if ( (char)((*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 1) & 0x7F)
                  + ((*((uint8_t *)&(*off_C00E4230)[5501] + a1) & 1) << 7)) >= 0 )
        {
          v10 = *((uint8_t *)&(*off_C00E4230)[5888] + *((uint8_t *)&(*off_C00E4230)[5500] + a1 + 3) + 1);
        }
        else
        {
          v10 = 127
              - *((uint8_t *)&(*off_C00E4230)[5888] + *((uint8_t *)&(*off_C00E4230)[5500] + a1 + 3) + 1);
          v6 = -v6;
        }
        if ( (char)((*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 2) & 0x3F)
                  - (*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 2) & 0x40)) < 0 )
          v9 = 127
             - (((int16_t)((v4 + 16) * (127 - v10)) - (int16_t)(v4 * (uint8_t)byte_C00EECE8[127 - v10])) >> 4);
        else
          v9 = ((int16_t)(v10 * (16 - v4)) + (int16_t)(v4 * (uint8_t)byte_C00EECE8[v10])) >> 4;
        LOBYTE(v9) = 127 - ((int16_t)((v6 + 1) * (127 - v9)) >> 7);
        break;
      case 2:
        if ( *((uint8_t *)&(*off_C00E4230)[5502] + a1) == 1 )
        {
          v11 = ((int)*((uint8_t *)&(*off_C00E4230)[5888]
                      + *((uint8_t *)&(*off_C00E4230)[5500] + a1 + 3)
                      + 1) >> 1)
              + 64;
          v7 = (char)((*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 1) & 0x7F)
                    - ((*((uint8_t *)&(*off_C00E4230)[5501] + a1) & 1) << 7));
        }
        else
        {
          v11 = *((uint8_t *)&(*off_C00E4230)[5888] + *((uint8_t *)&(*off_C00E4230)[5500] + a1 + 3) + 1);
          if ( *((uint8_t *)&(*off_C00E4230)[5888] + *((uint8_t *)&(*off_C00E4230)[5500] + a1 + 3) + 1) <= 0x40u )
            v7 = -(char)(((*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 2) & 1) << 7)
                       + (*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 3) & 0x7F));
          else
            v7 = (char)((*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 1) & 0x7F)
                      - ((*((uint8_t *)&(*off_C00E4230)[5501] + a1) & 1) << 7));
        }
        v9 = ((int16_t)((v11 - 64) * ((v7 + 1) >> 1)) >> 6) + 64;
        break;
      case 3:
      case 4:
        v8 = (char)((*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 1) & 0x7F)
                  + ((*((uint8_t *)&(*off_C00E4230)[5501] + a1) & 1) << 7));
        v5 = (char)((*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 2) & 0x3F)
                  - (*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 2) & 0x40));
        if ( (char)((*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 1) & 0x7F)
                  + ((*((uint8_t *)&(*off_C00E4230)[5501] + a1) & 1) << 7)) >= 0 )
        {
          v12 = *((uint8_t *)&(*off_C00E4230)[5888] + *((uint8_t *)&(*off_C00E4230)[5500] + a1 + 3) + 1);
          if ( a1 == 15 && *((uint8_t *)&(*off_C00E4230)[5500] + a1 + 3) == 97 && ((*off_C00E4230)[9105] & 0x2000) != 0 )
          {
            v12 -= 32;
            if ( v12 <= 0 )
              v12 = 1;
          }
        }
        else
        {
          v12 = 127
              - *((uint8_t *)&(*off_C00E4230)[5888] + *((uint8_t *)&(*off_C00E4230)[5500] + a1 + 3) + 1);
          v8 = -v8;
        }
        if ( (char)((*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 2) & 0x3F)
                  - (*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 2) & 0x40)) < 0 )
          v13 = 127
              - (((int16_t)((v5 + 16) * (127 - v12)) - (int16_t)(v5 * (uint8_t)byte_C00EECE8[127 - v12])) >> 4);
        else
          v13 = ((int16_t)(v12 * (16 - v5)) + (int16_t)(v5 * (uint8_t)byte_C00EECE8[v12])) >> 4;
        v9 = (int16_t)(v13 * (v8 + 1)) >> 7;
        break;
      default:
        return v9;
    }
  }
  else
  {
    switch ( a2 )
    {
      case 1:
        LOBYTE(v9) = 127;
        break;
      case 2:
        LOBYTE(v9) = 64;
        break;
      case 3:
        LOBYTE(v9) = 0;
        break;
      case 4:
        v2 = (*((uint8_t *)&(*off_C00E4230)[5501] + a1 + 1) & 0x7F) - ((*((uint8_t *)&(*off_C00E4230)[5501] + a1) & 1) << 7);
        if ( v2 < 0 )
          v9 = -v2;
        else
          LOBYTE(v9) = 0;
        break;
      default:
        return v9;
    }
  }
  return v9;
}
int16_t sub_C0196150(int16_t a1, int16_t a2, int16_t a3)
{
  char v3; 
  int16_t v5; 
  int16_t v6; 
  int16_t v7; 
  uint8_t *v8; 
  int16_t v9; 
  int16_t v10; 

  v8 = (char *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]) + a1;
  if ( *v8 == 0 )
    return a3;
  if ( *v8 == 32 )
    return a3;
  v3 = (*((uint8_t *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]) + a1 + 1) & 0x7F) - 64;
  if ( (*((uint8_t *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]) + a1 + 1) & 0x7F) == 0x40 )
    return a3;
  v7 = *((uint8_t *)&(*off_C00E4230)[5888] + (uint8_t)*v8 + 1);
  switch ( a2 )
  {
    case 1:
      if ( v3 < 0 )
      {
        v7 = 128 - ((int16_t)(v7 * (-2 * v3 + (-v3 >> 5))) >> 7);
      }
      else if ( v3 > 0 )
      {
        v7 = 128 - ((int16_t)((127 - v7) * ((v3 & 4) + 2 * v3)) >> 7);
      }
      a3 = (a3 * v7) >> 7;
      break;
    case 2:
      v9 = a3 + ((int16_t)((v7 - 64) * ((v3 + 1) >> 1)) >> 5);
      if ( v9 <= 127 )
      {
        v5 = v9;
        if ( v9 <= 0 )
          v5 = 0;
        a3 = v5;
      }
      else
      {
        a3 = 127;
      }
      break;
    case 3:
    case 4:
      if ( v3 < 0 )
      {
        v7 = (int16_t)-(int16_t)((127 - v7) * 2 * v3) >> 7;
      }
      else if ( v3 > 0 )
      {
        v7 = (int16_t)(v7 * ((v3 & 4) + 2 * v3)) >> 7;
      }
      v10 = a3 + v7;
      if ( v10 <= 127 )
      {
        v6 = v10;
        if ( v10 <= 0 )
          v6 = 0;
        a3 = v6;
      }
      else
      {
        a3 = 127;
      }
      break;
    default:
      return a3;
  }
  return a3;
}
int sub_C01964F0()
{
  int16_t v0; 
  int result; 
  int16_t v2; 
  int16_t v3; 
  int16_t v4; 
  int16_t v5; 
  int16_t v6; 

  if ( ((*off_C00E4230)[9105] & 0x10) != 0 )
    v4 = 0;
  else
    v4 = sub_C0196710();
  sub_C0196AC0(v4);
  v2 = (12 * v4) >> 10;
  v5 = v4
     + HIWORD((*off_C00E4230)[6323])
     + HIWORD((*off_C00E4230)[9600])
     + ((int16_t)((((int16_t)(*((uint8_t *)&(*off_C00E4230)[8154] + LOBYTE((*off_C00E4230)[9104]))
                            * (*((uint8_t *)&(*off_C00E4230)[8154] + LOBYTE((*off_C00E4230)[9104])) + 131)) >> 8)
                 - SLOBYTE((*off_C00E4230)[9602]))
                * *((uint16_t *)&(*off_C00E4230)[8762] + LOBYTE((*off_C00E4230)[9104]))) >> 7);
  if ( v5 <= 2048 )
  {
    v0 = v5;
    if ( v5 <= -2047 )
      v0 = -2047;
    HIWORD((*off_C00E4230)[6328]) = v0;
  }
  else
  {
    HIWORD((*off_C00E4230)[6328]) = 2048;
  }
  result = SLOWORD((*off_C00E4230)[9609]);
  if ( result != SHIWORD((*off_C00E4230)[6328]) )
  {
    v3 = sub_C01969F0(v2);
    if ( SHIWORD((*off_C00E4230)[6328]) == -2047 )
      v6 = 0x7FFF;
    else
      v6 = word_C00E93B0[(HIWORD((*off_C00E4230)[6328]) - 1) & 0x3FF] >> ((SHIWORD((*off_C00E4230)[6328]) + 2047) >> 10);
    return sub_C0186110(BYTE2((*off_C00E4230)[9104]), ((v6 * (v3 + (*off_C00E4230)[9102])) >> 13) - v3);
  }
  return result;
}
int16_t sub_C0196710()
{
  int16_t v0; 
  int16_t v2; 
  int16_t v3; 

  v2 = 0;
  if ( (*((uint8_t *)&(*off_C00E4230)[4948] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) & 0x7F) != 0x40 )
    v2 = (char)((*((uint8_t *)&(*off_C00E4230)[4948] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) & 0x7F) - 64)
       * LOWORD((*off_C00E4230)[9604]);
  if ( (*((uint8_t *)&(*off_C00E4230)[4958] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F) != 0x40 )
    v2 += (char)((*((uint8_t *)&(*off_C00E4230)[4958] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F) - 64)
        * HIWORD((*off_C00E4230)[9604]);
  if ( (*((uint8_t *)&(*off_C00E4230)[4961] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) & 0x7F) != 0x40 )
    v2 += (char)((*((uint8_t *)&(*off_C00E4230)[4961] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) & 0x7F) - 64)
        * LOWORD((*off_C00E4230)[9605]);
  v3 = (2775 * v2) >> 12;
  if ( (*off_C00E4230)[9605] >= 0 )
  {
    if ( (*((uint8_t *)&(*off_C00E4230)[4949] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) & 0x7F) != 0x40 )
      v3 += (unsigned int)(683
                         * (char)((*((uint8_t *)&(*off_C00E4230)[4949] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) & 0x7F)
                                - 64)
                         * SHIWORD((*off_C00E4230)[9605])) >> 16;
  }
  else if ( (*((uint8_t *)&(*off_C00E4230)[4967] + 110 * BYTE1((*off_C00E4230)[5880])) & 0x7F) != 0x40 )
  {
    v3 += (unsigned int)(-683
                       * (char)((*((uint8_t *)&(*off_C00E4230)[4967] + 110 * BYTE1((*off_C00E4230)[5880])) & 0x7F) - 64)
                       * SHIWORD((*off_C00E4230)[9605])) >> 16;
  }
  if ( v3 > 2048 )
    return 2048;
  v0 = v3;
  if ( v3 <= -2048 )
    return -2048;
  return v0;
}
int sub_C01969B0()
{
  int result; 

  result = SLOWORD((*off_C00E4230)[9609]);
  if ( result != SHIWORD((*off_C00E4230)[6328]) )
  {
    sub_C018BA20();
    return sub_C018BCA0();
  }
  return result;
}
int16_t sub_C01969F0(int16_t a1)
{
  int16_t v1; 
  int v2; 
  int16_t v4; 
  int16_t v5; 

  v4 = a1 + LOBYTE((*off_C00E4230)[9104]) - 48;
  if ( v4 <= 48 )
  {
    v1 = a1 + LOBYTE((*off_C00E4230)[9104]) - 48;
    if ( v4 <= 0 )
      v1 = 0;
    v5 = v1;
  }
  else
  {
    v5 = 48;
  }
  if ( LOBYTE((*off_C00E4230)[5573]) != 0 )
    return word_C00EED68[128 * v5 + *((uint8_t *)&(*off_C00E4230)[6778] + LOBYTE((*off_C00E4230)[9104]))] >> 1;
  else
    LOWORD(v2) = word_C00EED68[128 * v5 + *((uint8_t *)&(*off_C00E4230)[6778] + LOBYTE((*off_C00E4230)[9104]))];
  return v2;
}
int16_t sub_C0196AC0(int16_t a1)
{
  if ( (int16_t)abs16(a1 - HIWORD((*off_C00E4230)[9617])) > 5 )
    sub_C01933C0();
  HIWORD((*off_C00E4230)[9617]) = a1;
  return a1;
}
int16_t sub_C0196B20()
{
  int16_t result; 
  int16_t v1; 

  v1 = sub_C0195C50(29, 1);
  result = sub_C0196150(7, 1, v1);
  BYTE1((*off_C00E4230)[9602]) = result;
  return result;
}
int sub_C0196B60()
{
  char v0; 
  int16_t v1; 
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  int v9; 
  int16_t v10; 
  int16_t v11; 
  int16_t v12; 
  int16_t v13; 
  int16_t v14; 
  int16_t v15; 
  int v16; 
  int16_t v17; 
  int16_t v18; 
  int16_t v19; 
  int16_t v20; 
  int16_t v21; 
  int16_t v22; 
  int v23; 
  int16_t v24; 
  int16_t v25; 
  int16_t v26; 
  int16_t v27; 
  int v28; 
  int16_t v29; 
  int16_t v30; 
  int16_t v31; 
  int16_t v32; 
  int v33; 
  int16_t v34; 
  int16_t v35; 
  int16_t v36; 
  v0 = sub_C0195C50(23, 2);
  v35 = sub_C0196150(5, 2, v0) - 64 + LOWORD((*off_C00E4230)[6323]) + LOWORD((*off_C00E4230)[9600]);
  if ( v35 <= 63 )
  {
    v1 = v35;
    if ( v35 <= -64 )
      v1 = -64;
    v36 = v1;
  }
  else
  {
    v36 = 63;
  }
  if ( SHIBYTE((*off_C00E4230)[9608]) == v36 )
  {
    if ( SBYTE2((*off_C00E4230)[9606]) == SLOBYTE((*off_C00E4230)[9602]) )
    {
      if ( SBYTE1((*off_C00E4230)[9602]) != SHIBYTE((*off_C00E4230)[9606]) )
        LOWORD((*off_C00E4230)[9603]) = sub_C0197580(v36, SLOBYTE((*off_C00E4230)[9602]), SBYTE1((*off_C00E4230)[9602]));
    }
    else
    {
      v15 = *((uint8_t *)&(*off_C00E4230)[7226] + LOBYTE((*off_C00E4230)[9104]));
      v10 = *((uint8_t *)&(*off_C00E4230)[7258] + LOBYTE((*off_C00E4230)[9104]));
      v11 = ((uint16_t)((v10 + v15) >> 1) << 6) + v36 * ((v10 - v15) >> 1);
      if ( v11 <= 0x1FFF )
      {
        v6 = v11;
        if ( v11 <= 0 )
          v6 = 0;
        v9 = v6;
      }
      else
      {
        v9 = 0x1FFF;
      }
      v12 = ((int16_t)(4 * (127 - SLOBYTE((*off_C00E4230)[9602])) * HIBYTE((*off_C00E4230)[5605])) + 0x1FFF - v9) >> 1;
      if ( v12 != 0 )
        v13 = word_C00E93B0[v12 & 0x3FF] >> (v12 >> 10);
      else
        v13 = 0x7FFF;
      v14 = (int16_t)(((int16_t)v13 * SBYTE1((*off_C00E4230)[9602])) >> 8);
      sub_C019A590(HIBYTE((*off_C00E4230)[9218]), v14);
      LOWORD((*off_C00E4230)[9603]) = v14;
      LOWORD((*off_C00E4230)[9603]) = v14;
      v27 = *((uint8_t *)&(*off_C00E4230)[7418] + LOBYTE((*off_C00E4230)[9104]));
      v24 = *((uint8_t *)&(*off_C00E4230)[7450] + LOBYTE((*off_C00E4230)[9104]));
      v25 = ((uint16_t)((v24 + v27) >> 1) << 6)
          + v36 * ((v24 - v27) >> 1)
          - 4 * (127 - SLOBYTE((*off_C00E4230)[9602])) * LOBYTE((*off_C00E4230)[5606]);
      if ( v25 <= 0x1FFF )
      {
        v7 = v25;
        if ( v25 <= 0 )
          v7 = 0;
        v23 = v7;
      }
      else
      {
        v23 = 0x1FFF;
      }
      if ( (uint16_t)(v23 >> 1) != 0 )
        v26 = word_C00E93B0[(v23 >> 1) & 0x3FF] >> ((int16_t)(v23 >> 1) >> 10);
      else
        v26 = 0x7FFF;
      sub_C019A590(BYTE1((*off_C00E4230)[9219]), v26);
    }
    if ( SLOWORD((*off_C00E4230)[9609]) != SHIWORD((*off_C00E4230)[6328])
      || (v5 = SLOBYTE((*off_C00E4230)[9611])) != SHIWORD((*off_C00E4230)[9106]) )
    {
      LOBYTE(v5) = sub_C01976F0(v36, HIWORD((*off_C00E4230)[6328]));
    }
  }
  else
  {
    v34 = ((uint16_t)((*((uint8_t *)&(*off_C00E4230)[7130] + LOBYTE((*off_C00E4230)[9104]))
                             + *((uint8_t *)&(*off_C00E4230)[7098] + LOBYTE((*off_C00E4230)[9104]))) >> 1) << 6)
        + v36
        * ((*((uint8_t *)&(*off_C00E4230)[7130] + LOBYTE((*off_C00E4230)[9104]))
          - *((uint8_t *)&(*off_C00E4230)[7098] + LOBYTE((*off_C00E4230)[9104]))) >> 1);
    if ( v34 <= 0x1FFF )
    {
      v2 = v34;
      if ( v34 <= 0 )
        v2 = 0;
      v33 = v2;
    }
    else
    {
      v33 = 0x1FFF;
    }
    sub_C019A590(LOBYTE((*off_C00E4230)[9219]), v33 >> 1);
    (*off_C00E4230)[3] = v36;
    sub_C0197400(v36);
    v22 = *((uint8_t *)&(*off_C00E4230)[7226] + LOBYTE((*off_C00E4230)[9104]));
    v17 = *((uint8_t *)&(*off_C00E4230)[7258] + LOBYTE((*off_C00E4230)[9104]));
    v18 = ((uint16_t)((v22 + v17) >> 1) << 6) + v36 * ((v17 - v22) >> 1);
    if ( v18 <= 0x1FFF )
    {
      v3 = v18;
      if ( v18 <= 0 )
        v3 = 0;
      v16 = v3;
    }
    else
    {
      v16 = 0x1FFF;
    }
    v19 = ((int16_t)(4 * (127 - SLOBYTE((*off_C00E4230)[9602])) * HIBYTE((*off_C00E4230)[5605])) + 0x1FFF - v16) >> 1;
    if ( v19 != 0 )
      v20 = word_C00E93B0[v19 & 0x3FF] >> (v19 >> 10);
    else
      v20 = 0x7FFF;
    v21 = (int16_t)(((int16_t)v20 * SBYTE1((*off_C00E4230)[9602])) >> 8);
    sub_C019A590(HIBYTE((*off_C00E4230)[9218]), v21);
    LOWORD((*off_C00E4230)[9603]) = v21;
    LOWORD((*off_C00E4230)[9603]) = v21;
    v32 = *((uint8_t *)&(*off_C00E4230)[7418] + LOBYTE((*off_C00E4230)[9104]));
    v29 = *((uint8_t *)&(*off_C00E4230)[7450] + LOBYTE((*off_C00E4230)[9104]));
    v30 = ((uint16_t)((v29 + v32) >> 1) << 6)
        + v36 * ((v29 - v32) >> 1)
        - 4 * (127 - SLOBYTE((*off_C00E4230)[9602])) * LOBYTE((*off_C00E4230)[5606]);
    if ( v30 <= 0x1FFF )
    {
      v4 = v30;
      if ( v30 <= 0 )
        v4 = 0;
      v28 = v4;
    }
    else
    {
      v28 = 0x1FFF;
    }
    if ( (uint16_t)(v28 >> 1) != 0 )
      v31 = word_C00E93B0[(v28 >> 1) & 0x3FF] >> ((int16_t)(v28 >> 1) >> 10);
    else
      v31 = 0x7FFF;
    sub_C019A590(BYTE1((*off_C00E4230)[9219]), v31);
    sub_C01976F0(v36, HIWORD((*off_C00E4230)[6328]));
    HIBYTE((*off_C00E4230)[9608]) = v36;
    LOBYTE(v5) = v36;
  }
  return v5;
}
int sub_C0197A90()
{
  char v0; 
  int result; 
  int v2; 
  int16_t v3; 
  int16_t v4; 
  int16_t v5; 
  int16_t v6; 

  v0 = sub_C0195C50(37, 4);
  v5 = sub_C0196150(11, 4, v0);
  result = SBYTE1((*off_C00E4230)[9607]);
  if ( result != v5 )
  {
    BYTE1((*off_C00E4230)[9607]) = v5;
    v3 = (char)((BYTE1((*off_C00E4230)[5525]) & 0x3F) - (BYTE1((*off_C00E4230)[5525]) & 0x40));
    if ( 2 * (64 - v3 - (v3 >> 5)) <= 127 )
    {
      v2 = 2 * (64 - v3 - (v3 >> 5));
      if ( v2 <= 0 )
        LOWORD(v2) = 0;
      v4 = v2;
    }
    else
    {
      v4 = 127;
    }
    v6 = 2 * v5 * v4;
    sub_C019A590(HIBYTE((*off_C00E4230)[9238]), v6, 0x400000);
    (*off_C00E4230)[4] = v6;
    return v6;
  }
  return result;
}
int sub_C0197BB0()
{
  int result; 
  char v1; 
  int v2; 
  int16_t v3; 
  int16_t v4; 
  int16_t v5; 
  int16_t v6; 

  result = (int)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) != 0 )
  {
    v1 = sub_C0195C50(45, 4);
    v4 = sub_C0196150(15, 4, v1);
    if ( SHIBYTE((*off_C00E4230)[9607]) != v4
      || (result = SBYTE2((*off_C00E4230)[9606])) != SLOBYTE((*off_C00E4230)[9602]) )
    {
      HIBYTE((*off_C00E4230)[9607]) = v4;
      if ( SLOBYTE((*off_C00E4230)[9602]) <= 2 )
      {
        v2 = SLOBYTE((*off_C00E4230)[9602]);
        if ( v2 >= v4 )
          LOWORD(v2) = v4;
        v4 = v2;
      }
      v3 = *((char *)&(*off_C00E4230)[6458] + LOBYTE((*off_C00E4230)[9104]));
      if ( *((char *)&(*off_C00E4230)[6458] + LOBYTE((*off_C00E4230)[9104])) < 0 )
      {
        if ( *((char *)&(*off_C00E4230)[6458] + LOBYTE((*off_C00E4230)[9104])) + 127 - v4 < 0 )
          v5 = 2 * (v3 + 127 - v4 + 129) * (v3 + 127 - v4 + 127) + 0x8000;
        else
          v5 = 0;
      }
      else if ( *((char *)&(*off_C00E4230)[6458] + LOBYTE((*off_C00E4230)[9104])) - (127 - v4) < 0 )
      {
        v5 = 0;
      }
      else
      {
        v5 = 0x7FFF - 2 * (129 - (v3 - (127 - v4))) * (127 - (v3 - (127 - v4)));
      }
      v6 = ((0x7FFF - ((*off_C00E4230)[6318] >> 7)) * v5) >> 15;
      return sub_C019A590(HIBYTE((*off_C00E4230)[9256]), v6, 0x400000);
    }
  }
  return result;
}
int sub_C0197E70()
{
  int result; 
  char v1; 
  int16_t v2; 
  int16_t v3; 
  int16_t v4; 
  int16_t v5; 

  result = ((*off_C00E4230)[9105] & 0x200) != 0;
  if ( result != 1 )
  {
    v1 = sub_C0195C50(49, 1);
    v3 = sub_C0196150(17, 1, v1);
    result = SLOBYTE((*off_C00E4230)[9608]);
    if ( result != v3 )
    {
      LOBYTE((*off_C00E4230)[9608]) = v3;
      v4 = ((int16_t)(v3 * (*((char *)&(*off_C00E4230)[7866] + LOBYTE((*off_C00E4230)[9104])) + 65)) >> 7) - 64;
      v2 = 258 * (v4 + 64);
      v5 = 258 * (63 - v4);
      sub_C019A590(BYTE1((*off_C00E4230)[9235]), v2, 0x400000);
      return sub_C019A590(BYTE2((*off_C00E4230)[9234]), v5, 0x400000);
    }
  }
  return result;
}
int sub_C0197FA0()
{
  int16_t v0; 
  int16_t v1; 
  int v2; 
  int16_t v4; 
  int16_t v5; 
  int v6; 
  int v7; 
  int v8; 
  int v9; 
  int v10; 
  int v11; 

  v6 = sub_C0195C50(15, 3);
  if ( LOBYTE((*off_C00E4230)[5685]) == 1 )
    v0 = 4092
       - 85 * (LOBYTE((*off_C00E4230)[9104]) - 69)
       - (*((char *)&(*off_C00E4230)[7898] + LOBYTE((*off_C00E4230)[9104])) << 6);
  else
    v0 = (127 - *((char *)&(*off_C00E4230)[7898] + LOBYTE((*off_C00E4230)[9104]))) << 6;
  v7 = (int16_t)(v0 - LOWORD((*off_C00E4230)[9103])) - (v6 << 6) - SHIWORD((*off_C00E4230)[9601]);
  v8 = v7 - (int16_t)sub_C0198150();
  v9 = v8 - (int16_t)sub_C01981A0();
  v10 = v9 - (int16_t)sub_C01983B0();
  v11 = v10 - sub_C0198550();
  if ( v11 <= 0x7FFF )
  {
    v1 = v11;
    if ( v11 <= 0 )
      v1 = 0;
    v4 = v1;
  }
  else
  {
    v4 = 0x7FFF;
  }
  if ( v4 != 0 )
    v5 = word_C00E93B0[v4 & 0x3FF] >> (v4 >> 10);
  else
    v5 = 0x7FFF;
  v2 = sub_C019A590(HIBYTE((*off_C00E4230)[9235]), v5, 0x400000);
  return sub_C0198600(v2);
}
int sub_C0198150()
{
  return (char)((*((uint8_t *)&(*off_C00E4230)[4947] + 110 * BYTE1((*off_C00E4230)[5880])) & 0x7F) - 64) << 6;
}
int sub_C01981A0()
{
  uint16_t v0; 
  uint16_t v2; 
  uint16_t v3; 

  v2 = 0;
  if ( *((uint8_t *)&(*off_C00E4230)[4949] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) != 0 )
    v2 = *((uint8_t *)&(*off_C00E4230)[4949] + 110 * BYTE1((*off_C00E4230)[5880]) + 1)
       * LOWORD((*off_C00E4230)[9604]);
  if ( *((uint8_t *)&(*off_C00E4230)[4959] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) != 0 )
    v2 += *((uint8_t *)&(*off_C00E4230)[4959] + 110 * BYTE1((*off_C00E4230)[5880]) + 2)
        * HIWORD((*off_C00E4230)[9604]);
  if ( *((uint8_t *)&(*off_C00E4230)[4962] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) != 0 )
    v2 += *((uint8_t *)&(*off_C00E4230)[4962] + 110 * BYTE1((*off_C00E4230)[5880]) + 3)
        * LOWORD((*off_C00E4230)[9605]);
  v3 = v2 >> 10;
  if ( *((uint8_t *)&(*off_C00E4230)[4950] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) != 0 )
    v3 += (int)(uint16_t)(*((uint8_t *)&(*off_C00E4230)[4950] + 110 * BYTE1((*off_C00E4230)[5880]) + 3)
                                * abs16(SHIWORD((*off_C00E4230)[9605]) >> 8)) >> 8;
  v0 = v3;
  if ( v3 >= 0x16u )
    v0 = 22;
  return ((uint16_t)word_C00F1F68[v0] * SLOWORD((*off_C00E4230)[9606])) >> 8;
}
int16_t sub_C01983B0()
{
  int16_t v1; 

  v1 = 0;
  if ( (*((uint8_t *)&(*off_C00E4230)[4948] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F) != 0x40 )
    v1 = (char)((*((uint8_t *)&(*off_C00E4230)[4948] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F) - 64)
       * LOWORD((*off_C00E4230)[9604]);
  if ( (*((uint8_t *)&(*off_C00E4230)[4958] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) & 0x7F) != 0x40 )
    v1 += (char)((*((uint8_t *)&(*off_C00E4230)[4958] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) & 0x7F) - 64)
        * HIWORD((*off_C00E4230)[9604]);
  if ( (*((uint8_t *)&(*off_C00E4230)[4962] + 110 * BYTE1((*off_C00E4230)[5880])) & 0x7F) != 0x40 )
    v1 += (char)((*((uint8_t *)&(*off_C00E4230)[4962] + 110 * BYTE1((*off_C00E4230)[5880])) & 0x7F) - 64)
        * LOWORD((*off_C00E4230)[9605]);
  if ( (*((uint8_t *)&(*off_C00E4230)[4950] + 110 * BYTE1((*off_C00E4230)[5880])) & 0x7F) != 0x40 )
    v1 += ((char)((*((uint8_t *)&(*off_C00E4230)[4950] + 110 * BYTE1((*off_C00E4230)[5880])) & 0x7F) - 64)
         * SHIWORD((*off_C00E4230)[9605])) >> 6;
  return v1;
}
int sub_C0198550()
{
  int result; 

  result = 32
         * (char)((*((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880]) + 2) & 0x7F) - 64)
         * (LOBYTE((*off_C00E4230)[9104])
          - *((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880]) + 1))
         / 12;
  if ( result >= 0 )
    return 0;
  return result;
}
uint8_t sub_C0198600()
{
  uint8_t result; 
  uint8_t v1; 

  v1 = *((uint8_t *)&(*off_C00E4230)[4947] + 110 * BYTE1((*off_C00E4230)[5880]) + 1);
  result = v1;
  if ( LOBYTE((*off_C00E4230)[9618]) != v1 )
  {
    sub_C018CE40();
    LOBYTE((*off_C00E4230)[9618]) = v1;
    return v1;
  }
  return result;
}
int sub_C0198670()
{
  int v0; 
  int16_t v2; 
  int16_t v3; 
  int16_t v4; 

  v3 = (int16_t)(sub_C0195C50(19, 1) * (LOWORD((*off_C00E4230)[9601]) + 1)) >> 7;
  v2 = *((uint8_t *)&(*off_C00E4230)[6714] + BYTE1((*off_C00E4230)[9104]));
  v4 = (((int16_t)((v2 * (int16_t)sub_C0198CA0()) >> 7) * word_C00E9CB0[v3]) >> 7)
     * (((*off_C00E4230)[9105] & 0x20) != 0);
  v0 = sub_C019A590(HIBYTE((*off_C00E4230)[9224]), v4, 0x400000);
  return sub_C0198890(v0);
}
int sub_C0198750()
{
  int16_t v1; 
  int16_t v2; 
  int16_t v3; 

  sub_C019A7B0(18, 17, 0x400000);
  LOWORD((*off_C00E4230)[9601]) = 127 - ((int16_t)(127 * (BYTE1((*off_C00E4230)[5741]) + 1)) >> 7);
  v2 = (int16_t)(sub_C0195C50(19, 1) * (LOWORD((*off_C00E4230)[9601]) + 1)) >> 7;
  v1 = *((uint8_t *)&(*off_C00E4230)[6714] + BYTE1((*off_C00E4230)[9104]));
  v3 = (((int16_t)((v1 * (int16_t)sub_C0198CA0()) >> 7) * word_C00E9CB0[v2]) >> 7)
     * (((*off_C00E4230)[9105] & 0x20) != 0);
  return sub_C019A590(HIBYTE((*off_C00E4230)[9224]), v3, 0x400000);
}
int sub_C0198890()
{
  int16_t v1; 
  int16_t v2; 
  int16_t v3; 
  int16_t v4; 
  char v5; 
  int16_t v6; 

  v5 = sub_C01A3F70();
  if ( (v5 >= 0 || (v5 & 3) != 0) && (v5 < 0 || (v5 & 1) != 0) )
  {
    v2 = 128;
  }
  else
  {
    if ( BYTE2((*off_C00E4230)[5874]) == 0
      || *((uint8_t *)&(*off_C00E4230)[4943] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) == 0 )
    {
      return sub_C019A590(HIBYTE((*off_C00E4230)[9217]), 0, 0x400000);
    }
    v2 = ((int16_t)(BYTE2((*off_C00E4230)[5874]) + 1)
        * (*((uint8_t *)&(*off_C00E4230)[4943] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) + 1)) >> 7;
    if ( BYTE1((*off_C00E4230)[5503]) != 0 || BYTE2((*off_C00E4230)[5877]) != 0 )
    {
      if ( LOBYTE((*off_C00E4230)[5891]) == 0 )
        return sub_C019A590(HIBYTE((*off_C00E4230)[9217]), 0, 0x400000);
      v2 = (v2 * (LOBYTE((*off_C00E4230)[5891]) + 1)) >> 7;
    }
  }
  if ( BYTE1((*off_C00E4230)[5499]) == 0 )
    return sub_C019A590(HIBYTE((*off_C00E4230)[9217]), 0, 0x400000);
  v6 = BYTE1((*off_C00E4230)[5499]);
  v3 = ((v2 * (v6 + 1)) >> 7) + sub_C0198AF0();
  if ( v3 <= 127 )
  {
    v1 = v3;
    if ( v3 <= 0 )
      v1 = 0;
    v4 = v1;
  }
  else
  {
    v4 = 127;
  }
  return sub_C019A590(HIBYTE((*off_C00E4230)[9217]), word_C00E9CB0[v4], 0x400000);
}
int sub_C0198AF0()
{
  int16_t v1; 

  v1 = 0;
  if ( (*((uint8_t *)&(*off_C00E4230)[4948] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) & 0x7F) != 0x40 )
    v1 = (char)((*((uint8_t *)&(*off_C00E4230)[4948] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) & 0x7F) - 64)
       * LOWORD((*off_C00E4230)[9604]);
  if ( (*((uint8_t *)&(*off_C00E4230)[4959] + 110 * BYTE1((*off_C00E4230)[5880])) & 0x7F) != 0x40 )
    v1 += (char)((*((uint8_t *)&(*off_C00E4230)[4959] + 110 * BYTE1((*off_C00E4230)[5880])) & 0x7F) - 64)
        * HIWORD((*off_C00E4230)[9604]);
  if ( (*((uint8_t *)&(*off_C00E4230)[4962] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) & 0x7F) != 0x40 )
    v1 += (char)((*((uint8_t *)&(*off_C00E4230)[4962] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) & 0x7F) - 64)
        * LOWORD((*off_C00E4230)[9605]);
  if ( (*((uint8_t *)&(*off_C00E4230)[4950] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) & 0x7F) != 0x40 )
    v1 += (char)((*((uint8_t *)&(*off_C00E4230)[4950] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) & 0x7F) - 64)
        * (SHIWORD((*off_C00E4230)[9605]) >> 6);
  return (3 * v1) >> 8;
}
int16_t sub_C0198CA0()
{
  int v2; 

  v2 = (int16_t)(4 * (char)((*((uint8_t *)&(*off_C00E4230)[5387] + 29 * BYTE1((*off_C00E4230)[5880])) & 0x7F) - 64))
     * (*((uint8_t *)&(*off_C00E4230)[5386] + 29 * BYTE1((*off_C00E4230)[5880]) + 3)
      - BYTE1((*off_C00E4230)[9104]));
  if ( v2 <= 0 )
    return 128;
  if ( v2 <= 15360 )
    return word_C00E93B0[v2 & 0x3FF] >> ((int16_t)v2 >> 10) >> 8;
  return 0;
}
int sub_C0198DB0()
{
  char v0; 
  int result; 
  int16_t v2; 
  int16_t v3; 
  int16_t v4; 

  v0 = sub_C0195C50(57, 1);
  v2 = sub_C0196150(21, 1, v0);
  result = SBYTE2((*off_C00E4230)[9608]);
  if ( result != v2 )
  {
    BYTE2((*off_C00E4230)[9608]) = v2;
    v3 = (190 - (v2 >> 1) - *((uint8_t *)&(*off_C00E4230)[6778] + LOBYTE((*off_C00E4230)[9104]))) << 6;
    if ( v3 != 0 )
      v4 = word_C00E93B0[v3 & 0x3FF] >> (v3 >> 10);
    else
      v4 = 0x7FFF;
    sub_C019A590(BYTE1((*off_C00E4230)[9214]), v4, 0x400000);
    if ( LOBYTE((*off_C00E4230)[5573]) != 0 )
      return sub_C019A590(BYTE2((*off_C00E4230)[9214]), 0x7FFF, 0x400000);
    else
      return sub_C019A590(BYTE2((*off_C00E4230)[9214]), v4, 0x400000);
  }
  return result;
}
int16_t sub_C0198F00()
{
  char v0; 
  int16_t v1; 
  int16_t v3; 
  int v4; 
  int v5; 
  int16_t v6; 

  v0 = sub_C0195C50(33, 4);
  v6 = sub_C0196150(9, 4, v0);
  if ( BYTE2((*off_C00E4230)[5595]) == 1 )
  {
    if ( SLOBYTE((*off_C00E4230)[9607]) != v6 )
    {
      LOBYTE((*off_C00E4230)[9607]) = v6;
      v1 = 32 * (55 - *((char *)&(*off_C00E4230)[7002] + LOBYTE((*off_C00E4230)[9104]))) - 16 * v6;
      if ( v1 <= 0 )
        v1 = 0;
      if ( v1 != 0 )
        HIWORD((*off_C00E4230)[9618]) = word_C00E93B0[v1 & 0x3FF] >> (v1 >> 10);
      else
        HIWORD((*off_C00E4230)[9618]) = 0x7FFF;
    }
  }
  else
  {
    v5 = SLOBYTE((*off_C00E4230)[9602]);
    if ( LOBYTE((*off_C00E4230)[9602]) != 0 )
    {
      if ( v5 == 1 )
      {
        HIWORD((*off_C00E4230)[9618]) = 1024;
      }
      else if ( v5 == 2 )
      {
        HIWORD((*off_C00E4230)[9618]) = 1536;
      }
      else
      {
        if ( SLOBYTE((*off_C00E4230)[9607]) == v6 && SBYTE2((*off_C00E4230)[9606]) > 2 )
          return HIWORD((*off_C00E4230)[9618]);
        LOBYTE((*off_C00E4230)[9607]) = v6;
        v3 = 32 * (55 - *((char *)&(*off_C00E4230)[7002] + LOBYTE((*off_C00E4230)[9104]))) - 16 * v6;
        if ( v3 <= 0 )
          v3 = 0;
        if ( v3 != 0 )
          HIWORD((*off_C00E4230)[9618]) = word_C00E93B0[v3 & 0x3FF] >> (v3 >> 10);
        else
          HIWORD((*off_C00E4230)[9618]) = 0x7FFF;
      }
    }
    else
    {
      HIWORD((*off_C00E4230)[9618]) = 0;
    }
  }
  HIWORD(v4) = HIWORD(off_C00E4230);
  LOWORD(v4) = HIWORD((*off_C00E4230)[9618]);
  sub_C019A590(BYTE2((*off_C00E4230)[9218]), v4, 0x400000);
  (*off_C00E4230)[7] = SHIWORD((*off_C00E4230)[9618]);
  HIWORD((*off_C00E4230)[9602]) = HIWORD((*off_C00E4230)[9618]);
  return HIWORD((*off_C00E4230)[9618]);
}
int16_t sub_C01991D0()
{
  int v0; 
  int16_t v1; 
  int16_t v2; 
  int v3; 
  int16_t v5; 
  int16_t v6; 
  int16_t v7; 
  int16_t v8; 
  int v9; 
  int v10; 

  if ( SHIWORD((*off_C00E4230)[9609]) != SHIWORD((*off_C00E4230)[9602])
    || (v0 = SLOWORD((*off_C00E4230)[9610])) != SLOWORD((*off_C00E4230)[9603]) )
  {
    v9 = 4 * SHIWORD((*off_C00E4230)[9602]);
    if ( v9 <= 0x7FFF )
    {
      v1 = 4 * HIWORD((*off_C00E4230)[9602]);
      if ( v9 <= 0 )
        v1 = 0;
      v6 = v1;
    }
    else
    {
      v6 = 0x7FFF;
    }
    v10 = 4 * SLOWORD((*off_C00E4230)[9603]);
    if ( v10 <= 0x7FFF )
    {
      v2 = 4 * LOWORD((*off_C00E4230)[9603]);
      if ( v10 <= 0 )
        v2 = 0;
      v5 = v2;
    }
    else
    {
      v5 = 0x7FFF;
    }
    v7 = (v6 * v5) >> 15;
    if ( 4 * v7 <= 0x7FFF )
    {
      v3 = 4 * v7;
      if ( v3 <= 0 )
        LOWORD(v3) = 0;
      v8 = v3;
    }
    else
    {
      v8 = 0x7FFF;
    }
    sub_C019A590(BYTE2((*off_C00E4230)[9221]), v8, 0x400000);
    HIWORD((*off_C00E4230)[9609]) = HIWORD((*off_C00E4230)[9602]);
    LOWORD(v0) = (*off_C00E4230)[9603];
    LOWORD((*off_C00E4230)[9610]) = v0;
  }
  return v0;
}
int sub_C0199330()
{
  char v0; 
  int result; 
  int v2; 
  int16_t v3; 
  int16_t v4; 
  int16_t v5; 
  int16_t v6; 

  v0 = sub_C0195C50(53, 1);
  v4 = sub_C0196150(19, 1, v0);
  result = SBYTE1((*off_C00E4230)[9608]);
  if ( result != v4 )
  {
    BYTE1((*off_C00E4230)[9608]) = v4;
    if ( ((*off_C00E4230)[9105] & 8) != 0 )
      v3 = -*((uint8_t *)&(*off_C00E4230)[6842] + LOBYTE((*off_C00E4230)[9104]));
    else
      v3 = -*((uint8_t *)&(*off_C00E4230)[6810] + LOBYTE((*off_C00E4230)[9104]));
    if ( v3 < 0 )
    {
      if ( v3 + 127 - v4 < 0 )
        v5 = 2 * (v3 + 127 - v4 + 129) * (v3 + 127 - v4 + 127) + 0x8000;
      else
        v5 = 0;
    }
    else if ( v3 - (127 - v4) < 0 )
    {
      v5 = 0;
    }
    else
    {
      v5 = 0x7FFF - 2 * (129 - (v3 - (127 - v4))) * (127 - (v3 - (127 - v4)));
    }
    if ( 85 * LOBYTE((*off_C00E4230)[9104]) != 0 )
      v2 = word_C00E93B0[(85 * LOBYTE((*off_C00E4230)[9104])) & 0x3FF] >> ((int16_t)(85 * LOBYTE((*off_C00E4230)[9104])) >> 10);
    else
      v2 = 0x7FFF;
    v6 = ((int16_t)(0x7FFF - (v2 >> 7)) * v5) >> 15;
    sub_C019A590(HIBYTE((*off_C00E4230)[9214]), v6, 0x400000);
    return sub_C019A590(LOBYTE((*off_C00E4230)[9215]), v6, 0x400000);
  }
  return result;
}
int16_t sub_C0199660()
{
  int v0; 
  int16_t v2; 
  int16_t v3; 
  int16_t v4; 

  if ( BYTE2((*off_C00E4230)[9105]) == 32 )
    HIWORD((*off_C00E4230)[9103]) = *((uint8_t *)&(*off_C00E4230)[4965] + 110 * BYTE1((*off_C00E4230)[5880]) + 1);
  else
    HIWORD((*off_C00E4230)[9103]) = 0;
  v0 = SHIWORD((*off_C00E4230)[9610]);
  if ( v0 != SHIWORD((*off_C00E4230)[9103]) )
  {
    v3 = BYTE2((*off_C00E4230)[5599]);
    if ( SHIWORD((*off_C00E4230)[9103]) < (int)BYTE2((*off_C00E4230)[5599]) )
    {
      v2 = ((SHIWORD((*off_C00E4230)[9103]) << 6) + 6208) >> 8;
      v4 = ((BYTE2((*off_C00E4230)[5599]) << 6) + 4160) >> 8;
      HIWORD((*off_C00E4230)[9106]) = 0;
    }
    else
    {
      v2 = ((SHIWORD((*off_C00E4230)[9103]) << 6) + 6208) >> 8;
      if ( SHIWORD((*off_C00E4230)[9103]) << 6 == -285 )
        LOWORD((*off_C00E4230)[9614]) = 0x7FFF;
      else
        LOWORD((*off_C00E4230)[9614]) = word_C00E93B0[((HIWORD((*off_C00E4230)[9103]) << 6) + 285) & 0x3FF] >> (((SHIWORD((*off_C00E4230)[9103]) << 6) + 285) >> 10);
      HIWORD((*off_C00E4230)[9106]) = 1;
    }
    if ( HIWORD((*off_C00E4230)[9103]) == 0 )
    {
      if ( ((*off_C00E4230)[9105] & 4) != 0 )
      {
        v2 = 0;
        if ( v3 == 0 )
        {
          v4 = 0;
          HIWORD((*off_C00E4230)[9106]) = 0;
        }
      }
      else
      {
        v2 = 17;
        if ( v3 == 0 )
        {
          v4 = 17;
          HIWORD((*off_C00E4230)[9106]) = 0;
        }
      }
    }
    sub_C019A7B0(24, v2, 0x400000);
    if ( HIWORD((*off_C00E4230)[9106]) == 1 )
      sub_C019A7B0(20, 17, 0x400000);
    else
      sub_C019A7B0(20, v4, 0x400000);
    LOWORD(v0) = HIWORD((*off_C00E4230)[9103]);
    HIWORD((*off_C00E4230)[9610]) = v0;
  }
  return v0;
}
int sub_C0199910()
{
  int v0; 
  int result; 
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 

  if ( HIWORD((*off_C00E4230)[9106]) == 1 && SHIWORD((*off_C00E4230)[9614]) != (*off_C00E4230)[9613] )
  {
    if ( ((*off_C00E4230)[9614] & 0x70000000) != 0 )
    {
      v4 = 32752;
    }
    else if ( ((*off_C00E4230)[9614] & 0xC000000) != 0 )
    {
      v4 = 32760;
    }
    else
    {
      v4 = 32764;
    }
    v5 = (*off_C00E4230)[9107] - (*off_C00E4230)[9612];
    if ( (int)abs(v5) <= 0x3FFF )
      v2 = (v5 * SLOWORD((*off_C00E4230)[9614])) >> 15;
    else
      v2 = ((v5 >> 8) * SLOWORD((*off_C00E4230)[9614])) >> 7;
    v6 = (*off_C00E4230)[9612] + v2;
    (*off_C00E4230)[9612] = v6;
    if ( v6 != 0 )
      v7 = 0x3FFFFFFF / v6;
    else
      v7 = 0x40000000;
    if ( (v4 & SHIWORD((*off_C00E4230)[9614])) == (v7 & v4) )
    {
      HIWORD(v3) = HIWORD(off_C00E4230);
      LOWORD(v3) = HIWORD((*off_C00E4230)[9614]);
      sub_C019A590(BYTE2((*off_C00E4230)[9219]), v3, 0x400000);
      result = SHIWORD((*off_C00E4230)[9614]);
      (*off_C00E4230)[9613] = result;
    }
    else
    {
      sub_C019A590(BYTE2((*off_C00E4230)[9219]), v7, 0x400000);
      (*off_C00E4230)[9613] = v7;
      return v7;
    }
  }
  else
  {
    HIWORD(v0) = HIWORD(off_C00E4230);
    LOWORD(v0) = HIWORD((*off_C00E4230)[9614]);
    return sub_C019A590(BYTE2((*off_C00E4230)[9219]), v0, 0x400000);
  }
  return result;
}
int sub_C0199B10()
{
  int16_t v0; 
  int result; 
  int16_t v2; 
  int16_t v3; 

  v0 = sub_C01924E0();
  LOWORD((*off_C00E4230)[9600]) = (v0 * BYTE1((*off_C00E4230)[5725])) >> 13;
  HIWORD((*off_C00E4230)[9600]) = (v0 * BYTE2((*off_C00E4230)[5725])) >> 9;
  v2 = sub_C0192E90();
  LOWORD((*off_C00E4230)[9601]) = 127 - ((int16_t)((127 - (v2 >> 8)) * (BYTE1((*off_C00E4230)[5741]) + 1)) >> 7);
  v3 = (char)((HIBYTE((*off_C00E4230)[5741]) & 0x7F) - ((BYTE2((*off_C00E4230)[5741]) & 1) << 7));
  result = (v2 * (int16_t)sub_C0199C20(v3)) >> 9;
  HIWORD((*off_C00E4230)[9601]) = result;
  return result;
}
int16_t sub_C0199C20(int16_t a1)
{
  int16_t v1; 
  int16_t v3; 

  v3 = a1 + 2 * (char)((*((uint8_t *)&(*off_C00E4230)[4967] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) & 0x7F) - 64);
  if ( v3 > 127 )
    return 127;
  v1 = v3;
  if ( v3 <= -127 )
    return -127;
  return v1;
}
int *sub_C0199CA0()
{
  int v0; 
  int16_t v1; 
  int *result; 
  int16_t v3; 
  int16_t v4; 
  int16_t v5; 
  int16_t v6; 
  int16_t v7; 
  int16_t v8; 

  v0 = BYTE1((*off_C00E4230)[5728]);
  v5 = (uint16_t)sub_C0199E40() * v0 / 1280;
  if ( v5 <= 127 )
  {
    v1 = v5;
    if ( v5 <= 0 )
      v1 = 0;
    v6 = v1;
    sub_C018E730(v1);
  }
  else
  {
    v6 = 127;
    sub_C018E730(127);
  }
  v3 = sub_C01931D0();
  if ( v6 > v3 )
    v3 = v6;
  v7 = (char)(((BYTE1((*off_C00E4230)[5729]) & 1) << 7) + (BYTE2((*off_C00E4230)[5729]) & 0x7F));
  LOWORD((*off_C00E4230)[9606]) = sub_C018E880();
  v4 = (v3 * (v7 + SLOWORD((*off_C00E4230)[9606]))) >> 7;
  LOWORD((*off_C00E4230)[6323]) = (int16_t)(v4 * BYTE2((*off_C00E4230)[5728])) >> 8;
  HIWORD((*off_C00E4230)[6323]) = (171 * v4 * HIBYTE((*off_C00E4230)[5728])) >> 14;
  v8 = ((v4 * LOBYTE((*off_C00E4230)[5729])) >> 7) + 127;
  if ( v8 <= 127 )
  {
    result = (int *)v8;
    if ( v8 <= 0 )
      result = NULL;
    LOWORD((*off_C00E4230)[6324]) = (uint16_t)result;
  }
  else
  {
    result = (int *)off_C00E4230;
    LOWORD((*off_C00E4230)[6324]) = 127;
  }
  return result;
}
int16_t sub_C0199E40()
{
  int16_t v1; 

  v1 = 0;
  if ( *((uint8_t *)&(*off_C00E4230)[4949] + 110 * BYTE1((*off_C00E4230)[5880])) != 0 )
    v1 = *((uint8_t *)&(*off_C00E4230)[4949] + 110 * BYTE1((*off_C00E4230)[5880]))
       * LOWORD((*off_C00E4230)[9604]);
  if ( *((uint8_t *)&(*off_C00E4230)[4959] + 110 * BYTE1((*off_C00E4230)[5880]) + 1) != 0 )
    v1 += *((uint8_t *)&(*off_C00E4230)[4959] + 110 * BYTE1((*off_C00E4230)[5880]) + 1)
        * HIWORD((*off_C00E4230)[9604]);
  if ( *((uint8_t *)&(*off_C00E4230)[4962] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) != 0 )
    v1 += *((uint8_t *)&(*off_C00E4230)[4962] + 110 * BYTE1((*off_C00E4230)[5880]) + 2)
        * LOWORD((*off_C00E4230)[9605]);
  if ( *((uint8_t *)&(*off_C00E4230)[4950] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) != 0 )
    v1 += *((uint8_t *)&(*off_C00E4230)[4950] + 110 * BYTE1((*off_C00E4230)[5880]) + 2)
        * abs16(SHIWORD((*off_C00E4230)[9605]) >> 6);
  return v1;
}
int sub_C019A000()
{
  char v0; 
  int result; 
  int16_t v2; 
  int16_t v3; 
  int16_t v4; 
  int16_t v5; 

  v0 = sub_C0195C50(41, 4);
  v5 = sub_C0196150(13, 4, v0);
  result = SBYTE2((*off_C00E4230)[9607]);
  if ( result != v5 )
  {
    BYTE2((*off_C00E4230)[9607]) = v5;
    v3 = v5 * (BYTE1((*off_C00E4230)[5731]) + 1);
    v2 = (((char)(((BYTE2((*off_C00E4230)[5731]) & 1) << 7) + (HIBYTE((*off_C00E4230)[5731]) & 0x7F)) * v3) >> 7)
       + 0x4000;
    v4 = word_C00F1E68[*((uint8_t *)&(*off_C00E4230)[8730] + LOBYTE((*off_C00E4230)[9104]))];
    sub_C019A590(BYTE1((*off_C00E4230)[9241]), v2, 0x400000);
    sub_C019A590(HIBYTE((*off_C00E4230)[9240]), v4, 0x400000);
    sub_C019A590(LOBYTE((*off_C00E4230)[9241]), v3, 0x400000);
    (*off_C00E4230)[5] = v3;
    (*off_C00E4230)[6] = v4;
    return v4;
  }
  return result;
}
int16_t sub_C019A160()
{
  int16_t result; 

  LOBYTE((*off_C00E4230)[9611]) = 0x80;
  BYTE2((*off_C00E4230)[9608]) = (*off_C00E4230)[9611];
  BYTE1((*off_C00E4230)[9608]) = BYTE2((*off_C00E4230)[9608]);
  LOBYTE((*off_C00E4230)[9608]) = BYTE1((*off_C00E4230)[9608]);
  HIBYTE((*off_C00E4230)[9607]) = (*off_C00E4230)[9608];
  BYTE2((*off_C00E4230)[9607]) = HIBYTE((*off_C00E4230)[9607]);
  BYTE1((*off_C00E4230)[9607]) = BYTE2((*off_C00E4230)[9607]);
  LOBYTE((*off_C00E4230)[9607]) = BYTE1((*off_C00E4230)[9607]);
  HIBYTE((*off_C00E4230)[9606]) = (*off_C00E4230)[9607];
  HIBYTE((*off_C00E4230)[9608]) = HIBYTE((*off_C00E4230)[9606]);
  BYTE2((*off_C00E4230)[9606]) = HIBYTE((*off_C00E4230)[9608]);
  HIWORD((*off_C00E4230)[9610]) = 0x8000;
  LOWORD((*off_C00E4230)[9610]) = HIWORD((*off_C00E4230)[9610]);
  HIWORD((*off_C00E4230)[9609]) = (*off_C00E4230)[9610];
  result = HIWORD((*off_C00E4230)[9609]);
  LOWORD((*off_C00E4230)[9609]) = result;
  return result;
}
int sub_C019A2C0(int a1)
{
  if ( a1 <= 0 )
    a1 = 44100;
  if ( off_C00E4230 != NULL && off_C00E4230 != (int (*)[16384])dword_C0095F10 )
    return a1;
  else
    return sub_C01A879C(a1);
}
int sub_C019A320()
{
  return 0;
}
int16_t sub_C019A350(int a1, int16_t a2)
{
  int16_t result; 
  int16_t v3; 
  int *v4; 
  int v5; 
  int *v6; 
  int16_t v7; 

  result = 0;
  if ( (a1 & 0xFF0000) == 0x400000 )
  {
    sub_C019A4E0();
    result = (uint8_t)a1;
    switch ( (uint8_t)a1 )
    {
      case 6u:
        result = a2 & 0xF000;
        if ( (a2 & 0xF000) == 0xA000 )
        {
          v7 = a2 + 24576;
          v5 = v7 >> 8;
          v7 = (uint8_t)v7;
          result = (uint16_t)off_C00E4230 - 27460;
          v6 = &(*off_C00E4230)[9519];
          while ( --v5 >= 0 )
          {
            v4 = v6;
            v6 = (int *)((char *)v6 + 2);
            v3 = v7++;
            result = sub_C019A550((*off_C00E4230)[v3 + 9263], *(int16_t *)v4);
          }
        }
        break;
      case 0x30u:
        return sub_C01A93EC((*off_C00E4230)[0], a2, 0);
      case 0x32u:
        return sub_C01A93EC((*off_C00E4230)[0], a2, 1);
      default:
        if ( (uint8_t)a1 >= 0x40u && (uint8_t)a1 <= 0x7Eu )
        {
          *(uint16_t *)((char *)&(*off_C00E4230)[9519] + (((uint8_t)a1 - 64) & 0xFFFFFFFE)) = a2;
          return a2;
        }
        break;
    }
  }
  return result;
}
int sub_C019A550(unsigned int a1, int a2)
{
  int result; 

  if ( a1 < 0xA6 )
    return sub_C01A9134((*off_C00E4230)[0], a1, a2);
  return result;
}
int sub_C019A590(int a1, int16_t a2, ...)
{
  sub_C019A5C0();
  return sub_C019A550((*off_C00E4230)[a1 + 9263], a2);
}
int sub_C019A680(int a1, int a2)
{
  sub_C019A5C0();
  return sub_C01A9290((*off_C00E4230)[0], (*off_C00E4230)[a1 + 9263], a2);
}
int sub_C019A6C0(uint8_t a1, int16_t *a2)
{
  int result; 

  if ( LOBYTE((*off_C00E4230)[9242]) == a1 )
  {
    sub_C019A550(0x9Cu, *a2);
    sub_C019A550(0x9Eu, a2[1]);
    sub_C019A550(0xA0u, a2[2]);
    result = sub_C019A550(0xA2u, a2[3]);
  }
  else
  {
    result = a1;
    if ( LOBYTE((*off_C00E4230)[9246]) == a1 )
    {
      sub_C019A550(0x9Bu, *a2);
      sub_C019A550(0x9Du, a2[1]);
      sub_C019A550(0x9Fu, a2[2]);
      result = sub_C019A550(0xA1u, a2[3]);
    }
  }
  sub_C019A5C0();
  return result;
}
int sub_C019A7B0(int a1, int16_t a2, ...)
{
  return sub_C01A9334((*off_C00E4230)[0], (unsigned int)(a1 - 16) >> 1, a2);
}
int sub_C019A7E0(int *a1)
{
  const uint32_t selector = (uint32_t)(uintptr_t)a1;
  if ( selector == (uint32_t)(uintptr_t)dword_C00F6B70 )
    return sub_C019A850(1);
  if ( selector == (uint32_t)(uintptr_t)dword_C00F5D68 )
    return sub_C019A850(2);
  if ( selector == (uint32_t)(uintptr_t)dword_C00F7978 )
    return sub_C019A850(3);
  return sub_C019A850(0);
}
int sub_C019A850(int a1)
{
  int v1; 
  int result; 
  unsigned int v3; 

  pvl_readeflags();
  pvl_disable();
  sub_C01A8ECC((*off_C00E4230)[0], a1);
  v1 = sub_C019A8E0(a1);
  sub_C019BD10(v1);
  result = a1;
  switch ( a1 )
  {
    case 1:
      result = sub_C019C1A0();
      break;
    case 2:
      result = sub_C019CCB0();
      break;
    case 3:
      result = sub_C019DB80();
      break;
    default:
      break;
  }
  pvl_writeeflags(v3);
  return result;
}
int *sub_C019A8E0(int *a1)
{
  int *result; 

  memset(&(*off_C00E4230)[9263], 0xFFu, 0x400u);
  sub_C019AD30(-1);
  result = a1;
  if ( a1 == (int *)1 )
  {
    (*off_C00E4230)[LOBYTE((*off_C00E4230)[9212]) + 9263] = 22;
    (*off_C00E4230)[BYTE1((*off_C00E4230)[9212]) + 9263] = 23;
    (*off_C00E4230)[BYTE2((*off_C00E4230)[9256]) + 9263] = 26;
    (*off_C00E4230)[LOBYTE((*off_C00E4230)[9255]) + 9263] = 37;
    (*off_C00E4230)[HIBYTE((*off_C00E4230)[9254]) + 9263] = 76;
    (*off_C00E4230)[BYTE2((*off_C00E4230)[9255]) + 9263] = 84;
    (*off_C00E4230)[HIBYTE((*off_C00E4230)[9255]) + 9263] = 92;
    (*off_C00E4230)[LOBYTE((*off_C00E4230)[9256]) + 9263] = 94;
    (*off_C00E4230)[BYTE1((*off_C00E4230)[9256]) + 9263] = 97;
    (*off_C00E4230)[BYTE1((*off_C00E4230)[9255]) + 9263] = 113;
    (*off_C00E4230)[BYTE2((*off_C00E4230)[9254]) + 9263] = 118;
    (*off_C00E4230)[HIBYTE((*off_C00E4230)[9256]) + 9263] = 140;
    (*off_C00E4230)[BYTE1((*off_C00E4230)[9213]) + 9263] = 148;
    (*off_C00E4230)[HIBYTE((*off_C00E4230)[9213]) + 9263] = 151;
    (*off_C00E4230)[LOBYTE((*off_C00E4230)[9257]) + 9263] = 153;
    result = (int *)off_C00E4230;
    (*off_C00E4230)[LOBYTE((*off_C00E4230)[9213]) + 9263] = 164;
  }
  else if ( a1 == (int *)2 )
  {
    return (int *)sub_C019BA10();
  }
  else if ( a1 == (int *)3 )
  {
    (*off_C00E4230)[BYTE1((*off_C00E4230)[9258]) + 9263] = 9;
    (*off_C00E4230)[BYTE2((*off_C00E4230)[9256]) + 9263] = 26;
    (*off_C00E4230)[LOBYTE((*off_C00E4230)[9255]) + 9263] = 37;
    (*off_C00E4230)[HIBYTE((*off_C00E4230)[9254]) + 9263] = 76;
    (*off_C00E4230)[BYTE2((*off_C00E4230)[9255]) + 9263] = 84;
    (*off_C00E4230)[HIBYTE((*off_C00E4230)[9258]) + 9263] = 87;
    (*off_C00E4230)[HIBYTE((*off_C00E4230)[9255]) + 9263] = 92;
    (*off_C00E4230)[LOBYTE((*off_C00E4230)[9256]) + 9263] = 94;
    (*off_C00E4230)[BYTE1((*off_C00E4230)[9256]) + 9263] = 97;
    (*off_C00E4230)[BYTE2((*off_C00E4230)[9257]) + 9263] = 99;
    (*off_C00E4230)[BYTE1((*off_C00E4230)[9257]) + 9263] = 100;
    (*off_C00E4230)[BYTE1((*off_C00E4230)[9255]) + 9263] = 113;
    (*off_C00E4230)[BYTE2((*off_C00E4230)[9258]) + 9263] = 114;
    (*off_C00E4230)[BYTE2((*off_C00E4230)[9254]) + 9263] = 118;
    (*off_C00E4230)[HIBYTE((*off_C00E4230)[9257]) + 9263] = 128;
    (*off_C00E4230)[LOBYTE((*off_C00E4230)[9258]) + 9263] = 129;
    (*off_C00E4230)[HIBYTE((*off_C00E4230)[9256]) + 9263] = 140;
    result = (int *)off_C00E4230;
    (*off_C00E4230)[LOBYTE((*off_C00E4230)[9257]) + 9263] = 153;
  }
  return result;
}
int *sub_C019AD30()
{
  int *result; 

  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9217]) + 9263] = 5;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9221]) + 9263] = 6;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9221]) + 9263] = 7;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9224]) + 9263] = 8;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9220]) + 9263] = 10;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9220]) + 9263] = 11;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9235]) + 9263] = 12;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9235]) + 9263] = 13;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9234]) + 9263] = 14;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9239]) + 9263] = 15;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9239]) + 9263] = 16;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9234]) + 9263] = 17;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9223]) + 9263] = 18;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9220]) + 9263] = 19;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9212]) + 9263] = 24;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9212]) + 9263] = 25;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9225]) + 9263] = 38;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9225]) + 9263] = 39;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9226]) + 9263] = 40;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9226]) + 9263] = 41;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9226]) + 9263] = 42;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9226]) + 9263] = 43;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9227]) + 9263] = 44;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9227]) + 9263] = 45;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9227]) + 9263] = 46;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9227]) + 9263] = 47;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9228]) + 9263] = 48;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9228]) + 9263] = 49;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9228]) + 9263] = 50;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9228]) + 9263] = 51;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9229]) + 9263] = 52;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9229]) + 9263] = 53;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9229]) + 9263] = 54;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9229]) + 9263] = 55;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9230]) + 9263] = 56;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9230]) + 9263] = 57;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9230]) + 9263] = 58;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9230]) + 9263] = 59;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9231]) + 9263] = 60;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9231]) + 9263] = 61;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9231]) + 9263] = 62;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9231]) + 9263] = 63;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9232]) + 9263] = 64;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9232]) + 9263] = 65;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9232]) + 9263] = 66;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9232]) + 9263] = 67;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9233]) + 9263] = 68;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9233]) + 9263] = 69;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9233]) + 9263] = 70;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9233]) + 9263] = 71;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9234]) + 9263] = 72;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9238]) + 9263] = 73;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9219]) + 9263] = 74;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9224]) + 9263] = 75;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9235]) + 9263] = 77;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9235]) + 9263] = 78;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9236]) + 9263] = 79;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9236]) + 9263] = 80;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9237]) + 9263] = 81;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9237]) + 9263] = 82;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9236]) + 9263] = 83;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9236]) + 9263] = 85;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9234]) + 9263] = 86;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9241]) + 9263] = 88;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9241]) + 9263] = 89;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9240]) + 9263] = 90;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9225]) + 9263] = 91;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9237]) + 9263] = 93;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9221]) + 9263] = 95;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9214]) + 9263] = 96;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9214]) + 9263] = 98;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9225]) + 9263] = 101;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9224]) + 9263] = 102;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9238]) + 9263] = 103;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9217]) + 9263] = 104;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9223]) + 9263] = 105;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9219]) + 9263] = 106;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9237]) + 9263] = 107;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9222]) + 9263] = 112;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9219]) + 9263] = 115;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9238]) + 9263] = 116;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9218]) + 9263] = 117;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9216]) + 9263] = 119;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9216]) + 9263] = 120;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9216]) + 9263] = 121;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9215]) + 9263] = 122;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9216]) + 9263] = 123;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9238]) + 9263] = 124;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9239]) + 9263] = 125;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9222]) + 9263] = 126;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9223]) + 9263] = 127;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9218]) + 9263] = 130;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9222]) + 9263] = 131;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9221]) + 9263] = 132;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9222]) + 9263] = 133;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9240]) + 9263] = 134;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9240]) + 9263] = 135;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9240]) + 9263] = 136;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9239]) + 9263] = 137;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9219]) + 9263] = 138;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9214]) + 9263] = 139;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9215]) + 9263] = 141;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9215]) + 9263] = 142;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9215]) + 9263] = 143;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9218]) + 9263] = 144;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9220]) + 9263] = 145;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9223]) + 9263] = 146;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9217]) + 9263] = 147;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9213]) + 9263] = 149;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9217]) + 9263] = 150;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9214]) + 9263] = 152;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9224]) + 9263] = 154;
  result = (int *)off_C00E4230;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9218]) + 9263] = 165;
  return result;
}
int *sub_C019BA10()
{
  int *result; 

  (*off_C00E4230)[BYTE2((*off_C00E4230)[9251]) + 9263] = 1;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9251]) + 9263] = 2;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9252]) + 9263] = 3;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9252]) + 9263] = 4;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9250]) + 9263] = 20;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9250]) + 9263] = 21;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9212]) + 9263] = 22;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9212]) + 9263] = 23;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9252]) + 9263] = 27;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9252]) + 9263] = 28;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9253]) + 9263] = 29;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9253]) + 9263] = 30;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9253]) + 9263] = 31;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9253]) + 9263] = 32;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9254]) + 9263] = 33;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9254]) + 9263] = 34;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9249]) + 9263] = 35;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9249]) + 9263] = 36;
  (*off_C00E4230)[BYTE2((*off_C00E4230)[9250]) + 9263] = 108;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9250]) + 9263] = 109;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9251]) + 9263] = 110;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9251]) + 9263] = 111;
  (*off_C00E4230)[BYTE1((*off_C00E4230)[9213]) + 9263] = 148;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9213]) + 9263] = 151;
  (*off_C00E4230)[HIBYTE((*off_C00E4230)[9249]) + 9263] = 163;
  result = (int *)off_C00E4230;
  (*off_C00E4230)[LOBYTE((*off_C00E4230)[9213]) + 9263] = 164;
  return result;
}
int sub_C019BD10()
{
  sub_C019A7B0(18, 0);
  sub_C019A7B0(20, 0);
  sub_C019A7B0(22, 0);
  sub_C019A7B0(24, 0);
  sub_C019A7B0(26, 0);
  sub_C019A7B0(28, 0);
  sub_C019A7B0(30, 0);
  sub_C019A680(BYTE2((*off_C00E4230)[9225]), 0);
  sub_C019A680(HIBYTE((*off_C00E4230)[9225]), 2048);
  sub_C019A680(LOBYTE((*off_C00E4230)[9226]), 0);
  sub_C019A680(BYTE1((*off_C00E4230)[9226]), 0);
  sub_C019A680(BYTE2((*off_C00E4230)[9226]), 0);
  sub_C019A680(HIBYTE((*off_C00E4230)[9226]), 0);
  sub_C019A680(LOBYTE((*off_C00E4230)[9227]), 0);
  sub_C019A680(BYTE1((*off_C00E4230)[9227]), 0);
  sub_C019A680(BYTE2((*off_C00E4230)[9227]), 0);
  sub_C019A680(HIBYTE((*off_C00E4230)[9227]), 0);
  sub_C019A680(LOBYTE((*off_C00E4230)[9228]), 0);
  sub_C019A680(BYTE1((*off_C00E4230)[9228]), 2048);
  sub_C019A680(BYTE2((*off_C00E4230)[9228]), 0);
  sub_C019A680(HIBYTE((*off_C00E4230)[9228]), 0);
  sub_C019A680(LOBYTE((*off_C00E4230)[9229]), 0);
  sub_C019A680(BYTE1((*off_C00E4230)[9229]), 0);
  sub_C019A680(BYTE2((*off_C00E4230)[9229]), 0);
  sub_C019A680(HIBYTE((*off_C00E4230)[9229]), 0);
  sub_C019A680(LOBYTE((*off_C00E4230)[9230]), 0);
  sub_C019A680(BYTE1((*off_C00E4230)[9230]), 0);
  sub_C019A680(BYTE2((*off_C00E4230)[9230]), -16384);
  sub_C019A680(HIBYTE((*off_C00E4230)[9230]), 0);
  sub_C019A680(LOBYTE((*off_C00E4230)[9231]), 0);
  sub_C019A680(BYTE1((*off_C00E4230)[9231]), 0);
  sub_C019A680(BYTE2((*off_C00E4230)[9231]), 0);
  sub_C019A680(HIBYTE((*off_C00E4230)[9231]), 4096);
  sub_C019A680(LOBYTE((*off_C00E4230)[9232]), 0);
  sub_C019A680(BYTE1((*off_C00E4230)[9232]), 0);
  sub_C019A680(BYTE2((*off_C00E4230)[9232]), 0);
  sub_C019A680(HIBYTE((*off_C00E4230)[9232]), 0);
  sub_C019A680(LOBYTE((*off_C00E4230)[9233]), 2048);
  sub_C019A680(BYTE1((*off_C00E4230)[9233]), 0);
  sub_C019A680(BYTE2((*off_C00E4230)[9233]), 0);
  sub_C019A680(HIBYTE((*off_C00E4230)[9233]), 0);
  return sub_C019A680(LOBYTE((*off_C00E4230)[9234]), 0);
}
int sub_C019C1A0()
{
  sub_C019A590(LOBYTE((*off_C00E4230)[9212]), 2304);
  sub_C019A590(BYTE1((*off_C00E4230)[9212]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9212]), 2304);
  sub_C019A590(HIBYTE((*off_C00E4230)[9212]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9213]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9213]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9213]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9213]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9214]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9214]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9214]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9214]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9215]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9215]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9215]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9215]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9216]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9216]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9216]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9216]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9217]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9217]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9217]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9217]), 98);
  sub_C019A590(LOBYTE((*off_C00E4230)[9218]), 0x7FFF);
  sub_C019A590(BYTE1((*off_C00E4230)[9218]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9218]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9218]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9219]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9219]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9219]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9219]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9220]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9220]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9220]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9220]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9221]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9221]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9221]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9221]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9222]), 0x7FFF);
  sub_C019A590(BYTE1((*off_C00E4230)[9222]), 0x7FFF);
  sub_C019A590(BYTE2((*off_C00E4230)[9222]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9222]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9223]), 0x7FFF);
  sub_C019A590(BYTE1((*off_C00E4230)[9223]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9223]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9223]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9224]), 2048);
  sub_C019A590(BYTE1((*off_C00E4230)[9224]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9224]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9224]), 0x7FFF);
  sub_C019A590(LOBYTE((*off_C00E4230)[9225]), 3);
  sub_C019A590(BYTE1((*off_C00E4230)[9225]), 32764);
  sub_C019A590(BYTE2((*off_C00E4230)[9254]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9234]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9254]), 3276);
  sub_C019A590(LOBYTE((*off_C00E4230)[9255]), 0x7FFF);
  sub_C019A590(BYTE1((*off_C00E4230)[9255]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9255]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9255]), 3276);
  sub_C019A590(BYTE2((*off_C00E4230)[9234]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9234]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9235]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9235]), 0x7FFF);
  sub_C019A590(BYTE2((*off_C00E4230)[9235]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9235]), 29491);
  sub_C019A590(LOBYTE((*off_C00E4230)[9236]), 29491);
  sub_C019A590(BYTE1((*off_C00E4230)[9236]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9236]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9236]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9237]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9237]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9237]), 32);
  sub_C019A590(HIBYTE((*off_C00E4230)[9237]), 32);
  sub_C019A590(LOBYTE((*off_C00E4230)[9238]), 0x7FFF);
  sub_C019A590(BYTE1((*off_C00E4230)[9238]), 4096);
  sub_C019A590(BYTE2((*off_C00E4230)[9238]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9238]), 0x7FFF);
  sub_C019A590(LOBYTE((*off_C00E4230)[9239]), 0x2000);
  sub_C019A590(BYTE1((*off_C00E4230)[9239]), 29551);
  sub_C019A590(BYTE2((*off_C00E4230)[9239]), 23353);
  sub_C019A590(LOBYTE((*off_C00E4230)[9256]), 32);
  sub_C019A590(BYTE1((*off_C00E4230)[9256]), 32);
  sub_C019A590(BYTE2((*off_C00E4230)[9256]), 32);
  sub_C019A590(HIBYTE((*off_C00E4230)[9256]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9257]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9239]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9240]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9240]), 0x7FFF);
  sub_C019A590(BYTE2((*off_C00E4230)[9240]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9240]), 32);
  sub_C019A590(LOBYTE((*off_C00E4230)[9241]), 0);
  return sub_C019A590(BYTE1((*off_C00E4230)[9241]), 0x4000);
}
int sub_C019CCB0()
{
  uint8_t v1; 
  int16_t v2[4]; 
  int v3; 
  int16_t v4[4]; 
  int v5; 
  int16_t v6[4]; 
  int v7; 
  int16_t v8[4]; 
  int v9; 
  int16_t v10[4]; 
  int v11; 
  int16_t v12[4]; 
  int v13; 
  int16_t v14[4]; 
  int v15; 
  int16_t v16[4]; 

  sub_C019A590(LOBYTE((*off_C00E4230)[9212]), 2304);
  sub_C019A590(BYTE1((*off_C00E4230)[9212]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9212]), 2304);
  sub_C019A590(HIBYTE((*off_C00E4230)[9212]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9213]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9213]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9213]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9213]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9214]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9214]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9214]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9214]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9215]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9215]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9215]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9215]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9216]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9216]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9216]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9216]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9217]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9217]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9217]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9217]), 98);
  sub_C019A590(LOBYTE((*off_C00E4230)[9218]), 0x7FFF);
  sub_C019A590(BYTE1((*off_C00E4230)[9218]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9218]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9218]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9219]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9219]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9219]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9219]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9220]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9220]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9220]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9220]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9221]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9221]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9221]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9221]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9222]), 0x7FFF);
  sub_C019A590(BYTE1((*off_C00E4230)[9222]), 0x7FFF);
  sub_C019A590(BYTE2((*off_C00E4230)[9222]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9222]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9223]), 0x7FFF);
  sub_C019A590(BYTE1((*off_C00E4230)[9223]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9223]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9223]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9224]), 2048);
  sub_C019A590(BYTE1((*off_C00E4230)[9224]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9224]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9224]), 0x7FFF);
  sub_C019A590(LOBYTE((*off_C00E4230)[9225]), 3);
  sub_C019A590(BYTE1((*off_C00E4230)[9225]), 32764);
  sub_C019A590(BYTE2((*off_C00E4230)[9254]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9234]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9254]), 3276);
  sub_C019A590(LOBYTE((*off_C00E4230)[9255]), 0x7FFF);
  sub_C019A590(BYTE1((*off_C00E4230)[9255]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9255]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9255]), 3276);
  sub_C019A590(BYTE2((*off_C00E4230)[9234]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9234]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9235]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9235]), 0x7FFF);
  sub_C019A590(BYTE2((*off_C00E4230)[9235]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9235]), 29491);
  sub_C019A590(LOBYTE((*off_C00E4230)[9236]), 29491);
  sub_C019A590(BYTE1((*off_C00E4230)[9236]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9236]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9236]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9237]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9237]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9237]), 32);
  sub_C019A590(HIBYTE((*off_C00E4230)[9237]), 32);
  sub_C019A590(LOBYTE((*off_C00E4230)[9238]), 0x7FFF);
  sub_C019A590(BYTE1((*off_C00E4230)[9238]), 4096);
  sub_C019A590(BYTE2((*off_C00E4230)[9238]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9238]), 0x7FFF);
  sub_C019A590(LOBYTE((*off_C00E4230)[9239]), 0x2000);
  sub_C019A590(BYTE1((*off_C00E4230)[9239]), 29551);
  sub_C019A590(BYTE2((*off_C00E4230)[9239]), 23353);
  sub_C019A590(HIBYTE((*off_C00E4230)[9239]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9240]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9240]), 0x7FFF);
  sub_C019A590(BYTE2((*off_C00E4230)[9240]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9240]), 32);
  sub_C019A590(LOBYTE((*off_C00E4230)[9241]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9241]), 0x4000);
  LOBYTE(v15) = (*off_C00E4230)[9242];
  v16[0] = 16;
  v16[1] = 1;
  v16[2] = 1023;
  v16[3] = 22528;
  sub_C019A6C0(v15, v16);
  LOBYTE(v13) = (*off_C00E4230)[9243];
  v14[0] = 16;
  v14[1] = 1;
  v14[2] = 1023;
  v14[3] = 23552;
  sub_C019A6C0(v13, v14);
  LOBYTE(v11) = (*off_C00E4230)[9244];
  v12[0] = 16;
  v12[1] = 1;
  v12[2] = 1023;
  v12[3] = 24576;
  sub_C019A6C0(v11, v12);
  LOBYTE(v9) = (*off_C00E4230)[9245];
  v10[0] = 16;
  v10[1] = 1;
  v10[2] = 1023;
  v10[3] = 25600;
  sub_C019A6C0(v9, v10);
  LOBYTE(v7) = (*off_C00E4230)[9246];
  v8[0] = 16;
  v8[1] = 1;
  v8[2] = 1023;
  v8[3] = 26624;
  sub_C019A6C0(v7, v8);
  LOBYTE(v5) = (*off_C00E4230)[9247];
  v6[0] = 16;
  v6[1] = 1;
  v6[2] = 1023;
  v6[3] = 27648;
  sub_C019A6C0(v5, v6);
  LOBYTE(v3) = (*off_C00E4230)[9248];
  v4[0] = 16;
  v4[1] = 1;
  v4[2] = 1023;
  v4[3] = 28672;
  sub_C019A6C0(v3, v4);
  v1 = (*off_C00E4230)[9249];
  v2[0] = 16;
  v2[1] = 1;
  v2[2] = 1023;
  v2[3] = 29696;
  sub_C019A6C0(v1, v2);
  sub_C019A590(BYTE1((*off_C00E4230)[9249]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9249]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9249]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9250]), 3276);
  sub_C019A590(BYTE1((*off_C00E4230)[9250]), 3276);
  sub_C019A590(BYTE2((*off_C00E4230)[9250]), 327);
  sub_C019A590(HIBYTE((*off_C00E4230)[9250]), 327);
  sub_C019A590(LOBYTE((*off_C00E4230)[9251]), 327);
  sub_C019A590(BYTE1((*off_C00E4230)[9251]), 327);
  sub_C019A590(BYTE2((*off_C00E4230)[9251]), 0x2000);
  sub_C019A590(HIBYTE((*off_C00E4230)[9251]), 0x2000);
  sub_C019A590(LOBYTE((*off_C00E4230)[9252]), 0x2000);
  sub_C019A590(BYTE1((*off_C00E4230)[9252]), 0x2000);
  sub_C019A590(BYTE2((*off_C00E4230)[9252]), 29491);
  sub_C019A590(HIBYTE((*off_C00E4230)[9252]), 29491);
  sub_C019A590(LOBYTE((*off_C00E4230)[9253]), 29491);
  sub_C019A590(BYTE1((*off_C00E4230)[9253]), 29491);
  sub_C019A590(BYTE2((*off_C00E4230)[9253]), 29491);
  sub_C019A590(HIBYTE((*off_C00E4230)[9253]), 29491);
  sub_C019A590(LOBYTE((*off_C00E4230)[9254]), 29491);
  return sub_C019A590(BYTE1((*off_C00E4230)[9254]), 29491);
}
int sub_C019DB80()
{
  sub_C019A590(LOBYTE((*off_C00E4230)[9212]), 2304);
  sub_C019A590(BYTE1((*off_C00E4230)[9212]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9212]), 2304);
  sub_C019A590(HIBYTE((*off_C00E4230)[9212]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9213]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9213]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9213]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9213]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9214]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9214]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9214]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9214]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9215]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9215]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9215]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9215]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9216]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9216]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9216]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9216]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9217]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9217]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9217]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9217]), 98);
  sub_C019A590(LOBYTE((*off_C00E4230)[9218]), 0x7FFF);
  sub_C019A590(BYTE1((*off_C00E4230)[9257]), 4096);
  sub_C019A590(BYTE2((*off_C00E4230)[9257]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9257]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9258]), 13);
  sub_C019A590(BYTE1((*off_C00E4230)[9258]), 0x7FFF);
  sub_C019A590(BYTE2((*off_C00E4230)[9258]), -4096);
  sub_C019A590(HIBYTE((*off_C00E4230)[9258]), 3276);
  sub_C019A590(BYTE1((*off_C00E4230)[9218]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9218]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9218]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9219]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9219]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9219]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9219]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9220]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9220]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9220]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9220]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9221]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9221]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9221]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9221]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9222]), 0x7FFF);
  sub_C019A590(BYTE1((*off_C00E4230)[9222]), 0x7FFF);
  sub_C019A590(BYTE2((*off_C00E4230)[9222]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9222]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9223]), 0x7FFF);
  sub_C019A590(BYTE1((*off_C00E4230)[9223]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9223]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9223]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9224]), 2048);
  sub_C019A590(BYTE1((*off_C00E4230)[9224]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9224]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9224]), 0x7FFF);
  sub_C019A590(LOBYTE((*off_C00E4230)[9225]), 3);
  sub_C019A590(BYTE1((*off_C00E4230)[9225]), 32764);
  sub_C019A590(BYTE2((*off_C00E4230)[9254]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9234]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9254]), 3276);
  sub_C019A590(LOBYTE((*off_C00E4230)[9255]), 0x7FFF);
  sub_C019A590(BYTE1((*off_C00E4230)[9255]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9255]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9255]), 3276);
  sub_C019A590(BYTE2((*off_C00E4230)[9234]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9234]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9235]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9235]), 0x7FFF);
  sub_C019A590(BYTE2((*off_C00E4230)[9235]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9235]), 29491);
  sub_C019A590(LOBYTE((*off_C00E4230)[9236]), 29491);
  sub_C019A590(BYTE1((*off_C00E4230)[9236]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9236]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9236]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9237]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9237]), 0);
  sub_C019A590(BYTE2((*off_C00E4230)[9237]), 32);
  sub_C019A590(HIBYTE((*off_C00E4230)[9237]), 32);
  sub_C019A590(LOBYTE((*off_C00E4230)[9238]), 0x7FFF);
  sub_C019A590(BYTE1((*off_C00E4230)[9238]), 4096);
  sub_C019A590(BYTE2((*off_C00E4230)[9238]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9238]), 0x7FFF);
  sub_C019A590(LOBYTE((*off_C00E4230)[9239]), 0x2000);
  sub_C019A590(BYTE1((*off_C00E4230)[9239]), 29551);
  sub_C019A590(BYTE2((*off_C00E4230)[9239]), 23353);
  sub_C019A590(LOBYTE((*off_C00E4230)[9256]), 32);
  sub_C019A590(BYTE1((*off_C00E4230)[9256]), 32);
  sub_C019A590(BYTE2((*off_C00E4230)[9256]), 32);
  sub_C019A590(HIBYTE((*off_C00E4230)[9256]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9257]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9239]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9240]), 0);
  sub_C019A590(BYTE1((*off_C00E4230)[9240]), 0x7FFF);
  sub_C019A590(BYTE2((*off_C00E4230)[9240]), 0x7FFF);
  sub_C019A590(HIBYTE((*off_C00E4230)[9240]), 32);
  sub_C019A590(LOBYTE((*off_C00E4230)[9241]), 0);
  return sub_C019A590(BYTE1((*off_C00E4230)[9241]), 0x4000);
}
int sub_C019E770()
{
  int result; 

  if ( off_C00E4230 == NULL || off_C00E4230 == (int (*)[16384])dword_C0095F10 )
    return sub_C01AA4FC();
  return result;
}
int sub_C019E7A0()
{
  int result; 

  if ( off_C00E4230 == NULL || off_C00E4230 == (int (*)[16384])dword_C0095F10 )
    return sub_C01A8B18();
  return result;
}
void sub_C019E7D0()
{
  ;
}
void sub_C019E7E0()
{
  ;
}
int sub_C019E7F0(int a1, uint8_t a2, uint8_t a3, ...)
{
  int result; 

  if ( BYTE1((*off_C00E4230)[9234]) == a2 )
  {
    result = a3 - 61;
    switch ( a3 )
    {
      case 0x3Du:
        result = sub_C01A9504((*off_C00E4230)[0], 6);
        break;
      case 0x3Eu:
        result = sub_C01A9504((*off_C00E4230)[0], 4);
        break;
      case 0x3Fu:
        result = sub_C01A9504((*off_C00E4230)[0], 1);
        break;
      case 0x40u:
      case 0x41u:
      case 0x42u:
      case 0x43u:
      case 0x44u:
      case 0x45u:
      case 0x46u:
      case 0x47u:
      case 0x48u:
      case 0x49u:
      case 0x4Au:
      case 0x4Bu:
      case 0x4Cu:
      case 0x4Du:
      case 0x4Eu:
      case 0x4Fu:
      case 0x50u:
      case 0x51u:
      case 0x52u:
      case 0x53u:
      case 0x54u:
      case 0x55u:
      case 0x56u:
      case 0x57u:
      case 0x58u:
      case 0x59u:
      case 0x5Au:
      case 0x5Bu:
      case 0x5Cu:
      case 0x5Du:
      case 0x5Eu:
      case 0x5Fu:
      case 0x60u:
      case 0x61u:
      case 0x62u:
      case 0x63u:
      case 0x64u:
      case 0x65u:
      case 0x66u:
      case 0x67u:
      case 0x68u:
      case 0x69u:
      case 0x6Au:
      case 0x6Bu:
      case 0x6Cu:
      case 0x6Du:
      case 0x6Eu:
      case 0x6Fu:
      case 0x70u:
      case 0x71u:
      case 0x72u:
      case 0x73u:
      case 0x74u:
      case 0x75u:
      case 0x76u:
      case 0x77u:
      case 0x78u:
      case 0x79u:
      case 0x7Au:
      case 0x7Bu:
      case 0x7Cu:
      case 0x7Du:
      case 0x7Eu:
      case 0x7Fu:
      case 0x80u:
      case 0x81u:
      case 0x82u:
      case 0x83u:
      case 0x84u:
      case 0x85u:
      case 0x86u:
      case 0x87u:
      case 0x88u:
      case 0x89u:
      case 0x8Au:
      case 0x8Bu:
      case 0x8Cu:
      case 0x8Du:
      case 0x8Eu:
      case 0x8Fu:
      case 0x90u:
      case 0x91u:
      case 0x92u:
      case 0x93u:
      case 0x94u:
      case 0x95u:
      case 0x96u:
      case 0x97u:
      case 0x98u:
      case 0x99u:
      case 0x9Au:
      case 0x9Bu:
      case 0x9Cu:
        return result;
      case 0x9Du:
        result = sub_C01A9504((*off_C00E4230)[0], 5);
        break;
      case 0x9Eu:
        result = sub_C01A9504((*off_C00E4230)[0], 3);
        break;
      case 0x9Fu:
        result = sub_C01A9504((*off_C00E4230)[0], 2);
        break;
      default:
        result = a3;
        break;
    }
  }
  else
  {
    result = a2;
    if ( BYTE2((*off_C00E4230)[9254]) == a2 )
    {
      result = a3 - 61;
      switch ( a3 )
      {
        case 0x3Du:
          result = sub_C01A95AC((*off_C00E4230)[0], 6);
          break;
        case 0x3Eu:
          result = sub_C01A95AC((*off_C00E4230)[0], 4);
          break;
        case 0x3Fu:
          result = sub_C01A95AC((*off_C00E4230)[0], 1);
          break;
        case 0x40u:
        case 0x41u:
        case 0x42u:
        case 0x43u:
        case 0x44u:
        case 0x45u:
        case 0x46u:
        case 0x47u:
        case 0x48u:
        case 0x49u:
        case 0x4Au:
        case 0x4Bu:
        case 0x4Cu:
        case 0x4Du:
        case 0x4Eu:
        case 0x4Fu:
        case 0x50u:
        case 0x51u:
        case 0x52u:
        case 0x53u:
        case 0x54u:
        case 0x55u:
        case 0x56u:
        case 0x57u:
        case 0x58u:
        case 0x59u:
        case 0x5Au:
        case 0x5Bu:
        case 0x5Cu:
        case 0x5Du:
        case 0x5Eu:
        case 0x5Fu:
        case 0x60u:
        case 0x61u:
        case 0x62u:
        case 0x63u:
        case 0x64u:
        case 0x65u:
        case 0x66u:
        case 0x67u:
        case 0x68u:
        case 0x69u:
        case 0x6Au:
        case 0x6Bu:
        case 0x6Cu:
        case 0x6Du:
        case 0x6Eu:
        case 0x6Fu:
        case 0x70u:
        case 0x71u:
        case 0x72u:
        case 0x73u:
        case 0x74u:
        case 0x75u:
        case 0x76u:
        case 0x77u:
        case 0x78u:
        case 0x79u:
        case 0x7Au:
        case 0x7Bu:
        case 0x7Cu:
        case 0x7Du:
        case 0x7Eu:
        case 0x7Fu:
        case 0x80u:
        case 0x81u:
        case 0x82u:
        case 0x83u:
        case 0x84u:
        case 0x85u:
        case 0x86u:
        case 0x87u:
        case 0x88u:
        case 0x89u:
        case 0x8Au:
        case 0x8Bu:
        case 0x8Cu:
        case 0x8Du:
        case 0x8Eu:
        case 0x8Fu:
        case 0x90u:
        case 0x91u:
        case 0x92u:
        case 0x93u:
        case 0x94u:
        case 0x95u:
        case 0x96u:
        case 0x97u:
        case 0x98u:
        case 0x99u:
        case 0x9Au:
        case 0x9Bu:
        case 0x9Cu:
          return result;
        case 0x9Du:
          result = sub_C01A95AC((*off_C00E4230)[0], 5);
          break;
        case 0x9Eu:
          result = sub_C01A95AC((*off_C00E4230)[0], 3);
          break;
        case 0x9Fu:
          result = sub_C01A95AC((*off_C00E4230)[0], 2);
          break;
        default:
          result = a3;
          break;
      }
    }
  }
  return result;
}
void sub_C019EAB0()
{
  ;
}
void sub_C019EAC0()
{
  ;
}
int sub_C019EAD0()
{
  int result; 

  if ( off_C00E4230 == NULL || off_C00E4230 == (int (*)[16384])dword_C0095F10 )
    return sub_C01AA590();
  return result;
}
int sub_C019EB00()
{
  char *v0; 

  memcpy((char *)&(*off_C00E4230)[9115] + 2, dword_C00F3288, 104);
  v0 = (char *)&(*off_C00E4230)[9141] + 2;
  memcpy((char *)&(*off_C00E4230)[9141] + 2, dword_C00F32F0, 160);
  v0 += 160;
  *(uint16_t *)v0 = ((uint32_t*)&dword_C00F3388)[2];
  v0[2] = BYTE2(((uint32_t*)&dword_C00F3388)[2]);
  memcpy((char *)&(*off_C00E4230)[9182] + 1, dword_C00F3398, 112);

  return 0;
}
int sub_C019EB60()
{
  char *v0; 

  v0 = (char *)&(*off_C00E4230)[5969] + 1;
  memcpy((char *)&(*off_C00E4230)[5969] + 1, unk_C00F40C8, 1384);
  v0 += 1384;
  *(uint16_t *)v0 = ((uint32_t*)&dword_C00F4358)[182];
  v0[2] = BYTE2(((uint32_t*)&dword_C00F4358)[182]);

  return 0;
}
char sub_C019EB90()
{
  int v0; 
  int v1; 
  int v3; 

  v0 = SBYTE2((*off_C00E4230)[5877]);
  if ( v0 == 2 )
  {
    v3 = (*off_C00E4230)[9109] - (*off_C00E4230)[9112];
    if ( v3 <= 0 )
      v1 = (v3 * *((int16_t *)&(*off_C00E4230)[9110] + SHIWORD((*off_C00E4230)[9114]))) >> 16;
    else
      v1 = (v3 * *((int16_t *)&(*off_C00E4230)[9110] + SHIWORD((*off_C00E4230)[9114]))) >> 14;
    (*off_C00E4230)[9112] += v1;
    if ( (unsigned int)SHIWORD((*off_C00E4230)[9114]) < 2 )
    {
      if ( SHIWORD((*off_C00E4230)[9113]) <= 0 )
      {
        ++HIWORD((*off_C00E4230)[9114]);
        HIWORD((*off_C00E4230)[9113]) = 2 * LOWORD((*off_C00E4230)[9114]);
      }
      else
      {
        --HIWORD((*off_C00E4230)[9113]);
      }
    }
    LOBYTE(v0) = (uint8_t)off_C00E4230;
    if ( BYTE1((*off_C00E4230)[9112]) != LOBYTE((*off_C00E4230)[9113]) )
    {
      LOBYTE((*off_C00E4230)[9113]) = BYTE1((*off_C00E4230)[9112]);
      LOBYTE(v0) = (*off_C00E4230)[9113];
      HIBYTE((*off_C00E4230)[5888]) = v0;
    }
  }
  return v0;
}
int sub_C019ED10(uint8_t a1)
{
  int v1; 
  int v2; 
  int result; 
  int v4; 
  int16_t v5; 
  int16_t v6; 
  int16_t v7; 
  int16_t v8; 
  int16_t v9; 

  v9 = SBYTE1((*off_C00E4230)[5878]);
  if ( ((127 - SBYTE1((*off_C00E4230)[5878])) & 0x3FFFFFF) != 0 )
    v4 = word_C00E93B0[((-1 - SBYTE1((*off_C00E4230)[5878])) << 6) & 0x3FF] >> ((127 - SBYTE1((*off_C00E4230)[5878])) << 6 >> 10);
  else
    v4 = 0x7FFF;
  LOWORD((*off_C00E4230)[9114]) = v4 >> 6;
  HIWORD((*off_C00E4230)[9113]) = (*off_C00E4230)[9114];
  if ( v9 << 6 == -6144 )
    LOWORD((*off_C00E4230)[9110]) = 0x7FFF;
  else
    LOWORD((*off_C00E4230)[9110]) = word_C00E93B0[(v9 << 6) & 0x3FF] >> (((v9 << 6) + 6144) >> 10);
  if ( v9 << 6 == -1024 )
    HIWORD((*off_C00E4230)[9110]) = 0x7FFF;
  else
    HIWORD((*off_C00E4230)[9110]) = word_C00E93B0[(v9 << 6) & 0x3FF] >> (((v9 << 6) + 1024) >> 10);
  if ( 16 * v9 == -1024 )
    LOWORD((*off_C00E4230)[9111]) = 0x7FFF;
  else
    LOWORD((*off_C00E4230)[9111]) = word_C00E93B0[(16 * v9) & 0x3FF] >> ((16 * v9 + 1024) >> 10);
  HIWORD((*off_C00E4230)[9111]) = 10000;
  (*off_C00E4230)[9112] = 258 * a1;
  HIWORD((*off_C00E4230)[9114]) = 0;
  v7 = SLOBYTE((*off_C00E4230)[5879]);
  HIWORD(v1) = HIWORD(off_C00E4230);
  v5 = SBYTE1((*off_C00E4230)[5879]);
  LOWORD(v1) = a1;
  LOBYTE((*off_C00E4230)[9115]) = sub_C019F0A0(v7, v5, v1);
  v8 = SBYTE2((*off_C00E4230)[5878]);
  HIWORD(v2) = HIWORD(off_C00E4230);
  v6 = SHIBYTE((*off_C00E4230)[5878]);
  LOWORD(v2) = a1;
  result = sub_C019F0A0(v8, v6, v2);
  BYTE1((*off_C00E4230)[9115]) = result;
  return result;
}
int *sub_C019EFA0(uint8_t a1, ...)
{
  int *result; 

  result = (int *)off_C00E4230;
  (*off_C00E4230)[9109] = 258
                        * (BYTE1((*off_C00E4230)[9115])
                         + a1 * (LOBYTE((*off_C00E4230)[9115]) - BYTE1((*off_C00E4230)[9115])) / 127);
  return result;
}
int sub_C019F040(uint8_t a1)
{
  int v1; 
  int16_t v3; 
  int16_t v4; 

  v4 = SHIBYTE((*off_C00E4230)[5877]);
  HIWORD(v1) = HIWORD(off_C00E4230);
  v3 = SLOBYTE((*off_C00E4230)[5878]);
  LOWORD(v1) = a1;
  return sub_C019F0A0(v4, v3, v1);
}
char sub_C019F0A0(int16_t a1, int16_t a2, int16_t a3)
{
  int16_t v4; 

  v4 = a1 * a3 / 64 + 2 * a2 - 128;
  if ( v4 > 0 )
  {
    if ( v4 >= 128 )
      LOBYTE(v4) = 127;
  }
  else
  {
    LOBYTE(v4) = 0;
  }
  return v4;
}
int *sub_C019F110()
{
  int *result; 

  result = (int *)off_C00E4230;
  BYTE2((*off_C00E4230)[5959]) = 1;
  return result;
}
int16_t sub_C019F130(char a1, int16_t a2)
{
  int16_t v3; 

  v3 = -1;
  switch ( a1 )
  {
    case 0:
      if ( (unsigned int)a2 >= 0x1C )
      {
        if ( a2 == 126 )
          v3 = 28;
      }
      else
      {
        v3 = a2;
      }
      break;
    case 2:
      if ( (unsigned int)a2 > 0xD )
      {
        if ( a2 < 16 || a2 > 21 )
        {
          if ( a2 < 32 || a2 > 46 )
          {
            if ( a2 < 48 || a2 > 53 )
            {
              if ( a2 < 64 || a2 > 96 )
              {
                if ( a2 >= 112 && a2 <= 117 )
                  v3 = a2 - 38;
              }
              else
              {
                v3 = a2 - 23;
              }
            }
            else
            {
              v3 = a2 - 13;
            }
          }
          else
          {
            v3 = a2 - 12;
          }
        }
        else
        {
          v3 = a2 - 2;
        }
      }
      else
      {
        v3 = a2;
      }
      break;
    case 3:
      if ( (unsigned int)a2 > 0x11 )
      {
        if ( a2 >= 32 && a2 <= 37 )
          v3 = a2 + 66;
      }
      else
      {
        v3 = a2 + 80;
      }
      break;
    case 8:
      if ( (unsigned int)a2 > 0x28 )
      {
        if ( a2 < 48 || a2 > 110 )
        {
          if ( a2 >= 112 && a2 <= 115 )
            v3 = a2 - 8;
        }
        else
        {
          v3 = a2 - 7;
        }
      }
      else
      {
        v3 = a2;
      }
      break;
    case 9:
      if ( (unsigned int)a2 <= 0x1C )
        v3 = a2;
      break;
    case 11:
      if ( (unsigned int)a2 <= 0x11 )
        v3 = a2;
      break;
    case 16:
      if ( (unsigned int)a2 <= 0xE )
        v3 = a2;
      break;
    case 32:
      if ( (unsigned int)a2 <= 0x56A )
        v3 = a2;
      break;
    default:
      return v3;
  }
  return v3;
}
int16_t sub_C019F4A0(int16_t a1)
{
  int16_t v2; 

  switch ( a1 )
  {
    case 1:
    case 2:
    case 3:
      v2 = 1;
      break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
      v2 = 2;
      break;
    case 20:
      v2 = 4;
      break;
    default:
      v2 = 0;
      break;
  }
  return v2;
}
int16_t sub_C019F550(int16_t a1, uint8_t *a2)
{
  int16_t v3; 

  v3 = 0;
  switch ( a1 )
  {
    case 1:
      v3 = *a2 & 0x7F;
      break;
    case 2:
      v3 = (char)((*a2 & 0x3F) - (*a2 & 0x40));
      break;
    case 3:
      v3 = (char)((*a2 & 0x7F) - 64);
      break;
    case 4:
      v3 = (a2[1] & 0xF) + 16 * (*a2 & 0xF) - 128;
      break;
    case 5:
      v3 = (uint8_t)((a2[1] & 0x7F) + ((*a2 & 1) << 7));
      break;
    case 6:
      v3 = (char)((a2[1] & 0x7F) - ((*a2 & 1) << 7));
      break;
    case 7:
      v3 = (a2[1] & 0x7F) + ((*a2 & 1) << 7) - ((*a2 & 2) << 7);
      break;
    case 8:
      v3 = (a2[1] & 0x7F) + ((*a2 & 7) << 7);
      break;
    case 9:
      v3 = (a2[1] & 0x7F) + -128 * (*a2 & 4) + ((*a2 & 3) << 7);
      break;
    case 10:
      v3 = (a2[1] & 0x7F) + ((*a2 & 0x7F) << 7);
      break;
    case 11:
      v3 = (a2[1] & 0x7F) + ((*a2 & 0xF) << 7) - 1024;
      break;
    case 20:
      v3 = ((*a2 & 0xF) << 12) + (a2[3] & 0xF) + ((a2[1] & 0xF) << 8) + 16 * (a2[2] & 0xF) - 1024;
      break;
    case 21:
      v3 = sub_C01A0610(a2);
      break;
    case 22:
      v3 = sub_C01A06D0(a2);
      break;
    case 23:
      v3 = sub_C01A0790(a2);
      break;
    case 24:
      v3 = sub_C01A0910(a2);
      break;
    case 25:
      v3 = (a2[1] & 0x7F) - 64;
      break;
    case 26:
      v3 = a2[1] & 0x7F;
      break;
    default:
      return v3;
  }
  return v3;
}
char sub_C019F880(int16_t a1, int a2, uint8_t *a3)
{
  char result; 

  result = a1 - 1;
  switch ( a1 )
  {
    case 1:
    case 2:
      *a3 = a2 & 0x7F;
      result = a2 & 0x7F;
      break;
    case 3:
      result = (a2 - 64) & 0x7F;
      *a3 = result;
      break;
    case 4:
      a3[1] = a2 & 0xF;
      result = ((unsigned int)((int16_t)a2 + 128) >> 4) & 0xF;
      *a3 = result;
      break;
    case 5:
    case 6:
      a3[1] = a2 & 0x7F;
      result = (a2 & 0x80) != 0;
      *a3 = result;
      break;
    case 7:
      a3[1] = a2 & 0x7F;
      result = ((unsigned int)(int16_t)a2 >> 7) & 3;
      *a3 = result;
      break;
    case 8:
    case 9:
      a3[1] = a2 & 0x7F;
      result = ((unsigned int)(int16_t)a2 >> 7) & 7;
      *a3 = result;
      break;
    case 10:
      a3[1] = a2 & 0x7F;
      result = ((unsigned int)(int16_t)a2 >> 7) & 0x7F;
      *a3 = result;
      break;
    case 11:
      a3[1] = a2 & 0x7F;
      result = ((unsigned int)((int16_t)a2 + 1024) >> 7) & 0xF;
      *a3 = result;
      break;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
      return result;
    case 20:
      a3[3] = a2 & 0xF;
      a3[2] = ((unsigned int)((int16_t)a2 + 1024) >> 4) & 0xF;
      a3[1] = ((uint16_t)(a2 + 1024) >> 8) & 0xF;
      result = ((unsigned int)((int16_t)a2 + 1024) >> 12) & 0xF;
      *a3 = result;
      break;
    case 21:
      sub_C01A0550(a3, a2);
      result = sub_C01A0950((char *)&(*off_C00E4230)[5847] + 2);
      break;
    case 22:
      sub_C01A0580(a3, a2);
      result = sub_C01A0A40((char *)&(*off_C00E4230)[5852] + 2);
      break;
    case 23:
      sub_C01A05B0(a3, a2);
      result = sub_C01A0B50((char *)&(*off_C00E4230)[5857] + 3);
      break;
    case 24:
      sub_C01A05E0(a3, a2);
      result = sub_C01A0DD0((char *)&(*off_C00E4230)[5867] + 2);
      break;
    case 25:
      a3[1] = (a2 - 64) & 0x7F;
      *a3 = 0;
      result = (char)a3;
      break;
    case 26:
      a3[1] = a2 & 0x7F;
      result = a2 & 0x7F;
      break;
    default:
      result = a1;
      break;
  }
  return result;
}
int16_t sub_C019FB70(int16_t a1, int16_t a2)
{
  if ( word_C00F2FB8[3 * (uint8_t)byte_C00F31E8[a2]] > a1 )
    return word_C00F2FB8[3 * (uint8_t)byte_C00F31E8[a2]];
  if ( word_C00F2FBA[3 * (uint8_t)byte_C00F31E8[a2]] >= a1 )
    return a1;
  return word_C00F2FBA[3 * (uint8_t)byte_C00F31E8[a2]];
}
int16_t sub_C019FC20(int16_t a1)
{
  return sub_C019F550(
           (uint8_t)byte_C00F2FBC[6 * (uint8_t)byte_C00F31E8[a1]],
           (uint8_t *)&(*off_C00E4230)[5497] + a1);
}
char sub_C019FC70(int16_t a1, int a2)
{
  return sub_C019F880(
           (uint8_t)byte_C00F2FBC[6 * (uint8_t)byte_C00F31E8[a1]],
           a2,
           (uint8_t *)&(*off_C00E4230)[5497] + a1);
}
int16_t sub_C019FCB0(int16_t a1, uint8_t *a2)
{
  return sub_C019F550((uint8_t)byte_C00F2FBC[6 * (uint8_t)byte_C00F31E8[a1]], a2);
}
int16_t sub_C019FCF0(int16_t a1, int16_t a2)
{
  if ( word_C00F2FB8[3 * (uint8_t)byte_C00F31F8[a2]] > a1 )
    return word_C00F2FB8[3 * (uint8_t)byte_C00F31F8[a2]];
  if ( word_C00F2FBA[3 * (uint8_t)byte_C00F31F8[a2]] >= a1 )
    return a1;
  return word_C00F2FBA[3 * (uint8_t)byte_C00F31F8[a2]];
}
int16_t sub_C019FDA0(int16_t a1, uint8_t a2)
{
  return sub_C019F550(
           (uint8_t)byte_C00F2FBC[6 * (uint8_t)byte_C00F31F8[a1]],
           (uint8_t *)&(*off_C00E4230)[4941] + 110 * a2 + a1);
}
char sub_C019FE00(int16_t a1, int a2, uint8_t a3)
{
  return sub_C019F880(
           (uint8_t)byte_C00F2FBC[6 * (uint8_t)byte_C00F31F8[a1]],
           a2,
           (uint8_t *)&(*off_C00E4230)[4941] + 110 * a3 + a1);
}
int16_t sub_C019FE60(int16_t a1, uint8_t *a2)
{
  return sub_C019F550((uint8_t)byte_C00F2FBC[6 * (uint8_t)byte_C00F31F8[a1]], a2);
}
int16_t sub_C019FEA0(int16_t a1, int16_t a2)
{
  if ( word_C00F2FB8[3 * (uint8_t)byte_C00F3268[a2]] > a1 )
    return word_C00F2FB8[3 * (uint8_t)byte_C00F3268[a2]];
  if ( word_C00F2FBA[3 * (uint8_t)byte_C00F3268[a2]] >= a1 )
    return a1;
  return word_C00F2FBA[3 * (uint8_t)byte_C00F3268[a2]];
}
int16_t sub_C019FF50(int16_t a1, uint8_t a2)
{
  return sub_C019F550(
           (uint8_t)byte_C00F2FBC[6 * (uint8_t)byte_C00F3268[a1]],
           (uint8_t *)&(*off_C00E4230)[5381] + 29 * a2 + a1);
}
char sub_C019FFB0(int16_t a1, int a2, uint8_t a3)
{
  return sub_C019F880(
           (uint8_t)byte_C00F2FBC[6 * (uint8_t)byte_C00F3268[a1]],
           a2,
           (uint8_t *)&(*off_C00E4230)[5381] + 29 * a3 + a1);
}
int16_t sub_C01A0010(int16_t a1, uint8_t *a2)
{
  return sub_C019F550((uint8_t)byte_C00F2FBC[6 * (uint8_t)byte_C00F3268[a1]], a2);
}
int16_t sub_C01A0050(int16_t a1, int16_t a2)
{
  if ( word_C00F2FB8[3 * (uint8_t)((uint8_t*)&byte_C00F31C0)[a2]] > a1 )
    return word_C00F2FB8[3 * (uint8_t)((uint8_t*)&byte_C00F31C0)[a2]];
  if ( word_C00F2FBA[3 * (uint8_t)((uint8_t*)&byte_C00F31C0)[a2]] >= a1 )
    return a1;
  return word_C00F2FBA[3 * (uint8_t)((uint8_t*)&byte_C00F31C0)[a2]];
}
int16_t sub_C01A0100(int16_t a1)
{
  return sub_C019F550(
           (uint8_t)byte_C00F2FBC[6 * (uint8_t)((uint8_t*)&byte_C00F31C0)[a1]],
           (uint8_t *)&(*off_C00E4230)[5873] + a1 + 2);
}
char sub_C01A0150(int16_t a1, int a2)
{
  return sub_C019F880(
           (uint8_t)byte_C00F2FBC[6 * (uint8_t)((uint8_t*)&byte_C00F31C0)[a1]],
           a2,
           (uint8_t *)&(*off_C00E4230)[5873] + a1 + 2);
}
int16_t sub_C01A0190(int16_t a1, uint8_t *a2)
{
  return sub_C019F550((uint8_t)byte_C00F2FBC[6 * (uint8_t)((uint8_t*)&byte_C00F31C0)[a1]], a2);
}
int16_t sub_C01A01D0(int16_t a1, int16_t a2)
{
  if ( word_C00F3CF0[3 * (uint8_t)byte_C00F4638[a2]] > a1 )
    return word_C00F3CF0[3 * (uint8_t)byte_C00F4638[a2]];
  if ( word_C00F3CF2[3 * (uint8_t)byte_C00F4638[a2]] >= a1 )
    return a1;
  return word_C00F3CF2[3 * (uint8_t)byte_C00F4638[a2]];
}
int16_t sub_C01A0270(int16_t a1)
{
  return sub_C019F550(
           (uint8_t)byte_C00F3CF4[6 * (uint8_t)byte_C00F4638[a1]],
           (uint8_t *)&(*off_C00E4230)[5882] + a1 + 2);
}
char sub_C01A02C0(int16_t a1, int a2)
{
  return sub_C019F880(
           (uint8_t)byte_C00F3CF4[6 * (uint8_t)byte_C00F4638[a1]],
           a2,
           (uint8_t *)&(*off_C00E4230)[5882] + a1 + 2);
}
int16_t sub_C01A0300(int16_t a1, uint8_t *a2)
{
  return sub_C019F550((uint8_t)byte_C00F3CF4[6 * (uint8_t)byte_C00F4638[a1]], a2);
}
int16_t sub_C01A0340(int16_t a1, int16_t a2)
{
  if ( word_C00F2FB8[3 * *((uint8_t *)&(*off_C00E4230)[9115] + a2 + 2)] > a1 )
    return word_C00F2FB8[3 * *((uint8_t *)&(*off_C00E4230)[9115] + a2 + 2)];
  if ( word_C00F2FBA[3 * *((uint8_t *)&(*off_C00E4230)[9115] + a2 + 2)] >= a1 )
    return a1;
  return word_C00F2FBA[3 * *((uint8_t *)&(*off_C00E4230)[9115] + a2 + 2)];
}
int16_t sub_C01A0410(int16_t a1)
{
  return sub_C019F550(
           (uint8_t)byte_C00F2FBC[6 * *((uint8_t *)&(*off_C00E4230)[9115] + a1 + 2)],
           (uint8_t *)&(*off_C00E4230)[5847] + a1 + 2);
}
char sub_C01A0460(int16_t a1, int a2)
{
  return sub_C019F880(
           (uint8_t)byte_C00F2FBC[6 * *((uint8_t *)&(*off_C00E4230)[9115] + a1 + 2)],
           a2,
           (uint8_t *)&(*off_C00E4230)[5847] + a1 + 2);
}
int16_t sub_C01A04B0(int16_t a1, uint8_t *a2)
{
  return sub_C019F550((uint8_t)byte_C00F2FBC[6 * *((uint8_t *)&(*off_C00E4230)[9115] + a1 + 2)], a2);
}
int sub_C01A04F0()
{
  sub_C01A0950((char *)&(*off_C00E4230)[5847] + 2);
  sub_C01A0A40((char *)&(*off_C00E4230)[5852] + 2);
  sub_C01A0B50((char *)&(*off_C00E4230)[5857] + 3);
  return sub_C01A0DD0((char *)&(*off_C00E4230)[5867] + 2);
}
char sub_C01A0550(uint8_t *a1, int16_t a2)
{
  char result; 

  *a1 = byte_C00F3920[2 * a2];
  result = byte_C00F3921[2 * a2];
  a1[1] = result;
  return result;
}
char sub_C01A0580(uint8_t *a1, int16_t a2)
{
  char result; 

  *a1 = byte_C00F39C0[2 * a2];
  result = byte_C00F39C1[2 * a2];
  a1[1] = result;
  return result;
}
char sub_C01A05B0(uint8_t *a1, int16_t a2)
{
  char result; 

  *a1 = byte_C00F3A58[2 * a2];
  result = byte_C00F3A59[2 * a2];
  a1[1] = result;
  return result;
}
char sub_C01A05E0(uint8_t *a1, int16_t a2)
{
  char result; 

  *a1 = aIjl[a2];
  result = HIBYTE(aIjl[a2]);
  a1[1] = result;
  return result;
}
int16_t sub_C01A0610(uint8_t *a1)
{
  int v2; 
  uint8_t v3; 
  uint8_t v4; 

  v4 = a1[1];
  v3 = byte_C00F3940[*a1];
  v2 = *a1;
  switch ( v2 )
  {
    case 1:
    case 3:
      if ( v4 <= 1u )
        v3 += v4;
      return v3;
    case 2:
      if ( v4 <= 2u )
        v3 += v4;
      return v3;
    default:
      return v3;
  }
}
int16_t sub_C01A06D0(uint8_t *a1)
{
  uint8_t v2; 
  uint8_t v3; 

  v3 = a1[1];
  v2 = byte_C00F39D8[*a1];
  if ( *a1 >= 0x41u )
  {
    if ( *a1 <= 0x42u )
    {
      if ( v3 <= 2u )
        v2 += v3;
    }
    else if ( *a1 == 67 && v3 <= 1u )
    {
      v2 += v3;
    }
  }
  return v2;
}
int16_t sub_C01A0790(uint8_t *a1)
{
  uint8_t v2; 
  uint8_t v3; 

  v3 = a1[1];
  v2 = ((uint8_t*)&byte_C00F3AB8)[*a1];
  switch ( *a1 )
  {
    case 0u:
    case 4u:
    case 5u:
    case 6u:
    case 7u:
    case 8u:
    case 0xAu:
    case 0xBu:
    case 0x40u:
    case 0x44u:
    case 0x45u:
    case 0x46u:
    case 0x47u:
    case 0x48u:
    case 0x49u:
    case 0x4Au:
    case 0x4Bu:
    case 0x4Cu:
    case 0x4Du:
    case 0x4Eu:
    case 0x50u:
    case 0x51u:
    case 0x53u:
    case 0x54u:
      return v2;
    case 1u:
    case 3u:
    case 9u:
    case 0x43u:
    case 0x52u:
      if ( v3 <= 1u )
        v2 += v3;
      break;
    case 2u:
    case 0x14u:
    case 0x41u:
    case 0x42u:
      if ( v3 <= 2u )
        v2 += v3;
      break;
    default:
      if ( *a1 < 0x40u )
      {
        if ( BYTE1((*off_C00E4230)[5864]) != 0 )
          v2 = ((uint8_t*)&byte_C00F3AB8)[0];
        else
          v2 = byte_C00F3AF8;
      }
      break;
  }
  return v2;
}
int16_t sub_C01A0910(uint8_t *a1)
{
  return (uint8_t)byte_C00F3B40[*a1];
}
int sub_C01A0950(uint8_t *a1)
{
  int v1; 

  LOWORD(v1) = sub_C01A0610(a1);
  return sub_C01A0970(v1);
}
int sub_C01A0970(int16_t a1)
{
  int result; 
  int *v2; 
  int16_t i; 
  int *v4; 

  v4 = &(*off_C00E4230)[9116];
  if ( (unsigned int)a1 <= 0xC )
  {
    switch ( byte_C01A09F3[a1] )
    {
      case 0:
        v2 = dword_C00F3408;
        goto LABEL_9;
      case 1:
        v2 = dword_C00F3420;
        goto LABEL_9;
      case 2:
        v2 = dword_C00F3438;
        goto LABEL_9;
      case 3:
        break;
      default:
        abort();
    }
  }
  v2 = dword_C00F3408;
LABEL_9:
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 18 )
      break;
    *(uint8_t *)v4 = *(uint8_t *)v2;
    v2 = (int *)((char *)v2 + 1);
    v4 = (int *)((char *)v4 + 1);
  }
  return result;
}
int sub_C01A0A40(uint8_t *a1)
{
  int v1; 

  LOWORD(v1) = sub_C01A06D0(a1);
  return sub_C01A0A60(v1);
}
int sub_C01A0A60(int16_t a1)
{
  int result; 
  int *v2; 
  int16_t i; 
  int *v4; 

  v4 = &(*off_C00E4230)[9121];
  if ( (unsigned int)a1 <= 0xA )
  {
    switch ( byte_C01A0B03[a1] )
    {
      case 0:
        v2 = dword_C00F3450;
        goto LABEL_11;
      case 1:
        v2 = dword_C00F3468;
        goto LABEL_11;
      case 2:
        v2 = dword_C00F3480;
        goto LABEL_11;
      case 3:
        v2 = dword_C00F3498;
        goto LABEL_11;
      case 4:
        v2 = dword_C00F34B0;
        goto LABEL_11;
      case 5:
        break;
      default:
        abort();
    }
  }
  v2 = dword_C00F34C8;
LABEL_11:
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 19 )
      break;
    *(uint8_t *)v4 = *(uint8_t *)v2;
    v2 = (int *)((char *)v2 + 1);
    v4 = (int *)((char *)v4 + 1);
  }
  return result;
}
int sub_C01A0B50(uint8_t *a1)
{
  int v1; 

  LOWORD(v1) = sub_C01A0790(a1);
  return sub_C01A0B70(v1);
}
int sub_C01A0B70(int16_t a1)
{
  int result; 
  int16_t *v2; 
  int16_t i; 
  char *v4; 

  v4 = (char *)&(*off_C00E4230)[9126] + 1;
  if ( (unsigned int)a1 <= 0x2C )
  {
    switch ( byte_C01A0D63[a1] )
    {
      case 0:
        v2 = asc_C00F3510;
        goto LABEL_32;
      case 1:
        v2 = aJdihq;
        goto LABEL_32;
      case 2:
        v2 = a8888Kl;
        goto LABEL_32;
      case 3:
        v2 = a8888L;
        goto LABEL_32;
      case 4:
        v2 = a99L99k;
        goto LABEL_32;
      case 5:
        v2 = a99L;
        goto LABEL_32;
      case 6:
        v2 = aBgdiHq;
        goto LABEL_32;
      case 7:
        v2 = aGdiHq;
        goto LABEL_32;
      case 8:
        v2 = aKHq;
        goto LABEL_32;
      case 9:
        v2 = aKiKMP;
        goto LABEL_32;
      case 10:
        v2 = aKkIMP;
        goto LABEL_32;
      case 11:
        v2 = aKkkMP;
        goto LABEL_32;
      case 12:
        v2 = aKkMP;
        goto LABEL_32;
      case 13:
        v2 = aKkkMPT;
        goto LABEL_32;
      case 14:
        v2 = aKkkbMPT;
        goto LABEL_32;
      case 15:
        v2 = aKkkMP_0;
        goto LABEL_32;
      case 16:
        v2 = aKmQkON;
        goto LABEL_32;
      case 17:
        v2 = aKaqk;
        goto LABEL_32;
      case 18:
        v2 = aONMpT;
        goto LABEL_32;
      case 19:
        v2 = aMPT;
        goto LABEL_32;
      case 20:
        v2 = aKkknMP;
        goto LABEL_32;
      case 21:
        v2 = aK;
        goto LABEL_32;
      case 22:
        v2 = aPkkT;
        goto LABEL_32;
      case 23:
        v2 = aKknMP;
        goto LABEL_32;
      case 24:
        v2 = aFesckT;
        goto LABEL_32;
      case 25:
        v2 = aFerkT;
        goto LABEL_32;
      case 26:
        break;
      default:
        abort();
    }
  }
  v2 = asc_C00F3510;
LABEL_32:
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 37 )
      break;
    v4[i] = *((uint8_t *)v2 + i);
  }
  return result;
}
int sub_C01A0DD0(uint8_t *a1)
{
  int v1; 

  LOWORD(v1) = sub_C01A0910(a1);
  return sub_C01A0DF0(v1);
}
int sub_C01A0DF0(int16_t a1)
{
  int result; 
  int *v2; 
  int16_t i; 
  int *v4; 

  v4 = &(*off_C00E4230)[9136];
  switch ( a1 )
  {
    case 0:
      v2 = dword_C00F34C8;
      break;
    case 1:
    case 2:
      v2 = dword_C00F34E0;
      break;
    case 3:
      v2 = dword_C00F34F8;
      break;
    default:
      v2 = dword_C00F34C8;
      break;
  }
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 22 )
      break;
    *(uint8_t *)v4 = *(uint8_t *)v2;
    v2 = (int *)((char *)v2 + 1);
    v4 = (int *)((char *)v4 + 1);
  }
  return result;
}
int sub_C01A0EB0(int a1)
{
  sub_C01A0EF0(a1);
  sub_C01A1000(a1);
  sub_C01A1130(a1);
  return sub_C01A1410(a1);
}
int sub_C01A0EF0(uint8_t a1)
{
  int16_t v1; 
  int result; 
  int *v3; 
  int16_t i; 
  char *v5; 

  v1 = sub_C01A0610((uint8_t *)&(*off_C00E4230)[2632] + 1550 * a1 + 1);
  v5 = (char *)&(*off_C00E4230)[9158] + 1;
  if ( (unsigned int)v1 <= 0xC )
  {
    switch ( byte_C01A0FB3[v1] )
    {
      case 0:
        v3 = dword_C00F3408;
        goto LABEL_9;
      case 1:
        v3 = dword_C00F3420;
        goto LABEL_9;
      case 2:
        v3 = dword_C00F3438;
        goto LABEL_9;
      case 3:
        break;
      default:
        abort();
    }
  }
  v3 = dword_C00F3408;
LABEL_9:
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 18 )
      break;
    *v5 = *(uint8_t *)v3;
    v3 = (int *)((char *)v3 + 1);
    ++v5;
  }
  return result;
}
int sub_C01A1000(uint8_t a1)
{
  int16_t v1; 
  int result; 
  int *v3; 
  int16_t i; 
  char *v5; 

  v1 = sub_C01A06D0((uint8_t *)&(*off_C00E4230)[2637] + 1550 * a1 + 1);
  v5 = (char *)&(*off_C00E4230)[9163] + 1;
  if ( (unsigned int)v1 <= 0xA )
  {
    switch ( byte_C01A10E3[v1] )
    {
      case 0:
        v3 = dword_C00F3450;
        goto LABEL_11;
      case 1:
        v3 = dword_C00F3468;
        goto LABEL_11;
      case 2:
        v3 = dword_C00F3480;
        goto LABEL_11;
      case 3:
        v3 = dword_C00F3498;
        goto LABEL_11;
      case 4:
        v3 = dword_C00F34B0;
        goto LABEL_11;
      case 5:
        break;
      default:
        abort();
    }
  }
  v3 = dword_C00F34C8;
LABEL_11:
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 19 )
      break;
    *v5 = *(uint8_t *)v3;
    v3 = (int *)((char *)v3 + 1);
    ++v5;
  }
  return result;
}
int sub_C01A1130(uint8_t a1)
{
  int16_t v1; 
  int result; 
  int v3; 
  int16_t *v4; 
  int16_t i; 
  char *v6; 

  v1 = sub_C01A0790((uint8_t *)&(*off_C00E4230)[2642] + 1550 * a1 + 2);
  v6 = (char *)&(*off_C00E4230)[9168] + 2;
  if ( (unsigned int)v1 <= 0x2C )
  {
    switch ( byte_C01A1363[v1] )
    {
      case 0:
        v4 = asc_C00F3510;
        goto LABEL_32;
      case 1:
        v4 = aJdihq;
        goto LABEL_32;
      case 2:
        v4 = a8888Kl;
        goto LABEL_32;
      case 3:
        v4 = a8888L;
        goto LABEL_32;
      case 4:
        v4 = a99L99k;
        goto LABEL_32;
      case 5:
        v4 = a99L;
        goto LABEL_32;
      case 6:
        v4 = aBgdiHq;
        goto LABEL_32;
      case 7:
        v4 = aGdiHq;
        goto LABEL_32;
      case 8:
        v4 = aKHq;
        goto LABEL_32;
      case 9:
        v4 = aKiKMP;
        goto LABEL_32;
      case 10:
        v4 = aKkIMP;
        goto LABEL_32;
      case 11:
        v4 = aKkkMP;
        goto LABEL_32;
      case 12:
        v4 = aKkMP;
        goto LABEL_32;
      case 13:
        v4 = aKkkMPT;
        goto LABEL_32;
      case 14:
        v4 = aKkkbMPT;
        goto LABEL_32;
      case 15:
        v4 = aKkkMP_0;
        goto LABEL_32;
      case 16:
        v4 = aKmQkON;
        goto LABEL_32;
      case 17:
        v4 = aKaqk;
        goto LABEL_32;
      case 18:
        v4 = aONMpT;
        goto LABEL_32;
      case 19:
        v4 = aMPT;
        goto LABEL_32;
      case 20:
        v4 = aKkknMP;
        goto LABEL_32;
      case 21:
        v4 = aK;
        goto LABEL_32;
      case 22:
        v4 = aPkkT;
        goto LABEL_32;
      case 23:
        v4 = aKknMP;
        goto LABEL_32;
      case 24:
        v4 = aFesckT;
        goto LABEL_32;
      case 25:
        v4 = aFerkT;
        goto LABEL_32;
      case 26:
        break;
      default:
        abort();
    }
  }
  v4 = asc_C00F3510;
LABEL_32:
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 37 )
      break;
    v3 = i + 43;
    if ( v3 >= 69 && (v3 <= 70 || i == 30) )
    {
      v4 = (int16_t *)((char *)v4 + 1);
    }
    else
    {
      *v6 = *(uint8_t *)v4;
      v4 = (int16_t *)((char *)v4 + 1);
      ++v6;
    }
  }
  return result;
}
int sub_C01A1410(uint8_t a1)
{
  int16_t v1; 
  int result; 
  int v3; 
  int *v4; 
  int16_t i; 
  char *v6; 

  v1 = sub_C01A0910((uint8_t *)&(*off_C00E4230)[2651] + 1550 * a1 + 2);
  v6 = (char *)&(*off_C00E4230)[9177] + 2;
  switch ( v1 )
  {
    case 0:
      v4 = dword_C00F34C8;
      break;
    case 1:
    case 2:
      v4 = dword_C00F34E0;
      break;
    case 3:
      v4 = dword_C00F34F8;
      break;
    default:
      v4 = dword_C00F34C8;
      break;
  }
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 22 )
      break;
    v3 = i + 82;
    if ( v3 >= 93 && (v3 <= 94 || i == 15) )
    {
      v4 = (int *)((char *)v4 + 1);
    }
    else
    {
      *v6 = *(uint8_t *)v4;
      v4 = (int *)((char *)v4 + 1);
      ++v6;
    }
  }
  return result;
}
int sub_C01A1550(int a1)
{
  sub_C01A1590(a1);
  sub_C01A16F0(a1);
  sub_C01A1870(a1);
  return sub_C01A1B70(a1);
}
int sub_C01A1590(uint8_t a1)
{
  int16_t v1; 
  int result; 
  int *v3; 
  int16_t i; 
  int *v5; 

  v1 = sub_C01A0610((uint8_t *)&(*off_C00E4230)[23] + 163 * a1 + 1);
  v5 = &(*off_C00E4230)[9198];
  if ( (unsigned int)v1 <= 0xC )
  {
    switch ( byte_C01A164D[v1] )
    {
      case 0:
        v3 = dword_C00F3408;
        goto LABEL_9;
      case 1:
        v3 = dword_C00F3420;
        goto LABEL_9;
      case 2:
        v3 = dword_C00F3438;
        goto LABEL_9;
      case 3:
        break;
      default:
        abort();
    }
  }
  v3 = dword_C00F3408;
LABEL_9:
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 18 )
      break;
    switch ( i )
    {
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 12:
      case 13:
      case 14:
      case 15:
      case 16:
      case 17:
        v3 = (int *)((char *)v3 + 1);
        break;
      default:
        *(uint8_t *)v5 = *(uint8_t *)v3;
        v3 = (int *)((char *)v3 + 1);
        v5 = (int *)((char *)v5 + 1);
        break;
    }
  }
  return result;
}
int sub_C01A16F0(uint8_t a1)
{
  int16_t v1; 
  int result; 
  int *v3; 
  int16_t i; 
  char *v5; 

  v1 = sub_C01A06D0((uint8_t *)&(*off_C00E4230)[25] + 163 * a1 + 2);
  v5 = (char *)&(*off_C00E4230)[9200] + 1;
  if ( (unsigned int)v1 <= 0xA )
  {
    switch ( byte_C01A17CD[v1] )
    {
      case 0:
        v3 = dword_C00F3450;
        goto LABEL_11;
      case 1:
        v3 = dword_C00F3468;
        goto LABEL_11;
      case 2:
        v3 = dword_C00F3480;
        goto LABEL_11;
      case 3:
        v3 = dword_C00F3498;
        goto LABEL_11;
      case 4:
        v3 = dword_C00F34B0;
        goto LABEL_11;
      case 5:
        break;
      default:
        abort();
    }
  }
  v3 = dword_C00F34C8;
LABEL_11:
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 19 )
      break;
    switch ( i )
    {
      case 4:
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 13:
      case 14:
      case 15:
      case 16:
      case 17:
      case 18:
        v3 = (int *)((char *)v3 + 1);
        break;
      default:
        *v5 = *(uint8_t *)v3;
        v3 = (int *)((char *)v3 + 1);
        ++v5;
        break;
    }
  }
  return result;
}
int sub_C01A1870(uint8_t a1)
{
  int16_t v1; 
  int result; 
  int16_t *v3; 
  int16_t i; 
  char *v5; 

  v1 = sub_C01A0790((uint8_t *)&(*off_C00E4230)[27] + 163 * a1 + 3);
  v5 = (char *)&(*off_C00E4230)[9202] + 2;
  if ( (unsigned int)v1 <= 0x2C )
  {
    switch ( byte_C01A1A9D[v1] )
    {
      case 0:
        v3 = asc_C00F3510;
        goto LABEL_32;
      case 1:
        v3 = aJdihq;
        goto LABEL_32;
      case 2:
        v3 = a8888Kl;
        goto LABEL_32;
      case 3:
        v3 = a8888L;
        goto LABEL_32;
      case 4:
        v3 = a99L99k;
        goto LABEL_32;
      case 5:
        v3 = a99L;
        goto LABEL_32;
      case 6:
        v3 = aBgdiHq;
        goto LABEL_32;
      case 7:
        v3 = aGdiHq;
        goto LABEL_32;
      case 8:
        v3 = aKHq;
        goto LABEL_32;
      case 9:
        v3 = aKiKMP;
        goto LABEL_32;
      case 10:
        v3 = aKkIMP;
        goto LABEL_32;
      case 11:
        v3 = aKkkMP;
        goto LABEL_32;
      case 12:
        v3 = aKkMP;
        goto LABEL_32;
      case 13:
        v3 = aKkkMPT;
        goto LABEL_32;
      case 14:
        v3 = aKkkbMPT;
        goto LABEL_32;
      case 15:
        v3 = aKkkMP_0;
        goto LABEL_32;
      case 16:
        v3 = aKmQkON;
        goto LABEL_32;
      case 17:
        v3 = aKaqk;
        goto LABEL_32;
      case 18:
        v3 = aONMpT;
        goto LABEL_32;
      case 19:
        v3 = aMPT;
        goto LABEL_32;
      case 20:
        v3 = aKkknMP;
        goto LABEL_32;
      case 21:
        v3 = aK;
        goto LABEL_32;
      case 22:
        v3 = aPkkT;
        goto LABEL_32;
      case 23:
        v3 = aKknMP;
        goto LABEL_32;
      case 24:
        v3 = aFesckT;
        goto LABEL_32;
      case 25:
        v3 = aFerkT;
        goto LABEL_32;
      case 26:
        break;
      default:
        abort();
    }
  }
  v3 = asc_C00F3510;
LABEL_32:
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 37 )
      break;
    switch ( i )
    {
      case 10:
      case 11:
      case 12:
      case 13:
      case 14:
      case 15:
      case 16:
      case 17:
      case 26:
      case 27:
      case 30:
      case 31:
      case 32:
      case 33:
      case 34:
      case 35:
      case 36:
        v3 = (int16_t *)((char *)v3 + 1);
        break;
      default:
        *v5 = *(uint8_t *)v3;
        v3 = (int16_t *)((char *)v3 + 1);
        ++v5;
        break;
    }
  }
  return result;
}
int sub_C01A1B70(uint8_t a1)
{
  int16_t v1; 
  int result; 
  int *v3; 
  int16_t i; 
  int *v5; 

  v1 = sub_C01A0910((uint8_t *)&(*off_C00E4230)[33] + 163 * a1 + 1);
  v5 = &(*off_C00E4230)[9208];
  switch ( v1 )
  {
    case 0:
      v3 = dword_C00F34C8;
      break;
    case 1:
    case 2:
      v3 = dword_C00F34E0;
      break;
    case 3:
      v3 = dword_C00F34F8;
      break;
    default:
      v3 = dword_C00F34C8;
      break;
  }
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 22 )
      break;
    switch ( i )
    {
      case 5:
      case 6:
      case 7:
      case 8:
      case 11:
      case 12:
      case 15:
      case 16:
      case 17:
      case 18:
      case 19:
      case 20:
      case 21:
        v3 = (int *)((char *)v3 + 1);
        break;
      default:
        *(uint8_t *)v5 = *(uint8_t *)v3;
        v3 = (int *)((char *)v3 + 1);
        v5 = (int *)((char *)v5 + 1);
        break;
    }
  }
  return result;
}
int sub_C01A1CC0()
{
  int result; 
  int16_t i; 

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 16 )
      break;
    *((uint8_t *)&(*off_C00E4230)[8873] + i) = 127;
    *((uint8_t *)&(*off_C00E4230)[8869] + i) = 127;
    *((uint8_t *)&(*off_C00E4230)[8840] + i + 3) = 0;
    if ( *((uint8_t *)&(*off_C00E4230)[8832] + i + 3) == 1 )
      *((uint8_t *)&(*off_C00E4230)[8832] + i + 3) = 0;
  }
  return result;
}
int sub_C01A1D60()
{
  int result; 
  int16_t i; 

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 16 )
      break;
    *((uint8_t *)&(*off_C00E4230)[8865] + i) = 0;
    *((uint8_t *)&(*off_C00E4230)[8861] + i) = 0;
    *((uint8_t *)&(*off_C00E4230)[8873] + i) = 127;
    *((uint8_t *)&(*off_C00E4230)[8869] + i) = 127;
    *((uint8_t *)&(*off_C00E4230)[8840] + i + 3) = 0;
    *((uint8_t *)&(*off_C00E4230)[8836] + i + 3) = *((uint8_t *)&(*off_C00E4230)[8840] + i + 3);
    *((uint8_t *)&(*off_C00E4230)[8832] + i + 3) = *((uint8_t *)&(*off_C00E4230)[8836] + i + 3);
    *((uint16_t *)&(*off_C00E4230)[8845] + i) = 0;
    *((uint16_t *)&(*off_C00E4230)[8853] + i) = 0;
  }
  return result;
}
char sub_C01A1E60(uint8_t a1, int a2)
{
  int v2; 
  int v4; 
  int v5; 
  char v6; 
  char v7; 
  char v8; 
  char v9; 
  int16_t v10; 
  char v11; 
  char v12; 
  char v13; 
  char v14; 
  int16_t v15; 

  LOBYTE(v2) = a2;
  if ( (uint8_t)a2 < 0x10u )
  {
    if ( BYTE1((*off_C00E4230)[5880]) == (uint8_t)a2 )
    {
      v11 = *((uint8_t *)&(*off_C00E4230)[8873] + (uint8_t)a2);
      v12 = *((uint8_t *)&(*off_C00E4230)[8869] + (uint8_t)a2);
      v13 = *((uint8_t *)&(*off_C00E4230)[8865] + (uint8_t)a2);
      v14 = *((uint8_t *)&(*off_C00E4230)[8861] + (uint8_t)a2);
      LOBYTE(v2) = a2;
      v5 = *((uint8_t *)&(*off_C00E4230)[8832] + (uint8_t)a2 + 3);
      if ( v5 == 1 )
      {
        v2 = 110 * (uint8_t)a2;
        if ( *((uint8_t *)&(*off_C00E4230)[4952] + v2 + 3) != 0 )
        {
          if ( v11 != 127 || (LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8869] + (uint8_t)a2), v12 != 127) )
          {
            if ( v11 != 0 || v12 != 0 )
            {
              if ( v11 != 0 || v12 != 1 )
              {
                LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8873] + (uint8_t)a2);
                if ( v11 == 0 )
                {
                  LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8869] + (uint8_t)a2);
                  if ( v12 == 2 )
                  {
                    if ( a1 >= 0x28u )
                    {
                      if ( a1 > 0x58u )
                        a1 = 88;
                    }
                    else
                    {
                      a1 = 40;
                    }
                    LOWORD(v2) = a1 - 64;
                    *((uint16_t *)&(*off_C00E4230)[8853] + (uint8_t)a2) = v2;
                  }
                }
              }
              else
              {
                LOWORD(v2) = 2 * a1 - 128;
                *((uint16_t *)&(*off_C00E4230)[8845] + (uint8_t)a2) = v2;
              }
            }
            else
            {
              v15 = a1;
              if ( a1 > 0x18u )
                v15 = 24;
              sub_C017DE80(v15, 35, a2, 0);
              LOBYTE(v2) = sub_C017DE80(-v15, 104, a2, 0);
            }
          }
        }
      }
      else if ( v5 == 2 )
      {
        v2 = 110 * (uint8_t)a2;
        if ( *((uint8_t *)&(*off_C00E4230)[4953] + v2) != 0 )
        {
          if ( v13 == 1 && v14 == 34 )
          {
            LOBYTE(v2) = sub_C017DE80(a1 - 64, 105, a2, 0);
          }
          else if ( v13 == 1 && v14 == 48 )
          {
            LOBYTE(v2) = sub_C017DE80(a1 - 64, 106, a2, 0);
          }
          else if ( v13 == 1 && v14 == 49 )
          {
            LOBYTE(v2) = sub_C017DE80(a1 - 64, 107, a2, 0);
          }
          else if ( v13 == 1 && v14 == 8 )
          {
            LOBYTE(v2) = sub_C017DE80(a1 - 64, 21, a2, 0);
          }
          else if ( v13 == 1 && v14 == 9 )
          {
            LOBYTE(v2) = sub_C017DE80(a1 - 64, 22, a2, 0);
          }
          else if ( v13 == 1 && v14 == 10 )
          {
            LOBYTE(v2) = sub_C017DE80(a1 - 64, 23, a2, 0);
          }
          else if ( v13 == 1 && v14 == 32 )
          {
            LOBYTE(v2) = sub_C017DE80(a1 - 64, 24, a2, 0);
          }
          else if ( v13 == 1 && v14 == 33 )
          {
            LOBYTE(v2) = sub_C017DE80(a1 - 64, 25, a2, 0);
          }
          else if ( v13 == 1 && v14 == 99 )
          {
            LOBYTE(v2) = sub_C017DE80(a1 - 64, 26, a2, 0);
          }
          else if ( v13 == 1 && v14 == 100 )
          {
            LOBYTE(v2) = sub_C017DE80(a1 - 64, 27, a2, 0);
          }
          else
          {
            LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8865] + (uint8_t)a2);
            if ( v13 == 1 )
            {
              LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8861] + (uint8_t)a2);
              if ( v14 == 102 )
                LOBYTE(v2) = sub_C017DE80(a1 - 64, 28, a2, 0);
            }
          }
        }
      }
    }
    else
    {
      v6 = *((uint8_t *)&(*off_C00E4230)[8873] + (uint8_t)a2);
      v7 = *((uint8_t *)&(*off_C00E4230)[8869] + (uint8_t)a2);
      v8 = *((uint8_t *)&(*off_C00E4230)[8865] + (uint8_t)a2);
      v9 = *((uint8_t *)&(*off_C00E4230)[8861] + (uint8_t)a2);
      LOBYTE(v2) = a2;
      v4 = *((uint8_t *)&(*off_C00E4230)[8832] + (uint8_t)a2 + 3);
      if ( v4 == 1 )
      {
        v2 = 110 * (uint8_t)a2;
        if ( *((uint8_t *)&(*off_C00E4230)[4952] + v2 + 3) != 0 )
        {
          if ( v6 != 127 || (LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8869] + (uint8_t)a2), v7 != 127) )
          {
            if ( v6 != 0 || v7 != 0 )
            {
              if ( v6 != 0 || v7 != 1 )
              {
                LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8873] + (uint8_t)a2);
                if ( v6 == 0 )
                {
                  LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8869] + (uint8_t)a2);
                  if ( v7 == 2 )
                  {
                    if ( a1 >= 0x28u )
                    {
                      if ( a1 > 0x58u )
                        a1 = 88;
                    }
                    else
                    {
                      a1 = 40;
                    }
                    LOWORD(v2) = a1 - 64;
                    *((uint16_t *)&(*off_C00E4230)[8853] + (uint8_t)a2) = v2;
                  }
                }
              }
              else
              {
                LOWORD(v2) = 2 * a1 - 128;
                *((uint16_t *)&(*off_C00E4230)[8845] + (uint8_t)a2) = v2;
              }
            }
            else
            {
              v10 = a1;
              if ( a1 > 0x18u )
                v10 = 24;
              sub_C017DCE0(v10, 35, (uint8_t)a2, 0);
              LOBYTE(v2) = sub_C017DCE0(-v10, 104, (uint8_t)a2, 0);
            }
          }
        }
      }
      else if ( v4 == 2 )
      {
        v2 = 110 * (uint8_t)a2;
        if ( *((uint8_t *)&(*off_C00E4230)[4953] + v2) != 0 )
        {
          if ( v8 == 1 && v9 == 34 )
          {
            LOBYTE(v2) = sub_C017DCE0(a1 - 64, 105, (uint8_t)a2, 0);
          }
          else if ( v8 == 1 && v9 == 48 )
          {
            LOBYTE(v2) = sub_C017DCE0(a1 - 64, 106, (uint8_t)a2, 0);
          }
          else if ( v8 == 1 && v9 == 49 )
          {
            LOBYTE(v2) = sub_C017DCE0(a1 - 64, 107, (uint8_t)a2, 0);
          }
          else if ( v8 == 1 && v9 == 8 )
          {
            LOBYTE(v2) = sub_C017DCE0(a1 - 64, 21, (uint8_t)a2, 0);
          }
          else if ( v8 == 1 && v9 == 9 )
          {
            LOBYTE(v2) = sub_C017DCE0(a1 - 64, 22, (uint8_t)a2, 0);
          }
          else if ( v8 == 1 && v9 == 10 )
          {
            LOBYTE(v2) = sub_C017DCE0(a1 - 64, 23, (uint8_t)a2, 0);
          }
          else if ( v8 == 1 && v9 == 32 )
          {
            LOBYTE(v2) = sub_C017DCE0(a1 - 64, 24, (uint8_t)a2, 0);
          }
          else if ( v8 == 1 && v9 == 33 )
          {
            LOBYTE(v2) = sub_C017DCE0(a1 - 64, 25, (uint8_t)a2, 0);
          }
          else if ( v8 == 1 && v9 == 99 )
          {
            LOBYTE(v2) = sub_C017DCE0(a1 - 64, 26, (uint8_t)a2, 0);
          }
          else if ( v8 == 1 && v9 == 100 )
          {
            LOBYTE(v2) = sub_C017DCE0(a1 - 64, 27, (uint8_t)a2, 0);
          }
          else
          {
            LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8865] + (uint8_t)a2);
            if ( v8 == 1 )
            {
              LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8861] + (uint8_t)a2);
              if ( v9 == 102 )
                LOBYTE(v2) = sub_C017DCE0(a1 - 64, 28, (uint8_t)a2, 0);
            }
          }
        }
      }
    }
  }
  return v2;
}
char sub_C01A27E0(char a1, int a2)
{
  int v2; 
  char v4; 
  char v5; 
  char v6; 
  char v7; 

  LOBYTE(v2) = a2;
  if ( (uint8_t)a2 < 0x10u )
  {
    if ( BYTE1((*off_C00E4230)[5880]) == (uint8_t)a2 )
    {
      v6 = *((uint8_t *)&(*off_C00E4230)[8873] + (uint8_t)a2);
      v7 = *((uint8_t *)&(*off_C00E4230)[8869] + (uint8_t)a2);
      LOBYTE(v2) = a2;
      if ( *((uint8_t *)&(*off_C00E4230)[8832] + (uint8_t)a2 + 3) == 1 )
      {
        v2 = 110 * (uint8_t)a2;
        if ( *((uint8_t *)&(*off_C00E4230)[4952] + v2 + 3) != 0 )
        {
          if ( v6 != 127 || (LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8869] + (uint8_t)a2), v7 != 127) )
          {
            if ( v6 != 0 || v7 != 0 )
            {
              if ( v6 != 0 || v7 != 1 )
              {
                LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8873] + (uint8_t)a2);
                if ( v6 == 0 )
                {
                  LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8869] + (uint8_t)a2);
                  if ( v7 == 2 )
                  {
                    if ( a1 == 96 )
                    {
                      ++*((uint16_t *)&(*off_C00E4230)[8853] + (uint8_t)a2);
                    }
                    else if ( a1 == 97 )
                    {
                      --*((uint16_t *)&(*off_C00E4230)[8853] + (uint8_t)a2);
                    }
                    if ( *((int16_t *)&(*off_C00E4230)[8853] + (uint8_t)a2) >= -24 )
                    {
                      v2 = *((int16_t *)&(*off_C00E4230)[8853] + (uint8_t)a2);
                      if ( v2 > 24 )
                      {
                        LOBYTE(v2) = a2;
                        *((uint16_t *)&(*off_C00E4230)[8853] + (uint8_t)a2) = 24;
                      }
                    }
                    else
                    {
                      *((uint16_t *)&(*off_C00E4230)[8853] + (uint8_t)a2) = -24;
                      LOBYTE(v2) = a2;
                    }
                  }
                }
              }
              else
              {
                if ( a1 == 96 )
                {
                  ++*((uint16_t *)&(*off_C00E4230)[8845] + (uint8_t)a2);
                }
                else if ( a1 == 97 )
                {
                  --*((uint16_t *)&(*off_C00E4230)[8845] + (uint8_t)a2);
                }
                if ( *((int16_t *)&(*off_C00E4230)[8845] + (uint8_t)a2) >= -128 )
                {
                  v2 = *((int16_t *)&(*off_C00E4230)[8845] + (uint8_t)a2);
                  if ( v2 > 123 )
                  {
                    LOBYTE(v2) = a2;
                    *((uint16_t *)&(*off_C00E4230)[8845] + (uint8_t)a2) = 123;
                  }
                }
                else
                {
                  *((uint16_t *)&(*off_C00E4230)[8845] + (uint8_t)a2) = -128;
                  LOBYTE(v2) = a2;
                }
              }
            }
            else
            {
              if ( a1 == 96 )
              {
                if ( *((uint8_t *)&(*off_C00E4230)[4949] + 110 * (uint8_t)a2 + 3) >= 0x40u )
                {
                  LOBYTE(v2) = sub_C017DE80(1, 35, a2, 1);
                  return v2;
                }
              }
              else
              {
                LOBYTE(v2) = a1;
                if ( a1 != 97 )
                  return v2;
                if ( *((uint8_t *)&(*off_C00E4230)[4949] + 110 * (uint8_t)a2 + 3) > 0x40u )
                {
                  LOBYTE(v2) = sub_C017DE80(-1, 35, a2, 1);
                  return v2;
                }
              }
              LOBYTE(v2) = sub_C017DE80(0, 35, a2, 0);
            }
          }
        }
      }
    }
    else
    {
      v4 = *((uint8_t *)&(*off_C00E4230)[8873] + (uint8_t)a2);
      v5 = *((uint8_t *)&(*off_C00E4230)[8869] + (uint8_t)a2);
      LOBYTE(v2) = a2;
      if ( *((uint8_t *)&(*off_C00E4230)[8832] + (uint8_t)a2 + 3) == 1 )
      {
        v2 = 110 * (uint8_t)a2;
        if ( *((uint8_t *)&(*off_C00E4230)[4952] + v2 + 3) != 0 )
        {
          if ( v4 != 127 || (LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8869] + (uint8_t)a2), v5 != 127) )
          {
            if ( v4 != 0 || v5 != 0 )
            {
              if ( v4 != 0 || v5 != 1 )
              {
                LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8873] + (uint8_t)a2);
                if ( v4 == 0 )
                {
                  LOBYTE(v2) = *((uint8_t *)&(*off_C00E4230)[8869] + (uint8_t)a2);
                  if ( v5 == 2 )
                  {
                    if ( a1 == 96 )
                    {
                      ++*((uint16_t *)&(*off_C00E4230)[8853] + (uint8_t)a2);
                    }
                    else if ( a1 == 97 )
                    {
                      --*((uint16_t *)&(*off_C00E4230)[8853] + (uint8_t)a2);
                    }
                    if ( *((int16_t *)&(*off_C00E4230)[8853] + (uint8_t)a2) >= -24 )
                    {
                      v2 = *((int16_t *)&(*off_C00E4230)[8853] + (uint8_t)a2);
                      if ( v2 > 24 )
                      {
                        LOBYTE(v2) = a2;
                        *((uint16_t *)&(*off_C00E4230)[8853] + (uint8_t)a2) = 24;
                      }
                    }
                    else
                    {
                      *((uint16_t *)&(*off_C00E4230)[8853] + (uint8_t)a2) = -24;
                      LOBYTE(v2) = a2;
                    }
                  }
                }
              }
              else
              {
                if ( a1 == 96 )
                {
                  ++*((uint16_t *)&(*off_C00E4230)[8845] + (uint8_t)a2);
                }
                else if ( a1 == 97 )
                {
                  --*((uint16_t *)&(*off_C00E4230)[8845] + (uint8_t)a2);
                }
                if ( *((int16_t *)&(*off_C00E4230)[8845] + (uint8_t)a2) >= -128 )
                {
                  v2 = *((int16_t *)&(*off_C00E4230)[8845] + (uint8_t)a2);
                  if ( v2 > 123 )
                  {
                    LOBYTE(v2) = a2;
                    *((uint16_t *)&(*off_C00E4230)[8845] + (uint8_t)a2) = 123;
                  }
                }
                else
                {
                  *((uint16_t *)&(*off_C00E4230)[8845] + (uint8_t)a2) = -128;
                  LOBYTE(v2) = a2;
                }
              }
            }
            else
            {
              if ( a1 == 96 )
              {
                if ( *((uint8_t *)&(*off_C00E4230)[4949] + 110 * (uint8_t)a2 + 3) >= 0x40u )
                {
                  LOBYTE(v2) = sub_C017DCE0(1, 35, (uint8_t)a2, 1);
                  return v2;
                }
              }
              else
              {
                LOBYTE(v2) = a1;
                if ( a1 != 97 )
                  return v2;
                if ( *((uint8_t *)&(*off_C00E4230)[4949] + 110 * (uint8_t)a2 + 3) > 0x40u )
                {
                  LOBYTE(v2) = sub_C017DCE0(-1, 35, (uint8_t)a2, 1);
                  return v2;
                }
              }
              LOBYTE(v2) = sub_C017DCE0(0, 35, (uint8_t)a2, 0);
            }
          }
        }
      }
    }
  }
  return v2;
}
int sub_C01A2F30(uint8_t a1)
{
  int result; 

  *((uint8_t *)&(*off_C00E4230)[8836] + a1 + 3) |= 1u;
  result = a1;
  if ( *((uint8_t *)&(*off_C00E4230)[8836] + a1 + 3) == 3 )
  {
    *((uint8_t *)&(*off_C00E4230)[8832] + a1 + 3) = 2;
    return a1;
  }
  return result;
}
int sub_C01A2FA0(uint8_t a1)
{
  int result; 

  *((uint8_t *)&(*off_C00E4230)[8836] + a1 + 3) |= 2u;
  result = a1;
  if ( *((uint8_t *)&(*off_C00E4230)[8836] + a1 + 3) == 3 )
  {
    *((uint8_t *)&(*off_C00E4230)[8832] + a1 + 3) = 2;
    return a1;
  }
  return result;
}
int sub_C01A3010(uint8_t a1)
{
  int result; 

  *((uint8_t *)&(*off_C00E4230)[8840] + a1 + 3) |= 1u;
  result = a1;
  if ( *((uint8_t *)&(*off_C00E4230)[8840] + a1 + 3) == 3 )
  {
    *((uint8_t *)&(*off_C00E4230)[8832] + a1 + 3) = 1;
    return a1;
  }
  return result;
}
int sub_C01A3080(uint8_t a1)
{
  int result; 

  *((uint8_t *)&(*off_C00E4230)[8840] + a1 + 3) |= 2u;
  result = a1;
  if ( *((uint8_t *)&(*off_C00E4230)[8840] + a1 + 3) == 3 )
  {
    *((uint8_t *)&(*off_C00E4230)[8832] + a1 + 3) = 1;
    return a1;
  }
  return result;
}
int sub_C01A30F0()
{
  if ( BYTE2((*off_C00E4230)[5880]) != 0 )
    return sub_C01A3130();
  else
    return sub_C01A32D0();
}
int16_t sub_C01A3130()
{
  int16_t result; 

  if ( *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 2) > 3u )
    HIBYTE((*off_C00E4230)[5968]) = 3;
  else
    HIBYTE((*off_C00E4230)[5968]) = *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 2);
  BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]) | 0x80;
  BYTE2((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]) + 9;
  if ( *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) > (unsigned int)(uint8_t)byte_C00F5860[HIBYTE((*off_C00E4230)[5968])] )
    *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 3) = byte_C00F5860[HIBYTE((*off_C00E4230)[5968])];
  LOBYTE((*off_C00E4230)[5969]) = *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 3);
  result = (int16_t)off_C00E4230;
  if ( HIBYTE((*off_C00E4230)[5968]) == 3 )
  {
    result = LOBYTE((*off_C00E4230)[5969]);
    HIWORD((*off_C00E4230)[6317]) = result;
  }
  return result;
}
char sub_C01A32D0()
{
  int v0; 
  int *v1; 
  int *v2; 
  char v3; 
  int *v4; 
  int *v5; 
  int *v7; 
  int *v8; 
  int v9; 

  HIBYTE((*off_C00E4230)[5968]) = *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 2);
  LOBYTE((*off_C00E4230)[5969]) = *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 3);
  v9 = *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 1);
  switch ( v9 )
  {
    case '!':
      if ( HIBYTE((*off_C00E4230)[5968]) > 3u )
      {
        BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]);
        BYTE2((*off_C00E4230)[5968]) = 0;
        HIBYTE((*off_C00E4230)[5968]) = -1;
      }
      else if ( (uint8_t)byte_C00F5860[HIBYTE((*off_C00E4230)[5968])] < (unsigned int)LOBYTE((*off_C00E4230)[5969]) )
      {
        BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]) | 0x80;
        BYTE2((*off_C00E4230)[5968]) = 0;
        HIBYTE((*off_C00E4230)[5968]) = -1;
      }
      else
      {
        BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]) | 0x80;
        BYTE2((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]) + 9;
      }
      LOBYTE(v0) = *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880]));
      *((uint8_t *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]) + 2) = v0;
      break;
    case 'Q':
      v1 = (int *)off_C00E4230;
      LOBYTE(v1) = (*off_C00E4230)[5969];
      v7 = v1;
      v2 = (int *)off_C00E4230;
      LOBYTE(v2) = HIBYTE((*off_C00E4230)[5968]);
      if ( (uint8_t)sub_C01A3ED0(v2, v7) != 0 )
      {
        BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]);
        BYTE2((*off_C00E4230)[5968]) = 0;
        HIBYTE((*off_C00E4230)[5968]) = -1;
      }
      else
      {
        BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]);
        BYTE2((*off_C00E4230)[5968]) = LOBYTE((*off_C00E4230)[9599]) + 1;
        if ( (byte_C00F5908[124 * LOBYTE((*off_C00E4230)[9599]) + 2 * BYTE1((*off_C00E4230)[9599])] & 0x10) != 0 )
        {
          HIBYTE((*off_C00E4230)[5968]) = byte_C00F5908[124 * LOBYTE((*off_C00E4230)[9599])
                                                      + 2 * BYTE1((*off_C00E4230)[9599])]
                                        & 0xF;
          v3 = byte_C00F5909[124 * LOBYTE((*off_C00E4230)[9599]) + 2 * BYTE1((*off_C00E4230)[9599])];
        }
        else
        {
          HIBYTE((*off_C00E4230)[5968]) = byte_C00F5908[2 * BYTE1((*off_C00E4230)[9599])] & 0xF;
          v3 = byte_C00F5909[2 * BYTE1((*off_C00E4230)[9599])];
        }
        LOBYTE((*off_C00E4230)[5969]) = v3;
      }
      LOBYTE(v0) = *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880]));
      *((uint8_t *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]) + 2) = v0;
      break;
    case 'a':
      v4 = (int *)off_C00E4230;
      LOBYTE(v4) = (*off_C00E4230)[5969];
      v8 = v4;
      v5 = (int *)off_C00E4230;
      LOBYTE(v5) = HIBYTE((*off_C00E4230)[5968]);
      if ( (uint8_t)sub_C01A3ED0(v5, v8) != 0 )
      {
        BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]);
        BYTE2((*off_C00E4230)[5968]) = 0;
        HIBYTE((*off_C00E4230)[5968]) = -1;
      }
      else
      {
        BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]);
        BYTE2((*off_C00E4230)[5968]) = LOBYTE((*off_C00E4230)[9599]) + 1;
        if ( (byte_C00F5908[124 * LOBYTE((*off_C00E4230)[9599]) + 2 * BYTE1((*off_C00E4230)[9599])] & 0x20) != 0 )
        {
          HIBYTE((*off_C00E4230)[5968]) = byte_C00F5908[124 * LOBYTE((*off_C00E4230)[9599])
                                                      + 2 * BYTE1((*off_C00E4230)[9599])]
                                        & 0xF;
          LOBYTE((*off_C00E4230)[5969]) = byte_C00F5909[124 * LOBYTE((*off_C00E4230)[9599])
                                                      + 2 * BYTE1((*off_C00E4230)[9599])];
        }
        else
        {
          BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]);
          BYTE2((*off_C00E4230)[5968]) = 0;
          HIBYTE((*off_C00E4230)[5968]) = -1;
        }
      }
      LOBYTE(v0) = *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880]));
      *((uint8_t *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]) + 2) = v0;
      break;
    default:
      BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]);
      BYTE2((*off_C00E4230)[5968]) = 0;
      HIBYTE((*off_C00E4230)[5968]) = -1;
      v0 = 29 * BYTE1((*off_C00E4230)[5880]);
      *((uint8_t *)&(*off_C00E4230)[5381] + v0 + 2) = -1;
      break;
  }
  return v0;
}
char sub_C01A38D0()
{
  int v0; 
  int *v1; 
  int *v2; 
  char v3; 
  int *v4; 
  int *v5; 
  int *v7; 
  int *v8; 
  int v9; 

  HIBYTE((*off_C00E4230)[5968]) = *((uint8_t *)&(*off_C00E4230)[4968] + 110 * BYTE1((*off_C00E4230)[5880]) + 1);
  LOBYTE((*off_C00E4230)[5969]) = *((uint8_t *)&(*off_C00E4230)[4941] + 110 * BYTE1((*off_C00E4230)[5880]) + 3);
  v9 = *((uint8_t *)&(*off_C00E4230)[4968] + 110 * BYTE1((*off_C00E4230)[5880]));
  switch ( v9 )
  {
    case '!':
      if ( HIBYTE((*off_C00E4230)[5968]) > 3u )
      {
        BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]);
        BYTE2((*off_C00E4230)[5968]) = 0;
        HIBYTE((*off_C00E4230)[5968]) = -1;
      }
      else if ( (uint8_t)byte_C00F5860[HIBYTE((*off_C00E4230)[5968])] < (unsigned int)LOBYTE((*off_C00E4230)[5969]) )
      {
        BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]) | 0x80;
        BYTE2((*off_C00E4230)[5968]) = 0;
        HIBYTE((*off_C00E4230)[5968]) = -1;
      }
      else
      {
        BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]) | 0x80;
        BYTE2((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]) + 9;
      }
      LOBYTE(v0) = *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880]));
      *((uint8_t *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]) + 2) = v0;
      break;
    case 'Q':
      v1 = (int *)off_C00E4230;
      LOBYTE(v1) = (*off_C00E4230)[5969];
      v7 = v1;
      v2 = (int *)off_C00E4230;
      LOBYTE(v2) = HIBYTE((*off_C00E4230)[5968]);
      if ( (uint8_t)sub_C01A3ED0(v2, v7) != 0 )
      {
        BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]);
        BYTE2((*off_C00E4230)[5968]) = 0;
        HIBYTE((*off_C00E4230)[5968]) = -1;
      }
      else
      {
        BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]);
        BYTE2((*off_C00E4230)[5968]) = LOBYTE((*off_C00E4230)[9599]) + 1;
        if ( (byte_C00F5908[124 * LOBYTE((*off_C00E4230)[9599]) + 2 * BYTE1((*off_C00E4230)[9599])] & 0x10) != 0 )
        {
          HIBYTE((*off_C00E4230)[5968]) = byte_C00F5908[124 * LOBYTE((*off_C00E4230)[9599])
                                                      + 2 * BYTE1((*off_C00E4230)[9599])]
                                        & 0xF;
          v3 = byte_C00F5909[124 * LOBYTE((*off_C00E4230)[9599]) + 2 * BYTE1((*off_C00E4230)[9599])];
        }
        else
        {
          HIBYTE((*off_C00E4230)[5968]) = byte_C00F5908[2 * BYTE1((*off_C00E4230)[9599])] & 0xF;
          v3 = byte_C00F5909[2 * BYTE1((*off_C00E4230)[9599])];
        }
        LOBYTE((*off_C00E4230)[5969]) = v3;
      }
      LOBYTE(v0) = *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880]));
      *((uint8_t *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]) + 2) = v0;
      break;
    case 'a':
      v4 = (int *)off_C00E4230;
      LOBYTE(v4) = (*off_C00E4230)[5969];
      v8 = v4;
      v5 = (int *)off_C00E4230;
      LOBYTE(v5) = HIBYTE((*off_C00E4230)[5968]);
      if ( (uint8_t)sub_C01A3ED0(v5, v8) != 0 )
      {
        BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]);
        BYTE2((*off_C00E4230)[5968]) = 0;
        HIBYTE((*off_C00E4230)[5968]) = -1;
      }
      else
      {
        BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]);
        BYTE2((*off_C00E4230)[5968]) = LOBYTE((*off_C00E4230)[9599]) + 1;
        if ( (byte_C00F5908[124 * LOBYTE((*off_C00E4230)[9599]) + 2 * BYTE1((*off_C00E4230)[9599])] & 0x20) != 0 )
        {
          HIBYTE((*off_C00E4230)[5968]) = byte_C00F5908[124 * LOBYTE((*off_C00E4230)[9599])
                                                      + 2 * BYTE1((*off_C00E4230)[9599])]
                                        & 0xF;
          LOBYTE((*off_C00E4230)[5969]) = byte_C00F5909[124 * LOBYTE((*off_C00E4230)[9599])
                                                      + 2 * BYTE1((*off_C00E4230)[9599])];
        }
        else
        {
          BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]);
          BYTE2((*off_C00E4230)[5968]) = 0;
          HIBYTE((*off_C00E4230)[5968]) = -1;
        }
      }
      LOBYTE(v0) = *((uint8_t *)&(*off_C00E4230)[4942] + 110 * BYTE1((*off_C00E4230)[5880]));
      *((uint8_t *)&(*off_C00E4230)[5381] + 29 * BYTE1((*off_C00E4230)[5880]) + 2) = v0;
      break;
    default:
      BYTE1((*off_C00E4230)[5968]) = HIBYTE((*off_C00E4230)[5968]);
      BYTE2((*off_C00E4230)[5968]) = 0;
      HIBYTE((*off_C00E4230)[5968]) = -1;
      v0 = 29 * BYTE1((*off_C00E4230)[5880]);
      *((uint8_t *)&(*off_C00E4230)[5381] + v0 + 2) = -1;
      break;
  }
  return v0;
}
char sub_C01A3ED0(uint8_t a1, uint8_t a2)
{
  LOBYTE((*off_C00E4230)[9599]) = a1 - 112;
  BYTE1((*off_C00E4230)[9599]) = byte_C00F5868[a2];
  if ( BYTE1((*off_C00E4230)[9599]) == 255 || a1 < 0x70u || a1 > 0x77u )
    return -1;
  else
    return 0;
}
void sub_C01A3F50()
{
  ;
}
int sub_C01A3F60()
{
  ;

  return 0;
}
char sub_C01A3F70()
{
  char v1; 

  v1 = 0x80;
  if ( BYTE1((*off_C00E4230)[5864]) != 0 )
  {
    v1 = 0;
  }
  else if ( BYTE1((*off_C00E4230)[5880]) == BYTE2((*off_C00E4230)[5864]) )
  {
    v1 = -126;
  }
  if ( BYTE1((*off_C00E4230)[5880]) == BYTE2((*off_C00E4230)[5870]) )
    return v1 | 1;
  return v1;
}
void sub_C01A4000()
{
  ;
}
int sub_C01A4010()
{
  ;

  return 0;
}
int sub_C01A4020()
{
  ;

  return 0;
}
void sub_C01A4030()
{
  ;
}
void sub_C01A4040()
{
  ;
}
int sub_C01A4050()
{
  ;

  return 0;
}
int sub_C01A4060()
{
  ;

  return 0;
}
int sub_C01A4070()
{
  ;

  return 0;
}
void sub_C01A4080()
{
  ;
}
int sub_C01A4090()
{
  ;

  return 0;
}
int sub_C01A40A0()
{
  ;

  return 0;
}
int sub_C01A40B0()
{
  ;

  return 0;
}
void sub_C01A40C0()
{
  ;
}
int sub_C01A40D0(const uint8_t *a1, int16_t a2)
{
  int16_t i; 

  for ( i = 0; i < a2; ++i )
    *((uint8_t *)&(*off_C00E4230)[5887] + i) = a1[i];
  return sub_C018D1E0();
}
int sub_C01A4130(int a1)
{
  uint8_t v2[4]; 

  v2[0] = sub_C01A4510(a1) | 0xC0;
  return sub_C01A40D0(v2, 1);
}
int sub_C01A4170(char a1, int a2)
{
  uint8_t v3[4]; 

  v3[0] = sub_C01A4510(a2) | 0xD0;
  v3[1] = a1;
  return sub_C01A40D0(v3, 2);
}
int sub_C01A41B0(char a1, int16_t a2, int a3)
{
  uint8_t v4[4]; 

  v4[0] = sub_C01A4510(a3) | 0xF0;
  v4[1] = a1;
  v4[3] = a2 & 0x7F;
  v4[2] = ((unsigned int)a2 >> 7) & 0x7F;
  return sub_C01A40D0(v4, 4);
}
int sub_C01A4210(int16_t a1, int a2, int a3)
{
  char v3;
  uint8_t packet[5];

  packet[1] = 3;
  packet[0] = sub_C01A4510(a3) | 0xE0;
  packet[4] = a1 & 0x7F;
  packet[3] = ((unsigned int)a1 >> 7) & 0x7F;
  if ( a1 <= 1386 )
    v3 = sub_C019F4A0((uint8_t)byte_C00F3CF4[6 * *((uint8_t *)&(*off_C00E4230)[5969] + a1 + 1)]);
  else
    v3 = sub_C019F4A0(0);
  packet[2] = v3;
  return sub_C01A40D0(packet, 5);
}
int sub_C01A42C0(int16_t a1, int a2, int a3)
{
  uint8_t packet[5];

  packet[1] = 2;
  packet[0] = sub_C01A4510(a3) | 0xE0;
  packet[4] = a1 & 0x7F;
  packet[3] = ((unsigned int)a1 >> 7) & 0x7F;
  packet[2] = sub_C019F4A0((uint8_t)byte_C00F2FBC[6 * (uint8_t)byte_C00F31E8[a1]]);
  return sub_C01A40D0(packet, 5);
}
int sub_C01A4340(int16_t a1, int a2, int a3)
{
  uint8_t packet[5];

  packet[1] = 0;
  packet[0] = sub_C01A4510(a3) | 0xE0;
  packet[4] = a1 & 0x7F;
  packet[3] = ((unsigned int)a1 >> 7) & 0x7F;
  packet[2] = sub_C019F4A0((uint8_t)byte_C00F2FBC[6 * (uint8_t)byte_C00F31F8[a1]]);
  return sub_C01A40D0(packet, 5);
}
int sub_C01A43C0(int16_t a1, int a2, int a3)
{
  uint8_t packet[5];

  packet[1] = 1;
  packet[0] = sub_C01A4510(a3) | 0xE0;
  packet[4] = a1 & 0x7F;
  packet[3] = ((unsigned int)a1 >> 7) & 0x7F;
  packet[2] = sub_C019F4A0((uint8_t)byte_C00F2FBC[6 * (uint8_t)byte_C00F3268[a1]]);
  return sub_C01A40D0(packet, 5);
}
int sub_C01A4440(int16_t a1, int a2, int a3)
{
  uint8_t packet[5];

  packet[1] = 6;
  packet[0] = sub_C01A4510(a3) | 0xE0;
  packet[4] = a1 & 0x7F;
  packet[3] = ((unsigned int)a1 >> 7) & 0x7F;
  packet[2] = sub_C019F4A0((uint8_t)byte_C00F3CF4[6 * (uint8_t)byte_C00F4638[a1]]);
  return sub_C01A40D0(packet, 5);
}
int sub_C01A44C0(char a1, int a2)
{
  uint8_t v3[4]; 

  v3[2] = 0;
  v3[0] = sub_C01A4510(a2) | 0xA0;
  v3[1] = a1;
  return sub_C01A40D0(v3, 3);
}
char sub_C01A4510(char a1)
{
  char v2; 

  v2 = 0;
  if ( HIBYTE((*off_C00E4230)[8829]) != 0 )
  {
    if ( HIBYTE((*off_C00E4230)[8829]) == 1 )
      return 15;
  }
  else if ( a1 != 0 )
  {
    if ( a1 == 1 )
      return 2;
  }
  else
  {
    return 1;
  }
  return v2;
}
int sub_C01A45A0()
{
  int v0; 
  int v1; 
  int v2; 

  v0 = sub_C01A51A0();
  v1 = sub_C01A5300(v0);
  v2 = sub_C01A5360(v1);
  sub_C01A6940(v2);

  return 0;
}
char sub_C01A45C0()
{
  char result; 

  BYTE1((*off_C00E4230)[6326]) = (*off_C00E4230)[9212];
  BYTE2((*off_C00E4230)[6326]) = BYTE2((*off_C00E4230)[9212]);
  HIBYTE((*off_C00E4230)[6326]) = BYTE1((*off_C00E4230)[9212]);
  LOBYTE((*off_C00E4230)[6327]) = HIBYTE((*off_C00E4230)[9212]);
  BYTE1((*off_C00E4230)[6327]) = BYTE1((*off_C00E4230)[9213]);
  BYTE2((*off_C00E4230)[6327]) = BYTE2((*off_C00E4230)[9213]);
  HIBYTE((*off_C00E4230)[6327]) = HIBYTE((*off_C00E4230)[9213]);
  result = (*off_C00E4230)[9214];
  LOBYTE((*off_C00E4230)[6328]) = result;
  return result;
}
int sub_C01A4690(uint8_t a1)
{
  if ( LOBYTE((*off_C00E4230)[6326]) == a1 )
  {
    sub_C019A590(BYTE2((*off_C00E4230)[9218]), 0);
    sub_C019A590(LOBYTE((*off_C00E4230)[9223]), 0);
    sub_C019A590(BYTE1((*off_C00E4230)[9221]), 0);
    sub_C019A590(BYTE2((*off_C00E4230)[9218]), 0);
    sub_C019A590(LOBYTE((*off_C00E4230)[9220]), 0);
    sub_C019A590(BYTE1((*off_C00E4230)[9220]), 0);
    sub_C019A590(HIBYTE((*off_C00E4230)[9219]), 0);
    sub_C019A590(BYTE1((*off_C00E4230)[9222]), 0);
    sub_C019A590(LOBYTE((*off_C00E4230)[9222]), 0);
    sub_C019A590(BYTE2((*off_C00E4230)[9223]), 0);
    sub_C019A590(BYTE2((*off_C00E4230)[9219]), 0);
    sub_C019A590(HIBYTE((*off_C00E4230)[9223]), 0);
    sub_C019A590(BYTE1((*off_C00E4230)[9215]), 0);
    sub_C019A590(BYTE2((*off_C00E4230)[9215]), 0);
    sub_C019A590(HIBYTE((*off_C00E4230)[9214]), 0);
    return sub_C019A590(LOBYTE((*off_C00E4230)[9215]), 0);
  }
  else
  {
    sub_C019EAD0();
    if ( a1 != 0 )
    {
      if ( a1 == 1 )
      {
        LOBYTE((*off_C00E4230)[6326]) = 1;
        (*off_C00E4230)[6325] = (int)dword_C00F6B70;
        sub_C01A53C0();
      }
      else if ( a1 == 2 )
      {
        LOBYTE((*off_C00E4230)[6326]) = 2;
        (*off_C00E4230)[6325] = (int)dword_C00F7978;
        sub_C01A5A30();
      }
    }
    else
    {
      LOBYTE((*off_C00E4230)[6326]) = 0;
      (*off_C00E4230)[6325] = (int)dword_C00F5D68;
      sub_C01A49E0();
    }
    sub_C01A45C0();
    sub_C019EAD0();
    sub_C019E770();
    sub_C019A7E0((int *)(*off_C00E4230)[6325]);
    sub_C019A590(HIBYTE((*off_C00E4230)[9224]), 0);
    sub_C019A590(HIBYTE((*off_C00E4230)[9217]), 0);
    sub_C019A590(LOBYTE((*off_C00E4230)[9218]), 32);
    return sub_C019E7A0();
  }
}
int *sub_C01A49E0()
{
  int *result; 

  BYTE1((*off_C00E4230)[9210]) = 18;
  BYTE2((*off_C00E4230)[9210]) = 20;
  HIBYTE((*off_C00E4230)[9210]) = 22;
  LOBYTE((*off_C00E4230)[9211]) = 24;
  BYTE1((*off_C00E4230)[9211]) = 26;
  BYTE2((*off_C00E4230)[9211]) = 28;
  HIBYTE((*off_C00E4230)[9211]) = 30;
  LOBYTE((*off_C00E4230)[9212]) = 2;
  BYTE1((*off_C00E4230)[9212]) = 1;
  BYTE2((*off_C00E4230)[9212]) = 6;
  HIBYTE((*off_C00E4230)[9212]) = 5;
  LOBYTE((*off_C00E4230)[9213]) = 33;
  BYTE1((*off_C00E4230)[9213]) = 4;
  BYTE2((*off_C00E4230)[9213]) = 8;
  HIBYTE((*off_C00E4230)[9213]) = 58;
  LOBYTE((*off_C00E4230)[9214]) = 71;
  BYTE1((*off_C00E4230)[9214]) = 55;
  BYTE2((*off_C00E4230)[9214]) = 35;
  HIBYTE((*off_C00E4230)[9214]) = 59;
  LOBYTE((*off_C00E4230)[9215]) = 39;
  BYTE1((*off_C00E4230)[9215]) = 77;
  BYTE2((*off_C00E4230)[9215]) = 78;
  HIBYTE((*off_C00E4230)[9215]) = 79;
  LOBYTE((*off_C00E4230)[9216]) = 80;
  BYTE1((*off_C00E4230)[9216]) = -80;
  BYTE2((*off_C00E4230)[9216]) = -75;
  HIBYTE((*off_C00E4230)[9216]) = -76;
  LOBYTE((*off_C00E4230)[9217]) = -78;
  BYTE1((*off_C00E4230)[9217]) = -77;
  BYTE2((*off_C00E4230)[9217]) = -79;
  HIBYTE((*off_C00E4230)[9217]) = -13;
  LOBYTE((*off_C00E4230)[9218]) = -5;
  BYTE1((*off_C00E4230)[9218]) = 29;
  BYTE2((*off_C00E4230)[9218]) = -88;
  HIBYTE((*off_C00E4230)[9218]) = -114;
  LOBYTE((*off_C00E4230)[9219]) = 46;
  BYTE1((*off_C00E4230)[9219]) = 121;
  BYTE2((*off_C00E4230)[9219]) = 127;
  HIBYTE((*off_C00E4230)[9219]) = 89;
  LOBYTE((*off_C00E4230)[9220]) = -121;
  BYTE1((*off_C00E4230)[9220]) = 87;
  BYTE2((*off_C00E4230)[9220]) = -123;
  HIBYTE((*off_C00E4230)[9220]) = -124;
  LOBYTE((*off_C00E4230)[9221]) = 0x80;
  BYTE1((*off_C00E4230)[9221]) = -90;
  BYTE2((*off_C00E4230)[9221]) = -118;
  HIBYTE((*off_C00E4230)[9221]) = 47;
  LOBYTE((*off_C00E4230)[9222]) = 122;
  BYTE1((*off_C00E4230)[9222]) = 117;
  BYTE2((*off_C00E4230)[9222]) = 86;
  HIBYTE((*off_C00E4230)[9222]) = -93;
  LOBYTE((*off_C00E4230)[9223]) = -116;
  BYTE1((*off_C00E4230)[9223]) = -122;
  BYTE2((*off_C00E4230)[9223]) = 123;
  HIBYTE((*off_C00E4230)[9223]) = 126;
  LOBYTE((*off_C00E4230)[9224]) = 9;
  BYTE1((*off_C00E4230)[9224]) = -14;
  BYTE2((*off_C00E4230)[9224]) = -15;
  HIBYTE((*off_C00E4230)[9224]) = 7;
  LOBYTE((*off_C00E4230)[9225]) = -25;
  BYTE1((*off_C00E4230)[9225]) = -27;
  BYTE2((*off_C00E4230)[9225]) = 12;
  HIBYTE((*off_C00E4230)[9225]) = 17;
  LOBYTE((*off_C00E4230)[9226]) = 11;
  BYTE1((*off_C00E4230)[9226]) = 16;
  BYTE2((*off_C00E4230)[9226]) = 10;
  HIBYTE((*off_C00E4230)[9226]) = 15;
  LOBYTE((*off_C00E4230)[9227]) = 13;
  BYTE1((*off_C00E4230)[9227]) = 18;
  BYTE2((*off_C00E4230)[9227]) = 14;
  HIBYTE((*off_C00E4230)[9227]) = 19;
  LOBYTE((*off_C00E4230)[9228]) = 92;
  BYTE1((*off_C00E4230)[9228]) = 97;
  BYTE2((*off_C00E4230)[9228]) = 91;
  HIBYTE((*off_C00E4230)[9228]) = 96;
  LOBYTE((*off_C00E4230)[9229]) = 90;
  BYTE1((*off_C00E4230)[9229]) = 95;
  BYTE2((*off_C00E4230)[9229]) = 93;
  HIBYTE((*off_C00E4230)[9229]) = 98;
  LOBYTE((*off_C00E4230)[9230]) = 94;
  BYTE1((*off_C00E4230)[9230]) = 99;
  BYTE2((*off_C00E4230)[9230]) = 108;
  HIBYTE((*off_C00E4230)[9230]) = 107;
  LOBYTE((*off_C00E4230)[9231]) = 106;
  BYTE1((*off_C00E4230)[9231]) = 109;
  BYTE2((*off_C00E4230)[9231]) = 110;
  HIBYTE((*off_C00E4230)[9231]) = -50;
  LOBYTE((*off_C00E4230)[9232]) = -51;
  BYTE1((*off_C00E4230)[9232]) = -52;
  BYTE2((*off_C00E4230)[9232]) = -49;
  HIBYTE((*off_C00E4230)[9232]) = -48;
  LOBYTE((*off_C00E4230)[9233]) = -31;
  BYTE1((*off_C00E4230)[9233]) = -32;
  BYTE2((*off_C00E4230)[9233]) = -33;
  HIBYTE((*off_C00E4230)[9233]) = -30;
  LOBYTE((*off_C00E4230)[9234]) = -29;
  BYTE1((*off_C00E4230)[9234]) = 25;
  BYTE2((*off_C00E4230)[9234]) = 44;
  HIBYTE((*off_C00E4230)[9234]) = 26;
  LOBYTE((*off_C00E4230)[9235]) = 30;
  BYTE1((*off_C00E4230)[9235]) = 40;
  BYTE2((*off_C00E4230)[9235]) = -57;
  HIBYTE((*off_C00E4230)[9235]) = -53;
  LOBYTE((*off_C00E4230)[9236]) = -58;
  BYTE1((*off_C00E4230)[9236]) = -37;
  BYTE2((*off_C00E4230)[9236]) = -38;
  HIBYTE((*off_C00E4230)[9236]) = -39;
  LOBYTE((*off_C00E4230)[9237]) = -40;
  BYTE1((*off_C00E4230)[9237]) = -36;
  BYTE2((*off_C00E4230)[9237]) = 112;
  HIBYTE((*off_C00E4230)[9237]) = 67;
  LOBYTE((*off_C00E4230)[9238]) = 66;
  BYTE1((*off_C00E4230)[9238]) = 76;
  BYTE2((*off_C00E4230)[9238]) = 70;
  HIBYTE((*off_C00E4230)[9238]) = 69;
  LOBYTE((*off_C00E4230)[9239]) = 120;
  BYTE1((*off_C00E4230)[9239]) = -56;
  BYTE2((*off_C00E4230)[9239]) = -55;
  HIBYTE((*off_C00E4230)[9239]) = 88;
  LOBYTE((*off_C00E4230)[9240]) = -89;
  BYTE1((*off_C00E4230)[9240]) = 64;
  BYTE2((*off_C00E4230)[9240]) = 49;
  HIBYTE((*off_C00E4230)[9240]) = -115;
  LOBYTE((*off_C00E4230)[9241]) = -34;
  BYTE1((*off_C00E4230)[9241]) = -60;
  HIWORD((*off_C00E4230)[9241]) = 22528;
  LOBYTE((*off_C00E4230)[9242]) = 111;
  HIWORD((*off_C00E4230)[9242]) = 23552;
  LOBYTE((*off_C00E4230)[9243]) = 116;
  HIWORD((*off_C00E4230)[9243]) = 24576;
  LOBYTE((*off_C00E4230)[9244]) = 121;
  HIWORD((*off_C00E4230)[9244]) = 25600;
  LOBYTE((*off_C00E4230)[9245]) = 126;
  HIWORD((*off_C00E4230)[9245]) = 26624;
  LOBYTE((*off_C00E4230)[9246]) = -125;
  HIWORD((*off_C00E4230)[9246]) = 27648;
  LOBYTE((*off_C00E4230)[9247]) = -120;
  HIWORD((*off_C00E4230)[9247]) = 28672;
  LOBYTE((*off_C00E4230)[9248]) = -115;
  HIWORD((*off_C00E4230)[9248]) = 29696;
  LOBYTE((*off_C00E4230)[9249]) = -110;
  BYTE1((*off_C00E4230)[9249]) = -95;
  BYTE2((*off_C00E4230)[9249]) = -21;
  HIBYTE((*off_C00E4230)[9249]) = -20;
  LOBYTE((*off_C00E4230)[9250]) = -62;
  BYTE1((*off_C00E4230)[9250]) = -81;
  BYTE2((*off_C00E4230)[9250]) = -107;
  HIBYTE((*off_C00E4230)[9250]) = -104;
  LOBYTE((*off_C00E4230)[9251]) = -101;
  BYTE1((*off_C00E4230)[9251]) = -98;
  BYTE2((*off_C00E4230)[9251]) = -85;
  HIBYTE((*off_C00E4230)[9251]) = -84;
  LOBYTE((*off_C00E4230)[9252]) = -83;
  BYTE1((*off_C00E4230)[9252]) = -82;
  BYTE2((*off_C00E4230)[9252]) = -106;
  HIBYTE((*off_C00E4230)[9252]) = -103;
  LOBYTE((*off_C00E4230)[9253]) = -100;
  BYTE1((*off_C00E4230)[9253]) = -97;
  BYTE2((*off_C00E4230)[9253]) = -71;
  HIBYTE((*off_C00E4230)[9253]) = -70;
  LOBYTE((*off_C00E4230)[9254]) = -69;
  result = (int *)off_C00E4230;
  BYTE1((*off_C00E4230)[9254]) = -68;
  return result;
}
int sub_C01A51A0()
{
  sub_C019EAB0();
  sub_C01A51D0();
  return sub_C019E7A0();
}
int sub_C01A51D0()
{
  sub_C019E770();
  sub_C019EAC0();
  sub_C019E7D0();
  sub_C019E7E0();
  sub_C01A4690(1u);
  sub_C019A590(HIBYTE((*off_C00E4230)[9224]), 0);
  sub_C019A590(HIBYTE((*off_C00E4230)[9217]), 0);
  sub_C019A590(LOBYTE((*off_C00E4230)[9218]), 32);
  sub_C019A7B0(16, 5);
  sub_C019A7B0(18, 5);
  sub_C019A7B0(20, 5);
  sub_C019A7B0(22, 5);
  sub_C019A7B0(24, 5);
  sub_C019A7B0(26, 5);
  sub_C019A7B0(28, 17);
  return sub_C019A7B0(30, 17);
}
int sub_C01A5300()
{
  int result; 
  int16_t i; 

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= 69 )
      break;
    *((uint8_t *)&(*off_C00E4230)[9084] + i) = BYTE2((*off_C00E4230)[3 * i + 8877]);
  }
  return result;
}
int *sub_C01A5360()
{
  int *result; 

  BYTE2((*off_C00E4230)[5882]) = 0;
  HIBYTE((*off_C00E4230)[5882]) = 0;
  LOBYTE((*off_C00E4230)[5883]) = 91;
  BYTE1((*off_C00E4230)[5883]) = 96;
  BYTE2((*off_C00E4230)[5883]) = 36;
  result = (int *)off_C00E4230;
  HIBYTE((*off_C00E4230)[5883]) = 108;
  return result;
}
int *sub_C01A53C0()
{
  int *result; 

  BYTE1((*off_C00E4230)[9210]) = 18;
  BYTE2((*off_C00E4230)[9210]) = 20;
  HIBYTE((*off_C00E4230)[9210]) = 22;
  LOBYTE((*off_C00E4230)[9211]) = 24;
  BYTE1((*off_C00E4230)[9211]) = 26;
  BYTE2((*off_C00E4230)[9211]) = 28;
  HIBYTE((*off_C00E4230)[9211]) = 30;
  LOBYTE((*off_C00E4230)[9212]) = 2;
  BYTE1((*off_C00E4230)[9212]) = 1;
  BYTE2((*off_C00E4230)[9212]) = 6;
  HIBYTE((*off_C00E4230)[9212]) = 5;
  LOBYTE((*off_C00E4230)[9213]) = 33;
  BYTE1((*off_C00E4230)[9213]) = 4;
  BYTE2((*off_C00E4230)[9213]) = 8;
  HIBYTE((*off_C00E4230)[9213]) = 107;
  LOBYTE((*off_C00E4230)[9214]) = 108;
  BYTE1((*off_C00E4230)[9214]) = 55;
  BYTE2((*off_C00E4230)[9214]) = 35;
  HIBYTE((*off_C00E4230)[9214]) = 59;
  LOBYTE((*off_C00E4230)[9215]) = 39;
  BYTE1((*off_C00E4230)[9215]) = 77;
  BYTE2((*off_C00E4230)[9215]) = 76;
  HIBYTE((*off_C00E4230)[9215]) = 78;
  LOBYTE((*off_C00E4230)[9216]) = 79;
  BYTE1((*off_C00E4230)[9216]) = -83;
  BYTE2((*off_C00E4230)[9216]) = -78;
  HIBYTE((*off_C00E4230)[9216]) = -74;
  LOBYTE((*off_C00E4230)[9217]) = -76;
  BYTE1((*off_C00E4230)[9217]) = -75;
  BYTE2((*off_C00E4230)[9217]) = -77;
  HIBYTE((*off_C00E4230)[9217]) = -27;
  LOBYTE((*off_C00E4230)[9218]) = -19;
  BYTE1((*off_C00E4230)[9218]) = 29;
  BYTE2((*off_C00E4230)[9218]) = -89;
  HIBYTE((*off_C00E4230)[9218]) = -111;
  LOBYTE((*off_C00E4230)[9219]) = 44;
  BYTE1((*off_C00E4230)[9219]) = 122;
  BYTE2((*off_C00E4230)[9219]) = -126;
  HIBYTE((*off_C00E4230)[9219]) = 92;
  LOBYTE((*off_C00E4230)[9220]) = -118;
  BYTE1((*off_C00E4230)[9220]) = 90;
  BYTE2((*off_C00E4230)[9220]) = -120;
  HIBYTE((*off_C00E4230)[9220]) = -121;
  LOBYTE((*off_C00E4230)[9221]) = -125;
  BYTE1((*off_C00E4230)[9221]) = -91;
  BYTE2((*off_C00E4230)[9221]) = -98;
  HIBYTE((*off_C00E4230)[9221]) = 45;
  LOBYTE((*off_C00E4230)[9222]) = 123;
  BYTE1((*off_C00E4230)[9222]) = 120;
  BYTE2((*off_C00E4230)[9222]) = 89;
  HIBYTE((*off_C00E4230)[9222]) = -94;
  LOBYTE((*off_C00E4230)[9223]) = -113;
  BYTE1((*off_C00E4230)[9223]) = -119;
  BYTE2((*off_C00E4230)[9223]) = 124;
  HIBYTE((*off_C00E4230)[9223]) = 127;
  LOBYTE((*off_C00E4230)[9224]) = 9;
  BYTE1((*off_C00E4230)[9224]) = -28;
  BYTE2((*off_C00E4230)[9224]) = -29;
  HIBYTE((*off_C00E4230)[9224]) = 7;
  LOBYTE((*off_C00E4230)[9225]) = -37;
  BYTE1((*off_C00E4230)[9225]) = -39;
  BYTE2((*off_C00E4230)[9225]) = 12;
  HIBYTE((*off_C00E4230)[9225]) = 17;
  LOBYTE((*off_C00E4230)[9226]) = 11;
  BYTE1((*off_C00E4230)[9226]) = 16;
  BYTE2((*off_C00E4230)[9226]) = 10;
  HIBYTE((*off_C00E4230)[9226]) = 15;
  LOBYTE((*off_C00E4230)[9227]) = 13;
  BYTE1((*off_C00E4230)[9227]) = 18;
  BYTE2((*off_C00E4230)[9227]) = 14;
  HIBYTE((*off_C00E4230)[9227]) = 19;
  LOBYTE((*off_C00E4230)[9228]) = 98;
  BYTE1((*off_C00E4230)[9228]) = 103;
  BYTE2((*off_C00E4230)[9228]) = 97;
  HIBYTE((*off_C00E4230)[9228]) = 102;
  LOBYTE((*off_C00E4230)[9229]) = 96;
  BYTE1((*off_C00E4230)[9229]) = 101;
  BYTE2((*off_C00E4230)[9229]) = 99;
  HIBYTE((*off_C00E4230)[9229]) = 104;
  LOBYTE((*off_C00E4230)[9230]) = 100;
  BYTE1((*off_C00E4230)[9230]) = 105;
  BYTE2((*off_C00E4230)[9230]) = 111;
  HIBYTE((*off_C00E4230)[9230]) = 110;
  LOBYTE((*off_C00E4230)[9231]) = 109;
  BYTE1((*off_C00E4230)[9231]) = 112;
  BYTE2((*off_C00E4230)[9231]) = 113;
  HIBYTE((*off_C00E4230)[9231]) = -59;
  LOBYTE((*off_C00E4230)[9232]) = -60;
  BYTE1((*off_C00E4230)[9232]) = -61;
  BYTE2((*off_C00E4230)[9232]) = -58;
  HIBYTE((*off_C00E4230)[9232]) = -57;
  LOBYTE((*off_C00E4230)[9233]) = -43;
  BYTE1((*off_C00E4230)[9233]) = -44;
  BYTE2((*off_C00E4230)[9233]) = -45;
  HIBYTE((*off_C00E4230)[9233]) = -42;
  LOBYTE((*off_C00E4230)[9234]) = -41;
  BYTE2((*off_C00E4230)[9254]) = -73;
  BYTE1((*off_C00E4230)[9234]) = 25;
  HIBYTE((*off_C00E4230)[9254]) = 73;
  LOBYTE((*off_C00E4230)[9255]) = 46;
  BYTE1((*off_C00E4230)[9255]) = -101;
  BYTE2((*off_C00E4230)[9255]) = -86;
  HIBYTE((*off_C00E4230)[9255]) = -82;
  BYTE2((*off_C00E4230)[9234]) = -79;
  HIBYTE((*off_C00E4230)[9234]) = 26;
  LOBYTE((*off_C00E4230)[9235]) = 30;
  BYTE1((*off_C00E4230)[9235]) = 40;
  BYTE2((*off_C00E4230)[9235]) = -65;
  HIBYTE((*off_C00E4230)[9235]) = -62;
  LOBYTE((*off_C00E4230)[9236]) = -66;
  BYTE1((*off_C00E4230)[9236]) = -48;
  BYTE2((*off_C00E4230)[9236]) = -49;
  HIBYTE((*off_C00E4230)[9236]) = -50;
  LOBYTE((*off_C00E4230)[9237]) = -51;
  BYTE1((*off_C00E4230)[9237]) = -47;
  BYTE2((*off_C00E4230)[9237]) = 115;
  HIBYTE((*off_C00E4230)[9237]) = 66;
  LOBYTE((*off_C00E4230)[9238]) = 65;
  BYTE1((*off_C00E4230)[9238]) = 70;
  BYTE2((*off_C00E4230)[9238]) = 69;
  HIBYTE((*off_C00E4230)[9238]) = 68;
  LOBYTE((*off_C00E4230)[9239]) = -96;
  BYTE1((*off_C00E4230)[9239]) = -64;
  BYTE2((*off_C00E4230)[9239]) = -63;
  LOBYTE((*off_C00E4230)[9256]) = -71;
  BYTE1((*off_C00E4230)[9256]) = 83;
  BYTE2((*off_C00E4230)[9256]) = 58;
  HIBYTE((*off_C00E4230)[9256]) = 86;
  LOBYTE((*off_C00E4230)[9257]) = -72;
  HIBYTE((*off_C00E4230)[9239]) = 91;
  LOBYTE((*off_C00E4230)[9240]) = -90;
  BYTE1((*off_C00E4230)[9240]) = 61;
  BYTE2((*off_C00E4230)[9240]) = 47;
  HIBYTE((*off_C00E4230)[9240]) = -112;
  LOBYTE((*off_C00E4230)[9241]) = -46;
  result = (int *)off_C00E4230;
  BYTE1((*off_C00E4230)[9241]) = -67;
  return result;
}
int *sub_C01A5A30()
{
  int *result; 

  BYTE1((*off_C00E4230)[9210]) = 18;
  BYTE2((*off_C00E4230)[9210]) = 20;
  HIBYTE((*off_C00E4230)[9210]) = 22;
  LOBYTE((*off_C00E4230)[9211]) = 24;
  BYTE1((*off_C00E4230)[9211]) = 26;
  BYTE2((*off_C00E4230)[9211]) = 28;
  HIBYTE((*off_C00E4230)[9211]) = 30;
  BYTE2((*off_C00E4230)[9212]) = 6;
  HIBYTE((*off_C00E4230)[9212]) = 5;
  BYTE2((*off_C00E4230)[9213]) = 8;
  LOBYTE((*off_C00E4230)[9214]) = 108;
  BYTE1((*off_C00E4230)[9214]) = 55;
  BYTE2((*off_C00E4230)[9214]) = 35;
  HIBYTE((*off_C00E4230)[9214]) = 59;
  LOBYTE((*off_C00E4230)[9215]) = 39;
  BYTE1((*off_C00E4230)[9215]) = 76;
  BYTE2((*off_C00E4230)[9215]) = 77;
  HIBYTE((*off_C00E4230)[9215]) = 78;
  LOBYTE((*off_C00E4230)[9216]) = 79;
  BYTE1((*off_C00E4230)[9216]) = -83;
  BYTE2((*off_C00E4230)[9216]) = -78;
  HIBYTE((*off_C00E4230)[9216]) = -74;
  LOBYTE((*off_C00E4230)[9217]) = -76;
  BYTE1((*off_C00E4230)[9217]) = -75;
  BYTE2((*off_C00E4230)[9217]) = -77;
  HIBYTE((*off_C00E4230)[9217]) = -27;
  LOBYTE((*off_C00E4230)[9218]) = -25;
  BYTE1((*off_C00E4230)[9257]) = -21;
  BYTE2((*off_C00E4230)[9257]) = -23;
  HIBYTE((*off_C00E4230)[9257]) = -4;
  LOBYTE((*off_C00E4230)[9258]) = -9;
  BYTE1((*off_C00E4230)[9258]) = -19;
  BYTE2((*off_C00E4230)[9258]) = -20;
  HIBYTE((*off_C00E4230)[9258]) = -16;
  BYTE1((*off_C00E4230)[9218]) = 29;
  BYTE2((*off_C00E4230)[9218]) = -89;
  HIBYTE((*off_C00E4230)[9218]) = -111;
  LOBYTE((*off_C00E4230)[9219]) = 44;
  BYTE1((*off_C00E4230)[9219]) = 122;
  BYTE2((*off_C00E4230)[9219]) = -126;
  HIBYTE((*off_C00E4230)[9219]) = 92;
  LOBYTE((*off_C00E4230)[9220]) = -118;
  BYTE1((*off_C00E4230)[9220]) = 90;
  BYTE2((*off_C00E4230)[9220]) = -120;
  HIBYTE((*off_C00E4230)[9220]) = -121;
  LOBYTE((*off_C00E4230)[9221]) = -125;
  BYTE1((*off_C00E4230)[9221]) = -91;
  BYTE2((*off_C00E4230)[9221]) = -98;
  HIBYTE((*off_C00E4230)[9221]) = 45;
  LOBYTE((*off_C00E4230)[9222]) = 123;
  BYTE1((*off_C00E4230)[9222]) = 120;
  BYTE2((*off_C00E4230)[9222]) = 89;
  HIBYTE((*off_C00E4230)[9222]) = -94;
  LOBYTE((*off_C00E4230)[9223]) = -113;
  BYTE1((*off_C00E4230)[9223]) = -119;
  BYTE2((*off_C00E4230)[9223]) = 124;
  HIBYTE((*off_C00E4230)[9223]) = 127;
  LOBYTE((*off_C00E4230)[9224]) = 9;
  BYTE1((*off_C00E4230)[9224]) = -28;
  BYTE2((*off_C00E4230)[9224]) = -29;
  HIBYTE((*off_C00E4230)[9224]) = 7;
  LOBYTE((*off_C00E4230)[9225]) = -37;
  BYTE1((*off_C00E4230)[9225]) = -39;
  BYTE2((*off_C00E4230)[9225]) = 12;
  HIBYTE((*off_C00E4230)[9225]) = 17;
  LOBYTE((*off_C00E4230)[9226]) = 11;
  BYTE1((*off_C00E4230)[9226]) = 16;
  BYTE2((*off_C00E4230)[9226]) = 10;
  HIBYTE((*off_C00E4230)[9226]) = 15;
  LOBYTE((*off_C00E4230)[9227]) = 13;
  BYTE1((*off_C00E4230)[9227]) = 18;
  BYTE2((*off_C00E4230)[9227]) = 14;
  HIBYTE((*off_C00E4230)[9227]) = 19;
  LOBYTE((*off_C00E4230)[9228]) = 98;
  BYTE1((*off_C00E4230)[9228]) = 103;
  BYTE2((*off_C00E4230)[9228]) = 97;
  HIBYTE((*off_C00E4230)[9228]) = 102;
  LOBYTE((*off_C00E4230)[9229]) = 96;
  BYTE1((*off_C00E4230)[9229]) = 101;
  BYTE2((*off_C00E4230)[9229]) = 99;
  HIBYTE((*off_C00E4230)[9229]) = 104;
  LOBYTE((*off_C00E4230)[9230]) = 100;
  BYTE1((*off_C00E4230)[9230]) = 105;
  BYTE2((*off_C00E4230)[9230]) = 111;
  HIBYTE((*off_C00E4230)[9230]) = 110;
  LOBYTE((*off_C00E4230)[9231]) = 109;
  BYTE1((*off_C00E4230)[9231]) = 112;
  BYTE2((*off_C00E4230)[9231]) = 113;
  HIBYTE((*off_C00E4230)[9231]) = -59;
  LOBYTE((*off_C00E4230)[9232]) = -60;
  BYTE1((*off_C00E4230)[9232]) = -61;
  BYTE2((*off_C00E4230)[9232]) = -58;
  HIBYTE((*off_C00E4230)[9232]) = -57;
  LOBYTE((*off_C00E4230)[9233]) = -43;
  BYTE1((*off_C00E4230)[9233]) = -44;
  BYTE2((*off_C00E4230)[9233]) = -45;
  HIBYTE((*off_C00E4230)[9233]) = -42;
  LOBYTE((*off_C00E4230)[9234]) = -41;
  BYTE2((*off_C00E4230)[9254]) = -73;
  BYTE1((*off_C00E4230)[9234]) = 25;
  HIBYTE((*off_C00E4230)[9254]) = 73;
  LOBYTE((*off_C00E4230)[9255]) = 46;
  BYTE1((*off_C00E4230)[9255]) = -101;
  BYTE2((*off_C00E4230)[9255]) = -86;
  HIBYTE((*off_C00E4230)[9255]) = -82;
  BYTE2((*off_C00E4230)[9234]) = -79;
  HIBYTE((*off_C00E4230)[9234]) = 26;
  LOBYTE((*off_C00E4230)[9235]) = 30;
  BYTE1((*off_C00E4230)[9235]) = 40;
  BYTE2((*off_C00E4230)[9235]) = -65;
  HIBYTE((*off_C00E4230)[9235]) = -62;
  LOBYTE((*off_C00E4230)[9236]) = -66;
  BYTE1((*off_C00E4230)[9236]) = -48;
  BYTE2((*off_C00E4230)[9236]) = -49;
  HIBYTE((*off_C00E4230)[9236]) = -50;
  LOBYTE((*off_C00E4230)[9237]) = -51;
  BYTE1((*off_C00E4230)[9237]) = -47;
  BYTE2((*off_C00E4230)[9237]) = 115;
  HIBYTE((*off_C00E4230)[9237]) = 66;
  LOBYTE((*off_C00E4230)[9238]) = 65;
  BYTE1((*off_C00E4230)[9238]) = 70;
  BYTE2((*off_C00E4230)[9238]) = 69;
  HIBYTE((*off_C00E4230)[9238]) = 68;
  LOBYTE((*off_C00E4230)[9239]) = -96;
  BYTE1((*off_C00E4230)[9239]) = -64;
  BYTE2((*off_C00E4230)[9239]) = -63;
  LOBYTE((*off_C00E4230)[9256]) = -71;
  BYTE1((*off_C00E4230)[9256]) = 83;
  BYTE2((*off_C00E4230)[9256]) = 58;
  HIBYTE((*off_C00E4230)[9256]) = 86;
  LOBYTE((*off_C00E4230)[9257]) = -72;
  HIBYTE((*off_C00E4230)[9239]) = 91;
  LOBYTE((*off_C00E4230)[9240]) = -90;
  BYTE1((*off_C00E4230)[9240]) = 61;
  BYTE2((*off_C00E4230)[9240]) = 47;
  HIBYTE((*off_C00E4230)[9240]) = -112;
  LOBYTE((*off_C00E4230)[9241]) = -46;
  result = (int *)off_C00E4230;
  BYTE1((*off_C00E4230)[9241]) = -67;
  return result;
}
int sub_C01A60C0(int a1)
{
  int16_t v1; 
  int v3; 
  int16_t v4; 
  int16_t v5; 
  int16_t v6; 
  int16_t v7; 
  int16_t v8; 
  int16_t v9; 

  LOWORD(a1) = a1 + sub_C019FDA0(8, BYTE1((*off_C00E4230)[5880]));
  v4 = 10 * sub_C01A6380(a1);
  v5 = 16 * (int16_t)(v4 + sub_C01A0100(0)) / 125;
  v6 = v5
     + sub_C019FDA0(9, BYTE1((*off_C00E4230)[5880])) / 2
     + *((uint16_t *)&(*off_C00E4230)[8845] + BYTE1((*off_C00E4230)[5880]));
  v7 = v6 + sub_C01A6280(a1);
  v8 = a1 + *((uint16_t *)&(*off_C00E4230)[8853] + BYTE1((*off_C00E4230)[5880]));
  v9 = v8 + sub_C0190C10(63, 0);
  LOWORD(a1) = v9 + sub_C01A0100(6);
  LOWORD(v3) = v7;
  if ( (int16_t)a1 <= 127 )
  {
    v1 = a1;
    if ( (int16_t)a1 <= 0 )
      v1 = 0;
    HIWORD(v3) = v1;
  }
  else
  {
    HIWORD(v3) = 127;
  }
  return v3;
}
unsigned int sub_C01A6240()
{
  dword_C0159598 = 214013 * dword_C0159598 + 2531011;
  return HIWORD(dword_C0159598) & 0x7F;
}
int16_t sub_C01A6280(uint8_t a1)
{
  int16_t v2; 
  int16_t v3; 

  v2 = sub_C0190C10(65, 0);
  if ( v2 <= 0 )
    v3 = 0;
  else
    v3 = (((130 - a1) * (20 * v2 - 10)) >> 7) + 1;
  LOWORD((*off_C00E4230)[6317]) = sub_C01A6240();
  LOWORD((*off_C00E4230)[5962]) = (*off_C00E4230)[6317];
  LOWORD((*off_C00E4230)[6317]) = sub_C01A6240();
  LOWORD((*off_C00E4230)[6317]) = (uint8_t)LOWORD((*off_C00E4230)[6317]);
  return (v3 * (SLOWORD((*off_C00E4230)[6317]) + (SLOWORD((*off_C00E4230)[6317]) >> 7) - 128)) >> 8;
}
int16_t sub_C01A6380(uint8_t a1)
{
  int16_t v2; 

  switch ( a1 % 12 )
  {
    case 0:
      v2 = sub_C019FDA0(58, BYTE1((*off_C00E4230)[5880]));
      break;
    case 1:
      v2 = sub_C019FDA0(59, BYTE1((*off_C00E4230)[5880]));
      break;
    case 2:
      v2 = sub_C019FDA0(60, BYTE1((*off_C00E4230)[5880]));
      break;
    case 3:
      v2 = sub_C019FDA0(61, BYTE1((*off_C00E4230)[5880]));
      break;
    case 4:
      v2 = sub_C019FDA0(62, BYTE1((*off_C00E4230)[5880]));
      break;
    case 5:
      v2 = sub_C019FDA0(63, BYTE1((*off_C00E4230)[5880]));
      break;
    case 6:
      v2 = sub_C019FDA0(64, BYTE1((*off_C00E4230)[5880]));
      break;
    case 7:
      v2 = sub_C019FDA0(65, BYTE1((*off_C00E4230)[5880]));
      break;
    case 8:
      v2 = sub_C019FDA0(66, BYTE1((*off_C00E4230)[5880]));
      break;
    case 9:
      v2 = sub_C019FDA0(67, BYTE1((*off_C00E4230)[5880]));
      break;
    case 10:
      v2 = sub_C019FDA0(68, BYTE1((*off_C00E4230)[5880]));
      break;
    case 11:
      v2 = sub_C019FDA0(69, BYTE1((*off_C00E4230)[5880]));
      break;
    default:
      v2 = 0;
      break;
  }
  return v2;
}
int sub_C01A6570()
{
  int16_t v0;
  int *v1;
  int v2;
  int16_t i;
  if ( ((*off_C00E4230)[6329] & 0x10000) != 0 )
    sub_C01A40B0();
  LOWORD((*off_C00E4230)[9105]) &= ~0x20u;
  LOWORD((*off_C00E4230)[9105]) &= ~8u;
  sub_C01A3F50();
  sub_C019A590(HIBYTE((*off_C00E4230)[9217]), 0);
  for (;;)
  {
    do
    {
      HIBYTE((*off_C00E4230)[9105]) = 2;
      v0 = (*off_C00E4230)[9105];
      LOBYTE(v0) = v0 | 1;
      LOWORD((*off_C00E4230)[9105]) = v0;
      sub_C018A300();
    }
    while ( HIBYTE((*off_C00E4230)[9105]) == 1 );
    for ( i = 0; i < 69; ++i )
    {
      sub_C01861C0(0, i);
      if ( HIBYTE((*off_C00E4230)[9105]) == 1 )
        break;
    }
    if ( HIBYTE((*off_C00E4230)[9105]) != 1 )
    {
      v1 = sub_C01933E0();
      sub_C01A6960(v1);
      sub_C018A450();
      if ( HIBYTE((*off_C00E4230)[9105]) != 1 )
      {
        sub_C018A320();
        sub_C018DB10();
        if ( HIBYTE((*off_C00E4230)[9105]) != 1 )
        {
          sub_C018A060();
          if ( HIBYTE((*off_C00E4230)[9105]) != 1 )
          {
            LOWORD(v2) = sub_C019A160();
            sub_C0195B00(v2);
          }
        }
      }
    }
    if ( HIBYTE((*off_C00E4230)[9105]) == 1 )
      continue;
    {
      uint8_t *vb = (uint8_t *)(uintptr_t)(*off_C00E4230);
      if ( *(uint8_t *)(vb + 0x62d8) != 2 )
      {
        int b8e42 = *(uint8_t *)(vb + 0x8e42);
        int b8ff4 = *(uint8_t *)(vb + 0x8ff4);
        sub_C019A590(b8ff4, b8e42 * 32767);
      }
    }
    sub_C018A2E0();
    sub_C018A600();
    sub_C018A650();
    LOWORD((*off_C00E4230)[9105]) &= 0xfffeu;
    sub_C01A3F50(0, 0);
    if ( HIBYTE((*off_C00E4230)[9105]) == 1 )
    {
      sub_C01A3F50(0, 3);
      continue;
    }
    HIBYTE((*off_C00E4230)[9105]) = 0;
    sub_C01A9718((*off_C00E4230)[0], 3, 1);
    if ( LOBYTE((*off_C00E4230)[6326]) & 1 )
      sub_C01A40B0(2, 0);
    break;
  }
  return 0;
}
int *sub_C01A6810()
{
  int16_t v0; 
  int *result; 
  int16_t i; 

  v0 = (*off_C00E4230)[9105];
  LOBYTE(v0) = v0 | 1;
  LOWORD((*off_C00E4230)[9105]) = v0;
  sub_C018A300();
  for ( i = 0; i < 69; ++i )
    sub_C01861C0(0, i);
  result = (int *)off_C00E4230;
  LOWORD((*off_C00E4230)[9105]) &= ~1u;
  return result;
}
int sub_C01A6880(int16_t a1)
{
  int16_t v1; 
  int v2; 

  v1 = (*off_C00E4230)[9105];
  LOBYTE(v1) = v1 | 1;
  LOWORD((*off_C00E4230)[9105]) = v1;
  if ( a1 == 0 )
    sub_C018A450();
  sub_C018A320();
  sub_C018DB10();
  sub_C018A060();
  LOWORD(v2) = sub_C019A160();
  sub_C0195B00(v2);
  if ( LOBYTE((*off_C00E4230)[6326]) != 2 )
  {
    int p = (uint8_t)BYTE2((*off_C00E4230)[9104]); /* offset 0x8ff4 */
    int v = (uint8_t)BYTE2((*off_C00E4230)[9104]);
    (void)p; (void)v;
    {
      uint8_t *vb = (uint8_t *)(uintptr_t)(*off_C00E4230);
      int b8e42 = *(uint8_t *)(vb + 0x8e42);
      int b8ff4 = *(uint8_t *)(vb + 0x8ff4);
      sub_C019A590(b8ff4, b8e42 * 32767);
    }
  }
  sub_C018A2E0();
  sub_C018A600();
  sub_C018A650();
  LOWORD((*off_C00E4230)[9105]) &= 0xfffeu;
  return 0;
}
int sub_C01A6940()
{
  sub_C01A6810();
  sub_C01A6880(0);

  return 0;
}
int *sub_C01A6960()
{
  int *result; 

  LOWORD((*off_C00E4230)[9105]) &= ~0x1000u;
  LOWORD((*off_C00E4230)[9105]) &= ~0x800u;
  LOWORD((*off_C00E4230)[9105]) &= ~0x400u;
  result = (int *)off_C00E4230;
  LOWORD((*off_C00E4230)[9105]) &= ~0x200u;
  return result;
}
int *sub_C01A69B0()
{
  int *result; 

  result = (int *)off_C00E4230;
  if ( ((*off_C00E4230)[9105] & 1) == 0 )
    return (int *)sub_C01A69F0();
  return result;
}
int sub_C01A69E0()
{
  return sub_C01A69F0();
}
int *sub_C01A69F0()
{
  int *result; 
  int16_t v1; 
  int16_t v2; 

  result = (int *)off_C00E4230;
  if ( LOBYTE((*off_C00E4230)[6326]) == 0 )
  {
    if ( ((*off_C00E4230)[9105] & 0x1000) != 0 )
    {
      sub_C019A590(BYTE1((*off_C00E4230)[9249]), 0);
      sub_C019A590(BYTE2((*off_C00E4230)[9249]), 0x7FFF);
      return (int *)sub_C019A590(HIBYTE((*off_C00E4230)[9249]), 0);
    }
    else
    {
      v2 = word_C00E9CB0[BYTE1((*off_C00E4230)[5701])];
      v1 = word_C00E9CB0[BYTE2((*off_C00E4230)[5701])];
      sub_C019A590(BYTE1((*off_C00E4230)[9249]), 0x7FFF);
      sub_C019A590(BYTE2((*off_C00E4230)[9249]), v1);
      return (int *)sub_C019A590(HIBYTE((*off_C00E4230)[9249]), v2);
    }
  }
  return result;
}
int64_t sub_C01A6BA0(int16_t a1)
{
  uint16_t w = (uint16_t)a1;
  uint64_t v = ((uint64_t)w << 48) | ((uint64_t)w << 32) | ((uint64_t)w << 16) | (uint64_t)w;
  return (int64_t)v;
}
int sub_C01A6BD0()
{
  xmmword_C0095B30 = pvl_mm_shuffle_ps(pvl_xmm_u32(0x2F800000u), pvl_xmm_u32(0x2F800000u), 0);
  xmmword_C0095B20 = pvl_mm_shuffle_ps(pvl_xmm_u32(0xAF800000u), pvl_xmm_u32(0xAF800000u), 0);
  xmmword_C0095B10 = pvl_mm_shuffle_ps(
                                 pvl_xmm_u32(dword_C01595A0),
                                 pvl_xmm_u32(dword_C01595A0),
                                 0);
  xmmword_C0095B00 = pvl_mm_shuffle_ps(
                                 pvl_xmm_u32(dword_C01595A4),
                                 pvl_xmm_u32(dword_C01595A4),
                                 0);
  xmmword_C0095AF0 = pvl_mm_shuffle_ps(
                                 pvl_xmm_u32(dword_C01595A8),
                                 pvl_xmm_u32(dword_C01595A8),
                                 0);
  return -1350565888;
}
int sub_C01A6C70()
{
  xmmword_C0095AA0 = pvl_mm_shuffle_ps(pvl_xmm_u32(0x40800000u), pvl_xmm_u32(0x40800000u), 0);
  xmmword_C0095AB0 = pvl_mm_shuffle_ps(pvl_xmm_u32(0x41800000u), pvl_xmm_u32(0x41800000u), 0);
  xmmword_C0095AC0 = pvl_mm_shuffle_ps(pvl_xmm_u32(0x3F000000u), pvl_xmm_u32(0x3F000000u), 0);
  xmmword_C0095AD0 = pvl_mm_shuffle_ps(pvl_xmm_u32(0x3C800000u), pvl_xmm_u32(0x3C800000u), 0);
  xmmword_C0095AE0 = pvl_mm_shuffle_ps(pvl_xmm_u32(0x38000000u), pvl_xmm_u32(0x38000000u), 0);
  xmmword_C0095A90 = pvl_mm_shuffle_ps(pvl_xmm_u32(0x40000000u), pvl_xmm_u32(0x40000000u), 0);
  xmmword_C0095A80 = xmmword_C0095A90;
  xmmword_C0095A70 = pvl_mm_shuffle_ps(pvl_xmm_u32(0x3F800000u), pvl_xmm_u32(0x3F800000u), 0);
  xmmword_C0095A60 = xmmword_C0095AC0;
  xmmword_C0095A50 = pvl_mm_shuffle_ps(pvl_xmm_u32(0x3F7FFE00u), pvl_xmm_u32(0x3F7FFE00u), 0);
  xmmword_C0095A40 = pvl_mm_shuffle_ps(pvl_xmm_u32(0xBF800000u), pvl_xmm_u32(0xBF800000u), 0);
  xmmword_C0095A30 = _mm_setzero_ps();
  return 1056964608;
}
void sub_C01A6DAC(int a1, int a2, int a3, int a4, int a5)
{
  dword_C01595B0 = a2;
  if ( a3 != a5 )
    dword_C01595B0 = a5 + a4;
  dword_C01595AC = a3;
}
char *sub_C01A6E3C(intptr_t a1, float *a2, int a3, uint32_t a4, int a5, uint32_t *a6)
{
  int v8; 
  char *v9; 
  double v10; 
  char *result; 
  uint16_t pvl_v12[256]; 
  int v13; 

  if ( a3 != 0 )
  {
    if (a3 > 256) a3 = 256;
    sub_C01A6DE8(1);
    v8 = a3;
    v9 = (char *)pvl_v12;
    do
    {
      v10 = *a2++;
      v13 = (int)v10;
      *(uint16_t *)v9 = (int)v10;
      v9 += 2;
      --v8;
    }
    while ( v8 != 0 );
    {
      int (*fn)() = (int (*)())pvl_fn_ptr(off_C015963C);
      fn((intptr_t)a6, a4, (int)a1);
    }
    return (char *)sub_C01A6DE8(0);
  }
  else
  {
    const uint8_t *a4_host = (const uint8_t *)pvl_host_ptr(a4);
    result = &byte_C01A6B4D[dword_C0159638 +
                            *(const uint32_t *)(const void *)(a4_host + 4 * a5)];
    *a6 = pvl_guest_ptr(result);
  }
  return result;
}
BOOL sub_C01A6EC0(uint32_t *a1, int a2, uint32_t *a3, uint32_t *a4, int a5)
{
  int v5; 
  uint8_t v6; 
  uint8_t v7; 
  uint8_t v8; 
  uint8_t v9; 
  int v10; 
  int v11; 
  uint8_t v12; 
  int v13; 
  int v14; 
  int v15; 
  int v16; 
  uint8_t v17; 
  int v19; 
  int v20; 
  int v21; 
  int v22; 
  int v23; 
  int v24; 
  int v25; 
  int v26; 
  int v27; 

  v26 = 0;
  if ( dword_C0159640 != 0 )
  {
    v5 = 0;
    v19 = *(uint32_t *)dword_C016CF18;
    v20 = *(uint32_t *)(dword_C016CF18 + 4);
    v21 = *(uint32_t *)(dword_C016CF18 + 8);
    v22 = *(uint32_t *)(dword_C016CF18 + 12);
    do
    {
      v23 = *(uint32_t *)(v5 + dword_C016CF18 + 2720);
      v25 = v5;
      do
        v6 = pvl_inbyte(v19);
      while ( (v6 & 1) == 0 );
      v7 = pvl_inbyte(v21);
      pvl_outbyte(v21, v7 | 0x14);
      pvl_outbyte(v22, v23);
      pvl_outbyte(v22, BYTE1(v23));
      pvl_outbyte(v22, BYTE2(v23));
      pvl_outbyte(v22, HIBYTE(v23));
      v5 += 16;
    }
    while ( v25 + 16 < 2656 );
    do
      v8 = pvl_inbyte(v19);
    while ( (v8 & 1) == 0 );
    v9 = pvl_inbyte(v21);
    pvl_outbyte(v21, v9 & 0xE9 | 2);
    pvl_outbyte(v22, a2);
    pvl_outbyte(v22, BYTE1(a2));
    pvl_outbyte(v22, BYTE2(a2));
    pvl_outbyte(v22, HIBYTE(a2));
    v10 = a5;
    v27 = a5 - 1;
    if ( v10 != 0 )
    {
      v11 = 0;
      do
      {
        do
          v12 = pvl_inbyte(v19);
        while ( (v12 & 4) == 0 );
        LOBYTE(v10) = pvl_inbyte(v20);
        v13 = pvl_rotr32(v10, 8);
        LOBYTE(v13) = pvl_inbyte(v20);
        v14 = pvl_rotr32(v13, 8);
        LOBYTE(v14) = pvl_inbyte(v20);
        v15 = pvl_rotr32(v14, 8);
        LOBYTE(v15) = pvl_inbyte(v20);
        v24 = pvl_rotr32(v15, 8);
        *a4 = v24;
        v16 = v27;
        v11 |= v24;
        v10 = --v27;
        a4 = (uint32_t *)((char *)a4 + 2);
      }
      while ( v16 != 0 );
      v26 = v11;
    }
    if ( *a3 != 0 )
      *a1 = v26;
    do
      v17 = pvl_inbyte(v19);
    while ( (v17 & 1) == 0 );
    pvl_outbyte(v21, 0);
  }
  return v26 != 0;
}
BOOL sub_C01A7020(uint32_t *a1, int a2)
{
  int v2; 
  unsigned int v3; 
  uint32_t *v4; 
  uint8_t *v5; 
  BOOL result; 
  int vars0; 

  if ( dword_C015972C == 0 )
    return false;
  dword_C0159728 = 1;
  *(uint8_t *)dword_C0159724 |= 1u;
  v2 = *(uint32_t *)&((uint8_t*)&byte_C015971C)[4];
  v3 = ((unsigned int)dword_C016D2D0 + *(uint32_t *)byte_C015971C) & 0xFFFFFFF8;
  v4 = (uint32_t *)pvl_host_ptr(v3);
  v5 = (uint8_t *)pvl_host_ptr(((unsigned int)&dword_C015C490[1] + 3) & 0xFFFFFFF8);
  if ( *v5 == 0 )
  {
    (((int (*)())pvl_fn_ptr(off_C01596B8)))(
      v3,
      (float *)A(0x159650u),
      dword_C015964C,
      (unsigned int)pvl_low_function_thunk((void *)&sub_C01A98D8),
      (int)dword_C01AA734,
      (uint32_t *)pvl_host_ptr(v3));
    v5 = (uint8_t *)pvl_host_ptr(v3);
    v4 = (uint32_t *)pvl_host_ptr(((unsigned int)&dword_C015C490[1] + 3) & 0xFFFFFFF8);
  }
  (((int (*)())pvl_fn_ptr(off_C01596B8)))(v3, (float *)A(0x1596c0u), dword_C01596BC, (unsigned int)v5, v2, v4);
  (((int (*)())pvl_fn_ptr(off_C0159648)))((int)(uintptr_t)A(0x159650u), dword_C015964C, (int)pvl_low_function_thunk((void *)&sub_C01A98D8), (int)dword_C01AA734, v3);
  dword_C0159644 = v3;
  result = sub_C01A6EC0(&vars0, v3, (uint32_t *)pvl_host_ptr(off_C01A711D), a1, a2);
  dword_C0159728 = 0;
  return result;
}
int pvl_generated_b(uintptr_t *a1, int a2, int frames, int a4);
BOOL sub_C01A71A0(uintptr_t *a1, int a2, int a3, int a4)
{
  if (dword_C015972C == 0) return 0;
  return pvl_generated_b(a1, a2, a3, a4);
}

uint32_t *sub_C01A733E()
{
  uintptr_t v0;
  uintptr_t v1;
  int i; 
  uint32_t *result; 

  v0 = dword_C016CF18;
  v1 = dword_C016CF18;
  dword_C015972C = 0;
  dword_C0159640 = 0;
  for ( i = -2656; i != 0; i += 16 )
    *(uint32_t *)(i + v0 + 5376) = 0;
  result = (uint32_t *)(uintptr_t)v1;
  do
    *result++ = 0;
  while ( v1 + 36 > (uintptr_t)result );
  return result;
}
int sub_C01A7384()
{
  uintptr_t v0;

  v0 = dword_C016CF18;
  *(uint8_t *)(dword_C016CF18 + 5872) = 0;
  *(uint8_t *)(v0 + 5873) = 0;
  *(uint8_t *)(v0 + 5874) = 0;
  *(uint8_t *)(v0 + 5875) = 0;
  *(uint32_t *)(v0 + 5888) = 15;
  return 0;
}
int sub_C01A73C2(uintptr_t *a1, int a2)
{
  int v2; 
  int *i; 
  int j; 
  int k; 
  int v6; 
  __m128 *v7; 
  int result; 
  int *m; 
  int *v11; 
  __m128 v12; 
  uint32_t *v13; 
  uintptr_t v15;
  __m128 v16; 
  __m128 v17; 
  float v18; 
  int v19; 
  void *vars0; 
  void *retaddr = NULL; 

  vars0 = retaddr;
  v2 = 0;
  for ( i = &dword_C0000000[12];
        v2 < a2;
        qword_C016CF24 = pvl_m64_to_u64(_m_psubw(pvl_m64_from_u64(qword_C016CF24), *(__m64 *)&dword_C0159730)) )
  {
    ++v2;
    if ( ((uint32_t*)&dword_C0159730)[2] != 0 )
      ((void (*)(void))pvl_fn_ptr(((uint32_t*)&dword_C0159730)[2]))();
    for ( j = 3; j >= 0; --j )
    {
      switch ( *(uint16_t *)(dword_C016CF18 + 2 * j + 305728) )
      {
        case 2:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959C0 + j);
          break;
        case 3:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959D0 + j);
          break;
        case 4:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959E0 + j);
          break;
        case 5:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959F0 + j);
          break;
        case 6:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C0095A00 + j);
          break;
        default:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959B0 + j);
          break;
      }
    }
    for ( k = 3; k >= 0; --k )
    {
      v6 = *(int16_t *)(dword_C016CF18 + 2 * k + 305736);
      switch ( (uint16_t)v6 )
      {
        case 2:
          ((uint32_t*)&dword_C0095A10)[k + 4] = *((uint32_t *)&xmmword_C00959C0 + k);
          break;
        case 3:
          ((uint32_t*)&dword_C0095A10)[k + 4] = *((uint32_t *)&xmmword_C00959D0 + k);
          break;
        case 4:
          ((uint32_t*)&dword_C0095A10)[k + 4] = *((uint32_t *)&xmmword_C00959E0 + k);
          break;
        case 5:
          ((uint32_t*)&dword_C0095A10)[k + 4] = *((uint32_t *)&xmmword_C00959F0 + k);
          break;
        case 6:
          ((uint32_t*)&dword_C0095A10)[k + 4] = *((uint32_t *)&xmmword_C0095A00 + k);
          break;
        default:
          ((uint32_t*)&dword_C0095A10)[k + 4] = *((uint32_t *)&xmmword_C00959B0 + k);
          break;
      }
    }
    v7 = (__m128 *)i;
    i += 8;
    sub_C01AA874(v7);
    LODWORD(qword_C016CF1C) = qword_C016CF1C - 1;
  }
  result = a2;
  v19 = 0;
  LODWORD(qword_C016CF1C) = a2 + qword_C016CF1C;
  for ( m = &dword_C0000000[12]; v19 < a2; ++v19 )
  {
    v11 = m;
    m += 8;
    v12 = sub_C01AADB8(v11, a1);
    *(__m128 *)(dword_C016CF18 + 5920) = v12;
    v18 = pvl_scalar_sum4_mul_nearest(v12, *(float *)&dword_C01595A8);
    v13 = a1++;
    *v13 += pvl_fistp_round((double)v18);
    v16 = _mm_or_ps(
            _mm_cmplt_ps(*(__m128 *)(dword_C016CF18 + 5920), xmmword_C0000050),
            _mm_cmpnle_ps(*(__m128 *)(dword_C016CF18 + 5920), xmmword_C0000060));
    v17 = _mm_or_ps(_mm_cmplt_ps(v16, xmmword_C0095B20), _mm_cmpnle_ps(v16, xmmword_C0095B30));
    if ( pvl_mm_lane_i32(v17,0) == 0 && __PAIR64__(pvl_mm_lane_u32(v17,1), 0) == pvl_mm_lane_u32(v17,2) && pvl_mm_lane_i32(v17,3) == 0 )
    {
      v15 = dword_C016CF18;
      if ( *(int *)(dword_C016CF18 + 5900) > 0 )
      {
        --*(uint32_t *)(dword_C016CF18 + 5900);
        v15 = dword_C016CF18;
      }
      *(uint32_t *)(v15 + 305872) = 0;
    }
    else
    {
      *(uint32_t *)(dword_C016CF18 + 5900) = 2205;
    }
    LODWORD(qword_C016CF1C) = qword_C016CF1C - 1;
    result = a2;
  }
  return result;
}
int sub_C01A769E(uintptr_t *a1, int a2, __m128 *a3, int a4)
{
  int v4; 
  int *i; 
  int j; 
  int k; 
  int v8; 
  __m128 *v9; 
  int result; 
  __m128 v11; 
  __m128 v12; 
  __m128 v13; 
  __m128 v14; 
  __m128 v15; 
  __m128 v16; 
  __m128 v17; 
  uint16_t *v18; 
  __m64 v19; 
  __m64 v20; 
  __m64 v21; 
  __m64 v22; 
  __m64 v23; 
  __m128 v24; 
  __m128 v25; 
  uint16_t *v26; 
  uint16_t *v27; 
  __m64 v28; 
  __m64 v29; 
  __m64 v30; 
  __m64 v31; 
  __m64 v32; 
  __m64 v33; 
  __m64 v34; 
  __m64 v35; 
  __m64 v36; 
  __m128 v37; 
  __m64 v38; 
  __m64 v39; 
  __m64 v40; 
  int16_t v41; 
  uintptr_t v43;
  int *v44; 
  __m128 v45; 
  __m128 v46; 
  int *v47; 
  int v48; 
  void *vars0; 
  void *retaddr = NULL; 

  vars0 = retaddr;
  v4 = 0;
  for ( i = &dword_C0000000[12];
        v4 < a4;
        qword_C016CF24 = pvl_m64_to_u64(_m_psubw(pvl_m64_from_u64(qword_C016CF24), *(__m64 *)&dword_C0159730)) )
  {
    ++v4;
    if ( ((uint32_t*)&dword_C0159730)[2] != 0 )
      ((void (*)(void))pvl_fn_ptr(((uint32_t*)&dword_C0159730)[2]))();
    for ( j = 3; j >= 0; --j )
    {
      switch ( *(uint16_t *)(dword_C016CF18 + 2 * j + 305728) )
      {
        case 2:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959C0 + j);
          break;
        case 3:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959D0 + j);
          break;
        case 4:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959E0 + j);
          break;
        case 5:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959F0 + j);
          break;
        case 6:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C0095A00 + j);
          break;
        default:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959B0 + j);
          break;
      }
    }
    for ( k = 3; k >= 0; --k )
    {
      v8 = *(int16_t *)(dword_C016CF18 + 2 * k + 305736);
      switch ( (uint16_t)v8 )
      {
        case 2:
          ((uint32_t*)&dword_C0095A10)[k + 4] = *((uint32_t *)&xmmword_C00959C0 + k);
          break;
        case 3:
          ((uint32_t*)&dword_C0095A10)[k + 4] = *((uint32_t *)&xmmword_C00959D0 + k);
          break;
        case 4:
          ((uint32_t*)&dword_C0095A10)[k + 4] = *((uint32_t *)&xmmword_C00959E0 + k);
          break;
        case 5:
          ((uint32_t*)&dword_C0095A10)[k + 4] = *((uint32_t *)&xmmword_C00959F0 + k);
          break;
        case 6:
          ((uint32_t*)&dword_C0095A10)[k + 4] = *((uint32_t *)&xmmword_C0095A00 + k);
          break;
        default:
          ((uint32_t*)&dword_C0095A10)[k + 4] = *((uint32_t *)&xmmword_C00959B0 + k);
          break;
      }
    }
    v9 = (__m128 *)i;
    i += 8;
    sub_C01AA874(v9);
    LODWORD(qword_C016CF1C) = qword_C016CF1C - 1;
  }
  result = a4;
  v47 = &dword_C0000000[12];
  LODWORD(qword_C016CF1C) = a4 + qword_C016CF1C;
  if ( a4 > 0 )
  {
    v48 = a2;
    do
    {
      v44 = v47;
      v47 += 8;
      v11 = sub_C01AADB8(v44, i);
      *(__m128 *)(dword_C016CF18 + 5920) = v11;
      v12 = _mm_mul_ps(_mm_and_ps(v11, *(__m128 *)(dword_C016CF18 + 5936)), xmmword_C0095AF0);
      v13 = a3[2];
      v14 = a3[3];
      v15 = a3[4];
      v16 = _mm_mul_ps(*a3, v12);
      v17 = _mm_mul_ps(a3[1], v12);
      v18 = (uint16_t *)(*a1 + 4 * v48);
      v19 = _m_paddd(_mm_cvt_ps2pi(v16), _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v16, v16, 14)));
      v20 = _m_paddd(_mm_cvt_ps2pi(v17), _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v17, v17, 14)));
      v21 = _m_paddd(v19, _m_psrlqi(v19, 0x20u));
      v22 = _m_paddd(v20, _m_psrlqi(v20, 0x20u));
      v23 = _m_paddsw(_mm_cvtsi32_si64(v18[1]), _m_packssdw(v22, v22));
      *v18 = _mm_cvtsi64_si32(_m_paddsw(_mm_cvtsi32_si64(*v18), _m_packssdw(v21, v21)));
      v18[1] = _mm_cvtsi64_si32(v23);
      v24 = _mm_mul_ps(v13, v12);
      v25 = _mm_mul_ps(v14, v12);
      v26 = (uint16_t *)(a1[1] + 4 * v48);
      v27 = (uint16_t *)(a1[2] + 4 * v48);
      v28 = _mm_cvtsi32_si64(*v27);
      v29 = _mm_cvtsi32_si64(v27[1]);
      v30 = _m_paddd(_mm_cvt_ps2pi(v24), _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v24, v24, 14)));
      v31 = _m_paddd(_mm_cvt_ps2pi(v25), _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v25, v25, 14)));
      v32 = _m_paddd(v30, _m_psrlqi(v30, 0x20u));
      v33 = _m_paddd(v31, _m_psrlqi(v31, 0x20u));
      v34 = _m_packssdw(v32, v32);
      v35 = _m_packssdw(v33, v33);
      v36 = _m_paddsw(_mm_cvtsi32_si64(v26[1]), v34);
      *v26 = _mm_cvtsi64_si32(_m_paddsw(_mm_cvtsi32_si64(*v26), v34));
      v26[1] = _mm_cvtsi64_si32(v36);
      *v27 = _mm_cvtsi64_si32(_m_paddsw(v28, v35));
      v27[1] = _mm_cvtsi64_si32(_m_paddsw(v29, v35));
      v37 = _mm_mul_ps(v15, v12);
      i = (int *)(a1[3] + 4 * v48);
      v38 = _m_paddd(_mm_cvt_ps2pi(v37), _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v37, v37, 14)));
      v39 = _m_paddd(v38, _m_psrlqi(v38, 0x20u));
      v40 = _m_packssdw(v39, v39);
      v41 = _mm_cvtsi64_si32(_m_paddsw(_mm_cvtsi32_si64(*((uint16_t *)i + 1)), v40));
      *(uint16_t *)i = _mm_cvtsi64_si32(_m_paddsw(_mm_cvtsi32_si64(*(uint16_t *)i), v40));
      *((uint16_t *)i + 1) = v41;
      _m_empty();
      v45 = _mm_or_ps(
              _mm_cmplt_ps(*(__m128 *)(dword_C016CF18 + 5920), xmmword_C0000050),
              _mm_cmpnle_ps(*(__m128 *)(dword_C016CF18 + 5920), xmmword_C0000060));
      v46 = _mm_or_ps(_mm_cmplt_ps(v45, xmmword_C0095B20), _mm_cmpnle_ps(v45, xmmword_C0095B30));
      if ( pvl_mm_lane_i32(v46,0) == 0 && __PAIR64__(pvl_mm_lane_u32(v46,1), 0) == pvl_mm_lane_u32(v46,2) && pvl_mm_lane_i32(v46,3) == 0 )
      {
        v43 = dword_C016CF18;
        if ( *(int *)(dword_C016CF18 + 5900) > 0 )
        {
          --*(uint32_t *)(dword_C016CF18 + 5900);
          v43 = dword_C016CF18;
        }
        *(uint32_t *)(v43 + 305872) = 0;
      }
      else
      {
        *(uint32_t *)(dword_C016CF18 + 5900) = 2205;
      }
      LODWORD(qword_C016CF1C) = qword_C016CF1C - 1;
      result = a2 + a4;
      ++v48;
    }
    while ( v48 < a2 + a4 );
  }
  return result;
}
int sub_C01A7AEA(uintptr_t *a1, int a2)
{
  int v2; 
  int *i; 
  int j; 
  int v5; 
  __m128 *v6; 
  int result; 
  int *k; 
  int *v10; 
  __m128 v11; 
  uint32_t *v12; 
  uintptr_t v14;
  __m128 v15; 
  __m128 v16; 
  float v17; 
  int v18; 
  void *vars0; 
  void *retaddr = NULL; 

  vars0 = retaddr;
  v2 = 0;
  for ( i = &dword_C0000000[12];
        v2 < a2;
        qword_C016CF24 = pvl_m64_to_u64(_m_psubw(pvl_m64_from_u64(qword_C016CF24), *(__m64 *)&dword_C0159730)) )
  {
    ++v2;
    if ( ((uint32_t*)&dword_C0159730)[2] != 0 )
      ((void (*)(void))pvl_fn_ptr(((uint32_t*)&dword_C0159730)[2]))();
    for ( j = 3; j >= 0; --j )
    {
      v5 = *(int16_t *)(dword_C016CF18 + 2 * j + 305736);
      switch ( (uint16_t)v5 )
      {
        case 2:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959C0 + j);
          break;
        case 3:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959D0 + j);
          break;
        case 4:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959E0 + j);
          break;
        case 5:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959F0 + j);
          break;
        case 6:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C0095A00 + j);
          break;
        default:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959B0 + j);
          break;
      }
    }
    v6 = (__m128 *)i;
    i += 8;
    sub_C01AA874(v6);
    LODWORD(qword_C016CF1C) = qword_C016CF1C - 1;
  }
  result = a2;
  v18 = 0;
  LODWORD(qword_C016CF1C) = a2 + qword_C016CF1C;
  for ( k = &dword_C0000000[12]; v18 < a2; ++v18 )
  {
    v10 = k;
    k += 8;
    v11 = sub_C01AADB8(v10, a1);
    *(__m128 *)(dword_C016CF18 + 5920) = v11;
    v17 = pvl_scalar_sum4_mul_nearest(v11, *(float *)&dword_C01595A8);
    v12 = a1++;
    *v12 += pvl_fistp_round((double)v17);
    v15 = _mm_or_ps(
            _mm_cmplt_ps(*(__m128 *)(dword_C016CF18 + 5920), xmmword_C0000050),
            _mm_cmpnle_ps(*(__m128 *)(dword_C016CF18 + 5920), xmmword_C0000060));
    v16 = _mm_or_ps(_mm_cmplt_ps(v15, xmmword_C0095B20), _mm_cmpnle_ps(v15, xmmword_C0095B30));
    if ( pvl_mm_lane_i32(v16,0) == 0 && __PAIR64__(pvl_mm_lane_u32(v16,1), 0) == pvl_mm_lane_u32(v16,2) && pvl_mm_lane_i32(v16,3) == 0 )
    {
      v14 = dword_C016CF18;
      if ( *(int *)(dword_C016CF18 + 5900) > 0 )
      {
        --*(uint32_t *)(dword_C016CF18 + 5900);
        v14 = dword_C016CF18;
      }
      *(uint32_t *)(v14 + 305872) = 0;
    }
    else
    {
      *(uint32_t *)(dword_C016CF18 + 5900) = 2205;
    }
    LODWORD(qword_C016CF1C) = qword_C016CF1C - 1;
    result = a2;
  }
  return result;
}
int sub_C01A7D3A(uintptr_t *a1, int a2, __m128 *a3, int a4)
{
  int v4; 
  int *i; 
  int j; 
  int v7; 
  __m128 *v8; 
  int result; 
  __m128 v10; 
  __m128 v11; 
  __m128 v12; 
  __m128 v13; 
  __m128 v14; 
  __m128 v15; 
  __m128 v16; 
  uint16_t *v17; 
  __m64 v18; 
  __m64 v19; 
  __m64 v20; 
  __m64 v21; 
  __m64 v22; 
  __m128 v23; 
  __m128 v24; 
  uint16_t *v25; 
  uint16_t *v26; 
  __m64 v27; 
  __m64 v28; 
  __m64 v29; 
  __m64 v30; 
  __m64 v31; 
  __m64 v32; 
  __m64 v33; 
  __m64 v34; 
  __m64 v35; 
  __m128 v36; 
  __m64 v37; 
  __m64 v38; 
  __m64 v39; 
  int16_t v40; 
  uintptr_t v42;
  int *v43; 
  __m128 v44; 
  __m128 v45; 
  int *v46; 
  int v47; 
  void *vars0; 
  void *retaddr = NULL; 

  vars0 = retaddr;
  v4 = 0;
  for ( i = &dword_C0000000[12];
        v4 < a4;
        qword_C016CF24 = pvl_m64_to_u64(_m_psubw(pvl_m64_from_u64(qword_C016CF24), *(__m64 *)&dword_C0159730)) )
  {
    ++v4;
    if ( ((uint32_t*)&dword_C0159730)[2] != 0 )
      ((void (*)(void))pvl_fn_ptr(((uint32_t*)&dword_C0159730)[2]))();
    for ( j = 3; j >= 0; --j )
    {
      v7 = *(int16_t *)(dword_C016CF18 + 2 * j + 305736);
      switch ( (uint16_t)v7 )
      {
        case 2:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959C0 + j);
          break;
        case 3:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959D0 + j);
          break;
        case 4:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959E0 + j);
          break;
        case 5:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959F0 + j);
          break;
        case 6:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C0095A00 + j);
          break;
        default:
          ((uint32_t*)&dword_C0095A10)[j] = *((uint32_t *)&xmmword_C00959B0 + j);
          break;
      }
    }
    v8 = (__m128 *)i;
    i += 8;
    sub_C01AA874(v8);
    LODWORD(qword_C016CF1C) = qword_C016CF1C - 1;
  }
  result = a4;
  v46 = &dword_C0000000[12];
  LODWORD(qword_C016CF1C) = a4 + qword_C016CF1C;
  if ( a4 > 0 )
  {
    v47 = a2;
    do
    {
      v43 = v46;
      v46 += 8;
      v10 = sub_C01AADB8(v43, i);
      *(__m128 *)(dword_C016CF18 + 5920) = v10;
      v11 = _mm_mul_ps(_mm_and_ps(v10, *(__m128 *)(dword_C016CF18 + 5936)), xmmword_C0095AF0);
      v12 = a3[2];
      v13 = a3[3];
      v14 = a3[4];
      v15 = _mm_mul_ps(*a3, v11);
      v16 = _mm_mul_ps(a3[1], v11);
      v17 = (uint16_t *)(*a1 + 4 * v47);
      v18 = _m_paddd(_mm_cvt_ps2pi(v15), _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v15, v15, 14)));
      v19 = _m_paddd(_mm_cvt_ps2pi(v16), _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v16, v16, 14)));
      v20 = _m_paddd(v18, _m_psrlqi(v18, 0x20u));
      v21 = _m_paddd(v19, _m_psrlqi(v19, 0x20u));
      v22 = _m_paddsw(_mm_cvtsi32_si64(v17[1]), _m_packssdw(v21, v21));
      *v17 = _mm_cvtsi64_si32(_m_paddsw(_mm_cvtsi32_si64(*v17), _m_packssdw(v20, v20)));
      v17[1] = _mm_cvtsi64_si32(v22);
      v23 = _mm_mul_ps(v12, v11);
      v24 = _mm_mul_ps(v13, v11);
      v25 = (uint16_t *)(a1[1] + 4 * v47);
      v26 = (uint16_t *)(a1[2] + 4 * v47);
      v27 = _mm_cvtsi32_si64(*v26);
      v28 = _mm_cvtsi32_si64(v26[1]);
      v29 = _m_paddd(_mm_cvt_ps2pi(v23), _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v23, v23, 14)));
      v30 = _m_paddd(_mm_cvt_ps2pi(v24), _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v24, v24, 14)));
      v31 = _m_paddd(v29, _m_psrlqi(v29, 0x20u));
      v32 = _m_paddd(v30, _m_psrlqi(v30, 0x20u));
      v33 = _m_packssdw(v31, v31);
      v34 = _m_packssdw(v32, v32);
      v35 = _m_paddsw(_mm_cvtsi32_si64(v25[1]), v33);
      *v25 = _mm_cvtsi64_si32(_m_paddsw(_mm_cvtsi32_si64(*v25), v33));
      v25[1] = _mm_cvtsi64_si32(v35);
      *v26 = _mm_cvtsi64_si32(_m_paddsw(v27, v34));
      v26[1] = _mm_cvtsi64_si32(_m_paddsw(v28, v34));
      v36 = _mm_mul_ps(v14, v11);
      i = (int *)(a1[3] + 4 * v47);
      v37 = _m_paddd(_mm_cvt_ps2pi(v36), _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v36, v36, 14)));
      v38 = _m_paddd(v37, _m_psrlqi(v37, 0x20u));
      v39 = _m_packssdw(v38, v38);
      v40 = _mm_cvtsi64_si32(_m_paddsw(_mm_cvtsi32_si64(*((uint16_t *)i + 1)), v39));
      *(uint16_t *)i = _mm_cvtsi64_si32(_m_paddsw(_mm_cvtsi32_si64(*(uint16_t *)i), v39));
      *((uint16_t *)i + 1) = v40;
      _m_empty();
      v44 = _mm_or_ps(
              _mm_cmplt_ps(*(__m128 *)(dword_C016CF18 + 5920), xmmword_C0000050),
              _mm_cmpnle_ps(*(__m128 *)(dword_C016CF18 + 5920), xmmword_C0000060));
      v45 = _mm_or_ps(_mm_cmplt_ps(v44, xmmword_C0095B20), _mm_cmpnle_ps(v44, xmmword_C0095B30));
      if ( pvl_mm_lane_i32(v45,0) == 0 && __PAIR64__(pvl_mm_lane_u32(v45,1), 0) == pvl_mm_lane_u32(v45,2) && pvl_mm_lane_i32(v45,3) == 0 )
      {
        v42 = dword_C016CF18;
        if ( *(int *)(dword_C016CF18 + 5900) > 0 )
        {
          --*(uint32_t *)(dword_C016CF18 + 5900);
          v42 = dword_C016CF18;
        }
        *(uint32_t *)(v42 + 305872) = 0;
      }
      else
      {
        *(uint32_t *)(dword_C016CF18 + 5900) = 2205;
      }
      LODWORD(qword_C016CF1C) = qword_C016CF1C - 1;
      result = a2 + a4;
      ++v47;
    }
    while ( v47 < a2 + a4 );
  }
  return result;
}
char sub_C01A8150(uint8_t *a1)
{
  int *i; 
  int *v3; 
  uint8_t *v4; 
  char *v5; 
  char *v6; 
  char *v7; 
  char *v8; 
  char *v9; 
  char *j; 
  char *v11; 
  char *v12; 
  char *v13; 
  char *v14; 
  char *v15; 
  char *v16; 
  char *v17; 
  char *k; 
  char *v19; 
  char *v20; 
  char *v21; 
  char *v22; 
  char *v23; 
  char *v24; 
  char *v25; 
  char *m; 
  char *v27; 
  char *v28; 

  for ( i = (int *)pvl_host_ptr(dword_C0095C60); *(uint8_t *)i != 0; *v4 = *(uint8_t *)v3 )
  {
    v3 = i;
    v4 = a1;
    i = (int *)((char *)i + 1);
    ++a1;
  }
  v5 = aPoly;
  *a1 = 0;
  v6 = a1;
  if ( aPoly[0] != 0 )
  {
    do
    {
      v7 = v5;
      v8 = a1;
      ++v5;
      ++a1;
      *v8 = *v7;
    }
    while ( *v5 != 0 );
    v6 = a1;
  }
  v9 = v6;
  *v6 = 0;
  for ( j = asc_C0095C80; *j != 0; *v12 = *v11 )
  {
    v11 = j;
    v12 = v9;
    ++j;
    ++v9;
  }
  v13 = aVer;
  *v9 = 0;
  v14 = v9;
  if ( aVer[0] != 0 )
  {
    do
    {
      v15 = v13;
      v16 = v9;
      ++v13;
      ++v9;
      *v16 = *v15;
    }
    while ( *v13 != 0 );
    v14 = v9;
  }
  v17 = v14;
  *v14 = 0;
  for ( k = a050d; *k != 0; *v20 = *v19 )
  {
    v19 = k;
    v20 = v17;
    ++k;
    ++v17;
  }
  v21 = aNew;
  *v17 = 0;
  v22 = v17;
  if ( aNew[0] != 0 )
  {
    do
    {
      v23 = v21;
      v24 = v17;
      ++v21;
      ++v17;
      *v24 = *v23;
    }
    while ( *v21 != 0 );
    v22 = v17;
  }
  v25 = v22;
  *v22 = 0;
  for ( m = aKatmai; *m != 0; *v28 = *v27 )
  {
    v27 = m;
    v28 = v25;
    ++m;
    ++v25;
  }
  *v25 = 0;
  return 0;
}
int sub_C01A8260()
{
  unsigned int v0; 
  int i; 
  int j; 
  unsigned int v3; 
  int k; 
  int v5; 
  int v6; 
  int *v7; 
  uint32_t *v8; 
  uintptr_t v9;
  int v10; 
  int v11; 
  int v12; 
  uint32_t *v13; 
  uintptr_t v14;
  int v15; 
  int v16; 
  int v17; 
  uintptr_t v18;
  uint32_t *v19; 
  uintptr_t v20;
  int v21; 
  int v22; 
  int v23; 
  int v24; 
  int n; 
  char v26; 
  int *v27; 
  float *v29; 
  int v30; 
  int v31; 
  int m; 
  int v33; 

  if ( dword_C015977C == 0 )
  {
    v0 = pvl_readeflags();
    pvl_disable();
    for ( i = dword_C0159778; dword_C0159778 != 0; i = dword_C0159778 )
    {
      pvl_enable();
      dword_C0159774 = dword_C0159774 == 0;
      pvl_disable();
    }
    dword_C0159778 = i + 1;
    pvl_writeeflags(v0);
    for ( j = 0; j < 2; ++j )
    {
      xmmword_C0000060 = pvl_mm_shuffle_ps(pvl_xmm_u32(0x38000000u), pvl_xmm_u32(0x38000000u), 0);
      xmmword_C0000050 = pvl_mm_shuffle_ps(pvl_xmm_u32(0xB8000000u), pvl_xmm_u32(0xB8000000u), 0);
      PVL_SET_CTX(&dword_C0000070[76472 * j]);
      memset(&dword_C0000070[76472 * j], 0, 0x4AAE0u);
      *(uint64_t *)(dword_C016CF18 + 305728) = sub_C01A6BA0(1);
      *(uint64_t *)(dword_C016CF18 + 305736) = sub_C01A6BA0(1);
      if ( sub_C01A7384() == 0 && sub_C01ABA70() == 0 && sub_C01AEBBC() == 0 && sub_C01AAC28() == 0 )
        sub_C01AB868();
    }
    sub_C01A6BD0();
    sub_C01A6C70();
    dword_C015977C = 1;
    --dword_C0159778;
  }
  v3 = pvl_readeflags();
  pvl_disable();
  for ( k = dword_C0159778; dword_C0159778 != 0; k = dword_C0159778 )
  {
    pvl_enable();
    dword_C0159774 = dword_C0159774 == 0;
    pvl_disable();
  }
  dword_C0159778 = k + 1;
  pvl_writeeflags(v3);
  pvl_nullsub_1();
  v5 = 0;
  do
  {
    PVL_SET_CTX(&dword_C0000070[76472 * v5]);
    v6 = sub_C01AEBE0();
    sub_C01AC830(v6);
    ++v5;
    *(__m128 *)(dword_C016CF18 + 305808) = _mm_setzero_ps();
    *(uint32_t *)(dword_C016CF18 + 5884) = 0;
    *(uint32_t *)(dword_C016CF18 + 5888) = 15;
    *(uint32_t *)(dword_C016CF18 + 5908) = 0;
    *(uint32_t *)(dword_C016CF18 + 5896) = 0;
    *(uint32_t *)(dword_C016CF18 + 5892) = 0;
    *(uint32_t *)(dword_C016CF18 + 5900) = 0;
    *(uint32_t *)(dword_C016CF18 + 305872) = 0;
  }
  while ( v5 < 2 );
  xmmword_C0095A00 = _mm_setzero_ps();
  LODWORD(qword_C016CF1C) = 0;
  xmmword_C00959F0 = _mm_setzero_ps();
  xmmword_C00959E0 = _mm_setzero_ps();
  xmmword_C00959D0 = _mm_setzero_ps();
  xmmword_C00959C0 = _mm_setzero_ps();
  xmmword_C00959B0 = _mm_setzero_ps();
  qword_C016CF24 = sub_C01A6BA0(0);
  for ( m = 0; m < 2; ++m )
  {
    v7 = &dword_C004AAC0[76472 * m];
    PVL_SET_CTX(&dword_C0000070[76472 * m]);
    *v7 = 0;
    v7[1] = 0;
    v7[2] = 0;
    v7[3] = 0;
    v8 = (uint32_t *)dword_C016CF18;
    v9 = dword_C016CF18;
    v10 = *(uint32_t *)(dword_C016CF18 + 305752);
    *(uint32_t *)(dword_C016CF18 + 305788) = *(uint32_t *)(dword_C016CF18 + 305756);
    v11 = *(uint32_t *)(v9 + 305748);
    v12 = *(uint32_t *)(v9 + 305744);
    v8[76446] = v10;
    v8[76445] = v11;
    v8[76444] = v12;
    v13 = (uint32_t *)dword_C016CF18;
    v14 = dword_C016CF18;
    v15 = *(uint32_t *)(dword_C016CF18 + 305784);
    *(uint32_t *)(dword_C016CF18 + 305772) = *(uint32_t *)(dword_C016CF18 + 305788);
    v16 = *(uint32_t *)(v14 + 305780);
    v17 = *(uint32_t *)(v14 + 305776);
    v13[76442] = v15;
    v13[76441] = v16;
    v13[76440] = v17;
    v18 = dword_C016CF18;
    *(__m128 *)(dword_C016CF18 + 5920) = _mm_setzero_ps();
    *(__m128 *)(v18 + 305840) = _mm_setzero_ps();
    *(__m128 *)(v18 + 305856) = _mm_setzero_ps();
    v19 = (uint32_t *)dword_C016CF18;
    *(uint32_t *)(dword_C016CF18 + 5948) = 0;
    v19[1486] = 0;
    v19[1485] = 0;
    v19[1484] = 0;
    *(uint64_t *)(dword_C016CF18 + 305736) = sub_C01A6BA0(1);
    v20 = dword_C016CF18;
    v21 = *(uint32_t *)(dword_C016CF18 + 305740);
    *(uint32_t *)(dword_C016CF18 + 305728) = *(uint32_t *)(dword_C016CF18 + 305736);
    *(uint32_t *)(v20 + 305732) = v21;
    v22 = sub_C01ACC90();
    v23 = sub_C01AA7D0(v22);
    v24 = sub_C01AAC30(v23);
    sub_C01AC8AC(v24);
    for ( n = 0; n < 4; ++n )
    {
      v26 = n;
      *(uint8_t *)(n + dword_C016CF18 + 5872) = 0;
      v27 = (int *)dword_C0159770;
      dword_C0159770 = (int)dword_C01AD004;
      dword_C015976C = (int)dword_C01AB874;
      if ( dword_C01AD004 != v27 )
      {
        v31 = dword_C0159740;
        v30 = dword_C0159764;
        v29 = (float *)pvl_host_ptr(off_C0159768);
        *(uint8_t *)(((uintptr_t)&dword_C015A868[1] + 3) & ~(uintptr_t)7) = 0;
        sub_C01A6E3C((intptr_t)&v33, v29, v30, (uint32_t)(uintptr_t)pvl_guest_ptr(&dword_C0159744), v31, &dword_C0159724);
      }
      sub_C01AC8D0(0, n);
      *(uint32_t *)(dword_C016CF18 + 305872) &= ~(1 << v26);
    }
  }
  dword_C015973C = 0;
  --dword_C0159778;
  return 0;
}
int sub_C01A8710(int a1)
{
  int v1; 
  unsigned int v2; 
  int i; 

  v1 = a1;
  if ( a1 < 0 )
    return -1;
  if ( a1 > 8 )
    v1 = 8;
  if ( v1 != dword_C0159784 )
  {
    v2 = pvl_readeflags();
    pvl_disable();
    for ( i = dword_C0159778; dword_C0159778 != 0; i = dword_C0159778 )
    {
      pvl_enable();
      dword_C0159774 = dword_C0159774 == 0;
      pvl_disable();
    }
    dword_C0159778 = i + 1;
    pvl_writeeflags(v2);
    --dword_C0159778;
    dword_C0159784 = v1;
    dword_C0159780 = ((int)(((unsigned int)((v1 - 1) >> 1) >> 30) + v1 - 1) >> 2) + 1;
  }
  return 0;
}
int sub_C01A879C(int a2)
{
  unsigned int v2; 
  int i; 
  int v4; 

  v2 = pvl_readeflags();
  pvl_disable();
  for ( i = dword_C0159778; dword_C0159778 != 0; i = dword_C0159778 )
  {
    pvl_enable();
    dword_C0159774 = dword_C0159774 == 0;
    pvl_disable();
  }
  dword_C0159778 = i + 1;
  pvl_writeeflags(v2);
  v4 = a2;
  dword_C0159788 = a2;
  if ( a2 < 4000 )
  {
    dword_C0159788 = 4000;
    v4 = 4000;
  }
  if ( v4 > 44100 )
  {
    dword_C0159788 = 44100;
    v4 = 44100;
  }
  sub_C01AEBC4(v4);
  sub_C01AB81C(dword_C0159788);
  --dword_C0159778;
  return dword_C0159788;
}
int sub_C01A8DC0(int a1)
{
  unsigned int v1; 
  int i; 
  int j; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  int v8; 
  int v9; 
  unsigned int v10; 
  int *v11; 
  int v13; 

  v13 = a1;
  v1 = pvl_readeflags();
  pvl_disable();
  for ( i = dword_C0159778; dword_C0159778 != 0; i = dword_C0159778 )
  {
    pvl_enable();
    dword_C0159774 = dword_C0159774 == 0;
    pvl_disable();
  }
  dword_C0159778 = i + 1;
  pvl_writeeflags(v1);
  for ( j = 0; j < 2; ++j )
  {
    PVL_SET_CTX(&dword_C0000070[76472 * j]);
    v4 = sub_C01ACC90(v13);
    v5 = sub_C01AA7D0(v4);
    v6 = sub_C01AAC30(v5);
    sub_C01AC8AC(v6);
  }
  v7 = 0;
  do
  {
    v8 = v7;
    v9 = 16 * v7++;
    v10 = 8 * (40 * (16 * (v9 - v8) - v8) - v8);
    ((__m128*)&xmmword_C0001790)[v10 / 4] = _mm_setzero_ps();
    PVL_SET_CTX(&dword_C0000070[v10]);
    v11 = &dword_C0000070[v10];
    v11[1487] = 0;
    v11[1486] = 0;
    v11[1485] = 0;
    v11[1484] = 0;
  }
  while ( v7 < 2 );
  --dword_C0159778;
  return 0;
}
int sub_C01A8ECC(int a1, int a2)
{
  unsigned int v2; 
  int i; 
  int *v4; 
  int v5; 
  int *v6; 
  uintptr_t v7;
  int v8; 
  int v9; 
  uintptr_t v10;
  int v11; 
  float *v13; 
  int v14; 
  int v15; 
  int v16; 

  v2 = pvl_readeflags();
  pvl_disable();
  for ( i = dword_C0159778; dword_C0159778 != 0; i = dword_C0159778 )
  {
    pvl_enable();
    dword_C0159774 = dword_C0159774 == 0;
    pvl_disable();
  }
  dword_C0159778 = i + 1;
  pvl_writeeflags(v2);
  v4 = &dword_C0000070[76472 * (a1 >> 2)];
  PVL_SET_CTX(v4);
  if ( *((char *)v4 + (a1 & 3) + 5872) != a2 )
  {
    v5 = a1 & 3;
    *((uint8_t *)v4 + v5 + 5872) = a2;
    {
      int *prev = (int *)dword_C0159770;
      uint8_t st = (uint8_t)a2;
      if (st == 1) {
        *(uint32_t *)(uintptr_t)(dword_C016CF18 + 0x16f4u) = (uint32_t)(uintptr_t)A(0x1a73b4u);
        *(uint32_t *)(uintptr_t)(dword_C016CF18 + 0x16f8u) = (uint32_t)(uintptr_t)A(0x1a7690u);
      } else if (st == 2) {
        *(uint32_t *)(uintptr_t)(dword_C016CF18 + 0x16f4u) = (uint32_t)(uintptr_t)A(0x1a7adcu);
        *(uint32_t *)(uintptr_t)(dword_C016CF18 + 0x16f8u) = (uint32_t)(uintptr_t)A(0x1a7d2cu);
      }
      if (st >= 1 && st <= 3) {
        dword_C0159770 = (int)(uintptr_t)A(0x1ad004u);
        dword_C015976C = (int)(uintptr_t)A(0x1ab874u);
      }
      v6 = prev;
    }
    if ( dword_C01AD004 != v6 )
    {
      v15 = dword_C0159740;
      v14 = dword_C0159764;
      v13 = (float *)pvl_host_ptr(off_C0159768);
      *(uint8_t *)(((uintptr_t)&dword_C015A868[1] + 3) & ~(uintptr_t)7) = 0;
      sub_C01A6E3C((intptr_t)&v16, v13, v14, (uint32_t)(uintptr_t)pvl_guest_ptr(&dword_C0159744), v15, &dword_C0159724);
    }
    sub_C01AC8D0((char)a2, v5);
    if ( (char)a2 == 1 )
    {
      v7 = dword_C016CF18;
      v8 = dword_C015A860;
      *(uint32_t *)(dword_C016CF18 + 4 * v5 + 3280) = dword_C015A860;
      *(uint32_t *)(v7 + 4 * v5 + 5328) = v8;
      v9 = dword_C015A864;
      *(uint32_t *)(v7 + 4 * v5 + 2672) = v8;
      *(uint32_t *)(v7 + 4 * v5 + 3296) = v9;
      *(uint32_t *)(v7 + 4 * v5 + 624) = v8;
      *(uint32_t *)(v7 + 4 * v5 + 640) = v9;
    }
    else if ( (char)a2 == 2 )
    {
      v10 = dword_C016CF18;
      v11 = dword_C015A860;
      *(uint32_t *)(dword_C016CF18 + 4 * v5 + 4192) = dword_C015A860;
      *(uint32_t *)(v10 + 4 * v5 + 5168) = v11;
      *(uint32_t *)(v10 + 4 * v5 + 4960) = v11;
      *(uint32_t *)(v10 + 4 * v5 + 1536) = v11;
      *(uint32_t *)(v10 + 4 * v5 + 2512) = v11;
      *(uint32_t *)(v10 + 4 * v5 + 2304) = v11;
    }
    *(uint32_t *)(dword_C016CF18 + 305872) &= ~(1 << v5);
  }
  --dword_C0159778;
  return 0;
}
int sub_C01A9134(unsigned int a1, unsigned int a2, int a3)
{
  int result; 
  unsigned int v4; 
  int i; 
  int v6; 
  int v7; 

  if ( a1 >= 8 )
    return -1;
  if ( a2 >= 0xA6 )
    return -1;
  v4 = pvl_readeflags();
  pvl_disable();
  for ( i = dword_C0159778; dword_C0159778 != 0; i = dword_C0159778 )
  {
    pvl_enable();
    dword_C0159774 = dword_C0159774 == 0;
    pvl_disable();
  }
  dword_C0159778 = i + 1;
  pvl_writeeflags(v4);
  v6 = 76472 * ((int)a1 >> 2);
  v7 = 1 << (a1 & 3);
  PVL_SET_CTX(&dword_C0000070[v6]);
  if ( a2 == 130 )
  {
    if ( a3 != 0 )
      dword_C0001774[v6] |= v7;
    else
      dword_C0001774[v6] &= ~v7;
    *(uint32_t *)(dword_C016CF18 + 5884) = *(uint32_t *)(dword_C016CF18 + 5892) & *(uint32_t *)(dword_C016CF18 + 5888)
                                       | *(uint32_t *)(dword_C016CF18 + 5884) & ~*(uint32_t *)(dword_C016CF18 + 5888);
  }
  else if ( a2 == 102 )
  {
    if ( a3 != 0 )
      dword_C0001778[v6] |= v7;
    else
      dword_C0001778[v6] &= ~v7;
    *(uint32_t *)(dword_C016CF18 + 5884) = *(uint32_t *)(dword_C016CF18 + 5888) & *(uint32_t *)(dword_C016CF18 + 5884)
                                       | *(uint32_t *)(dword_C016CF18 + 5896) & ~*(uint32_t *)(dword_C016CF18 + 5888);
  }
  result = sub_C01AEC5C(a1 & 3, a2, a3, a3);
  --dword_C0159778;
  return result;
}
int sub_C01A9290(int a1, int a2, int a3)
{
  int result; 
  unsigned int v4; 
  int i; 

  if ( (unsigned int)a1 >= 8 )
    return -1;
  v4 = pvl_readeflags();
  pvl_disable();
  for ( i = dword_C0159778; dword_C0159778 != 0; i = dword_C0159778 )
  {
    pvl_enable();
    dword_C0159774 = dword_C0159774 == 0;
    pvl_disable();
  }
  dword_C0159778 = i + 1;
  pvl_writeeflags(v4);
  PVL_SET_CTX(&dword_C0000070[76472 * (a1 >> 2)]);
  result = sub_C01AED98(a1 & 3, a2, a3, a3);
  --dword_C0159778;
  return result;
}
int sub_C01A9334(int a1, int a2, int a3)
{
  unsigned int v4; 
  int i; 

  if ( (unsigned int)a1 >= 8 )
    return -1;
  if ( a2 <= 0 || a2 > 8 )
    return -1;
  v4 = pvl_readeflags();
  pvl_disable();
  for ( i = dword_C0159778; dword_C0159778 != 0; i = dword_C0159778 )
  {
    pvl_enable();
    dword_C0159774 = dword_C0159774 == 0;
    pvl_disable();
  }
  dword_C0159778 = i + 1;
  pvl_writeeflags(v4);
  PVL_SET_CTX(&dword_C0000070[76472 * (a1 >> 2)]);
  sub_C01AC9AC(a1 & 3, a2, a3, a3);
  --dword_C0159778;
  return 0;
}
int sub_C01A9504(int a1, int16_t a2)
{
  unsigned int v3; 
  int i; 

  if ( (unsigned int)a1 >= 8 )
    return -1;
  v3 = pvl_readeflags();
  pvl_disable();
  for ( i = dword_C0159778; dword_C0159778 != 0; i = dword_C0159778 )
  {
    pvl_enable();
    dword_C0159774 = dword_C0159774 == 0;
    pvl_disable();
  }
  dword_C0159778 = i + 1;
  pvl_writeeflags(v3);
  PVL_SET_CTX(&dword_C0000070[76472 * (a1 >> 2)]);
  *(uint16_t *)(dword_C016CF18 + 2 * (a1 & 3) + 305728) = a2;
  --dword_C0159778;
  return 0;
}
int sub_C01A95AC(int a1, int16_t a2)
{
  unsigned int v3; 
  int i; 

  if ( (unsigned int)a1 >= 8 )
    return -1;
  v3 = pvl_readeflags();
  pvl_disable();
  for ( i = dword_C0159778; dword_C0159778 != 0; i = dword_C0159778 )
  {
    pvl_enable();
    dword_C0159774 = dword_C0159774 == 0;
    pvl_disable();
  }
  dword_C0159778 = i + 1;
  pvl_writeeflags(v3);
  PVL_SET_CTX(&dword_C0000070[76472 * (a1 >> 2)]);
  *(uint16_t *)(dword_C016CF18 + 2 * (a1 & 3) + 305736) = a2;
  --dword_C0159778;
  return 0;
}
int sub_C01A9662(int a1)
{
  unsigned int v2; 
  int i; 
  float v4; 
  void *vars0; 
  void *retaddr = NULL; 

  vars0 = retaddr;
  if ( (unsigned int)a1 >= 8 )
    return -1;
  v2 = pvl_readeflags();
  pvl_disable();
  for ( i = dword_C0159778; dword_C0159778 != 0; i = dword_C0159778 )
  {
    pvl_enable();
    dword_C0159774 = dword_C0159774 == 0;
    pvl_disable();
  }
  dword_C0159778 = i + 1;
  pvl_writeeflags(v2);
  PVL_SET_CTX(&dword_C0000070[76472 * (a1 >> 2)]);
  v4 = *(float *)&dword_C01595A8 * *(float *)(dword_C016CF18 + 4 * (a1 & 3) + 305792);
  --dword_C0159778;
  return (int)v4;
}
int sub_C01A9EE8(const void *a1)
{
  pvl_rdtsc();
  memcpy(dword_C015A794, a1, sizeof(dword_C015A794));
  return 0;
}
int sub_C01AA4FC()
{
  unsigned int v0; 
  int i; 
  int j; 
  int v3; 
  int v4; 
  int v5; 
  int v7; 

  v0 = pvl_readeflags();
  pvl_disable();
  for ( i = dword_C0159778; dword_C0159778 != 0; i = dword_C0159778 )
  {
    pvl_enable();
    dword_C0159774 = dword_C0159774 == 0;
    pvl_disable();
  }
  dword_C0159778 = i + 1;
  pvl_writeeflags(v0);
  for ( j = 0; j < 2; ++j )
  {
    PVL_SET_CTX(&dword_C0000070[76472 * j]);
    v3 = sub_C01ACC90(v7);
    v4 = sub_C01AA7D0(v3);
    v5 = sub_C01AAC30(v4);
    sub_C01AC8AC(v5);
  }
  dword_C015973C = 0;
  --dword_C0159778;
  return 0;
}
int sub_C01AA590()
{
  unsigned int v0; 
  int i; 
  int j; 
  int v3; 
  int v4; 
  int v5; 
  int v7; 

  v0 = pvl_readeflags();
  pvl_disable();
  for ( i = dword_C0159778; dword_C0159778 != 0; i = dword_C0159778 )
  {
    pvl_enable();
    dword_C0159774 = dword_C0159774 == 0;
    pvl_disable();
  }
  dword_C0159778 = i + 1;
  pvl_writeeflags(v0);
  for ( j = 0; j < 2; ++j )
  {
    PVL_SET_CTX(&dword_C0000070[76472 * j]);
    v3 = sub_C01ACC90(v7);
    v4 = sub_C01AA7D0(v3);
    v5 = sub_C01AAC30(v4);
    sub_C01AC8AC(v5);
  }
  --dword_C0159778;
  return 0;
}
int sub_C01AA614()
{
  unsigned int v0; 
  int i; 
  int j; 
  int v3; 
  int v4; 
  int v5; 
  int v7; 

  v0 = pvl_readeflags();
  pvl_disable();
  for ( i = dword_C0159778; dword_C0159778 != 0; i = dword_C0159778 )
  {
    pvl_enable();
    dword_C0159774 = dword_C0159774 == 0;
    pvl_disable();
  }
  dword_C0159778 = i + 1;
  pvl_writeeflags(v0);
  for ( j = 0; j < 2; ++j )
  {
    PVL_SET_CTX(&dword_C0000070[76472 * j]);
    v3 = sub_C01ACC90(v7);
    v4 = sub_C01AA7D0(v3);
    v5 = sub_C01AAC30(v4);
    sub_C01AC8AC(v5);
  }
  dword_C015973C = 0;
  --dword_C0159778;
  return 0;
}
int *sub_C01AA6A8()
{
  return (int *)pvl_host_ptr(dword_C0095C60);
}
int sub_C01AA6B0()
{
  return *(uint32_t *)(dword_C016CF18 + 5872) & 0x2020202;
}
int sub_C01AA6C4()
{
  return *(uint32_t *)(dword_C016CF18 + 5872) & 0x1010101;
}
int sub_C01AA6D8(int a1)
{
  return *(char *)(a1 + dword_C016CF18 + 5872);
}
int *sub_C01AA6EC(int a1)
{
  return &dword_C0000070[76472 * a1];
}
void pvl_nullsub_5()
{
  ;
}
int sub_C01AA718()
{
  dword_C015A834 = 1;
  return 1;
}
int sub_C01AA7D0()
{
  int i; 
  int result; 

  for ( i = -32768; i != 0; i += 16 )
    *(__m128 *)(i + dword_C016CF18 + 174032) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 174096) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 174080) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 174064) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 174048) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 174128) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 174112) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 174144) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 174176) = _mm_setzero_ps();
  result = dword_C016CF18;
  *(__m128 *)(dword_C016CF18 + 174160) = _mm_setzero_ps();
  return result;
}
__m128 *sub_C01AA874(__m128 *a1)
{
  __m128 *v1; 
  __m128 v2; 
  __m128 v3; 
  __m128 v4; 
  __m64 v5; 
  __m128 v6; 
  uintptr_t v7;
  __m64 v8; 
  __m64 v9; 
  int v10; 
  __m64 v11; 
  unsigned int v12; 
  int v13; 
  __m128 v14; 
  __m128 v15; 
  __m128 v16; 
  int v17; 
  __m128 v18; 
  unsigned int v19; 
  __m128 v20; 
  __m128 v21; 
  __m128 v22; 
  __m128 v23; 
  __m128 v24; 
  __m128 v25; 
  __m128 v26; 
  __m128 v27; 
  __m128 v28; 
  int v29; 
  __m128 v30; 
  __m128 v31; 
  __m128 v32; 
  __m128 v33; 
  __m128 *v34; 
  __m128 v35; 
  __m128 v36; 
  __m128 v37; 
  __m128 v38; 
  __m128 v39; 
  __m128 v40; 
  __m128 v41; 
  __m128 v42; 
  __m128 v43; 
  __m128 *v45; 
  __m128 v46; 
  __m128 v47; 
  __m128 v48; 

  HIDWORD(qword_C016CF1C) = qword_C016CF1C & 0x7FF;
  v1 = (__m128 *)dword_C016CF18;
  v2 = _mm_mul_ps(*(__m128 *)(dword_C016CF18 + 3312), *(__m128 *)(dword_C016CF18 + 3936));
  v3 = _mm_mul_ps(*(__m128 *)(dword_C016CF18 + 174080), *(__m128 *)(dword_C016CF18 + 2992));
  *(__m128 *)(dword_C016CF18 + 174080) = *(__m128 *)&dword_C0095A10;
  v4 = _mm_mul_ps(v2, *(__m128 *)&dword_C016CF30);
  v5 = _mm_cvt_ps2pi(v4);
  v6 = pvl_cvt_pi32ps(v5);
  v7 = dword_C016CF18 + 141264;
  v8 = _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v4, v4, 14));
  v9 = _m_pand(
         _m_psllwi(_m_paddw(_m_packssdw(v5, v8), pvl_m64_from_u64(qword_C016CF24)), 4u),
         *(__m64 *)&((uint32_t*)&dword_C016CF30)[4]);
  v10 = _mm_cvtsi64_si32(v9);
  v11 = _m_psrlqi(v9, 0x20u);
  v12 = v10;
  v13 = v10 & 0x7FF0;
  v14 = _mm_sub_ps(v4, pvl_mm_shuffle_ps(v6, pvl_cvt_pi32ps(v8), 68));
  v12 >>= 16;
  v15 = pvl_cvtsi32_si128_ps((int)*(unsigned int *)(dword_C016CF18 + 141264 + v13 + 16));
  v16 = pvl_mm_shuffle_ps(
          pvl_xmm_u32(*(unsigned int *)(dword_C016CF18 + 141264 + v13)),
          *(__m128 *)(dword_C016CF18 + 141264 + v12),
          16);
  v17 = _mm_cvtsi64_si32(v11) & 0x7FF0;
  v18 = pvl_mm_shuffle_ps(v15, *(__m128 *)(dword_C016CF18 + 141264 + v12 + 16), 16);
  v19 = (unsigned int)_mm_cvtsi64_si32(v11) >> 16;
  v20 = pvl_mm_shuffle_ps(v16, pvl_mm_shuffle_ps(pvl_xmm_u32(*(unsigned int *)(v7 + v17 + 8)), *(__m128 *)(v7 + v19), 48), 136);
  v21 = v3;
  v22 = _mm_mul_ps(v1[10878], v1[256]);
  v23 = _mm_sub_ps(
          _mm_add_ps(
            _mm_mul_ps(
              v14,
              _mm_sub_ps(
                pvl_mm_shuffle_ps(
                  v18,
                  pvl_mm_shuffle_ps(pvl_xmm_u32(*(unsigned int *)(v7 + v17 + 24)), *(__m128 *)(v7 + v19 + 16), 48),
                  136),
                v20)),
            v20),
          v1[10879]);
  v24 = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(v3, v1[10881]), v1[184]), v1[10881]);
  v1[10878] = xmmword_C00959B0;
  v1[10881] = v24;
  v25 = _mm_max_ps(_mm_min_ps(v23, xmmword_C0095A50), xmmword_C0095A40);
  v26 = *(__m128 *)&((uint32_t*)&dword_C0095A10)[4];
  v27 = _mm_min_ps(
          _mm_mul_ps(
            _mm_mul_ps(
              _mm_max_ps(_mm_min_ps(_mm_sub_ps(v21, v24), xmmword_C0095A50), xmmword_C0095A40),
              v1[183]),
            xmmword_C0095AB0),
          xmmword_C0095A50);
  v1[10879] = _mm_add_ps(_mm_mul_ps(v23, v1[283]), v1[10879]);
  v28 = _mm_mul_ps(v26, v1[288]);
  v29 = HIDWORD(qword_C016CF1C);
  v30 = _mm_mul_ps(_mm_max_ps(v27, xmmword_C0095A40), v1[182]);
  v31 = _mm_mul_ps(v30, v1[262]);
  v32 = _mm_max_ps(
          _mm_min_ps(_mm_mul_ps(_mm_mul_ps(v25, v1[254]), xmmword_C0095AB0), xmmword_C0095A50),
          xmmword_C0095A40);
  v1[v29 + 8829] = v28;
  v33 = _mm_mul_ps(v32, v1[262]);
  if ( v29 == 0 )
    v1[10877] = v28;
  *(__m128 *)&((uint32_t*)&dword_C004AB44)[76475] = _mm_max_ps(
                                        _mm_min_ps(
                                          _mm_add_ps(
                                            v22,
                                            _mm_max_ps(
                                              _mm_min_ps(
                                                _mm_add_ps(_mm_mul_ps(v33, v30), _mm_sub_ps(v30, v31)),
                                                xmmword_C0095A50),
                                              xmmword_C0095A40)),
                                          xmmword_C0095A50),
                                        xmmword_C0095A40);
  v34 = (__m128 *)dword_C016CF18;
  v35 = *(__m128 *)(dword_C016CF18 + 174128);
  v36 = _mm_max_ps(
          _mm_min_ps(
            _mm_sub_ps(
              _mm_max_ps(
                _mm_min_ps(
                  _mm_sub_ps(
                    _mm_mul_ps(*(__m128 *)&((uint32_t*)&dword_C004AB44)[76475], *(__m128 *)(dword_C016CF18 + 3952)),
                    _mm_mul_ps(*(__m128 *)(dword_C016CF18 + 174112), *(__m128 *)(dword_C016CF18 + 4080))),
                  xmmword_C0095A50),
                xmmword_C0095A40),
              v35),
            xmmword_C0095A50),
          xmmword_C0095A40);
  v37 = _mm_mul_ps(v36, *(__m128 *)(dword_C016CF18 + 3968));
  v38 = _mm_mul_ps(v36, *(__m128 *)(dword_C016CF18 + 4032));
  v39 = _mm_add_ps(
          _mm_mul_ps(*(__m128 *)&((uint32_t*)&dword_C004AB44)[76475], *(__m128 *)(dword_C016CF18 + 4000)),
          _mm_mul_ps(v35, *(__m128 *)(dword_C016CF18 + 4016)));
  v40 = _mm_max_ps(
          _mm_min_ps(_mm_add_ps(v37, *(__m128 *)(dword_C016CF18 + 174112)), xmmword_C0095A50),
          xmmword_C0095A40);
  v41 = _mm_mul_ps(v40, *(__m128 *)(dword_C016CF18 + 3968));
  *(__m128 *)(dword_C016CF18 + 174112) = v40;
  v42 = _mm_max_ps(_mm_min_ps(_mm_add_ps(v41, v35), xmmword_C0095A50), xmmword_C0095A40);
  v43 = _mm_add_ps(v39, _mm_add_ps(v38, _mm_mul_ps(v40, v34[249])));
  v34[10883] = v42;
  *(__m128 *)&((uint32_t*)&dword_C004AB44)[76479] = _mm_max_ps(
                                        _mm_min_ps(_mm_add_ps(v43, _mm_mul_ps(v42, v34[253])), xmmword_C0095A50),
                                        xmmword_C0095A40);
  v45 = (__m128 *)dword_C016CF18;
  v46 = _mm_mul_ps(*(__m128 *)(dword_C016CF18 + 174144), *(__m128 *)(dword_C016CF18 + 4352));
  *(a1) = v46;
  v45[10884] = *(__m128 *)&((uint32_t*)&dword_C004AB44)[76479];
  v47 = _mm_add_ps(
          _mm_mul_ps(
            _mm_sub_ps(
              _mm_max_ps(
                _mm_min_ps(_mm_mul_ps(v46, v45[324]), xmmword_C0095A50),
                xmmword_C0095A40),
              v45[10885]),
            v45[261]),
          v45[10885]);
  v45[10885] = v47;
  v48 = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(v47, v45[10886]), v45[271]), v45[10886]);
  v45[10886] = v48;
  a1[1] = _mm_max_ps(_mm_min_ps(_mm_sub_ps(v47, v48), xmmword_C0095A50), xmmword_C0095A40);
  return a1;
}
int sub_C01AAC28()
{
  return 0;
}
int sub_C01AAC30()
{
  int i; 
  uintptr_t v1;
  double v2; 
  int result; 
  unsigned int v4; 

  for ( i = -16384; i != 0; i += 16 )
  {
    v1 = dword_C016CF18;
    *(__m128 *)(i + dword_C016CF18 + 190592) = _mm_setzero_ps();
    *(__m128 *)(i + v1 + 206992) = _mm_setzero_ps();
    *(__m128 *)(i + v1 + 223392) = _mm_setzero_ps();
    *(__m128 *)(i + v1 + 239792) = _mm_setzero_ps();
    *(__m128 *)(i + v1 + 256192) = _mm_setzero_ps();
    *(__m128 *)(i + v1 + 272592) = _mm_setzero_ps();
    *(__m128 *)(i + v1 + 288992) = _mm_setzero_ps();
    *(__m128 *)(i + v1 + 305392) = _mm_setzero_ps();
  }
  v2 = flt_C0095CD0;
  *(__m128 *)(dword_C016CF18 + 305488) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305472) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305456) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305440) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305424) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305408) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305584) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305568) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305552) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305536) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305520) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305504) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305664) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305648) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305632) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305616) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305600) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 305696) = _mm_setzero_ps();
  result = dword_C016CF18;
  *(__m128 *)(dword_C016CF18 + 305680) = _mm_setzero_ps();
  xmmword_C0095650 = _mm_setzero_ps();
  xmmword_C0095660 = _mm_setzero_ps();
  *(float *)&v4 = v2 * flt_C016CF70;
  xmmword_C0095680 = pvl_mm_shuffle_ps(pvl_xmm_u32((uint32_t)(v4)), pvl_xmm_u32((uint32_t)(v4)), 0);
  xmmword_C0095670 = _mm_setzero_ps();
  return result;
}
__m128 sub_C01AADB8(__m128 *a1)
{
  __m128 *v1; 
  __m128 v2; 
  __m128 v3; 
  __m128 v4; 
  __m128 v5; 
  __m128 v6; 
  __m128 v7; 
  __m128 v8; 
  __m128 v9; 
  __m128 v10; 
  __m128 v11; 
  __m128 v12; 
  __m128 v13; 
  __m128 v14; 
  __m128 v15; 
  __m128 v16; 
  __m128 v17; 
  __m128 v18; 
  __m128 v19; 
  __m128 v20; 
  __m128 v21; 
  __m128 v22; 
  __m128 v23; 
  __m128 v24; 
  __m128 v25; 
  __m128 v26; 
  __m128 v27; 
  __m128 v28; 
  __m128 v29; 
  __m128 v30; 
  __m128 v31; 
  uintptr_t v32;
  __m64 v33; 
  __m64 v34; 
  int16_t v35; 
  __m64 v36; 
  int16_t v37; 
  __m64 v38; 
  int v39; 
  int v40; 
  __m64 v41; 
  int16_t v42; 
  __m64 v43; 
  __m64 v44; 
  int v45; 
  int v46; 
  __m64 v47; 
  int16_t v48; 
  __m64 v49; 
  __m64 v50; 
  int v51; 
  int v52; 
  __m64 v53; 
  int16_t v54; 
  __m64 v55; 
  __m64 v56; 
  int v57; 
  int v58; 
  __m128 v59; 
  __m128 v60; 
  __m128 v61; 
  __m128 v62; 
  __m128 v63; 
  __m128 v64; 
  __m128 v65; 
  __m128 v66; 
  __m128 v67; 
  __m128 v68; 
  __m128 v69; 
  __m128 v70; 
  __m128 v71; 
  __m128 v72; 
  __m128 v73; 
  __m128 v74; 
  __m128 v75; 
  __m64 v76; 
  int16_t v77; 
  __m64 v78; 
  __m64 v79; 
  int v80; 
  int v81; 
  __m64 v82; 
  int16_t v83; 
  __m64 v84; 
  __m64 v85; 
  int v86; 
  int v87; 
  __m64 v88; 
  int16_t v89; 
  __m64 v90; 
  __m64 v91; 
  int v92; 
  int v93; 
  __m64 v94; 
  int16_t v95; 
  __m64 v96; 
  __m64 v97; 
  int v98; 
  int v99; 
  __m128 v100; 
  __m128 v101; 
  __m128 v102; 
  __m128 v103; 
  __m128 v104; 
  __m128 v105; 
  __m128 v106; 
  __m128 v107; 
  __m128 v108; 
  int v109; 
  __m128 v110; 
  __m128 v111; 
  __m128 v112; 
  __m128 v113; 
  __m128 v114; 
  __m128 v115; 
  __m128 v116; 
  __m128 v117; 
  __m128 v118; 
  int result; 
  __m128 v120; 
  __m128 v121; 

  HIDWORD(qword_C016CF1C) = qword_C016CF1C & 0x3FF;
  sub_C01ACBB0();
  v1 = (__m128 *)dword_C016CF18;
  v2 = a1[1];
  *(__m128 *)&dword_C0095690 = *a1;
  v3 = xmmword_C0095AB0;
  v4 = *(__m128 *)(dword_C016CF18 + 305408);
  *(__m128 *)(dword_C016CF18 + 305408) = v2;
  v5 = _mm_mul_ps(v2, v1[336]);
  v6 = v1[19094];
  v1[19094] = v4;
  v7 = _mm_mul_ps(
         _mm_add_ps(
           _mm_add_ps(
             _mm_add_ps(_mm_add_ps(v5, _mm_mul_ps(v4, v1[337])), _mm_mul_ps(v6, v1[338])),
             _mm_mul_ps(v1[19089], v1[339])),
           _mm_mul_ps(v1[19095], v1[340])),
         v3);
  v8 = v1[19089];
  v9 = v1[19095];
  v10 = _mm_max_ps(_mm_min_ps(v7, xmmword_C0095A50), xmmword_C0095A40);
  v1[19089] = v10;
  v11 = _mm_mul_ps(v10, v1[341]);
  v1[19095] = v8;
  v12 = _mm_mul_ps(
          _mm_add_ps(
            _mm_add_ps(
              _mm_add_ps(_mm_add_ps(v11, _mm_mul_ps(v8, v1[342])), _mm_mul_ps(v9, v1[343])),
              _mm_mul_ps(v1[19090], v1[344])),
            _mm_mul_ps(v1[19096], v1[345])),
          v3);
  v13 = v1[19090];
  v14 = v1[19096];
  v15 = _mm_max_ps(_mm_min_ps(v12, xmmword_C0095A50), xmmword_C0095A40);
  v1[19090] = v15;
  v16 = _mm_mul_ps(v15, v1[346]);
  v1[19096] = v13;
  v17 = _mm_mul_ps(
          _mm_add_ps(
            _mm_add_ps(
              _mm_add_ps(_mm_add_ps(v16, _mm_mul_ps(v13, v1[347])), _mm_mul_ps(v14, v1[348])),
              _mm_mul_ps(v1[19091], v1[349])),
            _mm_mul_ps(v1[19097], v1[350])),
          v3);
  v18 = v1[19091];
  v19 = v1[19097];
  v20 = _mm_max_ps(_mm_min_ps(v17, xmmword_C0095A50), xmmword_C0095A40);
  v1[19091] = v20;
  v21 = _mm_mul_ps(v20, v1[351]);
  v1[19097] = v18;
  v22 = _mm_mul_ps(
          _mm_add_ps(
            _mm_add_ps(
              _mm_add_ps(_mm_add_ps(v21, _mm_mul_ps(v18, v1[352])), _mm_mul_ps(v19, v1[353])),
              _mm_mul_ps(v1[19092], v1[354])),
            _mm_mul_ps(v1[19098], v1[355])),
          v3);
  v23 = v1[19092];
  v24 = v1[19098];
  v25 = _mm_max_ps(_mm_min_ps(v22, xmmword_C0095A50), xmmword_C0095A40);
  v1[19092] = v25;
  v26 = _mm_mul_ps(v25, v1[356]);
  v1[19098] = v23;
  v27 = _mm_add_ps(_mm_add_ps(v26, _mm_mul_ps(v23, v1[357])), _mm_mul_ps(v24, v1[358]));
  v28 = v1[19093];
  v29 = _mm_mul_ps(v28, v1[359]);
  v30 = v1[19099];
  v1[19099] = v28;
  v31 = _mm_max_ps(
          _mm_min_ps(
            _mm_mul_ps(_mm_add_ps(_mm_add_ps(v27, v29), _mm_mul_ps(v30, v1[360])), v3),
            xmmword_C0095A50),
          xmmword_C0095A40);
  v1[19093] = v31;
  xmmword_C0095670 = _mm_max_ps(
                                 _mm_min_ps(
                                   _mm_mul_ps(
                                     _mm_add_ps(
                                       _mm_mul_ps(
                                         _mm_max_ps(
                                           _mm_min_ps(
                                             _mm_mul_ps(v31, xmmword_C0095AB0),
                                             xmmword_C0095A50),
                                           xmmword_C0095A40),
                                         v1[245]),
                                       _mm_mul_ps(*(__m128 *)&dword_C0095690, v1[178])),
                                     xmmword_C0095AA0),
                                   xmmword_C0095A50),
                                 xmmword_C0095A40);
  if ( sub_C01AA6B0() != 0 )
  {
    v32 = dword_C016CF18;
    v33 = _m_pshufw(pvl_m64_from_u64(qword_C016CF1C), 0);
    v34 = _m_psllwi(_m_paddw(*(__m64 *)(dword_C016CF18 + 5800), v33), 4u);
    v35 = _mm_cvtsi64_si32(v34);
    v36 = _m_psrlqi(v34, 0x10u);
    v37 = _mm_cvtsi64_si32(v36);
    v38 = _m_psrlqi(v36, 0x10u);
    v39 = *(uint32_t *)(dword_C016CF18 + 174208 + (v37 & 0x3FF0) + 4);
    ((uint32_t*)&dword_C0095690)[4] = *(uint32_t *)(dword_C016CF18 + 174208 + (v35 & 0x3FF0));
    ((uint32_t*)&dword_C0095690)[5] = v39;
    v40 = *(uint32_t *)(dword_C016CF18 + 174208 + (_mm_cvtsi64_si32(_m_psrlqi(v38, 0x10u)) & 0x3FF0) + 12);
    ((uint32_t*)&dword_C0095690)[6] = *(uint32_t *)(dword_C016CF18 + 174208 + (_mm_cvtsi64_si32(v38) & 0x3FF0) + 8);
    ((uint32_t*)&dword_C0095690)[7] = v40;
    v41 = _m_psllwi(_m_paddw(*(__m64 *)(dword_C016CF18 + 5816), v33), 4u);
    v42 = _mm_cvtsi64_si32(v41);
    v43 = _m_psrlqi(v41, 0x10u);
    LOWORD(v40) = _mm_cvtsi64_si32(v43);
    v44 = _m_psrlqi(v43, 0x10u);
    v45 = *(uint32_t *)(dword_C016CF18 + 190608 + (v40 & 0x3FF0) + 4);
    ((uint32_t*)&dword_C0095690)[8] = *(uint32_t *)(dword_C016CF18 + 190608 + (v42 & 0x3FF0));
    ((uint32_t*)&dword_C0095690)[9] = v45;
    v46 = *(uint32_t *)(dword_C016CF18 + 190608 + (_mm_cvtsi64_si32(_m_psrlqi(v44, 0x10u)) & 0x3FF0) + 12);
    ((uint32_t*)&dword_C0095690)[10] = *(uint32_t *)(dword_C016CF18 + 190608 + (_mm_cvtsi64_si32(v44) & 0x3FF0) + 8);
    ((uint32_t*)&dword_C0095690)[11] = v46;
    v47 = _m_psllwi(_m_paddw(*(__m64 *)(dword_C016CF18 + 5832), v33), 4u);
    v48 = _mm_cvtsi64_si32(v47);
    v49 = _m_psrlqi(v47, 0x10u);
    LOWORD(v46) = _mm_cvtsi64_si32(v49);
    v50 = _m_psrlqi(v49, 0x10u);
    v51 = *(uint32_t *)(dword_C016CF18 + 207008 + (v46 & 0x3FF0) + 4);
    ((uint32_t*)&dword_C0095690)[12] = *(uint32_t *)(dword_C016CF18 + 207008 + (v48 & 0x3FF0));
    ((uint32_t*)&dword_C0095690)[13] = v51;
    v52 = *(uint32_t *)(dword_C016CF18 + 207008 + (_mm_cvtsi64_si32(_m_psrlqi(v50, 0x10u)) & 0x3FF0) + 12);
    ((uint32_t*)&dword_C0095690)[14] = *(uint32_t *)(dword_C016CF18 + 207008 + (_mm_cvtsi64_si32(v50) & 0x3FF0) + 8);
    ((uint32_t*)&dword_C0095690)[15] = v52;
    v53 = _m_psllwi(_m_paddw(*(__m64 *)(dword_C016CF18 + 5848), v33), 4u);
    v54 = _mm_cvtsi64_si32(v53);
    v55 = _m_psrlqi(v53, 0x10u);
    LOWORD(v52) = _mm_cvtsi64_si32(v55);
    v56 = _m_psrlqi(v55, 0x10u);
    v57 = *(uint32_t *)(dword_C016CF18 + 223408 + (v52 & 0x3FF0) + 4);
    ((uint32_t*)&dword_C0095690)[16] = *(uint32_t *)(dword_C016CF18 + 223408 + (v54 & 0x3FF0));
    ((uint32_t*)&dword_C0095690)[17] = v57;
    v58 = *(uint32_t *)(dword_C016CF18 + 223408 + (_mm_cvtsi64_si32(_m_psrlqi(v56, 0x10u)) & 0x3FF0) + 12);
    ((uint32_t*)&dword_C0095690)[18] = *(uint32_t *)(dword_C016CF18 + 223408 + (_mm_cvtsi64_si32(v56) & 0x3FF0) + 8);
    ((uint32_t*)&dword_C0095690)[19] = v58;
    v59 = _mm_mul_ps(*(__m128 *)(dword_C016CF18 + 305600), *(__m128 *)(dword_C016CF18 + 3280));
    v60 = *(__m128 *)(dword_C016CF18 + 3184);
    v61 = _mm_mul_ps(*(__m128 *)(dword_C016CF18 + 3168), *(__m128 *)&((uint32_t*)&dword_C0095690)[8]);
    v62 = _mm_max_ps(
            _mm_min_ps(
              _mm_add_ps(
                _mm_mul_ps(*(__m128 *)(dword_C016CF18 + 3152), *(__m128 *)&((uint32_t*)&dword_C0095690)[4]),
                _mm_mul_ps(*(__m128 *)(dword_C016CF18 + 305616), *(__m128 *)(dword_C016CF18 + 4448))),
              xmmword_C0095A50),
            xmmword_C0095A40);
    v63 = _mm_mul_ps(*(__m128 *)(dword_C016CF18 + 305632), *(__m128 *)(dword_C016CF18 + 4464));
    v64 = *(__m128 *)(dword_C016CF18 + 305648);
    *(__m128 *)(dword_C016CF18 + 305616) = v62;
    v65 = *(__m128 *)(v32 + 305664);
    v66 = _mm_max_ps(_mm_min_ps(_mm_add_ps(v61, v63), xmmword_C0095A50), xmmword_C0095A40);
    v67 = _mm_add_ps(_mm_mul_ps(v60, *(__m128 *)&((uint32_t*)&dword_C0095690)[12]), _mm_mul_ps(v64, *(__m128 *)(v32 + 4480)));
    v68 = _mm_mul_ps(*(__m128 *)(v32 + 3200), *(__m128 *)&((uint32_t*)&dword_C0095690)[16]);
    *(__m128 *)(v32 + 305632) = v66;
    v69 = _mm_mul_ps(v65, *(__m128 *)(v32 + 4496));
    v70 = _mm_max_ps(_mm_min_ps(v67, xmmword_C0095A50), xmmword_C0095A40);
    v71 = _mm_mul_ps(v62, *(__m128 *)(v32 + 2736));
    *(__m128 *)(v32 + 305648) = v70;
    v72 = _mm_add_ps(v71, _mm_mul_ps(v66, *(__m128 *)(v32 + 2752)));
    v73 = _mm_max_ps(_mm_min_ps(_mm_add_ps(v68, v69), xmmword_C0095A50), xmmword_C0095A40);
    v74 = _mm_mul_ps(v70, *(__m128 *)(v32 + 2768));
    *(__m128 *)(v32 + 305664) = v73;
    v75 = _mm_mul_ps(v73, *(__m128 *)(v32 + 2784));
    v76 = _m_psllwi(_m_paddw(*(__m64 *)(v32 + 5792), v33), 4u);
    v77 = _mm_cvtsi64_si32(v76);
    v78 = _m_psrlqi(v76, 0x10u);
    LOWORD(v58) = _mm_cvtsi64_si32(v78);
    v79 = _m_psrlqi(v78, 0x10u);
    v80 = *(uint32_t *)(v32 + 239808 + (v58 & 0x3FF0) + 4);
    ((uint32_t*)&dword_C0095690)[4] = *(uint32_t *)(v32 + 239808 + (v77 & 0x3FF0));
    ((uint32_t*)&dword_C0095690)[5] = v80;
    v81 = *(uint32_t *)(v32 + 239808 + (_mm_cvtsi64_si32(_m_psrlqi(v79, 0x10u)) & 0x3FF0) + 12);
    ((uint32_t*)&dword_C0095690)[6] = *(uint32_t *)(v32 + 239808 + (_mm_cvtsi64_si32(v79) & 0x3FF0) + 8);
    ((uint32_t*)&dword_C0095690)[7] = v81;
    v82 = _m_psllwi(_m_paddw(*(__m64 *)(v32 + 5808), v33), 4u);
    v83 = _mm_cvtsi64_si32(v82);
    v84 = _m_psrlqi(v82, 0x10u);
    LOWORD(v81) = _mm_cvtsi64_si32(v84);
    v85 = _m_psrlqi(v84, 0x10u);
    v86 = *(uint32_t *)(v32 + 256208 + (v81 & 0x3FF0) + 4);
    ((uint32_t*)&dword_C0095690)[8] = *(uint32_t *)(v32 + 256208 + (v83 & 0x3FF0));
    ((uint32_t*)&dword_C0095690)[9] = v86;
    v87 = *(uint32_t *)(v32 + 256208 + (_mm_cvtsi64_si32(_m_psrlqi(v85, 0x10u)) & 0x3FF0) + 12);
    ((uint32_t*)&dword_C0095690)[10] = *(uint32_t *)(v32 + 256208 + (_mm_cvtsi64_si32(v85) & 0x3FF0) + 8);
    ((uint32_t*)&dword_C0095690)[11] = v87;
    v88 = _m_psllwi(_m_paddw(*(__m64 *)(v32 + 5824), v33), 4u);
    v89 = _mm_cvtsi64_si32(v88);
    v90 = _m_psrlqi(v88, 0x10u);
    LOWORD(v87) = _mm_cvtsi64_si32(v90);
    v91 = _m_psrlqi(v90, 0x10u);
    v92 = *(uint32_t *)(v32 + 272608 + (v87 & 0x3FF0) + 4);
    ((uint32_t*)&dword_C0095690)[12] = *(uint32_t *)(v32 + 272608 + (v89 & 0x3FF0));
    ((uint32_t*)&dword_C0095690)[13] = v92;
    v93 = *(uint32_t *)(v32 + 272608 + (_mm_cvtsi64_si32(_m_psrlqi(v91, 0x10u)) & 0x3FF0) + 12);
    ((uint32_t*)&dword_C0095690)[14] = *(uint32_t *)(v32 + 272608 + (_mm_cvtsi64_si32(v91) & 0x3FF0) + 8);
    ((uint32_t*)&dword_C0095690)[15] = v93;
    v94 = _m_psllwi(_m_paddw(*(__m64 *)(v32 + 5840), v33), 4u);
    v95 = _mm_cvtsi64_si32(v94);
    v96 = _m_psrlqi(v94, 0x10u);
    LOWORD(v93) = _mm_cvtsi64_si32(v96);
    v97 = _m_psrlqi(v96, 0x10u);
    v98 = *(uint32_t *)(v32 + 289008 + (v93 & 0x3FF0) + 4);
    ((uint32_t*)&dword_C0095690)[16] = *(uint32_t *)(v32 + 289008 + (v95 & 0x3FF0));
    ((uint32_t*)&dword_C0095690)[17] = v98;
    v99 = *(uint32_t *)(v32 + 289008 + (_mm_cvtsi64_si32(_m_psrlqi(v97, 0x10u)) & 0x3FF0) + 12);
    ((uint32_t*)&dword_C0095690)[18] = *(uint32_t *)(v32 + 289008 + (_mm_cvtsi64_si32(v97) & 0x3FF0) + 8);
    ((uint32_t*)&dword_C0095690)[19] = v99;
    v100 = _mm_max_ps(
             _mm_min_ps(
               _mm_mul_ps(_mm_add_ps(_mm_add_ps(v72, v74), v75), xmmword_C0095A90),
               xmmword_C0095A50),
             xmmword_C0095A40);
    v101 = _mm_mul_ps(*(__m128 *)(v32 + 3232), *(__m128 *)&((uint32_t*)&dword_C0095690)[8]);
    v102 = *(__m128 *)(v32 + 3264);
    v103 = _mm_mul_ps(*(__m128 *)(v32 + 3248), *(__m128 *)&((uint32_t*)&dword_C0095690)[12]);
    *(__m128 *)&((uint32_t*)&dword_C0095690)[4] = _mm_mul_ps(*(__m128 *)(v32 + 3216), *(__m128 *)&((uint32_t*)&dword_C0095690)[4]);
    *(__m128 *)&((uint32_t*)&dword_C0095690)[8] = v101;
    v104 = _mm_mul_ps(*(__m128 *)&((uint32_t*)&dword_C0095690)[4], *(__m128 *)(v32 + 2736));
    *(__m128 *)&((uint32_t*)&dword_C0095690)[12] = v103;
    v105 = _mm_mul_ps(v101, *(__m128 *)(v32 + 2752));
    *(__m128 *)&((uint32_t*)&dword_C0095690)[16] = _mm_mul_ps(v102, *(__m128 *)&((uint32_t*)&dword_C0095690)[16]);
    v106 = _mm_max_ps(
             _mm_min_ps(
               _mm_add_ps(
                 _mm_mul_ps(
                   _mm_add_ps(
                     _mm_add_ps(_mm_add_ps(v104, v105), _mm_mul_ps(v103, *(__m128 *)(v32 + 2768))),
                     _mm_mul_ps(*(__m128 *)&((uint32_t*)&dword_C0095690)[16], *(__m128 *)(v32 + 2784))),
                   xmmword_C0095A90),
                 _mm_mul_ps(v59, *(__m128 *)(v32 + 3040))),
               xmmword_C0095A50),
             xmmword_C0095A40);
    v107 = _mm_max_ps(
             _mm_min_ps(_mm_add_ps(v100, _mm_mul_ps(v59, *(__m128 *)(v32 + 3056))), xmmword_C0095A50),
             xmmword_C0095A40);
    v108 = _mm_min_ps(
             _mm_add_ps(
               _mm_mul_ps(*(__m128 *)(v32 + 305600), *(__m128 *)(v32 + 3296)),
               _mm_mul_ps(v100, *(__m128 *)(v32 + 5328))),
             xmmword_C0095A50);
    *(__m128 *)(v32 + 305600) = xmmword_C0095670;
    xmmword_C0095660 = _mm_max_ps(v108, xmmword_C0095A40);
    v109 = 16 * HIDWORD(qword_C016CF1C);
    v110 = _mm_max_ps(
             _mm_min_ps(_mm_sub_ps(v106, *(__m128 *)&((uint32_t*)&dword_C0095690)[4]), xmmword_C0095A50),
             xmmword_C0095A40);
    v111 = _mm_max_ps(
             _mm_min_ps(_mm_sub_ps(v106, *(__m128 *)&((uint32_t*)&dword_C0095690)[8]), xmmword_C0095A50),
             xmmword_C0095A40);
    v112 = _mm_max_ps(
             _mm_min_ps(_mm_sub_ps(v106, *(__m128 *)&((uint32_t*)&dword_C0095690)[12]), xmmword_C0095A50),
             xmmword_C0095A40);
    v113 = _mm_max_ps(
             _mm_min_ps(_mm_sub_ps(v106, *(__m128 *)&((uint32_t*)&dword_C0095690)[16]), xmmword_C0095A50),
             xmmword_C0095A40);
    *(__m128 *)(v32 + v109 + 174208) = v110;
    *(__m128 *)(v32 + v109 + 190608) = v111;
    *(__m128 *)(v32 + v109 + 207008) = v112;
    *(__m128 *)(v32 + v109 + 223408) = v113;
    if ( v109 == 0 )
    {
      *(__m128 *)(v32 + 190592) = v110;
      *(__m128 *)(v32 + 206992) = v111;
      *(__m128 *)(v32 + 223392) = v112;
      *(__m128 *)(v32 + 239792) = v113;
    }
    v114 = _mm_max_ps(
             _mm_min_ps(_mm_sub_ps(v107, *(__m128 *)(v32 + 305616)), xmmword_C0095A50),
             xmmword_C0095A40);
    v115 = _mm_max_ps(
             _mm_min_ps(_mm_sub_ps(v107, *(__m128 *)(v32 + 305632)), xmmword_C0095A50),
             xmmword_C0095A40);
    v116 = _mm_max_ps(
             _mm_min_ps(_mm_sub_ps(v107, *(__m128 *)(v32 + 305648)), xmmword_C0095A50),
             xmmword_C0095A40);
    v117 = _mm_max_ps(
             _mm_min_ps(_mm_sub_ps(v107, *(__m128 *)(v32 + 305664)), xmmword_C0095A50),
             xmmword_C0095A40);
    *(__m128 *)(v32 + v109 + 239808) = v114;
    *(__m128 *)(v32 + v109 + 256208) = v115;
    *(__m128 *)(v32 + v109 + 272608) = v116;
    *(__m128 *)(v32 + v109 + 289008) = v117;
    if ( v109 == 0 )
    {
      *(__m128 *)(v32 + 256192) = v114;
      *(__m128 *)(v32 + 272592) = v115;
      *(__m128 *)(v32 + 288992) = v116;
      *(__m128 *)(v32 + 305392) = v117;
    }
    v118 = xmmword_C0095660;
    *(__m128 *)(dword_C016CF18 + 305696) = _mm_add_ps(
                                             _mm_mul_ps(
                                               _mm_sub_ps(
                                                 xmmword_C0095660,
                                                 *(__m128 *)(dword_C016CF18 + 305696)),
                                               xmmword_C0095680),
                                             *(__m128 *)(dword_C016CF18 + 305696));
    result = dword_C016CF18;
    xmmword_C0095650 = _mm_mul_ps(
                                   _mm_max_ps(
                                     _mm_min_ps(
                                       _mm_sub_ps(v118, *(__m128 *)(dword_C016CF18 + 305696)),
                                       xmmword_C0095A50),
                                     xmmword_C0095A40),
                                   *(__m128 *)(dword_C016CF18 + 2800));
    *(__m128 *)(dword_C016CF18 + 305680) = *(__m128 *)(dword_C016CF18 + 305600);
  }
  else
  {
    v120 = *(__m128 *)(dword_C016CF18 + 305680);
    *(__m128 *)(dword_C016CF18 + 305696) = _mm_add_ps(
                                             _mm_mul_ps(
                                               _mm_sub_ps(v120, *(__m128 *)(dword_C016CF18 + 305696)),
                                               xmmword_C0095680),
                                             *(__m128 *)(dword_C016CF18 + 305696));
    v121 = xmmword_C0095670;
    xmmword_C0095650 = _mm_mul_ps(
                                   _mm_max_ps(
                                     _mm_min_ps(
                                       _mm_sub_ps(v120, *(__m128 *)(dword_C016CF18 + 305696)),
                                       xmmword_C0095A50),
                                     xmmword_C0095A40),
                                   *(__m128 *)(dword_C016CF18 + 2800));
    *(__m128 *)(dword_C016CF18 + 305600) = xmmword_C0095670;
    result = dword_C016CF18;
    *(__m128 *)(dword_C016CF18 + 305680) = v121;
  }
  return xmmword_C0095650;
}
int sub_C01AB81C(int a1)
{
  unsigned int v2; 

  *(float *)&v2 = (double)(1058400 / a1) * flt_C016CF70;
  xmmword_C0095680 = pvl_mm_shuffle_ps(pvl_xmm_u32((uint32_t)(v2)), pvl_xmm_u32((uint32_t)(v2)), 0);
  return a1;
}
int sub_C01AB868()
{
  return 0;
}
int sub_C01ABA70()
{
  uint8_t *v0; 
  const uintptr_t ctx = dword_C016CF18;

  v0 = (uint8_t *)ctx;
  pvl_ctx_field_set(ctx, 7468, ctx + 6140);
  v0[5968] = -1;
  v0[5969] = -1;
  v0[5970] = -1;
  v0[5971] = -1;
  pvl_ctx_field_set(ctx, 7472, ctx + 6140);
  pvl_ctx_field_set(ctx, 8804, ctx + 7476);
  pvl_ctx_field_set(ctx, 8808, ctx + 7476);
  pvl_ctx_field_set(ctx, 8812, ctx + 7476);
  pvl_ctx_field_set(ctx, 8816, ctx + 7476);
  return 0;
}
int sub_C01ABAFC()
{
  int result; 
  double v1; 
  double v2; 

  result = 0;
  v1 = v2;
  do
  {
    if ( result % 4 != 0 )
    {
      *(float *)(dword_C016CF18 + 4 * result + 8820) = (dbl_C016CFB0 - (double)(result % 4) * dbl_C016CFB8) * v1;
    }
    else
    {
      v1 = dbl_C016CFB0 / (double)(4 << (result / 4));
      *(float *)(dword_C016CF18 + 4 * result + 8820) = v1;
    }
    ++result;
  }
  while ( result < 64 );
  return result;
}
char sub_C01ABB90(int a1, unsigned int a2)
{
  char result; 
  bool v3; 
  uintptr_t v4;

  result = 0;
  if ( a2 == 7 )
  {
    result = 1;
  }
  else if ( a2 > 8 )
  {
    return result;
  }
  v3 = result == 0;
  v4 = dword_C016CF18;
  *(uint8_t *)(a1 + v4 + 5972) = a2;
  if ( v3 )
  {
    uint8_t *slot = (uint8_t *)pvl_ctx_field_host(v4, 7472);
    *(uint32_t *)(void *)slot = (uint32_t)a1;
    *(uint32_t *)(void *)(slot + 4) = a2;
    result = (char)(uintptr_t)v4;
    pvl_ctx_field_add(v4, 7472, 8);
  }
  else
  {
    uint8_t *slot = (uint8_t *)pvl_ctx_field_host(v4, 8808);
    *(uint32_t *)(void *)slot = (uint32_t)a1;
    *(uint32_t *)(void *)(slot + 4) = a2;
    result = (char)(uintptr_t)v4;
    pvl_ctx_field_add(v4, 8808, 8);
  }
  return result;
}
char sub_C01ABC1C()
{
  sub_C01ABB90(130, 1u);
  sub_C01ABB90(165, 1u);
  sub_C01ABB90(117, 1u);
  sub_C01ABB90(74, 1u);
  sub_C01ABB90(138, 1u);
  sub_C01ABB90(106, 2u);
  sub_C01ABB90(115, 7u);
  sub_C01ABB90(10, 7u);
  sub_C01ABB90(11, 7u);
  sub_C01ABB90(19, 7u);
  sub_C01ABB90(145, 7u);
  sub_C01ABB90(95, 7u);
  sub_C01ABB90(6, 7u);
  sub_C01ABB90(7, 1u);
  sub_C01ABB90(132, 7u);
  sub_C01ABB90(112, 7u);
  sub_C01ABB90(131, 7u);
  sub_C01ABB90(133, 7u);
  sub_C01ABB90(126, 7u);
  sub_C01ABB90(146, 7u);
  sub_C01ABB90(18, 7u);
  sub_C01ABB90(105, 7u);
  return sub_C01ABB90(127, 7u);
}
char sub_C01ABE20()
{
  sub_C01ABB90(22, 4u);
  sub_C01ABB90(23, 7u);
  sub_C01ABB90(24, 4u);
  sub_C01ABB90(25, 7u);
  sub_C01ABB90(164, 5u);
  sub_C01ABB90(148, 4u);
  sub_C01ABB90(149, 4u);
  sub_C01ABB90(151, 4u);
  sub_C01ABB90(152, 4u);
  sub_C01ABB90(96, 7u);
  sub_C01ABB90(98, 7u);
  sub_C01ABB90(139, 7u);
  sub_C01ABB90(141, 3u);
  sub_C01ABB90(142, 7u);
  sub_C01ABB90(143, 7u);
  sub_C01ABB90(122, 7u);
  sub_C01ABB90(119, 7u);
  sub_C01ABB90(123, 7u);
  sub_C01ABB90(120, 7u);
  sub_C01ABB90(121, 7u);
  sub_C01ABB90(147, 7u);
  sub_C01ABB90(104, 7u);
  return sub_C01ABB90(150, 7u);
}
char sub_C01AC024()
{
  sub_C01ABB90(94, 7u);
  sub_C01ABB90(97, 7u);
  sub_C01ABB90(26, 7u);
  sub_C01ABB90(140, 7u);
  return sub_C01ABB90(153, 7u);
}
char sub_C01AC09C()
{
  sub_C01ABB90(93, 7u);
  sub_C01ABB90(107, 7u);
  sub_C01ABB90(124, 7u);
  sub_C01ABB90(116, 7u);
  sub_C01ABB90(103, 7u);
  sub_C01ABB90(73, 7u);
  return sub_C01ABB90(125, 7u);
}
char sub_C01AC140()
{
  sub_C01ABB90(100, 7u);
  sub_C01ABB90(99, 7u);
  sub_C01ABB90(128, 7u);
  sub_C01ABB90(129, 7u);
  sub_C01ABB90(9, 7u);
  sub_C01ABB90(114, 7u);
  return sub_C01ABB90(87, 7u);
}
char sub_C01AC1E4()
{
  sub_C01ABB90(118, 7u);
  sub_C01ABB90(17, 7u);
  sub_C01ABB90(76, 7u);
  sub_C01ABB90(37, 7u);
  sub_C01ABB90(113, 7u);
  sub_C01ABB90(84, 7u);
  sub_C01ABB90(92, 7u);
  sub_C01ABB90(86, 3u);
  sub_C01ABB90(14, 7u);
  sub_C01ABB90(13, 7u);
  return sub_C01ABB90(12, 3u);
}
char sub_C01AC2E0()
{
  sub_C01ABB90(77, 7u);
  sub_C01ABB90(78, 7u);
  sub_C01ABB90(85, 7u);
  sub_C01ABB90(80, 7u);
  sub_C01ABB90(83, 7u);
  sub_C01ABB90(79, 7u);
  sub_C01ABB90(82, 7u);
  return sub_C01ABB90(81, 7u);
}
char sub_C01AC398()
{
  sub_C01ABB90(35, 1u);
  sub_C01ABB90(36, 1u);
  sub_C01ABB90(163, 1u);
  sub_C01ABB90(20, 1u);
  sub_C01ABB90(21, 1u);
  sub_C01ABB90(108, 1u);
  sub_C01ABB90(109, 1u);
  sub_C01ABB90(110, 1u);
  sub_C01ABB90(111, 1u);
  sub_C01ABB90(1, 1u);
  sub_C01ABB90(2, 1u);
  sub_C01ABB90(3, 1u);
  sub_C01ABB90(4, 1u);
  sub_C01ABB90(27, 1u);
  sub_C01ABB90(28, 1u);
  sub_C01ABB90(29, 1u);
  sub_C01ABB90(30, 1u);
  sub_C01ABB90(31, 1u);
  sub_C01ABB90(32, 1u);
  sub_C01ABB90(33, 1u);
  return sub_C01ABB90(34, 1u);
}
int *sub_C01AC568(int a1)
{
  uint8_t *v1; 
  int *v2; 
  int v3; 
  int *result; 
  int v5; 

  const uintptr_t ctx = dword_C016CF18;
  v1 = (uint8_t *)(ctx + 5972);
  memset((void *)(ctx + 5972), 0xFFu, 0xA4u);
  v1 += 164;
  *v1 = -1;
  v1[1] = -1;
  pvl_ctx_field_set(ctx, 7472, ctx + 6140);
  pvl_ctx_field_set(ctx, 8808, ctx + 7476);
  sub_C01ABC1C();
  sub_C01ABE20();
  if ( a1 == 1 )
    sub_C01AC024();
  sub_C01AC09C();
  sub_C01ABB90(90, 7u);
  sub_C01ABB90(89, 7u);
  sub_C01ABB90(88, 7u);
  sub_C01AC140();
  sub_C01AC1E4();
  sub_C01AC2E0();
  sub_C01ABB90(154, 6u);
  sub_C01ABB90(102, 1u);
  sub_C01ABB90(101, 6u);
  sub_C01ABB90(91, 6u);
  pvl_ctx_field_set(ctx, 7468, (uintptr_t)pvl_ctx_field_host(ctx, 7472));
  pvl_ctx_field_set(ctx, 8804, (uintptr_t)pvl_ctx_field_host(ctx, 8808));
  sub_C01ABB90(8, 6u);
  sub_C01ABB90(75, 6u);
  sub_C01AC398();
  sub_C01ABB90(5, 3u);
  pvl_ctx_field_set(ctx, 8812, ctx + 7476);
  pvl_ctx_field_set(ctx, 8816, (uintptr_t)pvl_ctx_field_host(ctx, 8804));
  v2 = (int *)(ctx + 6140);
  if ( v2 < (int *)pvl_ctx_field_host(ctx, 7472) )
  {
    int *end = (int *)pvl_ctx_field_host(ctx, 7472);
    do
    {
      v3 = 16 * *v2;
      v2[1] *= 16;
      *v2 = v3;
      v2 += 2;
    }
    while ( v2 < end );
  }
  result = (int *)(ctx + 7476);
  if ( result < (int *)pvl_ctx_field_host(ctx, 8808) )
  {
    int *end = (int *)pvl_ctx_field_host(ctx, 8808);
    do
    {
      v5 = 16 * *result;
      result[1] *= 16;
      *result = v5;
      result += 2;
    }
    while ( result < end );
  }
  return result;
}
int sub_C01AC760(int a1)
{
  int i; 
  int result; 
  double j; 

  _m_empty();
  for ( i = 0; i < 64; *(float *)(dword_C016CF18 + 4 * i + 9244) = dbl_C016CFB0 - j )
  {
    result = a1 - 1;
    for ( j = dbl_C016CFB0; result >= 0; j = j * (dbl_C016CFB0 - *(float *)(dword_C016CF18 + 4 * i + 8820)) )
      --result;
    ++i;
  }
  return result;
}
int sub_C01AC7D4()
{
  int result; 
  uintptr_t v1;

  for ( result = -144; result != 0; result += 16 )
  {
    v1 = dword_C016CF18;
    *(__m128 *)(result + dword_C016CF18 + 9232) = pvl_mm_shuffle_ps(pvl_xmm_u32(0x3F7FFE00u), pvl_xmm_u32(0x3F7FFE00u), 0);
    *(__m128 *)(result + v1 + 9648) = pvl_mm_shuffle_ps(pvl_xmm_u32(0x3F7FFE00u), pvl_xmm_u32(0x3F7FFE00u), 0);
  }
  return result;
}
int sub_C01AC830()
{
  uint8_t *v0; 

  memset((void *)dword_C016CF18, 0, 0x40u);
  _m_empty();
  sub_C01ABAFC();
  v0 = (uint8_t *)dword_C016CF18;
  *(uint8_t *)(dword_C016CF18 + 5968) = 0;
  v0[5969] = 0;
  v0[5970] = 0;
  v0[5971] = 0;
  sub_C01AC568(0);
  _m_empty();
  sub_C01AC760((int)(((uintptr_t)pvl_ctx_field_host(dword_C016CF18, 8804) -
                      (dword_C016CF18 + 7476)) >> 3));
  return sub_C01AC7D4();
}
int sub_C01AC8AC()
{
  int result; 
  const uintptr_t ctx = dword_C016CF18;

  pvl_ctx_field_set(ctx, 8812, ctx + 7476);
  result = (int)ctx;
  pvl_ctx_field_set(ctx, 8816, (uintptr_t)pvl_ctx_field_host(ctx, 8804));
  return result;
}
int sub_C01AC8D0(int a1, int a2)
{
  int i; 

  if ( a1 == *(char *)(a2 + dword_C016CF18 + 5968) )
    return 0;
  sub_C01AC568(a1);
  _m_empty();
  sub_C01AC760((int)(((uintptr_t)pvl_ctx_field_host(dword_C016CF18, 8804) -
                      (dword_C016CF18 + 7476)) >> 3));
  for ( i = -144; i != 0; i += 16 )
    *(__m128 *)(i + dword_C016CF18 + 9648) = pvl_mm_shuffle_ps(pvl_xmm_u32(0x3F7FFE00u), pvl_xmm_u32(0x3F7FFE00u), 0);
  *(uint8_t *)(a2 + dword_C016CF18 + 5968) = a1;
  return 0;
}
BOOL sub_C01AC988(int a1)
{
  return *(int8_t *)(a1 + dword_C016CF18 + 5972) >= 0;
}
int sub_C01AC9AC(int a1, int a2, unsigned int a3)
{
  uintptr_t v3;

  if ( a2 != 3 )
  {
    v3 = dword_C016CF18;
    *(uint32_t *)(dword_C016CF18 + 4 * a2) = a3;
    if ( a3 >= 0x40 )
    {
      *(uint32_t *)(16 * a2 + v3 + 9088 + 4 * a1) = 1065352704;
      *(uint32_t *)(16 * a2 + v3 + 9504 + 4 * a1) = 1065352704;
    }
    else
    {
      *(uint32_t *)(16 * a2 + v3 + 9088 + 4 * a1) = *(uint32_t *)(v3 + 4 * a3 + 8820);
      *(uint32_t *)(16 * a2 + v3 + 9504 + 4 * a1) = *(uint32_t *)(v3 + 4 * a3 + 9248);
    }
    if ( a2 == 7 )
    {
      *(uint32_t *)(v3 + 12) = a3;
      if ( a3 < 0x40 )
      {
        *(uint32_t *)(v3 + 4 * a1 + 9136) = *(uint32_t *)(v3 + 4 * a3 + 8820);
        *(uint32_t *)(v3 + 4 * a1 + 9552) = *(uint32_t *)(v3 + 4 * a3 + 9248);
      }
      else
      {
        *(uint32_t *)(v3 + 4 * a1 + 9552) = 1065352704;
        *(uint32_t *)(v3 + 4 * a1 + 9136) = 1065352704;
      }
    }
  }
  return 0;
}
uint32_t *sub_C01ACA88(uint32_t *a1, uint32_t *a2)
{
  uint32_t *result; 
  uintptr_t v3;
  uint32_t *v4; 
  __m128 v5; 

  result = a1;
  if ( a1 < a2 )
  {
    v3 = dword_C016CF18;
    v4 = a1;
    do
    {
      result = (uint32_t *)*v4;
      v5 = _mm_mul_ps(
             _mm_sub_ps(*(__m128 *)(v3 + *v4 + 64), *(__m128 *)(v3 + *v4 + 2720)),
             *(__m128 *)(v3 + v4[1] + 9088));
      v4 += 2;
      _mm_stream_ps((float *)((char *)result + v3 + 2720), _mm_add_ps(v5, *(__m128 *)((char *)result + v3 + 2720)));
    }
    while ( v4 < a2 );
  }
  return result;
}
int sub_C01ACAF6()
{
  uint32_t *v0; 
  unsigned int v1; 
  int result; 
  void *vars0; 
  void *retaddr = NULL; 

  vars0 = retaddr;
  const uintptr_t ctx = dword_C016CF18;
  sub_C01ACA88((uint32_t *)(ctx + 6140),
               (uint32_t *)pvl_ctx_field_host(ctx, 7468));
  v0 = (uint32_t *)pvl_ctx_field_host(ctx, 8812);
  _mm_stream_ps(
    (float *)(dword_C016CF18 + *v0 + 2720),
    _mm_add_ps(
      _mm_mul_ps(
        _mm_sub_ps(*(__m128 *)(dword_C016CF18 + *v0 + 64), *(__m128 *)(dword_C016CF18 + *v0 + 2720)),
        *(__m128 *)(dword_C016CF18 + 9504 + v0[1])),
      *(__m128 *)(dword_C016CF18 + *v0 + 2720)));
  {
    uint8_t *next = (uint8_t *)v0 + 8;
    v1 = (uint32_t)(uintptr_t)next;
    pvl_ctx_field_set(ctx, 8812, (uintptr_t)next);
    result = (int)ctx;
    if ( next >= (uint8_t *)pvl_ctx_field_host(ctx, 8804) )
    {
      result = (int)ctx;
      pvl_ctx_field_set(ctx, 8812, ctx + 7476);
    }
  }
  return result;
}
uint32_t *sub_C01ACBB0()
{
  return sub_C01ACA88((uint32_t *)pvl_ctx_field_host(dword_C016CF18, 7468),
                      (uint32_t *)pvl_ctx_field_host(dword_C016CF18, 7472));
}
int sub_C01ACBE2(int *a1)
{
  int result; 
  void *vars0; 
  void *retaddr = NULL; 

  vars0 = retaddr;
  result = *a1;
  _mm_stream_ps(
    (float *)(dword_C016CF18 + *a1 + 2720),
    _mm_add_ps(
      _mm_mul_ps(
        _mm_sub_ps(*(__m128 *)(dword_C016CF18 + *a1 + 64), *(__m128 *)(dword_C016CF18 + *a1 + 2720)),
        *(__m128 *)(dword_C016CF18 + 9504 + a1[1])),
      *(__m128 *)(dword_C016CF18 + *a1 + 2720)));
  return result;
}
int sub_C01ACC52()
{
  int result; 

  for ( result = -144; result != 0; result += 16 )
    *(__m128 *)(result + dword_C016CF18 + 9648) = pvl_mm_shuffle_ps(pvl_xmm_u32(0x3F7FFE00u), pvl_xmm_u32(0x3F7FFE00u), 0);
  return result;
}
__m128 *sub_C01ACC90()
{
  int v0; 
  uintptr_t v1;
  double *v2; 
  double v3; 
  double v4; 
  double v5; 
  __m128 v6; 
  __m128 *result; 
  __m128 v8; 
  __m128 v9; 
  __m128 v10; 
  unsigned int v11; 
  unsigned int v12; 
  unsigned int v13; 

  v0 = -32768;
  xmmword_C00956E0 = _mm_setzero_ps();
  xmmword_C00956F0 = _mm_setzero_ps();
  xmmword_C0095700 = _mm_setzero_ps();
  xmmword_C0095710 = _mm_setzero_ps();
  xmmword_C0095720 = _mm_setzero_ps();
  xmmword_C0095730 = _mm_setzero_ps();
  xmmword_C0095740 = _mm_setzero_ps();
  xmmword_C0095750 = _mm_setzero_ps();
  xmmword_C0095760 = _mm_setzero_ps();
  xmmword_C0095770 = _mm_setzero_ps();
  xmmword_C0095780 = _mm_setzero_ps();
  xmmword_C0095790 = _mm_setzero_ps();
  xmmword_C00957A0 = _mm_setzero_ps();
  do
  {
    v1 = dword_C016CF18;
    *(__m128 *)(v0 + dword_C016CF18 + 42448) = _mm_setzero_ps();
    *(__m128 *)(v0 + v1 + 75232) = _mm_setzero_ps();
    *(__m128 *)(v0 + v1 + 108016) = _mm_setzero_ps();
    *(__m128 *)(v0 + v1 + 140800) = _mm_setzero_ps();
    v0 += 16;
  }
  while ( v0 != 0 );
  *(__m128 *)(dword_C016CF18 + 140832) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 140816) = _mm_setzero_ps();
  xmmword_C00957E0 = _mm_setzero_ps();
  xmmword_C00957D0 = _mm_setzero_ps();
  xmmword_C00957C0 = _mm_setzero_ps();
  xmmword_C00957B0 = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 140880) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 140864) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 140848) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 140944) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 140928) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 140912) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 140896) = _mm_setzero_ps();
  dbl_C0095830 = 0.0;
  dbl_C0095838 = 0.0;
  dbl_C0095840 = 0.0;
  dbl_C0095848 = 0.0;
  v2 = (double *)dword_C016CF18;
  *(double *)(dword_C016CF18 + 140960) = 0.0;
  v2[17621] = 0.0;
  v2[17622] = 0.0;
  v2[17623] = 0.0;
  v3 = flt_C0095D10;
  *(__m128 *)(dword_C016CF18 + 141008) = _mm_setzero_ps();
  v4 = flt_C0095D14;
  *(__m128 *)(dword_C016CF18 + 140992) = _mm_setzero_ps();
  v5 = flt_C0095D1C;
  *(__m128 *)(dword_C016CF18 + 141040) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 141024) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 141088) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 141120) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 141104) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 141072) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 141056) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 141152) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 141136) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 141232) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 141216) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 141200) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 141184) = _mm_setzero_ps();
  *(__m128 *)(dword_C016CF18 + 141168) = _mm_setzero_ps();
  v6 = xmmword_C0095A60;
  result = (__m128 *)dword_C016CF18;
  *(float *)&v11 = v3 * flt_C016CFD0;
  v8 = pvl_xmm_u32(v11);
  *(float *)&v12 = v4 * flt_C016CFD0;
  v9 = pvl_xmm_u32(v12);
  *(float *)&v13 = v5 * flt_C016CFD0;
  xmmword_C0095820 = pvl_mm_shuffle_ps(pvl_xmm_u32((uint32_t)(v13)), pvl_xmm_u32((uint32_t)(v13)), 0);
  xmmword_C0095810 = pvl_mm_shuffle_ps(pvl_xmm_u32(0x3F7FFE00u), pvl_xmm_u32(0x3F7FFE00u), 0);
  xmmword_C0095800 = pvl_mm_shuffle_ps(v9, v9, 0);
  xmmword_C00957F0 = pvl_mm_shuffle_ps(v8, v8, 0);
  *(__m128 *)(dword_C016CF18 + 4640) = xmmword_C0095A60;
  result[293] = v6;
  v10 = xmmword_C0095A50;
  result[292] = xmmword_C0095A50;
  result[289] = v10;
  return result;
}
int sub_C01AD6A8(int a1)
{
  return a1 - 872035801;
}
int sub_C01AEBBC()
{
  return 0;
}
void pvl_nullsub_1()
{
  ;
}
int sub_C01AEBC4(int a1)
{
  return a1;
}
int sub_C01AEBCC(int a1, int a2)
{
  return a2;
}
int sub_C01AEBE0()
{
  memset((void *)(dword_C016CF18 + 2720), 0, 0xA60u);
  memset((void *)(dword_C016CF18 + 64), 0, 0xA60u);
  memset((void *)(dword_C016CF18 + 5376), 0, 0x1A0u);
  memset((void *)(dword_C016CF18 + 5792), 0, 0x40u);
  return 0;
}
int sub_C01AEC5C(int a1, int a2, int a3)
{
  int v4; 
  int v6; 

  if ( a2 == 35 || a2 == 36 || a2 == 163 )
  {
    if ( sub_C01AA6D8(a1) == 1 )
      return 0;
  }
  else if ( (a2 == 92 || a2 == 140 || a2 == 153) && sub_C01AA6D8(a1) == 2 )
  {
    return 0;
  }
  v6 = sub_C01AEBCC(a2, a3);
  _m_empty();
  if ( sub_C01AC988(a2) )
  {
    *(float *)(dword_C016CF18 + 16 * a2 + 64 + 4 * a1) = flt_C016D070 * (double)v6;
  }
  else
  {
    uintptr_t v3 = dword_C016CF18;
    *(float *)(dword_C016CF18 + 16 * a2 + 2720 + 4 * a1) = flt_C016D070 * (double)v6;
    if ( a2 < 155 || a2 > 162 )
      v4 = -1;
    else
      v4 = a2 - 155;
    if ( v4 >= 0 )
      *(uint16_t *)(v3 + 8 * v4 + 2 * a1 + 5792) = v6;
  }
  return 0;
}
int sub_C01AED98(int a1, int a2, int a3)
{
  int v3; 
  int v4; 
  int v5; 

  if ( a2 >= 38 && a2 <= 72 )
  {
    if ( a2 >= 58 )
      v4 = a2 - 48;
    else
      v4 = (a2 - 38) >> 1;
    v3 = v4;
  }
  else
  {
    v3 = -1;
  }
  v5 = v3;
  if ( v3 < 0 )
    return -1;
  _m_empty();
  *(float *)(dword_C016CF18 + 16 * v5 + 5376 + 4 * a1) = (double)a3 * flt_C016D074;
  return 0;
}

/* relocation table and C function-pointer table patching */
static const uint32_t g_pvl_reloc_s[9515] = {
  0x95bfcu,0x95bf8u,0x95bf4u,0x95be8u,0x95be4u,0x95be0u,0x95bdcu,0x95bd8u,0x95bd4u,0x95bd0u,0x95bccu,0x95bc8u,0x95bc4u,0x95bc0u,0x95bbcu,0x95bb8u,
  0x95bb4u,0x95bb0u,0x95bacu,0x95ba8u,0x95ba4u,0x95ba0u,0x95b9cu,0x95b98u,0x95b94u,0x95b90u,0x95b8cu,0x95b88u,0x95b84u,0x95b80u,0x95b7cu,0x95b78u,
  0x95b74u,0x95d88u,0x95d78u,0x95d70u,0x95d54u,0x95d50u,0x95d4cu,0x95d48u,0x95d44u,0x95d40u,0x95d3cu,0x95d38u,0x95d34u,0x95d30u,0x95d2cu,0x95d28u,
  0x95d24u,0x95d20u,0x95c50u,0x95c4cu,0x95c48u,0x95c44u,0x95c40u,0x95c3cu,0x95c38u,0x95c34u,0x95c30u,0x95c2cu,0x95c28u,0x95c24u,0x95c20u,0x95c1cu,
  0x95c18u,0x95c14u,0x95c10u,0x95c0cu,0x95c08u,0x95c04u,0x95c00u,0x95edcu,0xe4230u,0xe6908u,0xe6904u,0xe6900u,0xe68fcu,0xe68f8u,0xe68f4u,0xe68f0u,
  0xe68ecu,0xe68e8u,0xe68e4u,0xe68e0u,0xe68dcu,0xe68d8u,0xe68d4u,0xe68d0u,0xe68ccu,0xe68c8u,0xe68c4u,0xe68c0u,0xe68bcu,0xe68b8u,0xe68b4u,0xe68b0u,
  0xe68acu,0xe68a8u,0xe68a4u,0xe68a0u,0xe689cu,0xe6898u,0xe6894u,0xe6890u,0xe688cu,0xe6888u,0xe6858u,0xe72d4u,0xe72d0u,0xe72ccu,0xe72c8u,0xe72a0u,
  0xe7c88u,0xe83f8u,0xe83ecu,0xe83e0u,0xe83d4u,0xe83c8u,0xe83bcu,0xe83b0u,0xe83a4u,0xe8398u,0xe838cu,0xe859cu,0xe8590u,0xe8584u,0xe8560u,0xe8554u,
  0xe8548u,0xe853cu,0xe8530u,0xe8524u,0xe84e8u,0xe84dcu,0xe8494u,0xe8488u,0xe8470u,0xe8464u,0xe8458u,0xe844cu,0xe8428u,0xe841cu,0xe8434u,0xe8440u,
  0xe847cu,0xe84a0u,0xe84acu,0xe84b8u,0xe84c4u,0xe84d0u,0xe84f4u,0xe8500u,0xe850cu,0xe8518u,0xe856cu,0xe8578u,0xe85a8u,0xe85b4u,0xe85c0u,0xe85ccu,
  0xe85d8u,0xe85e4u,0xe85f0u,0xe85fcu,0xe8410u,0xe8404u,0xe8608u,0xe8614u,0xe8620u,0xe862cu,0xe8638u,0xe8644u,0xe8650u,0xe865cu,0xe8668u,0xe8674u,
  0xe8680u,0xe868cu,0xe8698u,0xe86a4u,0xe86b0u,0xe86bcu,0xe8b4cu,0xe8b48u,0xe8b44u,0xe8b40u,0xe8b3cu,0xe8b38u,0xe8b34u,0xe8b30u,0xe8b2cu,0xe8b28u,
  0xe8b24u,0xe8b20u,0xe8b1cu,0xe8b18u,0xe8b14u,0xe8b10u,0xe8b0cu,0xe8b08u,0xe8b04u,0xe8b00u,0xe8afcu,0xe8af8u,0xe8af4u,0xe8af0u,0xe8aecu,0xe8ae8u,
  0xe8ae4u,0xe8ae0u,0xe8adcu,0xe8ad4u,0xe8ad8u,0xe8ad0u,0xe8accu,0xe8ac8u,0xe8ac4u,0xe8ac0u,0xe8abcu,0xe8ab8u,0xe9dc0u,0xe9df8u,0xf20ccu,0xf2f90u,
  0x159768u,0x1596b8u,0x159648u,0x15963cu,0x16d1fcu,0x16d1f1u,0x16d1ecu,0x16d1dcu,0x16d1e6u,0x16d1d3u,0x16d1ceu,0x16d1c8u,0x16d1c2u,0x16d1bcu,0x16d281u,0x16d27cu,
  0x16d273u,0x16d2c0u,0x16d264u,0x16d25eu,0x16d258u,0x16d252u,0x16d23du,0x16d20bu,0x16d28eu,0x16d203u,0x1719fcu,0x1719f8u,0x1719f4u,0x1719f0u,0x1719ecu,0x1719e8u,
  0x1719e4u,0x1719e0u,0x1719dcu,0x1719d8u,0x17191cu,0x1718e1u,0x1718e8u,0x171beeu,0x171b92u,0x171b8bu,0x171b98u,0x171b9eu,0x171baeu,0x171a0cu,0x171a08u,0x171a04u,
  0x171a00u,0x171c70u,0x171c6au,0x171c80u,0x171c87u,0x171c9au,0x171ca5u,0x171cb3u,0x171cbfu,0x171ccbu,0x171cd7u,0x171ce3u,0x171cefu,0x171d24u,0x171d38u,0x171d4cu,
  0x171d60u,0x171d72u,0x171d81u,0x171d8du,0x171d99u,0x171da5u,0x171db1u,0x171dbdu,0x171dc9u,0x171c65u,0x171c13u,0x171fe4u,0x171fcau,0x171fc5u,0x171f7bu,0x1721fcu,
  0x1721dcu,0x1721e5u,0x1721f5u,0x172138u,0x17203du,0x172047u,0x17205cu,0x172081u,0x17208du,0x172099u,0x1720a5u,0x1720b1u,0x1720bdu,0x1720c9u,0x1720d5u,0x1720e1u,
  0x1720edu,0x1720fbu,0x172108u,0x172114u,0x172121u,0x172038u,0x17235eu,0x172347u,0x17234cu,0x1723b2u,0x172342u,0x1723adu,0x17231du,0x1723ccu,0x1723eeu,0x1722ceu,
  0x172368u,0x172238u,0x172209u,0x172218u,0x1725eau,0x1725efu,0x17256au,0x172565u,0x172543u,0x1724f8u,0x17250cu,0x1724b0u,0x1724a8u,0x1724ccu,0x1724a0u,0x17249au,
  0x172468u,0x172447u,0x172436u,0x172451u,0x1726f3u,0x172749u,0x1727a6u,0x1726eeu,0x172744u,0x1727a1u,0x172696u,0x1726aau,0x1726ccu,0x172711u,0x172760u,0x1727c0u,
  0x172613u,0x172609u,0x172603u,0x1728bbu,0x1728b7u,0x1728c0u,0x1728dau,0x1728ebu,0x172905u,0x17291du,0x172938u,0x172944u,0x172960u,0x17297au,0x17298bu,0x1729a6u,
  0x1729b2u,0x1729ceu,0x1729dcu,0x1729f7u,0x172859u,0x17280eu,0x172badu,0x172b6eu,0x172ac2u,0x172a99u,0x172b0bu,0x172a51u,0x172a03u,0x172a56u,0x172aa7u,0x172acau,
  0x172adbu,0x172af5u,0x172defu,0x172da1u,0x172db6u,0x172d87u,0x172dd0u,0x172d72u,0x172d99u,0x172dbcu,0x172d57u,0x172d7eu,0x172dc7u,0x172cfdu,0x172d09u,0x172d1cu,
  0x172cd5u,0x172c26u,0x172c21u,0x172fdcu,0x172fd1u,0x172fcau,0x172fbfu,0x172fb9u,0x172fb0u,0x172fabu,0x172fa5u,0x172f88u,0x172ef2u,0x172e8cu,0x172e45u,0x172e1bu,
  0x172e82u,0x172e04u,0x172e68u,0x172e71u,0x1730c0u,0x1730c5u,0x1730d5u,0x17313au,0x17314fu,0x17315cu,0x173171u,0x17317eu,0x1731a4u,0x1731beu,0x1731e0u,0x1731efu,
  0x1730bbu,0x17309cu,0x17310eu,0x173091u,0x173070u,0x173114u,0x17302cu,0x173026u,0x173005u,0x173122u,0x1733ddu,0x1733f7u,0x1733d7u,0x1733e5u,0x1733f2u,0x1733bdu,
  0x1733c9u,0x1733edu,0x173372u,0x17337eu,0x173391u,0x173339u,0x173290u,0x173269u,0x173242u,0x1735a1u,0x17353fu,0x173577u,0x1735e1u,0x1734f1u,0x173506u,0x1735ebu,
  0x1734d7u,0x173520u,0x1734c2u,0x1734e9u,0x17350cu,0x173554u,0x1735c4u,0x1735cdu,0x1734a4u,0x1734ceu,0x173517u,0x173460u,0x1737e9u,0x1737e4u,0x1737c2u,0x1736fau,
  0x1736beu,0x1739ccu,0x173983u,0x173972u,0x1738b5u,0x1738ceu,0x1738e3u,0x1738f0u,0x173930u,0x17394au,0x17398cu,0x1739a1u,0x1739bbu,0x1738a9u,0x17389cu,0x173842u,
  0x173858u,0x173801u,0x173816u,0x17382cu,0x173b81u,0x173b5du,0x173b32u,0x173a5eu,0x173aa0u,0x173ad4u,0x173a35u,0x173a4fu,0x173a77u,0x173a91u,0x173aabu,0x173ac5u,
  0x173d46u,0x173d5bu,0x173d70u,0x173d9du,0x173db7u,0x173dc8u,0x173de2u,0x173d41u,0x173c96u,0x173c72u,0x173c47u,0x173ff7u,0x173fd2u,0x173ff0u,0x173fccu,0x173f7eu,
  0x173f7au,0x173f76u,0x173f72u,0x173f66u,0x173f62u,0x173f5eu,0x173f5au,0x173f56u,0x173f52u,0x173f4eu,0x173f42u,0x173f46u,0x173f4au,0x173f6au,0x173f6eu,0x173f3eu,
  0x173f3au,0x173f36u,0x173f32u,0x173f2eu,0x173f2au,0x173f26u,0x173f02u,0x173e04u,0x173e1eu,0x173e39u,0x173e4cu,0x173e5cu,0x173e6cu,0x173e7cu,0x173e8cu,0x173e9cu,
  0x1741fau,0x1741d0u,0x1740e1u,0x1740a1u,0x17407du,0x17417du,0x174033u,0x174002u,0x17400cu,0x17401cu,0x17403du,0x1743aeu,0x1743bdu,0x17432du,0x174379u,0x174322u,
  0x174356u,0x1742feu,0x17423au,0x174276u,0x1742c3u,0x174412u,0x174422u,0x174432u,0x174447u,0x17447eu,0x1744bau,0x1744e7u,0x1744f9u,0x17450bu,0x17451fu,0x174533u,
  0x174545u,0x17457cu,0x174593u,0x1745a7u,0x1745bbu,0x1745cfu,0x174606u,0x17461du,0x17462fu,0x17466au,0x1746ddu,0x17474au,0x1747c3u,0x174804u,0x174834u,0x17484au,
  0x17489eu,0x1748eau,0x1748f5u,0x174909u,0x17491fu,0x17492cu,0x17494au,0x174965u,0x174980u,0x174998u,0x1749b3u,0x174a00u,0x174a16u,0x174a2eu,0x174a46u,0x174a5eu,
  0x174a76u,0x174a8cu,0x174a99u,0x174aa7u,0x174ab5u,0x174b10u,0x174b42u,0x174bacu,0x174c3du,0x174c80u,0x174c8cu,0x174cc6u,0x174ce8u,0x174d07u,0x174d1eu,0x174d4bu,
  0x174d6au,0x174d93u,0x174db6u,0x174de4u,0x174df2u,0x174ff3u,0x174e18u,0x174e46u,0x174e6fu,0x174e92u,0x174ec0u,0x174eceu,0x174eefu,0x174f1du,0x174f2bu,0x174fb5u,
  0x174fe7u,0x174ff8u,0x1750d8u,0x1751e4u,0x175006u,0x17501cu,0x175067u,0x175084u,0x17509au,0x1750ccu,0x1750ddu,0x1750ebu,0x175101u,0x17519fu,0x1751bcu,0x1751d8u,
  0x1751e9u,0x1751f7u,0x17520du,0x175220u,0x17522du,0x175241u,0x17525bu,0x175270u,0x17529au,0x1752a6u,0x1752b6u,0x1752d3u,0x1752e2u,0x1752f9u,0x175319u,0x175344u,
  0x175351u,0x175368u,0x17537eu,0x175394u,0x1753acu,0x1753c4u,0x1753dcu,0x1753f4u,0x17540cu,0x175424u,0x17543au,0x175453u,0x1754b3u,0x1754d0u,0x1754edu,0x175529u,
  0x175535u,0x175569u,0x175590u,0x1755afu,0x17561du,0x175655u,0x175673u,0x175693u,0x1756c8u,0x1756e2u,0x175709u,0x175717u,0x17573au,0x175783u,0x1757a7u,0x1757d6u,
  0x1757f8u,0x175816u,0x175836u,0x175879u,0x175887u,0x1758bdu,0x1758e1u,0x1758f7u,0x175918u,0x175949u,0x17596du,0x175983u,0x1759a4u,0x1759c0u,0x1759dau,0x175a01u,
  0x175a0fu,0x175a32u,0x175a67u,0x175a92u,0x175ab0u,0x175ad0u,0x175b13u,0x175b21u,0x175b46u,0x175b5eu,0x175b78u,0x175bb3u,0x175bd1u,0x175bf1u,0x175c27u,0x175c3fu,
  0x175c59u,0x175c94u,0x175cb2u,0x175cd2u,0x175d0eu,0x175d28u,0x175d65u,0x175d83u,0x175da3u,0x175dd7u,0x175e3bu,0x175e53u,0x175e6du,0x175e96u,0x175ec1u,0x175edfu,
  0x175effu,0x175f36u,0x175f4du,0x175f67u,0x175f90u,0x175fbbu,0x175fd9u,0x175ff9u,0x17619bu,0x176197u,0x176193u,0x17618fu,0x17618bu,0x176187u,0x176183u,0x17617fu,
  0x17617bu,0x176177u,0x176173u,0x17616cu,0x176030u,0x176047u,0x176061u,0x17608au,0x1760b5u,0x1760d3u,0x1760f3u,0x17612au,0x176141u,0x17620au,0x176247u,0x176261u,
  0x1762acu,0x1762ddu,0x176318u,0x17633au,0x17635eu,0x176385u,0x1763acu,0x1763c9u,0x1763deu,0x1763ffu,0x1763ffu,0x176414u,0x176435u,0x17644au,0x17646bu,0x176480u,
  0x1764a1u,0x1764b6u,0x1764c5u,0x1764d1u,0x1764e1u,0x1764f5u,0x17651au,0x176536u,0x17655cu,0x17656bu,0x176585u,0x1765b5u,0x1765e5u,0x176697u,0x176693u,0x17668fu,
  0x17668bu,0x176687u,0x176683u,0x17667cu,0x176610u,0x176640u,0x1766f3u,0x17671au,0x176738u,0x17675eu,0x176781u,0x1767a2u,0x1767deu,0x1767f8u,0x17680fu,0x17687bu,
  0x1768b1u,0x1768bfu,0x1768d5u,0x1768f6u,0x176910u,0x17692au,0x176944u,0x176961u,0x1769a1u,0x1769afu,0x1769c5u,0x1769e6u,0x176b47u,0x176b43u,0x176b3fu,0x176b3bu,
  0x176b37u,0x176b33u,0x176b2fu,0x176b28u,0x176a00u,0x176a1au,0x176a34u,0x176a55u,0x176a7cu,0x176a9fu,0x176ab4u,0x176ac7u,0x176adau,0x176aedu,0x176b00u,0x176bb2u,
  0x176bccu,0x176be3u,0x176c21u,0x176c2fu,0x176c4du,0x176c63u,0x176c7du,0x176c9fu,0x176cb9u,0x176cd2u,0x176cecu,0x176d06u,0x176d31u,0x176d47u,0x176d6au,0x176d8eu,
  0x176dc0u,0x176df4u,0x176e0cu,0x176e30u,0x176e61u,0x176e8fu,0x176ebfu,0x176ee2u,0x176f21u,0x176f2eu,0x176f63u,0x176f79u,0x176faau,0x176fd5u,0x176febu,0x177013u,
  0x17702eu,0x177049u,0x17707bu,0x177089u,0x1770acu,0x1770c2u,0x1770efu,0x177105u,0x17715bu,0x177189u,0x1771abu,0x1771d9u,0x1771ffu,0x1771ffu,0x177224u,0x17724cu,
  0x177277u,0x17729cu,0x1772cbu,0x1772f2u,0x17732cu,0x177367u,0x17739cu,0x1773d2u,0x1773ebu,0x177561u,0x17755du,0x177559u,0x177555u,0x177551u,0x17754du,0x177549u,
  0x177545u,0x177541u,0x17753du,0x177539u,0x177535u,0x177531u,0x17752du,0x177529u,0x177525u,0x177521u,0x17751du,0x177516u,0x17742au,0x177445u,0x17745bu,0x177473u,
  0x17747fu,0x17748fu,0x17749fu,0x1774c5u,0x1774e6u,0x177623u,0x1776aau,0x1776bau,0x1776c9u,0x1776d8u,0x1776fdu,0x177717u,0x177750u,0x17775cu,0x177782u,0x17779cu,
  0x1777efu,0x1777ffu,0x1778a5u,0x17788du,0x177891u,0x177895u,0x177899u,0x17789du,0x1778a1u,0x177889u,0x177882u,0x1777ffu,0x17780eu,0x17781du,0x177842u,0x17785cu,
  0x177929u,0x177943u,0x177995u,0x1779a5u,0x1779b4u,0x1779c3u,0x1779e8u,0x177a02u,0x177a3fu,0x177a59u,0x177a91u,0x177ae0u,0x177afau,0x177b0fu,0x177b32u,0x177b42u,
  0x177b51u,0x177b60u,0x177b85u,0x177b9fu,0x177c31u,0x177c4bu,0x177c6au,0x177c84u,0x177cbcu,0x177cccu,0x177cdbu,0x177ceau,0x177d47u,0x177d57u,0x177d66u,0x177d75u,
  0x177d9au,0x177db4u,0x177e06u,0x177e12u,0x177e1eu,0x177e2au,0x177e35u,0x177e41u,0x177e66u,0x177e80u,0x177ee6u,0x177ef2u,0x177efeu,0x177f0au,0x177f15u,0x177f21u,
  0x177f46u,0x177f60u,0x177fb3u,0x177fc7u,0x177fd6u,0x177ffbu,0x178162u,0x17815eu,0x17815au,0x178156u,0x178152u,0x17814eu,0x17814au,0x178146u,0x178142u,0x17813eu,
  0x17813au,0x178136u,0x17812fu,0x178015u,0x178068u,0x178078u,0x178087u,0x178096u,0x1780bbu,0x1780d5u,0x1780efu,0x178109u,0x1781c6u,0x17820cu,0x17821cu,0x17822bu,
  0x17823au,0x178256u,0x178266u,0x178275u,0x178284u,0x1782a0u,0x1782b0u,0x1782bfu,0x1782ceu,0x1782eau,0x1782fau,0x178309u,0x178318u,0x178334u,0x178344u,0x178353u,
  0x178362u,0x17837eu,0x17838eu,0x17839du,0x1783acu,0x1783c8u,0x1783d8u,0x1783e7u,0x1783f6u,0x178482u,0x17847eu,0x17847au,0x178476u,0x178472u,0x17846eu,0x17846au,
  0x178466u,0x178462u,0x17845bu,0x17841bu,0x178435u,0x1784fcu,0x17857du,0x17872fu,0x17872bu,0x178727u,0x178723u,0x17871fu,0x17871bu,0x178717u,0x178713u,0x17870cu,
  0x17861cu,0x1789f3u,0x178968u,0x178964u,0x178960u,0x17895cu,0x178958u,0x178954u,0x178950u,0x17894cu,0x178948u,0x178944u,0x178940u,0x17893cu,0x178938u,0x178931u,
  0x178bedu,0x178bf1u,0x178bf5u,0x178bf9u,0x178bfdu,0x178be9u,0x178be2u,0x178a89u,0x178a9fu,0x178ab6u,0x178ad1u,0x178aebu,0x178b5au,0x178b70u,0x178b87u,0x178ba2u,
  0x178bbcu,0x178c89u,0x178ca3u,0x178d11u,0x178d27u,0x178d3eu,0x178d59u,0x178d73u,0x178db0u,0x178dcau,0x178c05u,0x178bfdu,0x178c01u,0x178e02u,0x178e51u,0x178e6bu,
  0x178ea5u,0x178ebbu,0x178ed2u,0x178eedu,0x178f07u,0x178f6cu,0x178fbbu,0x178fd5u,0x179010u,0x179026u,0x17903du,0x179058u,0x179072u,0x1790d4u,0x1790eau,0x179101u,
  0x17911cu,0x179136u,0x179197u,0x1791adu,0x1791c4u,0x1791dfu,0x1791f9u,0x17925au,0x179270u,0x179287u,0x1792bdu,0x1792d3u,0x1792f7u,0x17930du,0x17932cu,0x17934du,
  0x17939fu,0x1793b6u,0x1793d1u,0x1793ebu,0x179447u,0x17945fu,0x179476u,0x179491u,0x1794abu,0x1794c5u,0x1794dfu,0x17953bu,0x179553u,0x17956au,0x179585u,0x17959fu,
  0x1795b9u,0x1795d3u,0x179758u,0x179754u,0x179750u,0x17974cu,0x179748u,0x179744u,0x179740u,0x17973cu,0x179738u,0x179734u,0x179730u,0x17972cu,0x179728u,0x179721u,
  0x17962fu,0x179647u,0x17965eu,0x179679u,0x179693u,0x1796adu,0x1796c7u,0x1796e1u,0x1796fbu,0x1797f1u,0x17999fu,0x179957u,0x179993u,0x179895u,0x1798b9u,0x1798e8u,
  0x179909u,0x179928u,0x179947u,0x17996du,0x179983u,0x1799bfu,0x1799d9u,0x179b40u,0x179a0bu,0x179a25u,0x179a3fu,0x179a59u,0x179abbu,0x179ad1u,0x179af0u,0x179afeu,
  0x179b1du,0x179b2bu,0x179b5bu,0x179b76u,0x179b90u,0x179bc2u,0x179bdcu,0x179bf6u,0x179cf6u,0x179c10u,0x179c71u,0x179c87u,0x179ca6u,0x179cb4u,0x179cd3u,0x179ce1u,
  0x179d11u,0x179d2cu,0x179d46u,0x179d78u,0x179d92u,0x179dacu,0x179dc6u,0x179e22u,0x179e3eu,0x179e69u,0x179e83u,0x179eb5u,0x179ecfu,0x179f2bu,0x179f47u,0x179f72u,
  0x179f8cu,0x179fbeu,0x179fd8u,0x17a0cbu,0x17a099u,0x17a0bfu,0x17a010u,0x17a054u,0x17a06au,0x17a089u,0x17a0afu,0x17a0e6u,0x17a101u,0x17a11bu,0x17a14du,0x17a167u,
  0x17a185u,0x17a1a3u,0x17a1bdu,0x17a1ffu,0x17a2e1u,0x17a2afu,0x17a2d5u,0x17a1ffu,0x17a26au,0x17a280u,0x17a29fu,0x17a2c5u,0x17a2fcu,0x17a317u,0x17a331u,0x17a363u,
  0x17a37du,0x17a3e6u,0x17a4a7u,0x17a53cu,0x17a5d1u,0x17a49bu,0x17a530u,0x17a5c5u,0x17a407u,0x17a421u,0x17a475u,0x17a48bu,0x17a4c2u,0x17a50au,0x17a520u,0x17a557u,
  0x17a59fu,0x17a5b5u,0x17a5ecu,0x17a7d1u,0x17a6f4u,0x17a7c5u,0x17a607u,0x17a621u,0x17a6afu,0x17a6c5u,0x17a6e4u,0x17a70au,0x17a72fu,0x17a74au,0x17a769u,0x17a783u,
  0x17a7b5u,0x17a7ecu,0x17a9e9u,0x17a807u,0x17a821u,0x17a853u,0x17a86du,0x17a887u,0x17a8a1u,0x17a8fdu,0x17a913u,0x17a937u,0x17a94du,0x17a96cu,0x17a97au,0x17a999u,
  0x17a9c6u,0x17a9d4u,0x17abe9u,0x17abe5u,0x17abe1u,0x17abddu,0x17abd9u,0x17abd5u,0x17abd1u,0x17abcdu,0x17abc9u,0x17abc5u,0x17abc1u,0x17abbdu,0x17abb9u,0x17abb5u,
  0x17abb1u,0x17abaau,0x17aa0au,0x17aa25u,0x17aa3fu,0x17aa71u,0x17aa8bu,0x17aad3u,0x17aaeeu,0x17ab08u,0x17ab4fu,0x17ab6au,0x17ab84u,0x17ac86u,0x17acb5u,0x17accfu,
  0x17ace4u,0x17ad21u,0x17ad3bu,0x17adafu,0x17adc9u,0x17ade0u,0x17adfau,0x17affcu,0x17aff8u,0x17aff4u,0x17aff0u,0x17afecu,0x17afe8u,0x17afe1u,0x17ae11u,0x17ae2bu,
  0x17b0a8u,0x17b0c2u,0x17b0e7u,0x17b0f3u,0x17b0ffu,0x17b120u,0x17b171u,0x17b186u,0x17b1f0u,0x17b01cu,0x17b018u,0x17b00cu,0x17b004u,0x17b008u,0x17b010u,0x17b014u,
  0x17b000u,0x17b2b4u,0x17b233u,0x17b27eu,0x17b29fu,0x17b2d1u,0x17b304u,0x17b320u,0x17b335u,0x17b35au,0x17b375u,0x17b38du,0x17b3c3u,0x17b3d0u,0x17b493u,0x17b5d7u,
  0x17b465u,0x17b5a9u,0x17b456u,0x17b484u,0x17b49du,0x17b4b7u,0x17b502u,0x17b51cu,0x17b532u,0x17b547u,0x17b59au,0x17b5c8u,0x17b6b9u,0x17b626u,0x17b640u,0x17b667u,
  0x17b68du,0x17b6cfu,0x17b744u,0x17b764u,0x17b7a0u,0x17b7e5u,0x17b9a5u,0x17b9a1u,0x17b99du,0x17b999u,0x17b995u,0x17b991u,0x17b989u,0x17b98du,0x17b985u,0x17b97eu,
  0x17b841u,0x17b85bu,0x17b8c3u,0x17b8ddu,0x17b90du,0x17b922u,0x17bbbdu,0x17bbd2u,0x17bbf1u,0x17bb27u,0x17bb16u,0x17bb31u,0x17bac5u,0x17bb48u,0x17ba9cu,0x17ba91u,
  0x17ba8au,0x17ba7fu,0x17ba79u,0x17ba70u,0x17ba6bu,0x17baecu,0x17ba65u,0x17bae6u,0x17ba48u,0x17bdfeu,0x17bdfau,0x17bdf3u,0x17bc69u,0x17bc83u,0x17bca3u,0x17bd2au,
  0x17bd42u,0x17bf3au,0x17bf46u,0x17bf52u,0x17bf6cu,0x17bf79u,0x17bf93u,0x17bfa0u,0x17bfbau,0x17bfc7u,0x17bfd3u,0x17bfdfu,0x17bfebu,0x17bff7u,0x17be1au,0x17be0eu,
  0x17be12u,0x17be06u,0x17be0au,0x17be16u,0x17bdfeu,0x17be02u,0x17c008u,0x17c0ceu,0x17c0dau,0x17c0f4u,0x17c101u,0x17c11bu,0x17c128u,0x17c142u,0x17c154u,0x17c160u,
  0x17c17au,0x17c187u,0x17c1a1u,0x17c1aeu,0x17c1c8u,0x17c1e9u,0x17c1f5u,0x17c200u,0x17c20cu,0x17c217u,0x17c223u,0x17c22eu,0x17c23au,0x17c245u,0x17c285u,0x17c2a8u,
  0x17c2c6u,0x17c2e4u,0x17c2f6u,0x17c30bu,0x17c317u,0x17c32cu,0x17c338u,0x17c344u,0x17c364u,0x17c370u,0x17c38au,0x17c397u,0x17c3b1u,0x17c3beu,0x17c3d8u,0x17c3e5u,
  0x17c3fau,0x17c406u,0x17c41bu,0x17c427u,0x17c433u,0x17c444u,0x17c450u,0x17c45bu,0x17c467u,0x17c472u,0x17c47eu,0x17c489u,0x17c495u,0x17c4a0u,0x17c4e0u,0x17c503u,
  0x17c521u,0x17c53fu,0x17c55du,0x17c57bu,0x17c58du,0x17c5a2u,0x17c5aeu,0x17c5c3u,0x17c5cfu,0x17c5dbu,0x17c71eu,0x17c692u,0x17c63du,0x17c633u,0x17c65au,0x17c683u,
  0x17c70fu,0x17c619u,0x17c615u,0x17c611u,0x17c60du,0x17c609u,0x17c605u,0x17c9f9u,0x17c899u,0x17c81fu,0x17c810u,0x17c88au,0x17c8d3u,0x17c8e1u,0x17c909u,0x17c93fu,
  0x17c975u,0x17c9abu,0x17c9c9u,0x17c9eau,0x17cb96u,0x17cb40u,0x17cad2u,0x17ca60u,0x17ca51u,0x17caa7u,0x17cac2u,0x17cb19u,0x17cb31u,0x17cb87u,0x17cbffu,0x17cd72u,
  0x17cd57u,0x17cd84u,0x17cbffu,0x17cc0fu,0x17cd2au,0x17cd8au,0x17cdcbu,0x17cde5u,0x17cef4u,0x17ced9u,0x17cf06u,0x17ce90u,0x17ce75u,0x17cea2u,0x17ce44u,0x17cea8u,
  0x17cf0cu,0x17cfe7u,0x17cff9u,0x17ce2cu,0x17ce11u,0x17ce3eu,0x17d1f0u,0x17d1ecu,0x17d1e8u,0x17d1e4u,0x17d1e0u,0x17d1dcu,0x17d1bbu,0x17d132u,0x17d14fu,0x17d10fu,
  0x17d0e2u,0x17d0ceu,0x17d0fbu,0x17d182u,0x17d0b5u,0x17d166u,0x17d00fu,0x17d020u,0x17d038u,0x17d045u,0x17d09eu,0x17d3f4u,0x17d3dbu,0x17d34bu,0x17d31eu,0x17d2d6u,
  0x17d2f1u,0x17d2a6u,0x17d290u,0x17d2c1u,0x17d30bu,0x17d338u,0x17d365u,0x17d3c2u,0x17d48au,0x17d4abu,0x17d4bcu,0x17d5f7u,0x17d435u,0x17d421u,0x17d408u,0x17d737u,
  0x17d733u,0x17d72fu,0x17d72bu,0x17d727u,0x17d723u,0x17d71cu,0x17d626u,0x17d656u,0x17d697u,0x17d6c6u,0x17d76bu,0x17d776u,0x17d7f8u,0x17d846u,0x17d857u,0x17d868u,
  0x17d879u,0x17d8d6u,0x17d911u,0x17d922u,0x17d815u,0x17d809u,0x17da8bu,0x17da96u,0x17dacau,0x17db03u,0x17db14u,0x17db73u,0x17dc57u,0x17dc96u,0x17dca7u,0x17dcfdu,
  0x17dd32u,0x17dd43u,0x17de0bu,0x17de2au,0x17de49u,0x17de68u,0x17de9du,0x17ded4u,0x17df09u,0x17df1au,0x17e1f9u,0x17e00au,0x17e02bu,0x17e045u,0x17e05cu,0x17e08au,
  0x17e0abu,0x17e0c5u,0x17e0dcu,0x17e184u,0x17e3feu,0x17e3fau,0x17e3f3u,0x17e2b6u,0x17e2e0u,0x17e2ffu,0x17e329u,0x17e348u,0x17e372u,0x17e391u,0x17e3bbu,0x17e230u,
  0x17e22cu,0x17e228u,0x17e224u,0x17e21cu,0x17e218u,0x17e214u,0x17e220u,0x17e20cu,0x17e208u,0x17e210u,0x17e204u,0x17e200u,0x17e5e0u,0x17e5dcu,0x17e5d8u,0x17e5d4u,
  0x17e5c8u,0x17e5c0u,0x17e5c4u,0x17e5ccu,0x17e5d0u,0x17e5bcu,0x17e5b8u,0x17e47bu,0x17e486u,0x17e4c6u,0x17e4d7u,0x17e4e8u,0x17e4f9u,0x17e50au,0x17e51bu,0x17e52cu,
  0x17e540u,0x17e551u,0x17e565u,0x17e576u,0x17e58au,0x17e40eu,0x17e40au,0x17e406u,0x17e402u,0x17e3feu,0x17e60du,0x17e64cu,0x17e693u,0x17e6a9u,0x17e81du,0x17e854u,
  0x17e886u,0x17e897u,0x17ea02u,0x17ea29u,0x17ea58u,0x17ea99u,0x17eab1u,0x17eadau,0x17eb3au,0x17eb5bu,0x17eb6cu,0x17ec1au,0x17ec3bu,0x17ec4cu,0x17ed17u,0x17ed4au,
  0x17ed58u,0x17ed87u,0x17edbeu,0x17edcfu,0x17ee55u,0x17eeaau,0x17ef15u,0x17ef4cu,0x17ef77u,0x17efa7u,0x17f17eu,0x17f1bau,0x17f006u,0x17f020u,0x17f0b7u,0x17f144u,
  0x17f1cdu,0x17f1e4u,0x17f337u,0x17f373u,0x17f3eeu,0x17f218u,0x17f234u,0x17f24bu,0x17f266u,0x17f290u,0x17f2a6u,0x17f2b8u,0x17f2ceu,0x17f2feu,0x17f382u,0x17f393u,
  0x17f3a7u,0x17f3bau,0x17f3c6u,0x17f3dau,0x17f3f4u,0x17f4ceu,0x17f406u,0x17f417u,0x17f472u,0x17f4e1u,0x17f4f8u,0x17f52du,0x17f53fu,0x17f557u,0x17f56eu,0x17f582u,
  0x17f594u,0x17f638u,0x17f64fu,0x17f663u,0x17f6e8u,0x17f6ffu,0x17f713u,0x17f7c0u,0x17f7d9u,0x17f7ebu,0x17f625u,0x17f6d5u,0x17f772u,0x17f85du,0x17f8a6u,0x17f8f7u,
  0x17f91bu,0x17f928u,0x17f943u,0x17f950u,0x17f97au,0x17f994u,0x17f9cbu,0x17f9e4u,0x17f9f5u,0x17fa35u,0x17fa6au,0x17fa19u,0x17fa25u,0x17fa3bu,0x17fa4eu,0x17fa5au,
  0x17fa70u,0x17fa83u,0x17faa7u,0x17fac1u,0x17faccu,0x17fae0u,0x17faebu,0x17faffu,0x17fb19u,0x17fb33u,0x17fb4du,0x17fb67u,0x17fb81u,0x17fb9bu,0x17fbb5u,0x17fbcfu,
  0x17fbf0u,0x17fd87u,0x17fdafu,0x17fd76u,0x17fc0au,0x17fc24u,0x17fc3eu,0x17fc58u,0x17fc79u,0x17fc93u,0x17fcadu,0x17fcc7u,0x17fce1u,0x17fdeau,0x17ff24u,0x17ff20u,
  0x17ff1cu,0x17ff18u,0x17ff14u,0x17ff10u,0x17ff0cu,0x17fe8bu,0x17ff3au,0x17ff69u,0x17ffaau,0x17ffc5u,0x17fff5u,0x18003au,0x180052u,0x180081u,0x1800bau,0x1800e9u,
  0x18015au,0x180189u,0x1801f2u,0x1803c8u,0x1803c4u,0x1803c0u,0x1803bcu,0x1803b8u,0x1803b4u,0x1803b0u,0x1802d9u,0x1802d5u,0x1802d1u,0x1802cdu,0x1802c9u,0x1802c5u,
  0x18020au,0x180225u,0x18023eu,0x180256u,0x18026eu,0x180286u,0x18029eu,0x1802fau,0x1803eau,0x1805fdu,0x18051fu,0x180423u,0x18045fu,0x180496u,0x1804cdu,0x180504u,
  0x18054eu,0x18058bu,0x1805cau,0x1807f9u,0x180719u,0x18064au,0x180687u,0x1806cau,0x1806e5u,0x180766u,0x1807a3u,0x1807cdu,0x1807e8u,0x18061bu,0x180737u,0x1805fdu,
  0x180981u,0x1808a5u,0x18085au,0x180872u,0x1808f2u,0x18092fu,0x180959u,0x180971u,0x1809eau,0x1809fdu,0x18080bu,0x1808c3u,0x180993u,0x180a8eu,0x180b4bu,0x180bb3u,
  0x1809fdu,0x180a10u,0x180a23u,0x180a36u,0x180a67u,0x180abdu,0x180afau,0x180b24u,0x180b31u,0x180b8cu,0x180b99u,0x180f0eu,0x180f0au,0x180f06u,0x180f02u,0x180efeu,
  0x180efau,0x180ef6u,0x180ed6u,0x180edau,0x180edeu,0x180ee2u,0x180ee6u,0x180eeau,0x180eeeu,0x180ef2u,0x180ed2u,0x180eceu,0x180ecau,0x180ec6u,0x180ec2u,0x180ebeu,
  0x180ebau,0x180eb6u,0x180eb2u,0x180eaeu,0x180eaau,0x180ea6u,0x1811feu,0x1811fau,0x1811f6u,0x1811f2u,0x1811d2u,0x1811d6u,0x1811dau,0x1811deu,0x1811e2u,0x1811e6u,
  0x1811eau,0x1811eeu,0x1811ceu,0x1811cau,0x1811c6u,0x1811c2u,0x1811beu,0x1811bau,0x1811b6u,0x1811b2u,0x1811aeu,0x1811aau,0x1811a6u,0x1811a2u,0x1810cbu,0x1810f3u,
  0x18111bu,0x181143u,0x1813f1u,0x1813d3u,0x1812ddu,0x181317u,0x18133au,0x181348u,0x181377u,0x1813a0u,0x1812a7u,0x18128fu,0x181259u,0x18124du,0x18120au,0x181206u,
  0x181202u,0x1811feu,0x1814a9u,0x181497u,0x181420u,0x18145du,0x181487u,0x1814eau,0x18150au,0x1815a4u,0x1815cau,0x181631u,0x18165au,0x1816f4u,0x18171au,0x181781u,
  0x1817bcu,0x1817ffu,0x1817ffu,0x18182eu,0x18187fu,0x1818aeu,0x1818ffu,0x18192eu,0x18197bu,0x1819a8u,0x181a95u,0x181b79u,0x181a3bu,0x181a6eu,0x181ac4u,0x181b01u,
  0x181b4cu,0x181b5eu,0x181bdbu,0x181bedu,0x181da4u,0x181c6fu,0x181ca8u,0x181ce4u,0x181d1bu,0x181d52u,0x181d89u,0x181dd3u,0x181c08u,0x181ebdu,0x181f9bu,0x181e10u,
  0x181e67u,0x181e96u,0x181eecu,0x181f29u,0x181f70u,0x181f80u,0x181ff9u,0x1820f9u,0x182024u,0x182009u,0x18209bu,0x1820d2u,0x182128u,0x182165u,0x1821b6u,0x1821c4u,
  0x1821d2u,0x1821deu,0x1821eau,0x1821f8u,0x18222au,0x182238u,0x182246u,0x182252u,0x18225eu,0x18226au,0x182278u,0x1822a5u,0x1822bcu,0x1822c8u,0x1822f5u,0x18232au,
  0x18233eu,0x18234cu,0x18235au,0x182368u,0x182376u,0x18239fu,0x18243au,0x18247au,0x1824acu,0x1824c3u,0x1824d8u,0x1824edu,0x18251au,0x18255eu,0x18257cu,0x18259fu,
  0x1825b6u,0x1825c5u,0x1825eau,0x182620u,0x182636u,0x182654u,0x18266bu,0x1826bau,0x1826c8u,0x1826eau,0x18277fu,0x18278cu,0x1827a1u,0x1827b7u,0x1827e7u,0x182801u,
  0x18280eu,0x182823u,0x182839u,0x18287au,0x1828b0u,0x182906u,0x18293cu,0x18295bu,0x18297du,0x1829d1u,0x182a1au,0x182a62u,0x182a80u,0x182a97u,0x182abau,0x182af7u,
  0x182b2au,0x182b38u,0x182b5au,0x182b9au,0x182bb0u,0x182bc6u,0x182c03u,0x182c56u,0x182c8du,0x182cafu,0x182cccu,0x182cedu,0x182d51u,0x182d74u,0x182d8bu,0x182d9au,
  0x182dbcu,0x182dfau,0x182e08u,0x182e16u,0x182e40u,0x182e4eu,0x182e6cu,0x182e78u,0x182e86u,0x182e99u,0x182ea5u,0x182ebau,0x182ee2u,0x182ef7u,0x182f04u,0x182f23u,
  0x182f39u,0x182f46u,0x182f60u,0x182f84u,0x182f91u,0x182f9fu,0x182fadu,0x182fcdu,0x182fdau,0x182fe8u,0x182ff6u,0x1831c7u,0x1831b6u,0x1831d1u,0x183165u,0x1831e8u,
  0x18313cu,0x183131u,0x18312au,0x18311fu,0x183119u,0x183110u,0x18310bu,0x18318cu,0x183105u,0x183186u,0x1830e8u,0x18300bu,0x183019u,0x183027u,0x183033u,0x183041u,
  0x18304du,0x18305au,0x183066u,0x183074u,0x183080u,0x18308eu,0x18309au,0x1830a7u,0x1830b6u,0x1830c3u,0x18321au,0x183228u,0x183246u,0x183252u,0x183266u,0x18327bu,
  0x18328eu,0x1832a4u,0x1832b2u,0x1832c0u,0x1832d8u,0x1832e5u,0x1832fau,0x183308u,0x183332u,0x183348u,0x18335eu,0x18336bu,0x18337au,0x183388u,0x183396u,0x1833a4u,
  0x1833b0u,0x1833bcu,0x1833c7u,0x1833d5u,0x1833eau,0x1833fdu,0x1833fdu,0x183413u,0x183426u,0x183433u,0x183442u,0x183450u,0x18345eu,0x18346cu,0x183478u,0x18348du,
  0x1834a0u,0x1834b6u,0x1834c4u,0x1834d1u,0x1834dfu,0x1834f4u,0x183502u,0x18350fu,0x183527u,0x183534u,0x183545u,0x18355fu,0x18356bu,0x183579u,0x18358au,0x183650u,
  0x183687u,0x1836c2u,0x183733u,0x18375au,0x183766u,0x18378eu,0x1837a3u,0x1837bdu,0x1837f4u,0x18383au,0x183846u,0x18386bu,0x18388au,0x1838c0u,0x1838ccu,0x183b97u,
  0x183ba3u,0x183bafu,0x183bc7u,0x183bdcu,0x183c21u,0x183c37u,0x183c77u,0x183c9au,0x183cabu,0x183cc6u,0x183ce9u,0x183cfau,0x183d57u,0x183d6cu,0x183d79u,0x183dd7u,
  0x183df0u,0x183e17u,0x183e33u,0x183e5au,0x183e74u,0x183ebau,0x183ed0u,0x183eddu,0x183f20u,0x183f2eu,0x183f46u,0x183f71u,0x183f87u,0x183f93u,0x183faeu,0x183fc4u,
  0x18401au,0x18403au,0x184050u,0x18409du,0x1840b7u,0x1840c5u,0x1840ddu,0x1840f7u,0x18410du,0x184119u,0x184131u,0x184146u,0x184160u,0x18416eu,0x184186u,0x18419bu,
  0x1841a7u,0x1841bfu,0x1841d9u,0x1841e7u,0x1841ffu,0x1841ffu,0x184219u,0x18422fu,0x184244u,0x184259u,0x18426au,0x18427bu,0x18428cu,0x1842cbu,0x1842d9u,0x1842f1u,
  0x18430au,0x184316u,0x184331u,0x184356u,0x1843a4u,0x1843b2u,0x1843cau,0x1843e3u,0x1843efu,0x184406u,0x184452u,0x184460u,0x184478u,0x1844a3u,0x1844b9u,0x1844c5u,
  0x1844e1u,0x1844fcu,0x184516u,0x184535u,0x184583u,0x184591u,0x1845a9u,0x1845d4u,0x1845eau,0x1845f6u,0x184609u,0x18463fu,0x18466fu,0x184685u,0x184691u,0x1846a4u,
  0x1846dau,0x1846fdu,0x184717u,0x184725u,0x18473du,0x184757u,0x18476du,0x184782u,0x184797u,0x1847a8u,0x1847b4u,0x1847c7u,0x1847d8u,0x184817u,0x184825u,0x18483du,
  0x184868u,0x18487eu,0x18488au,0x1848a5u,0x1848d2u,0x1848f2u,0x184912u,0x18492cu,0x18493au,0x184952u,0x18496cu,0x184982u,0x18498eu,0x1849e3u,0x1849f1u,0x184a09u,
  0x184a34u,0x184a4au,0x184a56u,0x184a69u,0x184abfu,0x184ad5u,0x184b20u,0x184b3au,0x184b48u,0x184b60u,0x184b7au,0x184b90u,0x184b9cu,0x184bb4u,0x184bceu,0x184bdcu,
  0x184bf4u,0x184c0eu,0x184c24u,0x184c30u,0x184c76u,0x184c84u,0x184c9cu,0x184cb5u,0x184cc1u,0x184cdcu,0x184d04u,0x184d58u,0x184d66u,0x184d7eu,0x184d97u,0x184da3u,
  0x184dbeu,0x184de6u,0x184e3au,0x184e48u,0x184e60u,0x184e79u,0x184e85u,0x184ea0u,0x184ec8u,0x184f1cu,0x184f2au,0x184f42u,0x184f5bu,0x184f67u,0x184f82u,0x184faau,
  0x184ffeu,0x184ffeu,0x18500cu,0x185024u,0x18503du,0x185049u,0x185064u,0x185087u,0x1850d5u,0x1850e3u,0x1850fbu,0x185114u,0x185120u,0x18513bu,0x185160u,0x1851aeu,
  0x1851bcu,0x1851d4u,0x1851edu,0x1851f9u,0x18532bu,0x185327u,0x185323u,0x18531fu,0x18531bu,0x185317u,0x185313u,0x18530fu,0x18530bu,0x185307u,0x185303u,0x1852ffu,
  0x1852fbu,0x1852f7u,0x1852f3u,0x1852efu,0x1852ebu,0x1852e7u,0x1852e3u,0x1852dfu,0x1852dbu,0x1852d7u,0x1852d0u,0x185214u,0x185237u,0x185257u,0x185271u,0x18527fu,
  0x185297u,0x1852a3u,0x185394u,0x1853d7u,0x1853e5u,0x185401u,0x18544du,0x18545bu,0x185485u,0x18549bu,0x1854abu,0x1854fcu,0x18550au,0x185534u,0x18554au,0x18555au,
  0x1855abu,0x1855b9u,0x1855e3u,0x1855f9u,0x185609u,0x18565au,0x185668u,0x185680u,0x18569au,0x1856b0u,0x1856c0u,0x1856e3u,0x1856fdu,0x18570bu,0x18572du,0x185747u,
  0x185755u,0x185777u,0x185791u,0x18579fu,0x1857c1u,0x1857dbu,0x1857e9u,0x18580bu,0x185825u,0x185833u,0x185883u,0x185891u,0x1858a9u,0x1858c2u,0x1858d7u,0x18590eu,
  0x185923u,0x185984u,0x185992u,0x1859aau,0x1859c3u,0x1859dau,0x185bacu,0x185a95u,0x185a91u,0x185a8du,0x185a89u,0x185a85u,0x185a81u,0x185a7du,0x185a79u,0x185a75u,
  0x185a71u,0x185a6du,0x185a69u,0x185a65u,0x185a61u,0x185a5au,0x185a01u,0x185a18u,0x185adau,0x185ae7u,0x185af8u,0x185b0eu,0x185b1au,0x185b4au,0x185b57u,0x185b65u,
  0x185b87u,0x185b9eu,0x185bb2u,0x185bbdu,0x185bc9u,0x185bd9u,0x185be5u,0x185bf0u,0x185bfcu,0x185c07u,0x185c18u,0x185c3du,0x185c4fu,0x185c61u,0x185c71u,0x185c9du,
  0x185ca8u,0x185cbbu,0x185ccbu,0x185ceau,0x185d04u,0x185d13u,0x185d2du,0x185d8au,0x185da4u,0x185db6u,0x185dd0u,0x185e5au,0x185e6fu,0x185e86u,0x185ea7u,0x185ecbu,
  0x185ee1u,0x185efbu,0x185f08u,0x185f27u,0x185f57u,0x185f6eu,0x185f83u,0x185f90u,0x185f9du,0x18606au,0x1860b3u,0x18604cu,0x186058u,0x1860f6u,0x186187u,0x1861d6u,
  0x1861e1u,0x1861f2u,0x1861ffu,0x18638au,0x18637eu,0x186386u,0x18637au,0x186382u,0x186376u,0x186372u,0x18636eu,0x186367u,0x18630du,0x18632du,0x1862cdu,0x1862edu,
  0x18629cu,0x18627au,0x186259u,0x186239u,0x186219u,0x1861ffu,0x18620au,0x18621fu,0x18622au,0x18623fu,0x18624au,0x18625fu,0x18626au,0x186280u,0x18628cu,0x1862a2u,
  0x1862aeu,0x1862c3u,0x1862e3u,0x186303u,0x186323u,0x1863bau,0x1863d1u,0x1863ffu,0x1863ffu,0x18640eu,0x186440u,0x186464u,0x186484u,0x186499u,0x1864c8u,0x1864f3u,
  0x186510u,0x186527u,0x18658au,0x186599u,0x1865eau,0x186602u,0x18661eu,0x18664eu,0x18668bu,0x1866a1u,0x1866d7u,0x1866fau,0x186709u,0x186726u,0x18676fu,0x186798u,
  0x1867a9u,0x1867d6u,0x18684au,0x186869u,0x18689au,0x1868cau,0x1868e1u,0x18690fu,0x18691eu,0x186950u,0x18696fu,0x18697eu,0x1869a3u,0x1869b8u,0x1869e7u,0x186a17u,
  0x186a3du,0x186a4fu,0x186a6eu,0x186a79u,0x186a95u,0x186acau,0x186ad9u,0x186af0u,0x186affu,0x186b0fu,0x186b3fu,0x186b86u,0x186b9eu,0x186bbfu,0x186bdbu,0x186bf3u,
  0x186c3cu,0x186c65u,0x186cb2u,0x186cc8u,0x186ce6u,0x186cf3u,0x186d2bu,0x186d51u,0x186d7au,0x186d89u,0x186da6u,0x186dc3u,0x186e12u,0x186e38u,0x186e49u,0x186e92u,
  0x186ebbu,0x186eccu,0x186f03u,0x186f61u,0x186f97u,0x186fc0u,0x186fe9u,0x187151u,0x187172u,0x18701cu,0x187042u,0x1870bdu,0x1870d5u,0x1870eau,0x1871b9u,0x1871d1u,
  0x1871e6u,0x18731au,0x18733bu,0x187283u,0x18729bu,0x1872b0u,0x187383u,0x18739bu,0x1873b2u,0x1873fau,0x18758au,0x18756bu,0x18755fu,0x187567u,0x18755bu,0x187563u,
  0x187547u,0x187557u,0x187573u,0x187543u,0x187553u,0x18756fu,0x18753fu,0x18754fu,0x18753bu,0x18754bu,0x187537u,0x18777fu,0x18773du,0x1876dau,0x1876f2u,0x187708u,
  0x187720u,0x18774au,0x187762u,0x18778cu,0x1877a4u,0x1877c2u,0x1876b7u,0x187694u,0x18768cu,0x187688u,0x18767cu,0x187684u,0x187690u,0x187678u,0x187680u,0x187674u,
  0x18766du,0x18780du,0x187828u,0x18783bu,0x187856u,0x187869u,0x187884u,0x187897u,0x1878b2u,0x1878c5u,0x1878e0u,0x1878f3u,0x18790eu,0x187921u,0x18793cu,0x18794fu,
  0x18796au,0x18797du,0x187998u,0x1879abu,0x1879c6u,0x1879d9u,0x1879f4u,0x187a07u,0x187a22u,0x187a35u,0x187a50u,0x187a63u,0x187a7eu,0x187a91u,0x187aacu,0x187abfu,
  0x187adau,0x187aedu,0x187b08u,0x187b1bu,0x187b36u,0x187b49u,0x187b64u,0x187b77u,0x187b92u,0x187ba5u,0x187bc0u,0x187bd3u,0x187beeu,0x187c01u,0x187c1cu,0x187c2fu,
  0x187c4au,0x187c5cu,0x187c6eu,0x187c80u,0x187c92u,0x187ca4u,0x187cb6u,0x187cc8u,0x187cdau,0x187cecu,0x187cfeu,0x187d09u,0x187d79u,0x187d8eu,0x187da5u,0x187dc0u,
  0x187dd9u,0x187df2u,0x187ffdu,0x187ff9u,0x187ff5u,0x187e60u,0x187e77u,0x187e8bu,0x187ea3u,0x187eb0u,0x187ebcu,0x187ed4u,0x187ee7u,0x187efbu,0x187f13u,0x187f20u,
  0x187f2cu,0x187f44u,0x187f55u,0x187f69u,0x187f81u,0x187f8eu,0x187f9au,0x187fb2u,0x187fc3u,0x187e51u,0x187e4du,0x187e49u,0x187e45u,0x187e41u,0x188194u,0x1881a9u,
  0x1881c0u,0x1881dbu,0x1881f4u,0x188107u,0x1880f6u,0x188111u,0x1880a5u,0x188128u,0x18807cu,0x188071u,0x18806au,0x18805fu,0x188059u,0x188050u,0x18804bu,0x1880ccu,
  0x188045u,0x1880c6u,0x188028u,0x188005u,0x188001u,0x187ffdu,0x18826cu,0x188268u,0x188264u,0x188260u,0x18825cu,0x18820du,0x18827bu,0x188292u,0x1882a6u,0x1882beu,
  0x1882cbu,0x1882d7u,0x1882efu,0x188302u,0x188316u,0x18832eu,0x18833bu,0x188347u,0x18835fu,0x188370u,0x188384u,0x18839cu,0x1883a9u,0x1883b5u,0x1883cdu,0x1883deu,
  0x188537u,0x188533u,0x18852fu,0x18852bu,0x188527u,0x18843au,0x18845fu,0x188474u,0x18848bu,0x1884a6u,0x1884bfu,0x1884d8u,0x188546u,0x18855du,0x188571u,0x188589u,
  0x188596u,0x1885a2u,0x1885bau,0x1885cdu,0x1885e1u,0x1885f9u,0x188420u,0x18841cu,0x188418u,0x188414u,0x188410u,0x1886ebu,0x1886e7u,0x1886e3u,0x1886dfu,0x1886dbu,
  0x188606u,0x188612u,0x18862au,0x18863bu,0x18864fu,0x188667u,0x188674u,0x188680u,0x188698u,0x1886a9u,0x188707u,0x188713u,0x188723u,0x18874cu,0x18877du,0x188797u,
  0x1887a7u,0x1887b2u,0x1887dau,0x1887e6u,0x1887f2u,0x1887feu,0x188849u,0x1887feu,0x18880au,0x188816u,0x188822u,0x18882eu,0x18883au,0x188922u,0x18893au,0x188949u,
  0x188961u,0x188bfcu,0x188bdbu,0x188b5fu,0x188b74u,0x188b93u,0x188a86u,0x188a9eu,0x188aadu,0x188ac5u,0x188b2fu,0x188b99u,0x188debu,0x188d83u,0x188cc9u,0x188cdeu,
  0x188cfdu,0x188c61u,0x188c9bu,0x188d03u,0x188d3fu,0x188d89u,0x188da6u,0x188c27u,0x188c3cu,0x188c5bu,0x188fe5u,0x188fb8u,0x188f8bu,0x188f5eu,0x188f31u,0x188f04u,
  0x188ed7u,0x188e98u,0x188e4au,0x188e9eu,0x188ebbu,0x188eddu,0x188ef8u,0x188f0au,0x188f25u,0x188f37u,0x188f52u,0x188f64u,0x188f7fu,0x188f91u,0x188facu,0x188fbeu,
  0x188fd9u,0x188febu,0x188e1au,0x1891ddu,0x18914du,0x189120u,0x1890f3u,0x1890c6u,0x189099u,0x18906cu,0x18903fu,0x189012u,0x189006u,0x189018u,0x189033u,0x189045u,
  0x189060u,0x189072u,0x18908du,0x18909fu,0x1890bau,0x1890ccu,0x1890e7u,0x1890f9u,0x189114u,0x189126u,0x189141u,0x189153u,0x18916eu,0x18919bu,0x1891e3u,0x1893e5u,
  0x18933du,0x1892a5u,0x18927bu,0x189251u,0x189227u,0x189200u,0x18922du,0x189245u,0x189257u,0x18926fu,0x189281u,0x189299u,0x1892abu,0x1892c3u,0x1892fbu,0x189343u,
  0x18935du,0x18939fu,0x1893ebu,0x1894ddu,0x18949cu,0x18947bu,0x18943bu,0x1894e3u,0x189533u,0x18955au,0x189568u,0x189585u,0x1895a1u,0x1895b8u,0x1895c3u,0x1895deu,
  0x189435u,0x18952du,0x1897fbu,0x1897adu,0x189609u,0x189620u,0x18962bu,0x189646u,0x189671u,0x189688u,0x189693u,0x1896aeu,0x1896d9u,0x1896f0u,0x1896fbu,0x189716u,
  0x189734u,0x18976bu,0x1897b3u,0x1899efu,0x1898fau,0x1898cbu,0x189801u,0x18983fu,0x189883u,0x18992au,0x189978u,0x1899abu,0x1899f5u,0x189a1eu,0x189a30u,0x189a3bu,
  0x189a46u,0x189a51u,0x189a5cu,0x189a67u,0x189a72u,0x189a7du,0x189a88u,0x189a93u,0x189a9eu,0x189aa9u,0x189ab4u,0x189abfu,0x189acau,0x189ad5u,0x189ae0u,0x189aebu,
  0x189af6u,0x189b01u,0x189b0cu,0x189b17u,0x189b22u,0x189b2du,0x189b38u,0x189b43u,0x189b4eu,0x189b59u,0x189b64u,0x189b6fu,0x189b7au,0x189b85u,0x189b90u,0x189b9bu,
  0x189ba6u,0x189bb1u,0x189bbcu,0x189bc7u,0x189bd2u,0x189bddu,0x189be8u,0x189bf3u,0x189bfeu,0x189a18u,0x189bfeu,0x189c09u,0x189c14u,0x189c1fu,0x189c2au,0x189c35u,
  0x189c40u,0x189c4bu,0x189c56u,0x189c61u,0x189c6cu,0x189c77u,0x189c82u,0x189c8du,0x189c98u,0x189ca3u,0x189caeu,0x189cb9u,0x189cc4u,0x189ccfu,0x189cdau,0x189ce5u,
  0x189cf0u,0x189cfbu,0x189d06u,0x189d11u,0x189d1cu,0x189d27u,0x189d32u,0x189d3du,0x189d48u,0x189d53u,0x189d5eu,0x189d69u,0x189d74u,0x189d7fu,0x189d8au,0x189d95u,
  0x189da0u,0x189dabu,0x189db6u,0x189dc1u,0x189dccu,0x189dd7u,0x189de2u,0x189dedu,0x189df8u,0x189e03u,0x189e0eu,0x189e19u,0x189e24u,0x189e2fu,0x189e3au,0x189e45u,
  0x189e50u,0x189e5bu,0x189e66u,0x189e71u,0x189e7cu,0x189e87u,0x189e92u,0x189e9du,0x189ea8u,0x189eb3u,0x189ebeu,0x189ec9u,0x189ed4u,0x189edfu,0x189eeau,0x189ef5u,
  0x189f00u,0x189f0bu,0x189f16u,0x189f21u,0x189f2cu,0x189f37u,0x189f42u,0x189f4du,0x189f58u,0x189f63u,0x189f6eu,0x189f79u,0x189f84u,0x189f8fu,0x189f9au,0x189fa5u,
  0x189fb0u,0x189fbbu,0x189fc6u,0x189fd1u,0x189fdcu,0x189fe7u,0x189ff2u,0x189ffdu,0x18a1f5u,0x18a1ccu,0x18a1c1u,0x18a1bau,0x18a1afu,0x18a1a9u,0x18a1a0u,0x18a19bu,
  0x18a195u,0x18a178u,0x189ffdu,0x18a008u,0x18a013u,0x18a046u,0x18a331u,0x18a351u,0x18a371u,0x18a391u,0x18a3b1u,0x18a3ceu,0x18a3eeu,0x18a21cu,0x18a216u,0x18a5a9u,
  0x18a51bu,0x18a517u,0x18a513u,0x18a50fu,0x18a50bu,0x18a45au,0x18a476u,0x18a48bu,0x18a4a6u,0x18a4c1u,0x18a4dcu,0x18a520u,0x18a537u,0x18a546u,0x18a552u,0x18a55fu,
  0x18a570u,0x18a57du,0x18a5d0u,0x18a5eau,0x18a77du,0x18a6d9u,0x18a6c9u,0x18a607u,0x18a617u,0x18a628u,0x18a65au,0x18a6aau,0x18a6ebu,0x18a70au,0x18a74au,0x18a75fu,
  0x18a76cu,0x18a78fu,0x18a7b1u,0x18a7e0u,0x18a7eeu,0x18a843u,0x18a870u,0x18a87eu,0x18a8d3u,0x18a8fau,0x18a926u,0x18a94au,0x18a9c8u,0x18a9f7u,0x18a81du,0x18a8adu,
  0x18ab45u,0x18abf0u,0x18aa0du,0x18aa1eu,0x18aa2au,0x18aa41u,0x18aa50u,0x18aa68u,0x18aa8au,0x18aaa4u,0x18aabau,0x18aac7u,0x18aae0u,0x18ab6cu,0x18ab7cu,0x18ab89u,
  0x18ab9au,0x18ad57u,0x18ac17u,0x18ac22u,0x18ac34u,0x18ac48u,0x18ac5cu,0x18ac8au,0x18aca4u,0x18acb1u,0x18acd5u,0x18acfau,0x18ad1au,0x18ad28u,0x18ad7du,0x18adaau,
  0x18adcau,0x18add8u,0x18ae78u,0x18aed8u,0x18af38u,0x18ae2du,0x18ae5au,0x18ae67u,0x18ae8au,0x18aebau,0x18aec7u,0x18aeeau,0x18af1au,0x18af27u,0x18af41u,0x18af56u,
  0x18af7du,0x18af9cu,0x18afb7u,0x18afdfu,0x18affcu,0x18ae07u,0x18b104u,0x18b1b2u,0x18b02au,0x18b066u,0x18b073u,0x18b081u,0x18b098u,0x18b0a5u,0x18b142u,0x18b178u,
  0x18b1dau,0x18b1e7u,0x18b2e0u,0x18b383u,0x18b21au,0x18b230u,0x18b23du,0x18b24bu,0x18b268u,0x18b276u,0x18b28au,0x18b312u,0x18b349u,0x18b3d7u,0x18b3e4u,0x18b587u,
  0x18b40au,0x18b417u,0x18b42cu,0x18b439u,0x18b496u,0x18b4d9u,0x18b52cu,0x18b56au,0x18b577u,0x18b599u,0x18b5cau,0x18b5d7u,0x18b5e8u,0x18b5f5u,0x18b76cu,0x18b613u,
  0x18b63au,0x18b669u,0x18b69au,0x18b6feu,0x18b730u,0x18b73eu,0x18b792u,0x18b7bau,0x18b7e6u,0x18b80au,0x18b836u,0x18b85au,0x18b886u,0x18b8a7u,0x18b8bdu,0x18b8d2u,
  0x18b8e3u,0x18b8f4u,0x18b909u,0x18b91au,0x18b926u,0x18b93du,0x18b94cu,0x18b964u,0x18b98au,0x18b9b6u,0x18b9dau,0x18ba96u,0x18ba06u,0x18ba30u,0x18ba3eu,0x18ba5au,
  0x18bac6u,0x18baeau,0x18baf7u,0x18bb41u,0x18bb67u,0x18bb7du,0x18bb92u,0x18bba3u,0x18bbb4u,0x18bbc9u,0x18bbdau,0x18bbfau,0x18bd16u,0x18bc68u,0x18bc39u,0x18bc07u,
  0x18bc1cu,0x18bc29u,0x18bc47u,0x18bc54u,0x18bc7cu,0x18bcb0u,0x18bcbeu,0x18bcdau,0x18bd3cu,0x18bd67u,0x18bd88u,0x18bd97u,0x18bdbau,0x18bdceu,0x18bddbu,0x18bde9u,
  0x18bdf6u,0x18bffcu,0x18bff8u,0x18be8eu,0x18be92u,0x18be9au,0x18be9eu,0x18be8au,0x18be96u,0x18be86u,0x18be0bu,0x18be1cu,0x18be29u,0x18be37u,0x18be44u,0x18be5cu,
  0x18bebau,0x18bed5u,0x18bee1u,0x18bf04u,0x18bf10u,0x18bf33u,0x18bf3fu,0x18bf5fu,0x18bf6bu,0x18bf8eu,0x18bf9au,0x18bfbau,0x18bfc6u,0x18c01au,0x18c027u,0x18c057u,
  0x18c065u,0x18c071u,0x18c086u,0x18c099u,0x18c0b0u,0x18c0bcu,0x18c0d1u,0x18c0e6u,0x18c0fbu,0x18c10eu,0x18c121u,0x18c138u,0x18c166u,0x18c192u,0x18c1a9u,0x18c010u,
  0x18c00cu,0x18c008u,0x18c004u,0x18c000u,0x18c2a1u,0x18c33cu,0x18c211u,0x18c21eu,0x18c250u,0x18c25eu,0x18c2c7u,0x18c300u,0x18c30eu,0x18c362u,0x18c387u,0x18c3a8u,
  0x18c3b7u,0x18c3dau,0x18c3f4u,0x18c5bbu,0x18c5b7u,0x18c5b3u,0x18c5afu,0x18c5abu,0x18c5a7u,0x18c5a3u,0x18c40bu,0x18c440u,0x18c45cu,0x18c468u,0x18c491u,0x18c49du,
  0x18c4c6u,0x18c4d2u,0x18c4f8u,0x18c504u,0x18c52du,0x18c539u,0x18c55fu,0x18c56bu,0x18c5c9u,0x18c5dfu,0x18c5f6u,0x18c7ffu,0x18c6abu,0x18c756u,0x18c63au,0x18c65au,
  0x18c668u,0x18c6d1u,0x18c6fau,0x18c71au,0x18c728u,0x18c77cu,0x18c7aau,0x18c7cau,0x18c7efu,0x18c8b2u,0x18c82bu,0x18c81bu,0x18c831u,0x18c850u,0x18c87au,0x18c894u,
  0x18c8a1u,0x18c8c4u,0x18c8e7u,0x18c90du,0x18c91du,0x18c937u,0x18c94cu,0x18c95fu,0x18c976u,0x18c9afu,0x18c9d8u,0x18c9edu,0x18c7ffu,0x18ca4cu,0x18ca07u,0x18ca26u,
  0x18ca39u,0x18ca60u,0x18ca97u,0x18caa5u,0x18cab1u,0x18cac6u,0x18cad9u,0x18caf0u,0x18cafcu,0x18cb21u,0x18cb53u,0x18cb8au,0x18cd7fu,0x18cc5eu,0x18cce7u,0x18ccf3u,
  0x18cd13u,0x18cd4au,0x18cd6fu,0x18cd91u,0x18cdb7u,0x18cdcdu,0x18cddeu,0x18cdeau,0x18cf1fu,0x18ce01u,0x18ce10u,0x18ce28u,0x18ce4au,0x18ce57u,0x18ce69u,0x18ce83u,
  0x18cf45u,0x18cf92u,0x18d0d4u,0x18d0fau,0x18d192u,0x18d1b9u,0x18d03fu,0x18d055u,0x18d1ecu,0x18d381u,0x18d37du,0x18d379u,0x18d375u,0x18d371u,0x18d36du,0x18d369u,
  0x18d365u,0x18d361u,0x18d35au,0x18d23eu,0x18d258u,0x18d267u,0x18d278u,0x18d28bu,0x18d2afu,0x18d2e7u,0x18d30bu,0x18d411u,0x18d43au,0x18d44fu,0x18d46bu,0x18d48du,
  0x18d49fu,0x18d4aeu,0x18d4bfu,0x18d4cdu,0x18d4edu,0x18d4fdu,0x18d523u,0x18d532u,0x18d53eu,0x18d54du,0x18d55eu,0x18d56au,0x18d575u,0x18d58cu,0x18d597u,0x18d5aeu,
  0x18d5c9u,0x18d5dfu,0x18d5efu,0x18d7e5u,0x18d7bcu,0x18d7b1u,0x18d7aau,0x18d79fu,0x18d799u,0x18d790u,0x18d78bu,0x18d785u,0x18d768u,0x18d671u,0x18d6a0u,0x18d6bbu,
  0x18d6d7u,0x18d6ecu,0x18d730u,0x18d830u,0x18d841u,0x18d936u,0x18d957u,0x18d982u,0x18d9a3u,0x18d9bdu,0x18d9fau,0x18d80cu,0x18d806u,0x18da10u,0x18da2au,0x18da39u,
  0x18da4au,0x18da58u,0x18da72u,0x18da88u,0x18dac4u,0x18dadau,0x18daebu,0x18dafbu,0x18db1au,0x18db27u,0x18db38u,0x18db45u,0x18db59u,0x18db6du,0x18db92u,0x18db9eu,
  0x18dbabu,0x18dbb9u,0x18dbe2u,0x18dc41u,0x18dc60u,0x18dc6eu,0x18dc82u,0x18dd11u,0x18dd3cu,0x18dd49u,0x18ddb0u,0x18ddc6u,0x18ddd3u,0x18dc1au,0x18dceeu,0x18df6fu,
  0x18de55u,0x18de45u,0x18de64u,0x18de73u,0x18de97u,0x18dea4u,0x18deb6u,0x18dfa4u,0x18dfc3u,0x18dfe2u,0x18e1adu,0x18e001u,0x18e026u,0x18e0b7u,0x18e0cdu,0x18e0ddu,
  0x18e0eeu,0x18e107u,0x18e127u,0x18e14au,0x18e15fu,0x18e186u,0x18e1eau,0x18e1fau,0x18e37fu,0x18e2b0u,0x18e2acu,0x18e2a4u,0x18e2a0u,0x18e2a8u,0x18e29cu,0x18e298u,
  0x18e294u,0x18e213u,0x18e303u,0x18e310u,0x18e321u,0x18e32eu,0x18e342u,0x18e34fu,0x18e3a6u,0x18e3d9u,0x18e3e6u,0x18e3f7u,0x18e5b9u,0x18e5b1u,0x18e5adu,0x18e5b5u,
  0x18e5a9u,0x18e5a2u,0x18e4d9u,0x18e480u,0x18e493u,0x18e4cfu,0x18e430u,0x18e404u,0x18e457u,0x18e4b7u,0x18e52au,0x18e53du,0x18e553u,0x18e7dbu,0x18e717u,0x18e6f7u,
  0x18e6d7u,0x18e6b5u,0x18e644u,0x18e657u,0x18e615u,0x18e662u,0x18e671u,0x18e696u,0x18e6a2u,0x18e73au,0x18e747u,0x18e759u,0x18e793u,0x18e7b0u,0x18e7e1u,0x18e7edu,
  0x18e93au,0x18e974u,0x18e8d6u,0x18e816u,0x18e837u,0x18e845u,0x18e853u,0x18e860u,0x18e86cu,0x18e88au,0x18e897u,0x18e8abu,0x18e8b7u,0x18e8fau,0x18e914u,0x18ebc4u,
  0x18eb88u,0x18ea9fu,0x18ead8u,0x18eb74u,0x18ebb0u,0x18ec1bu,0x18ec3eu,0x18eda6u,0x18edb2u,0x18ee42u,0x18ee53u,0x18ee64u,0x18ee75u,0x18ee81u,0x18ef06u,0x18ef17u,
  0x18ef28u,0x18ef34u,0x18efd2u,0x18efdeu,0x18efefu,0x18effbu,0x18f00cu,0x18f018u,0x18f024u,0x18f030u,0x18f07fu,0x18f093u,0x18f0b6u,0x18f0c2u,0x18f0d3u,0x18f0dfu,
  0x18f0f0u,0x18f0fcu,0x18f108u,0x18f114u,0x18f163u,0x18f177u,0x18f18eu,0x18f19au,0x18f1a6u,0x18f1b2u,0x18f236u,0x18f247u,0x18f258u,0x18f2efu,0x18f421u,0x18f7fbu,
  0x18f7ffu,0x18f7f7u,0x18f7f0u,0x18f9fbu,0x18f9ffu,0x18f9e7u,0x18f9ebu,0x18f9efu,0x18f9f3u,0x18f9f7u,0x18f9d3u,0x18f9d7u,0x18f9dbu,0x18f9dfu,0x18f9e3u,0x18f9bfu,
  0x18f9c3u,0x18f9c7u,0x18f9cbu,0x18f9cfu,0x18f9abu,0x18f9afu,0x18f9b3u,0x18f9b7u,0x18f9bbu,0x18f98bu,0x18f98fu,0x18f993u,0x18f997u,0x18f99bu,0x18f99fu,0x18f9a3u,
  0x18f9a7u,0x18f97bu,0x18f97fu,0x18f983u,0x18f987u,0x18f963u,0x18f967u,0x18f96bu,0x18f96fu,0x18f973u,0x18f977u,0x18f943u,0x18f947u,0x18f94bu,0x18f94fu,0x18f953u,
  0x18f957u,0x18f95bu,0x18f95fu,0x18f903u,0x18f907u,0x18f90bu,0x18f90fu,0x18f913u,0x18f917u,0x18f91bu,0x18f91fu,0x18f923u,0x18f927u,0x18f92bu,0x18f92fu,0x18f933u,
  0x18f937u,0x18f93bu,0x18f93fu,0x18f8e3u,0x18f8e7u,0x18f8ebu,0x18f8efu,0x18f8f3u,0x18f8f7u,0x18f8fbu,0x18f8ffu,0x18f8c3u,0x18f8c7u,0x18f8cbu,0x18f8cfu,0x18f8d3u,
  0x18f8d7u,0x18f8dbu,0x18f8dfu,0x18f8abu,0x18f8afu,0x18f8b3u,0x18f8b7u,0x18f8bbu,0x18f8bfu,0x18f893u,0x18f897u,0x18f89bu,0x18f89fu,0x18f8a3u,0x18f8a7u,0x18f87bu,
  0x18f87fu,0x18f883u,0x18f887u,0x18f88bu,0x18f88fu,0x18f86fu,0x18f873u,0x18f877u,0x18f863u,0x18f867u,0x18f86bu,0x18f853u,0x18f857u,0x18f85bu,0x18f85fu,0x18f843u,
  0x18f847u,0x18f84bu,0x18f84fu,0x18f823u,0x18f827u,0x18f82bu,0x18f82fu,0x18f833u,0x18f837u,0x18f83bu,0x18f83fu,0x18f81bu,0x18f81fu,0x18f813u,0x18f817u,0x18f7ffu,
  0x18f803u,0x18f807u,0x18f80bu,0x18f80fu,0x18fbf7u,0x18fbe7u,0x18fbebu,0x18fbefu,0x18fbf3u,0x18fbd7u,0x18fbdbu,0x18fbdfu,0x18fbe3u,0x18fbc7u,0x18fbcbu,0x18fbcfu,
  0x18fbd3u,0x18fbb7u,0x18fbbbu,0x18fbbfu,0x18fbc3u,0x18fbabu,0x18fbafu,0x18fbb3u,0x18fb9fu,0x18fba3u,0x18fba7u,0x18fb8fu,0x18fb93u,0x18fb97u,0x18fb9bu,0x18fb7fu,
  0x18fb83u,0x18fb87u,0x18fb8bu,0x18fb77u,0x18fb7bu,0x18fb6fu,0x18fb73u,0x18fb57u,0x18fb5bu,0x18fb5fu,0x18fb63u,0x18fb67u,0x18fb6bu,0x18fb47u,0x18fb4bu,0x18fb4fu,
  0x18fb53u,0x18fb37u,0x18fb3bu,0x18fb3fu,0x18fb43u,0x18fb2bu,0x18fb2fu,0x18fb33u,0x18fb1fu,0x18fb23u,0x18fb27u,0x18fb13u,0x18fb17u,0x18fb1bu,0x18fb07u,0x18fb0bu,
  0x18fb0fu,0x18faefu,0x18faf3u,0x18faf7u,0x18fafbu,0x18faffu,0x18fb03u,0x18facfu,0x18fad3u,0x18fad7u,0x18fadbu,0x18fadfu,0x18fae3u,0x18fae7u,0x18faebu,0x18fa9fu,
  0x18faa3u,0x18faa7u,0x18faabu,0x18faafu,0x18fab3u,0x18fab7u,0x18fabbu,0x18fabfu,0x18fac3u,0x18fac7u,0x18facbu,0x18fa6fu,0x18fa73u,0x18fa77u,0x18fa7bu,0x18fa7fu,
  0x18fa83u,0x18fa87u,0x18fa8bu,0x18fa8fu,0x18fa93u,0x18fa97u,0x18fa9bu,0x18fa4fu,0x18fa53u,0x18fa57u,0x18fa5bu,0x18fa5fu,0x18fa63u,0x18fa67u,0x18fa6bu,0x18fa2fu,
  0x18fa33u,0x18fa37u,0x18fa3bu,0x18fa3fu,0x18fa43u,0x18fa47u,0x18fa4bu,0x18fa0fu,0x18fa13u,0x18fa17u,0x18fa1bu,0x18fa1fu,0x18fa23u,0x18fa27u,0x18fa2bu,0x18f9ffu,
  0x18fa03u,0x18fa07u,0x18fa0bu,0x1901f9u,0x1901fdu,0x1901f1u,0x1901f5u,0x1901e9u,0x1901edu,0x1901e1u,0x1901e5u,0x1901d9u,0x1901ddu,0x1901d1u,0x1901d5u,0x1901c9u,
  0x1901cdu,0x1901c1u,0x1901c5u,0x1901b9u,0x1901bdu,0x1901b1u,0x1901b5u,0x1901a9u,0x1901adu,0x1901a1u,0x1901a5u,0x190199u,0x19019du,0x190191u,0x190195u,0x190189u,
  0x19018du,0x190181u,0x190185u,0x190179u,0x19017du,0x190169u,0x19016du,0x190171u,0x190175u,0x190159u,0x19015du,0x190161u,0x190165u,0x190149u,0x19014du,0x190151u,
  0x190155u,0x190139u,0x19013du,0x190141u,0x190145u,0x190135u,0x19012eu,0x1902feu,0x19030eu,0x19031fu,0x19034au,0x19035fu,0x19036du,0x190389u,0x1903a4u,0x1903bdu,
  0x1903e5u,0x1903f2u,0x190231u,0x190201u,0x190205u,0x190209u,0x19020du,0x190211u,0x190215u,0x190219u,0x19021du,0x190221u,0x190225u,0x190229u,0x19022du,0x1901fdu,
  0x19041au,0x19042cu,0x190439u,0x19045du,0x19046fu,0x190483u,0x190491u,0x1904adu,0x1904c8u,0x1904e1u,0x19050bu,0x190518u,0x190542u,0x190554u,0x190564u,0x190587u,
  0x190599u,0x1905adu,0x1905bbu,0x1905d7u,0x1905f2u,0x19060bu,0x190635u,0x190642u,0x19066cu,0x19067eu,0x19068eu,0x1906b1u,0x1906c3u,0x1906d7u,0x1906e5u,0x190701u,
  0x19071cu,0x190735u,0x19075fu,0x19076cu,0x190796u,0x1907a8u,0x1907b8u,0x1907dbu,0x1907edu,0x190857u,0x190874u,0x19088eu,0x1908a7u,0x1908c4u,0x1908d8u,0x1908f2u,
  0x19090bu,0x190928u,0x19093cu,0x19094eu,0x190968u,0x19097au,0x190991u,0x1909a3u,0x1909b5u,0x1909dfu,0x1909f1u,0x190834u,0x190830u,0x19082cu,0x190828u,0x190824u,
  0x190820u,0x190819u,0x190be3u,0x190bdfu,0x190bdbu,0x190bd7u,0x190bd3u,0x190bcfu,0x190bc8u,0x190ac3u,0x190abfu,0x190abbu,0x190ab7u,0x190ab3u,0x190aafu,0x190aa8u,
  0x190a18u,0x190a3au,0x190a5cu,0x190a7eu,0x190affu,0x190b11u,0x190b38u,0x190b5au,0x190b7cu,0x190b9eu,0x190c4fu,0x190cdfu,0x190d6fu,0x190c3au,0x190c74u,0x190ccau,
  0x190d04u,0x190d5au,0x1913feu,0x1913fau,0x1913f6u,0x1913f2u,0x1913eeu,0x1913eau,0x1913e6u,0x1913e2u,0x1913deu,0x1913dau,0x1913d6u,0x1913d2u,0x1913ceu,0x1913cau,
  0x1913c6u,0x1913c2u,0x1913beu,0x1913bau,0x1913b6u,0x1913b2u,0x1913aeu,0x1913aau,0x1913a6u,0x1913a2u,0x19139eu,0x191397u,0x19153au,0x191547u,0x191559u,0x191566u,
  0x191578u,0x191585u,0x191597u,0x1915a4u,0x1915b6u,0x1915c3u,0x1915d5u,0x1915e2u,0x1915f4u,0x19141eu,0x19141au,0x191416u,0x191412u,0x19140eu,0x19140au,0x191406u,
  0x191402u,0x1913feu,0x191605u,0x191616u,0x191643u,0x19164eu,0x19165du,0x1916ceu,0x1916f5u,0x19174eu,0x191759u,0x191768u,0x1917bbu,0x1917c7u,0x1917e1u,0x19185du,
  0x19186eu,0x1918c0u,0x1918ccu,0x1918e6u,0x191962u,0x191973u,0x191981u,0x191990u,0x19199cu,0x1919cfu,0x1919e9u,0x19184eu,0x191953u,0x191a65u,0x191a76u,0x191a84u,
  0x191ac0u,0x191accu,0x191ae6u,0x191b62u,0x191b73u,0x191b81u,0x191b87u,0x191b9eu,0x191bb1u,0x191be6u,0x191bf4u,0x191a56u,0x191b53u,0x191c02u,0x191c10u,0x191c1eu,
  0x191c2cu,0x191c3au,0x191c48u,0x191c56u,0x191c64u,0x191c87u,0x191c9du,0x191cb2u,0x191ccau,0x191cd7u,0x191ce4u,0x191cf3u,0x191d00u,0x191d11u,0x191d1cu,0x191d29u,
  0x191d2fu,0x191d47u,0x191d54u,0x191d61u,0x191d6cu,0x191d81u,0x191d8du,0x191da2u,0x191db6u,0x191dccu,0x191dd7u,0x191df7u,0x191e1au,0x191e27u,0x191e39u,0x191e46u,
  0x191e58u,0x191e65u,0x191e77u,0x191e84u,0x191e96u,0x191ea3u,0x191eb5u,0x191ec2u,0x191ed4u,0x191ee1u,0x191ef3u,0x191f04u,0x191f14u,0x191f54u,0x191f91u,0x191fabu,
  0x191fdbu,0x191fe6u,0x191ff2u,0x192026u,0x192031u,0x19203du,0x19204bu,0x19206au,0x192075u,0x192088u,0x1920a2u,0x1920f5u,0x192100u,0x19210cu,0x19213eu,0x192149u,
  0x192155u,0x192163u,0x192182u,0x19218du,0x1921d8u,0x1921f2u,0x19226eu,0x19227fu,0x19228du,0x1922d9u,0x1922f3u,0x19236fu,0x192380u,0x19238eu,0x1923a8u,0x1923d9u,
  0x19225fu,0x192360u,0x192493u,0x19240cu,0x192426u,0x1924a2u,0x1924b3u,0x1924c1u,0x1924eau,0x1924feu,0x19250eu,0x192526u,0x192539u,0x192546u,0x192553u,0x192562u,
  0x19256fu,0x192580u,0x19258bu,0x192591u,0x1925a8u,0x1925b5u,0x1925bbu,0x1925d3u,0x1925e0u,0x1925edu,0x1925f8u,0x1926e5u,0x1926e9u,0x1926e1u,0x1926ddu,0x1926d9u,
  0x19260bu,0x192618u,0x19261eu,0x192636u,0x192643u,0x192650u,0x19265bu,0x19266eu,0x19267bu,0x192688u,0x192697u,0x1926a4u,0x1926b5u,0x1926eeu,0x192703u,0x192710u,
  0x19271du,0x192733u,0x19273eu,0x192753u,0x192770u,0x192797u,0x1927a5u,0x1927bau,0x1927c8u,0x1927d3u,0x1927d9u,0x1927f0u,0x1927feu,0x1927feu,0x19280cu,0x192817u,
  0x192825u,0x192835u,0x19285au,0x192867u,0x192879u,0x192886u,0x192898u,0x1928a5u,0x1928b7u,0x1928c4u,0x1928d6u,0x1928e3u,0x1928f5u,0x192902u,0x192914u,0x192925u,
  0x1929a3u,0x1929cau,0x192b60u,0x192a23u,0x192a2eu,0x192a3du,0x192a49u,0x192a54u,0x192a63u,0x192a6fu,0x192a7au,0x192acdu,0x192ad9u,0x192af3u,0x192b6fu,0x192b80u,
  0x192bd2u,0x192bdeu,0x192bf8u,0x192c74u,0x192c85u,0x192cbbu,0x192cd5u,0x192d51u,0x192d62u,0x192d9du,0x192da9u,0x192dc3u,0x192c65u,0x192d42u,0x192e3fu,0x192e50u,
  0x192e5eu,0x192e6cu,0x192e97u,0x192ea4u,0x192eb1u,0x192ec0u,0x192ecdu,0x192edeu,0x192ee9u,0x192ef6u,0x192efcu,0x192f14u,0x192f21u,0x192f2eu,0x192f39u,0x192f4eu,
  0x192f5au,0x192f6fu,0x192f83u,0x192f99u,0x192fa4u,0x192fc7u,0x192feau,0x192ff7u,0x192e30u,0x19316fu,0x193009u,0x193016u,0x193056u,0x193062u,0x19306fu,0x19307bu,
  0x193091u,0x1930d7u,0x1930e2u,0x19317eu,0x19318fu,0x19319du,0x1931abu,0x1931bau,0x1931dau,0x1931eeu,0x1931feu,0x1931feu,0x193216u,0x193229u,0x193236u,0x193243u,
  0x193252u,0x19325fu,0x193270u,0x19327bu,0x19328du,0x19329bu,0x1932aau,0x1932b7u,0x1932c3u,0x1932d0u,0x1932ddu,0x1932ecu,0x1932f9u,0x19330au,0x193342u,0x193357u,
  0x19336bu,0x193381u,0x19338cu,0x1933c7u,0x1933e7u,0x1933f5u,0x1935acu,0x193403u,0x193411u,0x19341fu,0x19342eu,0x19343du,0x19344cu,0x19345bu,0x19346au,0x193478u,
  0x193487u,0x193496u,0x1934a4u,0x1934c7u,0x1934d4u,0x1934e8u,0x1934f5u,0x19350du,0x193518u,0x193525u,0x193533u,0x193540u,0x193558u,0x1937b3u,0x1936bau,0x1936e2u,
  0x19376au,0x193784u,0x1937b9u,0x19367cu,0x1939c6u,0x193893u,0x1938d3u,0x19384au,0x193864u,0x19391au,0x193934u,0x19394bu,0x193969u,0x1939d5u,0x1939e6u,0x1939fau,
  0x193a66u,0x193a77u,0x193a8bu,0x193af7u,0x193b08u,0x193b1cu,0x193b88u,0x193b99u,0x193babu,0x193bb6u,0x193bd0u,0x193be7u,0x193a57u,0x193ae8u,0x193b79u,0x193c62u,
  0x193cf3u,0x193c05u,0x193c71u,0x193c82u,0x193c96u,0x193d02u,0x193d13u,0x193d25u,0x193d9au,0x193db9u,0x193dc9u,0x193edau,0x193e44u,0x193e63u,0x193e88u,0x193ea5u,
  0x193ecau,0x193eefu,0x193f1au,0x193f27u,0x193f35u,0x193fc1u,0x193feau,0x193ff7u,0x193e20u,0x193f9bu,0x19407fu,0x194005u,0x1940a5u,0x1940cau,0x1940e4u,0x1940fbu,
  0x194117u,0x194131u,0x19414bu,0x194162u,0x19417eu,0x1941aau,0x1941b8u,0x1941c4u,0x1941d2u,0x1941deu,0x194205u,0x19421au,0x194226u,0x19423bu,0x19424eu,0x194265u,
  0x194271u,0x19427eu,0x1942dau,0x1942e8u,0x1942f4u,0x194302u,0x19430eu,0x194335u,0x19434au,0x194356u,0x19436bu,0x19437eu,0x194395u,0x1943bau,0x1943c8u,0x1943d4u,
  0x1943e2u,0x1943eeu,0x194418u,0x19444au,0x194458u,0x194464u,0x194472u,0x19447eu,0x1944a5u,0x1944bau,0x1944c6u,0x1944dbu,0x1944eeu,0x194505u,0x19452au,0x194538u,
  0x194544u,0x194552u,0x19455eu,0x194585u,0x19459au,0x1945a6u,0x1945bbu,0x1945ceu,0x1945e5u,0x19460cu,0x194618u,0x194633u,0x194641u,0x19465cu,0x194668u,0x194683u,
  0x19468fu,0x1946aau,0x1946bbu,0x1946ecu,0x1946f8u,0x194713u,0x194721u,0x19473cu,0x194748u,0x194763u,0x19476fu,0x19478au,0x19479bu,0x1947ccu,0x1947d8u,0x1947f3u,
  0x194801u,0x19481cu,0x194828u,0x194843u,0x19484fu,0x19486au,0x19487bu,0x1948acu,0x1948b8u,0x1948d3u,0x1948e1u,0x1948fcu,0x194908u,0x194923u,0x19492fu,0x19494au,
  0x19495bu,0x19498cu,0x194998u,0x1949b3u,0x1949c1u,0x1949dcu,0x1949e8u,0x194b29u,0x194b12u,0x194af7u,0x194adau,0x194aa8u,0x194a03u,0x194a0fu,0x194a2au,0x194a3bu,
  0x194a6au,0x194a89u,0x194aaeu,0x194ae9u,0x194b04u,0x194b1au,0x194bd7u,0x194c0du,0x194cddu,0x194d03u,0x194d2fu,0x194d5bu,0x194e3fu,0x194edcu,0x194f66u,0x194feeu,
  0x194ff9u,0x1950edu,0x1951bdu,0x1951e3u,0x195005u,0x195090u,0x1952eeu,0x195380u,0x19520fu,0x19523bu,0x1955d6u,0x1955f1u,0x1955d1u,0x1955ecu,0x1955abu,0x195408u,
  0x195413u,0x19541fu,0x1954f5u,0x195582u,0x1957fau,0x1957f5u,0x1957cbu,0x1957a5u,0x19578fu,0x19576bu,0x195771u,0x19577du,0x195766u,0x195690u,0x1956f3u,0x19567au,
  0x1956e1u,0x195666u,0x1956a5u,0x1956b2u,0x1956ffu,0x195656u,0x19570cu,0x195624u,0x195629u,0x195727u,0x1958b6u,0x195927u,0x195942u,0x195958u,0x195973u,0x1959dau,
  0x19586au,0x1958edu,0x195865u,0x1958e8u,0x195854u,0x195848u,0x19588eu,0x1958d8u,0x195911u,0x195819u,0x195880u,0x195903u,0x195814u,0x19587bu,0x1958feu,0x195a0eu,
  0x195a32u,0x195a40u,0x195a64u,0x195a72u,0x195a96u,0x195aa4u,0x195ab0u,0x195abbu,0x195ac8u,0x195ad4u,0x195ae0u,0x195aebu,0x195b4eu,0x195b97u,0x195ba5u,0x195bb1u,
  0x195bbfu,0x195bcbu,0x195be5u,0x195bf3u,0x195df2u,0x195d34u,0x195d30u,0x195d2cu,0x195d28u,0x195d24u,0x195c02u,0x195c0eu,0x195c21u,0x195c39u,0x195c5fu,0x195da5u,
  0x195dcdu,0x195ea8u,0x195eefu,0x195fddu,0x195e4fu,0x19613bu,0x19613fu,0x196137u,0x196133u,0x19612fu,0x196081u,0x1960deu,0x196005u,0x196031u,0x19615au,0x196178u,
  0x1961deu,0x1963acu,0x1963b0u,0x1963a8u,0x1963a4u,0x1963a0u,0x196402u,0x196431u,0x196449u,0x196454u,0x196461u,0x196475u,0x196482u,0x196498u,0x1964c9u,0x1964e4u,
  0x1964fau,0x19654bu,0x196558u,0x196570u,0x19657du,0x196591u,0x19659eu,0x1965b9u,0x1965c6u,0x1965d8u,0x1966a1u,0x196610u,0x196638u,0x196644u,0x196651u,0x196675u,
  0x19668cu,0x1966a7u,0x1966cfu,0x1966f7u,0x196720u,0x19673au,0x196762u,0x19677fu,0x196799u,0x1967c1u,0x1967deu,0x1967f8u,0x196820u,0x196859u,0x19686du,0x196887u,
  0x1968afu,0x1968eeu,0x196908u,0x196930u,0x1969b7u,0x1969c4u,0x1969fau,0x196a78u,0x196aacu,0x196a3eu,0x196a53u,0x196a60u,0x196a87u,0x196a94u,0x196acfu,0x196b05u,
  0x196b4fu,0x196b95u,0x196ba2u,0x196bebu,0x196c03u,0x196c10u,0x196c22u,0x196c2fu,0x196cbdu,0x196cd8u,0x196cecu,0x196cfdu,0x196d0eu,0x196d1bu,0x196d2du,0x196d3au,
  0x196d89u,0x196e3du,0x196e58u,0x196e69u,0x196e7au,0x196e8bu,0x196e98u,0x196eaau,0x196eb7u,0x196f0bu,0x196fa6u,0x196fbcu,0x196fd9u,0x196feeu,0x196ffbu,0x196e05u,
  0x196f80u,0x197167u,0x19700fu,0x197023u,0x197037u,0x197044u,0x197056u,0x197063u,0x1970cau,0x1971b4u,0x1971d2u,0x1971e6u,0x1971f7u,0x1972fdu,0x197208u,0x197215u,
  0x197227u,0x197234u,0x197288u,0x197323u,0x19733eu,0x19734bu,0x19735fu,0x19736du,0x197388u,0x197394u,0x1973a1u,0x1973b5u,0x1973c2u,0x1973d6u,0x19740au,0x197417u,
  0x197429u,0x197436u,0x19746au,0x197545u,0x197564u,0x19758au,0x197597u,0x1975a9u,0x1975b6u,0x197681u,0x197605u,0x1976b9u,0x1976d4u,0x1976fau,0x197707u,0x197718u,
  0x197725u,0x197758u,0x197774u,0x197798u,0x1977aau,0x197870u,0x197905u,0x197978u,0x197992u,0x1979aau,0x1979cbu,0x1979e4u,0x1979ffu,0x19784eu,0x19795bu,0x1979ffu,
  0x197a0bu,0x197a18u,0x197a2fu,0x197a50u,0x197a5bu,0x197a67u,0x197a72u,0x197a7eu,0x197ac2u,0x197adeu,0x197ae9u,0x197b7fu,0x197b9au,0x197bbau,0x197bfcu,0x197c14u,
  0x197c21u,0x197c39u,0x197c44u,0x197c59u,0x197c77u,0x197c84u,0x197e27u,0x197e52u,0x197e7au,0x197ec7u,0x197ee3u,0x197eeeu,0x197efbu,0x197f66u,0x197f85u,0x197fbcu,
  0x197fd8u,0x197ff6u,0x198107u,0x198004u,0x198017u,0x198034u,0x198042u,0x198055u,0x198074u,0x19812du,0x198157u,0x198171u,0x1981b0u,0x1981cau,0x1981e9u,0x198378u,
  0x198210u,0x19822au,0x198249u,0x198270u,0x19828au,0x1982a9u,0x1982d5u,0x1982efu,0x19830eu,0x198381u,0x1983c0u,0x1983dau,0x198402u,0x19841fu,0x198439u,0x198461u,
  0x19847eu,0x198498u,0x1984c0u,0x1984ddu,0x1984f7u,0x19851fu,0x19855au,0x198572u,0x198584u,0x19859cu,0x1985b8u,0x1986e8u,0x19860au,0x198624u,0x198633u,0x198656u,
  0x19868eu,0x1986acu,0x1986b9u,0x1986fbu,0x198726u,0x19875au,0x19878bu,0x1987b5u,0x1987d5u,0x1987f3u,0x19882fu,0x198800u,0x198842u,0x19886du,0x1988d6u,0x1988fcu,
  0x198916u,0x198947u,0x19895cu,0x198971u,0x1989adu,0x1989d4u,0x1989fbu,0x198abbu,0x198a21u,0x198a5du,0x198acdu,0x198b00u,0x198b1au,0x198b42u,0x198b5fu,0x198b79u,
  0x198ba1u,0x198bbeu,0x198bd8u,0x198d6bu,0x198c00u,0x198c1du,0x198c37u,0x198c5fu,0x198caau,0x198cc2u,0x198cd4u,0x198cecu,0x198d18u,0x198de2u,0x198dfeu,0x198e5bu,
  0x198fccu,0x198dfeu,0x198e1bu,0x198e29u,0x198e83u,0x198e99u,0x198eb7u,0x198edcu,0x198f32u,0x198f48u,0x198f64u,0x198f75u,0x198f83u,0x198fddu,0x198feeu,0x1990f8u,
  0x199001u,0x199015u,0x199028u,0x19903bu,0x19904eu,0x199066u,0x19907bu,0x199090u,0x1990a1u,0x1990afu,0x199107u,0x199118u,0x199158u,0x199165u,0x19917cu,0x199189u,
  0x199192u,0x19919fu,0x1991acu,0x1991dau,0x1991e7u,0x1991fbu,0x199208u,0x199221u,0x19925cu,0x1992e4u,0x1992fau,0x199307u,0x199313u,0x199320u,0x199362u,0x19937eu,
  0x199389u,0x1993a8u,0x1993b5u,0x1993ceu,0x1993dbu,0x1995c0u,0x19957au,0x19959du,0x1995c6u,0x199768u,0x199621u,0x199640u,0x19966au,0x199680u,0x19969au,0x1996a9u,
  0x1996bau,0x1996c8u,0x1996d5u,0x1996eeu,0x1996ffu,0x199717u,0x199732u,0x19974cu,0x19976eu,0x199789u,0x19979au,0x1997a8u,0x1997bbu,0x1997d3u,0x199801u,0x19980fu,
  0x199823u,0x19985au,0x199885u,0x1998a6u,0x1998e4u,0x1998f1u,0x19991au,0x19992fu,0x19993cu,0x199952u,0x19995fu,0x19997au,0x19999bu,0x1999c3u,0x1999cfu,0x1999f0u,
  0x199a09u,0x199a1cu,0x199a30u,0x199a42u,0x199a6fu,0x199a91u,0x199a9eu,0x199ab4u,0x199ac1u,0x199adau,0x199af4u,0x199b23u,0x199b3au,0x199b46u,0x199b5du,0x199b72u,
  0x199ba6u,0x199bb2u,0x199c02u,0x199c27u,0x199c41u,0x199caau,0x199d27u,0x199d5eu,0x199d6au,0x199d8au,0x199da5u,0x199db1u,0x199dd4u,0x199de0u,0x199e0bu,0x199e2du,
  0x199e50u,0x199e6au,0x199e89u,0x199eb0u,0x199ecau,0x199ee9u,0x199f10u,0x199f2au,0x199f49u,0x199f70u,0x199f8au,0x199fa9u,0x19a0d8u,0x19a032u,0x19a04eu,0x19a059u,
  0x19a072u,0x19a0bau,0x19a0c7u,0x19a0eau,0x19a109u,0x19a128u,0x19a143u,0x19a150u,0x19a167u,0x19a173u,0x19a17fu,0x19a18au,0x19a196u,0x19a1a1u,0x19a1adu,0x19a1b8u,
  0x19a1c4u,0x19a1cfu,0x19a1dbu,0x19a1e6u,0x19a1f2u,0x19a1fdu,0x19a2eau,0x19a1fdu,0x19a209u,0x19a214u,0x19a220u,0x19a22bu,0x19a237u,0x19a242u,0x19a24eu,0x19a259u,
  0x19a267u,0x19a274u,0x19a280u,0x19a28du,0x19a299u,0x19a2a6u,0x19a2d9u,0x19a2e6u,0x19a3c2u,0x19a3fau,0x19a5ffu,0x19a5f9u,0x19a5f0u,0x19a5ebu,0x19a5e5u,0x19a5c8u,
  0x19a528u,0x19a511u,0x19a4f6u,0x19a507u,0x19a43cu,0x19a458u,0x19a49du,0x19a57bu,0x19a5a5u,0x19a7ecu,0x19a694u,0x19a6a1u,0x19a6c7u,0x19a739u,0x19a7c6u,0x19a66cu,
  0x19a666u,0x19a645u,0x19a61cu,0x19a611u,0x19a60au,0x19a5ffu,0x19a860u,0x19a8ecu,0x19a913u,0x19a920u,0x19a930u,0x19a93du,0x19a94du,0x19a95au,0x19a96au,0x19a977u,
  0x19a987u,0x19a994u,0x19a9a4u,0x19a9b1u,0x19a9c1u,0x19a9ceu,0x19a9deu,0x19a9ebu,0x19a9fbu,0x19a81eu,0x19a805u,0x19aa08u,0x19aa18u,0x19aa25u,0x19aa35u,0x19aa42u,
  0x19aa52u,0x19aa5fu,0x19aa6fu,0x19aa7cu,0x19aa8cu,0x19aa99u,0x19aaa9u,0x19aab6u,0x19aac6u,0x19aad3u,0x19aaf2u,0x19aaffu,0x19ab0fu,0x19ab1cu,0x19ab2cu,0x19ab39u,
  0x19ab49u,0x19ab56u,0x19ab66u,0x19ab73u,0x19ab83u,0x19ab90u,0x19aba0u,0x19abadu,0x19abbdu,0x19abcau,0x19abdau,0x19abe7u,0x19abf7u,0x19ac04u,0x19ac14u,0x19ac21u,
  0x19ac31u,0x19ac3eu,0x19ac4eu,0x19ac5bu,0x19ac6bu,0x19ac78u,0x19ac88u,0x19ac95u,0x19aca5u,0x19acb2u,0x19acc2u,0x19accfu,0x19acdfu,0x19acecu,0x19ad37u,0x19ad44u,
  0x19ad54u,0x19ad61u,0x19ad71u,0x19ad7eu,0x19ad8eu,0x19ad9bu,0x19adabu,0x19adb8u,0x19adc8u,0x19add5u,0x19ade5u,0x19adf2u,0x19ae02u,0x19ae0fu,0x19ae1fu,0x19ae2cu,
  0x19ae3cu,0x19ae49u,0x19ae59u,0x19ae66u,0x19ae76u,0x19ae83u,0x19ae93u,0x19aea0u,0x19aeb0u,0x19aebdu,0x19aecdu,0x19aedau,0x19aeeau,0x19aef7u,0x19af07u,0x19af14u,
  0x19af24u,0x19af31u,0x19af41u,0x19af4eu,0x19af5eu,0x19af6bu,0x19af7bu,0x19af88u,0x19af98u,0x19afa5u,0x19afb5u,0x19afc2u,0x19afd2u,0x19afdfu,0x19afefu,0x19affcu,
  0x19b00cu,0x19b019u,0x19b029u,0x19b036u,0x19b046u,0x19b053u,0x19b063u,0x19b070u,0x19b080u,0x19b08du,0x19b09du,0x19b0aau,0x19b0bau,0x19b0c7u,0x19b0d7u,0x19b0e4u,
  0x19b0f4u,0x19b101u,0x19b111u,0x19b11eu,0x19b12eu,0x19b13bu,0x19b14bu,0x19b158u,0x19b168u,0x19b175u,0x19b185u,0x19b192u,0x19b1a2u,0x19b1afu,0x19b1bfu,0x19b1ccu,
  0x19b1dcu,0x19b1e9u,0x19b1f9u,0x19b206u,0x19b216u,0x19b223u,0x19b233u,0x19b240u,0x19b250u,0x19b25du,0x19b26du,0x19b27au,0x19b28au,0x19b297u,0x19b2a7u,0x19b2b4u,
  0x19b2c4u,0x19b2d1u,0x19b2e1u,0x19b2eeu,0x19b2feu,0x19b30bu,0x19b31bu,0x19b328u,0x19b338u,0x19b345u,0x19b355u,0x19b362u,0x19b372u,0x19b37fu,0x19b38fu,0x19b39cu,
  0x19b3acu,0x19b3b9u,0x19b3c9u,0x19b3d6u,0x19b3e6u,0x19b3f3u,0x19b403u,0x19b410u,0x19b420u,0x19b42du,0x19b43du,0x19b44au,0x19b45au,0x19b467u,0x19b477u,0x19b484u,
  0x19b494u,0x19b4a1u,0x19b4b1u,0x19b4beu,0x19b4ceu,0x19b4dbu,0x19b4ebu,0x19b4f8u,0x19b508u,0x19b515u,0x19b525u,0x19b532u,0x19b542u,0x19b54fu,0x19b55fu,0x19b56cu,
  0x19b57cu,0x19b589u,0x19b599u,0x19b5a6u,0x19b5b6u,0x19b5c3u,0x19b5d3u,0x19b5e0u,0x19b5f0u,0x19b5fdu,0x19b5fdu,0x19b60du,0x19b61au,0x19b62au,0x19b637u,0x19b647u,
  0x19b654u,0x19b664u,0x19b671u,0x19b681u,0x19b68eu,0x19b69eu,0x19b6abu,0x19b6bbu,0x19b6c8u,0x19b6d8u,0x19b6e5u,0x19b6f5u,0x19b702u,0x19b712u,0x19b71fu,0x19b72fu,
  0x19b73cu,0x19b74cu,0x19b759u,0x19b769u,0x19b776u,0x19b786u,0x19b793u,0x19b7a3u,0x19b7b0u,0x19b7c0u,0x19b7cdu,0x19b7ddu,0x19b7eau,0x19b7fau,0x19b807u,0x19b817u,
  0x19b824u,0x19b834u,0x19b841u,0x19b851u,0x19b85eu,0x19b86eu,0x19b87bu,0x19b88bu,0x19b898u,0x19b8a8u,0x19b8b5u,0x19b8c5u,0x19b8d2u,0x19b8e2u,0x19b8efu,0x19b8ffu,
  0x19b90cu,0x19b91cu,0x19b929u,0x19b939u,0x19b946u,0x19b956u,0x19b963u,0x19b973u,0x19b980u,0x19b990u,0x19b99du,0x19b9adu,0x19b9bau,0x19b9cau,0x19b9d7u,0x19b9e7u,
  0x19b9f4u,0x19ba17u,0x19ba24u,0x19ba34u,0x19ba41u,0x19ba51u,0x19ba5eu,0x19ba6eu,0x19ba7bu,0x19ba8bu,0x19ba98u,0x19baa8u,0x19bab5u,0x19bac5u,0x19bad2u,0x19bae2u,
  0x19baefu,0x19baffu,0x19bb0cu,0x19bb1cu,0x19bb29u,0x19bb39u,0x19bb46u,0x19bb56u,0x19bb63u,0x19bb73u,0x19bb80u,0x19bb90u,0x19bb9du,0x19bbadu,0x19bbbau,0x19bbcau,
  0x19bbd7u,0x19bbe7u,0x19bbf4u,0x19bc04u,0x19bc11u,0x19bc21u,0x19bc2eu,0x19bc3eu,0x19bc4bu,0x19bc5bu,0x19bc68u,0x19bc78u,0x19bc85u,0x19bc95u,0x19bca2u,0x19bcb2u,
  0x19bcbfu,0x19bccfu,0x19bcdcu,0x19bcecu,0x19bcf9u,0x19bd95u,0x19bdb5u,0x19bdd2u,0x19bdefu,0x19be0cu,0x19be29u,0x19be46u,0x19be63u,0x19be80u,0x19be9du,0x19bebau,
  0x19bedau,0x19bef7u,0x19bf14u,0x19bf31u,0x19bf4eu,0x19bf6bu,0x19bf88u,0x19bfa5u,0x19bfc2u,0x19bfe2u,0x19bfffu,0x19bfffu,0x19c01cu,0x19c039u,0x19c056u,0x19c076u,
  0x19c093u,0x19c0b0u,0x19c0cdu,0x19c0eau,0x19c10au,0x19c127u,0x19c144u,0x19c161u,0x19c17eu,0x19c1b1u,0x19c1ceu,0x19c1eeu,0x19c20bu,0x19c228u,0x19c245u,0x19c262u,
  0x19c27fu,0x19c29cu,0x19c2b9u,0x19c2d6u,0x19c2f3u,0x19c310u,0x19c32du,0x19c34au,0x19c367u,0x19c384u,0x19c3a1u,0x19c3beu,0x19c3dbu,0x19c3f8u,0x19c415u,0x19c432u,
  0x19c44fu,0x19c46fu,0x19c48cu,0x19c4a9u,0x19c4c6u,0x19c4e3u,0x19c500u,0x19c51du,0x19c53au,0x19c557u,0x19c574u,0x19c591u,0x19c5aeu,0x19c5cbu,0x19c5e8u,0x19c608u,
  0x19c625u,0x19c645u,0x19c665u,0x19c685u,0x19c6a2u,0x19c6c2u,0x19c6dfu,0x19c6fcu,0x19c719u,0x19c739u,0x19c756u,0x19c773u,0x19c793u,0x19c7b0u,0x19c7d0u,0x19c7edu,
  0x19c80au,0x19c82au,0x19c84au,0x19c867u,0x19c884u,0x19c8a4u,0x19c8c4u,0x19c8e1u,0x19c8feu,0x19c91eu,0x19c93bu,0x19c95bu,0x19c97bu,0x19c998u,0x19c9b8u,0x19c9d5u,
  0x19c9f2u,0x19ca0fu,0x19ca2cu,0x19ca49u,0x19ca69u,0x19ca89u,0x19caa9u,0x19cac9u,0x19cae9u,0x19cb09u,0x19cb29u,0x19cb46u,0x19cb63u,0x19cb80u,0x19cb9du,0x19cbbau,
  0x19cbd7u,0x19cbf4u,0x19cc14u,0x19cc34u,0x19cc51u,0x19cc6eu,0x19cc8eu,0x19ccc4u,0x19cce1u,0x19cd01u,0x19cd1eu,0x19cd3bu,0x19cd58u,0x19cd75u,0x19cd92u,0x19cdafu,
  0x19cdccu,0x19cde9u,0x19ce06u,0x19ce23u,0x19ce40u,0x19ce5du,0x19ce7au,0x19ce97u,0x19ceb4u,0x19ced1u,0x19ceeeu,0x19cf0bu,0x19cf28u,0x19cf45u,0x19cf62u,0x19cf82u,
  0x19cf9fu,0x19cfbcu,0x19cfd9u,0x19cff6u,0x19d013u,0x19d030u,0x19d04du,0x19d06au,0x19d087u,0x19d0a4u,0x19d0c1u,0x19d0deu,0x19d0fbu,0x19d11bu,0x19d138u,0x19d158u,
  0x19d178u,0x19d198u,0x19d1b5u,0x19d1d5u,0x19d1f2u,0x19d20fu,0x19d22cu,0x19d24cu,0x19d269u,0x19d286u,0x19d2a6u,0x19d2c3u,0x19d2e3u,0x19d300u,0x19d31du,0x19d33du,
  0x19d35du,0x19d37au,0x19d397u,0x19d3b7u,0x19d3d7u,0x19d3f4u,0x19d411u,0x19d431u,0x19d44eu,0x19d46eu,0x19d48eu,0x19d4abu,0x19d4cbu,0x19d4e8u,0x19d505u,0x19d522u,
  0x19d53fu,0x19d55cu,0x19d57cu,0x19d59cu,0x19d5bcu,0x19d5dcu,0x19d5fcu,0x19d61cu,0x19d63cu,0x19d659u,0x19d676u,0x19d696u,0x19d6b6u,0x19d6d3u,0x19d6f0u,0x19d710u,
  0x19d726u,0x19d75cu,0x19d792u,0x19d7c8u,0x19d7feu,0x19d7feu,0x19d834u,0x19d86au,0x19d8a0u,0x19d8ddu,0x19d8fdu,0x19d91au,0x19d93au,0x19d95au,0x19d97au,0x19d99au,
  0x19d9bau,0x19d9dau,0x19d9fau,0x19da1au,0x19da3au,0x19da5au,0x19da7au,0x19da9au,0x19dabau,0x19dadau,0x19dafau,0x19db1au,0x19db3au,0x19db5au,0x19db91u,0x19dbaeu,
  0x19dbceu,0x19dbebu,0x19dc08u,0x19dc25u,0x19dc42u,0x19dc5fu,0x19dc7cu,0x19dc99u,0x19dcb6u,0x19dcd3u,0x19dcf0u,0x19dd0du,0x19dd2au,0x19dd47u,0x19dd64u,0x19dd81u,
  0x19dd9eu,0x19ddbbu,0x19ddd8u,0x19ddf5u,0x19de12u,0x19de2fu,0x19de4fu,0x19de6fu,0x19de8fu,0x19deacu,0x19dec9u,0x19dee9u,0x19df09u,0x19df29u,0x19df46u,0x19df63u,
  0x19df80u,0x19df9du,0x19dfbau,0x19dfd7u,0x19dff4u,0x19e011u,0x19e02eu,0x19e04bu,0x19e068u,0x19e085u,0x19e0a2u,0x19e0c2u,0x19e0dfu,0x19e0ffu,0x19e11fu,0x19e13fu,
  0x19e15cu,0x19e17cu,0x19e199u,0x19e1b6u,0x19e1d3u,0x19e1f3u,0x19e210u,0x19e22du,0x19e24du,0x19e26au,0x19e28au,0x19e2a7u,0x19e2c4u,0x19e2e4u,0x19e304u,0x19e321u,
  0x19e33eu,0x19e35eu,0x19e37eu,0x19e39bu,0x19e3b8u,0x19e3d8u,0x19e3f5u,0x19e415u,0x19e435u,0x19e452u,0x19e472u,0x19e48fu,0x19e4acu,0x19e4c9u,0x19e4e6u,0x19e503u,
  0x19e523u,0x19e543u,0x19e563u,0x19e583u,0x19e5a3u,0x19e5c3u,0x19e5e3u,0x19e789u,0x19e7b9u,0x19e600u,0x19e61du,0x19e63au,0x19e657u,0x19e674u,0x19e691u,0x19e6aeu,
  0x19e6ceu,0x19e6eeu,0x19e70bu,0x19e728u,0x19e748u,0x19e778u,0x19e785u,0x19e7a8u,0x19e7b5u,0x19e7fau,0x19e8e7u,0x19e8e3u,0x19e8dfu,0x19e8dbu,0x19e8d7u,0x19e8d3u,
  0x19e8cfu,0x19e8cbu,0x19e8c4u,0x19e823u,0x19e83au,0x19e851u,0x19e868u,0x19e87fu,0x19e896u,0x19e954u,0x19e97du,0x19e994u,0x19e9abu,0x19e9c2u,0x19e9d9u,0x19e9f0u,
  0x19eb68u,0x19eb3bu,0x19eb20u,0x19eb08u,0x19eae9u,0x19ead8u,0x19eae5u,0x19eb0eu,0x19eb26u,0x19eb41u,0x19eb6eu,0x19eb9fu,0x19ebb4u,0x19ebc0u,0x19ebd8u,0x19ebe5u,
  0x19ebfau,0x19ea41u,0x19ea3du,0x19ea39u,0x19ea35u,0x19ea31u,0x19ea2du,0x19ea29u,0x19ea25u,0x19ea1eu,0x19ed66u,0x19eddau,0x19ec0au,0x19ec17u,0x19ec2cu,0x19ec37u,
  0x19ec4bu,0x19ec5fu,0x19ec70u,0x19ec7cu,0x19ec8bu,0x19ecb5u,0x19ecc2u,0x19ecd7u,0x19ece3u,0x19eceeu,0x19ecfau,0x19ed1fu,0x19ed94u,0x19eda0u,0x19edadu,0x19edf2u,
  0x19ee32u,0x19ee8au,0x19ee03u,0x19ee4au,0x19ee5bu,0x19eea2u,0x19eeb3u,0x19eec1u,0x19eee0u,0x19eeebu,0x19eefeu,0x19ef14u,0x19ef3cu,0x19ef4cu,0x19ef62u,0x19ef8au,
  0x19efa7u,0x19efb4u,0x19efd6u,0x19efe9u,0x19eff6u,0x19f018u,0x19f02au,0x19f04fu,0x19f065u,0x19f117u,0x19f51bu,0x19f513u,0x19f50fu,0x19f517u,0x19f50bu,0x19f507u,
  0x19f500u,0x19f445u,0x19f43du,0x19f441u,0x19f439u,0x19f435u,0x19f431u,0x19f42du,0x19f429u,0x19f425u,0x19f421u,0x19f41du,0x19f419u,0x19f415u,0x19f40eu,0x19f7fcu,
  0x19f7f8u,0x19f860u,0x19f85cu,0x19f858u,0x19f854u,0x19f850u,0x19f84cu,0x19f848u,0x19f828u,0x19f82cu,0x19f830u,0x19f834u,0x19f838u,0x19f83cu,0x19f840u,0x19f844u,
  0x19f824u,0x19f820u,0x19f81cu,0x19f818u,0x19f814u,0x19f810u,0x19f80cu,0x19f808u,0x19f804u,0x19f800u,0x19fbcfu,0x19fbf2u,0x19fb8cu,0x19fbafu,0x19fb81u,0x19fba4u,
  0x19fbc4u,0x19fbe7u,0x19fb66u,0x19fb62u,0x19fb5eu,0x19fb5au,0x19fb56u,0x19fb52u,0x19fb4eu,0x19fb2eu,0x19fb32u,0x19fb36u,0x19fb3au,0x19fb3eu,0x19fb42u,0x19fb46u,
  0x19fb4au,0x19fb2au,0x19fb26u,0x19fb22u,0x19fb1eu,0x19fb1au,0x19fb16u,0x19fb12u,0x19fb0eu,0x19fb0au,0x19fb06u,0x19fb02u,0x19fafeu,0x19fa27u,0x19fa4fu,0x19fa77u,
  0x19fa9fu,0x19fd4fu,0x19fd72u,0x19fd0cu,0x19fd2fu,0x19fd01u,0x19fd24u,0x19fd44u,0x19fd67u,0x19fdd2u,0x19fc4au,0x19fc9eu,0x19fcceu,0x19fddeu,0x19fc3eu,0x19fc92u,
  0x19fcc2u,0x19fc2cu,0x19fc7cu,0x19fdc0u,0x19feffu,0x19ff22u,0x19febcu,0x19fedfu,0x19feb1u,0x19fed4u,0x19fef4u,0x19ff17u,0x19ff7fu,0x19ffe3u,0x19fe42u,0x19fe7eu,
  0x19ff8bu,0x19ffefu,0x19fe36u,0x19fe72u,0x19fe20u,0x19ff6du,0x19ffcdu,0x1a01e9u,0x1a01deu,0x1a010cu,0x1a015cu,0x1a00afu,0x1a00d2u,0x1a006cu,0x1a008fu,0x1a0061u,
  0x1a0084u,0x1a00a4u,0x1a00c7u,0x1a011eu,0x1a0172u,0x1a01a2u,0x1a002eu,0x1a012au,0x1a017eu,0x1a01aeu,0x1a0022u,0x1a03b4u,0x1a03deu,0x1a0363u,0x1a038du,0x1a029au,
  0x1a02eeu,0x1a031eu,0x1a027cu,0x1a02ccu,0x1a034fu,0x1a0379u,0x1a03a0u,0x1a03cau,0x1a022du,0x1a0250u,0x1a020cu,0x1a0201u,0x1a0222u,0x1a0245u,0x1a028eu,0x1a02e2u,
  0x1a0312u,0x1a05fdu,0x1a05edu,0x1a05cdu,0x1a05bdu,0x1a059du,0x1a058du,0x1a056du,0x1a055du,0x1a0441u,0x1a0495u,0x1a04d5u,0x1a041cu,0x1a042cu,0x1a046cu,0x1a0480u,
  0x1a04c0u,0x1a04f7u,0x1a050au,0x1a051du,0x1a0530u,0x1a07b1u,0x1a06f1u,0x1a0631u,0x1a05fdu,0x1a09efu,0x1a09ebu,0x1a09e7u,0x1a09e3u,0x1a09dfu,0x1a09d8u,0x1a09adu,
  0x1a09a1u,0x1a0995u,0x1a09b9u,0x1a0931u,0x1a08a8u,0x1a0874u,0x1a0888u,0x1a0890u,0x1a0870u,0x1a0878u,0x1a0880u,0x1a0894u,0x1a08a0u,0x1a086cu,0x1a087cu,0x1a0884u,
  0x1a088cu,0x1a0898u,0x1a089cu,0x1a08a4u,0x1a0868u,0x1a0861u,0x1a083fu,0x1a0832u,0x1a081du,0x1a097au,0x1a0bf5u,0x1a0be9u,0x1a0bddu,0x1a0bd1u,0x1a0bc5u,0x1a0bb9u,
  0x1a0badu,0x1a0ba1u,0x1a0b95u,0x1a0affu,0x1a0afbu,0x1a0af7u,0x1a0af3u,0x1a0aefu,0x1a0aebu,0x1a0ae7u,0x1a0ae0u,0x1a0ac1u,0x1a0ab5u,0x1a0aa9u,0x1a0a9du,0x1a0a91u,
  0x1a0a85u,0x1a0a6au,0x1a0b7au,0x1a0dfau,0x1a0d5fu,0x1a0d5bu,0x1a0d57u,0x1a0d53u,0x1a0d4fu,0x1a0d4bu,0x1a0d47u,0x1a0d43u,0x1a0d3fu,0x1a0d3bu,0x1a0d37u,0x1a0d33u,
  0x1a0d2fu,0x1a0d2bu,0x1a0d27u,0x1a0d23u,0x1a0d1fu,0x1a0d1bu,0x1a0d17u,0x1a0d13u,0x1a0d0fu,0x1a0d0bu,0x1a0d07u,0x1a0d03u,0x1a0cffu,0x1a0cfbu,0x1a0cf7u,0x1a0cf3u,
  0x1a0cecu,0x1a0ccdu,0x1a0cc1u,0x1a0cb5u,0x1a0ca9u,0x1a0c9du,0x1a0c91u,0x1a0c85u,0x1a0c79u,0x1a0c6du,0x1a0c61u,0x1a0c55u,0x1a0c49u,0x1a0c3du,0x1a0c31u,0x1a0c25u,
  0x1a0c19u,0x1a0c0du,0x1a0c01u,0x1a0fafu,0x1a0fabu,0x1a0fa7u,0x1a0fa3u,0x1a0f9fu,0x1a0f98u,0x1a0f6du,0x1a0f61u,0x1a0f55u,0x1a0f79u,0x1a0f1bu,0x1a0f3au,0x1a0e67u,
  0x1a0e5fu,0x1a0e63u,0x1a0e5bu,0x1a0e57u,0x1a0e2du,0x1a0e21u,0x1a0e15u,0x1a0e39u,0x1a11f5u,0x1a11e9u,0x1a11ddu,0x1a11d1u,0x1a11c5u,0x1a11b9u,0x1a11adu,0x1a11a1u,
  0x1a1195u,0x1a10dfu,0x1a10dbu,0x1a10d7u,0x1a10d3u,0x1a10cfu,0x1a10cbu,0x1a10c7u,0x1a10c0u,0x1a10a1u,0x1a1095u,0x1a1089u,0x1a107du,0x1a1071u,0x1a1065u,0x1a102bu,
  0x1a104au,0x1a115bu,0x1a117au,0x1a135fu,0x1a135bu,0x1a1357u,0x1a1353u,0x1a134fu,0x1a134bu,0x1a1347u,0x1a1343u,0x1a133fu,0x1a133bu,0x1a1337u,0x1a1333u,0x1a132fu,
  0x1a132bu,0x1a1327u,0x1a1323u,0x1a131fu,0x1a131bu,0x1a1317u,0x1a1313u,0x1a130fu,0x1a130bu,0x1a1307u,0x1a1303u,0x1a12ffu,0x1a12fbu,0x1a12f7u,0x1a12f3u,0x1a12ecu,
  0x1a12cdu,0x1a12c1u,0x1a12b5u,0x1a12a9u,0x1a129du,0x1a1291u,0x1a1285u,0x1a1279u,0x1a126du,0x1a1261u,0x1a1255u,0x1a1249u,0x1a123du,0x1a1231u,0x1a1225u,0x1a1219u,
  0x1a120du,0x1a1201u,0x1a15fbu,0x1a15efu,0x1a14c7u,0x1a14bfu,0x1a14c3u,0x1a14bbu,0x1a14b7u,0x1a148du,0x1a1481u,0x1a1475u,0x1a1499u,0x1a143bu,0x1a145au,0x1a15b7u,
  0x1a15d4u,0x1a17c9u,0x1a17c5u,0x1a17c1u,0x1a17bdu,0x1a17b9u,0x1a17b5u,0x1a17b1u,0x1a17aau,0x1a178bu,0x1a177fu,0x1a1773u,0x1a1767u,0x1a175bu,0x1a174fu,0x1a1717u,
  0x1a1734u,0x1a16cfu,0x1a16c7u,0x1a16cbu,0x1a16c3u,0x1a16bcu,0x1a1649u,0x1a1645u,0x1a1641u,0x1a163du,0x1a1639u,0x1a1632u,0x1a1613u,0x1a1607u,0x1a19fbu,0x1a19efu,
  0x1a19e3u,0x1a19d7u,0x1a19cbu,0x1a19bfu,0x1a19b3u,0x1a19a7u,0x1a199bu,0x1a198fu,0x1a1983u,0x1a1977u,0x1a196bu,0x1a195fu,0x1a1953u,0x1a1947u,0x1a193bu,0x1a192fu,
  0x1a1923u,0x1a1917u,0x1a190bu,0x1a18ffu,0x1a18f3u,0x1a18e7u,0x1a18dbu,0x1a18cfu,0x1a1897u,0x1a18b4u,0x1a184du,0x1a1845u,0x1a1849u,0x1a1841u,0x1a183au,0x1a1be7u,
  0x1a1bdbu,0x1a1bcfu,0x1a1bf3u,0x1a1b97u,0x1a1bb4u,0x1a1b43u,0x1a1b37u,0x1a1b3bu,0x1a1b3fu,0x1a1b33u,0x1a1b2cu,0x1a1a99u,0x1a1a95u,0x1a1a91u,0x1a1a8du,0x1a1a89u,
  0x1a1a85u,0x1a1a81u,0x1a1a7du,0x1a1a79u,0x1a1a75u,0x1a1a71u,0x1a1a6du,0x1a1a69u,0x1a1a65u,0x1a1a61u,0x1a1a5du,0x1a1a59u,0x1a1a55u,0x1a1a51u,0x1a1a4du,0x1a1a49u,
  0x1a1a45u,0x1a1a41u,0x1a1a3du,0x1a1a39u,0x1a1a35u,0x1a1a31u,0x1a1a2du,0x1a1a26u,0x1a1a07u,0x1a1cebu,0x1a1cfdu,0x1a1d0fu,0x1a1d21u,0x1a1d3du,0x1a1d8bu,0x1a1d9du,
  0x1a1dafu,0x1a1dc1u,0x1a1dd3u,0x1a1de5u,0x1a1df6u,0x1a1c9eu,0x1a1c92u,0x1a1c96u,0x1a1c9au,0x1a1c8eu,0x1a1c87u,0x1a1c21u,0x1a1c19u,0x1a1c1du,0x1a1c15u,0x1a1c11u,
  0x1a1e07u,0x1a1e18u,0x1a1e29u,0x1a1e3du,0x1a1e7du,0x1a1e9du,0x1a1eb2u,0x1a1ec7u,0x1a1edcu,0x1a1ef1u,0x1a1f1au,0x1a1fe9u,0x1a204du,0x1a2072u,0x1a2334u,0x1a2349u,
  0x1a235eu,0x1a2373u,0x1a2388u,0x1a23b1u,0x1a2485u,0x1a24e9u,0x1a250eu,0x1a27fdu,0x1a27fdu,0x1a281du,0x1a2832u,0x1a2847u,0x1a2870u,0x1a28e7u,0x1a294du,0x1a29c1u,
  0x1a29d5u,0x1a29fbu,0x1a2a0fu,0x1a2a22u,0x1a2a41u,0x1a2a5bu,0x1a2a77u,0x1a2abau,0x1a2aceu,0x1a2af4u,0x1a2b08u,0x1a2b1bu,0x1a2b37u,0x1a2b51u,0x1a2b6du,0x1a2ba5u,
  0x1a2bbau,0x1a2bcfu,0x1a2bf8u,0x1a2c6fu,0x1a2cd9u,0x1a2d51u,0x1a2d65u,0x1a2d8bu,0x1a2d9fu,0x1a2db2u,0x1a2dceu,0x1a2de8u,0x1a2e04u,0x1a2e47u,0x1a2e5bu,0x1a2e81u,
  0x1a2e95u,0x1a2ea8u,0x1a2ec4u,0x1a2edeu,0x1a2efau,0x1a2f3du,0x1a2f54u,0x1a2f66u,0x1a2f83u,0x1a2fadu,0x1a2fc4u,0x1a2fd6u,0x1a2ff3u,0x1a301du,0x1a3034u,0x1a3046u,
  0x1a3063u,0x1a308du,0x1a30a4u,0x1a30b6u,0x1a30d3u,0x1a30fcu,0x1a3137u,0x1a3151u,0x1a3168u,0x1a3182u,0x1a318fu,0x1a319fu,0x1a31abu,0x1a31bbu,0x1a31c6u,0x1a31d6u,
  0x1a31e1u,0x1a31fbu,0x1a3219u,0x1a3234u,0x1a3394u,0x1a3209u,0x1a3226u,0x1a323au,0x1a3255u,0x1a3261u,0x1a327bu,0x1a3288u,0x1a3293u,0x1a32a9u,0x1a32b7u,0x1a32dau,
  0x1a32f4u,0x1a3301u,0x1a330cu,0x1a3326u,0x1a3333u,0x1a333eu,0x1a3358u,0x1a336eu,0x1a3384u,0x1a339au,0x1a33afu,0x1a33bfu,0x1a33cau,0x1a33dau,0x1a33eau,0x1a33fau,
  0x1a35a0u,0x1a35e9u,0x1a3529u,0x1a3563u,0x1a35c7u,0x1a3405u,0x1a3411u,0x1a3422u,0x1a342eu,0x1a3439u,0x1a3445u,0x1a3451u,0x1a346bu,0x1a3478u,0x1a3490u,0x1a34a1u,
  0x1a34adu,0x1a34cdu,0x1a34d9u,0x1a34e4u,0x1a34f2u,0x1a34fdu,0x1a3511u,0x1a3537u,0x1a354bu,0x1a356bu,0x1a3576u,0x1a358au,0x1a35a6u,0x1a35b6u,0x1a35cfu,0x1a35dau,
  0x1a35efu,0x1a35ffu,0x1a377du,0x1a3706u,0x1a3740u,0x1a35ffu,0x1a360bu,0x1a3616u,0x1a3622u,0x1a362eu,0x1a3648u,0x1a3655u,0x1a366du,0x1a367eu,0x1a368au,0x1a36aau,
  0x1a36b6u,0x1a36c1u,0x1a36cfu,0x1a36dau,0x1a36eeu,0x1a3714u,0x1a3728u,0x1a3748u,0x1a3753u,0x1a3767u,0x1a3783u,0x1a3793u,0x1a379fu,0x1a37aau,0x1a37b6u,0x1a37c7u,
  0x1a37d3u,0x1a37deu,0x1a37eau,0x1a37f6u,0x1a3994u,0x1a3810u,0x1a381du,0x1a3835u,0x1a3846u,0x1a3852u,0x1a385du,0x1a3869u,0x1a3875u,0x1a388du,0x1a38dau,0x1a38f4u,
  0x1a3901u,0x1a390cu,0x1a3926u,0x1a3933u,0x1a393eu,0x1a3958u,0x1a396eu,0x1a3984u,0x1a399au,0x1a39afu,0x1a39bfu,0x1a39cau,0x1a39dau,0x1a39eau,0x1a39fau,0x1a3ba0u,
  0x1a3be9u,0x1a3b29u,0x1a3b63u,0x1a3bc7u,0x1a3a05u,0x1a3a11u,0x1a3a22u,0x1a3a2eu,0x1a3a39u,0x1a3a45u,0x1a3a51u,0x1a3a6bu,0x1a3a78u,0x1a3a90u,0x1a3aa1u,0x1a3aadu,
  0x1a3acdu,0x1a3ad9u,0x1a3ae4u,0x1a3af2u,0x1a3afdu,0x1a3b11u,0x1a3b37u,0x1a3b4bu,0x1a3b6bu,0x1a3b76u,0x1a3b8au,0x1a3ba6u,0x1a3bb6u,0x1a3bcfu,0x1a3bdau,0x1a3befu,
  0x1a3bffu,0x1a3d7du,0x1a3d06u,0x1a3d40u,0x1a3bffu,0x1a3c0bu,0x1a3c16u,0x1a3c22u,0x1a3c2eu,0x1a3c48u,0x1a3c55u,0x1a3c6du,0x1a3c7eu,0x1a3c8au,0x1a3caau,0x1a3cb6u,
  0x1a3cc1u,0x1a3ccfu,0x1a3cdau,0x1a3ceeu,0x1a3d14u,0x1a3d28u,0x1a3d48u,0x1a3d53u,0x1a3d67u,0x1a3d83u,0x1a3d93u,0x1a3d9fu,0x1a3daau,0x1a3db6u,0x1a3dc7u,0x1a3dd3u,
  0x1a3ddeu,0x1a3deau,0x1a3df6u,0x1a3ef1u,0x1a3e10u,0x1a3e1du,0x1a3e35u,0x1a3e46u,0x1a3e52u,0x1a3e5du,0x1a3e69u,0x1a3e75u,0x1a3e8du,0x1a3ee0u,0x1a3ef7u,0x1a3f02u,
  0x1a3f7eu,0x1a3f9cu,0x1a3fa9u,0x1a3fc8u,0x1a3fd5u,0x1a4108u,0x1a4390u,0x1a431cu,0x1a439cu,0x1a4310u,0x1a428eu,0x1a4279u,0x1a451eu,0x1a45c7u,0x1a45d3u,0x1a45deu,
  0x1a45eau,0x1a45f5u,0x1a449cu,0x1a4490u,0x1a441cu,0x1a4410u,0x1a4601u,0x1a460cu,0x1a4618u,0x1a4623u,0x1a462fu,0x1a463au,0x1a4646u,0x1a4651u,0x1a465du,0x1a4668u,
  0x1a4674u,0x1a4697u,0x1a46b8u,0x1a46d5u,0x1a46f2u,0x1a470fu,0x1a472cu,0x1a4749u,0x1a4766u,0x1a4783u,0x1a47a0u,0x1a47bdu,0x1a47dau,0x1a47f7u,0x1a4923u,0x1a48f0u,
  0x1a48bdu,0x1a488du,0x1a4939u,0x1a4814u,0x1a4831u,0x1a484eu,0x1a486bu,0x1a48a7u,0x1a48b3u,0x1a48dau,0x1a48e6u,0x1a490du,0x1a4919u,0x1a4958u,0x1a4973u,0x1a4990u,
  0x1a49adu,0x1a49e7u,0x1a49f3u,0x1a49ffu,0x1a49ffu,0x1a4a0bu,0x1a4a17u,0x1a4a23u,0x1a4a2fu,0x1a4a3bu,0x1a4a47u,0x1a4a53u,0x1a4a5fu,0x1a4a6bu,0x1a4a77u,0x1a4a83u,
  0x1a4a8fu,0x1a4a9bu,0x1a4aa7u,0x1a4ab3u,0x1a4abfu,0x1a4acbu,0x1a4ad7u,0x1a4ae3u,0x1a4aefu,0x1a4afbu,0x1a4b07u,0x1a4b13u,0x1a4b1fu,0x1a4b2bu,0x1a4b37u,0x1a4b43u,
  0x1a4b4fu,0x1a4b5bu,0x1a4b67u,0x1a4b73u,0x1a4b7fu,0x1a4b8bu,0x1a4b97u,0x1a4ba3u,0x1a4bafu,0x1a4bbbu,0x1a4bc7u,0x1a4bd3u,0x1a4bdfu,0x1a4bebu,0x1a4bf7u,0x1a4c03u,
  0x1a4c0fu,0x1a4c1bu,0x1a4c27u,0x1a4c33u,0x1a4c3fu,0x1a4c4bu,0x1a4c57u,0x1a4c63u,0x1a4c6fu,0x1a4c7bu,0x1a4c87u,0x1a4c93u,0x1a4c9fu,0x1a4cabu,0x1a4cb7u,0x1a4cc3u,
  0x1a4ccfu,0x1a4cdbu,0x1a4ce7u,0x1a4cf3u,0x1a4cffu,0x1a4d0bu,0x1a4d17u,0x1a4d23u,0x1a4d2fu,0x1a4d3bu,0x1a4d47u,0x1a4d53u,0x1a4d5fu,0x1a4d6bu,0x1a4d77u,0x1a4d83u,
  0x1a4d8fu,0x1a4d9bu,0x1a4da7u,0x1a4db3u,0x1a4dbfu,0x1a4dcbu,0x1a4dd7u,0x1a4de3u,0x1a4defu,0x1a4dfbu,0x1a4e07u,0x1a4e13u,0x1a4e1fu,0x1a4e2bu,0x1a4e37u,0x1a4e43u,
  0x1a4e4fu,0x1a4e5bu,0x1a4e67u,0x1a4e73u,0x1a4e7fu,0x1a4e8bu,0x1a4e97u,0x1a4ea3u,0x1a4eafu,0x1a4ebbu,0x1a4ec7u,0x1a4ed3u,0x1a4edfu,0x1a4eebu,0x1a4ef7u,0x1a4f03u,
  0x1a4f0fu,0x1a4f1bu,0x1a4f27u,0x1a4f33u,0x1a4f3fu,0x1a4f4bu,0x1a4f57u,0x1a4f63u,0x1a4f6fu,0x1a4f7bu,0x1a4f87u,0x1a4f93u,0x1a4f9fu,0x1a4fabu,0x1a4fb7u,0x1a4fc3u,
  0x1a4fd1u,0x1a4fddu,0x1a4febu,0x1a4ff7u,0x1a51f6u,0x1a5005u,0x1a5011u,0x1a501fu,0x1a502bu,0x1a5039u,0x1a5045u,0x1a5053u,0x1a505fu,0x1a506du,0x1a5079u,0x1a5087u,
  0x1a5093u,0x1a509fu,0x1a50abu,0x1a50b7u,0x1a50c3u,0x1a50cfu,0x1a50dbu,0x1a50e7u,0x1a50f3u,0x1a50ffu,0x1a510bu,0x1a5117u,0x1a5123u,0x1a512fu,0x1a513bu,0x1a5147u,
  0x1a5153u,0x1a515fu,0x1a516bu,0x1a5177u,0x1a5183u,0x1a5223u,0x1a5240u,0x1a525du,0x1a532eu,0x1a533fu,0x1a5367u,0x1a5373u,0x1a537fu,0x1a538bu,0x1a5397u,0x1a53a3u,
  0x1a53c7u,0x1a53d3u,0x1a53dfu,0x1a53ebu,0x1a53f7u,0x1a5403u,0x1a540fu,0x1a541bu,0x1a5427u,0x1a5433u,0x1a543fu,0x1a544bu,0x1a5457u,0x1a5463u,0x1a546fu,0x1a547bu,
  0x1a5487u,0x1a5493u,0x1a549fu,0x1a54abu,0x1a54b7u,0x1a54c3u,0x1a54cfu,0x1a54dbu,0x1a54e7u,0x1a54f3u,0x1a54ffu,0x1a550bu,0x1a5517u,0x1a5523u,0x1a552fu,0x1a553bu,
  0x1a5547u,0x1a5553u,0x1a555fu,0x1a556bu,0x1a5577u,0x1a5583u,0x1a558fu,0x1a559bu,0x1a55a7u,0x1a55b3u,0x1a55bfu,0x1a55cbu,0x1a55d7u,0x1a55e3u,0x1a55efu,0x1a55fbu,
  0x1a5607u,0x1a5613u,0x1a561fu,0x1a562bu,0x1a5637u,0x1a5643u,0x1a564fu,0x1a565bu,0x1a5667u,0x1a5673u,0x1a567fu,0x1a568bu,0x1a5697u,0x1a56a3u,0x1a56afu,0x1a56bbu,
  0x1a56c7u,0x1a56d3u,0x1a56dfu,0x1a56ebu,0x1a56f7u,0x1a5703u,0x1a570fu,0x1a571bu,0x1a5727u,0x1a5733u,0x1a573fu,0x1a574bu,0x1a5757u,0x1a5763u,0x1a576fu,0x1a577bu,
  0x1a5787u,0x1a5793u,0x1a579fu,0x1a57abu,0x1a57b7u,0x1a57c3u,0x1a57cfu,0x1a57dbu,0x1a57e7u,0x1a57f3u,0x1a57ffu,0x1a57ffu,0x1a580bu,0x1a5817u,0x1a5823u,0x1a582fu,
  0x1a583bu,0x1a5847u,0x1a5853u,0x1a585fu,0x1a586bu,0x1a5877u,0x1a5883u,0x1a588fu,0x1a589bu,0x1a58a7u,0x1a58b3u,0x1a58bfu,0x1a58cbu,0x1a58d7u,0x1a58e3u,0x1a58efu,
  0x1a58fbu,0x1a5907u,0x1a5913u,0x1a591fu,0x1a592bu,0x1a5937u,0x1a5943u,0x1a594fu,0x1a595bu,0x1a5967u,0x1a5973u,0x1a597fu,0x1a598bu,0x1a5997u,0x1a59a3u,0x1a59afu,
  0x1a59bbu,0x1a59c7u,0x1a59d3u,0x1a59dfu,0x1a59ebu,0x1a59f7u,0x1a5a03u,0x1a5a0fu,0x1a5a1bu,0x1a5a37u,0x1a5a43u,0x1a5a4fu,0x1a5a5bu,0x1a5a67u,0x1a5a73u,0x1a5a7fu,
  0x1a5a8bu,0x1a5a97u,0x1a5aa3u,0x1a5aafu,0x1a5abbu,0x1a5ac7u,0x1a5ad3u,0x1a5adfu,0x1a5aebu,0x1a5af7u,0x1a5b03u,0x1a5b0fu,0x1a5b1bu,0x1a5b27u,0x1a5b33u,0x1a5b3fu,
  0x1a5b4bu,0x1a5b57u,0x1a5b63u,0x1a5b6fu,0x1a5b7bu,0x1a5b87u,0x1a5b93u,0x1a5b9fu,0x1a5babu,0x1a5bb7u,0x1a5bc3u,0x1a5bcfu,0x1a5bdbu,0x1a5be7u,0x1a5bf3u,0x1a5bffu,
  0x1a5bffu,0x1a5c0bu,0x1a5c17u,0x1a5c23u,0x1a5c2fu,0x1a5c3bu,0x1a5c47u,0x1a5c53u,0x1a5c5fu,0x1a5c6bu,0x1a5c77u,0x1a5c83u,0x1a5c8fu,0x1a5c9bu,0x1a5ca7u,0x1a5cb3u,
  0x1a5cbfu,0x1a5ccbu,0x1a5cd7u,0x1a5ce3u,0x1a5cefu,0x1a5cfbu,0x1a5d07u,0x1a5d13u,0x1a5d1fu,0x1a5d2bu,0x1a5d37u,0x1a5d43u,0x1a5d4fu,0x1a5d5bu,0x1a5d67u,0x1a5d73u,
  0x1a5d7fu,0x1a5d8bu,0x1a5d97u,0x1a5da3u,0x1a5dafu,0x1a5dbbu,0x1a5dc7u,0x1a5dd3u,0x1a5ddfu,0x1a5debu,0x1a5df7u,0x1a5e03u,0x1a5e0fu,0x1a5e1bu,0x1a5e27u,0x1a5e33u,
  0x1a5e3fu,0x1a5e4bu,0x1a5e57u,0x1a5e63u,0x1a5e6fu,0x1a5e7bu,0x1a5e87u,0x1a5e93u,0x1a5e9fu,0x1a5eabu,0x1a5eb7u,0x1a5ec3u,0x1a5ecfu,0x1a5edbu,0x1a5ee7u,0x1a5ef3u,
  0x1a5effu,0x1a5f0bu,0x1a5f17u,0x1a5f23u,0x1a5f2fu,0x1a5f3bu,0x1a5f47u,0x1a5f53u,0x1a5f5fu,0x1a5f6bu,0x1a5f77u,0x1a5f83u,0x1a5f8fu,0x1a5f9bu,0x1a5fa7u,0x1a5fb3u,
  0x1a5fbfu,0x1a5fcbu,0x1a5fd7u,0x1a5fe3u,0x1a5fefu,0x1a5ffbu,0x1a60d8u,0x1a60d0u,0x1a6007u,0x1a6013u,0x1a601fu,0x1a602bu,0x1a6037u,0x1a6043u,0x1a604fu,0x1a605bu,
  0x1a6067u,0x1a6073u,0x1a607fu,0x1a608bu,0x1a6097u,0x1a60a3u,0x1a60e0u,0x1a6145u,0x1a616eu,0x1a617bu,0x1a61abu,0x1a61b8u,0x1a62dbu,0x1a62e7u,0x1a62f4u,0x1a6306u,
  0x1a6313u,0x1a6326u,0x1a6333u,0x1a6343u,0x1a639fu,0x1a63beu,0x1a63ddu,0x1a63fcu,0x1a6247u,0x1a6266u,0x1a626bu,0x1a655du,0x1a6559u,0x1a6555u,0x1a6551u,0x1a654du,
  0x1a6549u,0x1a6545u,0x1a6541u,0x1a653du,0x1a6539u,0x1a6535u,0x1a6531u,0x1a652du,0x1a641bu,0x1a643au,0x1a6459u,0x1a6478u,0x1a6497u,0x1a64b6u,0x1a64d5u,0x1a64f4u,
  0x1a657au,0x1a659cu,0x1a65aau,0x1a65cbu,0x1a65e1u,0x1a65edu,0x1a65fcu,0x1a660du,0x1a6652u,0x1a6672u,0x1a669cu,0x1a66c1u,0x1a66e1u,0x1a6706u,0x1a6721u,0x1a673cu,
  0x1a6751u,0x1a6776u,0x1a6790u,0x1a67b7u,0x1a67c7u,0x1a67e1u,0x1a681au,0x1a6829u,0x1a6869u,0x1a6887u,0x1a6896u,0x1a68ccu,0x1a68e7u,0x1a68fcu,0x1a6921u,0x1a6967u,
  0x1a6975u,0x1a6983u,0x1a6991u,0x1a69b7u,0x1a69fau,0x1a6bf4u,0x1a6beeu,0x1a6be5u,0x1a6a44u,0x1a6a5du,0x1a6a14u,0x1a6a34u,0x1a6a4du,0x1a6a70u,0x1a6a8fu,0x1a6aaeu,
  0x1a6ad0u,0x1a6af0u,0x1a6b0du,0x1a6dfeu,0x1a6df5u,0x1a6ddcu,0x1a6dc2u,0x1a6dd5u,0x1a6d9fu,0x1a6d95u,0x1a6d8au,0x1a6d7fu,0x1a6d74u,0x1a6d69u,0x1a6d5eu,0x1a6d53u,
  0x1a6d42u,0x1a6d2du,0x1a6d18u,0x1a6d03u,0x1a6c63u,0x1a6c58u,0x1a6c4du,0x1a6c42u,0x1a6c37u,0x1a6ef5u,0x1a6ee5u,0x1a6ea9u,0x1a6ea0u,0x1a6e7au,0x1a6e19u,0x1a6dfeu,
  0x1a6e10u,0x1a71fcu,0x1a71f7u,0x1a711du,0x1a7117u,0x1a70ecu,0x1a70dcu,0x1a70f7u,0x1a7143u,0x1a70d3u,0x1a70a5u,0x1a70a0u,0x1a7092u,0x1a70b0u,0x1a708bu,0x1a70ccu,
  0x1a7082u,0x1a70c4u,0x1a707cu,0x1a70beu,0x1a7077u,0x1a70b9u,0x1a7066u,0x1a71e6u,0x1a7060u,0x1a7149u,0x1a71e0u,0x1a7058u,0x1a71d8u,0x1a7047u,0x1a71c7u,0x1a7042u,
  0x1a7105u,0x1a71c2u,0x1a703du,0x1a7183u,0x1a71bdu,0x1a702au,0x1a71aau,0x1a73efu,0x1a73e3u,0x1a7355u,0x1a7350u,0x1a7347u,0x1a7385u,0x1a7313u,0x1a72d9u,0x1a72a5u,
  0x1a729fu,0x1a728du,0x1a7274u,0x1a725cu,0x1a727fu,0x1a72d3u,0x1a7253u,0x1a723eu,0x1a7239u,0x1a7225u,0x1a7220u,0x1a7212u,0x1a7230u,0x1a720bu,0x1a724cu,0x1a7202u,
  0x1a7244u,0x1a75fcu,0x1a75ddu,0x1a75d5u,0x1a75a3u,0x1a7565u,0x1a7536u,0x1a752fu,0x1a753du,0x1a7525u,0x1a7551u,0x1a7560u,0x1a74bau,0x1a74cau,0x1a74dau,0x1a74eau,
  0x1a74fau,0x1a750au,0x1a74aau,0x1a7474u,0x1a7503u,0x1a7464u,0x1a74f3u,0x1a7454u,0x1a74e3u,0x1a7444u,0x1a74d3u,0x1a7434u,0x1a74c3u,0x1a742bu,0x1a743bu,0x1a744bu,
  0x1a745bu,0x1a746bu,0x1a747bu,0x1a7424u,0x1a74b3u,0x1a741bu,0x1a7400u,0x1a748fu,0x1a757fu,0x1a75bbu,0x1a7790u,0x1a77a0u,0x1a77b0u,0x1a77c0u,0x1a77d0u,0x1a77e0u,
  0x1a7780u,0x1a774au,0x1a77d9u,0x1a773au,0x1a77c9u,0x1a772au,0x1a77b9u,0x1a771au,0x1a77a9u,0x1a770au,0x1a7799u,0x1a7701u,0x1a7711u,0x1a7721u,0x1a7731u,0x1a7741u,
  0x1a7751u,0x1a76fau,0x1a7789u,0x1a76f1u,0x1a76c5u,0x1a76b7u,0x1a766bu,0x1a7675u,0x1a77fbu,0x1a7637u,0x1a764cu,0x1a765bu,0x1a76d6u,0x1a7765u,0x1a7604u,0x1a78a1u,
  0x1a7866u,0x1a788cu,0x1a782cu,0x1a7827u,0x1a7839u,0x1a780cu,0x1a7805u,0x1a7813u,0x1a7bcfu,0x1a7bc8u,0x1a7bd6u,0x1a7b9cu,0x1a7b8cu,0x1a7b7cu,0x1a7b6cu,0x1a7b5cu,
  0x1a7b53u,0x1a7b63u,0x1a7b73u,0x1a7b83u,0x1a7b93u,0x1a7ba3u,0x1a7b4cu,0x1a7b43u,0x1a7b17u,0x1a7b0bu,0x1a7bfeu,0x1a7ab5u,0x1a7abfu,0x1a7bbeu,0x1a7beau,0x1a7bf9u,
  0x1a7a4eu,0x1a7a46u,0x1a7a27u,0x1a7a1fu,0x1a7a05u,0x1a7a81u,0x1a7a96u,0x1a7aa5u,0x1a7b28u,0x1a7de6u,0x1a7dd6u,0x1a7dc6u,0x1a7db6u,0x1a7da6u,0x1a7d9du,0x1a7dadu,
  0x1a7dbdu,0x1a7dcdu,0x1a7dddu,0x1a7dedu,0x1a7d96u,0x1a7d8du,0x1a7d61u,0x1a7d04u,0x1a7d0eu,0x1a7c9du,0x1a7c95u,0x1a7c76u,0x1a7c6eu,0x1a7c3cu,0x1a7c18u,0x1a7c54u,
  0x1a7cd0u,0x1a7ce5u,0x1a7cf4u,0x1a7d72u,0x1a7bfeu,0x1a7d53u,0x1a7eaeu,0x1a7e73u,0x1a7e99u,0x1a7e39u,0x1a7e19u,0x1a7e12u,0x1a7e20u,0x1a7e08u,0x1a7e34u,0x1a7e46u,
  0x1a81eeu,0x1a81f3u,0x1a81c2u,0x1a81c9u,0x1a81a2u,0x1a81a7u,0x1a8176u,0x1a817du,0x1a8156u,0x1a815bu,0x1a80c2u,0x1a80ccu,0x1a805bu,0x1a8053u,0x1a8034u,0x1a802cu,
  0x1a8012u,0x1a808eu,0x1a80a3u,0x1a80b2u,0x1a8318u,0x1a831fu,0x1a8340u,0x1a836bu,0x1a8312u,0x1a8309u,0x1a82c9u,0x1a82a5u,0x1a82afu,0x1a83e7u,0x1a83f1u,0x1a8298u,
  0x1a82b5u,0x1a82bfu,0x1a83c2u,0x1a83d3u,0x1a83dau,0x1a83f7u,0x1a8282u,0x1a83ceu,0x1a823au,0x1a823fu,0x1a820eu,0x1a8215u,0x1a8522u,0x1a84f4u,0x1a84eeu,0x1a84dfu,
  0x1a84d8u,0x1a84d1u,0x1a84cau,0x1a84c3u,0x1a84bcu,0x1a84b6u,0x1a8431u,0x1a8444u,0x1a8456u,0x1a8461u,0x1a846cu,0x1a8477u,0x1a8482u,0x1a848du,0x1a8498u,0x1a8528u,
  0x1a8538u,0x1a8576u,0x1a85b3u,0x1a85cdu,0x1a85f6u,0x1a8412u,0x1a84ffu,0x1a8401u,0x1a87d9u,0x1a87eau,0x1a8784u,0x1a8741u,0x1a874bu,0x1a87b7u,0x1a87c1u,0x1a872bu,
  0x1a8777u,0x1a86fau,0x1a86f2u,0x1a8700u,0x1a8734u,0x1a8751u,0x1a875bu,0x1a8765u,0x1a8771u,0x1a87aau,0x1a87c7u,0x1a87d1u,0x1a8693u,0x1a868eu,0x1a8688u,0x1a8680u,
  0x1a867bu,0x1a8675u,0x1a866bu,0x1a8660u,0x1a865bu,0x1a8656u,0x1a8665u,0x1a8610u,0x1a8645u,0x1a86c0u,0x1a89adu,0x1a891au,0x1a8912u,0x1a88ffu,0x1a88f4u,0x1a88eau,
  0x1a88dcu,0x1a89a0u,0x1a89a7u,0x1a89f5u,0x1a89fcu,0x1a88d6u,0x1a88b5u,0x1a897au,0x1a89cfu,0x1a88a2u,0x1a8874u,0x1a887eu,0x1a881eu,0x1a882du,0x1a8867u,0x1a8884u,
  0x1a888eu,0x1a8800u,0x1a8811u,0x1a8824u,0x1a8bffu,0x1a8bfau,0x1a8be2u,0x1a8bddu,0x1a8bd6u,0x1a8b69u,0x1a8b49u,0x1a8b53u,0x1a8afeu,0x1a8b07u,0x1a8b3cu,0x1a8b59u,
  0x1a8b63u,0x1a8ac2u,0x1a8ab8u,0x1a8a4au,0x1a8a51u,0x1a8b9cu,0x1a8bbau,0x1a8bedu,0x1a8a24u,0x1a8aaau,0x1a8b7du,0x1a8a02u,0x1a8a57u,0x1a8df8u,0x1a8d99u,0x1a8d8eu,
  0x1a8d9fu,0x1a8db0u,0x1a8debu,0x1a8cfau,0x1a8ce6u,0x1a8d28u,0x1a8cb2u,0x1a8cadu,0x1a8ca7u,0x1a8c9fu,0x1a8c9au,0x1a8c94u,0x1a8c45u,0x1a8c5cu,0x1a8c73u,0x1a8c8au,
  0x1a8c3au,0x1a8c51u,0x1a8c68u,0x1a8c7fu,0x1a8c35u,0x1a8c4cu,0x1a8c63u,0x1a8c7au,0x1a8c2eu,0x1a8c1bu,0x1a8c3fu,0x1a8c56u,0x1a8c6du,0x1a8c84u,0x1a8c0au,0x1a8ce0u,
  0x1a8d22u,0x1a8d5fu,0x1a8bffu,0x1a8ff8u,0x1a8fedu,0x1a8fe8u,0x1a8fffu,0x1a8fe1u,0x1a8fceu,0x1a8ff2u,0x1a8fb7u,0x1a8facu,0x1a8f9fu,0x1a8fbdu,0x1a8f99u,0x1a8f8eu,
  0x1a8f87u,0x1a8e88u,0x1a8e3bu,0x1a8e8eu,0x1a8e93u,0x1a8f4cu,0x1a8f94u,0x1a8fb2u,0x1a8e1cu,0x1a8e67u,0x1a8f25u,0x1a8e08u,0x1a8e12u,0x1a8eb6u,0x1a8ef6u,0x1a8f13u,
  0x1a8f1du,0x1a8e02u,0x1a8f03u,0x1a8f0du,0x1a91f0u,0x1a91fbu,0x1a91a6u,0x1a9184u,0x1a918eu,0x1a9123u,0x1a9177u,0x1a9194u,0x1a919eu,0x1a90adu,0x1a9099u,0x1a90dbu,
  0x1a9093u,0x1a90d5u,0x1a9112u,0x1a91deu,0x1a9065u,0x1a9060u,0x1a905au,0x1a9052u,0x1a904du,0x1a9047u,0x1a900fu,0x1a9026u,0x1a903du,0x1a9009u,0x1a9020u,0x1a9037u,
  0x1a9004u,0x1a901bu,0x1a9032u,0x1a8fffu,0x1a9016u,0x1a902du,0x1a92edu,0x1a93a6u,0x1a92c8u,0x1a92d2u,0x1a9381u,0x1a938bu,0x1a927au,0x1a9284u,0x1a92bbu,0x1a92d8u,
  0x1a92e2u,0x1a931eu,0x1a9328u,0x1a9374u,0x1a9391u,0x1a939bu,0x1a93d6u,0x1a93dfu,0x1a9236u,0x1a9241u,0x1a9200u,0x1a9246u,0x1a9313u,0x1a93ccu,0x1a94a4u,0x1a9487u,
  0x1a94c8u,0x1a958au,0x1a945cu,0x1a955bu,0x1a943au,0x1a9444u,0x1a9539u,0x1a9543u,0x1a95e1u,0x1a95ebu,0x1a942du,0x1a944au,0x1a9454u,0x1a94deu,0x1a94efu,0x1a952cu,
  0x1a9549u,0x1a9553u,0x1a9598u,0x1a959fu,0x1a95d4u,0x1a95f1u,0x1a95fbu,0x1a97deu,0x1a97e9u,0x1a97c6u,0x1a96d2u,0x1a969du,0x1a96a7u,0x1a9766u,0x1a9770u,0x1a9640u,
  0x1a9647u,0x1a9690u,0x1a96adu,0x1a96b7u,0x1a9703u,0x1a970au,0x1a9759u,0x1a9776u,0x1a9780u,0x1a9632u,0x1a96eau,0x1a97b6u,0x1a97eeu,0x1a9603u,0x1a96c2u,0x1a978bu,
  0x1a99c0u,0x1a99b7u,0x1a9991u,0x1a9988u,0x1a9977u,0x1a9998u,0x1a9970u,0x1a99b0u,0x1a9967u,0x1a99a8u,0x1a9950u,0x1a9943u,0x1a9938u,0x1a9926u,0x1a9921u,0x1a9914u,
  0x1a992fu,0x1a98c9u,0x1a98bau,0x1a985fu,0x1a9836u,0x1a9859u,0x1a9884u,0x1a98abu,0x1a9830u,0x1a983eu,0x1a987eu,0x1a988cu,0x1a9b6fu,0x1a9b67u,0x1a9b11u,0x1a9b1eu,
  0x1a9b31u,0x1a9b44u,0x1a9bc2u,0x1a9bdeu,0x1a9bfdu,0x1a9b0bu,0x1a9aecu,0x1a9ad3u,0x1a9ac5u,0x1a9abfu,0x1a9ab9u,0x1a9aa5u,0x1a9a74u,0x1a9a7eu,0x1a9a67u,0x1a9a84u,
  0x1a9a8eu,0x1a9df9u,0x1a9de7u,0x1a9de1u,0x1a9deeu,0x1a9d79u,0x1a9df3u,0x1a9d73u,0x1a9dcfu,0x1a9d22u,0x1a9d2au,0x1a9cc3u,0x1a9c7bu,0x1a9cdau,0x1a9c74u,0x1a9c69u,
  0x1a9c63u,0x1a9c34u,0x1a9c23u,0x1a9c0bu,0x1a9bfdu,0x1a9c4fu,0x1a9c9bu,0x1a9fd5u,0x1a9fcfu,0x1a9fa9u,0x1a9fa0u,0x1a9f8fu,0x1a9fb0u,0x1a9f88u,0x1a9fc8u,0x1a9f7fu,
  0x1a9fc0u,0x1a9f6du,0x1a9f59u,0x1a9f4du,0x1a9f3eu,0x1a9f31u,0x1a9ef5u,0x1a9e83u,0x1a9e8au,0x1a9e76u,0x1a9e47u,0x1a9e4cu,0x1a9e69u,0x1a9e2eu,0x1a9f44u,0x1a9e15u,
  0x1aa1f4u,0x1aa1e3u,0x1aa1d3u,0x1aa147u,0x1aa13fu,0x1aa0eau,0x1aa0f2u,0x1aa1c5u,0x1aa0cbu,0x1aa0a8u,0x1aa0b2u,0x1aa09bu,0x1aa0b8u,0x1aa0c2u,0x1aa086u,0x1aa078u,
  0x1aa072u,0x1aa06cu,0x1aa3f5u,0x1aa3efu,0x1aa3fcu,0x1aa387u,0x1aa381u,0x1aa3ddu,0x1aa332u,0x1aa302u,0x1aa2ddu,0x1aa2d4u,0x1aa2ccu,0x1aa258u,0x1aa23au,0x1aa20bu,
  0x1aa329u,0x1aa57eu,0x1aa554u,0x1aa5e8u,0x1aa535u,0x1aa5c9u,0x1aa511u,0x1aa51bu,0x1aa5a5u,0x1aa5afu,0x1aa504u,0x1aa521u,0x1aa52bu,0x1aa573u,0x1aa584u,0x1aa598u,
  0x1aa5b5u,0x1aa5bfu,0x1aa491u,0x1aa498u,0x1aa484u,0x1aa455u,0x1aa45au,0x1aa477u,0x1aa43cu,0x1aa423u,0x1aa407u,0x1aa401u,0x1aa71cu,0x1aa726u,0x1aa6a9u,0x1aa696u,
  0x1aa66cu,0x1aa6b1u,0x1aa6c5u,0x1aa6deu,0x1aa7eeu,0x1aa64du,0x1aa6f1u,0x1aa629u,0x1aa633u,0x1aa608u,0x1aa61cu,0x1aa639u,0x1aa643u,0x1aa68bu,0x1aa69cu,0x1aa9f8u,
  0x1aa9e3u,0x1aa9eau,0x1aa9ceu,0x1aa9d5u,0x1aa99eu,0x1aa91fu,0x1aa90du,0x1aa8edu,0x1aa8cbu,0x1aa8a6u,0x1aa896u,0x1aa800u,0x1aa80fu,0x1aa81bu,0x1aa827u,0x1aa833u,
  0x1aa83fu,0x1aa84bu,0x1aa857u,0x1aa863u,0x1aa8acu,0x1aa8deu,0x1aab85u,0x1aabacu,0x1aaaaeu,0x1aab91u,0x1aaaa8u,0x1aaab5u,0x1aaa37u,0x1aaa22u,0x1aaa5fu,0x1aaa90u,
  0x1aaaa1u,0x1aaaecu,0x1aab00u,0x1aab30u,0x1aab5cu,0x1aab7eu,0x1aabc8u,0x1aaa0du,0x1aaa51u,0x1aaa89u,0x1aaa9au,0x1aaae5u,0x1aaaf9u,0x1aab29u,0x1aab55u,0x1aab77u,
  0x1aabc1u,0x1aaa06u,0x1aaa3eu,0x1aade7u,0x1aaddau,0x1aadacu,0x1aada5u,0x1aad90u,0x1aad89u,0x1aad82u,0x1aac9du,0x1aac4du,0x1aac97u,0x1aaca9u,0x1aacb5u,0x1aacc1u,
  0x1aaccdu,0x1aacd9u,0x1aace5u,0x1aacf1u,0x1aacfdu,0x1aad09u,0x1aad15u,0x1aad21u,0x1aad2du,0x1aad39u,0x1aad45u,0x1aad51u,0x1aad5du,0x1aad69u,0x1aad75u,0x1aadf5u,
  0x1aac14u,0x1aac0du,0x1aae74u,0x1aaee4u,0x1aaf54u,0x1aafc4u,0x1aae6au,0x1aaedau,0x1aaf4au,0x1aafbau,0x1aae0du,0x1aae06u,0x1ab1edu,0x1ab1e7u,0x1ab1ccu,0x1ab1bfu,
  0x1ab184u,0x1ab17eu,0x1ab163u,0x1ab156u,0x1ab11bu,0x1ab115u,0x1ab0fau,0x1ab0edu,0x1ab0b1u,0x1ab0aau,0x1ab097u,0x1ab082u,0x1ab06au,0x1ab055u,0x1ab03eu,0x1ab063u,
  0x1ab090u,0x1ab034u,0x1ab05cu,0x1ab089u,0x1ab3bfu,0x1ab3b9u,0x1ab39eu,0x1ab2ccu,0x1ab2adu,0x1ab2efu,0x1ab315u,0x1ab33eu,0x1ab2a6u,0x1ab3fdu,0x1ab29fu,0x1ab2dau,
  0x1ab307u,0x1ab334u,0x1ab280u,0x1ab391u,0x1ab256u,0x1ab250u,0x1ab235u,0x1ab228u,0x1ab2f9u,0x1ab5e7u,0x1ab527u,0x1ab54au,0x1ab512u,0x1ab5c8u,0x1ab5ddu,0x1ab5fcu,
  0x1ab50bu,0x1ab505u,0x1ab4eau,0x1ab4ddu,0x1ab551u,0x1ab574u,0x1ab4a2u,0x1ab5b7u,0x1ab5cfu,0x1ab5eeu,0x1ab49bu,0x1ab495u,0x1ab47au,0x1ab46du,0x1ab543u,0x1ab566u,
  0x1ab432u,0x1ab5a3u,0x1ab42bu,0x1ab425u,0x1ab40au,0x1ab3fdu,0x1ab535u,0x1ab558u,0x1ab7dcu,0x1ab784u,0x1ab799u,0x1ab7ffu,0x1ab74bu,0x1ab7c2u,0x1ab730u,0x1ab75eu,
  0x1ab7a7u,0x1ab7d5u,0x1ab647u,0x1ab63du,0x1ab62du,0x1ab626u,0x1ab6b6u,0x1ab776u,0x1ab7f1u,0x1ab61cu,0x1ab615u,0x1ab6a5u,0x1ab76fu,0x1ab7eau,0x1ab608u,0x1ab737u,
  0x1ab601u,0x1ab85du,0x1ab846u,0x1ab80bu,0x1ab7ffu,0x1abb6au,0x1abb43u,0x1abb70u,0x1aba71u,0x1aba9du,0x1abaafu,0x1abac1u,0x1abad3u,0x1abae5u,0x1abb3bu,0x1abb60u,
  0x1abbb4u,0x1abbcau,0x1abbd8u,0x1abbf6u,0x1abc04u,0x1ac578u,0x1ac591u,0x1ac5a3u,0x1ac792u,0x1ac79fu,0x1ac666u,0x1ac686u,0x1ac6c9u,0x1ac6deu,0x1ac6efu,0x1ac714u,
  0x1ac724u,0x1ac749u,0x1ac789u,0x1ac7f8u,0x1ac83du,0x1ac852u,0x1ac87du,0x1ac8adu,0x1ac8bfu,0x1ac8f4u,0x1ac917u,0x1ac946u,0x1ac965u,0x1ac98eu,0x1ac9d6u,0x1aca9au,
  0x1acb0au,0x1acb23u,0x1acb42u,0x1acb70u,0x1acb84u,0x1acb9au,0x1acbb4u,0x1acbf6u,0x1acdf8u,0x1acdf2u,0x1acde7u,0x1acddcu,0x1acd76u,0x1acd6fu,0x1acd68u,0x1acd61u,
  0x1acd14u,0x1acd0du,0x1acd06u,0x1accffu,0x1accf8u,0x1accf1u,0x1acceau,0x1acce3u,0x1accdcu,0x1accd5u,0x1accceu,0x1accc7u,0x1accc0u,0x1acc0du,0x1acc68u,0x1acd19u,
  0x1acd43u,0x1acd53u,0x1acd7bu,0x1acd87u,0x1acd93u,0x1acd9fu,0x1acdabu,0x1acdb7u,0x1acdc3u,0x1acfe7u,0x1acfd2u,0x1acfc7u,0x1acfbcu,0x1acfb1u,0x1acf71u,0x1acf68u,
  0x1acf77u,0x1acf84u,0x1acebfu,0x1aceadu,0x1ace96u,0x1ace3fu,0x1ace90u,0x1acea2u,0x1aceb9u,0x1acecbu,0x1aced7u,0x1acee3u,0x1aceefu,0x1acefbu,0x1acf07u,0x1acf13u,
  0x1acf1fu,0x1acf2bu,0x1acf37u,0x1acf43u,0x1acf4fu,0x1acf5bu,0x1acf7eu,0x1ace37u,0x1ace2fu,0x1ace27u,0x1ace1fu,0x1ace17u,0x1ace0fu,0x1ace07u,0x1ace00u,0x1ad1a7u,
  0x1ad195u,0x1ad172u,0x1ad165u,0x1ad144u,0x1ad137u,0x1ad130u,0x1ad11bu,0x1ad111u,0x1ad107u,0x1ad0ecu,0x1ad0e2u,0x1ad0dbu,0x1ad0cau,0x1ad0d4u,0x1ad0c3u,0x1ad152u,
  0x1ad0b9u,0x1ad14bu,0x1ad074u,0x1ad082u,0x1ad05fu,0x1ad13du,0x1ad158u,0x1ad059u,0x1ad0a1u,0x1ad052u,0x1ad0f9u,0x1ad122u,0x1ad045u,0x1ad02eu,0x1ad029u,0x1ad2e0u,
  0x1ad2dau,0x1ad2d3u,0x1ad2ccu,0x1ad2c5u,0x1ad2bbu,0x1ad254u,0x1ad329u,0x1ad3d6u,0x1ad242u,0x1ad317u,0x1ad3c4u,0x1ad222u,0x1ad2f7u,0x1ad3a4u,0x1ad218u,0x1ad39au,
  0x1ad211u,0x1ad2edu,0x1ad393u,0x1ad5d7u,0x1ad5d0u,0x1ad5c9u,0x1ad51cu,0x1ad4abu,0x1ad558u,0x1ad499u,0x1ad546u,0x1ad479u,0x1ad526u,0x1ad5f4u,0x1ad46fu,0x1ad515u,
  0x1ad5eau,0x1ad462u,0x1ad5ddu,0x1ad45cu,0x1ad455u,0x1ad44eu,0x1ad447u,0x1ad43du,0x1ad5bfu,0x1ad7feu,0x1ad7f4u,0x1ad7e0u,0x1ad7d9u,0x1ad78bu,0x1ad773u,0x1ad762u,
  0x1ad74au,0x1ad744u,0x1ad73au,0x1ad6a1u,0x1ad697u,0x1ad690u,0x1ad626u,0x1ad6d3u,0x1ad614u,0x1ad6c1u,0x1ad9e6u,0x1ad9d8u,0x1ad9c0u,0x1ad9dfu,0x1ad9b6u,0x1ad989u,
  0x1ad983u,0x1ad95bu,0x1ad954u,0x1ad92cu,0x1ad921u,0x1ad914u,0x1ad997u,0x1ad9a1u,0x1ad8edu,0x1ad990u,0x1ad8e5u,0x1ad90fu,0x1ad94eu,0x1ad97du,0x1ad8deu,0x1ad908u,
  0x1ad947u,0x1ad976u,0x1ad8d7u,0x1ad901u,0x1ad940u,0x1ad96fu,0x1ad8d0u,0x1ad8fau,0x1ad939u,0x1ad968u,0x1ad894u,0x1ad88du,0x1ad886u,0x1ad87fu,0x1ad853u,0x1ad831u,
  0x1ad838u,0x1ad820u,0x1ad812u,0x1ad804u,0x1ad7feu,0x1adb9eu,0x1adb98u,0x1adb92u,0x1adb8cu,0x1adbb3u,0x1adb5eu,0x1adae9u,0x1adb08u,0x1adb28u,0x1adb48u,0x1adadfu,
  0x1adafeu,0x1adb1du,0x1adb41u,0x1adabeu,0x1adac8u,0x1adab0u,0x1ada9fu,0x1ada8au,0x1ada4fu,0x1ada3au,0x1ada72u,0x1ada98u,0x1ada33u,0x1ada6bu,0x1ada91u,0x1adaa6u,
  0x1addf3u,0x1adde1u,0x1addc1u,0x1adda3u,0x1addb2u,0x1add92u,0x1add8bu,0x1add76u,0x1add65u,0x1add84u,0x1add5eu,0x1add7du,0x1add0eu,0x1add2au,0x1add08u,0x1add02u,
  0x1adcfcu,0x1add23u,0x1adcc6u,0x1adcd4u,0x1adcdcu,0x1adce8u,0x1adcacu,0x1adcbeu,0x1adca6u,0x1adcccu,0x1adca0u,0x1adcb8u,0x1adc9au,0x1adcb2u,0x1adc5au,0x1adc62u,
  0x1adc6au,0x1adc72u,0x1adc7au,0x1adc82u,0x1adc8au,0x1adc92u,0x1adc32u,0x1adc42u,0x1adc4au,0x1adc52u,0x1adfd8u,0x1adfd1u,0x1adfa0u,0x1adf92u,0x1adf75u,0x1adf55u,
  0x1adf36u,0x1adfcau,0x1adf2eu,0x1adf4du,0x1adf6du,0x1adf8cu,0x1adf24u,0x1adf43u,0x1adf62u,0x1adf85u,0x1adf03u,0x1adf0du,0x1adef5u,0x1adee7u,0x1adee0u,0x1aded9u,
  0x1aded2u,0x1adfc3u,0x1adfecu,0x1adec4u,0x1adfb5u,0x1adfe2u,0x1adff3u,0x1adeafu,0x1ade8cu,0x1ade85u,0x1ade7fu,0x1adeb6u,0x1ae1dau,0x1ae1f9u,0x1ae1d0u,0x1ae1efu,
  0x1ae1afu,0x1ae1b9u,0x1ae1a1u,0x1ae162u,0x1ae138u,0x1ae169u,0x1ae120u,0x1ae0fau,0x1ae18cu,0x1ae0c6u,0x1ae09au,0x1ae040u,0x1ae051u,0x1ae085u,0x1ae0bfu,0x1ae0d4u,
  0x1ae101u,0x1ae108u,0x1ae13fu,0x1ae146u,0x1ae170u,0x1ae193u,0x1ae00bu,0x1ae001u,0x1ae04au,0x1ae05fu,0x1ae093u,0x1ae0cdu,0x1ae0e2u,0x1ae10fu,0x1ae116u,0x1ae14du,
  0x1ae154u,0x1ae177u,0x1ae19au,0x1ae3e1u,0x1ae3dau,0x1ae394u,0x1ae38eu,0x1ae3b3u,0x1ae387u,0x1ae3f2u,0x1ae380u,0x1ae3ebu,0x1ae36fu,0x1ae368u,0x1ae342u,0x1ae33cu,
  0x1ae314u,0x1ae30du,0x1ae2e5u,0x1ae2dau,0x1ae2cdu,0x1ae350u,0x1ae35au,0x1ae2a6u,0x1ae349u,0x1ae297u,0x1ae2c1u,0x1ae300u,0x1ae32fu,0x1ae289u,0x1ae2b3u,0x1ae2f2u,
  0x1ae321u,0x1ae24du,0x1ae246u,0x1ae219u,0x1ae239u,0x1ae29eu,0x1ae2c8u,0x1ae307u,0x1ae336u,0x1ae20eu,0x1ae232u,0x1ae290u,0x1ae2bau,0x1ae2f9u,0x1ae328u,0x1ae5a5u,
  0x1ae572u,0x1ae56bu,0x1ae53au,0x1ae52cu,0x1ae50fu,0x1ae4efu,0x1ae4d0u,0x1ae564u,0x1ae4c8u,0x1ae4e7u,0x1ae507u,0x1ae526u,0x1ae4beu,0x1ae4ddu,0x1ae4fcu,0x1ae51fu,
  0x1ae49du,0x1ae4a7u,0x1ae48fu,0x1ae481u,0x1ae47au,0x1ae473u,0x1ae46cu,0x1ae55du,0x1ae586u,0x1ae59bu,0x1ae5e4u,0x1ae5f9u,0x1ae45eu,0x1ae54fu,0x1ae57cu,0x1ae58du,
  0x1ae5dau,0x1ae5ebu,0x1ae449u,0x1ae426u,0x1ae41fu,0x1ae419u,0x1ae450u,0x1ae7e0u,0x1ae774u,0x1ae793u,0x1ae7b3u,0x1ae7d3u,0x1ae76au,0x1ae789u,0x1ae7a8u,0x1ae7ccu,
  0x1ae749u,0x1ae753u,0x1ae73bu,0x1ae7e7u,0x1ae6fcu,0x1ae6d2u,0x1ae703u,0x1ae6bau,0x1ae694u,0x1ae726u,0x1ae660u,0x1ae634u,0x1ae62du,0x1ae667u,0x1ae67cu,0x1ae6a9u,
  0x1ae6b0u,0x1ae6e7u,0x1ae6eeu,0x1ae711u,0x1ae734u,0x1ae61fu,0x1ae659u,0x1ae66eu,0x1ae69bu,0x1ae6a2u,0x1ae6d9u,0x1ae6e0u,0x1ae70au,0x1ae72du,0x1ae9e6u,0x1ae9c6u,
  0x1ae9a7u,0x1ae974u,0x1ae97eu,0x1ae966u,0x1ae94au,0x1ae943u,0x1ae92eu,0x1ae928u,0x1ae93cu,0x1ae921u,0x1ae958u,0x1ae91au,0x1ae951u,0x1ae909u,0x1ae902u,0x1ae8dcu,
  0x1ae8d6u,0x1ae8aeu,0x1ae8a7u,0x1ae87fu,0x1ae874u,0x1ae867u,0x1ae8eau,0x1ae8f4u,0x1ae840u,0x1ae8e3u,0x1ae838u,0x1ae862u,0x1ae8a1u,0x1ae8d0u,0x1ae99fu,0x1ae9beu,
  0x1ae9deu,0x1ae9fdu,0x1ae831u,0x1ae85bu,0x1ae89au,0x1ae8c9u,0x1ae82au,0x1ae854u,0x1ae893u,0x1ae8c2u,0x1ae995u,0x1ae9b4u,0x1ae9d3u,0x1ae9f6u,0x1ae823u,0x1ae84du,
  0x1ae88cu,0x1ae8bbu,0x1aeb69u,0x1aeb38u,0x1aeb1bu,0x1aeb0fu,0x1aeba1u,0x1aeb09u,0x1aebafu,0x1aead2u,0x1aeb16u,0x1aeb3fu,0x1aeabdu,0x1aeb5bu,0x1aea90u,0x1aea45u,
  0x1aea6eu,0x1aea97u,0x1aeac4u,0x1aeafbu,0x1aea3eu,0x1aeb4du,0x1aea37u,0x1aea67u,0x1aea89u,0x1aeab6u,0x1aeaedu,0x1aea18u,0x1aea11u,0x1aea26u,0x1aea0au,0x1aea03u,
  0x1ae9fdu,0x1aed01u,0x1aed7du,0x1aec04u,0x1aec19u,0x1aec2bu,0x1aec40u,0x1aecfbu,0x1aed77u,0x1aedfbu,0x1aee04u,
};
static const uint32_t g_pvl_reloc_t[9515] = {
  0x1a8977u,0x1a8972u,0x1a88a8u,0x1a7dd3u,0x1a7dc3u,0x1a7db3u,0x1a7da3u,0x1a7d93u,0x1a7b89u,0x1a7b79u,0x1a7b69u,0x1a7b59u,0x1a7b49u,0x1a7737u,0x1a7727u,0x1a7717u,
  0x1a7707u,0x1a76f7u,0x1a77c6u,0x1a77b6u,0x1a77a6u,0x1a7796u,0x1a7786u,0x1a7461u,0x1a7451u,0x1a7441u,0x1a7431u,0x1a7421u,0x1a74f0u,0x1a74e0u,0x1a74d0u,0x1a74c0u,
  0x1a74b0u,0x95d20u,0x16d0ddu,0x16d080u,0x16d17au,0x16d174u,0x16d169u,0x16d163u,0x16d15du,0x16d157u,0x16d14cu,0x16d141u,0x16d137u,0x16d12du,0x16d127u,0x16d121u,
  0x16d117u,0x16d111u,0x1a9898u,0x1a981eu,0x1a97ccu,0x1a94d5u,0x1a94b3u,0x1a94aau,0x1a8fc9u,0x1a8fabu,0x1a8f8du,0x1a9015u,0x1a8ffeu,0x1a8fe7u,0x1a8c16u,0x1a8bf9u,
  0x1a8bdcu,0x1a8c62u,0x1a8c4bu,0x1a8c34u,0x1a8a76u,0x1a8a21u,0x1a89ccu,0x1aa718u,0x95f10u,0xf57e0u,0xf5760u,0xf56e0u,0xf5660u,0xf55e0u,0xf5560u,0xf54e0u,
  0xf5460u,0xf53e0u,0xf5360u,0xf52e0u,0xf5260u,0xf51e0u,0xf5160u,0xf50e0u,0xf5060u,0xf4fe0u,0xf4f60u,0xf4ee0u,0xf4e60u,0xf4de0u,0xf4d60u,0xf4ce0u,
  0xf4c60u,0xf4be0u,0xf4b60u,0xf4ae0u,0xf4a60u,0xf49e0u,0xf4960u,0xf48e0u,0xf4860u,0xf47e0u,0x1aa718u,0x182b20u,0x1826a0u,0x1826b0u,0x182690u,0x1aa718u,
  0x1aa718u,0x18aeb0u,0x18ae50u,0x18ada0u,0x18acf0u,0x18ac80u,0x1a4080u,0x18aa80u,0x18a860u,0x18a7d0u,0x18a740u,0x193f10u,0x193fe0u,0x18ce40u,0x18c870u,0x18c6f0u,
  0x18c630u,0x18c200u,0x18c2f0u,0x18c240u,0x18bca0u,0x18bbf0u,0x18bae0u,0x18ba20u,0x18b720u,0x18b5c0u,0x18b560u,0x18b400u,0x18b210u,0x1a4080u,0x1a4080u,0x1a4080u,
  0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,
  0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x18b020u,0x18af10u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,
  0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x1a4080u,0x17f8f0u,0x17efd0u,0x17efa0u,0x1a69e0u,0x1a69b0u,0x194520u,0x194440u,0x1943b0u,0x1942d0u,0x1941a0u,
  0x193d90u,0x193ec0u,0x18cb80u,0x18cdb0u,0x18cd40u,0x18c8e0u,0x18c7a0u,0x18c380u,0x18bd60u,0x18a450u,0x18bb60u,0x18b9d0u,0x18b980u,0x18b8a0u,0x18b850u,0x18b800u,
  0x18b7b0u,0x18b690u,0x18b630u,0x18af10u,0x18af10u,0x18a9f0u,0x18a940u,0x18a8f0u,0x18a6a0u,0x18a650u,0x18a600u,0x1a4080u,0x1aa718u,0x1aa718u,0xf2058u,0x1aa718u,
  0x159650u,0x1a6e3cu,0x1a6dacu,0x1a9134u,0x16d26au,0x16d1aau,0x16d1a0u,0x16d19eu,0x16d19eu,0x1aa718u,0x16d200u,0x16d1e3u,0x16d19au,0x16d196u,0x16d1aau,0x16d1a0u,
  0x16d19eu,0x16d19eu,0x16d200u,0x16d1e3u,0x16d19au,0x16d196u,0x95ec8u,0x16d1a6u,0x16d1a6u,0x16d1a4u,0x1719a7u,0x1719a2u,0x171994u,0x171980u,0x171972u,0x171943u,
  0x17193eu,0x171939u,0x17192bu,0x171926u,0x1719d8u,0x95dacu,0x95dacu,0xe6258u,0xe4248u,0xe6248u,0xe6248u,0xe6248u,0xe6248u,0x1719c9u,0x1719c4u,0x1719b1u,
  0x1719acu,0x95f00u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x95f10u,0xe6254u,0xe4234u,0xe4230u,0x95f10u,0xe6254u,0xe6250u,
  0xe4244u,0xe4244u,0xe4244u,0xe6258u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x95f10u,0xe423cu,0xe4230u,0xe4230u,0xe4230u,0x95f10u,0x95f10u,0xe4234u,0xe4234u,0xe4234u,0x95f04u,
  0x95f04u,0xe4244u,0xe6250u,0xe6250u,0x95f00u,0x95f00u,0xe4230u,0x95f10u,0xe4234u,0x95f04u,0x95f04u,0x1724d0u,0xe6838u,0xe6838u,0xe6840u,0xe683cu,
  0x95ec8u,0x95ef0u,0x95ee0u,0x95ee0u,0xe4230u,0xe4230u,0xe4230u,0x95f10u,0x95f10u,0x95f10u,0xe4234u,0xe4234u,0xe4234u,0xe4234u,0xe4234u,0xe4234u,
  0xe4240u,0xe423cu,0xe4238u,0x95f10u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4234u,0x95f04u,0xe4234u,0x95f04u,0xe6268u,0xe6260u,0xe6260u,0x95f10u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe627cu,0xe4238u,0xe4238u,0x95ec8u,0x95ec8u,0xe423cu,0xe423cu,0xe423cu,0xe4240u,0xe4240u,0xe4240u,0xe6280u,0xe6280u,0xe6280u,
  0x95f04u,0xe4230u,0x95f10u,0x95ed6u,0x95ed4u,0x16d26au,0x95eceu,0x95eccu,0x95edcu,0x172fceu,0x172fb6u,0x95f04u,0xe6280u,0xe4238u,0x95f00u,0xe627cu,
  0xe627cu,0xe423cu,0xe423cu,0xe423cu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0x95f10u,0xe6278u,0xe6278u,0xe4234u,0x95efcu,0x95efcu,0x172fceu,0x172fb6u,0x95ec8u,0x95ec8u,0xe6834u,0xe6834u,0xe6830u,0xe6830u,0xe6830u,0xe682cu,
  0xe682cu,0xe682cu,0xe6828u,0xe6828u,0xe6828u,0x95f04u,0x9bc53u,0xe4234u,0x95f08u,0x95f00u,0xe627cu,0xe627cu,0xe627cu,0xe4238u,0xe4238u,0xe4238u,
  0x95ec8u,0x95ec8u,0xe423cu,0xe423cu,0xe423cu,0xe423cu,0xe423cu,0xe423cu,0xe4240u,0xe4240u,0xe4240u,0xe6830u,0xe4230u,0x95f10u,0xe4234u,0xe6830u,
  0xe6828u,0xe6288u,0xe6388u,0xe6308u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x95f08u,0x95f04u,0xe6428u,
  0xe6428u,0xe6408u,0xe6408u,0xe6408u,0x9bc53u,0xe4234u,0x95f08u,0xe6288u,0xe6288u,0xe6288u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x95f10u,0x9bc53u,0xe4234u,0x95f08u,0xe4248u,0xe624cu,0xe624cu,0xe6248u,0x173f01u,
  0x173eebu,0x173ed5u,0x173ebfu,0x173eabu,0x173e9bu,0x173e8bu,0x173e7bu,0x173e6bu,0x173e5bu,0x173e4bu,0x173f82u,0x173f82u,0x173f82u,0x173f82u,0x173f82u,0x173e33u,
  0x173dfeu,0x173d9cu,0x173d84u,0x173d6fu,0x173d5au,0x173f2au,0xe4234u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0x9b500u,0x9baf5u,0x9ac48u,0x9baf1u,0xe4234u,0xe4234u,0xe6248u,0xe624cu,0xe624cu,0xe624cu,0xe624cu,0xe4230u,0xe4230u,0xe4234u,0xe4234u,0x9b4ffu,
  0x9b4ffu,0x9ac49u,0x9baf1u,0x9baf1u,0x9baf1u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x95f08u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0x95f08u,0x95f08u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x176151u,0x176057u,0x175f5du,0x175e63u,0x175d1eu,0x175c4fu,0x175b6eu,0x1759d0u,
  0x1756d8u,0x1755a5u,0x176177u,0x17619fu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x176636u,0x1765dbu,0x1765abu,
  0x17652cu,0x1762d3u,0x176687u,0x17669bu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x176b9cu,0x176aecu,0x176affu,0x176ad9u,
  0x176ac6u,0x176ab3u,0x176b33u,0x176b4bu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x1774fbu,0x176954u,0x17686eu,0x17683eu,0x1771eeu,0x1771e9u,0x17713eu,
  0x17738bu,0x1772bau,0x177242u,0x177123u,0x176eaeu,0x176ba1u,0x177350u,0x177310u,0x176a44u,0x17674du,0x177521u,0x177565u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0x177838u,0x1777c7u,0x1777c7u,0x1777c7u,0x1777c7u,0x1777c7u,0x1777c7u,0x17788du,0x1778a9u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x1780e5u,0x178025u,0x177f70u,0x177dc4u,0x177d05u,0x177bdcu,0x177a69u,0x177953u,0x1777acu,0x177727u,
  0x177668u,0x17813au,0x178166u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x178411u,0x1783c7u,0x17837du,0x178333u,0x1782e9u,0x17829fu,0x178255u,
  0x17820bu,0x178466u,0x178486u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x1787a4u,0x1786ebu,0x1786e0u,0x1786d5u,0x1786cau,0x1786bfu,0x1786b4u,0x178717u,0x178733u,
  0xe4230u,0xe4230u,0x1789adu,0x178910u,0x178905u,0x1788fau,0x1788a6u,0x17889bu,0x178890u,0x17884au,0x1787efu,0x1787a9u,0x1786a7u,0x178661u,0x17893cu,0x17896cu,
  0x178b16u,0x178b16u,0x178b16u,0x178b16u,0x178b16u,0x178bedu,0x178c09u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x178b98u,0x178b16u,0x178b16u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0x1796d7u,0x1795e3u,0x1794efu,0x1793fbu,0x179209u,0x179146u,0x179082u,0x178f44u,0x178ddau,0x178cb3u,0x178afbu,0x178a38u,0x17972cu,0x17975cu,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf2fbcu,0xf31c0u,0xf31c0u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf2fbcu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf2fbcu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xf2fbcu,0xf31f8u,0xf31f8u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf2fbcu,0xf3268u,0xf3268u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xf3cf4u,0xf3cf4u,0xf3cf4u,0xf4638u,0xf4638u,0xf4638u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xf2fbcu,0xf31e8u,0xf31e8u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xf3cf4u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0x17ab60u,0x17ab18u,0x17aa9bu,0x17a8b1u,0x17a65eu,0x17a431u,0x17a38du,0x17a177u,0x179fe8u,0x179edfu,0x179dd6u,0x179c20u,0x179a69u,0x179844u,
  0x17abb5u,0x17abedu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x17ae91u,0x17af5fu,0x17ad7cu,0x17af3bu,0x17aef5u,0x17afecu,0x17b020u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x17afc0u,0x17af9cu,0x17ada0u,0x17ae6du,0x17ae6du,0x17ae6du,0x17ae6du,
  0x17ae62u,0xe6880u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe72c8u,0xe72c8u,
  0xe72d0u,0xe72d0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe6888u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x17ba0au,0x17b89fu,0x17b81du,0x17b719u,0x17b625u,0x17b610u,0x17b3c2u,0x17b3c2u,0x17b989u,0x17b9a9u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe6870u,0xe6860u,0xe6860u,0x95ec8u,0x95ec8u,0xe6852u,0xe6850u,
  0x16d26au,0xe684au,0xe6848u,0xe6858u,0x17ba8eu,0x17ba8eu,0x17ba76u,0x17ba76u,0x95f04u,0x17bd72u,0x17bdfeu,0x17be1eu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x17bdd1u,0x17bdbcu,
  0x17bdbcu,0x17bda7u,0x17bda7u,0x17bda7u,0x17bd72u,0x17bd72u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf3bf8u,0xf3be8u,0x95f08u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0x17c443u,0x17c354u,0x17c1d9u,0x17c153u,0x17c0cdu,0x17c609u,0xf3bc0u,0xf3c88u,0xf3c68u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf3c88u,0xf3c68u,0xf3bf8u,0xf3be8u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe6ce9u,
  0xe6ce8u,0xe6ce8u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe6d59u,0xe6d58u,0xe6d58u,0xe6d39u,0xe6d38u,0xe6d38u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe6d19u,0xe6d18u,0xe6d18u,0x17d177u,0x17d15bu,0x17d1a8u,0x17d1b0u,0x17d193u,0x17d1e0u,0xe6aa1u,0xe6aa0u,0xe6aa0u,0xf8780u,
  0x128e88u,0xe6911u,0xe6911u,0xe6911u,0xe6910u,0xe6910u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe6a91u,0xe6a90u,0xe69d2u,0xe69d1u,0xe69d0u,
  0xe69d0u,0xe6990u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf8780u,0xe6a91u,0x128e88u,0x17d6fdu,
  0x17d655u,0x17d6ecu,0x17d6c5u,0x17d696u,0x17d727u,0x17d73bu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf2fbcu,0xf31c0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x17e234u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x17e2b5u,0x17e3feu,0x17e412u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x17e1dau,
  0x17e154u,0x17e13fu,0x17e183u,0x17e12au,0x17e115u,0x17e1d0u,0x17e1d0u,0x17e1a5u,0x17e169u,0x17e169u,0x17e1c6u,0x17e204u,0x17e575u,0x17e550u,0x17e52bu,0x17e4c5u,
  0x17e509u,0x17e59au,0x17e59au,0x17e59au,0x17e59au,0x17e4e7u,0x17e5bcu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x17e46bu,0x17e390u,0x17e347u,0x17e2feu,0x17e2b5u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe93b0u,0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe9cb0u,0xe9cb0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe6d60u,0xe6d60u,0xe6d62u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x17fee8u,0x17fedeu,
  0x17fed4u,0x17fecau,0x17fec0u,0x17feb6u,0x17ff10u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0x180378u,0x18036eu,0x180364u,0x18035au,0x180350u,0x180346u,0x1803b4u,0x180285u,0x18026du,0x18023du,0x180209u,0x1801f1u,0x1802c9u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf31e8u,0xf3cf0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xf31fcu,0xf31f8u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf2fb8u,0xf2fb8u,0xf31e8u,
  0xf31fau,0xf3268u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf2fb8u,0xf2fb8u,0xf2fb8u,0xf2fb8u,0xf2fb8u,0xf2fb8u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x180e71u,0x180e5au,0x180e45u,0x180e30u,0x180e1bu,
  0x180e06u,0x180dbdu,0x180e89u,0x180e89u,0x180e89u,0x180e89u,0x180e89u,0x180e89u,0x180e89u,0x180e89u,0x180d94u,0x180d71u,0x180d3du,0x180d1au,0x180ce6u,0x180cbdu,
  0x180c96u,0x180c6du,0x180c53u,0x180c30u,0x180c19u,0x180eaau,0x18110au,0x1810e2u,0x1810bau,0x18106eu,0x181185u,0x181185u,0x181185u,0x181185u,0x181185u,0x181185u,
  0x181185u,0x181185u,0x18104au,0x18102bu,0x18100cu,0x180fedu,0x180fceu,0x180fafu,0x180f90u,0x180f6cu,0x180f59u,0x180f49u,0x180f39u,0x1811a6u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xf2fb8u,0xf31c0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe706cu,0xe706eu,0xe7068u,0xe706au,0x181174u,0x18115au,
  0x181132u,0x18110au,0xf2fb8u,0xf31dbu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf2fb8u,0xf2fb8u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf3cf0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf2fb8u,0xf2fb8u,0xf2fb8u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf3cf0u,0xf2fb8u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe72b8u,0xe72a8u,0xe72a8u,0x95ec8u,0x95ec8u,
  0xe729au,0xe7298u,0x16d26au,0xe7292u,0xe7290u,0xe72a0u,0x18312eu,0x18312eu,0x183116u,0x183116u,0x95f04u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x185256u,0x18517fu,0x1850a6u,0x184fcfu,0x184eedu,0x184e0bu,0x184d29u,0x184c47u,0x184bb3u,0x184b1fu,0x1849b4u,0x184911u,
  0x1847e8u,0x1846fcu,0x184554u,0x184423u,0x184375u,0x18429cu,0x184130u,0x18409cu,0x183ef1u,0x1852dbu,0x18532fu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf4660u,0x185a3bu,0x185955u,0x185854u,0x18580au,0x1857c0u,0x185776u,0x18572cu,0x1856e2u,0x18562bu,
  0x18557cu,0x1854cdu,0x18541eu,0x1853a8u,0x185a65u,0x185a99u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf2170u,0xf2170u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0x186342u,0x186322u,0x186322u,0x186302u,0x186302u,0x1862e2u,0x1862c2u,0x186372u,0x18638eu,0x187220u,0x187220u,0x187060u,0x187060u,
  0xe7ae6u,0xe7ae4u,0xe7ae2u,0xe7ae1u,0xe7ae0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe7b58u,0xe7b58u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe7b58u,0xe7b58u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x1874e0u,0x1874adu,0x1874adu,0x18748bu,0x18748bu,
  0x187466u,0x187466u,0x187466u,0x187443u,0x187443u,0x187443u,0x187424u,0x187424u,0x18740eu,0x18740eu,0x18753bu,0xf8780u,0x128e88u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe7c58u,0x187648u,0x187615u,0x1875e2u,0x1875bdu,0x1875bdu,0x1875bdu,0x18759eu,0x18759eu,0x187678u,
  0x187698u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0x187ee4u,0x187e74u,0x187ff9u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x187df1u,0x187dd8u,0x187dbdu,0x187da2u,0x187e45u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe7ca0u,0xe7c90u,0xe7c90u,0x95ec8u,0x95ec8u,0xe7c82u,0xe7c80u,0x16d26au,0xe7c7au,0xe7c78u,0xe7c88u,0x18806eu,0x18806eu,
  0x188056u,0x188056u,0x95f04u,0x187fc2u,0x187f54u,0x187ee4u,0x18820cu,0x1881f3u,0x1881d8u,0x1881bdu,0x188260u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0x1884d7u,0x1884beu,0x1884a3u,0x188488u,0x18852bu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x1883ddu,0x18836fu,0x1882ffu,0x18828fu,0x188414u,0x1886a8u,0x18863au,0x1885cau,0x18855au,0x1886dfu,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe7cb0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xf8780u,0x128e88u,0xe8220u,0xe8220u,0xe8220u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x128e88u,0xe8230u,0xe82d0u,0xe82d0u,
  0xe82d0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe8220u,0xe8220u,0xe8220u,0xf3c13u,0xf3c12u,0xf3c11u,0xf3c10u,0xf3c0fu,0xf3c0eu,
  0xf3c0du,0xe8230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xf8780u,0xe82e0u,0xf3c63u,0xf3c62u,0xf3c61u,0xf3c5du,0xf3c5cu,0xf3c5bu,0xf3c5au,0xf3c14u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe8268u,
  0xe8310u,0xf3c82u,0xf3c81u,0xf3c80u,0xf3c7fu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe8268u,0xf8780u,0x128e88u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe82b8u,0xe82b8u,0xe8340u,0xe8318u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe8350u,0xf8780u,0x128e88u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe8388u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x95ec8u,0xe9dbau,0xe9db8u,0x16d26au,0xe9db2u,0xe9db0u,0xe9dc0u,0x18a1beu,
  0x18a1a6u,0x95f04u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x18a1beu,0x18a1a6u,0xe93b0u,
  0x18a4dbu,0x18a4c0u,0x18a4a5u,0x18a48au,0x18a50fu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe9cb0u,0xe8b52u,0xe8b50u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe93b0u,
  0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe9cb0u,0xe9cb0u,0xe9cb0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe9d30u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe9caeu,0xe9cb0u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0x18becdu,0x18bffcu,0x18be1bu,0x18be1bu,0x18be1bu,0x18be1bu,0x18bdcdu,0x18bdcdu,0x18be8au,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x18bfb2u,
  0x18bf83u,0x18bf57u,0x18bf28u,0x18bef9u,0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0x18c557u,0x18c522u,0x18c4f0u,0x18c4bbu,0x18c486u,0x18c454u,0x18c5a7u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe9bb0u,0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe9cb0u,0xea020u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe9bb0u,0xf20d0u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe9cb0u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe8bb0u,0xe8bb0u,0xe8bb0u,0xe8bb0u,0xe4230u,0xe4230u,0xe4230u,0x18d32eu,0x18d2dcu,0x18d2aeu,0x18d2e6u,0x18d2d2u,0x18d30au,0x18d23du,
  0x18d28au,0x18d365u,0x18d385u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0x95ec8u,0xe9df2u,0xe9df0u,0x16d26au,0xe9deau,0xe9de8u,0xe9df8u,0x18d7aeu,0x18d796u,0x95f04u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x18d7aeu,0x18d796u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe93b0u,0xe93b0u,
  0xea020u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xea120u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0x18e238u,0x18e270u,0x18e227u,0x18e26bu,0x18e26bu,0x18e25au,0x18e249u,
  0x18e298u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x18e57du,0x18e567u,0x18e578u,0x18e578u,
  0x18e5adu,0x18e5bdu,0xe8ab8u,0xe86c8u,0xe86c8u,0xe86c8u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xea1b8u,0xea198u,0xea174u,
  0xea15cu,0xea148u,0xe86c8u,0xe86c8u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xebc68u,0xebc68u,0xeac68u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf3cf0u,
  0xf3cf2u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x18f2a9u,
  0x18f2a9u,0x18f7fbu,0x18fbfbu,0x18f544u,0x18f544u,0x18f52au,0x18f52au,0x18f52au,0x18f52au,0x18f52au,0x18f510u,0x18f510u,0x18f510u,0x18f510u,0x18f510u,0x18f4f6u,
  0x18f4f6u,0x18f4f6u,0x18f4f6u,0x18f4f6u,0x18f4dcu,0x18f4dcu,0x18f4dcu,0x18f4dcu,0x18f4dcu,0x18f4c2u,0x18f4c2u,0x18f4c2u,0x18f4c2u,0x18f4c2u,0x18f4c2u,0x18f4c2u,
  0x18f4c2u,0x18f4a8u,0x18f4a8u,0x18f4a8u,0x18f4a8u,0x18f48eu,0x18f48eu,0x18f48eu,0x18f48eu,0x18f48eu,0x18f48eu,0x18f474u,0x18f474u,0x18f474u,0x18f474u,0x18f474u,
  0x18f474u,0x18f474u,0x18f474u,0x18f420u,0x18f420u,0x18f420u,0x18f420u,0x18f420u,0x18f420u,0x18f420u,0x18f420u,0x18f420u,0x18f420u,0x18f420u,0x18f420u,0x18f420u,
  0x18f420u,0x18f420u,0x18f420u,0x18f406u,0x18f406u,0x18f406u,0x18f406u,0x18f406u,0x18f406u,0x18f406u,0x18f406u,0x18f3ecu,0x18f3ecu,0x18f3ecu,0x18f3ecu,0x18f3ecu,
  0x18f3ecu,0x18f3ecu,0x18f3ecu,0x18f3d2u,0x18f3d2u,0x18f3d2u,0x18f3d2u,0x18f3d2u,0x18f3d2u,0x18f3b8u,0x18f3b8u,0x18f3b8u,0x18f3b8u,0x18f3b8u,0x18f3b8u,0x18f39eu,
  0x18f39eu,0x18f39eu,0x18f39eu,0x18f39eu,0x18f39eu,0x18f384u,0x18f384u,0x18f384u,0x18f36au,0x18f36au,0x18f36au,0x18f350u,0x18f350u,0x18f350u,0x18f350u,0x18f339u,
  0x18f339u,0x18f339u,0x18f339u,0x18f2eeu,0x18f2eeu,0x18f2eeu,0x18f2eeu,0x18f2eeu,0x18f2eeu,0x18f2eeu,0x18f2eeu,0x18f2d7u,0x18f2d7u,0x18f2c0u,0x18f2c0u,0x18f2a9u,
  0x18f2a9u,0x18f2a9u,0x18f2a9u,0x18f2a9u,0x18f7ceu,0x18f7b4u,0x18f7b4u,0x18f7b4u,0x18f7b4u,0x18f79au,0x18f79au,0x18f79au,0x18f79au,0x18f780u,0x18f780u,0x18f780u,
  0x18f780u,0x18f766u,0x18f766u,0x18f766u,0x18f766u,0x18f74cu,0x18f74cu,0x18f74cu,0x18f732u,0x18f732u,0x18f732u,0x18f718u,0x18f718u,0x18f718u,0x18f718u,0x18f6feu,
  0x18f6feu,0x18f6feu,0x18f6feu,0x18f6e4u,0x18f6e4u,0x18f6cau,0x18f6cau,0x18f6b0u,0x18f6b0u,0x18f6b0u,0x18f6b0u,0x18f6b0u,0x18f6b0u,0x18f696u,0x18f696u,0x18f696u,
  0x18f696u,0x18f67cu,0x18f67cu,0x18f67cu,0x18f67cu,0x18f662u,0x18f662u,0x18f662u,0x18f648u,0x18f648u,0x18f648u,0x18f62eu,0x18f62eu,0x18f62eu,0x18f614u,0x18f614u,
  0x18f614u,0x18f5fau,0x18f5fau,0x18f5fau,0x18f5fau,0x18f5fau,0x18f5fau,0x18f5e0u,0x18f5e0u,0x18f5e0u,0x18f5e0u,0x18f5e0u,0x18f5e0u,0x18f5e0u,0x18f5e0u,0x18f5c6u,
  0x18f5c6u,0x18f5c6u,0x18f5c6u,0x18f5c6u,0x18f5c6u,0x18f5c6u,0x18f5c6u,0x18f5c6u,0x18f5c6u,0x18f5c6u,0x18f5c6u,0x18f5acu,0x18f5acu,0x18f5acu,0x18f5acu,0x18f5acu,
  0x18f5acu,0x18f5acu,0x18f5acu,0x18f5acu,0x18f5acu,0x18f5acu,0x18f5acu,0x18f592u,0x18f592u,0x18f592u,0x18f592u,0x18f592u,0x18f592u,0x18f592u,0x18f592u,0x18f578u,
  0x18f578u,0x18f578u,0x18f578u,0x18f578u,0x18f578u,0x18f578u,0x18f578u,0x18f55eu,0x18f55eu,0x18f55eu,0x18f55eu,0x18f55eu,0x18f55eu,0x18f55eu,0x18f55eu,0x18f544u,
  0x18f544u,0x18f544u,0x18f544u,0x1900ddu,0x1900ddu,0x1900c7u,0x1900c7u,0x1900b1u,0x1900b1u,0x19009bu,0x19009bu,0x190085u,0x190085u,0x19006fu,0x19006fu,0x190059u,
  0x190059u,0x190043u,0x190043u,0x19002du,0x19002du,0x190017u,0x190017u,0x190001u,0x190001u,0x18ffebu,0x18ffebu,0x18ffd5u,0x18ffd5u,0x18ffbfu,0x18ffbfu,0x18ffa9u,
  0x18ffa9u,0x18ff93u,0x18ff93u,0x18ff7du,0x18ff7du,0x18ff67u,0x18ff67u,0x18ff67u,0x18ff67u,0x18ff51u,0x18ff51u,0x18ff51u,0x18ff51u,0x18ff3bu,0x18ff3bu,0x18ff3bu,
  0x18ff3bu,0x18ff25u,0x18ff25u,0x18ff25u,0x18ff25u,0x190139u,0x190235u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0x190109u,0x1900f3u,0x1900f3u,0x1900f3u,0x1900f3u,0x1900f3u,0x1900f3u,0x1900f3u,0x1900f3u,0x1900f3u,0x1900f3u,0x1900f3u,0x1900f3u,0x1900ddu,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x190847u,0x1906d6u,0x1905acu,0x190482u,0x19035eu,
  0x190824u,0x190838u,0x190bf6u,0x190b8du,0x190b6bu,0x190b49u,0x190b25u,0x190bd3u,0x190be7u,0x190ad6u,0x190a6du,0x190a4bu,0x190a29u,0x190a05u,0x190ab3u,0x190ac7u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf3cf4u,0xf3cf4u,0xf3cf4u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0x19106au,0x19105fu,0x191054u,0x191049u,0x19103eu,0x191033u,0x191028u,0x19101du,0x191012u,0x191007u,0x190ffcu,0x190ff1u,0x190fe6u,0x190fdbu,
  0x190fd0u,0x190fc5u,0x190fbau,0x190fafu,0x190fa4u,0x190f99u,0x190f8eu,0x190f83u,0x190f78u,0x190f6du,0x1913a2u,0x191422u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x1910c2u,0x1910b7u,0x1910acu,0x1910a1u,0x191096u,0x19108bu,0x191080u,
  0x191075u,0x19106au,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe93b0u,0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x19266du,0x19266du,0x192538u,0x1924fdu,0x1926ddu,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xebd68u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xebee8u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xebde8u,0xe93b0u,0xebfa8u,0xebfa8u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe93b0u,0xe93b0u,0xe93b0u,
  0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe9cb0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xec1e8u,0xeeae8u,0xebfe8u,0x95f00u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xec2e8u,0xec2e8u,0xec2e8u,0xec2e8u,0xec2e8u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xed6e8u,0xed6e8u,0xed6e8u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xed6e8u,0xed6e8u,0x196b60u,0x196b60u,0x1a6b2cu,0x1a6b2cu,0xf20bcu,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x1963d0u,0x1a6b90u,0xf20bcu,0x1a6b88u,0x1a6b2cu,0xf20c0u,0xf20c0u,0xf20c0u,0xf2088u,0xf20ccu,0xf20ccu,0xf20b4u,
  0xf20b4u,0xf20c8u,0xf20c8u,0xf20c8u,0xf20c8u,0xf20c4u,0xf20c4u,0xf20b8u,0xf20b8u,0xf20b8u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0x196b60u,0x196b60u,0x1a6b2cu,0x1a6b2cu,0x0u,0xf20bcu,0xf20bcu,0xf20bcu,0xf20bcu,0x1963d0u,0x1963d0u,0x1963d0u,0x1a6b90u,0x1a6b90u,0x1a6b90u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xeece8u,0x195cbcu,0x195cb1u,0x195ca6u,0x195c9bu,0x195d28u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xeece8u,0x195f81u,0x195f81u,0x195e91u,0x195d49u,0x196133u,0xeece8u,0xeece8u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0x1962e5u,0x1962e5u,0x19628cu,0x1961fbu,0x1963a4u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xeed68u,0xeed68u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,
  0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe93b0u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf1f68u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe9cb0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe9cb0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe9cb0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,
  0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf1e68u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x95f10u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf2f82u,0xf2f80u,0xf2f90u,0x19a60eu,0x19a5f6u,0x95f04u,
  0x95ec8u,0xf2fa8u,0xf2f98u,0xf2f98u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf6b70u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x19a60eu,
  0x19a5f6u,0x95ec8u,0xf2f8au,0xf2f88u,0x16d26au,0xf2f82u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf7978u,0xf5d68u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x95f10u,0x95f10u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x19e94eu,0x19e837u,0x19e84eu,0x19e87cu,0x19e820u,0x19e865u,
  0x19e893u,0x19e8cfu,0x19e8ebu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xf40c8u,0xf3398u,0xf32f0u,0xf3288u,0x95f10u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0x19eaa8u,0x19e991u,0x19e9a8u,0x19e9d6u,0x19e97au,0x19e9bfu,0x19e9edu,0x19ea29u,0x19ea45u,0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe93b0u,0xe93b0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x19f4dcu,0x19f4d1u,0x19f4c6u,0x19f4c6u,0x19f4bbu,0x19f50bu,
  0x19f51fu,0x19f3f3u,0x19f3eeu,0x19f3eeu,0x19f3c6u,0x19f3a0u,0x19f37au,0x19f375u,0x19f34fu,0x19f2d5u,0x19f282u,0x19f18au,0x19f14cu,0x19f419u,0x19f449u,0x19f56bu,
  0x19f7fcu,0x19f7c3u,0x19f7acu,0x19f797u,0x19f782u,0x19f76du,0x19f758u,0x19f70fu,0x19f7dbu,0x19f7dbu,0x19f7dbu,0x19f7dbu,0x19f7dbu,0x19f7dbu,0x19f7dbu,0x19f7dbu,
  0x19f6e6u,0x19f6c3u,0x19f68fu,0x19f66cu,0x19f638u,0x19f60fu,0x19f5e8u,0x19f5bfu,0x19f5a5u,0x19f582u,0xf2fbau,0xf2fbau,0xf2fb8u,0xf2fb8u,0xf31e8u,0xf31e8u,
  0xf31e8u,0xf31e8u,0x19fad0u,0x19fab6u,0x19fa8eu,0x19fa66u,0x19fa3eu,0x19fa16u,0x19f9cau,0x19fae1u,0x19fae1u,0x19fae1u,0x19fae1u,0x19fae1u,0x19fae1u,0x19fae1u,
  0x19fae1u,0x19f9a6u,0x19f987u,0x19f968u,0x19f949u,0x19f92au,0x19f90bu,0x19f8ecu,0x19f8c8u,0x19f8b5u,0x19f8a5u,0x19f895u,0x19fb02u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xf2fbau,0xf2fbau,0xf2fb8u,0xf2fb8u,0xf31f8u,0xf31f8u,0xf31f8u,0xf31f8u,0xf31f8u,0xf2fbcu,0xf2fbcu,0xf2fbcu,0xf2fbcu,0xf31e8u,0xf31e8u,
  0xf31e8u,0xe4230u,0xe4230u,0xe4230u,0xf2fbau,0xf2fbau,0xf2fb8u,0xf2fb8u,0xf3268u,0xf3268u,0xf3268u,0xf3268u,0xf3268u,0xf3268u,0xf2fbcu,0xf2fbcu,
  0xf2fbcu,0xf2fbcu,0xf31f8u,0xf31f8u,0xe4230u,0xe4230u,0xe4230u,0xf3cf0u,0xf4638u,0xe4230u,0xe4230u,0xf2fbau,0xf2fbau,0xf2fb8u,0xf2fb8u,0xf31c0u,
  0xf31c0u,0xf31c0u,0xf31c0u,0xf31c0u,0xf31c0u,0xf31c0u,0xf2fbcu,0xf2fbcu,0xf2fbcu,0xf2fbcu,0xf3268u,0xf2fbau,0xf2fbau,0xf2fb8u,0xf2fb8u,0xf3cf4u,
  0xf3cf4u,0xf3cf4u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf3cf2u,0xf3cf2u,0xf3cf0u,0xf4638u,0xf4638u,0xf4638u,0xf4638u,0xf4638u,
  0xf4638u,0xf3b39u,0xf3b38u,0xf3a59u,0xf3a58u,0xf39c1u,0xf39c0u,0xf3921u,0xf3920u,0xf2fbcu,0xf2fbcu,0xf2fbcu,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf3ab8u,0xf39d8u,0xf3940u,0xf3b39u,0x1a09b6u,0x1a09aau,0x1a099eu,0x1a0992u,0x1a09e3u,0x1a09f3u,0xf3438u,
  0xf3420u,0xf3408u,0xf3408u,0xf3b40u,0x1a080eu,0x1a07ecu,0x1a07ecu,0x1a07ecu,0x1a07cau,0x1a07cau,0x1a07cau,0x1a07cau,0x1a07cau,0x1a07c5u,0x1a07c5u,0x1a07c5u,
  0x1a07c5u,0x1a07c5u,0x1a07c5u,0x1a07c5u,0x1a086cu,0x1a08acu,0xf3ab8u,0xf3af8u,0xe4230u,0xe4230u,0xf3650u,0xf3628u,0xf3600u,0xf35d8u,0xf35b0u,0xf3588u,
  0xf3560u,0xf3538u,0xf3510u,0x1a0abeu,0x1a0ab2u,0x1a0aa6u,0x1a0a9au,0x1a0a8eu,0x1a0a82u,0x1a0aebu,0x1a0b03u,0xf34c8u,0xf34b0u,0xf3498u,0xf3480u,0xf3468u,
  0xf3450u,0xe4230u,0xe4230u,0xe4230u,0x1a0ccau,0x1a0cbeu,0x1a0cb2u,0x1a0ca6u,0x1a0c9au,0x1a0c8eu,0x1a0c82u,0x1a0c76u,0x1a0c6au,0x1a0c5eu,0x1a0c52u,0x1a0c46u,
  0x1a0c3au,0x1a0c2eu,0x1a0c22u,0x1a0c16u,0x1a0c0au,0x1a0bfeu,0x1a0bf2u,0x1a0be6u,0x1a0bdau,0x1a0bceu,0x1a0bc2u,0x1a0bb6u,0x1a0baau,0x1a0b9eu,0x1a0b92u,0x1a0cf7u,
  0x1a0d63u,0xf3510u,0xf38f8u,0xf38d0u,0xf38a8u,0xf3880u,0xf3858u,0xf3830u,0xf3808u,0xf37e0u,0xf37b8u,0xf3790u,0xf3768u,0xf3740u,0xf3718u,0xf36f0u,
  0xf36c8u,0xf36a0u,0xf3678u,0x1a0f76u,0x1a0f6au,0x1a0f5eu,0x1a0f52u,0x1a0fa3u,0x1a0fb3u,0xf3438u,0xf3420u,0xf3408u,0xf3408u,0xe4230u,0xe4230u,0x1a0e2au,
  0x1a0e1eu,0x1a0e1eu,0x1a0e12u,0x1a0e5bu,0xf34f8u,0xf34e0u,0xf34c8u,0xf34c8u,0xf3650u,0xf3628u,0xf3600u,0xf35d8u,0xf35b0u,0xf3588u,0xf3560u,0xf3538u,
  0xf3510u,0x1a109eu,0x1a1092u,0x1a1086u,0x1a107au,0x1a106eu,0x1a1062u,0x1a10cbu,0x1a10e3u,0xf34c8u,0xf34b0u,0xf3498u,0xf3480u,0xf3468u,0xf3450u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0x1a12cau,0x1a12beu,0x1a12b2u,0x1a12a6u,0x1a129au,0x1a128eu,0x1a1282u,0x1a1276u,0x1a126au,0x1a125eu,0x1a1252u,0x1a1246u,0x1a123au,
  0x1a122eu,0x1a1222u,0x1a1216u,0x1a120au,0x1a11feu,0x1a11f2u,0x1a11e6u,0x1a11dau,0x1a11ceu,0x1a11c2u,0x1a11b6u,0x1a11aau,0x1a119eu,0x1a1192u,0x1a12f7u,0x1a1363u,
  0xf3510u,0xf38f8u,0xf38d0u,0xf38a8u,0xf3880u,0xf3858u,0xf3830u,0xf3808u,0xf37e0u,0xf37b8u,0xf3790u,0xf3768u,0xf3740u,0xf3718u,0xf36f0u,0xf36c8u,
  0xf36a0u,0xf3678u,0xf3420u,0xf3408u,0x1a148au,0x1a147eu,0x1a147eu,0x1a1472u,0x1a14bbu,0xf34f8u,0xf34e0u,0xf34c8u,0xf34c8u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0x1a1788u,0x1a177cu,0x1a1770u,0x1a1764u,0x1a1758u,0x1a174cu,0x1a17b5u,0x1a17cdu,0xf34c8u,0xf34b0u,0xf3498u,0xf3480u,0xf3468u,0xf3450u,0xe4230u,
  0xe4230u,0x1a168du,0x1a1685u,0x1a1685u,0x1a16c7u,0x1a16d3u,0x1a1610u,0x1a1604u,0x1a15f8u,0x1a15ecu,0x1a163du,0x1a164du,0xf3408u,0xf3438u,0xf38f8u,0xf38d0u,
  0xf38a8u,0xf3880u,0xf3858u,0xf3830u,0xf3808u,0xf37e0u,0xf37b8u,0xf3790u,0xf3768u,0xf3740u,0xf3718u,0xf36f0u,0xf36c8u,0xf36a0u,0xf3678u,0xf3650u,
  0xf3628u,0xf3600u,0xf35d8u,0xf35b0u,0xf3588u,0xf3560u,0xf3538u,0xf3510u,0xe4230u,0xe4230u,0x1a180bu,0x1a1803u,0x1a1803u,0x1a1845u,0x1a1851u,0xf34f8u,
  0xf34e0u,0xf34c8u,0xf34c8u,0xe4230u,0xe4230u,0x1a1afdu,0x1a1af5u,0x1a1af5u,0x1a1af5u,0x1a1b37u,0x1a1b47u,0x1a1a04u,0x1a19f8u,0x1a19ecu,0x1a19e0u,0x1a19d4u,
  0x1a19c8u,0x1a19bcu,0x1a19b0u,0x1a19a4u,0x1a1998u,0x1a198cu,0x1a1980u,0x1a1974u,0x1a1968u,0x1a195cu,0x1a1950u,0x1a1944u,0x1a1938u,0x1a192cu,0x1a1920u,0x1a1914u,
  0x1a1908u,0x1a18fcu,0x1a18f0u,0x1a18e4u,0x1a18d8u,0x1a18ccu,0x1a1a31u,0x1a1a9du,0xf3510u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x1a1c58u,0x1a1c50u,0x1a1c50u,0x1a1c50u,0x1a1c92u,0x1a1ca2u,0x1a1be4u,0x1a1bd8u,0x1a1bd8u,0x1a1bccu,0x1a1c15u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xf5860u,0xf5860u,0xf5860u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xf5909u,0xf5909u,0xf5908u,0xf5908u,0xf5908u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xf5909u,0xf5908u,0xf5908u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf5860u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf5909u,
  0xf5909u,0xf5908u,0xf5908u,0xf5908u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xf5909u,0xf5908u,0xf5908u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xf5868u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf31f8u,0xf2fbcu,0xf2fbcu,0xf31e8u,0xf3cf4u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xf3cf4u,0xf4638u,0xf2fbcu,0xf3268u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf7978u,0xf6b70u,
  0xf5d68u,0xf2170u,0xf2170u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xf2140u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x159590u,0x159594u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x159598u,0x159598u,0x159598u,0x1a64f3u,0x1a64d4u,0x1a64b5u,0x1a6496u,0x1a6477u,
  0x1a6458u,0x1a6439u,0x1a641au,0x1a63fbu,0x1a63dcu,0x1a63bdu,0x1a639eu,0x1a6531u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0x1595a0u,0x1595a4u,0x1595a8u,0xe9cb0u,0xe9cb0u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,0xe4230u,
  0xe4230u,0xe4230u,0xe4230u,0x1595b4u,0x1595b8u,0x1595acu,0x1595b0u,0x1595b0u,0x95a30u,0x95a40u,0x95a50u,0x95a60u,0x95a70u,0x95a80u,0x95a90u,0x95ae0u,
  0x95ad0u,0x95ac0u,0x95ab0u,0x95aa0u,0x95af0u,0x95b00u,0x95b10u,0x95b20u,0x95b30u,0x16cf18u,0x159640u,0x159638u,0x1a6b4du,0x15963cu,0x1595b8u,0x1595b4u,
  0x1595b4u,0x1a9f0cu,0x1aa784u,0x1a713cu,0x1a7111u,0x1a711du,0x159644u,0x159644u,0x159644u,0x159648u,0x1596c0u,0x1596bcu,0x1596b8u,0x1596b8u,0x159650u,0x159650u,
  0x15964cu,0x15964cu,0x1a98d8u,0x1a98d8u,0x1aa734u,0x1aa734u,0x16d2d0u,0x16d2d0u,0x159720u,0x159720u,0x159720u,0x15971cu,0x15971cu,0x15c490u,0x15c490u,0x159728u,
  0x159728u,0x159728u,0x159724u,0x159724u,0x159724u,0x15972cu,0x15972cu,0x159738u,0x30u,0x159640u,0x15972cu,0x16cf18u,0x16cf18u,0x159724u,0x159720u,0x1a72ccu,
  0x1a7299u,0x159728u,0x1a72a5u,0x159644u,0x159644u,0x159644u,0x159648u,0x1a9f0cu,0x1aa784u,0x1596c0u,0x1596bcu,0x1596b8u,0x1596b8u,0x159650u,0x159650u,0x15964cu,
  0x15964cu,0x95b20u,0x60u,0x50u,0x1595a8u,0x30u,0x159730u,0x16cf24u,0x16cf24u,0x16cf1cu,0x16cf1cu,0x16cf1cu,0x95a20u,0x95a20u,0x95a20u,0x95a20u,
  0x95a20u,0x95a20u,0x95b6cu,0x959b0u,0x959b0u,0x95a00u,0x95a00u,0x959f0u,0x959f0u,0x959e0u,0x959e0u,0x959d0u,0x959d0u,0x95a10u,0x95a10u,0x95a10u,
  0x95a10u,0x95a10u,0x95a10u,0x959c0u,0x959c0u,0x95b80u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x95a20u,0x95a20u,0x95a20u,0x95a20u,0x95a20u,0x95a20u,
  0x95b94u,0x959b0u,0x959b0u,0x95a00u,0x95a00u,0x959f0u,0x959f0u,0x959e0u,0x959e0u,0x959d0u,0x959d0u,0x95a10u,0x95a10u,0x95a10u,0x95a10u,0x95a10u,
  0x95a10u,0x959c0u,0x959c0u,0x95ba8u,0x159738u,0x30u,0x16cf1cu,0x16cf1cu,0x16cf1cu,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x95b30u,0x95af0u,
  0x16cf18u,0x16cf18u,0x30u,0x16cf1cu,0x16cf1cu,0x159730u,0x16cf24u,0x16cf24u,0x159730u,0x16cf24u,0x16cf24u,0x959b0u,0x95a00u,0x959f0u,0x959e0u,0x959d0u,
  0x95a10u,0x95a10u,0x95a10u,0x95a10u,0x95a10u,0x95a10u,0x959c0u,0x95bbcu,0x159738u,0x30u,0x30u,0x16cf1cu,0x16cf1cu,0x16cf1cu,0x16cf1cu,0x16cf1cu,
  0x95b30u,0x95b20u,0x60u,0x50u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x959b0u,0x95a00u,0x959f0u,0x959e0u,0x959d0u,0x95a10u,0x95a10u,
  0x95a10u,0x95a10u,0x95a10u,0x95a10u,0x959c0u,0x95bd0u,0x159738u,0x16cf1cu,0x16cf1cu,0x95b30u,0x95b20u,0x60u,0x50u,0x1595a8u,0x16cf18u,0x16cf18u,
  0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x30u,0x30u,0x95af0u,0x16cf18u,0x16cf18u,0x30u,0x159730u,0x16cf24u,0x16cf24u,0x16cf1cu,0x16cf1cu,0x16cf1cu,
  0x95ca0u,0x95ca0u,0x95c90u,0x95c90u,0x95c80u,0x95c80u,0x95c70u,0x95c70u,0x95c60u,0x95c60u,0x16cf1cu,0x16cf1cu,0x95b30u,0x95b20u,0x60u,0x50u,
  0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x50u,0x60u,0x70u,0x159774u,0x159774u,0x159774u,0x159774u,0x159778u,
  0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x15977cu,0x15977cu,0x95cc0u,0x95cc0u,0x95cb0u,0x95cb0u,0x4aac0u,0x16cf28u,0x16cf24u,0x959b0u,
  0x959c0u,0x959d0u,0x959e0u,0x959f0u,0x16cf1cu,0x95a00u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,
  0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x70u,0x70u,0x159778u,0x159788u,0x159788u,0x159780u,0x159774u,0x159774u,0x159774u,0x159774u,0x159784u,
  0x159784u,0x15973cu,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x15a868u,0x159768u,0x159764u,0x159744u,
  0x159740u,0x159724u,0x15976cu,0x1ab874u,0x1ad004u,0x159770u,0x159770u,0x16cf18u,0x16cf18u,0x16cf18u,0x1595a8u,0x95b30u,0x95b20u,0x4ab00u,0x177cu,0x176cu,
  0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x1784u,0x70u,0x70u,0x70u,0x95bf0u,0x159774u,0x159774u,0x159778u,0x159778u,0x159778u,0x159778u,
  0x159778u,0x159788u,0x159788u,0x159788u,0x1a7d2cu,0x1a7adcu,0x1a7690u,0x1a73b4u,0x95c14u,0x15973cu,0x159774u,0x159774u,0x159778u,0x159778u,0x159778u,0x159778u,
  0x159778u,0x176cu,0x4ab40u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x70u,0x70u,0x70u,0x1595a8u,0x1595a8u,0x159774u,0x15973cu,0x159778u,
  0x159778u,0x159778u,0x159778u,0x15a864u,0x15a860u,0x15a860u,0x15a868u,0x159768u,0x159764u,0x159744u,0x159740u,0x159724u,0x15976cu,0x15976cu,0x15976cu,0x15976cu,
  0x1ab874u,0x1ab874u,0x1ab874u,0x1ab874u,0x1ad004u,0x1ad004u,0x1ad004u,0x1ad004u,0x95c08u,0x159770u,0x159770u,0x159770u,0x159770u,0x159770u,0x16cf18u,0x16cf18u,
  0x16cf18u,0x16cf18u,0x1a7d2cu,0x15976cu,0x1ab874u,0x1ad004u,0x1ad004u,0x95c20u,0x159770u,0x159770u,0x1a7d2cu,0x1a7adcu,0x1764u,0x1764u,0x1a7690u,0x1a73b4u,
  0x95c2cu,0x1790u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x70u,0x70u,0x70u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,
  0x159778u,0x159774u,0x159774u,0x159774u,0x1774u,0x1774u,0x70u,0x159774u,0x159774u,0x159778u,0x159778u,0x159778u,0x159778u,0x15a864u,0x15a860u,0x15a860u,
  0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x15a868u,0x159768u,0x159764u,0x159744u,0x159740u,0x159724u,0x15976cu,0x15976cu,0x15976cu,0x159770u,0x159770u,0x159770u,
  0x1ab874u,0x1ab874u,0x1ab874u,0x1ad004u,0x1ad004u,0x1ad004u,0x70u,0x70u,0x159774u,0x159774u,0x159774u,0x159774u,0x159778u,0x159778u,0x159778u,0x159778u,
  0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x1778u,0x1778u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x95c38u,0x16cf18u,
  0x16cf18u,0x16cf18u,0x70u,0x70u,0x159774u,0x159774u,0x159774u,0x159774u,0x159774u,0x159774u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,
  0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x1770u,0x1770u,0x95c44u,0x1595a8u,0x159774u,0x159774u,0x159774u,0x159774u,0x159778u,
  0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x70u,0x70u,0x70u,
  0x159738u,0x159648u,0x1596c0u,0x1596bcu,0x1596b8u,0x1596b8u,0x159650u,0x159650u,0x15964cu,0x15964cu,0x15976cu,0x159790u,0x16d2d0u,0x15978cu,0x15a868u,0x159770u,
  0x159770u,0x159778u,0x177cu,0x15a860u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x4ab40u,0x4ab40u,0x4ab40u,0x4ab40u,0x95b30u,0x95b20u,0x16cf18u,0x16cf18u,
  0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x1784u,0x70u,0x159780u,0x16cf28u,0x16cf24u,0x16cf1cu,0x159794u,0x159774u,0x159774u,0x159778u,0x159778u,
  0x159778u,0x159720u,0x15971cu,0x15978cu,0x15978cu,0x159790u,0x159790u,0x159738u,0x159738u,0x159778u,0x159778u,0x159780u,0x159794u,0x159794u,0x16cf28u,0x16cf24u,
  0x16cf1cu,0x1acbb0u,0x1acae8u,0x15973cu,0x16cf18u,0x16cf18u,0x16cf18u,0x159738u,0x159648u,0x1596c0u,0x1596bcu,0x1596b8u,0x1596b8u,0x159650u,0x159650u,0x15964cu,
  0x15964cu,0x15976cu,0x16d2d0u,0x159790u,0x15a868u,0x159770u,0x15a794u,0x16cf2cu,0x16cf2cu,0x159640u,0x15971cu,0x15971cu,0x15971cu,0x15978cu,0x15978cu,0x171851u,
  0x1acbb0u,0x1acae8u,0x15973cu,0x95b30u,0x95b20u,0x16cf18u,0x16cf18u,0x16cf18u,0x70u,0x159774u,0x159774u,0x159778u,0x159778u,0x159778u,0x159780u,0x16cf28u,
  0x16cf24u,0x16cf1cu,0x15971cu,0x15978cu,0x15978cu,0x159790u,0x159738u,0x159738u,0x159780u,0x16cf18u,0x16cf28u,0x16cf24u,0x16cf1cu,0x95b00u,0x15a794u,0x159778u,
  0x159778u,0x15973cu,0x16cf18u,0x16cf18u,0x70u,0x70u,0x159774u,0x159774u,0x159774u,0x159774u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,
  0x159778u,0x159778u,0x16cf2cu,0x16cf2cu,0x159640u,0x15971cu,0x15971cu,0x15971cu,0x15978cu,0x171851u,0x159720u,0x159790u,0x15a834u,0x15a834u,0x95c60u,0x15973cu,
  0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x70u,0x70u,0x159774u,0x159774u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x159778u,0x95a20u,
  0x95a40u,0x95a40u,0x95a50u,0x95a50u,0x959b0u,0x16cf40u,0x16cf24u,0x16cf30u,0x95a10u,0x16cf20u,0x16cf1cu,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,
  0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x95640u,0x95640u,0x16cf18u,0x16cf18u,0x95630u,0x95630u,0x16cf20u,0x95a40u,0x95a40u,0x95a40u,
  0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,
  0x95a50u,0x95ab0u,0x95ab0u,0x16cf20u,0x16cf1cu,0x95670u,0x95680u,0x95660u,0x95650u,0x16cf70u,0x95cd0u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,
  0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,
  0x95a40u,0x95a50u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95ab0u,0x95690u,0x956ccu,0x956c8u,0x956c4u,0x956c0u,
  0x956bcu,0x956b8u,0x956b4u,0x956b0u,0x956acu,0x956a8u,0x956a4u,0x956a0u,0x16cf1cu,0x16cf18u,0x95670u,0x95aa0u,0x95690u,0x95ab0u,0x95a40u,0x95a40u,
  0x95a40u,0x95a50u,0x95a50u,0x95a50u,0x956acu,0x956a8u,0x956a4u,0x956c0u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x956b0u,0x956b0u,0x95a50u,0x95a50u,
  0x95a50u,0x95a50u,0x956a0u,0x956a0u,0x956dcu,0x956d8u,0x956d4u,0x956d0u,0x956d0u,0x95670u,0x956a0u,0x956a0u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,
  0x956dcu,0x956d8u,0x956d4u,0x956d0u,0x956d0u,0x956d0u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x956ccu,0x956c8u,0x956c4u,0x956c0u,0x956c0u,0x956c0u,
  0x95a90u,0x95a90u,0x956bcu,0x956b8u,0x956b4u,0x956b0u,0x956b0u,0x956b0u,0x95670u,0x95650u,0x95650u,0x95650u,0x95680u,0x95680u,0x16cf18u,0x16cf18u,
  0x16cf18u,0x16cf18u,0x956d0u,0x956c0u,0x956b0u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x956a0u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95660u,0x95660u,
  0x16cf20u,0x95680u,0x16cf70u,0x16cf18u,0x95650u,0x16cfb8u,0x16cfb0u,0x16cfb0u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,
  0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cfb0u,0x16cfb0u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,
  0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,
  0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x95848u,0x95840u,0x95838u,0x95830u,0x957b0u,0x957c0u,0x957d0u,0x957e0u,
  0x957a0u,0x95790u,0x95780u,0x95770u,0x95760u,0x95750u,0x95740u,0x95730u,0x95720u,0x95710u,0x95700u,0x956f0u,0x956e0u,0x16cf18u,0x16cf18u,0x16cf18u,
  0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x95a50u,0x957f0u,0x95800u,0x95810u,0x95820u,0x95a60u,0x16cfd0u,
  0x16cfd0u,0x16cfd0u,0x95d1cu,0x95d14u,0x95d10u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,
  0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x9584cu,0x95848u,0x95844u,0x95840u,0x9583cu,0x95838u,0x95834u,0x95830u,0x16d040u,
  0x16cf24u,0x16cfe0u,0x95850u,0x16d048u,0x95990u,0x95720u,0x959a0u,0x95740u,0x956e0u,0x95700u,0x95730u,0x956f0u,0x95ac0u,0x95ac0u,0x95750u,0x95750u,
  0x95710u,0x95710u,0x95ae0u,0x95ae0u,0x16cf18u,0x16cf18u,0x16cf18u,0x95a50u,0x95a50u,0x95a30u,0x95a30u,0x95a30u,0x16cf20u,0x1acae8u,0x16cf1cu,0x16cf18u,
  0x95730u,0x956f0u,0x16d038u,0x95860u,0x95990u,0x16d040u,0x16d040u,0x16d040u,0x16cf24u,0x16cf24u,0x16cf24u,0x16cfe0u,0x16cfe0u,0x16cfe0u,0x959a0u,0x959a0u,
  0x95850u,0x95850u,0x95850u,0x95740u,0x95700u,0x957c0u,0x959a0u,0x16d040u,0x16d040u,0x16cf24u,0x16cf24u,0x16cfe0u,0x16cfe0u,0x16cfe0u,0x95850u,0x95850u,
  0x95850u,0x16cf18u,0x16cf18u,0x95720u,0x956e0u,0x16d030u,0x95870u,0x95990u,0x95990u,0x95880u,0x957b0u,0x957a0u,0x95790u,0x957c0u,0x95870u,0x95860u,
  0x16cf18u,0x95770u,0x95990u,0x16cfe0u,0x959a0u,0x95850u,0x16d040u,0x16d040u,0x16cf24u,0x16cf24u,0x95a40u,0x95820u,0x95a50u,0x95a50u,0x95a90u,0x958bcu,
  0x958acu,0x958b8u,0x958a8u,0x958a4u,0x958b4u,0x958b0u,0x958b0u,0x958b0u,0x958a0u,0x958a0u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cadcu,0x15cadcu,
  0x15cadcu,0x15cadcu,0x15cef8u,0x15cef8u,0x15cef8u,0x15cef8u,0x15cefcu,0x15cefcu,0x15cefcu,0x15cefcu,0x16cfe0u,0x16d028u,0x95ab0u,0x95800u,0x95a80u,0x95a60u,
  0x95a60u,0x95ad0u,0x95890u,0x16cf18u,0x95880u,0x958dcu,0x958d4u,0x958d8u,0x958d0u,0x958d0u,0x959c0u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cef8u,
  0x15cef8u,0x15cef8u,0x15cef8u,0x16d020u,0x16d020u,0x95af0u,0x957f0u,0x95ab0u,0x958c0u,0x95a40u,0x95a40u,0x95a40u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,
  0x16d040u,0x16cf24u,0x16cfe0u,0x16cf18u,0x16cf18u,0x1aa6c4u,0x95910u,0x95a60u,0x95a40u,0x95a40u,0x95a50u,0x95a50u,0x95900u,0x95900u,0x95908u,0x958f8u,
  0x958f0u,0x958f0u,0x16cff0u,0x16cff0u,0x16cff0u,0x16cff0u,0x958d8u,0x958d8u,0x958dcu,0x958dcu,0x958d4u,0x958d4u,0x958d0u,0x958d0u,0x16cff8u,0x16cff8u,
  0x16cff8u,0x16cff8u,0x16cff8u,0x16cff8u,0x16cff8u,0x16cff8u,0x16d000u,0x16d000u,0x16d000u,0x16d000u,0x95ab0u,0x957e0u,0x95880u,0x9595cu,0x95958u,0x95954u,
  0x95950u,0x95950u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cef8u,0x15cef8u,0x15cef8u,0x15cef8u,0x16d018u,0x16d018u,0x16cfe0u,0x95940u,0x95930u,0x95810u,
  0x95a40u,0x95a40u,0x95a40u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x958c0u,0x95890u,0x16cf18u,0x95920u,0x95920u,0x15cad8u,0x15cad8u,0x15cef8u,0x15cef8u,
  0x16d010u,0x16d010u,0x16cfe0u,0x95a00u,0x95a90u,0x95a90u,0x95970u,0x95ab0u,0x95ab0u,0x95930u,0x95880u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,
  0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95960u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,
  0x95a40u,0x95a40u,0x95a40u,0x95920u,0x16cf20u,0x16cf18u,0x957d0u,0x957d0u,0x95a40u,0x95a40u,0x95a50u,0x95a50u,0x959f0u,0x959d0u,0x958bcu,0x958acu,
  0x958b8u,0x958a8u,0x958a4u,0x958b4u,0x958b0u,0x958b0u,0x958b0u,0x958a0u,0x958a0u,0x15cadcu,0x15cadcu,0x15cadcu,0x15cadcu,0x15cefcu,0x15cefcu,0x15cefcu,
  0x15cefcu,0x16cfe0u,0x16d008u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cef8u,0x15cef8u,0x15cef8u,0x15cef8u,0x15cef8u,0x15cef8u,0x95960u,
  0x95ab0u,0x957e0u,0x95880u,0x9595cu,0x95958u,0x95954u,0x95950u,0x95950u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cef8u,0x15cef8u,0x15cef8u,0x15cef8u,
  0x16d018u,0x16d018u,0x16cfe0u,0x95940u,0x95930u,0x95810u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,
  0x95a50u,0x95a50u,0x958c0u,0x95890u,0x16cf18u,0x95920u,0x95920u,0x16d008u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cef8u,0x15cef8u,0x15cef8u,0x15cef8u,
  0x16d010u,0x16d010u,0x16cfe0u,0x16cfe0u,0x95a00u,0x95a90u,0x95a90u,0x95970u,0x95ab0u,0x95ab0u,0x95930u,0x95880u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,
  0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95988u,0x95984u,
  0x95980u,0x16d018u,0x16d018u,0x16cfe0u,0x95910u,0x957e0u,0x16cf18u,0x957d0u,0x957d0u,0x95a40u,0x95a40u,0x95a50u,0x95a50u,0x959f0u,0x959d0u,0x958bcu,
  0x958acu,0x958b8u,0x958a8u,0x958a4u,0x958b4u,0x958b0u,0x958b0u,0x958b0u,0x958a0u,0x958a0u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cad8u,0x15cad8u,
  0x15cad8u,0x15cad8u,0x15cadcu,0x15cadcu,0x15cadcu,0x15cadcu,0x15cef8u,0x15cef8u,0x15cef8u,0x15cef8u,0x15cef8u,0x15cef8u,0x15cef8u,0x15cef8u,0x15cefcu,0x15cefcu,
  0x15cefcu,0x15cefcu,0x957c0u,0x957b0u,0x16cf20u,0x16cf18u,0x16cf18u,0x959b0u,0x959b0u,0x95780u,0x95780u,0x95780u,0x95790u,0x95790u,0x959e0u,0x95a40u,
  0x95a40u,0x95a40u,0x95a40u,0x95a40u,0x957a0u,0x957a0u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95a50u,0x95770u,0x95980u,0x95980u,0x958c0u,0x9598cu,
  0x15cad8u,0x16d070u,0x16d070u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16cf18u,0x16d074u,
};

void pvl_apply_relocs(void) {
    uint32_t i;
#if SXG_HIGH_ARENA
    uint32_t base = pvl_guest_base;
#else
    uint32_t base = (uint32_t)(uintptr_t)g_arena;
#endif
    for (i = 0; i < 9515u; ++i) {
        uint32_t value = base + g_pvl_reloc_t[i];
        memcpy((void *)(g_arena + g_pvl_reloc_s[i]), &value, 4);
    }
}

static void pvl_patch_fn(uint32_t off, void *fn) {
    uint32_t value = pvl_low_function_thunk(fn);
    memcpy((void *)(g_arena + off), &value, 4);
}
void pvl_patch_function_tables(void) {
    pvl_off_C00E4230 = (int (*)[16384])(uintptr_t)pvl_host_ptr(*(uint32_t*)A(0xe4230u));
    pvl_patch_fn(0x95d78u, (void *)&pvl_PM_0);
    pvl_patch_fn(0x95d70u, (void *)&pvl_Control_0);
    pvl_patch_fn(0x95d54u, (void *)&unkserv_d);
    pvl_patch_fn(0x95d50u, (void *)&unkserv_c);
    pvl_patch_fn(0x95d4cu, (void *)&unkserv_b);
    pvl_patch_fn(0x95d48u, (void *)&unkserv_a);
    pvl_patch_fn(0x95d44u, (void *)&unkserv_9);
    pvl_patch_fn(0x95d40u, (void *)&unkserv_8);
    pvl_patch_fn(0x95d3cu, (void *)&unkserv_7);
    pvl_patch_fn(0x95d38u, (void *)&unkserv_6);
    pvl_patch_fn(0x95d34u, (void *)&unkserv_5);
    pvl_patch_fn(0x95d30u, (void *)&unkserv_4);
    pvl_patch_fn(0x95d2cu, (void *)&unkserv_3);
    pvl_patch_fn(0x95d28u, (void *)&unkserv_2);
    pvl_patch_fn(0x95d24u, (void *)&unkserv_1);
    pvl_patch_fn(0x95d20u, (void *)&unkserv_0);
    pvl_patch_fn(0x95edcu, (void *)&sub_C01AA718);
    pvl_patch_fn(0xe6858u, (void *)&sub_C01AA718);
    pvl_patch_fn(0xe72d4u, (void *)&sub_C0182B20);
    pvl_patch_fn(0xe72d0u, (void *)&sub_C01826A0);
    pvl_patch_fn(0xe72ccu, (void *)&sub_C01826B0);
    pvl_patch_fn(0xe72c8u, (void *)&sub_C0182690);
    pvl_patch_fn(0xe72a0u, (void *)&sub_C01AA718);
    pvl_patch_fn(0xe7c88u, (void *)&sub_C01AA718);
    pvl_patch_fn(0xe83f8u, (void *)&sub_C018AEB0);
    pvl_patch_fn(0xe83ecu, (void *)&sub_C018AE50);
    pvl_patch_fn(0xe83e0u, (void *)&sub_C018ADA0);
    pvl_patch_fn(0xe83d4u, (void *)&sub_C018ACF0);
    pvl_patch_fn(0xe83c8u, (void *)&sub_C018AC80);
    pvl_patch_fn(0xe83bcu, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe83b0u, (void *)&sub_C018AA80);
    pvl_patch_fn(0xe83a4u, (void *)&sub_C018A860);
    pvl_patch_fn(0xe8398u, (void *)&sub_C018A7D0);
    pvl_patch_fn(0xe838cu, (void *)&sub_C018A740);
    pvl_patch_fn(0xe859cu, (void *)&sub_C0193F10);
    pvl_patch_fn(0xe8590u, (void *)&sub_C0193FE0);
    pvl_patch_fn(0xe8584u, (void *)&sub_C018CE40);
    pvl_patch_fn(0xe8560u, (void *)&sub_C018C870);
    pvl_patch_fn(0xe8554u, (void *)&sub_C018C6F0);
    pvl_patch_fn(0xe8548u, (void *)&sub_C018C630);
    pvl_patch_fn(0xe853cu, (void *)&sub_C018C200);
    pvl_patch_fn(0xe8530u, (void *)&sub_C018C2F0);
    pvl_patch_fn(0xe8524u, (void *)&sub_C018C240);
    pvl_patch_fn(0xe84e8u, (void *)&sub_C018BCA0);
    pvl_patch_fn(0xe84dcu, (void *)&sub_C018BBF0);
    pvl_patch_fn(0xe8494u, (void *)&sub_C018BAE0);
    pvl_patch_fn(0xe8488u, (void *)&sub_C018BA20);
    pvl_patch_fn(0xe8470u, (void *)&sub_C018B720);
    pvl_patch_fn(0xe8464u, (void *)&sub_C018B5C0);
    pvl_patch_fn(0xe8458u, (void *)&sub_C018B560);
    pvl_patch_fn(0xe844cu, (void *)&sub_C018B400);
    pvl_patch_fn(0xe8428u, (void *)&sub_C018B210);
    pvl_patch_fn(0xe841cu, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8434u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8440u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe847cu, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe84a0u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe84acu, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe84b8u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe84c4u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe84d0u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe84f4u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8500u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe850cu, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8518u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe856cu, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8578u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe85a8u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe85b4u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe85c0u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe85ccu, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe85d8u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe85e4u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe85f0u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe85fcu, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8410u, (void *)&sub_C018B020);
    pvl_patch_fn(0xe8404u, (void *)&sub_C018AF10);
    pvl_patch_fn(0xe8608u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8614u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8620u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe862cu, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8638u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8644u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8650u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe865cu, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8668u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8674u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8680u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe868cu, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8698u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe86a4u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe86b0u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe86bcu, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe8b4cu, (void *)&sub_C017F8F0);
    pvl_patch_fn(0xe8b48u, (void *)&sub_C017EFD0);
    pvl_patch_fn(0xe8b44u, (void *)&sub_C017EFA0);
    pvl_patch_fn(0xe8b40u, (void *)&sub_C01A69E0);
    pvl_patch_fn(0xe8b3cu, (void *)&sub_C01A69B0);
    pvl_patch_fn(0xe8b38u, (void *)&sub_C0194520);
    pvl_patch_fn(0xe8b34u, (void *)&sub_C0194440);
    pvl_patch_fn(0xe8b30u, (void *)&sub_C01943B0);
    pvl_patch_fn(0xe8b2cu, (void *)&sub_C01942D0);
    pvl_patch_fn(0xe8b28u, (void *)&sub_C01941A0);
    pvl_patch_fn(0xe8b24u, (void *)&sub_C0193D90);
    pvl_patch_fn(0xe8b20u, (void *)&sub_C0193EC0);
    pvl_patch_fn(0xe8b1cu, (void *)&sub_C018CB80);
    pvl_patch_fn(0xe8b18u, (void *)&sub_C018CDB0);
    pvl_patch_fn(0xe8b14u, (void *)&sub_C018CD40);
    pvl_patch_fn(0xe8b10u, (void *)&sub_C018C8E0);
    pvl_patch_fn(0xe8b0cu, (void *)&sub_C018C7A0);
    pvl_patch_fn(0xe8b08u, (void *)&sub_C018C380);
    pvl_patch_fn(0xe8b04u, (void *)&sub_C018BD60);
    pvl_patch_fn(0xe8b00u, (void *)&sub_C018A450);
    pvl_patch_fn(0xe8afcu, (void *)&sub_C018BB60);
    pvl_patch_fn(0xe8af8u, (void *)&sub_C018B9D0);
    pvl_patch_fn(0xe8af4u, (void *)&sub_C018B980);
    pvl_patch_fn(0xe8af0u, (void *)&sub_C018B8A0);
    pvl_patch_fn(0xe8aecu, (void *)&sub_C018B850);
    pvl_patch_fn(0xe8ae8u, (void *)&sub_C018B800);
    pvl_patch_fn(0xe8ae4u, (void *)&sub_C018B7B0);
    pvl_patch_fn(0xe8ae0u, (void *)&sub_C018B690);
    pvl_patch_fn(0xe8adcu, (void *)&sub_C018B630);
    pvl_patch_fn(0xe8ad4u, (void *)&sub_C018AF10);
    pvl_patch_fn(0xe8ad8u, (void *)&sub_C018AF10);
    pvl_patch_fn(0xe8ad0u, (void *)&sub_C018A9F0);
    pvl_patch_fn(0xe8accu, (void *)&sub_C018A940);
    pvl_patch_fn(0xe8ac8u, (void *)&sub_C018A8F0);
    pvl_patch_fn(0xe8ac4u, (void *)&sub_C018A6A0);
    pvl_patch_fn(0xe8ac0u, (void *)&sub_C018A650);
    pvl_patch_fn(0xe8abcu, (void *)&sub_C018A600);
    pvl_patch_fn(0xe8ab8u, (void *)&sub_C01A4080);
    pvl_patch_fn(0xe9dc0u, (void *)&sub_C01AA718);
    pvl_patch_fn(0xe9df8u, (void *)&sub_C01AA718);
    pvl_patch_fn(0xf2f90u, (void *)&sub_C01AA718);
    pvl_patch_fn(0x1596b8u, (void *)&sub_C01A6E3C);
    pvl_patch_fn(0x159648u, (void *)&sub_C01A6DAC);
    pvl_patch_fn(0x15963cu, (void *)&sub_C01A9134);
}

/* public API */
/* Public API glue for the mechanical PVL C port and its 32-bit driver. */

void pvl_attach_arena(uint8_t *base) {
    g_arena = base;
#if SXG_HIGH_ARENA
    pvl_guest_base = (uint32_t)(uintptr_t)base;
#else
    pvl_guest_base = (uint32_t)(uintptr_t)base;
#endif
}
void pvl_arena_enter(uint8_t *base) {
    g_arena = base;
#if SXG_HIGH_ARENA
    pvl_guest_base = (uint32_t)(uintptr_t)base;
#else
    pvl_guest_base = (uint32_t)(uintptr_t)base;
#endif
    pvl_off_C00E4230 = (int (*)[16384])(uintptr_t)pvl_host_ptr(*(uint32_t*)A(0xe4230u));
}
void pvl_arena_leave(void) {
    uint32_t value = pvl_guest_ptr(pvl_off_C00E4230);
    memcpy((void *)(g_arena + 0xe4230u), &value, 4);
}
/* keep off_C00E4230 in a native-width global; the image field stores a 32-bit pointer */

int pvl_init_critical(void) { return (int)sub_C0171860(); }
int pvl_init_device(void) { return (int)sub_C0171870(); }
int pvl_dispatch(uint32_t cmd, uint32_t a1, uint32_t a2, uint32_t a3) {
    return sub_C0171910((int)cmd, (uint32_t *)(uintptr_t)a1, (int)a2, (char *)(uintptr_t)a3);
}
int pvl_render_state_init(void) { return sub_C01722C0(); }

int pvl_send_short(uint32_t packed) {
    return sub_C0171910(5, (uint32_t *)(uintptr_t)packed, 0, NULL);
}

int pvl_send_long(const uint8_t *data, uint32_t size) {
    uint8_t *sbuf = g_arena + 0x1B0000u;
    uint8_t *hdr = g_arena + 0x1B2000u;
    if (size > 0x10000u) size = 0x10000u;
    if (size) memcpy(sbuf, data, size);
#if SXG_HIGH_ARENA
    *(uint32_t *)(void *)hdr = pvl_guest_base + 0x1B0000u;
    *(uint32_t *)(void *)(hdr + 4) = size;
#else
    *(uint32_t *)(void *)hdr = (uint32_t)(uintptr_t)sbuf;
    *(uint32_t *)(void *)(hdr + 4) = size;
#endif
    return sub_C0171910(6, (uint32_t *)hdr, 0, NULL);
}

/* Render up to 2048 frames in 256-frame cadences, mirroring sxg_pvl_engine.cpp.
 * out_planes must hold 4 * 4096 int16 (one 2048-frame stereo plane per 0x2000-byte stride). */
int pvl_render_frames(uint32_t frames, int16_t *out_planes) {
    uint8_t *planes = g_arena + 0x1D0000u;
    uint8_t *desc = g_arena + 0x1DC000u;
    uint32_t rendered = 0;
    if (frames > 2048u) frames = 2048u;
    memset((void *)planes, 0, 0x8000u);
    while (rendered < frames) {
        uint32_t q = frames - rendered;
        if (q > 256u) q = 256u;
#if SXG_HIGH_ARENA
        uint32_t pd = pvl_guest_base + 0x1D0000u + rendered * 4u;
#else
        uint32_t pd = (uint32_t)(uintptr_t)(planes + rendered * 4u);
#endif
        memset((void *)desc, 0, 20u);
        *(uint32_t *)(void *)(desc + 0) = 0;
        *(uint32_t *)(void *)(desc + 4) = q;
        *(uint32_t *)(void *)(desc + 8) = 0;
        *(uint32_t *)(void *)(desc + 12) = pd;
        *(uint32_t *)(void *)(desc + 16) = 0;
        dword_C0159640 = 0;
        sub_C0171910(7, (uint32_t *)desc, 0, NULL);
        rendered += q;
    }
    if (out_planes) {
        uint32_t p;
        for (p = 0; p < 4u; ++p)
            memcpy(out_planes + (size_t)p * 4096u, planes + (size_t)p * 0x2000u,
                   (size_t)frames * 4u);
    }
    return 0;
}

/* portable generated-B port */
/* Portable port of the JIT-generated PVL master renderer (image offset 0x16EF00).
 * The original function is decoded at runtime from template 0x1A9F0C/0x1AA784.
 * It loops over backend 4-lane contexts, prepares five gain vectors from the
 * meter table, and calls the selected native SIMD kernel one frame at a time.
 */

typedef int (*pvl_kernel4_fn)(void*, int, void*, int);
int sub_C01A769E(); int sub_C01A7D3A(); int sub_C01A73C2(); int sub_C01A7AEA();

static inline uint32_t pvl_rd32(const void* p) {
    uint32_t v;
    memcpy(&v, p, 4);
    return v;
}
static inline float pvl_rdf(const void* p) {
    float v;
    memcpy(&v, p, 4);
    return v;
}

int pvl_generated_b(uintptr_t *planes, int a2_unused, int frames, int a4_timing) {
    (void)a2_unused;
    *((uint32_t *)(void *)(g_arena + 0x159738u)) = pvl_low_function_thunk((void *)&pvl_generated_a);
    (void)a4_timing;
    if (frames < 0) {
        return 0;
    }
#if PVL_NATIVE_X86_SIMD
    unsigned pvl_saved_mxcsr = _mm_getcsr();
    _mm_setcsr(0xbfa0u);
    int pvl_saved_round = fegetround();
#elif defined(__aarch64__)
    const uint64_t pvl_saved_fpcr = pvl_get_fpcr();
    pvl_set_fpcr((pvl_saved_fpcr & ~(PVL_FPCR_RMODE_MASK | PVL_FPCR_FZ_BIT)) |
                 ((uint64_t)2 << 22) | PVL_FPCR_FZ_BIT);
#else
    int pvl_saved_round = fegetround();
    fesetround(FE_DOWNWARD);
#endif
    uint8_t* arena = g_arena;
    const uint32_t groups = pvl_rd32(arena + 0x159780u);
    const float scale[4] = {
        pvl_rdf(arena + 0x95B00u), pvl_rdf(arena + 0x95B04u),
        pvl_rdf(arena + 0x95B08u), pvl_rdf(arena + 0x95B0Cu)};
    const float lo[4] = {
        pvl_rdf(arena + 0x95B20u), pvl_rdf(arena + 0x95B24u),
        pvl_rdf(arena + 0x95B28u), pvl_rdf(arena + 0x95B2Cu)};
    const float hi[4] = {
        pvl_rdf(arena + 0x95B30u), pvl_rdf(arena + 0x95B34u),
        pvl_rdf(arena + 0x95B38u), pvl_rdf(arena + 0x95B3Cu)};

    const uint32_t saved0 = pvl_rd32(arena + 0x16CF1Cu);
    const uint32_t saved2 = pvl_rd32(arena + 0x16CF24u);
    const uint32_t saved3 = pvl_rd32(arena + 0x16CF28u);

    for (uint32_t group = 0; group < groups; ++group) {
        uint8_t* ctx = arena + 0x70u + (size_t)group * 0x4AAE0u;
        const uint32_t flag1714 = pvl_rd32(ctx + 0x1714u);
        const uint32_t flag16fc = pvl_rd32(ctx + 0x16FCu);
        const uint32_t counter170c = pvl_rd32(ctx + 0x170Cu);
        int idle;
        if (flag1714 != 0 || flag16fc != 0 || counter170c != 0) {
            idle = 0;
        } else {
            int outside = 0;
            for (int lane = 0; lane < 4; ++lane) {
                const float v = pvl_rdf(ctx + 0x4AA90u + 4u * lane);
                if (v < lo[lane] || !(v <= hi[lane])) {
                    outside = 1;
                }
            }
            idle = !outside;
        }
        const uint32_t state1710 = pvl_rd32(ctx + 0x1710u);
        if (idle || state1710 == 15u) {
            int32_t v19 = (int32_t)pvl_rd32(ctx + 0x170Cu) - frames;
            if (v19 < 0) {
                v19 = 0;
            }
            memcpy(ctx + 0x170Cu, &v19, 4);
            if (pvl_rd32(arena + 0x15973Cu) != 0u) {
                for (int k = frames - 1; k >= 0; --k) {
                    sub_C01ACAE8();
                    sub_C01ACBB0();
                }
            }
            continue;
        }
        memcpy(ctx + 0x1714u, &(uint32_t){0}, 4);

        /* Build five float4 gain vectors from the 160-byte meter table. */
        __m128 vec[5];
        const int32_t* meter = (const int32_t*)(arena + 0x15A794u);
        const size_t base = (size_t)group * 4u;
        static const size_t pair_offsets[5] = {0u, 8u, 16u, 24u, 32u};
        for (int k = 0; k < 5; ++k) {
            float lanes[4];
            for (int lane = 0; lane < 4; ++lane) {
                const int32_t raw = meter[base + pair_offsets[k] + (size_t)lane];
                lanes[lane] = (float)raw * scale[lane];
            }
            vec[k] = pvl_mm_loadu_ps(lanes);
        }

        memcpy(arena + 0x16CF1Cu, &saved0, 4);
        memcpy(arena + 0x16CF24u, &saved2, 4);
        memcpy(arena + 0x16CF28u, &saved3, 4);
        PVL_SET_CTX(ctx);

        const uint32_t kernel = pvl_rd32(ctx + 0x16F8u);
#if SXG_HIGH_ARENA
        const uint32_t kernel_off = kernel - pvl_guest_base;
#else
        const uint32_t kernel_off = kernel - (uint32_t)(uintptr_t)arena;
#endif
        for (int frame = 0; frame < frames; ) {
            int chunk = frames - frame;
            if (chunk > 1) {
                chunk = 1;
            }
            if (kernel_off == 0x1A7690u || kernel_off == 0x1A769Eu) {
                ((pvl_kernel4_fn)(uintptr_t)(void*)&sub_C01A769E)(
                    (void*)planes, frame, (void*)&vec[0], chunk);
            } else if (kernel_off == 0x1A7D2Cu || kernel_off == 0x1A7D3Au) {
                ((pvl_kernel4_fn)(uintptr_t)(void*)&sub_C01A7D3A)(
                    (void*)planes, frame, (void*)&vec[0], chunk);
            } else if (kernel_off == 0x1A769Au || kernel_off == 0x1A76A1u) {
                ((pvl_kernel4_fn)(uintptr_t)(void*)&sub_C01A769E)(
                    (void*)planes, frame, (void*)&vec[0], chunk);
            } else if (kernel_off == 0x1A73B4u || kernel_off == 0x1A73C2u) {
                sub_C01A73C2(planes, frame);
            } else if (kernel_off == 0x1A7ADCu || kernel_off == 0x1A7AEAu) {
                sub_C01A7AEA(planes, frame);
            } else {
                /* Unknown kernel variant: avoid silent state corruption. */
                break;
            }
            frame += chunk;
        }
        /* Original B does not restore the playback counters after each
         * group; it reloads them for the next active group, which is done
         * above. */
    }
    uint32_t elapsed = pvl_rd32(arena + 0x16CF2Cu);
    elapsed += (uint32_t)frames;
    memcpy(arena + 0x16CF2Cu, &elapsed, 4);
#if PVL_NATIVE_X86_SIMD
    (void)pvl_saved_round;
    _mm_setcsr(pvl_saved_mxcsr);
#elif defined(__aarch64__)
    pvl_set_fpcr(pvl_saved_fpcr);
#else
    fesetround(pvl_saved_round);
#endif
    return 0;
}





/* generated A port */
unsigned int pvl_generated_a(void);
/* Portable port of JIT-generated PVL voice/model kernel A (image offset 0x16D2D0). */
unsigned int pvl_generated_a(void)
{
  __m128 v0; // xmm0
  __m128 v1; // xmm4
  __m128 v2; // xmm5
  __m128 v3; // xmm2
  __m128 v4; // xmm6
  __m128 v5; // xmm1
  __m128 v6; // xmm1
  __m128 v7; // xmm0
  __m64 v8; // mm0
  __m128 v9; // xmm2
  int *v10; // esi
  __m64 v11; // mm1
  __m64 v12; // mm0
  int v13; // eax
  __m64 v14; // mm0
  unsigned int v15; // ecx
  int v16; // eax
  __m128 v17; // xmm0
  __m128 v18; // xmm2
  __m128 v19; // xmm1
  int v20; // eax
  __m128 v21; // xmm2
  unsigned int v22; // ecx
  __m128 v23; // xmm1
  __m128 v24; // xmm5
  __m128 v25; // xmm0
  __m64 v26; // mm0
  __m128 v27; // xmm2
  int *v28; // esi
  __m64 v29; // mm1
  __m64 v30; // mm0
  int v31; // eax
  __m64 v32; // mm0
  unsigned int v33; // ecx
  int v34; // eax
  __m128 v35; // xmm0
  __m128 v36; // xmm2
  __m128 v37; // xmm1
  int v38; // eax
  __m128 v39; // xmm2
  unsigned int v40; // ecx
  __m128 v41; // xmm1
  __m128 v42; // xmm0
  __m64 v43; // mm0
  __m128 v44; // xmm2
  int *v45; // esi
  __m64 v46; // mm1
  __m64 v47; // mm0
  int v48; // eax
  __m64 v49; // mm0
  unsigned int v50; // ecx
  int v51; // eax
  __m128 v52; // xmm0
  __m128 v53; // xmm2
  __m128 v54; // xmm1
  int v55; // eax
  __m128 v56; // xmm2
  unsigned int v57; // ecx
  __m128 v58; // xmm1
  __m128 v59; // xmm5
  __m128 v60; // xmm0
  __m64 v61; // mm0
  __m128 v62; // xmm2
  int *v63; // esi
  __m64 v64; // mm1
  __m64 v65; // mm0
  int v66; // eax
  __m64 v67; // mm0
  unsigned int v68; // ecx
  int v69; // eax
  __m128 v70; // xmm0
  __m128 v71; // xmm2
  __m128 v72; // xmm1
  int v73; // eax
  __m128 v74; // xmm2
  unsigned int v75; // ecx
  __m128 v76; // xmm1
  __m128 v77; // xmm0
  __m64 v78; // mm0
  __m128 v79; // xmm2
  int *v80; // esi
  __m64 v81; // mm1
  __m64 v82; // mm0
  int v83; // eax
  __m64 v84; // mm0
  unsigned int v85; // ecx
  int v86; // eax
  __m128 v87; // xmm0
  __m128 v88; // xmm2
  __m128 v89; // xmm1
  int v90; // eax
  __m128 v91; // xmm2
  unsigned int v92; // ecx
  __m128 v93; // xmm1
  __m128 v94; // xmm5
  __m128 v95; // xmm0
  __m64 v96; // mm0
  __m128 v97; // xmm2
  int *v98; // esi
  __m64 v99; // mm1
  __m64 v100; // mm0
  int v101; // eax
  __m64 v102; // mm0
  unsigned int v103; // ecx
  int v104; // eax
  __m128 v105; // xmm0
  __m128 v106; // xmm2
  __m128 v107; // xmm1
  int v108; // eax
  __m128 v109; // xmm2
  unsigned int v110; // ecx
  __m128 v111; // xmm1
  __m128 v112; // xmm0
  __m64 v113; // mm0
  __m128 v114; // xmm2
  int *v115; // esi
  __m64 v116; // mm1
  __m64 v117; // mm0
  int v118; // eax
  __m64 v119; // mm0
  unsigned int v120; // ecx
  int v121; // eax
  __m128 v122; // xmm0
  __m128 v123; // xmm2
  __m128 v124; // xmm1
  int v125; // eax
  __m128 v126; // xmm2
  unsigned int v127; // ecx
  __m128 v128; // xmm1
  __m128 v129; // xmm5
  __m128 v130; // xmm0
  __m64 v131; // mm0
  __m128 v132; // xmm2
  int *v133; // esi
  __m64 v134; // mm1
  __m64 v135; // mm0
  int v136; // eax
  __m64 v137; // mm0
  unsigned int v138; // ecx
  int v139; // eax
  __m128 v140; // xmm0
  __m128 v141; // xmm2
  __m128 v142; // xmm1
  int v143; // eax
  __m128 v144; // xmm2
  unsigned int v145; // ecx
  __m128 v146; // xmm1
  __m128 *v147; // edi
  __m128 v148; // xmm4
  __m128 v149; // xmm7
  __m128 v150; // xmm1
  __m128 v151; // xmm5
  __m128 v152; // xmm3
  __m128 m128_i128; // xmm7
  __m128 v154; // xmm1
  __m128 v155; // xmm6
  __m128 v156; // xmm3
  __m128 v157; // xmm5
  __m128 v158; // xmm4
  int *v159; // edi
  __m128 v160; // xmm0
  __m128 v161; // xmm1
  __m128 v162; // xmm0
  __m64 v163; // mm0
  __m128 v164; // xmm2
  __m64 v165; // mm1
  __m64 v166; // mm0
  int v167; // eax
  __m128 v168; // xmm2
  __m64 v169; // mm1
  int v170; // ecx
  int v171; // edx
  int v172; // eax
  int v173; // edx
  int v174; // ecx
  int v175; // eax
  int v176; // ecx
  int v177; // esi
  int v178; // edx
  int v179; // eax
  int v180; // esi
  int v181; // edx
  int v182; // ecx
  __m128 v183; // xmm2
  __m128 v184; // xmm2
  __m128 v185; // xmm1
  __m128 v186; // xmm3
  __m64 v187; // mm0
  __m64 v188; // mm1
  int v189; // ecx
  int v190; // eax
  int v191; // ecx
  double v192; // st6
  double v193; // st5
  double v194; // st7
  __m128 v195; // xmm7
  double v196; // st7
  double v197; // st6
  double v198; // st5
  double v199; // st4
  double v200; // st0
  double v201; // st1
  double v202; // st7
  double v203; // st6
  double v204; // st4
  double v205; // st5
  __m128 v206; // xmm2
  __m128 v207; // xmm0
  __m64 v208; // mm0
  __m128 v209; // xmm2
  int *v210; // esi
  __m64 v211; // mm1
  __m64 v212; // mm0
  int v213; // eax
  __m64 v214; // mm0
  unsigned int v215; // ecx
  int v216; // eax
  __m128 v217; // xmm0
  __m128 v218; // xmm2
  __m128 v219; // xmm1
  int v220; // eax
  __m128 v221; // xmm2
  unsigned int v222; // ecx
  __m128 v223; // xmm1
  __m128 v224; // xmm4
  __m128 v225; // xmm1
  __m128 *v226; // edi
  __m128 v227; // xmm1
  __m128 v228; // xmm2
  __m128 v229; // xmm3
  __m128 v230; // xmm0
  __m128 v231; // xmm3
  __m64 v232; // mm0
  __m64 v233; // mm1
  int v234; // ecx
  int v235; // eax
  int v236; // ecx
  __m128 v237; // xmm5
  __m128 v238; // xmm6
  __m128 v239; // xmm7
  __m128 v240; // xmm3
  __m128 v241; // xmm4
  __m128 v242; // xmm3
  __m128 v243; // xmm1
  __m128 v244; // xmm5
  __m128 v245; // xmm3
  __m128 v246; // xmm2
  __m128 v247; // xmm0
  __m128 v248; // xmm4
  __m128 v249; // xmm3
  __m128 v250; // xmm5
  __m128 v251; // xmm0
  __m128 v252; // xmm0
  __m128 v253; // xmm1
  __m128 v254; // xmm1
  __m128 v255; // xmm1
  __m64 v256; // mm0
  __m64 v257; // mm1
  int v258; // ecx
  int v259; // eax
  int v260; // ecx
  __m128 v261; // xmm0
  __m64 v262; // mm0
  __m128 v263; // xmm2
  __m64 v264; // mm1
  __m64 v265; // mm0
  int v266; // eax
  __m128 v267; // xmm2
  __m64 v268; // mm1
  int v269; // ecx
  int v270; // edx
  int v271; // eax
  int v272; // edx
  int v273; // ecx
  int v274; // eax
  int v275; // ecx
  int v276; // esi
  int v277; // edx
  int v278; // eax
  int v279; // edx
  int v280; // ecx
  __m128 v281; // xmm7
  __m128 *v282; // edi
  __m128 v283; // xmm0
  __m128 v284; // xmm2
  __m128 v285; // xmm2
  int v286; // eax
  __m128 v287; // xmm0
  __m128 *v288; // edi
  __m128 v289; // xmm1
  __m128 v290; // xmm2
  __m128 v291; // xmm3
  __m128 v292; // xmm0
  __m128 v293; // xmm3
  __m64 v294; // mm0
  __m64 v295; // mm1
  int v296; // ecx
  int v297; // eax
  int v298; // ecx
  __m128 v299; // xmm5
  __m128 v300; // xmm6
  __m128 v301; // xmm7
  __m128 v302; // xmm3
  __m128 v303; // xmm4
  __m128 v304; // xmm3
  __m128 v305; // xmm1
  __m128 v306; // xmm5
  __m128 v307; // xmm3
  __m128 v308; // xmm2
  __m128 v309; // xmm0
  __m128 v310; // xmm4
  __m128 v311; // xmm3
  __m128 v312; // xmm5
  __m128 v313; // xmm0
  __m128 v314; // xmm0
  __m128 v315; // xmm1
  __m128 v316; // xmm1
  __m128 v317; // xmm1
  __m64 v318; // mm0
  __m64 v319; // mm1
  int v320; // ecx
  int v321; // eax
  int v322; // ecx
  __m128 v323; // xmm0
  __m64 v324; // mm0
  __m128 v325; // xmm2
  __m64 v326; // mm1
  __m64 v327; // mm0
  int v328; // eax
  __m128 v329; // xmm2
  __m64 v330; // mm1
  int v331; // ecx
  int v332; // edx
  int v333; // eax
  int v334; // edx
  int v335; // ecx
  int v336; // eax
  int v337; // ecx
  int v338; // esi
  int v339; // edx
  int v340; // eax
  int v341; // edx
  int v342; // ecx
  __m128 v343; // xmm7
  __m128 *v344; // edi
  __m128 v345; // xmm4
  __m128 v346; // xmm0
  __m64 v347; // mm0
  __m64 v348; // mm1
  int v349; // ecx
  int v350; // eax
  int v351; // ecx
  __m128 v352; // xmm1
  __m128 v353; // xmm4
  __m128 v354; // xmm2
  __m128 v355; // xmm1
  __m128 v356; // xmm6
  __m128 v357; // xmm6
  __m128 v358; // xmm0
  __m128 v359; // xmm1
  __m128 v360; // xmm0
  __m128 *v361; // ecx
  unsigned int result; // eax
  __m128 *v363; // edx
  __m128 v364; // xmm0
  __m128 v365; // xmm1
  __m128 v366; // xmm2
  __m128 *v367; // edi

  HIDWORD(qword_C016CF1C) = qword_C016CF1C & 0x7FF;
  sub_C01ACAE8();
  _mm_prefetch((const char *)&xmmword_C0095A30, 0);
  _mm_prefetch((const char *)&xmmword_C0095A50, 0);
  v0 = _mm_add_ps(_mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 193), xmmword_C0095AE0), *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 192));
  v1 = _mm_add_ps(_mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 195), xmmword_C0095AE0), *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 194));
  v2 = _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 319), v1);
  v3 = *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 321);
  v4 = *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 322);
  xmmword_C0095710 = _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 318), v0);
  xmmword_C0095750 = v2;
  xmmword_C00956F0 = _mm_mul_ps(v0, xmmword_C0095AC0);
  xmmword_C0095730 = _mm_mul_ps(v1, xmmword_C0095AC0);
  xmmword_C0095700 = _mm_mul_ps(v3, v0);
  v5 = _mm_sub_ps(xmmword_C0095A50, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 334));
  xmmword_C00956E0 = _mm_max_ps(
                                _mm_min_ps(
                                  _mm_sub_ps(xmmword_C00956F0, xmmword_C0095710),
                                  xmmword_C0095A50),
                                xmmword_C0095A30);
  xmmword_C0095740 = _mm_mul_ps(v4, v1);
  xmmword_C00959A0 = v5;
  v6 = *((_OWORD *)((uint32_t *)(uintptr_t)dword_C016CF18) + 334);
  xmmword_C0095720 = _mm_max_ps(
                                _mm_min_ps(_mm_sub_ps(xmmword_C0095730, v2), xmmword_C0095A50),
                                xmmword_C0095A30);
  xmmword_C0095990 = v6;
  xmmword_C0095850 = v2;
  v7 = _mm_mul_ps(xmmword_C0095710, xmmword_C016CFE0);
  v8 = _mm_cvt_ps2pi(v7);
  v9 = pvl_cvt_pi32ps(v8);
  v10 = ((uint32_t *)(uintptr_t)dword_C016CF18) + 2420;
  v11 = _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v7, v7, 14));
  v12 = _m_pand(
          _m_psllwi(_m_paddw(_m_paddw(_m_packssdw(v8, v11), pvl_m64_from_u64(qword_C016CF24)), pvl_m64_from_u64(qword_13BD048)), 4u),
          pvl_m64_from_u64(qword_13BD040));
  v13 = _mm_cvtsi64_si32(v12);
  v14 = _m_psrlqi(v12, 0x20u);
  v15 = v13;
  v16 = v13 & 0x7FF0;
  v17 = _mm_sub_ps(v7, pvl_mm_shuffle_ps(v9, pvl_cvt_pi32ps(v11), 68));
  v15 >>= 16;
  v18 = pvl_cvtsi32_si128_ps((int)*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v16 + 9696));
  v19 = pvl_mm_shuffle_ps(
          pvl_xmm_movss(*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v16 + 9680)),
          *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v15 + 9680),
          16);
  v20 = _mm_cvtsi64_si32(v14) & 0x7FF0;
  v21 = pvl_mm_shuffle_ps(v18, *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v15 + 9696), 16);
  v22 = (unsigned int)_mm_cvtsi64_si32(v14) >> 16;
  v23 = pvl_mm_shuffle_ps(
          v19,
          pvl_mm_shuffle_ps(pvl_xmm_movss(*(unsigned int *)((char *)v10 + v20 + 8)), *(__m128 *)((char *)v10 + v22), 48),
          136);
  v24 = _mm_mul_ps(
          _mm_add_ps(
            _mm_mul_ps(
              v17,
              _mm_sub_ps(
                pvl_mm_shuffle_ps(
                  v21,
                  pvl_mm_shuffle_ps(
                    pvl_xmm_movss(*(unsigned int *)((char *)v10 + v20 + 24)),
                    *(__m128 *)((char *)v10 + v22 + 16),
                    48),
                  136),
                v23)),
            v23),
          xmmword_C00959A0);
  v25 = _mm_mul_ps(xmmword_C0095850, xmmword_C016CFE0);
  v26 = _mm_cvt_ps2pi(v25);
  v27 = pvl_cvt_pi32ps(v26);
  v28 = ((uint32_t *)(uintptr_t)dword_C016CF18) + 2420;
  v29 = _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v25, v25, 14));
  v30 = _m_pand(
          _m_psllwi(_m_paddw(_m_paddw(_m_packssdw(v26, v29), pvl_m64_from_u64(qword_C016CF24)), pvl_m64_from_u64(qword_13BD048)), 4u),
          pvl_m64_from_u64(qword_13BD040));
  v31 = _mm_cvtsi64_si32(v30);
  v32 = _m_psrlqi(v30, 0x20u);
  v33 = v31;
  v34 = v31 & 0x7FF0;
  v35 = _mm_sub_ps(v25, pvl_mm_shuffle_ps(v27, pvl_cvt_pi32ps(v29), 68));
  v33 >>= 16;
  v36 = pvl_cvtsi32_si128_ps((int)*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v34 + 9696));
  v37 = pvl_mm_shuffle_ps(
          pvl_xmm_movss(*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v34 + 9680)),
          *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v33 + 9680),
          16);
  v38 = _mm_cvtsi64_si32(v32) & 0x7FF0;
  v39 = pvl_mm_shuffle_ps(v36, *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v33 + 9696), 16);
  v40 = (unsigned int)_mm_cvtsi64_si32(v32) >> 16;
  v41 = pvl_mm_shuffle_ps(
          v37,
          pvl_mm_shuffle_ps(pvl_xmm_movss(*(unsigned int *)((char *)v28 + v38 + 8)), *(__m128 *)((char *)v28 + v40), 48),
          136);
  xmmword_C0095860 = _mm_add_ps(
                                _mm_mul_ps(
                                  _mm_add_ps(
                                    _mm_mul_ps(
                                      v35,
                                      _mm_sub_ps(
                                        pvl_mm_shuffle_ps(
                                          v39,
                                          pvl_mm_shuffle_ps(
                                            pvl_xmm_movss(*(unsigned int *)((char *)v28 + v38 + 24)),
                                            *(__m128 *)((char *)v28 + v40 + 16),
                                            48),
                                          136),
                                        v41)),
                                    v41),
                                  xmmword_C0095990),
                                v24);
  xmmword_C0095850 = xmmword_C0095730;
  v42 = _mm_mul_ps(xmmword_C00956F0, xmmword_C016CFE0);
  v43 = _mm_cvt_ps2pi(v42);
  v44 = pvl_cvt_pi32ps(v43);
  v45 = ((uint32_t *)(uintptr_t)dword_C016CF18) + 18812;
  v46 = _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v42, v42, 14));
  v47 = _m_pand(
          _m_psllwi(_m_paddw(_m_paddw(_m_packssdw(v43, v46), pvl_m64_from_u64(qword_C016CF24)), pvl_m64_from_u64(qword_13BD038)), 4u),
          pvl_m64_from_u64(qword_13BD040));
  v48 = _mm_cvtsi64_si32(v47);
  v49 = _m_psrlqi(v47, 0x20u);
  v50 = v48;
  v51 = v48 & 0x7FF0;
  v52 = _mm_sub_ps(v42, pvl_mm_shuffle_ps(v44, pvl_cvt_pi32ps(v46), 68));
  v50 >>= 16;
  v53 = pvl_cvtsi32_si128_ps((int)*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v51 + 75264));
  v54 = pvl_mm_shuffle_ps(
          pvl_xmm_movss(*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v51 + 75248)),
          *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v50 + 75248),
          16);
  v55 = _mm_cvtsi64_si32(v49) & 0x7FF0;
  v56 = pvl_mm_shuffle_ps(v53, *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v50 + 75264), 16);
  v57 = (unsigned int)_mm_cvtsi64_si32(v49) >> 16;
  v58 = pvl_mm_shuffle_ps(
          v54,
          pvl_mm_shuffle_ps(pvl_xmm_movss(*(unsigned int *)((char *)v45 + v55 + 8)), *(__m128 *)((char *)v45 + v57), 48),
          136);
  v59 = _mm_mul_ps(
          _mm_add_ps(
            _mm_mul_ps(
              v52,
              _mm_sub_ps(
                pvl_mm_shuffle_ps(
                  v56,
                  pvl_mm_shuffle_ps(
                    pvl_xmm_movss(*(unsigned int *)((char *)v45 + v55 + 24)),
                    *(__m128 *)((char *)v45 + v57 + 16),
                    48),
                  136),
                v58)),
            v58),
          xmmword_C00959A0);
  v60 = _mm_mul_ps(xmmword_C0095730, xmmword_C016CFE0);
  v61 = _mm_cvt_ps2pi(v60);
  v62 = pvl_cvt_pi32ps(v61);
  v63 = ((uint32_t *)(uintptr_t)dword_C016CF18) + 18812;
  v64 = _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v60, v60, 14));
  v65 = _m_pand(
          _m_psllwi(_m_paddw(_m_paddw(_m_packssdw(v61, v64), pvl_m64_from_u64(qword_C016CF24)), pvl_m64_from_u64(qword_13BD038)), 4u),
          pvl_m64_from_u64(qword_13BD040));
  v66 = _mm_cvtsi64_si32(v65);
  v67 = _m_psrlqi(v65, 0x20u);
  v68 = v66;
  v69 = v66 & 0x7FF0;
  v70 = _mm_sub_ps(v60, pvl_mm_shuffle_ps(v62, pvl_cvt_pi32ps(v64), 68));
  v68 >>= 16;
  v71 = pvl_cvtsi32_si128_ps((int)*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v69 + 75264));
  v72 = pvl_mm_shuffle_ps(
          pvl_xmm_movss(*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v69 + 75248)),
          *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v68 + 75248),
          16);
  v73 = _mm_cvtsi64_si32(v67) & 0x7FF0;
  v74 = pvl_mm_shuffle_ps(v71, *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v68 + 75264), 16);
  v75 = (unsigned int)_mm_cvtsi64_si32(v67) >> 16;
  v76 = pvl_mm_shuffle_ps(
          v72,
          pvl_mm_shuffle_ps(pvl_xmm_movss(*(unsigned int *)((char *)v63 + v73 + 8)), *(__m128 *)((char *)v63 + v75), 48),
          136);
  xmmword_C0095870 = _mm_add_ps(
                                _mm_mul_ps(
                                  _mm_add_ps(
                                    _mm_mul_ps(
                                      v70,
                                      _mm_sub_ps(
                                        pvl_mm_shuffle_ps(
                                          v74,
                                          pvl_mm_shuffle_ps(
                                            pvl_xmm_movss(*(unsigned int *)((char *)v63 + v73 + 24)),
                                            *(__m128 *)((char *)v63 + v75 + 16),
                                            48),
                                          136),
                                        v76)),
                                    v76),
                                  xmmword_C0095990),
                                v59);
  xmmword_C0095850 = xmmword_C0095720;
  v77 = _mm_mul_ps(xmmword_C00956E0, xmmword_C016CFE0);
  v78 = _mm_cvt_ps2pi(v77);
  v79 = pvl_cvt_pi32ps(v78);
  v80 = ((uint32_t *)(uintptr_t)dword_C016CF18) + 10616;
  v81 = _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v77, v77, 14));
  v82 = _m_pand(
          _m_psllwi(_m_paddw(_m_paddw(_m_packssdw(v78, v81), pvl_m64_from_u64(qword_C016CF24)), pvl_m64_from_u64(qword_13BD030)), 4u),
          pvl_m64_from_u64(qword_13BD040));
  v83 = _mm_cvtsi64_si32(v82);
  v84 = _m_psrlqi(v82, 0x20u);
  v85 = v83;
  v86 = v83 & 0x7FF0;
  v87 = _mm_sub_ps(v77, pvl_mm_shuffle_ps(v79, pvl_cvt_pi32ps(v81), 68));
  v85 >>= 16;
  v88 = pvl_cvtsi32_si128_ps((int)*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v86 + 42480));
  v89 = pvl_mm_shuffle_ps(
          pvl_xmm_movss(*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v86 + 42464)),
          *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v85 + 42464),
          16);
  v90 = _mm_cvtsi64_si32(v84) & 0x7FF0;
  v91 = pvl_mm_shuffle_ps(v88, *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v85 + 42480), 16);
  v92 = (unsigned int)_mm_cvtsi64_si32(v84) >> 16;
  v93 = pvl_mm_shuffle_ps(
          v89,
          pvl_mm_shuffle_ps(pvl_xmm_movss(*(unsigned int *)((char *)v80 + v90 + 8)), *(__m128 *)((char *)v80 + v92), 48),
          136);
  v94 = _mm_mul_ps(
          _mm_add_ps(
            _mm_mul_ps(
              v87,
              _mm_sub_ps(
                pvl_mm_shuffle_ps(
                  v91,
                  pvl_mm_shuffle_ps(
                    pvl_xmm_movss(*(unsigned int *)((char *)v80 + v90 + 24)),
                    *(__m128 *)((char *)v80 + v92 + 16),
                    48),
                  136),
                v93)),
            v93),
          xmmword_C00959A0);
  v95 = _mm_mul_ps(xmmword_C0095720, xmmword_C016CFE0);
  v96 = _mm_cvt_ps2pi(v95);
  v97 = pvl_cvt_pi32ps(v96);
  v98 = ((uint32_t *)(uintptr_t)dword_C016CF18) + 10616;
  v99 = _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v95, v95, 14));
  v100 = _m_pand(
           _m_psllwi(_m_paddw(_m_paddw(_m_packssdw(v96, v99), pvl_m64_from_u64(qword_C016CF24)), pvl_m64_from_u64(qword_13BD030)), 4u),
           pvl_m64_from_u64(qword_13BD040));
  v101 = _mm_cvtsi64_si32(v100);
  v102 = _m_psrlqi(v100, 0x20u);
  v103 = v101;
  v104 = v101 & 0x7FF0;
  v105 = _mm_sub_ps(v95, pvl_mm_shuffle_ps(v97, pvl_cvt_pi32ps(v99), 68));
  v103 >>= 16;
  v106 = pvl_cvtsi32_si128_ps((int)*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v104 + 42480));
  v107 = pvl_mm_shuffle_ps(
           pvl_xmm_movss(*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v104 + 42464)),
           *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v103 + 42464),
           16);
  v108 = _mm_cvtsi64_si32(v102) & 0x7FF0;
  v109 = pvl_mm_shuffle_ps(v106, *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v103 + 42480), 16);
  v110 = (unsigned int)_mm_cvtsi64_si32(v102) >> 16;
  v111 = pvl_mm_shuffle_ps(
           v107,
           pvl_mm_shuffle_ps(pvl_xmm_movss(*(unsigned int *)((char *)v98 + v108 + 8)), *(__m128 *)((char *)v98 + v110), 48),
           136);
  xmmword_C00957C0 = _mm_add_ps(
                                _mm_mul_ps(
                                  _mm_add_ps(
                                    _mm_mul_ps(
                                      v105,
                                      _mm_sub_ps(
                                        pvl_mm_shuffle_ps(
                                          v109,
                                          pvl_mm_shuffle_ps(
                                            pvl_xmm_movss(*(unsigned int *)((char *)v98 + v108 + 24)),
                                            *(__m128 *)((char *)v98 + v110 + 16),
                                            48),
                                          136),
                                        v111)),
                                    v111),
                                  xmmword_C0095990),
                                v94);
  xmmword_C0095850 = xmmword_C0095740;
  v112 = _mm_mul_ps(xmmword_C0095700, xmmword_C016CFE0);
  v113 = _mm_cvt_ps2pi(v112);
  v114 = pvl_cvt_pi32ps(v113);
  v115 = ((uint32_t *)(uintptr_t)dword_C016CF18) + 10616;
  v116 = _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v112, v112, 14));
  v117 = _m_pand(
           _m_psllwi(_m_paddw(_m_paddw(_m_packssdw(v113, v116), pvl_m64_from_u64(qword_C016CF24)), pvl_m64_from_u64(qword_13BD030)), 4u),
           pvl_m64_from_u64(qword_13BD040));
  v118 = _mm_cvtsi64_si32(v117);
  v119 = _m_psrlqi(v117, 0x20u);
  v120 = v118;
  v121 = v118 & 0x7FF0;
  v122 = _mm_sub_ps(v112, pvl_mm_shuffle_ps(v114, pvl_cvt_pi32ps(v116), 68));
  v120 >>= 16;
  v123 = pvl_cvtsi32_si128_ps((int)*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v121 + 42480));
  v124 = pvl_mm_shuffle_ps(
           pvl_xmm_movss(*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v121 + 42464)),
           *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v120 + 42464),
           16);
  v125 = _mm_cvtsi64_si32(v119) & 0x7FF0;
  v126 = pvl_mm_shuffle_ps(v123, *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v120 + 42480), 16);
  v127 = (unsigned int)_mm_cvtsi64_si32(v119) >> 16;
  v128 = pvl_mm_shuffle_ps(
           v124,
           pvl_mm_shuffle_ps(pvl_xmm_movss(*(unsigned int *)((char *)v115 + v125 + 8)), *(__m128 *)((char *)v115 + v127), 48),
           136);
  v129 = _mm_mul_ps(
           _mm_add_ps(
             _mm_mul_ps(
               v122,
               _mm_sub_ps(
                 pvl_mm_shuffle_ps(
                   v126,
                   pvl_mm_shuffle_ps(
                     pvl_xmm_movss(*(unsigned int *)((char *)v115 + v125 + 24)),
                     *(__m128 *)((char *)v115 + v127 + 16),
                     48),
                   136),
                 v128)),
             v128),
           xmmword_C00959A0);
  v130 = _mm_mul_ps(xmmword_C0095740, xmmword_C016CFE0);
  v131 = _mm_cvt_ps2pi(v130);
  v132 = pvl_cvt_pi32ps(v131);
  v133 = ((uint32_t *)(uintptr_t)dword_C016CF18) + 10616;
  v134 = _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v130, v130, 14));
  v135 = _m_pand(
           _m_psllwi(_m_paddw(_m_paddw(_m_packssdw(v131, v134), pvl_m64_from_u64(qword_C016CF24)), pvl_m64_from_u64(qword_13BD030)), 4u),
           pvl_m64_from_u64(qword_13BD040));
  v136 = _mm_cvtsi64_si32(v135);
  v137 = _m_psrlqi(v135, 0x20u);
  v138 = v136;
  v139 = v136 & 0x7FF0;
  v140 = _mm_sub_ps(v130, pvl_mm_shuffle_ps(v132, pvl_cvt_pi32ps(v134), 68));
  v138 >>= 16;
  v141 = pvl_cvtsi32_si128_ps((int)*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v139 + 42480));
  v142 = pvl_mm_shuffle_ps(
           pvl_xmm_movss(*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v139 + 42464)),
           *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v138 + 42464),
           16);
  v143 = _mm_cvtsi64_si32(v137) & 0x7FF0;
  v144 = pvl_mm_shuffle_ps(v141, *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v138 + 42480), 16);
  v145 = (unsigned int)_mm_cvtsi64_si32(v137) >> 16;
  v146 = pvl_mm_shuffle_ps(
           v142,
           pvl_mm_shuffle_ps(pvl_xmm_movss(*(unsigned int *)((char *)v133 + v143 + 8)), *(__m128 *)((char *)v133 + v145), 48),
           136);
  xmmword_C0095770 = _mm_add_ps(
                                _mm_mul_ps(
                                  _mm_add_ps(
                                    _mm_mul_ps(
                                      v140,
                                      _mm_sub_ps(
                                        pvl_mm_shuffle_ps(
                                          v144,
                                          pvl_mm_shuffle_ps(
                                            pvl_xmm_movss(*(unsigned int *)((char *)v133 + v143 + 24)),
                                            *(__m128 *)((char *)v133 + v145 + 16),
                                            48),
                                          136),
                                        v146)),
                                    v146),
                                  xmmword_C0095990),
                                v129);
  v147 = (__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18);
  v148 = _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 312), xmmword_C00957C0);
  v149 = _mm_add_ps(
           _mm_sub_ps(
             _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 268), xmmword_C0095860),
             _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 268), *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8801))),
           *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8801));
  v150 = _mm_mul_ps(v149, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 311));
  v151 = _mm_add_ps(
           _mm_sub_ps(
             _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 266), xmmword_C0095870),
             _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 266), *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8802))),
           *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8802));
  v152 = _mm_mul_ps(v151, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 309));
  *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8801) = v149;
  m128_i128 = v150;
  v154 = _mm_mul_ps(v150, v147[292]);
  v155 = v152;
  v156 = _mm_mul_ps(v152, v147[313]);
  v147[8802] = v151;
  xmmword_C0095790 = v155;
  xmmword_C00957A0 = m128_i128;
  v157 = _mm_add_ps(v148, v156);
  v158 = _mm_mul_ps(v157, v147[289]);
  xmmword_C00957B0 = v157;
  xmmword_C0095880 = _mm_add_ps(v154, v158);
  v159 = ((uint32_t *)(uintptr_t)dword_C016CF18);
  xmmword_C0095890 = *((_OWORD *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8813);
  v160 = _mm_add_ps(
           _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 260), xmmword_C0095AD0),
           *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8812));
  v161 = _mm_add_ps(_mm_mul_ps(v160, xmmword_C0095A60), xmmword_C0095A60);
  *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8812) = _mm_andnot_ps(
                                      *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 19111),
                                      _mm_sub_ps(
                                        v160,
                                        _mm_mul_ps(
                                          pvl_mm_shuffle_ps(
                                            pvl_cvt_pi32ps(_mm_cvt_ps2pi(v161)),
                                            pvl_cvt_pi32ps(_mm_cvt_ps2pi(pvl_mm_shuffle_ps(v161, v161, 14))),
                                            68),
                                          xmmword_C0095A80)));
  *((_OWORD *)v159 + 19111) = _mm_setzero_ps();
  v162 = _mm_mul_ps(
           _mm_mul_ps(_mm_mul_ps(*((__m128 *)v159 + 8812), xmmword_C0095800), xmmword_C0095AB0),
           xmmword_C016CFE0);
  v163 = _mm_cvt_ps2pi(v162);
  v164 = pvl_cvt_pi32ps(v163);
  v165 = _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v162, v162, 14));
  v166 = _m_paddd(v163, *(__m64 *)dword_13BD028);
  v167 = _mm_cvtsi64_si32(v166);
  v168 = pvl_mm_shuffle_ps(v164, pvl_cvt_pi32ps(v165), 68);
  v169 = _m_paddd(v165, *(__m64 *)dword_13BD028);
  v170 = _mm_cvtsi64_si32(_m_psrlqi(v166, 0x20u));
  v171 = dword_13ACADC[(uint8_t)v167] ^ dword_13ACEFC[v167];
  v172 = dword_13ACAD8[(uint8_t)v167] ^ dword_13ACEF8[v167];
  LODWORD(xmmword_C00958A0) = v171;
  v173 = dword_13ACADC[(uint8_t)v170] ^ dword_13ACEFC[v170];
  v174 = dword_13ACAD8[(uint8_t)v170] ^ dword_13ACEF8[v170];
  LODWORD(xmmword_C00958B0) = v172;
  v175 = _mm_cvtsi64_si32(v169);
  DWORD1(xmmword_C00958B0) = v174;
  v176 = _mm_cvtsi64_si32(_m_psrlqi(v169, 0x20u));
  DWORD1(xmmword_C00958A0) = v173;
  v177 = (uint8_t)v175;
  v178 = dword_13ACEFC[v175];
  v179 = dword_13ACAD8[(uint8_t)v175] ^ dword_13ACEF8[v175];
  DWORD2(xmmword_C00958A0) = dword_13ACADC[v177] ^ v178;
  DWORD2(xmmword_C00958B0) = v179;
  v180 = (uint8_t)v176;
  v181 = dword_13ACEFC[v176];
  v182 = dword_13ACAD8[(uint8_t)v176] ^ dword_13ACEF8[v176];
  HIDWORD128(xmmword_C00958A0) = dword_13ACADC[v180] ^ v181;
  HIDWORD128(xmmword_C00958B0) = v182;
  *((__m128 *)v159 + 8813) = _mm_max_ps(
                               _mm_min_ps(
                                 _mm_mul_ps(
                                   _mm_add_ps(
                                     _mm_mul_ps(
                                       _mm_add_ps(
                                         _mm_mul_ps(
                                           _mm_sub_ps(v162, v168),
                                           _mm_sub_ps(xmmword_C00958A0, xmmword_C00958B0)),
                                         xmmword_C00958B0),
                                       *((__m128 *)v159 + 259)),
                                     *((__m128 *)v159 + 258)),
                                   xmmword_C0095A90),
                                 xmmword_C0095A50),
                               _mm_setzero_ps());
  v183 = _mm_max_ps(
           _mm_min_ps(_mm_add_ps(*((__m128 *)v159 + 8814), xmmword_C0095820), xmmword_C0095A50),
           xmmword_C0095A40);
  *((__m128 *)v159 + 8814) = _mm_or_ps(
                               _mm_and_ps(*((__m128 *)v159 + 19109), *((__m128 *)v159 + 305)),
                               _mm_andnot_ps(*((__m128 *)v159 + 19109), v183));
  *((_OWORD *)v159 + 19109) = _mm_setzero_ps();
  v184 = _mm_max_ps(
           _mm_min_ps(
             _mm_add_ps(
               _mm_and_ps(_mm_cmpnlt_ps(v183, _mm_setzero_ps()), *((__m128 *)v159 + 304)),
               _mm_sub_ps(*((__m128 *)v159 + 8815), _mm_mul_ps(*((__m128 *)v159 + 8815), *((__m128 *)v159 + 304)))),
             xmmword_C0095A50),
           xmmword_C0095A40);
  *((__m128 *)v159 + 8815) = v184;
  *((__m128 *)v159 + 19113) = v184;
  xmmword_C00958C0 = v184;
  v185 = _mm_max_ps(
           _mm_min_ps(
             _mm_add_ps(_mm_mul_ps(*((__m128 *)v159 + 8807), *((__m128 *)v159 + 273)), *((__m128 *)v159 + 243)),
             xmmword_C0095A50),
           xmmword_C0095A40);
  v186 = _mm_mul_ps(
           _mm_max_ps(
             _mm_min_ps(
               _mm_mul_ps(
                 _mm_max_ps(
                   _mm_min_ps(
                     _mm_mul_ps(_mm_mul_ps(*((__m128 *)v159 + 8806), *((__m128 *)v159 + 286)), xmmword_C0095AB0),
                     xmmword_C0095A50),
                   xmmword_C0095A40),
                 xmmword_C00957F0),
               xmmword_C0095A50),
             _mm_setzero_ps()),
           xmmword_C0095AF0);
  v187 = _m_paddd(_mm_cvt_ps2pi(v186), pvl_m64_from_u64(qword_13BD020));
  v188 = _m_paddd(_mm_cvt_ps2pi(pvl_mm_shuffle_ps(v186, v186, 14)), pvl_m64_from_u64(qword_13BD020));
  v189 = _mm_cvtsi64_si32(_m_psrlqi(v187, 0x20u));
  v159[35228] = dword_13ACAD8[(uint8_t)_mm_cvtsi64_si32(v187)] ^ dword_13ACEF8[_mm_cvtsi64_si32(v187)];
  v190 = _mm_cvtsi64_si32(v188);
  v159[35229] = dword_13ACAD8[(uint8_t)v189] ^ dword_13ACEF8[v189];
  v191 = _mm_cvtsi64_si32(_m_psrlqi(v188, 0x20u));
  v159[35230] = dword_13ACAD8[(uint8_t)v190] ^ dword_13ACEF8[v190];
  v159[35231] = dword_13ACAD8[(uint8_t)v191] ^ dword_13ACEF8[v191];
  _m_empty();
  xmmword_C00959C0 = *((_OWORD *)v159 + 8807);
  *((_OWORD *)v159 + 8806) = *((_OWORD *)v159 + 8822);
  { unsigned int pvl_r = pvl_fenv_begin_nearest();
  v192 = *((double *)v159 + 17621);
  v193 = *((double *)v159 + 17622);
  v194 = *((double *)v159 + 17623);
  *(float *)&xmmword_C00958D0 = *((double *)v159 + 17620);
  *((float *)&xmmword_C00958D0 + 2) = v193;
  *((float *)&xmmword_C00958D0 + 1) = v192;
  *((float *)&xmmword_C00958D0 + 3) = v194;
  pvl_fenv_end(pvl_r); }
  v195 = _mm_add_ps(
           _mm_mul_ps(
             _mm_sub_ps(_mm_mul_ps(*((__m128 *)v159 + 294), xmmword_C00958D0), *((__m128 *)v159 + 8808)),
             *((__m128 *)v159 + 277)),
           *((__m128 *)v159 + 8808));
  *((__m128 *)v159 + 8808) = v195;
  *((__m128 *)v159 + 8809) = _mm_add_ps(
                               _mm_mul_ps(_mm_sub_ps(v195, *((__m128 *)v159 + 8809)), *((__m128 *)v159 + 263)),
                               *((__m128 *)v159 + 8809));
  { unsigned int pvl_r = pvl_fenv_begin_nearest();
  v196 = (*((double *)v159 + 17620) * *((float *)v159 + 740) + *((float *)v159 + 744)) * dbl_13BD000;
  v197 = (*((double *)v159 + 17621) * *((float *)v159 + 741) + *((float *)v159 + 745)) * dbl_13BD000;
  v198 = (*((double *)v159 + 17622) * *((float *)v159 + 742) + *((float *)v159 + 746)) * dbl_13BD000;
  v199 = (*((double *)v159 + 17623) * *((float *)v159 + 743) + *((float *)v159 + 747)) * dbl_13BD000;
  LODWORD(xmmword_C00958D0) = pvl_fistp_round(v196 * dbl_13BCFF8 + dbl_13BCFF8);
  DWORD1(xmmword_C00958D0) = pvl_fistp_round(v197 * dbl_13BCFF8 + dbl_13BCFF8);
  HIDWORD128(xmmword_C00958D0) = pvl_fistp_round(v199 * dbl_13BCFF8 + dbl_13BCFF8);
  DWORD2(xmmword_C00958D0) = pvl_fistp_round(v198 * dbl_13BCFF8 + dbl_13BCFF8);
  v200 = v196;
  v201 = v197;
  v202 = v198 - (double)SDWORD2(xmmword_C00958D0) * dbl_13BCFF0;
  v203 = v199 - (double)((int32_t)HIDWORD128(xmmword_C00958D0)) * dbl_13BCFF0;
  v204 = v200 - (double)((int32_t)LODWORD(xmmword_C00958D0)) * dbl_13BCFF0;
  v205 = v201 - (double)SDWORD1(xmmword_C00958D0) * dbl_13BCFF0;
  *(double *)&xmmword_C00958F0 = v204;
  *((double *)&xmmword_C00958F0 + 1) = v205;
  *((double *)&xmmword_C0095900 + 1) = v203;
  *(double *)&xmmword_C0095900 = v202;
  pvl_fenv_end(pvl_r); }
  v206 = _mm_andnot_ps(*((__m128 *)v159 + 19116), xmmword_C0095900);
  *((__m128 *)v159 + 8810) = _mm_andnot_ps(*((__m128 *)v159 + 19115), xmmword_C00958F0);
  *((__m128 *)v159 + 8811) = v206;
  *((_OWORD *)v159 + 19115) = _mm_setzero_ps();
  *((_OWORD *)v159 + 19116) = _mm_setzero_ps();
  xmmword_C0095910 = _mm_max_ps(
                                _mm_min_ps(
                                  _mm_add_ps(
                                    _mm_mul_ps(
                                      _mm_mul_ps(
                                        _mm_max_ps(
                                          _mm_min_ps(
                                            _mm_sub_ps(*((__m128 *)v159 + 8808), *((__m128 *)v159 + 8809)),
                                            xmmword_C0095A50),
                                          xmmword_C0095A40),
                                        v185),
                                      *((__m128 *)v159 + 295)),
                                    xmmword_C0095A60),
                                  xmmword_C0095A50),
                                xmmword_C0095A40);
  if ( sub_C01AA6C4(v202, v203, v205, v204) != 0 )
  {
    v207 = _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 196), xmmword_C016CFE0);
    v208 = _mm_cvt_ps2pi(v207);
    v209 = pvl_cvt_pi32ps(v208);
    v210 = ((uint32_t *)(uintptr_t)dword_C016CF18) + 27008;
    v211 = _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v207, v207, 14));
    v212 = _m_pand(
             _m_psllwi(_m_paddw(_m_paddw(_m_packssdw(v208, v211), pvl_m64_from_u64(qword_C016CF24)), pvl_m64_from_u64(0)), 4u),
             pvl_m64_from_u64(qword_13BD040));
    v213 = _mm_cvtsi64_si32(v212);
    v214 = _m_psrlqi(v212, 0x20u);
    v215 = v213;
    v216 = v213 & 0x7FF0;
    v217 = _mm_sub_ps(v207, pvl_mm_shuffle_ps(v209, pvl_cvt_pi32ps(v211), 68));
    v215 >>= 16;
    v218 = pvl_cvtsi32_si128_ps((int)*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v216 + 108048));
    v219 = pvl_mm_shuffle_ps(
             pvl_xmm_movss(*(unsigned int *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v216 + 108032)),
             *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v215 + 108032),
             16);
    v220 = _mm_cvtsi64_si32(v214) & 0x7FF0;
    v221 = pvl_mm_shuffle_ps(v218, *(__m128 *)((char *)((uint32_t *)(uintptr_t)dword_C016CF18) + v215 + 108048), 16);
    v222 = (unsigned int)_mm_cvtsi64_si32(v214) >> 16;
    v223 = pvl_mm_shuffle_ps(
             v219,
             pvl_mm_shuffle_ps(pvl_xmm_movss(*(unsigned int *)((char *)v210 + v220 + 8)), *(__m128 *)((char *)v210 + v222), 48),
             136);
    v224 = *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 310);
    v225 = _mm_add_ps(
             *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8805),
             _mm_mul_ps(
               _mm_sub_ps(
                 _mm_add_ps(
                   _mm_mul_ps(
                     v217,
                     _mm_sub_ps(
                       pvl_mm_shuffle_ps(
                         v221,
                         pvl_mm_shuffle_ps(
                           pvl_xmm_movss(*(unsigned int *)((char *)v210 + v220 + 24)),
                           *(__m128 *)((char *)v210 + v222 + 16),
                           48),
                         136),
                       v223)),
                   v223),
                 *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8805)),
               *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 267)));
    *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8805) = v225;
    xmmword_C0095920 = _mm_mul_ps(v225, v224);
    v226 = (__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18);
    v227 = _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8822), *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 181));
    v228 = _mm_mul_ps(xmmword_C00958C0, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 307));
    v229 = _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8821), xmmword_C0095810);
    xmmword_C0095930 = _mm_max_ps(
                                  _mm_min_ps(
                                    _mm_add_ps(
                                      _mm_mul_ps(
                                        _mm_mul_ps(xmmword_C0095890, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 300)),
                                        *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 302)),
                                      xmmword_C0095920),
                                    xmmword_C0095A50),
                                  xmmword_C0095A40);
    xmmword_C0095940 = v229;
    v230 = _mm_mul_ps(xmmword_C0095930, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 303));
    v231 = _mm_mul_ps(v229, xmmword_C016CFE0);
    v232 = _m_paddd(_mm_cvt_ps2pi(v231), pvl_m64_from_u64(qword_13BD018));
    v233 = _m_paddd(_mm_cvt_ps2pi(pvl_mm_shuffle_ps(v231, v231, 14)), pvl_m64_from_u64(qword_13BD018));
    v234 = _mm_cvtsi64_si32(_m_psrlqi(v232, 0x20u));
    LODWORD(xmmword_C0095950) = dword_13ACAD8[(uint8_t)_mm_cvtsi64_si32(v232)]
                             ^ dword_13ACEF8[_mm_cvtsi64_si32(v232)];
    v235 = _mm_cvtsi64_si32(v233);
    DWORD1(xmmword_C0095950) = dword_13ACAD8[(uint8_t)v234] ^ dword_13ACEF8[v234];
    v236 = _mm_cvtsi64_si32(_m_psrlqi(v233, 0x20u));
    DWORD2(xmmword_C0095950) = dword_13ACAD8[(uint8_t)v235] ^ dword_13ACEF8[v235];
    HIDWORD128(xmmword_C0095950) = dword_13ACAD8[(uint8_t)v236] ^ dword_13ACEF8[v236];
    v237 = *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 301);
    v238 = *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8818);
    v239 = *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 275);
    xmmword_C00957E0 = _mm_max_ps(
                                  _mm_min_ps(_mm_sub_ps(v230, xmmword_C0095880), xmmword_C0095A50),
                                  xmmword_C0095A40);
    v240 = _mm_mul_ps(
             _mm_max_ps(
               _mm_min_ps(
                 _mm_mul_ps(_mm_mul_ps(v239, xmmword_C0095950), xmmword_C0095AB0),
                 xmmword_C0095A50),
               xmmword_C0095A40),
             *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 297));
    xmmword_C0095960 = _mm_max_ps(
                                  _mm_min_ps(
                                    _mm_add_ps(_mm_sub_ps(v227, xmmword_C00957E0), v228),
                                    xmmword_C0095A50),
                                  xmmword_C0095A40);
    v241 = *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8819);
    v242 = _mm_max_ps(
             _mm_min_ps(
               _mm_add_ps(
                 _mm_add_ps(v240, _mm_mul_ps(_mm_mul_ps(v237, v239), xmmword_C0095960)),
                 _mm_sub_ps(v238, _mm_mul_ps(v239, v238))),
               xmmword_C0095A50),
             xmmword_C0095A40);
    v243 = _mm_min_ps(
             _mm_sub_ps(
               _mm_mul_ps(xmmword_C0095960, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 282)),
               _mm_add_ps(_mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 308), v241), *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8820))),
             xmmword_C0095A50);
    *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8818) = v242;
    v244 = v226[8820];
    v245 = _mm_mul_ps(v242, v226[188]);
    v246 = _mm_mul_ps(v226[8822], v226[180]);
    v247 = xmmword_C0095880;
    v248 = _mm_max_ps(
             _mm_min_ps(
               _mm_add_ps(_mm_mul_ps(_mm_max_ps(v243, xmmword_C0095A40), v226[276]), v241),
               xmmword_C0095A50),
             xmmword_C0095A40);
    v226[8819] = v248;
    v249 = _mm_add_ps(v245, _mm_mul_ps(v248, v226[315]));
    v250 = _mm_max_ps(
             _mm_min_ps(_mm_add_ps(v244, _mm_mul_ps(v248, v226[276])), xmmword_C0095A50),
             xmmword_C0095A40);
    v251 = _mm_min_ps(_mm_sub_ps(v247, xmmword_C0095930), xmmword_C0095A50);
    v226[8820] = v250;
    v252 = _mm_max_ps(
             _mm_min_ps(
               _mm_mul_ps(_mm_mul_ps(_mm_max_ps(v251, xmmword_C0095A40), v226[285]), xmmword_C0095AB0),
               xmmword_C0095A50),
             xmmword_C0095A40);
    xmmword_C0095970 = _mm_max_ps(
                                  _mm_min_ps(_mm_add_ps(_mm_mul_ps(v250, v226[189]), v249), xmmword_C0095A50),
                                  xmmword_C0095A40);
    v253 = _mm_mul_ps(
             _mm_max_ps(
               _mm_min_ps(_mm_add_ps(_mm_add_ps(xmmword_C0095970, v246), v226[244]), xmmword_C0095A50),
               xmmword_C0095A40),
             v226[316]);
    xmmword_C0095A00 = _mm_max_ps(
                                  _mm_min_ps(
                                    _mm_mul_ps(_mm_mul_ps(xmmword_C0095970, v226[316]), xmmword_C0095A90),
                                    xmmword_C0095A50),
                                  xmmword_C0095A40);
    v254 = _mm_max_ps(
             _mm_min_ps(_mm_mul_ps(v253, xmmword_C0095A90), xmmword_C0095A50),
             xmmword_C0095A40);
    v226[8821] = v254;
    v255 = _mm_mul_ps(
             _mm_max_ps(
               _mm_min_ps(_mm_mul_ps(_mm_mul_ps(v254, v226[287]), xmmword_C0095AB0), xmmword_C0095A50),
               xmmword_C0095A40),
             xmmword_C016CFE0);
    v256 = _m_paddd(_mm_cvt_ps2pi(v255), pvl_m64_from_u64(qword_13BD010));
    v257 = _m_paddd(_mm_cvt_ps2pi(pvl_mm_shuffle_ps(v255, v255, 14)), pvl_m64_from_u64(qword_13BD010));
    v258 = _mm_cvtsi64_si32(_m_psrlqi(v256, 0x20u));
    pvl_mm_set_i32(&v226[8822], 0, dword_13ACAD8[(uint8_t)_mm_cvtsi64_si32(v256)]
                           ^ dword_13ACEF8[_mm_cvtsi64_si32(v256)]);
    v259 = _mm_cvtsi64_si32(v257);
    pvl_mm_set_i32(&v226[8822], 1, dword_13ACAD8[(uint8_t)v258] ^ dword_13ACEF8[v258]);
    v260 = _mm_cvtsi64_si32(_m_psrlqi(v257, 0x20u));
    pvl_mm_set_i32(&v226[8822], 2, dword_13ACAD8[(uint8_t)v259] ^ dword_13ACEF8[v259]);
    pvl_mm_set_i32(&v226[8822], 3, dword_13ACAD8[(uint8_t)v260] ^ dword_13ACEF8[v260]);
    v261 = _mm_mul_ps(v252, xmmword_C016CFE0);
    v262 = _mm_cvt_ps2pi(v261);
    v263 = pvl_cvt_pi32ps(v262);
    v264 = _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v261, v261, 14));
    v265 = _m_paddd(v262, *(__m64 *)dword_13BD008);
    v266 = _mm_cvtsi64_si32(v265);
    v267 = pvl_mm_shuffle_ps(v263, pvl_cvt_pi32ps(v264), 68);
    v268 = _m_paddd(v264, *(__m64 *)dword_13BD008);
    v269 = _mm_cvtsi64_si32(_m_psrlqi(v265, 0x20u));
    v270 = dword_13ACADC[(uint8_t)v266] ^ dword_13ACEFC[v266];
    v271 = dword_13ACAD8[(uint8_t)v266] ^ dword_13ACEF8[v266];
    LODWORD(xmmword_C00958A0) = v270;
    v272 = dword_13ACADC[(uint8_t)v269] ^ dword_13ACEFC[v269];
    v273 = dword_13ACAD8[(uint8_t)v269] ^ dword_13ACEF8[v269];
    LODWORD(xmmword_C00958B0) = v271;
    v274 = _mm_cvtsi64_si32(v268);
    DWORD1(xmmword_C00958B0) = v273;
    v275 = _mm_cvtsi64_si32(_m_psrlqi(v268, 0x20u));
    DWORD1(xmmword_C00958A0) = v272;
    v276 = (uint8_t)v274;
    v277 = dword_13ACEFC[v274];
    v278 = dword_13ACAD8[(uint8_t)v274] ^ dword_13ACEF8[v274];
    DWORD2(xmmword_C00958A0) = dword_13ACADC[v276] ^ v277;
    DWORD2(xmmword_C00958B0) = v278;
    v279 = dword_13ACADC[(uint8_t)v275] ^ dword_13ACEFC[v275];
    v280 = dword_13ACAD8[(uint8_t)v275] ^ dword_13ACEF8[v275];
    HIDWORD128(xmmword_C00958A0) = v279;
    HIDWORD128(xmmword_C00958B0) = v280;
    v281 = v226[8822];
    xmmword_C00959D0 = _mm_add_ps(
                                  _mm_mul_ps(
                                    _mm_sub_ps(v261, v267),
                                    _mm_sub_ps(xmmword_C00958A0, xmmword_C00958B0)),
                                  xmmword_C00958B0);
    xmmword_C00959F0 = v281;
    xmmword_C00957D0 = _mm_max_ps(
                                  _mm_min_ps(
                                    _mm_mul_ps(xmmword_C00959D0, _mm_add_ps(v281, v226[296])),
                                    xmmword_C0095A50),
                                  xmmword_C0095A40);
    v282 = (__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18);
    v283 = _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 323), *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8803));
    v284 = _mm_mul_ps(_mm_sub_ps(v283, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8804)), *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 264));
    *((_OWORD *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8803) = xmmword_C00957D0;
    v285 = _mm_add_ps(v284, v282[8804]);
    v282[8804] = v285;
    v286 = HIDWORD(qword_C016CF1C);
    v287 = _mm_max_ps(
             _mm_min_ps(_mm_add_ps(_mm_sub_ps(v283, v285), xmmword_C0095920), xmmword_C0095A50),
             xmmword_C0095A40);
    v282[v286 + 6752] = v287;
    if ( v286 == 0 )
      v282[8800] = v287;
  }
  else
  {
    xmmword_C0095920 = _mm_setzero_ps();
    v288 = (__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18);
    v289 = _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8822), *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 181));
    v290 = _mm_mul_ps(xmmword_C00958C0, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 307));
    v291 = _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8821), xmmword_C0095810);
    xmmword_C0095930 = _mm_max_ps(
                                  _mm_min_ps(
                                    _mm_add_ps(
                                      _mm_mul_ps(
                                        _mm_mul_ps(xmmword_C0095890, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 300)),
                                        *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 302)),
                                      _mm_setzero_ps()),
                                    xmmword_C0095A50),
                                  xmmword_C0095A40);
    xmmword_C0095940 = v291;
    v292 = _mm_mul_ps(xmmword_C0095930, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 303));
    v293 = _mm_mul_ps(v291, xmmword_C016CFE0);
    v294 = _m_paddd(_mm_cvt_ps2pi(v293), pvl_m64_from_u64(qword_13BD018));
    v295 = _m_paddd(_mm_cvt_ps2pi(pvl_mm_shuffle_ps(v293, v293, 14)), pvl_m64_from_u64(qword_13BD018));
    v296 = _mm_cvtsi64_si32(_m_psrlqi(v294, 0x20u));
    LODWORD(xmmword_C0095950) = dword_13ACAD8[(uint8_t)_mm_cvtsi64_si32(v294)]
                             ^ dword_13ACEF8[_mm_cvtsi64_si32(v294)];
    v297 = _mm_cvtsi64_si32(v295);
    DWORD1(xmmword_C0095950) = dword_13ACAD8[(uint8_t)v296] ^ dword_13ACEF8[v296];
    v298 = _mm_cvtsi64_si32(_m_psrlqi(v295, 0x20u));
    DWORD2(xmmword_C0095950) = dword_13ACAD8[(uint8_t)v297] ^ dword_13ACEF8[v297];
    HIDWORD128(xmmword_C0095950) = dword_13ACAD8[(uint8_t)v298] ^ dword_13ACEF8[v298];
    v299 = *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 301);
    v300 = *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8818);
    v301 = *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 275);
    xmmword_C00957E0 = _mm_max_ps(
                                  _mm_min_ps(_mm_sub_ps(v292, xmmword_C0095880), xmmword_C0095A50),
                                  xmmword_C0095A40);
    v302 = _mm_mul_ps(
             _mm_max_ps(
               _mm_min_ps(
                 _mm_mul_ps(_mm_mul_ps(v301, xmmword_C0095950), xmmword_C0095AB0),
                 xmmword_C0095A50),
               xmmword_C0095A40),
             *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 297));
    xmmword_C0095960 = _mm_max_ps(
                                  _mm_min_ps(
                                    _mm_add_ps(_mm_sub_ps(v289, xmmword_C00957E0), v290),
                                    xmmword_C0095A50),
                                  xmmword_C0095A40);
    v303 = *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8819);
    v304 = _mm_max_ps(
             _mm_min_ps(
               _mm_add_ps(
                 _mm_add_ps(v302, _mm_mul_ps(_mm_mul_ps(v299, v301), xmmword_C0095960)),
                 _mm_sub_ps(v300, _mm_mul_ps(v301, v300))),
               xmmword_C0095A50),
             xmmword_C0095A40);
    v305 = _mm_min_ps(
             _mm_sub_ps(
               _mm_mul_ps(xmmword_C0095960, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 282)),
               _mm_add_ps(_mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 308), v303), *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8820))),
             xmmword_C0095A50);
    *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8818) = v304;
    v306 = v288[8820];
    v307 = _mm_mul_ps(v304, v288[188]);
    v308 = _mm_mul_ps(v288[8822], v288[180]);
    v309 = xmmword_C0095880;
    v310 = _mm_max_ps(
             _mm_min_ps(
               _mm_add_ps(_mm_mul_ps(_mm_max_ps(v305, xmmword_C0095A40), v288[276]), v303),
               xmmword_C0095A50),
             xmmword_C0095A40);
    v288[8819] = v310;
    v311 = _mm_add_ps(v307, _mm_mul_ps(v310, v288[315]));
    v312 = _mm_max_ps(
             _mm_min_ps(_mm_add_ps(v306, _mm_mul_ps(v310, v288[276])), xmmword_C0095A50),
             xmmword_C0095A40);
    v313 = _mm_min_ps(_mm_sub_ps(v309, xmmword_C0095930), xmmword_C0095A50);
    v288[8820] = v312;
    v314 = _mm_max_ps(
             _mm_min_ps(
               _mm_mul_ps(_mm_mul_ps(_mm_max_ps(v313, xmmword_C0095A40), v288[285]), xmmword_C0095AB0),
               xmmword_C0095A50),
             xmmword_C0095A40);
    xmmword_C0095970 = _mm_max_ps(
                                  _mm_min_ps(_mm_add_ps(_mm_mul_ps(v312, v288[189]), v311), xmmword_C0095A50),
                                  xmmword_C0095A40);
    v315 = _mm_mul_ps(
             _mm_max_ps(
               _mm_min_ps(_mm_add_ps(_mm_add_ps(xmmword_C0095970, v308), v288[244]), xmmword_C0095A50),
               xmmword_C0095A40),
             v288[316]);
    xmmword_C0095A00 = _mm_max_ps(
                                  _mm_min_ps(
                                    _mm_mul_ps(_mm_mul_ps(xmmword_C0095970, v288[316]), xmmword_C0095A90),
                                    xmmword_C0095A50),
                                  xmmword_C0095A40);
    v316 = _mm_max_ps(
             _mm_min_ps(_mm_mul_ps(v315, xmmword_C0095A90), xmmword_C0095A50),
             xmmword_C0095A40);
    v288[8821] = v316;
    v317 = _mm_mul_ps(
             _mm_max_ps(
               _mm_min_ps(_mm_mul_ps(_mm_mul_ps(v316, v288[287]), xmmword_C0095AB0), xmmword_C0095A50),
               xmmword_C0095A40),
             xmmword_C016CFE0);
    v318 = _m_paddd(_mm_cvt_ps2pi(v317), pvl_m64_from_u64(qword_13BD010));
    v319 = _m_paddd(_mm_cvt_ps2pi(pvl_mm_shuffle_ps(v317, v317, 14)), pvl_m64_from_u64(qword_13BD010));
    v320 = _mm_cvtsi64_si32(_m_psrlqi(v318, 0x20u));
    pvl_mm_set_i32(&v288[8822], 0, dword_13ACAD8[(uint8_t)_mm_cvtsi64_si32(v318)]
                           ^ dword_13ACEF8[_mm_cvtsi64_si32(v318)]);
    v321 = _mm_cvtsi64_si32(v319);
    pvl_mm_set_i32(&v288[8822], 1, dword_13ACAD8[(uint8_t)v320] ^ dword_13ACEF8[v320]);
    v322 = _mm_cvtsi64_si32(_m_psrlqi(v319, 0x20u));
    pvl_mm_set_i32(&v288[8822], 2, dword_13ACAD8[(uint8_t)v321] ^ dword_13ACEF8[v321]);
    pvl_mm_set_i32(&v288[8822], 3, dword_13ACAD8[(uint8_t)v322] ^ dword_13ACEF8[v322]);
    v323 = _mm_mul_ps(v314, xmmword_C016CFE0);
    v324 = _mm_cvt_ps2pi(v323);
    v325 = pvl_cvt_pi32ps(v324);
    v326 = _mm_cvt_ps2pi(pvl_mm_shuffle_ps(v323, v323, 14));
    v327 = _m_paddd(v324, *(__m64 *)dword_13BD008);
    v328 = _mm_cvtsi64_si32(v327);
    v329 = pvl_mm_shuffle_ps(v325, pvl_cvt_pi32ps(v326), 68);
    v330 = _m_paddd(v326, *(__m64 *)dword_13BD008);
    v331 = _mm_cvtsi64_si32(_m_psrlqi(v327, 0x20u));
    v332 = dword_13ACADC[(uint8_t)v328] ^ dword_13ACEFC[v328];
    v333 = dword_13ACAD8[(uint8_t)v328] ^ dword_13ACEF8[v328];
    LODWORD(xmmword_C00958A0) = v332;
    v334 = dword_13ACADC[(uint8_t)v331] ^ dword_13ACEFC[v331];
    v335 = dword_13ACAD8[(uint8_t)v331] ^ dword_13ACEF8[v331];
    LODWORD(xmmword_C00958B0) = v333;
    v336 = _mm_cvtsi64_si32(v330);
    DWORD1(xmmword_C00958B0) = v335;
    v337 = _mm_cvtsi64_si32(_m_psrlqi(v330, 0x20u));
    DWORD1(xmmword_C00958A0) = v334;
    v338 = (uint8_t)v336;
    v339 = dword_13ACEFC[v336];
    v340 = dword_13ACAD8[(uint8_t)v336] ^ dword_13ACEF8[v336];
    DWORD2(xmmword_C00958A0) = dword_13ACADC[v338] ^ v339;
    DWORD2(xmmword_C00958B0) = v340;
    v341 = dword_13ACADC[(uint8_t)v337] ^ dword_13ACEFC[v337];
    v342 = dword_13ACAD8[(uint8_t)v337] ^ dword_13ACEF8[v337];
    HIDWORD128(xmmword_C00958A0) = v341;
    HIDWORD128(xmmword_C00958B0) = v342;
    v343 = v288[8822];
    xmmword_C00959D0 = _mm_add_ps(
                                  _mm_mul_ps(
                                    _mm_sub_ps(v323, v329),
                                    _mm_sub_ps(xmmword_C00958A0, xmmword_C00958B0)),
                                  xmmword_C00958B0);
    xmmword_C00959F0 = v343;
    xmmword_C00957D0 = _mm_max_ps(
                                  _mm_min_ps(
                                    _mm_mul_ps(xmmword_C00959D0, _mm_add_ps(v343, v288[296])),
                                    xmmword_C0095A50),
                                  xmmword_C0095A40);
  }
  v344 = (__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18);
  v345 = _mm_mul_ps(_mm_mul_ps(xmmword_C00957D0, xmmword_C0095910), *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 335));
  v346 = _mm_mul_ps(
           _mm_max_ps(
             _mm_min_ps(_mm_sub_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 244), xmmword_C00957E0), xmmword_C0095A50),
             xmmword_C0095A40),
           xmmword_C016CFE0);
  v347 = _m_paddd(_mm_cvt_ps2pi(v346), pvl_m64_from_u64(qword_13BD018));
  v348 = _m_paddd(_mm_cvt_ps2pi(pvl_mm_shuffle_ps(v346, v346, 14)), pvl_m64_from_u64(qword_13BD018));
  v349 = _mm_cvtsi64_si32(_m_psrlqi(v347, 0x20u));
  LODWORD(xmmword_C0095980) = dword_13ACAD8[(uint8_t)_mm_cvtsi64_si32(v347)]
                           ^ dword_13ACEF8[_mm_cvtsi64_si32(v347)];
  v350 = _mm_cvtsi64_si32(v348);
  DWORD1(xmmword_C0095980) = dword_13ACAD8[(uint8_t)v349] ^ dword_13ACEF8[v349];
  v351 = _mm_cvtsi64_si32(_m_psrlqi(v348, 0x20u));
  DWORD2(xmmword_C0095980) = dword_13ACAD8[(uint8_t)v350] ^ dword_13ACEF8[v350];
  HIDWORD128(xmmword_C0095980) = dword_13ACAD8[(uint8_t)v351] ^ dword_13ACEF8[v351];
  v352 = _mm_sub_ps(xmmword_C0095980, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8816));
  v353 = _mm_add_ps(v345, _mm_mul_ps(xmmword_C00958C0, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 306)));
  v354 = _mm_sub_ps(
           _mm_max_ps(_mm_min_ps(v352, xmmword_C0095A50), xmmword_C0095A40),
           *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8817));
  v355 = _mm_mul_ps(v352, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 265));
  v356 = _mm_min_ps(
           _mm_add_ps(
             _mm_mul_ps(xmmword_C0095770, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 320)),
             _mm_mul_ps(xmmword_C00957A0, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 317))),
           xmmword_C0095A50);
  xmmword_C00959E0 = _mm_mul_ps(
                                xmmword_C0095980,
                                _mm_mul_ps(
                                  _mm_max_ps(_mm_min_ps(v354, xmmword_C0095A50), xmmword_C0095A40),
                                  *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 177)));
  v357 = _mm_max_ps(v356, xmmword_C0095A40);
  v358 = _mm_add_ps(_mm_mul_ps(xmmword_C00959E0, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 176)), v353);
  *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8816) = _mm_add_ps(v355, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 8816));
  v359 = _mm_mul_ps(xmmword_C0095790, v344[274]);
  xmmword_C0095780 = _mm_max_ps(_mm_min_ps(v358, xmmword_C0095A50), xmmword_C0095A40);
  v360 = _mm_max_ps(
           _mm_min_ps(
             _mm_add_ps(_mm_mul_ps(xmmword_C0095780, v344[291]), _mm_add_ps(v359, v357)),
             xmmword_C0095A50),
           xmmword_C0095A40);
  v344[8817] = _mm_add_ps(_mm_mul_ps(v354, v344[265]), v344[8817]);
  xmmword_C00959B0 = v360;
  v361 = (__m128 *)(((uint32_t *)(uintptr_t)dword_C016CF18) + 10616);
  result = 16 * HIDWORD(qword_C016CF1C);
  v363 = (__m128 *)(((uint32_t *)(uintptr_t)dword_C016CF18) + 18812);
  v364 = _mm_add_ps(_mm_mul_ps(xmmword_C0095780, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 293)), xmmword_C00957B0);
  v365 = _mm_add_ps(_mm_mul_ps(xmmword_C0095780, *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 290)), xmmword_C00957A0);
  v366 = _mm_add_ps(
           _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 312), xmmword_C0095790),
           _mm_mul_ps(*((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 313), xmmword_C00957C0));
  v367 = (__m128 *)(((uint32_t *)(uintptr_t)dword_C016CF18) + 2420);
  *(__m128 *)&((uint32_t *)(uintptr_t)dword_C016CF18)[result / 4 + 10616] = v365;
  v363[result / 0x10] = v366;
  v367[result / 0x10] = v364;
  if ( result == 0 )
  {
    v361[2048] = v365;
    v363[2048] = v366;
    v367[2048] = v364;
  }
  *((__m128 *)((uint32_t *)(uintptr_t)dword_C016CF18) + 19114) = v365;
  return result;

}

