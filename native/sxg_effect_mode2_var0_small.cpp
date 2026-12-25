#include "sxg_effect_mode2_var0_small.hpp"

#include "sxg_effect_mode2.hpp"

namespace sxg {
namespace mode2 {
namespace {

// MMX instructions used by these kernels that are not covered by the shared
// scalar helpers in sxg_effect_mode2.hpp.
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
            const std::uint16_t sign =
                (w & 0x8000u) ? static_cast<std::uint16_t>(0xFFFFu << (16 - n)) : 0u;
            out = static_cast<std::uint16_t>((w >> n) | sign);
        }
        r |= static_cast<M64>(out) << (16 * i);
    }
    return r;
}

inline M64 mm_punpckhdq(M64 a, M64 b) {
    return static_cast<M64>(mm_dword(a, 1)) |
           (static_cast<M64>(mm_dword(b, 1)) << 32);
}

constexpr M64 kMaskLowWords = 0x0000FFFF0000FFFFull;
constexpr M64 kMaskHighWords = 0xFFFF0000FFFF0000ull;

// Shared leading part of sub_2E260/sub_2DDD4 for one four-frame iteration.
// Processes the input delay/FIR stages, the resonant filter, and the first
// ring-tap write.  Returns the values needed by each kernel's second half.
struct PrefixOutcome {
    M64 v39;
    M64 v40;
    M64 v47;
    M64 v48;
    M64 v52;
    M64 v56;
};

PrefixOutcome run_prefix(const std::uint8_t* in, std::uint8_t* ring,
                         std::uint32_t cursor, const Mode2Coefficients& c,
                         Mode2RuntimeState& rt) {
    const M64 in0 = load_le64(in);
    const M64 in4 = load_le64(in + 4);
    const M64 in8 = load_le64(in + 8);

    const M64 v7 = mm_por(mm_cvtsi32_si64(rt.dword(0xCC7A8)),
                          mm_psllqi(in0, 32));
    const M64 v8 = in4;
    const M64 v9 = mm_punpcklwd(v7, in0);
    const M64 v10 = mm_punpcklwd(v8, in8);
    const M64 v11 = mm_pmaddwd(mm_punpckhwd(v7, in0), c.qword(0xCC590));
    const M64 v12 = mm_pmaddwd(mm_punpckhwd(v8, in8), c.qword(0xCC590));
    const M64 v9pm = mm_pmaddwd(v9, c.qword(0xCC590));
    const M64 v10pm = mm_pmaddwd(v10, c.qword(0xCC590));

    rt.set_dword(0xCC7A8, mm_cvtsi64_si32(mm_psrlqi(in8, 32)));
    const M64 v13 = mm_cvtsi32_si64(rt.dword(0xCC7AC));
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
    rt.set_dword(0xCC7AC,
                 mm_cvtsi64_si32(mm_paddsw(v23, mm_psrlwi(v23, 15))));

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
                 mm_cvtsi64_si32(mm_paddsw(v37, mm_psrlwi(v37, 15))));

    const M64 v39 = mm_punpckldq(v33, v38);
    const M64 v40 = mm_punpckhdq(v33, v38);

    const M64 v41 = mm_paddd(mm_cvtsi32_si64(rt.dword(0xCC7B4)),
                             c.qword(0xCC5B8));
    const M64 v42 = mm_punpcklwd(v41, v41);
    rt.set_dword(0xCC7B4, mm_cvtsi64_si32(v41));
    const M64 v43 = mm_psubw(mm_punpckhdq(v42, v42), c.qword(0xCC5C0));
    const M64 v44 = mm_psrawi(v43, 15);
    const M64 v45 = mm_psubsw(mm_pxor(v43, v44), v44);
    const M64 v46 = mm_pmulhw(v45, c.qword(0xCC5C8));
    const M64 v47 = mm_psrlwi(mm_pmullw(v45, c.qword(0xCC5C8)), 1);
    const M64 v48 = mm_paddw(v46, c.qword(0xCC5D0));

    const std::uint32_t v49 =
        (cursor + static_cast<std::uint16_t>(mm_cvtsi64_si32(v48))) & 0x7FFFu;
    const M64 v50 = mm_punpcklwd(v47, v47);
    const M64 v51 = mm_punpckldq(v50, v50);
    const M64 v52 = mm_paddsw(
        mm_psllwi(mm_pmulhw(load_le64(ring + 2 * v49), v51), 1),
        mm_psllwi(mm_pmulhw(
                      load_le64(ring + 2 * ((v49 - 1) & 0x7FFFu)),
                      mm_psubw(0x7FFF7FFF7FFF7FFFull, v51)),
                  1));
    const M64 v53 = mm_paddsw(
        mm_psllwi(mm_pmulhw(v52, c.qword(0xCC5D8)), 1), v40);
    const M64 v54 = mm_paddsw(
        v53, mm_psllwi(mm_psrlwi(v53, 15), 1));

    const std::uint32_t v55 = (cursor + c.word(0xCC630)) & 0x7FFCu;
    store_le64(ring + 2 * v55, v54);
    if (v55 == 0) store_le64(ring + 0x10000, v54);

    const M64 v56 = mm_paddsw(
        mm_psllwi(mm_pmulhw(v40, c.qword(0xCC5E0)), 1),
        mm_psllwi(mm_pmulhw(v52, c.qword(0xCC5E8)), 1));

    return PrefixOutcome{v39, v40, v47, v48, v52, v56};
}

inline M64 ring_tap_mix(const std::uint8_t* ring, std::uint32_t idx, M64 gain) {
    const M64 inv = mm_psubw(0x7FFF7FFF7FFF7FFFull, gain);
    return mm_paddsw(
        mm_psllwi(mm_pmulhw(load_le64(ring + 2 * idx), gain), 1),
        mm_psllwi(mm_pmulhw(
                      load_le64(ring + 2 * ((idx - 1) & 0x7FFFu)), inv),
                  1));
}

// Common tail that mixes the variation output and updates the qword_CC7A0
// accumulator.  `out_hi` corresponds to the first output lane pair and
// `out_lo` to the second.
inline void finish_output(std::uint8_t* out, M64 out_a, M64 out_b,
                          const Mode2Coefficients& c, Mode2RuntimeState& rt) {
    const M64 v64 = rt.qword(0xCC7A0);
    const M64 v65 = mm_psllwi(mm_pmulhw(out_a, v64), 1);
    const M64 v66 = mm_psllwi(mm_pmulhw(out_b, v64), 1);
    store_le64(out, mm_punpcklwd(v66, v65));
    store_le64(out + 8, mm_punpckhwd(v66, v65));

    const M64 v67 = mm_paddsw(
        mm_psllwi(mm_pmulhw(v64, c.qword(0xCC628)), 1), c.qword(0xCC620));
    const M64 v68 = mm_paddsw(
        mm_psllwi(mm_pmulhw(v67, c.qword(0xCC628)), 1), c.qword(0xCC620));
    const M64 v69 = mm_por(mm_psrlqi(v67, 16), v68);
    const M64 v70 = mm_paddsw(
        mm_psllwi(mm_pmulhw(v68, c.qword(0xCC628)), 1), c.qword(0xCC620));
    const M64 v71 = mm_paddsw(
        mm_psllwi(mm_pmulhw(v70, c.qword(0xCC628)), 1), c.qword(0xCC620));
    rt.set_qword(0xCC7A0,
                 mm_por(mm_psrlqi(mm_por(mm_psrlqi(v69, 16), v70), 16), v71));
}

}  // namespace

void render_mode2_var_2e650(std::int16_t* slices, int frames, void* ctx) {
    auto* chain = static_cast<Mode2ChainState*>(ctx);
    const Mode2Coefficients& c = chain->coeff;
    Mode2RuntimeState& rt = chain->runtime;
    std::uint8_t* p = mode2_slice_bytes(slices, 3);
    std::uint32_t cursor = rt.dword(0xCC844);
    const M64 cc740 = c.qword(0xCC740);
    const M64 cc748 = c.qword(0xCC748);

    int remaining = frames;
    while (remaining > 0) {
        const M64 in0 = load_le64(p);
        const M64 in1 = load_le64(p + 8);
        const M64 v5 = rt.qword(0xCC810);
        const M64 v6 = mm_punpcklwd(v5, v5);
        const M64 v7 = mm_punpckhwd(v5, v5);
        store_le64(p, mm_psllwi(mm_pmulhw(in0, v6), 1));
        store_le64(p + 8, mm_psllwi(mm_pmulhw(in1, v7), 1));

        const M64 v9 = mm_paddsw(mm_psllwi(mm_pmulhw(v7, cc740), 1), cc748);
        const M64 v10 = mm_paddsw(mm_psllwi(mm_pmulhw(v9, cc740), 1), cc748);
        const M64 v11 = mm_por(mm_psrlqi(v9, 16), v10);
        const M64 v12 = mm_paddsw(mm_psllwi(mm_pmulhw(v10, cc740), 1), cc748);
        const M64 v13 = mm_paddsw(mm_psllwi(mm_pmulhw(v12, cc740), 1), cc748);
        rt.set_qword(0xCC810,
                     mm_por(mm_psrlqi(mm_por(mm_psrlqi(v11, 16), v12), 16), v13));

        p += 16;
        remaining -= 4;
        cursor += 4;
    }
    rt.set_dword(0xCC844, cursor & 0x7FFCu);
}

void render_mode2_var_2e260(std::int16_t* slices, int frames, void* ctx) {
    auto* chain = static_cast<Mode2ChainState*>(ctx);
    const Mode2Coefficients& c = chain->coeff;
    Mode2RuntimeState& rt = chain->runtime;
    std::uint8_t* p = mode2_slice_bytes(slices, 3);
    std::uint8_t* ring = rt.variation_ring.data();
    std::uint32_t cursor = rt.dword(0xCC828);

    int remaining = frames;
    while (remaining > 0) {
        const PrefixOutcome q = run_prefix(p, ring, cursor, c, rt);

        const std::uint32_t v57 =
            (cursor + static_cast<std::uint16_t>(
                          mm_cvtsi64_si32(mm_psrlqi(q.v48, 16)))) &
            0x7FFFu;
        const M64 v58 = mm_punpcklwd(q.v47, q.v47);
        const M64 v59 = mm_punpckhdq(v58, v58);
        const M64 v60 = ring_tap_mix(ring, v57, v59);
        const M64 v61 = mm_paddsw(
            mm_paddsw(
                mm_psllwi(mm_pmulhw(v60, c.qword(0xCC5F8)), 1), q.v39),
            mm_psllwi(mm_pmulhw(q.v40, c.qword(0xCC600)), 1));
        const M64 v62 = mm_paddsw(
            v61, mm_psllwi(mm_psrlwi(v61, 15), 1));
        const std::uint32_t v63 = (cursor + c.word(0xCC634)) & 0x7FFCu;
        store_le64(ring + 2 * v63, v62);
        if (v63 == 0) store_le64(ring + 0x10000, v62);

        const M64 mix = mm_paddsw(
            mm_psllwi(mm_pmulhw(q.v39, c.qword(0xCC608)), 1),
            mm_psllwi(mm_pmulhw(v60, c.qword(0xCC610)), 1));
        finish_output(p, q.v56, mix, c, rt);

        p += 16;
        remaining -= 4;
        cursor += 4;
    }
    rt.set_dword(0xCC828, cursor & 0x7FFCu);
}

void render_mode2_var_2ddd4(std::int16_t* slices, int frames, void* ctx) {
    auto* chain = static_cast<Mode2ChainState*>(ctx);
    const Mode2Coefficients& c = chain->coeff;
    Mode2RuntimeState& rt = chain->runtime;
    std::uint8_t* p = mode2_slice_bytes(slices, 3);
    std::uint8_t* ring = rt.variation_ring.data();
    std::uint32_t cursor = rt.dword(0xCC82C);

    int remaining = frames;
    while (remaining > 0) {
        const PrefixOutcome q = run_prefix(p, ring, cursor, c, rt);

        // Second tap uses word 2 of the offset vector.
        const std::uint32_t v56idx =
            (cursor + static_cast<std::uint16_t>(
                          mm_cvtsi64_si32(mm_psrlqi(q.v48, 32)))) &
            0x7FFFu;
        const M64 v57 = mm_punpckhdq(q.v47, q.v47);
        const M64 v58mix = ring_tap_mix(ring, v56idx, v57);
        const M64 v58 = mm_paddsw(
            q.v56, mm_psllwi(mm_pmulhw(v58mix, c.qword(0xCC5F0)), 1));

        // Third tap uses word 1.
        const std::uint32_t v59 =
            (cursor + static_cast<std::uint16_t>(
                          mm_cvtsi64_si32(mm_psrlqi(q.v48, 16)))) &
            0x7FFFu;
        const M64 v60 = mm_punpcklwd(q.v47, q.v47);
        const M64 v61 = mm_punpckhdq(v60, v60);
        const M64 v62 = ring_tap_mix(ring, v59, v61);
        const M64 v63 = mm_paddsw(
            mm_paddsw(
                mm_psllwi(mm_pmulhw(v62, c.qword(0xCC5F8)), 1), q.v39),
            mm_psllwi(mm_pmulhw(q.v40, c.qword(0xCC600)), 1));
        const M64 v64 = mm_paddsw(
            v63, mm_psllwi(mm_psrlwi(v63, 15), 1));
        const std::uint32_t v65 = (cursor + c.word(0xCC634)) & 0x7FFCu;
        store_le64(ring + 2 * v65, v64);
        if (v65 == 0) store_le64(ring + 0x10000, v64);

        // Fourth tap uses word 3.
        const std::uint32_t v66 =
            (cursor + static_cast<std::uint16_t>(
                          mm_cvtsi64_si32(mm_psrlqi(q.v48, 48)))) &
            0x7FFFu;
        const M64 v67 = mm_punpckhdq(q.v47, q.v47);
        const M64 v66mix = ring_tap_mix(ring, v66, v67);
        const M64 mix = mm_paddsw(
            mm_paddsw(
                mm_psllwi(mm_pmulhw(q.v39, c.qword(0xCC608)), 1),
                mm_psllwi(mm_pmulhw(v62, c.qword(0xCC610)), 1)),
            mm_psllwi(mm_pmulhw(v66mix, c.qword(0xCC618)), 1));
        finish_output(p, v58, mix, c, rt);

        p += 16;
        remaining -= 4;
        cursor += 4;
    }
    rt.set_dword(0xCC82C, cursor & 0x7FFCu);
}

}  // namespace mode2
}  // namespace sxg
