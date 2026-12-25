#include "sxg_effect_mode2_var0_large.hpp"

#include "sxg_effect_mode2.hpp"

namespace sxg {
namespace mode2 {
namespace {

// ---------------------------------------------------------------------------
// MMX instructions used by these kernels that are not covered by the shared
// scalar helpers in sxg_effect_mode2.hpp.
// ---------------------------------------------------------------------------

inline M64 mm_paddw(M64 a, M64 b) {
    return mm_make(static_cast<std::uint16_t>(mm_word(a, 0) + mm_word(b, 0)),
                   static_cast<std::uint16_t>(mm_word(a, 1) + mm_word(b, 1)),
                   static_cast<std::uint16_t>(mm_word(a, 2) + mm_word(b, 2)),
                   static_cast<std::uint16_t>(mm_word(a, 3) + mm_word(b, 3)));
}

inline M64 mm_psubw(M64 a, M64 b) {
    return mm_make(static_cast<std::uint16_t>(mm_word(a, 0) - mm_word(b, 0)),
                   static_cast<std::uint16_t>(mm_word(a, 1) - mm_word(b, 1)),
                   static_cast<std::uint16_t>(mm_word(a, 2) - mm_word(b, 2)),
                   static_cast<std::uint16_t>(mm_word(a, 3) - mm_word(b, 3)));
}

inline std::uint16_t mm_psubsw_word(std::uint16_t a, std::uint16_t b) {
    const int diff = static_cast<int>(static_cast<std::int16_t>(a)) -
                     static_cast<int>(static_cast<std::int16_t>(b));
    if (diff > 32767) return 32767u;
    if (diff < -32768) return static_cast<std::uint16_t>(-32768);
    return static_cast<std::uint16_t>(static_cast<std::int16_t>(diff));
}

inline M64 mm_psubsw(M64 a, M64 b) {
    return mm_make(mm_psubsw_word(mm_word(a, 0), mm_word(b, 0)),
                   mm_psubsw_word(mm_word(a, 1), mm_word(b, 1)),
                   mm_psubsw_word(mm_word(a, 2), mm_word(b, 2)),
                   mm_psubsw_word(mm_word(a, 3), mm_word(b, 3)));
}

inline M64 mm_pxor(M64 a, M64 b) { return a ^ b; }

inline M64 mm_psrawi(M64 a, int n) {
    M64 r = 0;
    for (int i = 0; i < 4; ++i) {
        const std::uint16_t w = mm_word(a, i);
        std::uint16_t out;
        if (n <= 0) {
            out = w;
        } else if (n >= 16) {
            out = (w & 0x8000u) ? 0xFFFFu : 0u;
        } else {
            const std::uint32_t sign_ext =
                static_cast<std::uint32_t>(static_cast<std::int32_t>(
                    static_cast<std::int16_t>(w)));
            out = static_cast<std::uint16_t>(mm_asr32(sign_ext, n));
        }
        r |= static_cast<M64>(out) << (16 * i);
    }
    return r;
}

inline M64 mm_psubd(M64 a, M64 b) {
    const std::uint32_t d0 = mm_dword(a, 0) - mm_dword(b, 0);
    const std::uint32_t d1 = mm_dword(a, 1) - mm_dword(b, 1);
    return static_cast<M64>(d0) | (static_cast<M64>(d1) << 32);
}

inline M64 mm_pcmpgtd(M64 a, M64 b) {
    const auto cmp = [](std::uint32_t x, std::uint32_t y) -> std::uint32_t {
        return static_cast<std::int32_t>(x) > static_cast<std::int32_t>(y)
                   ? 0xFFFFFFFFu
                   : 0u;
    };
    const std::uint32_t d0 = cmp(mm_dword(a, 0), mm_dword(b, 0));
    const std::uint32_t d1 = cmp(mm_dword(a, 1), mm_dword(b, 1));
    return static_cast<M64>(d0) | (static_cast<M64>(d1) << 32);
}

inline M64 mm_pandn(M64 a, M64 b) { return (~a) & b; }

inline M64 mm_punpckhdq(M64 a, M64 b) {
    return static_cast<M64>(mm_dword(a, 1)) |
           (static_cast<M64>(mm_dword(b, 1)) << 32);
}

// PSRAD mm, m64: all four dwords are shifted by the unsigned 64-bit count in
// the memory operand.  Counts above 31 fill every lane with its sign bit.
inline M64 mm_psrad_count(M64 a, M64 count) {
    const int n = count > 31u ? 31 : static_cast<int>(count);
    return mm_psradi(a, n);
}

constexpr M64 kMaskLowWords = 0x0000FFFF0000FFFFull;
constexpr M64 kMaskHighWords = 0xFFFF0000FFFF0000ull;
constexpr M64 kVec7fff = 0x7FFF7FFF7FFF7FFFull;
constexpr M64 kClampMax = 0x007FFFFF007FFFFFull;
constexpr M64 kClampMin = 0xFF800000FF800000ull;

inline M64 ring_load(const std::uint8_t* ring, std::uint32_t idx) {
    return load_le64(ring + 2u * idx);
}

inline void ring_store4(std::uint8_t* ring, std::uint32_t idx, M64 v) {
    store_le64(ring + 2u * idx, v);
    if (idx == 0) store_le64(ring + 0x10000u, v);
}

inline std::uint32_t ring_tap_index(std::uint32_t counter,
                                    std::uint16_t tap_word) {
    return (counter + static_cast<std::uint32_t>(tap_word)) & 0x7FFFu;
}

inline std::uint32_t ring_write_index(std::uint32_t counter,
                                      std::uint16_t offset_word) {
    return (counter + static_cast<std::uint32_t>(offset_word)) & 0x7FFCu;
}

// ---------------------------------------------------------------------------
// Shared leading filter stages of all five kernels.
// ---------------------------------------------------------------------------

struct FrontOutcome {
    M64 cc7b8;  // punpckldq(v33, v38) / v38 in sub_2C070
    M64 cc7c0;  // punpckhdq(v33, v38) / v39 in sub_2C070
};

FrontOutcome run_front_end(const std::uint8_t* in, const Mode2Coefficients& c,
                           Mode2RuntimeState& rt) {
    const M64 in0 = load_le64(in);
    const M64 in4 = load_le64(in + 4);
    const M64 in8 = load_le64(in + 8);

    const M64 v7 = mm_por(mm_cvtsi32_si64(rt.dword(0xCC7A0)),
                          mm_psllqi(in0, 32));
    const M64 v8 = in4;
    const M64 v9 = mm_punpcklwd(v7, in0);
    const M64 v10 = mm_punpcklwd(v8, in8);
    const M64 v11 = mm_pmaddwd(mm_punpckhwd(v7, in0), c.qword(0xCC590));
    const M64 v12 = mm_pmaddwd(mm_punpckhwd(v8, in8), c.qword(0xCC590));
    const M64 v9pm = mm_pmaddwd(v9, c.qword(0xCC590));
    const M64 v10pm = mm_pmaddwd(v10, c.qword(0xCC590));

    rt.set_dword(0xCC7A0, mm_cvtsi64_si32(mm_psrlqi(in8, 32)));

    const M64 v13 = mm_cvtsi32_si64(rt.dword(0xCC7A8));
    const M64 v14 = mm_punpcklwd(v13, v13);

    const M64 v15 = mm_psradi(
        mm_paddd(mm_pmaddwd(v14, c.qword(0xCC598)), v9pm), 9);
    const M64 v16 = mm_packssdw(v15, v15);
    const M64 v17 = mm_psradi(
        mm_paddd(mm_pmaddwd(mm_punpcklwd(v16, v16), c.qword(0xCC598)), v11),
        9);
    const M64 v18 = mm_packssdw(v17, v17);
    const M64 v19 = mm_punpcklwd(v16, v18);

    const M64 v20 = mm_psradi(
        mm_paddd(mm_pmaddwd(mm_punpcklwd(v18, v18), c.qword(0xCC598)), v10pm),
        9);
    const M64 v21 = mm_packssdw(v20, v20);
    const M64 v22 = mm_psradi(
        mm_paddd(mm_pmaddwd(mm_punpcklwd(v21, v21), c.qword(0xCC598)), v12),
        9);
    const M64 v23 = mm_packssdw(v22, v22);
    const M64 v24 = mm_punpcklwd(v21, v23);
    rt.set_dword(0xCC7A8,
                 mm_cvtsi64_si32(mm_round_toward_zero(v23)));

    const M64 v25 = mm_pmaddwd(v19, c.qword(0xCC5A0));
    const M64 v26 = mm_pmaddwd(v24, c.qword(0xCC5A0));
    const M64 v27 = mm_pmaddwd(
        mm_por(mm_pand(v24, kMaskLowWords), mm_pand(v19, kMaskHighWords)),
        c.qword(0xCC5A8));

    const M64 v28 = mm_cvtsi32_si64(rt.dword(0xCC7B0));
    const M64 v29 = mm_psradi(
        mm_paddd(
            mm_pmaddwd(mm_punpcklwd(v28, v28), c.qword(0xCC5B0)),
            mm_pmaddwd(
                mm_por(mm_pand(v19, kMaskLowWords),
                       mm_pand(v14, kMaskHighWords)),
                c.qword(0xCC5A8))),
        9);
    const M64 v30 = mm_packssdw(v29, v29);
    const M64 v31 = mm_psradi(
        mm_paddd(mm_pmaddwd(mm_punpcklwd(v30, v30), c.qword(0xCC5B0)), v25),
        9);
    const M64 v32 = mm_packssdw(v31, v31);
    const M64 v33 = mm_punpcklwd(v30, v32);
    const M64 v34 = mm_psradi(
        mm_paddd(mm_pmaddwd(mm_punpcklwd(v32, v32), c.qword(0xCC5B0)), v27),
        9);
    const M64 v35 = mm_packssdw(v34, v34);
    const M64 v36 = mm_psradi(
        mm_paddd(mm_pmaddwd(mm_punpcklwd(v35, v35), c.qword(0xCC5B0)), v26),
        9);
    const M64 v37 = mm_packssdw(v36, v36);
    const M64 v38 = mm_punpcklwd(v35, v37);
    rt.set_dword(0xCC7B0,
                 mm_cvtsi64_si32(mm_round_toward_zero(v37)));

    FrontOutcome out;
    out.cc7b8 = mm_punpckldq(v33, v38);
    out.cc7c0 = mm_punpckhdq(v33, v38);
    return out;
}

// Feedback sums v97/v96 of sub_2C2E0/sub_2C7FC/sub_2CF40/sub_2D684.
struct FeedbackOutcome {
    M64 hi;  // v97 (mm0)
    M64 lo;  // v96 (mm1)
};

FeedbackOutcome run_feedback(const Mode2Coefficients& c,
                             const Mode2RuntimeState& rt) {
    const M64 ct = rt.qword(0xCC7C0);
    const M64 b8 = rt.qword(0xCC7B8);
    const M64 e0 = rt.qword(0xCC7E0);
    const M64 f0 = rt.qword(0xCC7F0);
    const M64 f8 = rt.qword(0xCC7F8);
    const M64 p08 = rt.qword(0xCC808);

    const M64 hi = mm_paddsw(
        mm_paddsw(
            mm_paddsw(
                mm_paddsw(
                    mm_psllwi(mm_pmulhw(c.qword(0xCC6F0), ct), 1),
                    mm_psllwi(mm_pmulhw(c.qword(0xCC700), b8), 1)),
                mm_psllwi(mm_pmulhw(c.qword(0xCC710), f8), 1)),
            mm_psllwi(mm_pmulhw(c.qword(0xCC720), p08), 1)),
        mm_psllwi(mm_pmulhw(c.qword(0xCC730), f0), 1));

    const M64 lo = mm_paddsw(
        mm_paddsw(
            mm_paddsw(
                mm_paddsw(
                    mm_psllwi(mm_pmulhw(c.qword(0xCC6F8), ct), 1),
                    mm_psllwi(mm_pmulhw(c.qword(0xCC708), b8), 1)),
                mm_psllwi(mm_pmulhw(c.qword(0xCC718), e0), 1)),
            mm_psllwi(mm_pmulhw(c.qword(0xCC728), p08), 1)),
        mm_psllwi(mm_pmulhw(c.qword(0xCC738), f0), 1));
    FeedbackOutcome out;
    out.hi = hi;
    out.lo = lo;
    return out;
}

// Writes one 4-frame stereo block to slice 3 and advances the CC810 envelope
// state shared by all five kernels.
void write_block_and_tail(std::uint8_t* out, M64 hi, M64 lo,
                          const Mode2Coefficients& c, Mode2RuntimeState& rt) {
    const M64 old810 = rt.qword(0xCC810);
    const M64 v99 = mm_punpcklwd(old810, old810);
    const M64 v100 = mm_punpckhwd(old810, old810);

    store_le64(out, mm_psllwi(mm_pmulhw(mm_punpcklwd(hi, lo), v99), 1));
    store_le64(out + 8,
               mm_psllwi(mm_pmulhw(mm_punpckhwd(hi, lo), v100), 1));

    const M64 cc740 = c.qword(0xCC740);
    const M64 cc748 = c.qword(0xCC748);
    const M64 v101 =
        mm_paddsw(mm_psllwi(mm_pmulhw(v100, cc740), 1), cc748);
    const M64 v102 =
        mm_paddsw(mm_psllwi(mm_pmulhw(v101, cc740), 1), cc748);
    const M64 v103 = mm_por(mm_psrlqi(v101, 16), v102);
    const M64 v104 =
        mm_paddsw(mm_psllwi(mm_pmulhw(v102, cc740), 1), cc748);
    const M64 next810 = mm_por(
        mm_psrlqi(mm_por(mm_psrlqi(v103, 16), v104), 16),
        mm_paddsw(mm_psllwi(mm_pmulhw(v104, cc740), 1), cc748));
    rt.set_qword(0xCC810, next810);
}

// ---------------------------------------------------------------------------
// sub_2C2E0: ring-delay taps with qword FIR filters and ring feedback writes.
// ---------------------------------------------------------------------------
void render_var_2c2e0(std::int16_t* slices, int frames, void* ctx) {
    Mode2ChainState& chain = *static_cast<Mode2ChainState*>(ctx);
    const Mode2Coefficients& c = chain.coeff;
    Mode2RuntimeState& rt = chain.runtime;
    std::uint8_t* p = mode2_slice_bytes(slices, 3);
    std::uint8_t* const ring = rt.variation_ring.data();

    std::uint32_t counter = rt.dword(0xCC83C);
    for (int remaining = frames; remaining > 0; remaining -= 4) {
        const FrontOutcome f = run_front_end(p, c, rt);
        rt.set_qword(0xCC7B8, f.cc7b8);
        rt.set_qword(0xCC7C0, f.cc7c0);

        const M64 tap_base = mm_paddw(0, c.qword(0xCC680));

        const std::uint32_t idx1 = ring_tap_index(
            counter,
            static_cast<std::uint16_t>(
                mm_cvtsi64_si32(mm_psrlqi(tap_base, 16))));
        const M64 old7e0 = rt.qword(0xCC7E0);
        const M64 new7e0 = ring_load(ring, idx1);
        rt.set_qword(0xCC7E0, new7e0);
        const M64 v41 = mm_por(mm_psrlqi(old7e0, 48),
                               mm_psllqi(new7e0, 16));
        const M64 new7e8 = mm_packssdw(
            mm_psradi(
                mm_pmaddwd(mm_punpcklwd(v41, new7e0), c.qword(0xCC690)), 9),
            mm_psradi(
                mm_pmaddwd(mm_punpckhwd(v41, new7e0), c.qword(0xCC690)), 9));
        rt.set_qword(0xCC7E8, new7e8);

        const std::uint32_t idx2 = ring_tap_index(
            counter,
            static_cast<std::uint16_t>(
                mm_cvtsi64_si32(mm_psrlqi(tap_base, 48))));
        const M64 new7f0 = ring_load(ring, idx2);
        rt.set_qword(0xCC7F0, new7f0);

        const std::uint32_t idx3 = ring_tap_index(
            counter,
            static_cast<std::uint16_t>(
                mm_cvtsi64_si32(tap_base)));
        const M64 old7f8 = rt.qword(0xCC7F8);
        const M64 new7f8 = ring_load(ring, idx3);
        rt.set_qword(0xCC7F8, new7f8);
        const M64 v43 = mm_por(mm_psrlqi(old7f8, 48),
                               mm_psllqi(new7f8, 16));
        const M64 new800 = mm_packssdw(
            mm_psradi(
                mm_pmaddwd(mm_punpcklwd(v43, new7f8), c.qword(0xCC6A0)), 9),
            mm_psradi(
                mm_pmaddwd(mm_punpckhwd(v43, new7f8), c.qword(0xCC6A0)), 9));
        rt.set_qword(0xCC800, new800);

        const std::uint32_t idx4 = ring_tap_index(
            counter,
            static_cast<std::uint16_t>(
                mm_cvtsi64_si32(mm_psrlqi(tap_base, 32))));
        const M64 new808 = ring_load(ring, idx4);
        rt.set_qword(0xCC808, new808);

        const M64 v44 = mm_paddsw(
            mm_paddsw(
                mm_psllwi(mm_pmulhw(f.cc7c0, c.qword(0xCC6B0)), 1),
                mm_psllwi(mm_pmulhw(new800, c.qword(0xCC6B8)), 1)),
            mm_psllwi(mm_pmulhw(new7e8, c.qword(0xCC6C0)), 1));
        const M64 v45 =
            mm_paddsw(v44, mm_psllwi(mm_psrlwi(v44, 15), 1));
        ring_store4(ring,
                    ring_write_index(counter, c.word(0xCC6C8)), v45);

        const M64 v47 = mm_paddsw(
            mm_paddsw(
                mm_paddsw(
                    mm_psllwi(mm_pmulhw(f.cc7c0, c.qword(0xCC6D0)), 1),
                    f.cc7b8),
                mm_psllwi(mm_pmulhw(new800, c.qword(0xCC6D8)), 1)),
            mm_psllwi(mm_pmulhw(new7e8, c.qword(0xCC6E0)), 1));
        const M64 v48 =
            mm_paddsw(v47, mm_psllwi(mm_psrlwi(v47, 15), 1));
        ring_store4(ring,
                    ring_write_index(counter, c.word(0xCC6E8)), v48);

        const FeedbackOutcome fb = run_feedback(c, rt);
        write_block_and_tail(p, fb.hi, fb.lo, c, rt);

        p += 16;
        counter += 4;
    }
    rt.set_dword(0xCC83C, counter & 0x7FFCu);
}

// ---------------------------------------------------------------------------
// sub_2C7FC / sub_2CF40 / sub_2D684: resonant filter, delay interpolation,
// and ring feedback writes.
// ---------------------------------------------------------------------------
template <std::uint32_t kCounterAddr, bool kAlt678>
void render_var_delay(std::int16_t* slices, int frames, void* ctx) {
    Mode2ChainState& chain = *static_cast<Mode2ChainState*>(ctx);
    Mode2Coefficients& c = chain.coeff;
    Mode2RuntimeState& rt = chain.runtime;
    std::uint8_t* p = mode2_slice_bytes(slices, 3);
    std::uint8_t* const ring = rt.variation_ring.data();

    std::uint32_t counter = rt.dword(kCounterAddr);
    for (int remaining = frames; remaining > 0; remaining -= 4) {
        const FrontOutcome f = run_front_end(p, c, rt);
        rt.set_qword(0xCC7B8, f.cc7b8);
        rt.set_qword(0xCC7C0, f.cc7c0);

        const M64 v39 = mm_paddd(mm_cvtsi32_si64(rt.dword(0xCC7C8)),
                                 c.qword(0xCC5B8));
        rt.set_dword(0xCC7C8, mm_cvtsi64_si32(v39));

        const M64 v40 = mm_punpcklwd(v39, v39);
        const M64 v41 = mm_punpckhdq(v40, v40);

        const M64 v42 = mm_psllwi(
            mm_pmulhw(
                mm_psllwi(mm_pmulhw(v41, c.qword(0xCC5C0)), 3),
                c.qword(0xCC5C8)),
            3);
        const M64 v43 = mm_psubw(v41, c.qword(0xCC5D0));
        const M64 v44 = mm_psubw(v42, c.qword(0xCC5D8));
        const M64 v45 = mm_psrawi(v43, 15);
        const M64 v46 = mm_psubsw(mm_pxor(v43, v45), v45);
        const M64 v47 = mm_psrawi(v44, 15);
        const M64 v48 = mm_psubsw(mm_pxor(v44, v47), v47);

        const M64 v49 = mm_psubsw(v46, c.qword(0xCC5E0));
        const M64 v50 = mm_psradi(
            mm_pmaddwd(mm_punpcklwd(v49, v49), c.qword(0xCC5F0)), 7);
        const M64 v48b = mm_psubsw(v48, c.qword(0xCC5E8));
        const M64 v51 = mm_psradi(
            mm_pmaddwd(mm_punpckhdq(v49, v48b), c.qword(0xCC5F8)), 7);

        const M64 old7d0 = rt.qword(0xCC7D0);
        const M64 old7d8 = rt.qword(0xCC7D8);
        const M64 v52 = mm_psradi(
            mm_pmaddwd(mm_psradi(old7d0, 8), c.qword(0xCC620)), 7);
        const M64 v53 = mm_psradi(
            mm_pmaddwd(mm_psradi(old7d8, 8), c.qword(0xCC628)), 7);

        const M64 v54a = mm_punpckldq(
            mm_psrad_count(v50, c.qword(0xCC600)),
            mm_psrad_count(mm_psrlqi(v50, 32), c.qword(0xCC610)));
        const M64 v54b = mm_punpckldq(
            mm_psrad_count(v52, c.qword(0xCC630)),
            mm_psrad_count(mm_psrlqi(v52, 32), c.qword(0xCC640)));
        const M64 v54 = mm_psubd(mm_paddd(v54a, old7d0), v54b);

        const M64 v55a = mm_punpckldq(
            mm_psrad_count(v51, c.qword(0xCC608)),
            mm_psrad_count(mm_psrlqi(v51, 32), c.qword(0xCC618)));
        const M64 v55b = mm_punpckldq(
            mm_psrad_count(v53, c.qword(0xCC638)),
            mm_psrad_count(mm_psrlqi(v53, 32), c.qword(0xCC648)));
        const M64 v55 = mm_psubd(mm_paddd(v55a, old7d8), v55b);

        const M64 v56 = mm_pcmpgtd(v54, kClampMax);
        const M64 v57 = mm_pcmpgtd(v55, kClampMax);
        const M64 v58 = mm_por(mm_pandn(v56, v54), mm_psrldi(v56, 9));
        const M64 v59 = mm_por(mm_pandn(v57, v55), mm_psrldi(v57, 9));
        const M64 v60 = mm_pcmpgtd(kClampMin, v58);
        const M64 v61 = mm_pcmpgtd(kClampMin, v59);
        const M64 new7d0 =
            mm_por(mm_pandn(v60, v58), mm_pslldi(v60, 23));
        const M64 new7d8 =
            mm_por(mm_pandn(v61, v59), mm_pslldi(v61, 23));
        rt.set_qword(0xCC7D0, new7d0);
        rt.set_qword(0xCC7D8, new7d8);

        const M64 v62 =
            mm_psradi(mm_psubd(new7d0, c.qword(0xCC650)), 6);
        const M64 v63 =
            mm_psradi(mm_psubd(new7d8, c.qword(0xCC658)), 6);
        const M64 v64 = mm_packssdw(v62, v62);
        const M64 v65 = mm_packssdw(v63, v63);
        const M64 v66 = mm_punpcklwd(v48, v64);
        const M64 v67 =
            mm_psllwi(mm_pmulhw(v64, c.qword(0xCC660)), 1);
        const M64 v68 =
            mm_psllwi(mm_pmulhw(v65, c.qword(0xCC668)), 1);
        const M64 v69 = mm_punpcklwd(v67, v67);
        const M64 v70 = mm_punpcklwd(v68, v68);
        c.set_qword(0xCC698, mm_punpckldq(v69, v69));
        c.set_qword(0xCC688, mm_punpckhdq(v69, v69));
        c.set_qword(0xCC6A8, mm_punpckldq(v70, v70));

        const M64 v71 = mm_pmaddwd(v66, c.qword(0xCC670));
        M64 v72;
        if constexpr (kAlt678) {
            const M64 alt = mm_punpcklwd(mm_punpcklwd(v65, v65),
                                         mm_punpckhwd(v48, v48));
            v72 = mm_pmaddwd(alt, c.qword(0xCC678));
        } else {
            v72 = mm_pmaddwd(v65, c.qword(0xCC678));
        }
        const M64 v73 = mm_punpcklwd(v71, v72);
        const M64 v74 = mm_punpckhwd(v71, v72);
        const M64 v75 = mm_psrlwi(mm_punpcklwd(v73, v74), 1);
        const M64 v76 = mm_paddw(mm_punpckhwd(v73, v74), c.qword(0xCC680));

        // Tap 1 (word 1 of v76), doubly delayed state CC7E0/CC7E8.
        {
            const std::uint32_t idx = ring_tap_index(
                counter,
                static_cast<std::uint16_t>(
                    mm_cvtsi64_si32(mm_psrlqi(v76, 16))));
            const M64 v78 = mm_punpcklwd(v75, v75);
            const M64 v79 = mm_punpckhdq(v78, v78);
            const M64 v80 = mm_paddsw(
                mm_psllwi(mm_pmulhw(ring_load(ring, idx), v79), 1),
                mm_psllwi(
                    mm_pmulhw(ring_load(ring, (idx - 1) & 0x7FFF),
                              mm_psubw(kVec7fff, v79)),
                    1));
            const M64 v7e0 = mm_paddsw(
                v80,
                mm_psllwi(mm_pmulhw(v80, c.qword(0xCC688)), 1));
            rt.set_qword(0xCC7E0, v7e0);
            rt.set_qword(0xCC7E8, v7e0);
        }

        // Tap 2 (word 3 of v76), state CC7F0.
        {
            const std::uint32_t idx = ring_tap_index(
                counter,
                static_cast<std::uint16_t>(
                    mm_cvtsi64_si32(mm_psrlqi(v76, 48))));
            const M64 v82 = mm_punpckhwd(v75, v75);
            const M64 v83 = mm_punpckhdq(v82, v82);
            const M64 v7f0 = mm_paddsw(
                mm_psllwi(mm_pmulhw(ring_load(ring, idx), v83), 1),
                mm_psllwi(
                    mm_pmulhw(ring_load(ring, (idx - 1) & 0x7FFF),
                              mm_psubw(kVec7fff, v83)),
                    1));
            rt.set_qword(0xCC7F0, v7f0);
        }

        // Tap 3 (word 0 of v76), doubly delayed state CC7F8/CC800.
        {
            const std::uint32_t idx = ring_tap_index(
                counter,
                static_cast<std::uint16_t>(
                    mm_cvtsi64_si32(v76)));
            const M64 v85 = mm_punpcklwd(v75, v75);
            const M64 v86 = mm_punpckldq(v85, v85);
            const M64 v87 = mm_paddsw(
                mm_psllwi(mm_pmulhw(ring_load(ring, idx), v86), 1),
                mm_psllwi(
                    mm_pmulhw(ring_load(ring, (idx - 1) & 0x7FFF),
                              mm_psubw(kVec7fff, v86)),
                    1));
            const M64 v7f8 = mm_paddsw(
                v87,
                mm_psllwi(mm_pmulhw(v87, c.qword(0xCC698)), 1));
            rt.set_qword(0xCC7F8, v7f8);
            rt.set_qword(0xCC800, v7f8);
        }

        // Tap 4 (word 2 of v76), state CC808.
        {
            const std::uint32_t idx = ring_tap_index(
                counter,
                static_cast<std::uint16_t>(
                    mm_cvtsi64_si32(mm_psrlqi(v76, 32))));
            const M64 v89 = mm_punpckhwd(v75, v75);
            const M64 v90 = mm_punpckldq(v89, v89);
            const M64 v91 = mm_paddsw(
                mm_psllwi(mm_pmulhw(ring_load(ring, idx), v90), 1),
                mm_psllwi(
                    mm_pmulhw(ring_load(ring, (idx - 1) & 0x7FFF),
                              mm_psubw(kVec7fff, v90)),
                    1));
            rt.set_qword(
                0xCC808,
                mm_paddsw(v91,
                          mm_psllwi(mm_pmulhw(v91, c.qword(0xCC6A8)), 1)));
        }

        const M64 v92 =
            mm_psllwi(mm_pmulhw(f.cc7c0, c.qword(0xCC6B0)), 1);
        ring_store4(ring,
                    ring_write_index(counter, c.word(0xCC6C8)), v92);

        const M64 v94 = mm_paddsw(
            mm_psllwi(mm_pmulhw(f.cc7c0, c.qword(0xCC6D0)), 1), f.cc7b8);
        ring_store4(ring,
                    ring_write_index(counter, c.word(0xCC6E8)), v94);

        const FeedbackOutcome fb = run_feedback(c, rt);
        write_block_and_tail(p, fb.hi, fb.lo, c, rt);

        p += 16;
        counter += 4;
    }
    rt.set_dword(kCounterAddr, counter & 0x7FFCu);
}

}  // namespace

// ---------------------------------------------------------------------------
// Public entry points.
// ---------------------------------------------------------------------------

void render_mode2_var_2c070(std::int16_t* slices, int frames, void* ctx) {
    Mode2ChainState& chain = *static_cast<Mode2ChainState*>(ctx);
    const Mode2Coefficients& c = chain.coeff;
    Mode2RuntimeState& rt = chain.runtime;
    std::uint8_t* p = mode2_slice_bytes(slices, 3);

    std::uint32_t counter = rt.dword(0xCC840);
    for (int remaining = frames; remaining > 0; remaining -= 4) {
        const FrontOutcome f = run_front_end(p, c, rt);
        write_block_and_tail(p, f.cc7b8, f.cc7c0, c, rt);
        p += 16;
        counter += 4;
    }
    rt.set_dword(0xCC840, counter & 0x7FFCu);
}

void render_mode2_var_2c2e0(std::int16_t* slices, int frames, void* ctx) {
    render_var_2c2e0(slices, frames, ctx);
}

void render_mode2_var_2c7fc(std::int16_t* slices, int frames, void* ctx) {
    render_var_delay<0xCC838u, false>(slices, frames, ctx);
}

void render_mode2_var_2cf40(std::int16_t* slices, int frames, void* ctx) {
    render_var_delay<0xCC834u, false>(slices, frames, ctx);
}

void render_mode2_var_2d684(std::int16_t* slices, int frames, void* ctx) {
    render_var_delay<0xCC830u, true>(slices, frames, ctx);
}

}  // namespace mode2
}  // namespace sxg
