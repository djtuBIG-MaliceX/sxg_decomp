#include "sxg_effect_mode2_chorus.hpp"

namespace sxg {
namespace mode2 {
namespace {

inline constexpr M64 mm_punpckhdq(M64 a, M64 b) {
    return static_cast<M64>(mm_dword(a, 1)) |
           (static_cast<M64>(mm_dword(b, 1)) << 32);
}

// Packed word add/subtract that wrap (PADDW/PSUBW) and saturate (PSUBSW).
inline M64 mm_paddw(M64 a, M64 b) {
    M64 r = 0;
    for (int i = 0; i < 4; ++i) {
        const std::uint16_t v = static_cast<std::uint16_t>(
            mm_word(a, i) + mm_word(b, i));
        r |= static_cast<M64>(v) << (16 * i);
    }
    return r;
}

inline M64 mm_psubw(M64 a, M64 b) {
    M64 r = 0;
    for (int i = 0; i < 4; ++i) {
        const std::uint16_t v = static_cast<std::uint16_t>(
            mm_word(a, i) - mm_word(b, i));
        r |= static_cast<M64>(v) << (16 * i);
    }
    return r;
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

inline std::uint16_t mm_psraw_word(std::uint16_t a, int n) {
    if (n <= 0) return a;
    if (n >= 16) return (a & 0x8000u) ? 0xFFFFu : 0u;
    const std::uint16_t shifted = static_cast<std::uint16_t>(a >> n);
    const std::uint16_t sign = (a & 0x8000u)
                                   ? static_cast<std::uint16_t>(0xFFFFu << (16 - n))
                                   : 0u;
    return static_cast<std::uint16_t>(shifted | sign);
}

inline M64 mm_psrawi(M64 a, int n) {
    return mm_make(mm_psraw_word(mm_word(a, 0), n),
                   mm_psraw_word(mm_word(a, 1), n),
                   mm_psraw_word(mm_word(a, 2), n),
                   mm_psraw_word(mm_word(a, 3), n));
}

// Shared front half of sub_2BC98/sub_2B824: input delay/filter lattice,
// phase accumulator and LFO.  Updates CC790, CC794, CC798 and CC79C;
// returns v39, v40 (filter outputs) and v47, v48 (LFO fraction/offsets).
void chorus_front(const Mode2Coefficients& c, Mode2RuntimeState& rt,
                  const std::uint8_t* v4, M64& out_v39, M64& out_v40,
                  M64& out_v47, M64& out_v48) {
    const M64 cc4e8 = c.qword(0xCC4E8);
    const M64 cc4f0 = c.qword(0xCC4F0);
    const M64 cc4f8 = c.qword(0xCC4F8);
    const M64 cc500 = c.qword(0xCC500);
    const M64 cc508 = c.qword(0xCC508);
    const M64 cc510 = c.qword(0xCC510);
    const M64 cc518 = c.qword(0xCC518);
    const M64 cc520 = c.qword(0xCC520);
    const M64 cc528 = c.qword(0xCC528);
    constexpr M64 kMaskLowDwords = 0x0000FFFF0000FFFFULL;
    constexpr M64 kMaskHighDwords = 0xFFFF0000FFFF0000ULL;

    const M64 v6 = load_le64(v4 + 8);
    const M64 v8 = load_le64(v4 + 4);
    const M64 v7 = mm_por(mm_cvtsi32_si64(rt.dword(0xCC790)),
                          mm_psllqi(load_le64(v4), 32));
    const M64 m0 = load_le64(v4);
    const M64 v9 = mm_punpcklwd(v7, m0);
    const M64 v10 = mm_punpcklwd(v8, v6);
    const M64 v11 = mm_pmaddwd(mm_punpckhwd(v7, m0), cc4e8);
    const M64 v12 = mm_pmaddwd(mm_punpckhwd(v8, v6), cc4e8);
    rt.set_dword(0xCC790, mm_cvtsi64_si32(mm_psrlqi(v6, 32)));

    const M64 v13 = mm_cvtsi32_si64(rt.dword(0xCC794));
    const M64 v14 = mm_punpcklwd(v13, v13);
    const M64 v15 = mm_psradi(
        mm_paddd(mm_pmaddwd(v14, cc4f0), mm_pmaddwd(v9, cc4e8)), 9);
    const M64 v16 = mm_packssdw(v15, v15);
    const M64 v17 = mm_psradi(
        mm_paddd(mm_pmaddwd(mm_punpcklwd(v16, v16), cc4f0), v11), 9);
    const M64 v18 = mm_packssdw(v17, v17);
    const M64 v19 = mm_punpcklwd(v16, v18);
    const M64 v20 = mm_psradi(
        mm_paddd(mm_pmaddwd(mm_punpcklwd(v18, v18), cc4f0),
                 mm_pmaddwd(v10, cc4e8)),
        9);
    const M64 v21 = mm_packssdw(v20, v20);
    const M64 v22 = mm_psradi(
        mm_paddd(mm_pmaddwd(mm_punpcklwd(v21, v21), cc4f0), v12), 9);
    const M64 v23 = mm_packssdw(v22, v22);
    const M64 v24 = mm_punpcklwd(v21, v23);
    rt.set_dword(0xCC794, mm_cvtsi64_si32(
                              mm_paddsw(v23, mm_psrlwi(v23, 15))));

    const M64 v25 = mm_pmaddwd(v19, cc4f8);
    const M64 v26 = mm_pmaddwd(v24, cc4f8);
    const M64 v27 = mm_pmaddwd(
        mm_por(mm_pand(v24, kMaskLowDwords),
               mm_pand(v19, kMaskHighDwords)),
        cc500);
    const M64 v28 = mm_cvtsi32_si64(rt.dword(0xCC798));
    const M64 v29 = mm_psradi(
        mm_paddd(
            mm_pmaddwd(mm_punpcklwd(v28, v28), cc508),
            mm_pmaddwd(mm_por(mm_pand(v19, kMaskLowDwords),
                              mm_pand(v14, kMaskHighDwords)),
                       cc500)),
        9);
    const M64 v30 = mm_packssdw(v29, v29);
    const M64 v31 = mm_psradi(
        mm_paddd(mm_pmaddwd(mm_punpcklwd(v30, v30), cc508), v25), 9);
    const M64 v32 = mm_packssdw(v31, v31);
    const M64 v33 = mm_punpcklwd(v30, v32);
    const M64 v34 = mm_psradi(
        mm_paddd(mm_pmaddwd(mm_punpcklwd(v32, v32), cc508), v27), 9);
    const M64 v35 = mm_packssdw(v34, v34);
    const M64 v36 = mm_psradi(
        mm_paddd(mm_pmaddwd(mm_punpcklwd(v35, v35), cc508), v26), 9);
    const M64 v37 = mm_packssdw(v36, v36);
    const M64 v38 = mm_punpcklwd(v35, v37);
    rt.set_dword(0xCC798, mm_cvtsi64_si32(
                              mm_paddsw(v37, mm_psrlwi(v37, 15))));
    const M64 v39 = mm_punpckldq(v33, v38);
    const M64 v40 = mm_punpckhdq(v33, v38);

    const M64 v41 = mm_paddd(mm_cvtsi32_si64(rt.dword(0xCC79C)), cc510);
    const M64 v42 = mm_punpcklwd(v41, v41);
    rt.set_dword(0xCC79C, mm_cvtsi64_si32(v41));
    const M64 v43 = mm_psubw(mm_punpckhdq(v42, v42), cc518);
    const M64 v44 = mm_psrawi(v43, 15);
    const M64 v45 = mm_psubsw(v43 ^ v44, v44);
    const M64 v46 = mm_pmulhw(v45, cc520);
    const M64 v47 = mm_psrlwi(mm_pmullw(v45, cc520), 1);
    const M64 v48 = mm_paddw(v46, cc528);

    out_v39 = v39;
    out_v40 = v40;
    out_v47 = v47;
    out_v48 = v48;
}

// CC788 LFO phase smoothing recurrence shared by both kernels.
M64 chorus_update_cc788(M64 v64, M64 cc580, M64 cc578) {
    const M64 v67 = mm_paddsw(mm_psllwi(mm_pmulhw(v64, cc580), 1), cc578);
    const M64 v68 = mm_paddsw(mm_psllwi(mm_pmulhw(v67, cc580), 1), cc578);
    const M64 v69 = mm_por(mm_psrlqi(v67, 16), v68);
    const M64 v70 = mm_paddsw(mm_psllwi(mm_pmulhw(v68, cc580), 1), cc578);
    return mm_por(
        mm_psrlqi(mm_por(mm_psrlqi(v69, 16), v70), 16),
        mm_paddsw(mm_psllwi(mm_pmulhw(v70, cc580), 1), cc578));
}

// Interpolated ring read used four times per block.  The ring is 0x2000
// int16 samples with an 8-byte mirror at byte offset 0x4000 for the wrap
// reads at index 0x1FFF.
M64 chorus_ring_pair(const std::uint8_t* ring, std::uint32_t idx, M64 frac) {
    const M64 cur = load_le64(ring + 2 * idx);
    const M64 prev = load_le64(ring + 2 * ((idx - 1u) & 0x1FFFu));
    const M64 inv = mm_psubw(0x7FFF7FFF7FFF7FFFULL, frac);
    return mm_paddsw(mm_psllwi(mm_pmulhw(cur, frac), 1),
                     mm_psllwi(mm_pmulhw(prev, inv), 1));
}

void chorus_store_ring(std::uint8_t* ring, std::uint32_t idx, M64 value) {
    store_le64(ring + 2 * idx, value);
    if (idx == 0) store_le64(ring + 0x4000, value);
}

}  // namespace

// ---------------------------------------------------------------------------
// sub_2BC98
// ---------------------------------------------------------------------------

void render_mode2_chorus_2bc98(std::int16_t* slices, int frames, void* ctx) {
    auto* chain = static_cast<Mode2ChainState*>(ctx);
    const Mode2Coefficients& c = chain->coeff;
    Mode2RuntimeState& rt = chain->runtime;
    std::uint8_t* ring = rt.chorus_ring.data();
    std::uint8_t* v4 = mode2_slice_bytes(slices, 2);

    const M64 cc530 = c.qword(0xCC530);
    const M64 cc540 = c.qword(0xCC540);
    const M64 cc550 = c.qword(0xCC550);
    const M64 cc558 = c.qword(0xCC558);
    const M64 cc568 = c.qword(0xCC568);
    const M64 cc578 = c.qword(0xCC578);
    const M64 cc580 = c.qword(0xCC580);
    const std::uint32_t d588 = c.word(0xCC588);
    const std::uint32_t d58c = c.word(0xCC58C);

    M64 cc788 = rt.qword(0xCC788);
    std::uint16_t v5 = static_cast<std::uint16_t>(rt.dword(0xCC820));

    int a2 = frames;
    while (a2 > 0) {
        M64 v39, v40, v47, v48;
        chorus_front(c, rt, v4, v39, v40, v47, v48);

        const M64 v50 = mm_punpcklwd(v47, v47);
        const M64 v51 = mm_punpckldq(v50, v50);
        const std::uint32_t v49 =
            (static_cast<std::uint32_t>(v5) + mm_word(v48, 0)) & 0x1FFFu;
        const M64 v52 = chorus_ring_pair(ring, v49, v51);
        const M64 v53 =
            mm_paddsw(mm_psllwi(mm_pmulhw(v52, cc530), 1), v40);
        const M64 v54 = mm_paddsw(v53, mm_psllwi(mm_psrlwi(v53, 15), 1));
        const std::uint32_t v55 =
            (static_cast<std::uint32_t>(v5) + d588) & 0x1FFCu;
        chorus_store_ring(ring, v55, v54);

        const M64 v56 = mm_psllwi(mm_pmulhw(v52, cc540), 1);
        const std::uint32_t v57 =
            (static_cast<std::uint32_t>(v5) + mm_word(v48, 1)) & 0x1FFFu;
        const M64 v58 = mm_punpcklwd(v47, v47);
        const M64 v59 = mm_punpckhdq(v58, v58);
        const M64 v60 = chorus_ring_pair(ring, v57, v59);
        const M64 v61 = mm_paddsw(
            mm_paddsw(mm_psllwi(mm_pmulhw(v60, cc550), 1), v39),
            mm_psllwi(mm_pmulhw(v40, cc558), 1));
        const M64 v62 = mm_paddsw(v61, mm_psllwi(mm_psrlwi(v61, 15), 1));
        const std::uint32_t v63 =
            (static_cast<std::uint32_t>(v5) + d58c) & 0x1FFCu;
        chorus_store_ring(ring, v63, v62);

        const M64 v64 = cc788;
        const M64 v65 = mm_psllwi(mm_pmulhw(v56, cc788), 1);
        const M64 v66 = mm_psllwi(
            mm_pmulhw(mm_psllwi(mm_pmulhw(v60, cc568), 1), cc788), 1);
        store_le64(v4, mm_punpcklwd(v66, v65));
        store_le64(v4 + 8, mm_punpckhwd(v66, v65));
        cc788 = chorus_update_cc788(v64, cc580, cc578);

        v4 += 16;
        a2 -= 4;
        v5 = static_cast<std::uint16_t>(v5 + 4);
    }
    rt.set_dword(0xCC820, static_cast<std::uint32_t>(v5) & 0x1FFCu);
    rt.set_qword(0xCC788, cc788);
}

// ---------------------------------------------------------------------------
// sub_2B824
// ---------------------------------------------------------------------------

void render_mode2_chorus_2b824(std::int16_t* slices, int frames, void* ctx) {
    auto* chain = static_cast<Mode2ChainState*>(ctx);
    const Mode2Coefficients& c = chain->coeff;
    Mode2RuntimeState& rt = chain->runtime;
    std::uint8_t* ring = rt.chorus_ring.data();
    std::uint8_t* v4 = mode2_slice_bytes(slices, 2);

    const M64 cc530 = c.qword(0xCC530);
    const M64 cc540 = c.qword(0xCC540);
    const M64 cc548 = c.qword(0xCC548);
    const M64 cc550 = c.qword(0xCC550);
    const M64 cc558 = c.qword(0xCC558);
    const M64 cc568 = c.qword(0xCC568);
    const M64 cc570 = c.qword(0xCC570);
    const M64 cc578 = c.qword(0xCC578);
    const M64 cc580 = c.qword(0xCC580);
    const std::uint32_t d588 = c.word(0xCC588);
    const std::uint32_t d58c = c.word(0xCC58C);

    M64 cc788 = rt.qword(0xCC788);
    std::uint16_t v5 = static_cast<std::uint16_t>(rt.dword(0xCC824));

    int a2 = frames;
    while (a2 > 0) {
        M64 v39, v40, v47, v48;
        chorus_front(c, rt, v4, v39, v40, v47, v48);

        const M64 v50 = mm_punpcklwd(v47, v47);
        const M64 v51 = mm_punpckldq(v50, v50);
        const std::uint32_t v49 =
            (static_cast<std::uint32_t>(v5) + mm_word(v48, 0)) & 0x1FFFu;
        const M64 v52 = chorus_ring_pair(ring, v49, v51);
        const M64 v53 =
            mm_paddsw(mm_psllwi(mm_pmulhw(v52, cc530), 1), v40);
        const M64 v54 = mm_paddsw(v53, mm_psllwi(mm_psrlwi(v53, 15), 1));
        const std::uint32_t v55 =
            (static_cast<std::uint32_t>(v5) + d588) & 0x1FFCu;
        chorus_store_ring(ring, v55, v54);

        const std::uint32_t v56 =
            (static_cast<std::uint32_t>(v5) + mm_word(v48, 2)) & 0x1FFFu;
        const M64 v57 = mm_punpckhdq(v47, v47);
        const M64 v58 = mm_paddsw(
            mm_psllwi(mm_pmulhw(v52, cc540), 1),
            mm_psllwi(mm_pmulhw(chorus_ring_pair(ring, v56, v57), cc548), 1));

        const std::uint32_t v59 =
            (static_cast<std::uint32_t>(v5) + mm_word(v48, 1)) & 0x1FFFu;
        const M64 v60 = mm_punpcklwd(v47, v47);
        const M64 v61 = mm_punpckhdq(v60, v60);
        const M64 v62 = chorus_ring_pair(ring, v59, v61);
        const M64 v63 = mm_paddsw(
            mm_paddsw(mm_psllwi(mm_pmulhw(v62, cc550), 1), v39),
            mm_psllwi(mm_pmulhw(v40, cc558), 1));
        const M64 v64 = mm_paddsw(v63, mm_psllwi(mm_psrlwi(v63, 15), 1));
        const std::uint32_t v65 =
            (static_cast<std::uint32_t>(v5) + d58c) & 0x1FFCu;
        chorus_store_ring(ring, v65, v64);

        const std::uint32_t v66 =
            (static_cast<std::uint32_t>(v5) + mm_word(v48, 3)) & 0x1FFFu;
        const M64 v67 = mm_punpckhdq(v47, v47);
        const M64 v68 = cc788;
        const M64 v69 = mm_psllwi(mm_pmulhw(v58, cc788), 1);
        const M64 v70 = mm_psllwi(
            mm_pmulhw(
                mm_paddsw(
                    mm_psllwi(mm_pmulhw(v62, cc568), 1),
                    mm_psllwi(
                        mm_pmulhw(chorus_ring_pair(ring, v66, v67), cc570),
                        1)),
                cc788),
            1);
        store_le64(v4, mm_punpcklwd(v70, v69));
        store_le64(v4 + 8, mm_punpckhwd(v70, v69));
        cc788 = chorus_update_cc788(v68, cc580, cc578);

        v4 += 16;
        a2 -= 4;
        v5 = static_cast<std::uint16_t>(v5 + 4);
    }
    rt.set_dword(0xCC824, static_cast<std::uint32_t>(v5) & 0x1FFCu);
    rt.set_qword(0xCC788, cc788);
}

}  // namespace mode2
}  // namespace sxg
