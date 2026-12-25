#include "sxg_effect_mode2_setup.hpp"

#include "sxg_effect_tables.inc"

#include <cstdint>
#include <initializer_list>

namespace sxg {
namespace mode2 {
namespace {

inline std::int8_t table_i8(std::uint32_t va) {
    return static_cast<std::int8_t>(
        effect_tables::kBlob[va - effect_tables::kBaseVa]);
}

struct WordWrite {
    std::uint32_t addr;
    std::uint16_t value;
};

inline bool set_words(Mode2Coefficients& dst,
                      std::initializer_list<WordWrite> writes) {
    for (const WordWrite& w : writes) dst.set_word(w.addr, w.value);
    return true;
}

// sub_256C8: keep a delay offset at least 4 dwords away from the base offset,
// wrapping at the 0x8000-dword delay window.
std::int32_t delay_fix_256C8(std::int32_t result, std::int32_t base) {
    const std::uint32_t ur = static_cast<std::uint32_t>(result);
    const std::uint32_t ub = static_cast<std::uint32_t>(base);
    if (result < base) {
        const std::int32_t diff =
            static_cast<std::int32_t>(ur - ub + 0x8000u);
        if (diff < 4) {
            const std::int32_t adjusted =
                static_cast<std::int32_t>(ub + 4u);
            if (adjusted >= 0x8000) {
                return static_cast<std::int32_t>(ub - 32764u);
            }
            return adjusted;
        }
    } else {
        const std::int32_t diff = static_cast<std::int32_t>(ur - ub);
        if (diff < 4) return static_cast<std::int32_t>(ub + 4u);
    }
    return result;
}

// sub_256F8: convert the six CE8xx window offsets into the six fixed-point
// mask/shift coefficients written to the CC5xx/CC6xx tables.
void delay_window_256F8(std::int32_t a1, std::int32_t (&out)[6],
                        const std::array<std::int32_t, 6>& in) {
    const std::int32_t v11 = in[0] & ~3;
    const std::int32_t v12 = in[3] & ~3;
    const std::int32_t v10 = delay_fix_256C8(in[1], v11);
    const std::int32_t v9 = delay_fix_256C8(in[2], v11);
    const std::int32_t v8 = delay_fix_256C8(in[4], v12);
    const std::int32_t v6 = delay_fix_256C8(in[5], v12);
    const std::uint32_t ua1 = static_cast<std::uint32_t>(a1);
    const std::int32_t a1s = static_cast<std::int32_t>(
        static_cast<std::int16_t>(static_cast<std::uint16_t>(ua1)));
    auto s16 = [](std::uint32_t x) -> std::int32_t {
        return static_cast<std::int32_t>(
            static_cast<std::int16_t>(static_cast<std::uint16_t>(x)));
    };
    out[0] = static_cast<std::int32_t>(
        (ua1 - static_cast<std::uint32_t>(v11) + 1u) & ua1);
    out[1] = s16(ua1 - static_cast<std::uint32_t>(v10) + 1u) & a1s;
    out[2] = s16(ua1 - static_cast<std::uint32_t>(v9) + 1u) & a1s;
    out[3] = static_cast<std::int32_t>(
        (ua1 - static_cast<std::uint32_t>(v12) + 1u) & ua1);
    out[4] = s16(ua1 - static_cast<std::uint32_t>(v8) + 1u) & a1s;
    out[5] = s16(ua1 - static_cast<std::uint32_t>(v6) + 1u) & a1s;
}

// sub_2578E (variation-family-0 delay group A).
bool secondary_2578E(Mode2Coefficients& dst, std::uint16_t id,
                     std::uint16_t word) {
    static constexpr std::int32_t kIndexNone = -1;
    int index = kIndexNone;
    switch (id) {
        case 9: index = 4; break;
        case 14: index = 1; break;
        case 19: index = 5; break;
        case 22: index = 0; break;
        case 25: index = 2; break;
        case 27: index = 3; break;
        default: return false;
    }
    dst.tap_group_a[static_cast<std::size_t>(index)] = word;
    std::int32_t out[6];
    delay_window_256F8(0x1FFF, out, dst.tap_group_a);
    dst.set_dword(0xCC588, static_cast<std::uint32_t>(out[0]));
    dst.set_dword(0xCC58C, static_cast<std::uint32_t>(out[3]));
    dst.set_word(0xCC528, static_cast<std::uint16_t>(out[1]));
    dst.set_word(0xCC52A, static_cast<std::uint16_t>(out[4]));
    dst.set_word(0xCC52C, static_cast<std::uint16_t>(out[2]));
    dst.set_word(0xCC52E, static_cast<std::uint16_t>(out[5]));
    return true;
}

// sub_25844 (variation-family-0 delay group B).
bool secondary_25844(Mode2Coefficients& dst, std::uint16_t id,
                     std::uint16_t word) {
    int index = -1;
    switch (id) {
        case 40: index = 4; break;
        case 45: index = 1; break;
        case 51: index = 5; break;
        case 56: index = 2; break;
        case 58: index = 3; break;
        case 59: index = 0; break;
        default: return false;
    }
    dst.tap_group_b[static_cast<std::size_t>(index)] = word;
    std::int32_t out[6];
    delay_window_256F8(0x7FFF, out, dst.tap_group_b);
    dst.set_dword(0xCC630, static_cast<std::uint32_t>(out[0]));
    dst.set_dword(0xCC634, static_cast<std::uint32_t>(out[3]));
    dst.set_word(0xCC5D0, static_cast<std::uint16_t>(out[1]));
    dst.set_word(0xCC5D2, static_cast<std::uint16_t>(out[4]));
    dst.set_word(0xCC5D4, static_cast<std::uint16_t>(out[2]));
    dst.set_word(0xCC5D6, static_cast<std::uint16_t>(out[5]));
    return true;
}

// sub_258F8 (variation-family-0 delay group C).
bool secondary_258F8(Mode2Coefficients& dst, std::uint16_t id,
                     std::uint16_t word) {
    int index = -1;
    switch (id) {
        case 40: index = 4; break;
        case 45: index = 1; break;
        case 51: index = 5; break;
        case 56: index = 2; break;
        case 58: index = 3; break;
        case 59: index = 0; break;
        default: return false;
    }
    dst.tap_group_c[static_cast<std::size_t>(index)] = word;
    std::int32_t out[6];
    delay_window_256F8(0x7FFF, out, dst.tap_group_c);
    dst.set_dword(0xCC6C8, static_cast<std::uint32_t>(out[0]));
    dst.set_dword(0xCC6E8, static_cast<std::uint32_t>(out[3]));
    dst.set_word(0xCC680, static_cast<std::uint16_t>(out[4]));
    dst.set_word(0xCC682, static_cast<std::uint16_t>(out[1]));
    dst.set_word(0xCC684, static_cast<std::uint16_t>(out[5]));
    dst.set_word(0xCC686, static_cast<std::uint16_t>(out[2]));
    return true;
}

// sub_263F6 (family 0, variation indices 2..9 and 20..22).
bool secondary_263F6(Mode2Coefficients& dst, std::uint16_t id,
                     std::uint32_t value) {
    const std::uint16_t lo = static_cast<std::uint16_t>(value);
    const std::uint16_t hi = static_cast<std::uint16_t>(value >> 16);
    switch (id) {
        case 0x75: return set_words(dst, {{0xCC5CA, lo}});
        case 0x77: return set_words(dst, {{0xCC5B8, lo}, {0xCC5BA, hi}, {0xCC5BC, 0}, {0xCC5BE, 0}});
        case 0x79: return set_words(dst, {{0xCC5C0, lo}, {0xCC5C2, 0}});
        case 0x7E: return set_words(dst, {{0xCC590, lo}});
        case 0x7F: return set_words(dst, {{0xCC592, lo}});
        case 0x80: return set_words(dst, {{0xCC598, lo}, {0xCC59A, 0}});
        case 0x85: return set_words(dst, {{0xCC5C8, lo}});
        case 0x88: return set_words(dst, {{0xCC5C4, lo}, {0xCC5C6, lo}});
        case 0x95: return set_words(dst, {{0xCC5CC, lo}, {0xCC5CE, lo}});
        case 0x98: return set_words(dst, {{0xCC594, lo}});
        case 0x99: return set_words(dst, {{0xCC596, lo}});
        case 0x9A: return set_words(dst, {{0xCC59C, lo}, {0xCC59E, 0}});
        case 0x9B: return set_words(dst, {{0xCC5A4, lo}, {0xCC5AE, lo}});
        case 0x9C: return set_words(dst, {{0xCC5A6, lo}, {0xCC5AC, lo}});
        case 0x9D: return set_words(dst, {{0xCC5B4, lo}, {0xCC5B6, 0}});
        case 0xA7: return set_words(dst, {{0xCC5A0, lo}, {0xCC5AA, lo}});
        case 0xA8: return set_words(dst, {{0xCC5A2, lo}, {0xCC5A8, lo}});
        case 0xA9: return set_words(dst, {{0xCC5B0, lo}, {0xCC5B2, 0}});
        case 0xAA: return set_words(dst, {{0xCC600, lo}, {0xCC602, lo}, {0xCC604, lo}, {0xCC606, lo}});
        case 0xAB: return set_words(dst, {{0xCC5F8, lo}, {0xCC5FA, lo}, {0xCC5FC, lo}, {0xCC5FE, lo}});
        case 0xAF: return set_words(dst, {{0xCC5D8, lo}, {0xCC5DA, lo}, {0xCC5DC, lo}, {0xCC5DE, lo}});
        case 0xB2: return set_words(dst, {{0xCC608, lo}, {0xCC60A, lo}, {0xCC60C, lo}, {0xCC60E, lo}});
        case 0xB4: return set_words(dst, {{0xCC610, lo}, {0xCC612, lo}, {0xCC614, lo}, {0xCC616, lo}});
        case 0xB5: return set_words(dst, {{0xCC618, lo}, {0xCC61A, lo}, {0xCC61C, lo}, {0xCC61E, lo}});
        case 0xB8: return set_words(dst, {{0xCC5E0, lo}, {0xCC5E2, lo}, {0xCC5E4, lo}, {0xCC5E6, lo}});
        case 0xB9: return set_words(dst, {{0xCC5E8, lo}, {0xCC5EA, lo}, {0xCC5EC, lo}, {0xCC5EE, lo}});
        case 0xBB: return set_words(dst, {{0xCC5F0, lo}, {0xCC5F2, lo}, {0xCC5F4, lo}, {0xCC5F6, lo}});
        case 0xBC: return set_words(dst, {{0xCC620, lo}, {0xCC622, lo}, {0xCC624, lo}, {0xCC626, lo}, {0xCC628, hi}, {0xCC62A, hi}, {0xCC62C, hi}, {0xCC62E, hi}});
        default: return false;
    }
}

// sub_2677A (family 2, variation indices 5..8).
bool secondary_2677A(Mode2Coefficients& dst, std::uint16_t id,
                     std::uint32_t value) {
    const std::uint16_t lo = static_cast<std::uint16_t>(value);
    const std::uint16_t hi = static_cast<std::uint16_t>(value >> 16);
    switch (id) {
        case 0x6D: return set_words(dst, {{0xCC590, lo}, {0xCC594, 0}, {0xCC596, 0}});
        case 0x6E: return set_words(dst, {{0xCC592, lo}, {0xCC594, 0}, {0xCC596, 0}});
        case 0x6F: return set_words(dst, {{0xCC5A0, lo}, {0xCC5A4, 0}, {0xCC5A6, 0}});
        case 0x70: return set_words(dst, {{0xCC598, lo}, {0xCC59A, 0}, {0xCC59C, 0}, {0xCC59E, 0}});
        case 0x71: return set_words(dst, {{0xCC5A2, lo}, {0xCC5A4, 0}, {0xCC5A6, 0}});
        case 0x72: return set_words(dst, {{0xCC5B0, lo}, {0xCC5B4, 0}, {0xCC5B6, 0}});
        case 0x73: return set_words(dst, {{0xCC5A8, lo}, {0xCC5AA, 0}, {0xCC5AC, 0}, {0xCC5AE, 0}});
        case 0x74: return set_words(dst, {{0xCC5B2, lo}, {0xCC5B4, 0}, {0xCC5B6, 0}});
        case 0x76: return set_words(dst, {{0xCC5B8, lo}, {0xCC5BA, 0}, {0xCC5BC, 0}, {0xCC5BE, 0}});
        case 0x7A: return set_words(dst, {{0xCC5C0, lo}, {0xCC5C2, 0}, {0xCC5C4, 0}, {0xCC5C6, 0}});
        case 0x7D: return set_words(dst, {{0xCC5C8, lo}, {0xCC5CA, 0}, {0xCC5CC, 0}, {0xCC5CE, 0}});
        case 0x80: return set_words(dst, {{0xCC5D0, lo}, {0xCC5D2, 0}, {0xCC5D4, 0}, {0xCC5D6, 0}});
        case 0x83: return set_words(dst, {{0xCC5D8, lo}, {0xCC5DA, 0}, {0xCC5DC, 0}, {0xCC5DE, 0}});
        case 0x87: return set_words(dst, {{0xCC5E0, lo}, {0xCC5E2, 0}, {0xCC5E4, 0}, {0xCC5E6, 0}});
        case 0x8A: return set_words(dst, {{0xCC5E8, lo}, {0xCC5EA, 0}, {0xCC5EC, 0}, {0xCC5EE, 0}});
        case 0x8D: return set_words(dst, {{0xCC5F0, lo}, {0xCC5F2, 0}, {0xCC5F4, 0}, {0xCC5F6, 0}});
        case 0x90: return set_words(dst, {{0xCC5F8, lo}, {0xCC5FA, 0}, {0xCC5FC, 0}, {0xCC5FE, 0}});
        case 0x91: return set_words(dst, {{0xCC600, lo}, {0xCC602, 0}, {0xCC604, 0}, {0xCC606, 0}});
        case 0x92: return set_words(dst, {{0xCC608, lo}, {0xCC60A, 0}, {0xCC60C, 0}, {0xCC60E, 0}});
        case 0x93: return set_words(dst, {{0xCC610, lo}, {0xCC612, 0}, {0xCC614, 0}, {0xCC616, 0}});
        case 0x94: return set_words(dst, {{0xCC618, lo}, {0xCC61A, 0}, {0xCC61C, 0}, {0xCC61E, 0}});
        case 0x95: return set_words(dst, {{0xCC620, lo}, {0xCC622, 0}, {0xCC624, 0}, {0xCC626, 0}});
        case 0x96: return set_words(dst, {{0xCC628, lo}, {0xCC62A, 0}, {0xCC62C, 0}, {0xCC62E, 0}});
        case 0xA1: return set_words(dst, {{0xCC630, lo}, {0xCC632, 0}, {0xCC634, 0}, {0xCC636, 0}});
        case 0xA2: return set_words(dst, {{0xCC640, lo}, {0xCC644, 0}, {0xCC646, 0}});
        case 0xA3: return set_words(dst, {{0xCC638, lo}, {0xCC63A, 0}, {0xCC63C, 0}, {0xCC63E, 0}});
        case 0xA4: return set_words(dst, {{0xCC642, lo}, {0xCC644, 0}, {0xCC646, 0}});
        case 0xA5: return set_words(dst, {{0xCC65A, lo}, {0xCC65C, 0}, {0xCC65E, 0}});
        case 0xA6: return set_words(dst, {{0xCC658, lo}, {0xCC65C, 0}, {0xCC65E, 0}});
        case 0xA7: return set_words(dst, {{0xCC652, lo}, {0xCC654, 0}, {0xCC656, 0}});
        case 0xA8: return set_words(dst, {{0xCC650, lo}, {0xCC654, 0}, {0xCC656, 0}});
        case 0xA9: return set_words(dst, {{0xCC648, lo}, {0xCC64A, 0}, {0xCC64C, 0}, {0xCC64E, 0}});
        case 0xAA: return set_words(dst, {{0xCC668, lo}, {0xCC66C, 0}, {0xCC66E, 0}});
        case 0xAB: return set_words(dst, {{0xCC660, lo}, {0xCC662, 0}, {0xCC664, 0}, {0xCC666, 0}});
        case 0xAC: return set_words(dst, {{0xCC66A, lo}, {0xCC66C, 0}, {0xCC66E, 0}});
        case 0xAD: return set_words(dst, {{0xCC670, lo}});
        case 0xB0: return set_words(dst, {{0xCC672, lo}});
        case 0xB1: return set_words(dst, {{0xCC674, lo}});
        case 0xB3: return set_words(dst, {{0xCC676, lo}});
        case 0xBC: return set_words(dst, {{0xCC678, lo}, {0xCC67A, lo}, {0xCC67C, lo}, {0xCC67E, lo}, {0xCC680, hi}, {0xCC682, hi}, {0xCC684, hi}, {0xCC686, hi}});
        default: return false;
    }
}

// sub_26CD8 (family 3, variation indices 1..8 and 10..12).
bool secondary_26CD8(Mode2Coefficients& dst, std::uint16_t id,
                     std::uint32_t value) {
    const std::uint16_t lo = static_cast<std::uint16_t>(value);
    const std::uint16_t hi = static_cast<std::uint16_t>(value >> 16);
    switch (id) {
        case 0x6D: return set_words(dst, {{0xCC590, lo}, {0xCC594, lo}});
        case 0x6E: return set_words(dst, {{0xCC592, lo}, {0xCC596, lo}});
        case 0x6F: return set_words(dst, {{0xCC598, lo}, {0xCC59C, lo}});
        case 0x70: return set_words(dst, {{0xCC59A, lo}, {0xCC59E, lo}});
        case 0x71: return set_words(dst, {{0xCC5A0, lo}, {0xCC5A2, 0}, {0xCC5A4, lo}, {0xCC5A6, 0}});
        case 0x72: return set_words(dst, {{0xCC5A8, lo}, {0xCC5AC, lo}});
        case 0x73: return set_words(dst, {{0xCC5AA, lo}, {0xCC5AE, lo}});
        case 0x74: return set_words(dst, {{0xCC5B0, lo}, {0xCC5B2, 0}, {0xCC5B4, lo}, {0xCC5B6, 0}});
        case 0x75: return set_words(dst, {{0xCC5B8, lo}, {0xCC5BA, 0}, {0xCC5BC, lo}, {0xCC5BE, 0}});
        case 0x76: return set_words(dst, {{0xCC5C2, lo}, {0xCC5C6, lo}});
        case 0x77: return set_words(dst, {{0xCC5C0, lo}, {0xCC5C4, lo}});
        case 0x78: return set_words(dst, {{0xCC5CA, lo}, {0xCC5CE, lo}});
        case 0x79: return set_words(dst, {{0xCC5C8, lo}, {0xCC5CC, lo}});
        case 0x7A: return set_words(dst, {{0xCC5D2, lo}, {0xCC5D6, lo}});
        case 0x7B: return set_words(dst, {{0xCC5D0, lo}, {0xCC5D4, lo}});
        case 0x7C: return set_words(dst, {{0xCC5DA, lo}, {0xCC5DE, lo}});
        case 0x7D: return set_words(dst, {{0xCC5D8, lo}, {0xCC5DC, lo}});
        case 0x8F: return set_words(dst, {{0xCC630, lo}, {0xCC632, lo}, {0xCC634, lo}, {0xCC636, lo}});
        case 0x9C: return set_words(dst, {{0xCC638, lo}, {0xCC63A, lo}, {0xCC63C, lo}, {0xCC63E, lo}});
        case 0x90: return set_words(dst, {{0xCC640, lo}, {0xCC642, lo}, {0xCC644, lo}, {0xCC646, lo}});
        case 0x91: return set_words(dst, {{0xCC650, lo}, {0xCC652, lo}, {0xCC654, lo}, {0xCC656, lo}});
        case 0x92: return set_words(dst, {{0xCC660, lo}, {0xCC662, lo}, {0xCC664, lo}, {0xCC666, lo}});
        case 0x93: return set_words(dst, {{0xCC620, lo}, {0xCC622, lo}, {0xCC624, lo}, {0xCC626, lo}});
        case 0x9D: return set_words(dst, {{0xCC648, lo}, {0xCC64A, lo}, {0xCC64C, lo}, {0xCC64E, lo}});
        case 0x9E: return set_words(dst, {{0xCC658, lo}, {0xCC65A, lo}, {0xCC65C, lo}, {0xCC65E, lo}});
        case 0x9F: return set_words(dst, {{0xCC668, lo}, {0xCC66A, lo}, {0xCC66C, lo}, {0xCC66E, lo}});
        case 0xA0: return set_words(dst, {{0xCC628, lo}, {0xCC62A, lo}, {0xCC62C, lo}, {0xCC62E, lo}});
        case 0xA1: return set_words(dst, {{0xCC682, lo}, {0xCC686, lo}});
        case 0xA2: return set_words(dst, {{0xCC680, lo}, {0xCC684, lo}});
        case 0xA3: return set_words(dst, {{0xCC68A, lo}, {0xCC68E, lo}});
        case 0xA4: return set_words(dst, {{0xCC688, lo}, {0xCC68C, lo}});
        case 0xA5: return set_words(dst, {{0xCC5E0, lo}, {0xCC5E4, lo}});
        case 0xA6: return set_words(dst, {{0xCC5E2, lo}, {0xCC5E6, lo}});
        case 0xA7: return set_words(dst, {{0xCC5E8, lo}, {0xCC5EA, 0}, {0xCC5EC, lo}, {0xCC5EE, 0}});
        case 0xA8: return set_words(dst, {{0xCC5F0, lo}, {0xCC5F4, lo}});
        case 0xA9: return set_words(dst, {{0xCC5F2, lo}, {0xCC5F6, lo}});
        case 0xAA: return set_words(dst, {{0xCC5F8, lo}, {0xCC5FA, 0}, {0xCC5FC, lo}, {0xCC5FE, 0}});
        case 0xAC: return set_words(dst, {{0xCC69A, lo}, {0xCC69E, lo}});
        case 0xAE: return set_words(dst, {{0xCC698, lo}, {0xCC69C, lo}});
        case 0xAF: return set_words(dst, {{0xCC672, lo}, {0xCC676, lo}});
        case 0xB0: return set_words(dst, {{0xCC670, lo}, {0xCC674, lo}});
        case 0xB1: return set_words(dst, {{0xCC67A, lo}, {0xCC67E, lo}});
        case 0xB2: return set_words(dst, {{0xCC678, lo}, {0xCC67C, lo}});
        case 0xB3: return set_words(dst, {{0xCC600, lo}, {0xCC604, lo}});
        case 0xB4: return set_words(dst, {{0xCC602, lo}, {0xCC606, lo}});
        case 0xB5: return set_words(dst, {{0xCC608, lo}, {0xCC60A, 0}, {0xCC60C, lo}, {0xCC60E, 0}});
        case 0xB6: return set_words(dst, {{0xCC610, lo}, {0xCC614, lo}});
        case 0xB7: return set_words(dst, {{0xCC612, lo}, {0xCC616, lo}});
        case 0xB8: return set_words(dst, {{0xCC618, lo}, {0xCC61A, 0}, {0xCC61C, lo}, {0xCC61E, 0}});
        case 0xB9: return set_words(dst, {{0xCC692, lo}, {0xCC696, lo}});
        case 0xBB: return set_words(dst, {{0xCC690, lo}, {0xCC694, lo}});
        case 0xBC: return set_words(dst, {{0xCC6A0, 0}, {0xCC6A2, 0}, {0xCC6A4, 0}, {0xCC6A6, lo}, {0xCC6A8, 0}, {0xCC6AA, 0}, {0xCC6AC, 0}, {0xCC6AE, hi}});
        default: return false;
    }
}

// sub_27253 (family 0, variation indices 10..17 and 19).
bool secondary_27253(Mode2Coefficients& dst, std::uint16_t id,
                     std::uint32_t value) {
    const std::uint16_t lo = static_cast<std::uint16_t>(value);
    const std::uint16_t hi = static_cast<std::uint16_t>(value >> 16);
    switch (id) {
        case 0x6D: return set_words(dst, {{0xCC5C0, lo}, {0xCC5C2, lo}, {0xCC5C4, lo}, {0xCC5C6, lo}});
        case 0x6E: return set_words(dst, {{0xCC5D0, lo}, {0xCC5D6, 0}});
        case 0x6F: return set_words(dst, {{0xCC5E0, lo}, {0xCC5E6, 0}});
        case 0x70: return set_words(dst, {{0xCC5C8, lo}, {0xCC5CA, lo}, {0xCC5CC, lo}, {0xCC5CE, lo}});
        case 0x71: return set_words(dst, {{0xCC620, lo}, {0xCC622, 0}, {0xCC630, hi}, {0xCC632, 0}, {0xCC634, 0}, {0xCC636, 0}});
        case 0x72: return set_words(dst, {{0xCC5F0, lo}, {0xCC5F2, 0}, {0xCC600, hi}, {0xCC602, 0}, {0xCC604, 0}, {0xCC606, 0}});
        case 0x73: return set_words(dst, {{0xCC650, lo}, {0xCC652, hi}});
        case 0x74: return set_words(dst, {{0xCC5D8, lo}, {0xCC5DE, 0}});
        case 0x75: return set_words(dst, {{0xCC672, lo}});
        case 0x76: return set_words(dst, {{0xCC670, lo}});
        case 0x77: return set_words(dst, {{0xCC5B8, lo}, {0xCC5BA, hi}, {0xCC5BC, 0}, {0xCC5BE, 0}});
        case 0x79: return set_words(dst, {{0xCC5D2, lo}, {0xCC5D6, 0}});
        case 0x7A: return set_words(dst, {{0xCC5E2, lo}, {0xCC5E6, 0}});
        case 0x7B: return set_words(dst, {{0xCC624, lo}, {0xCC626, 0}, {0xCC640, hi}, {0xCC642, 0}, {0xCC644, 0}, {0xCC646, 0}});
        case 0x7C: return set_words(dst, {{0xCC5F4, lo}, {0xCC5F6, 0}, {0xCC610, hi}, {0xCC612, 0}, {0xCC614, 0}, {0xCC616, 0}});
        case 0x7D: return set_words(dst, {{0xCC654, lo}, {0xCC656, hi}});
        case 0x7E: return set_words(dst, {{0xCC590, lo}});
        case 0x7F: return set_words(dst, {{0xCC592, lo}});
        case 0x80: return set_words(dst, {{0xCC598, lo}, {0xCC59A, 0}});
        case 0x83: return set_words(dst, {{0xCC660, lo}, {0xCC664, 0}, {0xCC666, 0}});
        case 0x84: return set_words(dst, {{0xCC5DA, lo}, {0xCC5DE, 0}});
        case 0x85: return set_words(dst, {{0xCC676, lo}});
        case 0x86: return set_words(dst, {{0xCC674, lo}});
        case 0x88: return set_words(dst, {{0xCC5D4, lo}, {0xCC5D6, 0}});
        case 0x89: return set_words(dst, {{0xCC5E4, lo}, {0xCC5E6, 0}});
        case 0x8A: return set_words(dst, {{0xCC628, lo}, {0xCC62A, 0}, {0xCC638, hi}, {0xCC63A, 0}, {0xCC63C, 0}, {0xCC63E, 0}});
        case 0x8B: return set_words(dst, {{0xCC5F8, lo}, {0xCC5FA, 0}, {0xCC608, hi}, {0xCC60A, 0}, {0xCC60C, 0}, {0xCC60E, 0}});
        case 0x8C: return set_words(dst, {{0xCC658, lo}, {0xCC65A, hi}});
        case 0x8D: return set_words(dst, {{0xCC5DC, lo}, {0xCC5DE, 0}});
        case 0x8E: return set_words(dst, {{0xCC5E8, 0}, {0xCC5EA, 0}, {0xCC5EC, lo}, {0xCC5EE, 0}});
        case 0x8F: return set_words(dst, {{0xCC62C, lo}, {0xCC62E, 0}, {0xCC648, hi}, {0xCC64A, 0}, {0xCC64C, 0}, {0xCC64E, 0}});
        case 0x90: return set_words(dst, {{0xCC5FC, lo}, {0xCC5FE, 0}, {0xCC618, hi}, {0xCC61A, 0}, {0xCC61C, 0}, {0xCC61E, 0}});
        case 0x91: return set_words(dst, {{0xCC65C, lo}, {0xCC65E, hi}});
        case 0x94: return set_words(dst, {{0xCC662, lo}, {0xCC664, 0}, {0xCC666, 0}});
        case 0x95: return set_words(dst, {{0xCC678, lo}, {0xCC67C, 0}});
        case 0x96: return set_words(dst, {{0xCC67A, lo}, {0xCC67C, 0}});
        case 0x98: return set_words(dst, {{0xCC594, lo}});
        case 0x99: return set_words(dst, {{0xCC596, lo}});
        case 0x9A: return set_words(dst, {{0xCC59C, lo}, {0xCC59E, 0}});
        case 0x9B: return set_words(dst, {{0xCC5A4, lo}, {0xCC5AE, lo}});
        case 0x9C: return set_words(dst, {{0xCC5A6, lo}, {0xCC5AC, lo}});
        case 0x9D: return set_words(dst, {{0xCC5B4, lo}, {0xCC5B6, 0}});
        case 0x9E: return set_words(dst, {{0xCC6A0, lo}, {0xCC6A4, lo}});
        case 0x9F: return set_words(dst, {{0xCC6A2, lo}, {0xCC6A6, lo}});
        case 0xA0: return set_words(dst, {{0xCC690, lo}, {0xCC694, lo}});
        case 0xA1: return set_words(dst, {{0xCC692, lo}, {0xCC696, lo}});
        case 0xA4: return set_words(dst, {{0xCC668, lo}, {0xCC66A, 0}, {0xCC66C, 0}, {0xCC66E, 0}});
        case 0xA5: return set_words(dst, {{0xCC67C, 0}, {0xCC67E, lo}});
        case 0xA7: return set_words(dst, {{0xCC5A0, lo}, {0xCC5AA, lo}});
        case 0xA8: return set_words(dst, {{0xCC5A2, lo}, {0xCC5A8, lo}});
        case 0xA9: return set_words(dst, {{0xCC5B0, lo}, {0xCC5B2, 0}});
        case 0xAA: return set_words(dst, {{0xCC6D0, lo}, {0xCC6D2, lo}, {0xCC6D4, lo}, {0xCC6D6, lo}});
        case 0xAB: return set_words(dst, {{0xCC6D8, lo}, {0xCC6DA, lo}, {0xCC6DC, lo}, {0xCC6DE, lo}});
        case 0xAC: return set_words(dst, {{0xCC6E0, lo}, {0xCC6E2, lo}, {0xCC6E4, lo}, {0xCC6E6, lo}});
        case 0xAD: return set_words(dst, {{0xCC6B0, lo}, {0xCC6B2, lo}, {0xCC6B4, lo}, {0xCC6B6, lo}});
        case 0xAE: return set_words(dst, {{0xCC6B8, lo}, {0xCC6BA, lo}, {0xCC6BC, lo}, {0xCC6BE, lo}});
        case 0xAF: return set_words(dst, {{0xCC6C0, lo}, {0xCC6C2, lo}, {0xCC6C4, lo}, {0xCC6C6, lo}});
        case 0xB2: return set_words(dst, {{0xCC700, lo}, {0xCC702, lo}, {0xCC704, lo}, {0xCC706, lo}});
        case 0xB3: return set_words(dst, {{0xCC6F0, lo}, {0xCC6F2, lo}, {0xCC6F4, lo}, {0xCC6F6, lo}});
        case 0xB4: return set_words(dst, {{0xCC710, lo}, {0xCC712, lo}, {0xCC714, lo}, {0xCC716, lo}});
        case 0xB5: return set_words(dst, {{0xCC720, lo}, {0xCC722, lo}, {0xCC724, lo}, {0xCC726, lo}});
        case 0xB6: return set_words(dst, {{0xCC730, lo}, {0xCC732, lo}, {0xCC734, lo}, {0xCC736, lo}});
        case 0xB7: return set_words(dst, {{0xCC708, lo}, {0xCC70A, lo}, {0xCC70C, lo}, {0xCC70E, lo}});
        case 0xB8: return set_words(dst, {{0xCC6F8, lo}, {0xCC6FA, lo}, {0xCC6FC, lo}, {0xCC6FE, lo}});
        case 0xB9: return set_words(dst, {{0xCC718, lo}, {0xCC71A, lo}, {0xCC71C, lo}, {0xCC71E, lo}});
        case 0xBA: return set_words(dst, {{0xCC728, lo}, {0xCC72A, lo}, {0xCC72C, lo}, {0xCC72E, lo}});
        case 0xBB: return set_words(dst, {{0xCC738, lo}, {0xCC73A, lo}, {0xCC73C, lo}, {0xCC73E, lo}});
        case 0xBC: return set_words(dst, {{0xCC740, 0}, {0xCC742, 0}, {0xCC744, 0}, {0xCC746, hi}, {0xCC748, 0}, {0xCC74A, 0}, {0xCC74C, 0}, {0xCC74E, lo}});
        default: return false;
    }
}

}  // namespace

bool secondary_tap_id_valid(const Mode2Coefficients& dst, std::uint16_t id) {
    const std::uint32_t offset =
        (0x4CEC0u - effect_tables::kBaseVa) +
        64u * static_cast<std::uint32_t>(dst.variation_family) +
        static_cast<std::uint32_t>(id);
    if (offset >= sizeof(effect_tables::kBlob)) return false;
    return table_i8(0x4CEC0u + 64u * static_cast<std::uint32_t>(dst.variation_family) +
                    static_cast<std::uint32_t>(id)) != -1;
}

void apply_secondary_tap(Mode2Coefficients& dst, std::uint16_t id,
                         std::uint16_t word) {
    if (secondary_2578E(dst, id, word)) return;
    if (dst.variation_family != 0) return;
    const std::uint8_t index = dst.variation_index;
    if (index == 1 || (index >= 10 && index <= 17) || index == 19) {
        secondary_258F8(dst, id, word);
    } else if ((index >= 2 && index <= 9) ||
               (index >= 20 && index <= 22)) {
        secondary_25844(dst, id, word);
    }
}

void apply_secondary_27A80(Mode2Coefficients& dst, std::uint16_t id,
                           std::uint32_t value) {
    const std::uint8_t family = dst.variation_family;
    const std::uint8_t index = dst.variation_index;
    if (family == 0) {
        if ((index >= 2 && index <= 9) || (index >= 20 && index <= 22)) {
            secondary_263F6(dst, id, value);
        } else if (index == 1 || (index >= 10 && index <= 17) ||
                   index == 19) {
            secondary_27253(dst, id, value);
        }
    } else if (family == 2) {
        if (index >= 5 && index <= 8) secondary_2677A(dst, id, value);
    } else if (family == 3) {
        if (index != 0 &&
            (index <= 8 || (index > 9 && index <= 12))) {
            secondary_26CD8(dst, id, value);
        }
    }
}

}  // namespace mode2
}  // namespace sxg
