// Portable C++17 port of the S-YXG50 driver's MMX (CPU mode 2) effect chain.
//
// The original driver selects mode 2 on MMX-capable CPUs (sub_1618F).  In that
// path the optional effect callback is sub_21153, which runs on an interleaved
// stereo S16 staging buffer with four 0x2000-byte slices:
//
//   slice 0: dry mix (scaled by sub_2F3B1)
//   slice 1: reverb send / reverb return (sub_2F40D, sub_2F521 + sub_2B104)
//   slice 2: chorus send (sub_2F469, sub_2F60A)
//   slice 3: variation send (sub_2F4C5, sub_2F78A)
//
// This module reproduces the MMX fixed-point arithmetic with scalar helpers,
// ports the reverb kernel (sub_2B104) and the chain scalars/mixing
// (sub_2F3B1/sub_2F40D/sub_2F469/sub_2F4C5/sub_2F521/sub_2F60A/sub_2F78A),
// and ports the reverb coefficient pipeline (sub_21655/sub_21221/sub_21279/
// sub_27A80/sub_25A0F/sub_25BCC/sub_26136).  Chorus and variation kernels are
// pluggable callbacks; their mode-2 fixed-point kernels are outside the scope
// of this file.
#pragma once

#include <array>
#include <cstdint>
#include <vector>

namespace sxg {

class EffectDriver;

namespace mode2 {

// ---------------------------------------------------------------------------
// Exact scalar emulation of the MMX instructions used by the kernels.
//
// M64 holds the raw 64 bits of an MMX register.  Values are stored in the same
// little-endian lane order as x86: word 0 is bits 0..15, dword 0 is bits
// 0..31.  All operations wrap/saturate exactly like the MMX instruction.
// ---------------------------------------------------------------------------
using M64 = std::uint64_t;

static_assert(sizeof(M64) == 8, "MMX register width");

inline constexpr std::uint16_t mm_word(M64 a, int index) {
    return static_cast<std::uint16_t>((a >> (16 * index)) & 0xFFFFu);
}
inline constexpr std::int16_t mm_sword(M64 a, int index) {
    return static_cast<std::int16_t>(mm_word(a, index));
}
inline constexpr M64 mm_make(std::uint16_t w0, std::uint16_t w1,
                             std::uint16_t w2, std::uint16_t w3) {
    return static_cast<M64>(w0) | (static_cast<M64>(w1) << 16) |
           (static_cast<M64>(w2) << 32) | (static_cast<M64>(w3) << 48);
}
inline constexpr M64 mm_cvtsi32_si64(std::uint32_t v) {
    return static_cast<M64>(v);
}
inline constexpr std::uint32_t mm_cvtsi64_si32(M64 v) {
    return static_cast<std::uint32_t>(v);
}

// Packed 32-bit lane helpers (the high 32 bits come from word 2/3).
inline constexpr std::uint32_t mm_dword(M64 a, int index) {
    return static_cast<std::uint32_t>((a >> (32 * index)) & 0xFFFFFFFFu);
}
inline constexpr std::int32_t mm_sdword(M64 a, int index) {
    return static_cast<std::int32_t>(mm_dword(a, index));
}

inline constexpr std::uint32_t mm_asr32(std::uint32_t v, int n) {
    if (n <= 0) return v;
    if (n >= 32) return (v >> 31) ? 0xFFFFFFFFu : 0u;
    const std::uint32_t sign = (v >> 31) ? (~0u << (32 - n)) : 0u;
    return (v >> n) | sign;
}

inline constexpr std::uint16_t mm_paddsw_word(std::uint16_t a,
                                              std::uint16_t b) {
    const int sum = static_cast<int>(static_cast<std::int16_t>(a)) +
                    static_cast<int>(static_cast<std::int16_t>(b));
    if (sum > 32767) return 32767u;
    if (sum < -32768) return static_cast<std::uint16_t>(-32768);
    return static_cast<std::uint16_t>(static_cast<std::int16_t>(sum));
}

inline M64 mm_paddsw(M64 a, M64 b) {
    return mm_make(mm_paddsw_word(mm_word(a, 0), mm_word(b, 0)),
                   mm_paddsw_word(mm_word(a, 1), mm_word(b, 1)),
                   mm_paddsw_word(mm_word(a, 2), mm_word(b, 2)),
                   mm_paddsw_word(mm_word(a, 3), mm_word(b, 3)));
}

inline M64 mm_paddd(M64 a, M64 b) {
    const std::uint32_t d0 = mm_dword(a, 0) + mm_dword(b, 0);
    const std::uint32_t d1 = mm_dword(a, 1) + mm_dword(b, 1);
    return static_cast<M64>(d0) | (static_cast<M64>(d1) << 32);
}

inline constexpr M64 mm_por(M64 a, M64 b) { return a | b; }
inline constexpr M64 mm_pand(M64 a, M64 b) { return a & b; }

inline M64 mm_pmullw(M64 a, M64 b) {
    M64 r = 0;
    for (int i = 0; i < 4; ++i) {
        const std::int32_t p = static_cast<std::int32_t>(mm_sword(a, i)) *
                               static_cast<std::int32_t>(mm_sword(b, i));
        r |= (static_cast<M64>(static_cast<std::uint16_t>(p)) << (16 * i));
    }
    return r;
}

inline M64 mm_pmulhw(M64 a, M64 b) {
    M64 r = 0;
    for (int i = 0; i < 4; ++i) {
        const std::int32_t p = static_cast<std::int32_t>(mm_sword(a, i)) *
                               static_cast<std::int32_t>(mm_sword(b, i));
        const std::uint16_t hi = static_cast<std::uint16_t>(
            mm_asr32(static_cast<std::uint32_t>(p), 16) & 0xFFFFu);
        r |= static_cast<M64>(hi) << (16 * i);
    }
    return r;
}

// PMADDWD: two pairs of signed 16x16 products summed into two signed dwords.
inline M64 mm_pmaddwd(M64 a, M64 b) {
    std::uint32_t d[2];
    for (int k = 0; k < 2; ++k) {
        const std::int64_t p0 =
            static_cast<std::int64_t>(mm_sword(a, 2 * k)) *
            static_cast<std::int64_t>(mm_sword(b, 2 * k));
        const std::int64_t p1 =
            static_cast<std::int64_t>(mm_sword(a, 2 * k + 1)) *
            static_cast<std::int64_t>(mm_sword(b, 2 * k + 1));
        d[k] = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p0 + p1));
    }
    return static_cast<M64>(d[0]) | (static_cast<M64>(d[1]) << 32);
}

// PSRADI: arithmetic shift right of each packed 32-bit lane.
inline constexpr M64 mm_psradi(M64 a, int n) {
    const std::uint32_t d0 = mm_asr32(mm_dword(a, 0), n);
    const std::uint32_t d1 = mm_asr32(mm_dword(a, 1), n);
    return static_cast<M64>(d0) | (static_cast<M64>(d1) << 32);
}

// PSRADI on a sign-extended 32-bit scalar (PSRAD mm, imm with upper lane 0).
inline constexpr M64 mm_psradi32(std::uint32_t v, int n) {
    return static_cast<M64>(mm_asr32(v, n));
}

// PACKSSDW: signed dword -> signed word saturation.
inline constexpr std::uint16_t mm_packssdw_word(std::uint32_t raw) {
    const std::int64_t v = static_cast<std::int32_t>(raw);
    if (v > 32767) return 32767u;
    if (v < -32768) return static_cast<std::uint16_t>(-32768);
    return static_cast<std::uint16_t>(static_cast<std::int16_t>(v));
}
inline M64 mm_packssdw(M64 a, M64 b) {
    return mm_make(mm_packssdw_word(mm_dword(a, 0)),
                   mm_packssdw_word(mm_dword(a, 1)),
                   mm_packssdw_word(mm_dword(b, 0)),
                   mm_packssdw_word(mm_dword(b, 1)));
}

inline constexpr M64 mm_punpcklwd(M64 a, M64 b) {
    return mm_make(mm_word(a, 0), mm_word(b, 0), mm_word(a, 1), mm_word(b, 1));
}
inline constexpr M64 mm_punpckhwd(M64 a, M64 b) {
    return mm_make(mm_word(a, 2), mm_word(b, 2), mm_word(a, 3), mm_word(b, 3));
}
inline constexpr M64 mm_punpckldq(M64 a, M64 b) {
    return static_cast<M64>(mm_dword(a, 0)) |
           (static_cast<M64>(mm_dword(b, 0)) << 32);
}
inline constexpr M64 mm_psllqi(M64 a, int n) {
    return n >= 64 ? 0 : (a << n);
}
inline constexpr M64 mm_psrlqi(M64 a, int n) {
    return n >= 64 ? 0 : (a >> n);
}
inline M64 mm_psllwi(M64 a, int n) {
    M64 r = 0;
    for (int i = 0; i < 4; ++i) {
        const std::uint16_t v = static_cast<std::uint16_t>(
            static_cast<std::uint32_t>(mm_word(a, i)) << n);
        r |= static_cast<M64>(v) << (16 * i);
    }
    return r;
}
inline M64 mm_psrlwi(M64 a, int n) {
    M64 r = 0;
    for (int i = 0; i < 4; ++i) {
        const std::uint16_t v = static_cast<std::uint16_t>(mm_word(a, i) >> n);
        r |= static_cast<M64>(v) << (16 * i);
    }
    return r;
}
// PSRLD/PSLLD: 32-bit packed logical shifts.
inline constexpr M64 mm_psrldi(M64 a, int n) {
    const std::uint32_t d0 = n >= 32 ? 0 : (mm_dword(a, 0) >> n);
    const std::uint32_t d1 = n >= 32 ? 0 : (mm_dword(a, 1) >> n);
    return static_cast<M64>(d0) | (static_cast<M64>(d1) << 32);
}
inline constexpr M64 mm_pslldi(M64 a, int n) {
    const std::uint32_t d0 = n >= 32 ? 0 : (mm_dword(a, 0) << n);
    const std::uint32_t d1 = n >= 32 ? 0 : (mm_dword(a, 1) << n);
    return static_cast<M64>(d0) | (static_cast<M64>(d1) << 32);
}

// The driver's rounding idiom on a packed word vector:
//   paddsw(v, psrlwi(v, 15))
// (adds 1 to negative lanes; positive lanes are unchanged).
inline M64 mm_round_toward_zero(M64 v) {
    return mm_paddsw(v, mm_psrlwi(v, 15));
}

// Little-endian byte access for the driver's raw int16 ring/staging buffers.
inline std::uint64_t load_le64(const void* ptr) {
    const auto* b = static_cast<const std::uint8_t*>(ptr);
    std::uint64_t v = 0;
    for (int i = 0; i < 8; ++i) v |= static_cast<std::uint64_t>(b[i]) << (8 * i);
    return v;
}
inline void store_le64(void* ptr, std::uint64_t v) {
    auto* b = static_cast<std::uint8_t*>(ptr);
    for (int i = 0; i < 8; ++i) b[i] = static_cast<std::uint8_t>(v >> (8 * i));
}
inline std::int16_t load_le16(const void* ptr) {
    const auto* b = static_cast<const std::uint8_t*>(ptr);
    return static_cast<std::int16_t>(static_cast<std::uint16_t>(b[0]) |
                                     (static_cast<std::uint16_t>(b[1]) << 8));
}
inline void store_le16(void* ptr, std::int16_t v) {
    auto* b = static_cast<std::uint8_t*>(ptr);
    const std::uint16_t u = static_cast<std::uint16_t>(v);
    b[0] = static_cast<std::uint8_t>(u);
    b[1] = static_cast<std::uint8_t>(u >> 8);
}

inline std::uint8_t* mode2_slice_bytes(std::int16_t* slices, int index) {
    return reinterpret_cast<std::uint8_t*>(slices) +
           static_cast<std::size_t>(index) * 0x2000u;
}
inline std::int16_t* mode2_slice_i16(std::int16_t* slices, int index) {
    return slices + static_cast<std::size_t>(index) * 4096u;
}
inline bool mode2_slice_silent(const std::uint8_t* slice, int frames) {
    int remaining = frames;
    const std::uint8_t* p = slice;
    for (;;) {
        const M64 a = load_le64(p);
        const M64 b = load_le64(p + 8);
        const M64 v = mm_por(a, b);
        if (mm_cvtsi64_si32(mm_por(v, mm_psrlqi(v, 32))) != 0) {
            return false;
        }
        p += 16;
        const bool done = remaining <= 4;
        remaining -= 4;
        if (done) return true;
    }
}

inline M64 mode2_mul_qword_fixed(M64 x, M64 coeff) {
    const M64 lo = mm_pmullw(x, coeff);
    const M64 hi = mm_pmulhw(x, coeff);
    return mm_packssdw(mm_psradi(mm_punpcklwd(lo, hi), 9),
                       mm_psradi(mm_punpckhwd(lo, hi), 9));
}
inline M64 mode2_add_collapsed_scaled(M64 dst, M64 src, M64 coeff) {
    const M64 v = mode2_mul_qword_fixed(src, coeff);
    const M64 mask = mm_psrldi(~static_cast<M64>(0), 16);
    return mm_paddsw(mm_paddsw(mm_pand(v, mask), dst),
                     mm_psrldi(v, 16));
}

// ---------------------------------------------------------------------------
// Coefficient memory (driver globals CC370..CC600 and dword_CBEB8[]).
// ---------------------------------------------------------------------------
struct Mode2Coefficients {
    // Raw byte image of the driver's fixed-point coefficient globals starting
    // at CC370.  This covers CC378..CC4E4 (reverb), CC4E8..CC748 (chorus,
    // variation, and secondary delay/gate tables) used by sub_21153.
    static constexpr std::uint32_t kGlobalsBase = 0xCC370;
    static constexpr std::uint32_t kGlobalsSize = 0x3E0;
    std::array<std::uint8_t, kGlobalsSize> globals{};

    // dword_CBEB8[id] tap/offset table (32-bit entries at CBEB8 + 4*id).
    std::array<std::uint32_t, 256> tap{};

    // Secondary delay-window scratch (driver CE894..CE920); maintained by
    // sub_2578E/sub_25844/sub_258F8 as sub_28320 applies template tap words.
    std::array<std::int32_t, 6> tap_group_a{};
    std::array<std::int32_t, 6> tap_group_b{};
    std::array<std::int32_t, 6> tap_group_c{};

    // Driver configuration needed by the coefficient pipeline.
    std::uint8_t reverb_type = 1;       // byte_CB909
    std::uint8_t chorus_type = 1;       // byte_CB90A
    std::uint8_t variation_family = 0;  // byte_CB908
    std::uint8_t variation_index = 1;   // byte_CB90B
    std::uint8_t sample_rate_code = 3;  // byte_CBB90 (3 = 33.075 kHz)
    std::uint32_t disable_mask = 0x380; // dword_CBBA4 (default startup)

    std::uint16_t word(std::uint32_t addr) const;
    std::uint32_t dword(std::uint32_t addr) const;
    std::uint64_t qword(std::uint32_t addr) const;
    void set_word(std::uint32_t addr, std::uint16_t v);
    void set_dword(std::uint32_t addr, std::uint32_t v);
    void set_qword(std::uint32_t addr, std::uint64_t v);
};

// Runtime globals CC750..CC877 plus the driver's mode-2 delay rings and the
// CC878 float conversion scratch buffer.  These are not coefficients: they
// persist across coefficient rebuilds and are cleared only on effect reset.
struct Mode2RuntimeState {
    static constexpr std::uint32_t kStateBase = 0xCC750;
    static constexpr std::size_t kStateBytes = 0x128;  // CC750..CC877
    static constexpr std::size_t kChorusRingBytes = 0x8000;    // CBB9C
    static constexpr std::size_t kVariationRingBytes = 0x20000; // CBBA0
    static constexpr std::size_t kConvertFloats = 2048;

    std::array<std::uint8_t, kStateBytes> state{};
    // Rings live on the heap because Mode2ChainState is embedded in
    // NativeEngine, which frontends and tests often place on the stack.
    std::vector<std::uint8_t> chorus_ring =
        std::vector<std::uint8_t>(kChorusRingBytes, 0);
    std::vector<std::uint8_t> variation_ring =
        std::vector<std::uint8_t>(kVariationRingBytes, 0);
    std::array<float, kConvertFloats> convert{};

    std::uint16_t word(std::uint32_t addr) const;
    std::uint32_t dword(std::uint32_t addr) const;
    std::uint64_t qword(std::uint32_t addr) const;
    std::int32_t sword(std::uint32_t addr) const;
    float f32(std::uint32_t addr) const;
    void set_word(std::uint32_t addr, std::uint16_t v);
    void set_dword(std::uint32_t addr, std::uint32_t v);
    void set_qword(std::uint32_t addr, std::uint64_t v);
    void set_f32(std::uint32_t addr, float v);
    void reset();
};

// Driver words used to seed the fixed-point coefficient image.
struct Mode2SeedWords {
    std::array<std::uint16_t, 256> cb910{};  // word_CB910[] template words
    std::array<std::uint16_t, 256> cba90{};  // word_CBA90[] template words
    std::array<std::uint8_t, 256> applied_cb910{};  // 1 = run sub_21655
    // Variation family/index active when sub_282F6 last applied this id.
    // The original conversion runs at application time; template loads
    // before the default variation selection use index 0.
    std::array<std::uint8_t, 256> applied_family{};
    std::array<std::uint8_t, 256> applied_index{};
    std::uint8_t variation_family = 0;
    std::uint8_t variation_index = 1;
    std::uint8_t reverb_type = 1;
    std::uint8_t chorus_type = 1;
    std::uint8_t sample_rate_code = 3;
};

// Runs the original sub_21655 -> sub_21221/sub_21279 -> sub_27A80 ->
// sub_25A0F/sub_25BCC/sub_26136 pipeline for every id marked applied, and
// seeds dword_CBEB8[] from cba90 (sub_20CF3).  The coefficient image is
// cleared first.
void seed_coefficients(Mode2Coefficients& dst, const Mode2SeedWords& seed);

// Seeds from a populated native EffectDriver:
//   - applied words are read from word_CEB58 (the same value sub_282F6 feeds
//     to sub_21655, including the queued post-drain updates);
//   - dword_CBEB8[] is read directly (it already contains any builder/routing
//     updates made by EffectDriver::set_*);
//   - types/rate/disable mask come from the driver's public accessors and
//     CBBA4.
// Every id with a nonzero applied word is run through sub_21655.  Pass
// applied_override to supply an explicit applied mask if ids with zero words
// were applied too.
bool seed_from_driver(Mode2Coefficients& dst, const EffectDriver& driver,
                      const std::array<std::uint8_t, 256>* applied_override = nullptr);

// Builds the exact default Hall1 startup seed words captured from the original
// driver after the normal 44.1 kHz init + drain (including the 0x3FC applied
// words for ids 2, 4, 5, 7 and 17).
void default_hall1_seed_words(Mode2SeedWords& seed);

// Applies a single sub_282F6(id, word) event to an existing coefficient image
// (equivalent to the driver's 21106+21655 path for the fixed-point constants).
void apply_word(Mode2Coefficients& dst, std::uint16_t id, std::uint16_t word);

// ---------------------------------------------------------------------------
// Mode-2 reverb state and kernel (sub_2B104).
// ---------------------------------------------------------------------------
struct Mode2ReverbState {
    static constexpr std::size_t kRingBytes = 0x20000;  // dword_CBB98 pool

    Mode2Coefficients coeff;
    std::array<std::uint8_t, kRingBytes> ring{};

    std::int32_t cursor = 0;  // dword_CC818 (frame position, masked 0x7FFC)
    std::uint32_t cc778 = 0;  // dword_CC778
    std::uint32_t cc77c = 0;  // dword_CC77C
    std::uint32_t cc780 = 0;  // dword_CC780
    M64 cc750 = 0;            // qword_CC750
    M64 cc758 = 0;            // qword_CC758
    M64 cc760 = 0;            // qword_CC760
    M64 cc768 = 0;            // qword_CC768
    M64 cc770 = 0;            // qword_CC770
    bool active = false;      // dword_57330 != 0

    // Clears the delay ring, cursor and accumulators (sub_20394(0) +
    // sub_20975(0)), leaving coefficients intact.
    void reset_state();

    // sub_2B104: processes `frames` stereo frames in the staging buffer.
    // `slices` points to 4x4096 int16 slices (0x2000 bytes each); slice 1 is
    // read and overwritten with the reverb return.  frames must be a multiple
    // of 4 (the mode-2 render step).
    void render_kernel(std::int16_t* slices, int frames);
};

// ---------------------------------------------------------------------------
// Full mode-2 effect chain (sub_21153): scalar scaling + variation/chorus
// mixers + reverb.  Chorus and variation kernels are callbacks so callers can
// supply ported fixed-point kernels; nullptr means the original nullsub.
// ---------------------------------------------------------------------------
using Mode2SliceKernel = void (*)(std::int16_t* slices, int frames, void* ctx);
// S16<->float bridge used by the mode-2 family-1/2/3 variation wrappers
// (sub_23A94/23AC8/23AFC, which call the shared x87 variation kernels).
using Mode2FloatVariationKernel =
    void (*)(std::int16_t* buffer, float* chunk, int frames, void* ctx);

struct Mode2ChainState {
    Mode2Coefficients coeff;
    Mode2ReverbState reverb;
    Mode2RuntimeState runtime;

    // dword_57334 (chorus active gate) and dword_57338 (variation gate).
    bool chorus_gate = false;
    bool variation_gate = false;

    Mode2SliceKernel chorus_kernel = nullptr;     // off_57328
    void* chorus_context = nullptr;
    Mode2SliceKernel variation_kernel = nullptr;  // off_5732C
    void* variation_context = nullptr;
    Mode2FloatVariationKernel float_variation_kernel = nullptr;
    void* float_variation_context = nullptr;

    // Reusable int16 staging buffer: four 0x2000-byte slices.
    static constexpr int kSliceSamples = 4096;  // int16 per 0x2000-byte slice
    std::array<std::int16_t, 4 * kSliceSamples> slices{};

    void reset_state();

    // sub_21153 on the int16 staging buffer (4 slices, `frames` stereo
    // frames; frames should be a multiple of 4).
    void render_chain(std::int16_t* slices_inout, int frames);

    // Converts NativeEngine's float ring (4 slices, 2048 floats per slice;
    // slice stride 0x2000 bytes) to int16 staging, runs the mode-2 chain, and
    // writes slice 0 back to the float ring.  `frames` is the internal effect
    // frame count (<= 1024).
    void process_float_ring(float* ring, int frames);
};

// The original mode-2 chain entry point (sub_21153) on an int16 staging
// buffer, without owning state.  `frames` stereo frames, state holds the
// driver's coefficient/tap/delay state.
void render_mode2_chain(Mode2ChainState& state, std::int16_t* slices, int frames);

// Convenience: seed default Hall1 coefficients into a chain state.
void init_default_hall1(Mode2ChainState& state);

// Selects the chorus/variation kernel pointers from sub_1632B.  Returns
// false if the requested type has no ported fixed-point kernel, in which case
// callers should use the mode-1 effect path for that block.
bool select_mode2_chorus_kernel(Mode2ChainState& state, int chorus_type);
bool select_mode2_variation_kernel(Mode2ChainState& state, int family,
                                   int index);

}  // namespace mode2
}  // namespace sxg
