#include "sxg_effect_mode2_var123.hpp"

#include "sxg_effect_buffer.hpp"
#include "sxg_effect_mode2.hpp"

#include <cstdint>

namespace sxg {
namespace mode2 {
namespace {

inline std::uint32_t load_le32(const void* ptr) {
    const auto* b = static_cast<const std::uint8_t*>(ptr);
    return static_cast<std::uint32_t>(b[0]) |
           (static_cast<std::uint32_t>(b[1]) << 8) |
           (static_cast<std::uint32_t>(b[2]) << 16) |
           (static_cast<std::uint32_t>(b[3]) << 24);
}

inline void store_le32(void* ptr, std::uint32_t v) {
    auto* b = static_cast<std::uint8_t*>(ptr);
    b[0] = static_cast<std::uint8_t>(v);
    b[1] = static_cast<std::uint8_t>(v >> 8);
    b[2] = static_cast<std::uint8_t>(v >> 16);
    b[3] = static_cast<std::uint8_t>(v >> 24);
}

}  // namespace

// sub_2E72C: variation family 2 indices 5..7.
void render_mode2_var_2e72c(std::int16_t* slices, int frames, void* ctx) {
    if (frames <= 0) return;
    Mode2ChainState& chain = *static_cast<Mode2ChainState*>(ctx);
    const Mode2Coefficients& c = chain.coeff;
    Mode2RuntimeState& rt = chain.runtime;
    std::uint8_t* p = mode2_slice_bytes(slices, 3);

    const M64 cc590 = c.qword(0xCC590);
    const M64 cc598 = c.qword(0xCC598);
    const M64 cc5a0 = c.qword(0xCC5A0);
    const M64 cc5a8 = c.qword(0xCC5A8);
    const M64 cc5b0 = c.qword(0xCC5B0);
    const M64 cc5b8 = c.qword(0xCC5B8);
    const M64 cc5c0 = c.qword(0xCC5C0);
    const M64 cc5c8 = c.qword(0xCC5C8);
    const M64 cc5d0 = c.qword(0xCC5D0);
    const M64 cc5d8 = c.qword(0xCC5D8);
    const M64 cc5e0 = c.qword(0xCC5E0);
    const M64 cc5e8 = c.qword(0xCC5E8);
    const M64 cc5f0 = c.qword(0xCC5F0);
    const M64 cc5f8 = c.qword(0xCC5F8);
    const M64 cc600 = c.qword(0xCC600);
    const M64 cc608 = c.qword(0xCC608);
    const M64 cc610 = c.qword(0xCC610);
    const M64 cc618 = c.qword(0xCC618);
    const M64 cc620 = c.qword(0xCC620);
    const M64 cc628 = c.qword(0xCC628);
    const M64 cc630 = c.qword(0xCC630);
    const M64 cc638 = c.qword(0xCC638);
    const M64 cc640 = c.qword(0xCC640);
    const M64 cc648 = c.qword(0xCC648);
    const M64 cc650 = c.qword(0xCC650);
    const M64 cc658 = c.qword(0xCC658);
    const M64 cc660 = c.qword(0xCC660);
    const M64 cc668 = c.qword(0xCC668);
    const M64 cc670 = c.qword(0xCC670);
    const M64 cc678 = c.qword(0xCC678);
    const M64 cc680 = c.qword(0xCC680);

    M64 a8 = mm_cvtsi32_si64(mm_dword(rt.qword(0xCC7A8), 0));
    int remaining = frames;
    while (remaining != 0) {
        const M64 b0 = rt.qword(0xCC7B0);
        const M64 b8 = rt.qword(0xCC7B8);
        const M64 c0 = rt.qword(0xCC7C0);
        const M64 c8 = rt.qword(0xCC7C8);
        const M64 d0 = rt.qword(0xCC7D0);
        const M64 a0 = rt.qword(0xCC7A0);

        const M64 v5 = mm_cvtsi32_si64(load_le32(p));
        store_le32(p, mm_cvtsi64_si32(a8));
        const M64 v6 = v5;

        const M64 v7 = mm_psradi(mm_pmaddwd(v5, cc590), 10);
        const M64 v8 = mm_packssdw(v7, v7);
        const M64 v9 = mm_psradi(
            mm_paddd(
                mm_pmaddwd(v8, cc598),
                mm_pmaddwd(
                    mm_punpcklwd(mm_cvtsi32_si64(mm_dword(b0, 0)),
                                 mm_cvtsi32_si64(mm_dword(b0, 1))),
                    cc5a0)),
            9);
        const M64 v10 = mm_packssdw(v9, v9);
        const M64 v11 = mm_psradi(
            mm_paddd(
                mm_pmaddwd(v10, cc5a8),
                mm_pmaddwd(
                    mm_punpcklwd(mm_cvtsi32_si64(mm_dword(b0, 1)),
                                 mm_cvtsi32_si64(mm_dword(b8, 0))),
                    cc5b0)),
            9);
        const M64 v12 = mm_packssdw(v11, v11);
        const M64 v13 = mm_paddsw(v12, mm_psrlwi(v12, 15));

        const M64 v14 = mm_psradi(mm_pmaddwd(v13, cc5b8), 6);
        const M64 v15 =
            mm_psradi(mm_pmaddwd(mm_packssdw(v14, v14), cc5c0), 7);
        const M64 v16 =
            mm_psradi(mm_pmaddwd(mm_packssdw(v15, v15), cc5c8), 7);
        const M64 v17 =
            mm_psradi(mm_pmaddwd(mm_packssdw(v16, v16), cc5d0), 7);
        const M64 v18 = mm_packssdw(v17, v17);
        const M64 v19 = mm_psradi(mm_pmaddwd(v18, cc600), 9);
        const M64 v20 = mm_psradi(mm_pmaddwd(v18, cc5d8), 7);
        const M64 v21 = mm_packssdw(v20, v20);
        const M64 v22 =
            mm_paddd(v19, mm_psradi(mm_pmaddwd(v21, cc608), 9));
        const M64 v23 = mm_psradi(mm_pmaddwd(v21, cc5e0), 7);
        const M64 v24 = mm_packssdw(v23, v23);
        const M64 v25 =
            mm_paddd(v22, mm_psradi(mm_pmaddwd(v24, cc610), 9));
        const M64 v26 = mm_psradi(mm_pmaddwd(v24, cc5e8), 7);
        const M64 v27 = mm_packssdw(v26, v26);
        const M64 v28 =
            mm_paddd(v25, mm_psradi(mm_pmaddwd(v27, cc618), 9));
        const M64 v29 = mm_psradi(mm_pmaddwd(v27, cc5f0), 7);
        const M64 v30 = mm_packssdw(v29, v29);
        const M64 v31 =
            mm_paddd(v28, mm_psradi(mm_pmaddwd(v30, cc620), 9));
        const M64 v32 = mm_psradi(mm_pmaddwd(v30, cc5f8), 7);
        const M64 v33 = mm_paddd(
            v31, mm_psradi(mm_pmaddwd(mm_packssdw(v32, v32), cc628), 9));
        const M64 v34 = mm_psradi(
            mm_pmaddwd(mm_packssdw(v33, v33), cc630), 9);
        const M64 v35 = mm_packssdw(v34, v34);
        const M64 v36 = mm_psradi(
            mm_paddd(
                mm_pmaddwd(v35, cc638),
                mm_pmaddwd(
                    mm_punpcklwd(mm_cvtsi32_si64(mm_dword(b8, 1)),
                                 mm_cvtsi32_si64(mm_dword(c0, 0))),
                    cc640)),
            9);
        const M64 v37 = mm_packssdw(v36, v36);
        const M64 v38 = mm_cvtsi32_si64(mm_dword(c0, 0));
        const M64 v39 = mm_psradi(
            mm_paddd(
                mm_paddd(
                    mm_pmaddwd(v37, cc648),
                    mm_pmaddwd(
                        mm_punpcklwd(v38,
                                     mm_cvtsi32_si64(mm_dword(c0, 1))),
                        cc650)),
                mm_pmaddwd(
                    mm_punpcklwd(mm_cvtsi32_si64(mm_dword(c8, 0)),
                                 mm_cvtsi32_si64(mm_dword(c8, 1))),
                    cc658)),
            9);
        const M64 v40 = mm_packssdw(v39, v39);
        const M64 v41 = mm_cvtsi32_si64(mm_dword(c8, 0));
        const M64 v42 = mm_psradi(
            mm_paddd(
                mm_pmaddwd(v40, cc660),
                mm_pmaddwd(
                    mm_punpcklwd(v41, mm_cvtsi32_si64(mm_dword(d0, 0))),
                    cc668)),
            9);
        const M64 v43 = mm_packssdw(v42, v42);
        const M64 v44 = mm_paddsw(v43, mm_psrlwi(v43, 15));

        const M64 v45 = mm_psradi(
            mm_pmaddwd(mm_punpcklwd(v6, mm_punpcklwd(v44, v44)), cc670),
            9);
        const M64 new_a8 =
            mm_psllwi(mm_pmulhw(mm_packssdw(v45, v45), a0), 1);

        rt.set_qword(
            0xCC7B0,
            static_cast<std::uint64_t>(mm_cvtsi64_si32(v8)) |
                (static_cast<std::uint64_t>(
                     mm_cvtsi64_si32(mm_paddsw(v10, mm_psrlwi(v10, 15))))
                 << 32));
        rt.set_qword(
            0xCC7B8,
            static_cast<std::uint64_t>(mm_cvtsi64_si32(v13)) |
                (static_cast<std::uint64_t>(mm_cvtsi64_si32(v35)) << 32));
        rt.set_qword(
            0xCC7C0,
            static_cast<std::uint64_t>(
                mm_cvtsi64_si32(mm_paddsw(v37, mm_psrlwi(v37, 15)))) |
                (static_cast<std::uint64_t>(mm_cvtsi64_si32(v38)) << 32));
        rt.set_qword(
            0xCC7C8,
            static_cast<std::uint64_t>(
                mm_cvtsi64_si32(mm_paddsw(v40, mm_psrlwi(v40, 15)))) |
                (static_cast<std::uint64_t>(mm_cvtsi64_si32(v41)) << 32));
        rt.set_dword(0xCC7D0, mm_cvtsi64_si32(v44));
        rt.set_qword(0xCC7A0,
                     mm_paddsw(mm_psllwi(mm_pmulhw(a0, cc680), 1), cc678));
        a8 = new_a8;

        p += 4;
        --remaining;
    }
    rt.set_dword(0xCC7A8, mm_cvtsi64_si32(a8));
}

// sub_2EA1C: variation family 2 index 8.
void render_mode2_var_2ea1c(std::int16_t* slices, int frames, void* ctx) {
    if (frames <= 0) return;
    Mode2ChainState& chain = *static_cast<Mode2ChainState*>(ctx);
    const Mode2Coefficients& c = chain.coeff;
    Mode2RuntimeState& rt = chain.runtime;
    std::uint8_t* p = mode2_slice_bytes(slices, 3);

    const M64 cc590 = c.qword(0xCC590);
    const M64 cc598 = c.qword(0xCC598);
    const M64 cc5a0 = c.qword(0xCC5A0);
    const M64 cc5a8 = c.qword(0xCC5A8);
    const M64 cc5b0 = c.qword(0xCC5B0);
    const M64 cc638 = c.qword(0xCC638);
    const M64 cc640 = c.qword(0xCC640);
    const M64 cc648 = c.qword(0xCC648);
    const M64 cc650 = c.qword(0xCC650);
    const M64 cc658 = c.qword(0xCC658);
    const M64 cc660 = c.qword(0xCC660);
    const M64 cc668 = c.qword(0xCC668);
    const M64 cc670 = c.qword(0xCC670);
    const M64 cc678 = c.qword(0xCC678);
    const M64 cc680 = c.qword(0xCC680);

    M64 a8 = mm_cvtsi32_si64(mm_dword(rt.qword(0xCC7A8), 0));
    int remaining = frames;
    while (remaining != 0) {
        const M64 b0 = rt.qword(0xCC7B0);
        const M64 b8 = rt.qword(0xCC7B8);
        const M64 c0 = rt.qword(0xCC7C0);
        const M64 c8 = rt.qword(0xCC7C8);
        const M64 d0 = rt.qword(0xCC7D0);
        const M64 a0 = rt.qword(0xCC7A0);

        const M64 v5 = mm_cvtsi32_si64(load_le32(p));
        store_le32(p, mm_cvtsi64_si32(a8));
        const M64 v6 = v5;

        const M64 v7 = mm_psradi(mm_pmaddwd(v5, cc590), 10);
        const M64 v8 = mm_packssdw(v7, v7);
        const M64 v9 = mm_psradi(
            mm_paddd(
                mm_pmaddwd(v8, cc598),
                mm_pmaddwd(
                    mm_punpcklwd(mm_cvtsi32_si64(mm_dword(b0, 0)),
                                 mm_cvtsi32_si64(mm_dword(b0, 1))),
                    cc5a0)),
            9);
        const M64 v10 = mm_packssdw(v9, v9);
        const M64 v11 = mm_psradi(
            mm_paddd(
                mm_pmaddwd(v10, cc5a8),
                mm_pmaddwd(
                    mm_punpcklwd(mm_cvtsi32_si64(mm_dword(b0, 1)),
                                 mm_cvtsi32_si64(mm_dword(b8, 0))),
                    cc5b0)),
            9);
        const M64 v12 = mm_packssdw(v11, v11);
        const M64 v13 = mm_paddsw(v12, mm_psrlwi(v12, 15));

        const M64 v14 = mm_pslldi(v13, 1);
        const M64 v15 = mm_psradi(
            mm_paddd(
                mm_pmaddwd(v14, cc638),
                mm_pmaddwd(
                    mm_punpcklwd(mm_cvtsi32_si64(mm_dword(b8, 1)),
                                 mm_cvtsi32_si64(mm_dword(c0, 0))),
                    cc640)),
            9);
        const M64 v16 = mm_packssdw(v15, v15);
        const M64 v17 = mm_cvtsi32_si64(mm_dword(c0, 0));
        const M64 v18 = mm_psradi(
            mm_paddd(
                mm_paddd(
                    mm_pmaddwd(v16, cc648),
                    mm_pmaddwd(
                        mm_punpcklwd(v17,
                                     mm_cvtsi32_si64(mm_dword(c0, 1))),
                        cc650)),
                mm_pmaddwd(
                    mm_punpcklwd(mm_cvtsi32_si64(mm_dword(c8, 0)),
                                 mm_cvtsi32_si64(mm_dword(c8, 1))),
                    cc658)),
            9);
        const M64 v19 = mm_packssdw(v18, v18);
        const M64 v20 = mm_cvtsi32_si64(mm_dword(c8, 0));
        const M64 v21 = mm_psradi(
            mm_paddd(
                mm_pmaddwd(v19, cc660),
                mm_pmaddwd(
                    mm_punpcklwd(v20, mm_cvtsi32_si64(mm_dword(d0, 0))),
                    cc668)),
            9);
        const M64 v22 = mm_packssdw(v21, v21);
        const M64 v23 = mm_paddsw(v22, mm_psrlwi(v22, 15));

        const M64 v24 = mm_psradi(
            mm_pmaddwd(mm_punpcklwd(v6, mm_punpcklwd(v23, v23)), cc670),
            9);
        const M64 new_a8 =
            mm_psllwi(mm_pmulhw(mm_packssdw(v24, v24), a0), 1);

        rt.set_qword(
            0xCC7B0,
            static_cast<std::uint64_t>(mm_cvtsi64_si32(v8)) |
                (static_cast<std::uint64_t>(
                     mm_cvtsi64_si32(mm_paddsw(v10, mm_psrlwi(v10, 15))))
                 << 32));
        rt.set_qword(
            0xCC7B8,
            static_cast<std::uint64_t>(mm_cvtsi64_si32(v13)) |
                (static_cast<std::uint64_t>(mm_cvtsi64_si32(v14)) << 32));
        rt.set_qword(
            0xCC7C0,
            static_cast<std::uint64_t>(
                mm_cvtsi64_si32(mm_paddsw(v16, mm_psrlwi(v16, 15)))) |
                (static_cast<std::uint64_t>(mm_cvtsi64_si32(v17)) << 32));
        rt.set_qword(
            0xCC7C8,
            static_cast<std::uint64_t>(
                mm_cvtsi64_si32(mm_paddsw(v19, mm_psrlwi(v19, 15)))) |
                (static_cast<std::uint64_t>(mm_cvtsi64_si32(v20)) << 32));
        rt.set_dword(0xCC7D0, mm_cvtsi64_si32(v23));
        rt.set_qword(0xCC7A0,
                     mm_paddsw(mm_psllwi(mm_pmulhw(a0, cc680), 1), cc678));
        a8 = new_a8;

        p += 4;
        --remaining;
    }
    rt.set_dword(0xCC7A8, mm_cvtsi64_si32(a8));
}

// sub_2EC20: variation family 3 indices 1..8, 10..12.
void render_mode2_var_2ec20(std::int16_t* slices, int frames, void* ctx) {
    if (frames <= 0) return;
    Mode2ChainState& chain = *static_cast<Mode2ChainState*>(ctx);
    const Mode2Coefficients& c = chain.coeff;
    Mode2RuntimeState& rt = chain.runtime;
    std::uint8_t* p = mode2_slice_bytes(slices, 3);
    std::uint8_t* ring = rt.variation_ring.data();

    const M64 cc590 = c.qword(0xCC590);
    const M64 cc598 = c.qword(0xCC598);
    const M64 cc5a0 = c.qword(0xCC5A0);
    const M64 cc5a8 = c.qword(0xCC5A8);
    const M64 cc5b0 = c.qword(0xCC5B0);
    const M64 cc5b8 = c.qword(0xCC5B8);
    const M64 cc5c0 = c.qword(0xCC5C0);
    const M64 cc5c8 = c.qword(0xCC5C8);
    const M64 cc5d0 = c.qword(0xCC5D0);
    const M64 cc5d8 = c.qword(0xCC5D8);
    const M64 cc5e0 = c.qword(0xCC5E0);
    const M64 cc5e8 = c.qword(0xCC5E8);
    const M64 cc5f0 = c.qword(0xCC5F0);
    const M64 cc5f8 = c.qword(0xCC5F8);
    const M64 cc600 = c.qword(0xCC600);
    const M64 cc608 = c.qword(0xCC608);
    const M64 cc610 = c.qword(0xCC610);
    const M64 cc618 = c.qword(0xCC618);
    const M64 cc620 = c.qword(0xCC620);
    const M64 cc628 = c.qword(0xCC628);
    const M64 cc630 = c.qword(0xCC630);
    const M64 cc638 = c.qword(0xCC638);
    const M64 cc640 = c.qword(0xCC640);
    const M64 cc648 = c.qword(0xCC648);
    const M64 cc650 = c.qword(0xCC650);
    const M64 cc658 = c.qword(0xCC658);
    const M64 cc660 = c.qword(0xCC660);
    const M64 cc668 = c.qword(0xCC668);
    const M64 cc670 = c.qword(0xCC670);
    const M64 cc678 = c.qword(0xCC678);
    const M64 cc680 = c.qword(0xCC680);
    const M64 cc688 = c.qword(0xCC688);
    const M64 cc690 = c.qword(0xCC690);
    const M64 cc698 = c.qword(0xCC698);
    const M64 cc6a0 = c.qword(0xCC6A0);
    const M64 cc6a8 = c.qword(0xCC6A8);

    auto tap_word = [&](int id) -> std::uint32_t {
        return static_cast<std::uint16_t>(
            c.tap[static_cast<std::size_t>(id)]);
    };

    std::uint32_t v5 = rt.word(0xCC81C);
    auto ring_offset = [&](int tap_id) -> std::uint32_t {
        return 2u * ((v5 + tap_word(tap_id)) & 0x7FFCu);
    };
    auto load_ring = [&](int tap_id) -> M64 {
        return load_le64(ring + ring_offset(tap_id));
    };
    auto store_ring = [&](int tap_id, M64 value) {
        store_le64(ring + ring_offset(tap_id), value);
    };

    int remaining = frames;
    while (remaining > 0) {
        const M64 in0 = load_le64(p);
        const M64 in1 = load_le64(p + 8);

        const M64 b0 = rt.qword(0xCC7B0);
        const M64 b8 = rt.qword(0xCC7B8);
        const M64 c0 = rt.qword(0xCC7C0);
        const M64 c8 = rt.qword(0xCC7C8);
        const M64 d0 = rt.qword(0xCC7D0);
        const M64 a0 = rt.qword(0xCC7A0);
        const M64 a8 = rt.qword(0xCC7A8);

        const M64 v6 = mm_psradi(mm_pmaddwd(in0, cc590), 9);
        const M64 v7 = mm_psradi(mm_pmaddwd(in1, cc590), 9);
        const M64 v8 = mm_packssdw(v7, v7);
        const M64 v9 = mm_punpckldq(mm_packssdw(v6, v6), v8);
        const M64 v10 =
            mm_por(mm_cvtsi32_si64(mm_dword(c8, 0)), mm_psllqi(v9, 16));
        const M64 dword_7c8 =
            mm_psrlqi(v8, 48);
        const M64 v11 = mm_pmaddwd(v10, cc598);
        const M64 v12 = mm_pmaddwd(v9, cc598);
        const M64 v13 = mm_cvtsi32_si64(mm_dword(c8, 1));
        const M64 v14 =
            mm_psradi(mm_paddd(mm_pmaddwd(v13, cc5a0), v11), 9);
        const M64 v15 = mm_packssdw(v14, v14);
        const M64 v16 =
            mm_psradi(mm_paddd(mm_pmaddwd(v15, cc5a0), v12), 9);
        const M64 v17 = mm_packssdw(v16, v16);
        const M64 v18 = mm_punpcklwd(v15, v17);
        const M64 v19 = mm_psrlqi(
            mm_psradi(mm_paddd(mm_pmaddwd(v17, cc5a0), v11), 9), 32);
        const M64 v20 = mm_packssdw(v19, v19);
        const M64 v21 = mm_psrlqi(
            mm_psradi(mm_paddd(mm_pmaddwd(v20, cc5a0), v12), 9), 32);
        const M64 v22 = mm_packssdw(v21, v21);
        const M64 v23 = mm_punpckldq(v18, mm_punpcklwd(v20, v22));
        const M64 dword_7cc = mm_pand(
            mm_paddsw(v22, mm_psrlwi(v22, 15)), 0xFFFF0000FFFFULL);
        const M64 v24 = mm_pmaddwd(
            mm_por(v13, mm_psllqi(v23, 16)), cc5a8);
        const M64 v25 = mm_pmaddwd(v23, cc5a8);
        const M64 v26 = mm_psradi(
            mm_paddd(mm_pmaddwd(mm_cvtsi32_si64(mm_dword(d0, 0)), cc5b0),
                     v24),
            9);
        const M64 v27 = mm_packssdw(v26, v26);
        const M64 v28 =
            mm_psradi(mm_paddd(mm_pmaddwd(v27, cc5b0), v25), 9);
        const M64 v29 = mm_packssdw(v28, v28);
        const M64 v30 = mm_punpcklwd(v27, v29);
        const M64 v31 = mm_psrlqi(
            mm_psradi(mm_paddd(mm_pmaddwd(v29, cc5b0), v24), 9), 32);
        const M64 v32 = mm_packssdw(v31, v31);
        const M64 v33 = mm_psrlqi(
            mm_psradi(mm_paddd(mm_pmaddwd(v32, cc5b0), v25), 9), 32);
        const M64 v34 = mm_packssdw(v33, v33);
        const M64 v35 = mm_punpckldq(v30, mm_punpcklwd(v32, v34));
        const M64 dword_7d0 = mm_pand(
            mm_paddsw(v34, mm_psrlwi(v34, 15)), 0xFFFF0000FFFFULL);

        const M64 v36 = load_ring(36);
        const M64 v37 = mm_paddsw(
            mm_packssdw(
                mm_psradi(mm_pmaddwd(mm_punpcklwd(v36, v36), cc5b8), 9),
                mm_psradi(mm_pmaddwd(mm_punpckhwd(v36, v36), cc5b8), 9)),
            v35);
        store_ring(39, mm_paddsw(v37, mm_psrlwi(v37, 15)));

        const M64 v38 = load_ring(37);
        const M64 v39 = v36;
        const M64 v40 = mm_punpcklwd(v36, v38);
        const M64 v41 = mm_punpckhwd(v39, v38);
        const M64 v42 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v40, cc5c0), 9),
            mm_psradi(mm_pmaddwd(v41, cc5c0), 9));
        const M64 v43 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v40, cc5c8), 9),
            mm_psradi(mm_pmaddwd(v41, cc5c8), 9));
        store_ring(40, mm_paddsw(v42, mm_psrlwi(v42, 15)));

        const M64 v44 = load_ring(38);
        const M64 v45 = v43;
        const M64 v46 = mm_punpcklwd(v43, v44);
        const M64 v47 = mm_punpckhwd(v45, v44);
        const M64 v48 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v46, cc5d0), 9),
            mm_psradi(mm_pmaddwd(v47, cc5d0), 9));
        const M64 v49 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v46, cc5d8), 9),
            mm_psradi(mm_pmaddwd(v47, cc5d8), 9));
        store_ring(41, mm_paddsw(v48, mm_psrlwi(v48, 15)));

        const M64 v50 = mm_psrlqi(v49, 16);
        const M64 v51 = load_ring(52);
        const M64 v52 = mm_psradi(
            mm_paddd(
                mm_pmaddwd(v49, cc5e8),
                mm_pmaddwd(mm_por(mm_psllqi(v51, 16), a8), cc5e0)),
            9);
        const M64 v53 = mm_psradi(
            mm_paddd(mm_pmaddwd(v50, cc5e8), mm_pmaddwd(v51, cc5e0)), 9);
        const M64 v54 =
            mm_punpcklwd(mm_packssdw(v52, v52), mm_packssdw(v53, v53));
        store_ring(56, mm_paddsw(v54, mm_psrlwi(v54, 15)));
        const M64 new_a8 = mm_psrlqi(v51, 48);

        const M64 v55 = load_ring(53);
        const M64 v56 = mm_psradi(
            mm_paddd(
                mm_pmaddwd(v49, cc5f8),
                mm_pmaddwd(mm_por(mm_psllqi(v55, 16), b0), cc5f0)),
            9);
        const M64 v57 = mm_psradi(
            mm_paddd(mm_pmaddwd(v50, cc5f8), mm_pmaddwd(v55, cc5f0)), 9);
        const M64 v58 =
            mm_punpcklwd(mm_packssdw(v56, v56), mm_packssdw(v57, v57));
        store_ring(58, mm_paddsw(v58, mm_psrlwi(v58, 15)));
        const M64 new_b0 = mm_psrlqi(v55, 48);

        const M64 v59 = load_ring(57);
        const M64 v60 = mm_psradi(
            mm_paddd(
                mm_pmaddwd(v49, cc608),
                mm_pmaddwd(mm_por(mm_psllqi(v59, 16), b8), cc600)),
            9);
        const M64 v61 = mm_psradi(
            mm_paddd(mm_pmaddwd(v50, cc608), mm_pmaddwd(v59, cc600)), 9);
        const M64 v62 =
            mm_punpcklwd(mm_packssdw(v60, v60), mm_packssdw(v61, v61));
        store_ring(61, mm_paddsw(v62, mm_psrlwi(v62, 15)));
        const M64 new_b8 = mm_psrlqi(v59, 48);

        const M64 v63 = load_ring(59);
        const M64 v64 = mm_psradi(
            mm_paddd(
                mm_pmaddwd(v49, cc618),
                mm_pmaddwd(mm_por(mm_psllqi(v63, 16), c0), cc610)),
            9);
        const M64 v65 = mm_psradi(
            mm_paddd(mm_pmaddwd(v50, cc618), mm_pmaddwd(v63, cc610)), 9);
        const M64 v66 =
            mm_punpcklwd(mm_packssdw(v64, v64), mm_packssdw(v65, v65));
        store_ring(62, mm_paddsw(v66, mm_psrlwi(v66, 15)));
        const M64 new_c0 = mm_psrlqi(v63, 48);

        const M64 v67 = load_ring(42);
        const M64 v68 = mm_pmulhw(v67, cc620);
        const M64 v69 = mm_paddsw(
            mm_paddsw(
                mm_paddsw(
                    mm_paddsw(mm_pmulhw(v67, cc628),
                              mm_pmulhw(load_ring(47), cc638)),
                    mm_pmulhw(load_ring(48), cc648)),
                mm_pmulhw(load_ring(49), cc658)),
            mm_pmulhw(load_ring(50), cc668));
        const M64 v70 = load_ring(55);
        const M64 v71 = mm_paddsw(
            mm_paddsw(
                mm_paddsw(
                    mm_paddsw(v68, mm_pmulhw(load_ring(43), cc630)),
                    mm_pmulhw(load_ring(44), cc640)),
                mm_pmulhw(load_ring(45), cc650)),
            mm_pmulhw(load_ring(46), cc660));
        const M64 v72 = mm_punpcklwd(v71, v70);
        const M64 v73 = mm_punpckhwd(v71, v70);
        const M64 v74 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v72, cc670), 9),
            mm_psradi(mm_pmaddwd(v73, cc670), 9));
        const M64 v75 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v72, cc678), 9),
            mm_psradi(mm_pmaddwd(v73, cc678), 9));
        store_ring(60, mm_paddsw(v74, mm_psrlwi(v74, 15)));
        const M64 v76 = v75;
        const M64 v77 = load_ring(51);
        const M64 v78 = mm_punpcklwd(v69, v77);
        const M64 v79 = mm_punpckhwd(v69, v77);
        const M64 v80 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v78, cc680), 9),
            mm_psradi(mm_pmaddwd(v79, cc680), 9));
        const M64 v81 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v78, cc688), 9),
            mm_psradi(mm_pmaddwd(v79, cc688), 9));
        store_ring(54, mm_paddsw(v80, mm_psrlwi(v80, 15)));

        const M64 v82 = in1;
        const M64 v83 = mm_punpckhwd(in0, v82);
        const M64 v84 = mm_punpcklwd(in0, v82);
        const M64 v85 = mm_punpcklwd(v84, v83);
        const M64 v86 = mm_punpckhwd(v84, v83);
        const M64 v87 =
            mm_psradi(mm_pmaddwd(mm_punpckhwd(v76, v85), cc690), 9);
        const M64 v88 =
            mm_psradi(mm_pmaddwd(mm_punpcklwd(v76, v85), cc690), 9);
        const M64 v89 =
            mm_psradi(mm_pmaddwd(mm_punpckhwd(v81, v86), cc698), 9);
        const M64 v90 =
            mm_psradi(mm_pmaddwd(mm_punpcklwd(v81, v86), cc698), 9);
        const M64 v91 =
            mm_punpcklwd(mm_packssdw(v87, v87), mm_packssdw(v89, v89));
        const M64 v92 =
            mm_punpcklwd(mm_packssdw(v88, v88), mm_packssdw(v90, v90));
        const M64 v94 = mm_punpcklwd(a0, a0);
        const M64 v95 = mm_punpckhwd(a0, a0);
        store_le64(p, mm_psllwi(mm_pmulhw(v92, v94), 1));
        store_le64(p + 8, mm_psllwi(mm_pmulhw(v91, v95), 1));

        const M64 v96 = mm_paddsw(
            mm_psllwi(mm_pmulhw(v95, cc6a8), 1), cc6a0);
        const M64 v97 = mm_paddsw(
            mm_psllwi(mm_pmulhw(v96, cc6a8), 1), cc6a0);
        const M64 v98 = mm_por(mm_psrlqi(v96, 16), v97);
        const M64 v99 = mm_paddsw(
            mm_psllwi(mm_pmulhw(v97, cc6a8), 1), cc6a0);
        const M64 new_a0 = mm_por(
            mm_psrlqi(mm_por(mm_psrlqi(v98, 16), v99), 16),
            mm_paddsw(mm_psllwi(mm_pmulhw(v99, cc6a8), 1), cc6a0));

        rt.set_dword(0xCC7C8, mm_cvtsi64_si32(dword_7c8));
        rt.set_dword(0xCC7CC, mm_cvtsi64_si32(dword_7cc));
        rt.set_dword(0xCC7D0, mm_cvtsi64_si32(dword_7d0));
        rt.set_qword(0xCC7A8, new_a8);
        rt.set_qword(0xCC7B0, new_b0);
        rt.set_qword(0xCC7B8, new_b8);
        rt.set_qword(0xCC7C0, new_c0);
        rt.set_qword(0xCC7A0, new_a0);

        p += 16;
        v5 -= 4;
        remaining -= 4;
    }
    rt.set_dword(0xCC81C, v5 & 0x7FFCu);
}

namespace {

void render_var_bridge(std::int16_t* slices, int frames, void* ctx) {
    if (frames <= 0) return;
    Mode2ChainState& chain = *static_cast<Mode2ChainState*>(ctx);
    if (chain.float_variation_kernel == nullptr) return;
    std::int16_t* s3 = mode2_slice_i16(slices, 3);
    float* chunk = chain.runtime.convert.data();
    effect_i16_to_f32(s3, chunk, frames);
    chain.float_variation_kernel(s3, chunk, frames,
                                 chain.float_variation_context);
    effect_f32_to_i16(chunk, s3, frames);
}

}  // namespace

void render_mode2_var_23a94(std::int16_t* slices, int frames, void* ctx) {
    render_var_bridge(slices, frames, ctx);
}

void render_mode2_var_23ac8(std::int16_t* slices, int frames, void* ctx) {
    render_var_bridge(slices, frames, ctx);
}

void render_mode2_var_23afc(std::int16_t* slices, int frames, void* ctx) {
    render_var_bridge(slices, frames, ctx);
}

}  // namespace mode2
}  // namespace sxg
