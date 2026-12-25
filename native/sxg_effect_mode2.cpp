#include "sxg_effect_mode2.hpp"
#include "sxg_effect_mode2_chorus.hpp"
#include "sxg_effect_mode2_setup.hpp"
#include "sxg_effect_mode2_var0_large.hpp"
#include "sxg_effect_mode2_var0_small.hpp"
#include "sxg_effect_mode2_var123.hpp"
#include "sxg_effect_driver.hpp"
#include "sxg_effect_tables.inc"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace sxg {
namespace mode2 {
namespace {

inline std::uint8_t table_u8(std::uint32_t va) {
    return effect_tables::kBlob[va - effect_tables::kBaseVa];
}
inline std::int8_t table_i8(std::uint32_t va) {
    return static_cast<std::int8_t>(table_u8(va));
}

// sub_21221: convert a 10-bit template word to either a scaled integer or a
// packed (hi exponent/lo mantissa) fixed-point value.
std::uint32_t convert_21221(std::uint16_t word, int conv) {
    const std::uint32_t v3 = static_cast<std::uint32_t>(word) & 0x3FFu;
    if (conv == 3) {
        return static_cast<std::uint16_t>(v3);
    }
    if (conv == 2) {
        int v5 = static_cast<int>((v3 >> 7) & 7u);
        if (v5 == 7) v5 = 15;
        return (v3 & 0x7Fu) |
               (static_cast<std::uint32_t>(15 - v5) << 16);
    }
    std::uint32_t result = static_cast<std::uint16_t>(v3);
    if (static_cast<std::uint16_t>(v3) > 0x200u) {
        result = v3 | 0xFFFFFC00u;
    }
    if (conv == 1) {
        result = static_cast<std::uint32_t>(result * 4u);
    }
    return result;
}

// sub_21279: the large per-parameter fixed-point converter.  `val` is the
// uint32_t result of sub_21221.  The original takes a1=id, a3=&val and
// returns the updated value (also stored through a3).
std::uint32_t convert_21279(std::uint16_t a1, std::uint32_t val,
                            int rate_code, int family, int var_index) {
    int v3;
    int v18;
    if (rate_code == 1) {
        v3 = 256;
        v18 = 1024;
    } else if (rate_code == 2) {
        v3 = 512;
        v18 = 512;
    } else {
        // code 0 and 3 both take this path in the original decompilation.
        v3 = 171;
        v18 = 1536;
    }

    std::uint32_t result = val;
    const std::uint32_t v5 = (val >> 16) & 0xFFFFu;

    auto lab19 = [&]() -> std::uint32_t {
        if (result == 512u) {
            result = 0x7FFFu;
        } else {
            result = static_cast<std::uint32_t>(result << 6);
        }
        return result;
    };
    auto lab21 = [&]() -> std::uint32_t {
        result = static_cast<std::uint32_t>(result << 6);
        return result;
    };
    auto lab61 = [&]() -> std::uint32_t {
        std::uint16_t v15;
        if (static_cast<std::uint16_t>(result) == 512u) {
            v15 = 0x7FFFu;
        } else {
            v15 = static_cast<std::uint16_t>(
                static_cast<std::uint16_t>(result) << 6);
        }
        const std::uint32_t v17 =
            static_cast<std::uint16_t>(0x7FFFu - v15);
        return static_cast<std::uint32_t>(v15) | (v17 << 16);
    };
    auto lab74 = [&]() -> std::uint32_t {
        const std::uint32_t v16 =
            static_cast<std::uint32_t>(
                (v3 * static_cast<std::uint32_t>(
                          static_cast<std::uint16_t>(result))) >> 7);
        const std::uint32_t shift = (24u - v5) & 31u;
        result = static_cast<std::uint32_t>((4u * v16) << shift);
        return result;
    };
    auto lab87 = [&]() -> std::uint32_t {
        // 2151C: imul eax,[ebp-4]; shl eax,1; sar eax,9; neg eax
        std::int32_t v = static_cast<std::int32_t>(
            result * static_cast<std::uint32_t>(v18));
        v = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(v) << 1);
        v >>= 9;
        result = static_cast<std::uint32_t>(-v);
        return result;
    };
    auto lab25 = [&]() -> std::uint32_t {
        // 2131E: imul eax,[ebp-4]; sar eax,8; and eax,0xFFFFFFFE; neg eax
        std::int32_t v = static_cast<std::int32_t>(
            result * static_cast<std::uint32_t>(v18));
        v >>= 8;
        const std::uint32_t masked =
            static_cast<std::uint32_t>(v) & 0xFFFFFFFEu;
        result = static_cast<std::uint32_t>(-static_cast<std::int32_t>(masked));
        return result;
    };

    // LABEL_39: family/type-specific path reached by parameters outside the
    // special-cased ID sets.
    auto label39 = [&]() -> std::uint32_t {
        if (family == 3) {
            if (var_index != 0 && ((var_index >= 1 && var_index <= 8) ||
                                   (var_index > 9 && var_index <= 12))) {
                switch (a1) {
                    case 0x8F: case 0x90: case 0x91: case 0x92: case 0x93:
                    case 0x9C: case 0x9D: case 0x9E: case 0x9F: case 0xA0:
                        return lab21();
                    case 0xA2: case 0xA4: case 0xB0: case 0xB2:
                        result = static_cast<std::uint32_t>(result * 2u);
                        return result;
                    case 0xBC:
                        return lab61();
                    default:
                        return result;
                }
            }
            return result;
        }
        if (family == 2) {
            if (!(var_index >= 5 && var_index <= 8)) return result;
            if (a1 <= 0x87) {
                switch (a1) {
                    case 135: case 118: case 122: case 125: case 128:
                    case 131:
                        result = static_cast<std::uint32_t>(result >> 2);
                        return result;
                    default:
                        return result;
                }
            }
            if (a1 == 138 || a1 == 141 || a1 == 144) {
                result = static_cast<std::uint32_t>(result >> 2);
                return result;
            }
            if (a1 == 188) return lab61();
            return result;
        }
        if (family != 0) return result;

        // family == 0: variation-index based parameter remapping.
        auto label72 = [&]() -> std::uint32_t {
            switch (a1) {
                case 0x75: case 0x85: case 0x95: return lab87();
                case 0x77: return lab74();
                case 0x79: case 0x88: case 0xAA: case 0xAB: case 0xAF:
                case 0xB2: case 0xB4: case 0xB5: case 0xB8: case 0xB9:
                case 0xBB:
                    return lab19();
                case 0xBC: return lab61();
                default: return result;
            }
        };

        if (var_index > 0x11) {
            if (var_index != 19) {
                if (var_index <= 0x13 || var_index > 0x16) return result;
                return label72();
            }
            // var_index == 19 falls through to the shared switch below.
        } else if (var_index < 0x0A && var_index != 1) {
            if (var_index <= 1 || var_index > 9) return result;
            return label72();
        }

        switch (a1) {
            case 0x6D: case 0x70:
                result = static_cast<std::uint32_t>(result >> 2);
                return lab19();
            case 0x6E: case 0x6F: case 0x74: case 0x79: case 0x7A:
            case 0x84: case 0x88: case 0x89: case 0x8D: case 0x8E:
                return lab21();
            case 0x71: case 0x72: case 0x7B: case 0x7C: case 0x8A:
            case 0x8B: case 0x8F: case 0x90: {
                std::uint32_t v16 =
                    (static_cast<std::uint32_t>(v3) *
                     static_cast<std::uint32_t>(
                         static_cast<std::uint16_t>(result))) >> 7;
                std::uint32_t v5m = v5;
                std::uint16_t v15 = 0;
                if (static_cast<std::uint16_t>(v5) != 0) {
                    v5m = (v5m - 2u) & 0xFFFFu;
                    while ((v16 & 0xFFFFFF80u) != 0 &&
                           static_cast<std::uint16_t>(v5m) != 0) {
                        v5m = (v5m - 1u) & 0xFFFFu;
                        v16 >>= 1;
                    }
                    if (v16 < 127u) {
                        v15 = static_cast<std::uint16_t>(v16 << 8);
                        return static_cast<std::uint32_t>(v15) |
                               (v5m << 16);
                    }
                } else {
                    v16 *= 4u;
                    if (v16 <= 127u) {
                        v15 = static_cast<std::uint16_t>(v16 << 8);
                        return static_cast<std::uint32_t>(v15);
                    }
                }
                v16 = (v16 & ~0xFFu) | 127u;
                v15 = static_cast<std::uint16_t>(v16 << 8);
                return static_cast<std::uint32_t>(v15) | (v5m << 16);
            }
            case 0x73: case 0x7D: case 0x8C: case 0x91:
                result = static_cast<std::uint32_t>(result << 14);
                return result;
            case 0x75: case 0x76: case 0x85: case 0x86: case 0x95:
            case 0x96: case 0xA5:
                return lab87();
            case 0x77:
                return lab74();
            case 0x83: case 0x94: case 0xA4: case 0xAA: case 0xAB:
            case 0xAC: case 0xAD: case 0xAE: case 0xAF: case 0xB2:
            case 0xB3: case 0xB4: case 0xB5: case 0xB6: case 0xB7:
            case 0xB8: case 0xB9: case 0xBA: case 0xBB:
                return lab19();
            case 0xBC:
                return lab61();
            default:
                return result;
        }
    };

    if (a1 > 0x42u) {
        if (a1 <= 0x54u) {
            if (a1 != 84 && a1 != 70 && a1 != 72) {
                if (a1 <= 0x4Eu) return label39();
                if (a1 <= 0x50u) return lab19();
                if (a1 != 82) return label39();
                // a1 == 82
            }
            result = static_cast<std::uint32_t>(result * 2u);
            return result;
        }
        if (a1 == 87) return lab61();
        if (a1 <= 0x5Fu) return label39();
        if (a1 <= 0x61u) return lab19();
        if (a1 <= 0x68u) return label39();
        if (a1 <= 0x6Au) return lab19();
        return label39();
    }

    if (a1 == 66) return lab19();
    if (a1 <= 0x25u) {
        if (a1 == 37) return lab19();
        if (a1 == 9) return lab74();
        if (a1 != 11) {
            if (a1 != 26) {
                if (a1 <= 0x1Au) return label39();
                if (a1 <= 0x24u) return lab19();
                return label39();
            }
            return lab25();
        }
        return lab61();
    }
    if (a1 == 40) return lab25();
    if (a1 != 52) {
        if (a1 != 55) return label39();
        return lab25();
    }
    return lab19();
}

// ---------------------------------------------------------------------------
// Driver qword coefficient writers (sub_25A0F / sub_25BCC / sub_26136).
// ---------------------------------------------------------------------------

void qword_writer_25A0F(Mode2Coefficients& c, std::uint32_t w,
                        std::uint32_t id) {
    const std::uint16_t lo = static_cast<std::uint16_t>(w);
    switch (id) {
        case 1: c.set_dword(0xCC37C, lo); break;
        case 2: c.set_word(0xCC3A4, lo); c.set_word(0xCC3A0, lo); break;
        case 3: c.set_word(0xCC3AC, lo); c.set_word(0xCC3A8, lo); break;
        case 4: c.set_word(0xCC39C, lo); c.set_word(0xCC398, lo); break;
        case 5: c.set_word(0xCC3A6, lo); c.set_word(0xCC3A2, lo); break;
        case 6: c.set_word(0xCC3AE, lo); c.set_word(0xCC3AA, lo); break;
        case 7: c.set_word(0xCC39E, lo); c.set_word(0xCC39A, lo); break;
        case 0x0D: c.set_dword(0xCC3B4, lo); break;
        case 0x0E: c.set_word(0xCC3BE, lo); c.set_word(0xCC3BA, lo); break;
        case 0x0F: c.set_word(0xCC3C6, lo); c.set_word(0xCC3C2, lo); break;
        case 0x11:
            c.set_dword(0xCC384, lo);
            c.set_dword(0xCC380, lo);
            break;
        case 0x12: c.set_word(0xCC38C, lo); c.set_word(0xCC388, lo); break;
        case 0x13: c.set_word(0xCC38E, lo); c.set_word(0xCC38A, lo); break;
        case 0x14: c.set_word(0xCC394, lo); c.set_word(0xCC390, lo); break;
        case 0x15: c.set_word(0xCC396, lo); c.set_word(0xCC392, lo); break;
        case 0x16: c.set_dword(0xCC3B0, lo); break;
        case 0x17: c.set_word(0xCC3BC, lo); c.set_word(0xCC3B8, lo); break;
        case 0x18: c.set_word(0xCC3C4, lo); c.set_word(0xCC3C0, lo); break;
        case 0xBE: c.set_dword(0xCC378, lo); break;
        default: break;
    }
}

void fill_qword_words(Mode2Coefficients& c, std::uint32_t addr,
                      std::uint16_t w) {
    for (int i = 0; i < 4; ++i) c.set_word(addr + 2u * i, w);
}

void qword_writer_25BCC(Mode2Coefficients& c, std::uint32_t w,
                        std::uint32_t id) {
    const std::uint16_t lo = static_cast<std::uint16_t>(w);
    const std::uint16_t hi = static_cast<std::uint16_t>(w >> 16);
    if (id > 0x3B) {
        if (id <= 0x5D) {
            switch (id) {
                case 'E': c.set_word(0xCC4AE, lo); c.set_word(0xCC4AA, lo); break;
                case 'F': c.set_word(0xCC4AC, lo); c.set_word(0xCC4A8, lo); break;
                case 'G': c.set_word(0xCC4B6, lo); c.set_word(0xCC4B2, lo); break;
                case 'H': c.set_word(0xCC4B4, lo); c.set_word(0xCC4B0, lo); break;
                case 'Q': c.set_word(0xCC4BE, lo); c.set_word(0xCC4BA, lo); break;
                case 'R': c.set_word(0xCC4BC, lo); c.set_word(0xCC4B8, lo); break;
                case 'S': c.set_word(0xCC4C6, lo); c.set_word(0xCC4C2, lo); break;
                case 'T': c.set_word(0xCC4C4, lo); c.set_word(0xCC4C0, lo); break;
                case 'Y': c.set_word(0xCC41C, lo); c.set_word(0xCC418, lo); break;
                case 'Z': c.set_word(0xCC41E, lo); c.set_word(0xCC41A, lo); break;
                case '[':
                    c.set_dword(0xCC424, lo);
                    c.set_dword(0xCC420, lo);
                    break;
                case '\\': c.set_word(0xCC42C, lo); c.set_word(0xCC428, lo); break;
                case ']': c.set_word(0xCC42E, lo); c.set_word(0xCC42A, lo); break;
                default: return;
            }
            return;
        }
        switch (id) {
            case '^':
                c.set_dword(0xCC434, lo);
                c.set_dword(0xCC430, lo);
                break;
            case '_': c.set_word(0xCC4CE, lo); c.set_word(0xCC4CA, lo); break;
            case 'a': c.set_word(0xCC4CC, lo); c.set_word(0xCC4C8, lo); break;
            case 'b': c.set_word(0xCC43C, lo); c.set_word(0xCC438, lo); break;
            case 'c': c.set_word(0xCC43E, lo); c.set_word(0xCC43A, lo); break;
            case 'd':
                c.set_dword(0xCC444, lo);
                c.set_dword(0xCC440, lo);
                break;
            case 'e': c.set_word(0xCC44C, lo); c.set_word(0xCC448, lo); break;
            case 'f': c.set_word(0xCC44E, lo); c.set_word(0xCC44A, lo); break;
            case 'g':
                c.set_dword(0xCC454, lo);
                c.set_dword(0xCC450, lo);
                break;
            case 'h': c.set_word(0xCC4D6, lo); c.set_word(0xCC4D2, lo); break;
            case 'j': c.set_word(0xCC4D4, lo); c.set_word(0xCC4D0, lo); break;
            default: break;
        }
        return;
    }
    if (id == 59) {
        c.set_word(0xCC414, lo);
        c.set_word(0xCC410, lo);
        return;
    }
    if (id <= 0x2A) {
        switch (id) {
            case 0x0B:
                c.set_word(0xCC4DE, lo);
                c.set_dword(0xCC4DA, 0);
                c.set_word(0xCC4D8, 0);
                c.set_dword(0xCC4E2, 0);
                c.set_word(0xCC4E0, 0);
                c.set_word(0xCC4E6, hi);
                break;
            case 0x1B: fill_qword_words(c, 0xCC458, lo); break;
            case 0x1C: fill_qword_words(c, 0xCC468, lo); break;
            case 0x1D: fill_qword_words(c, 0xCC478, lo); break;
            case 0x1E: fill_qword_words(c, 0xCC488, lo); break;
            case 0x1F: fill_qword_words(c, 0xCC498, lo); break;
            case 0x20: fill_qword_words(c, 0xCC460, lo); break;
            case 0x21: fill_qword_words(c, 0xCC470, lo); break;
            case 0x22: fill_qword_words(c, 0xCC480, lo); break;
            case 0x23: fill_qword_words(c, 0xCC490, lo); break;
            case 0x24: fill_qword_words(c, 0xCC4A0, lo); break;
            case 0x29: c.set_word(0xCC3FE, lo); c.set_word(0xCC3FA, lo); break;
            case 0x2A: c.set_word(0xCC3FC, lo); c.set_word(0xCC3F8, lo); break;
            default: break;
        }
        return;
    }
    switch (id) {
        case 0x2B: c.set_word(0xCC406, lo); c.set_word(0xCC402, lo); break;
        case 0x2C: c.set_word(0xCC404, lo); c.set_word(0xCC400, lo); break;
        case 0x2D: c.set_word(0xCC3D4, lo); c.set_word(0xCC3D0, lo); break;
        case 0x2E: c.set_word(0xCC3D6, lo); c.set_word(0xCC3D2, lo); break;
        case 0x2F:
            c.set_dword(0xCC3DC, lo);
            c.set_dword(0xCC3D8, lo);
            break;
        case 0x30: c.set_word(0xCC3E4, lo); c.set_word(0xCC3E0, lo); break;
        case 0x31: c.set_word(0xCC3E6, lo); c.set_word(0xCC3E2, lo); break;
        case 0x32:
            c.set_dword(0xCC3EC, lo);
            c.set_dword(0xCC3E8, lo);
            break;
        case 0x33:
            c.set_dword(0xCC3F4, lo);
            c.set_dword(0xCC3F0, lo);
            break;
        case 0x38: c.set_word(0xCC40E, lo); c.set_word(0xCC40A, lo); break;
        case 0x39: c.set_word(0xCC40C, lo); c.set_word(0xCC408, lo); break;
        case 0x3A: c.set_word(0xCC416, lo); c.set_word(0xCC412, lo); break;
        default: break;
    }
}

void qword_writer_26136(Mode2Coefficients& c, std::uint32_t id,
                        std::uint32_t w) {
    const std::uint16_t lo = static_cast<std::uint16_t>(w);
    const std::uint16_t hi = static_cast<std::uint16_t>(w >> 16);
    switch (id) {
        case 9: c.set_qword(0xCC510, w); break;
        case 0x1A: c.set_word(0xCC522, lo); break;
        case 0x25: c.set_dword(0xCC518, lo); break;
        case 0x28: c.set_word(0xCC520, lo); break;
        case 0x34:
            c.set_word(0xCC51E, lo);
            c.set_word(0xCC51C, lo);
            break;
        case 0x37:
            c.set_word(0xCC524, lo);
            c.set_word(0xCC526, lo);
            break;
        case 0x3C: c.set_word(0xCC4EC, lo); break;
        case 0x3D: c.set_word(0xCC4EE, lo); break;
        case 0x3E: c.set_dword(0xCC4F4, lo); break;
        case 0x3F:
            c.set_word(0xCC506, lo);
            c.set_word(0xCC4FC, lo);
            break;
        case 0x40:
            c.set_word(0xCC504, lo);
            c.set_word(0xCC4FE, lo);
            break;
        case 0x41: c.set_dword(0xCC50C, lo); break;
        case 0x42: fill_qword_words(c, 0xCC530, lo); break;
        case 0x49: c.set_word(0xCC4E8, lo); break;
        case 0x4A: c.set_word(0xCC4EA, lo); break;
        case 0x4B: c.set_dword(0xCC4F0, lo); break;
        case 0x4C:
            c.set_word(0xCC502, lo);
            c.set_word(0xCC4F8, lo);
            break;
        case 0x4D:
            c.set_word(0xCC500, lo);
            c.set_word(0xCC4FA, lo);
            break;
        case 0x4E: c.set_dword(0xCC508, lo); break;
        case 0x4F: fill_qword_words(c, 0xCC550, lo); break;
        case 0x50: fill_qword_words(c, 0xCC558, lo); break;
        case 0x57:
            c.set_dword(0xCC57A, 0);
            c.set_word(0xCC578, 0);
            c.set_dword(0xCC582, 0);
            c.set_word(0xCC580, 0);
            c.set_word(0xCC586, hi);
            c.set_word(0xCC57E, lo);
            break;
        case 0x60: fill_qword_words(c, 0xCC568, lo); break;
        case 0x61: fill_qword_words(c, 0xCC570, lo); break;
        case 0x69: fill_qword_words(c, 0xCC540, lo); break;
        case 0x6A: fill_qword_words(c, 0xCC548, lo); break;
        default: break;
    }
}

// sub_27A80: dispatch converted values to the three qword writers.
void apply_27A80(Mode2Coefficients& c, std::uint16_t id, std::uint32_t w) {
    qword_writer_25A0F(c, w, id);
    qword_writer_25BCC(c, w, id);
    qword_writer_26136(c, id, w);
    // Variation-family 0/2/3 ids >= 0x6D are not handled by the three main
    // writers; sub_27A80 falls through to the secondary setup tables.
    apply_secondary_27A80(c, id, w);
}

// sub_21655: conversion pipeline invoked by sub_282F6.
void apply_21655(Mode2Coefficients& c, std::uint16_t id, std::uint16_t word) {
    const int family = c.variation_family;
    std::int8_t conv =
        table_i8(0x4CBC0u + 192u * static_cast<std::uint32_t>(family) + id);
    bool special = false;
    if (id == 26 || id == 40 || id == 55) {
        conv = 3;
    } else if (family == 0 && id >= 0x75u &&
               (id <= 0x76u ||
                (id > 0x84u &&
                 (id <= 0x86u ||
                  (id > 0x94u && (id <= 0x96u || id == 165)))))) {
        conv = 3;
        special = true;
    }
    if (conv == -1 && !special) return;
    std::uint32_t val = convert_21221(word, conv);
    val = convert_21279(id, val, c.sample_rate_code, c.variation_family,
                        c.variation_index);
    apply_27A80(c, id, val);
}

// The three scalar fixed-point multiply idioms used by the chain wrappers.
inline M64 mm_mul_qword_fixed(M64 x, M64 coeff) {
    const M64 lo = mm_pmullw(x, coeff);
    const M64 hi = mm_pmulhw(x, coeff);
    return mm_packssdw(mm_psradi(mm_punpcklwd(lo, hi), 9),
                       mm_psradi(mm_punpckhwd(lo, hi), 9));
}

// Shared by sub_2F60A/sub_2F78A: scale by a qword coefficient and collapse
// the two stereo lanes into one mono lane when adding to slice 1.
inline M64 mm_add_collapsed_scaled(M64 dst, M64 src, M64 coeff) {
    const M64 v = mm_mul_qword_fixed(src, coeff);
    const M64 mask = mm_psrldi(~static_cast<M64>(0), 16);
    return mm_paddsw(mm_paddsw(mm_pand(v, mask), dst),
                     mm_psrldi(v, 16));
}

inline std::uint8_t* slice_ptr(std::int16_t* slices, int index) {
    return reinterpret_cast<std::uint8_t*>(slices) +
           static_cast<std::size_t>(index) * 0x2000u;
}

bool slice_silent(const std::uint8_t* slice, int frames) {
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

// Scalars sub_2F40D/sub_2F469/sub_2F4C5: per-qword fixed multiply by a qword
// coefficient copied directly from CC380/CC3A0/CC398.
void scale_slice_qword(std::uint8_t* slice, int frames, M64 coeff) {
    if (frames <= 0) return;
    int remaining = frames;
    std::uint8_t* p = slice;
    for (;;) {
        const M64 x = load_le64(p);
        store_le64(p, mm_mul_qword_fixed(x, coeff));
        p += 8;
        const bool done = remaining <= 2;
        remaining -= 2;
        if (done) break;
    }
}

// sub_2F3B1: slice 0 dry scaling with the scalar coefficient derived from
// pmaddwd(CC378, CC3B0) >> 9.
void scale_slice0(const Mode2Coefficients& c, std::uint8_t* slice,
                  int frames) {
    if (frames <= 0) return;
    const M64 v5 = mm_psradi(mm_pmaddwd(c.qword(0xCC378), c.qword(0xCC3B0)), 9);
    const M64 coeff = mm_packssdw(v5, v5);
    scale_slice_qword(slice, frames, coeff);
}

// sub_2F521 reverb mix wrapper.
void mix_reverb(Mode2ChainState& state, std::int16_t* slices, int frames) {
    const Mode2Coefficients& c = state.coeff;
    const std::uint32_t mask = c.disable_mask;
    if ((mask & 1u) != 0) return;
    std::uint8_t* s0 = slice_ptr(slices, 0);
    std::uint8_t* s1 = slice_ptr(slices, 1);

    if (state.reverb.active) {
        // dword_57330: if the previous output was silent, stay gated until a
        // nonzero input chunk arrives. The gate is cleared only when the
        // kernel is actually invoked.
        if (slice_silent(s1, frames)) return;
        state.reverb.active = false;
    }

    state.reverb.render_kernel(slices, frames);

    if (slice_silent(s1, frames)) state.reverb.active = true;

    if ((mask & 0x10u) == 0) {
        int remaining = frames;
        std::uint8_t* d = s0;
        std::uint8_t* r = s1;
        for (;;) {
            const M64 a = load_le64(r);
            const M64 b = load_le64(d);
            store_le64(d, mm_paddsw(a, b));
            d += 8;
            r += 8;
            const bool done = remaining <= 2;
            remaining -= 2;
            if (done) break;
        }
    }
}

// sub_2F60A chorus mix wrapper.
void mix_chorus(Mode2ChainState& state, std::int16_t* slices, int frames) {
    const Mode2Coefficients& c = state.coeff;
    const std::uint32_t mask = c.disable_mask;
    if ((mask & 2u) != 0) return;
    std::uint8_t* s0 = slice_ptr(slices, 0);
    std::uint8_t* s1 = slice_ptr(slices, 1);
    std::uint8_t* s2 = slice_ptr(slices, 2);

    if (state.chorus_gate) {
        if (slice_silent(s2, frames)) return;
        state.chorus_gate = false;
    }

    if (state.chorus_kernel != nullptr) {
        state.chorus_kernel(slices, frames, state.chorus_context);
    }
    if (slice_silent(s2, frames)) state.chorus_gate = true;

    if ((mask & 0x80u) == 0) {
        const M64 coeff = c.qword(0xCC388);
        int remaining = frames;
        std::uint8_t* r = s2;
        std::uint8_t* d = s1;
        for (;;) {
            store_le64(d, mm_add_collapsed_scaled(load_le64(d), load_le64(r),
                                                  coeff));
            d += 8;
            r += 8;
            const bool done = remaining <= 2;
            remaining -= 2;
            if (done) break;
        }
    }
    if ((mask & 0x20u) == 0) {
        const M64 coeff = c.qword(0xCC3B8);
        int remaining = frames;
        std::uint8_t* r = s2;
        std::uint8_t* d = s0;
        for (;;) {
            const M64 v = mm_mul_qword_fixed(load_le64(r), coeff);
            store_le64(d, mm_paddsw(v, load_le64(d)));
            d += 8;
            r += 8;
            const bool done = remaining <= 2;
            remaining -= 2;
            if (done) break;
        }
    }
}

// sub_2F78A variation mix wrapper.
void mix_variation(Mode2ChainState& state, std::int16_t* slices, int frames) {
    const Mode2Coefficients& c = state.coeff;
    const std::uint32_t mask = c.disable_mask;
    if ((mask & 4u) != 0) return;
    std::uint8_t* s0 = slice_ptr(slices, 0);
    std::uint8_t* s1 = slice_ptr(slices, 1);
    std::uint8_t* s2 = slice_ptr(slices, 2);
    std::uint8_t* s3 = slice_ptr(slices, 3);

    if (state.variation_gate) {
        if (slice_silent(s3, frames)) return;
        state.variation_gate = false;
    }

    if (state.variation_kernel != nullptr) {
        state.variation_kernel(slices, frames, state.variation_context);
    }
    if (slice_silent(s3, frames)) state.variation_gate = true;

    if ((mask & 0x200u) == 0) {
        const M64 coeff = c.qword(0xCC3A8);
        int remaining = frames;
        std::uint8_t* r = s3;
        std::uint8_t* d = s2;
        for (;;) {
            const M64 v = mm_mul_qword_fixed(load_le64(r), coeff);
            store_le64(d, mm_paddsw(v, load_le64(d)));
            d += 8;
            r += 8;
            const bool done = remaining <= 2;
            remaining -= 2;
            if (done) break;
        }
    }
    if ((mask & 0x100u) == 0) {
        const M64 coeff = c.qword(0xCC390);
        int remaining = frames;
        std::uint8_t* r = s3;
        std::uint8_t* d = s1;
        for (;;) {
            store_le64(d, mm_add_collapsed_scaled(load_le64(d), load_le64(r),
                                                  coeff));
            d += 8;
            r += 8;
            const bool done = remaining <= 2;
            remaining -= 2;
            if (done) break;
        }
    }
    if ((mask & 0x40u) == 0) {
        const M64 coeff = c.qword(0xCC3C0);
        int remaining = frames;
        std::uint8_t* r = s3;
        std::uint8_t* d = s0;
        for (;;) {
            const M64 v = mm_mul_qword_fixed(load_le64(r), coeff);
            store_le64(d, mm_paddsw(v, load_le64(d)));
            d += 8;
            r += 8;
            const bool done = remaining <= 2;
            remaining -= 2;
            if (done) break;
        }
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// Mode2Coefficients accessors
// ---------------------------------------------------------------------------

std::uint16_t Mode2Coefficients::word(std::uint32_t addr) const {
    const std::uint32_t off = addr - kGlobalsBase;
    std::uint16_t v = 0;
    if (off + 2 <= globals.size()) {
        v = static_cast<std::uint16_t>(globals[off]) |
            (static_cast<std::uint16_t>(globals[off + 1]) << 8);
    }
    return v;
}
std::uint32_t Mode2Coefficients::dword(std::uint32_t addr) const {
    return static_cast<std::uint32_t>(word(addr)) |
           (static_cast<std::uint32_t>(word(addr + 2)) << 16);
}
std::uint64_t Mode2Coefficients::qword(std::uint32_t addr) const {
    return static_cast<std::uint64_t>(dword(addr)) |
           (static_cast<std::uint64_t>(dword(addr + 4)) << 32);
}
void Mode2Coefficients::set_word(std::uint32_t addr, std::uint16_t v) {
    const std::uint32_t off = addr - kGlobalsBase;
    if (off + 2 <= globals.size()) {
        globals[off] = static_cast<std::uint8_t>(v);
        globals[off + 1] = static_cast<std::uint8_t>(v >> 8);
    }
}
void Mode2Coefficients::set_dword(std::uint32_t addr, std::uint32_t v) {
    set_word(addr, static_cast<std::uint16_t>(v));
    set_word(addr + 2, static_cast<std::uint16_t>(v >> 16));
}
void Mode2Coefficients::set_qword(std::uint32_t addr, std::uint64_t v) {
    set_dword(addr, static_cast<std::uint32_t>(v));
    set_dword(addr + 4, static_cast<std::uint32_t>(v >> 32));
}

// ---------------------------------------------------------------------------
// Mode-2 runtime state globals (CC750..CC877).
// ---------------------------------------------------------------------------

std::uint16_t Mode2RuntimeState::word(std::uint32_t addr) const {
    if (addr < kStateBase) return 0;
    const std::uint32_t off = addr - kStateBase;
    if (off + 2 > state.size()) return 0;
    return static_cast<std::uint16_t>(state[off]) |
           (static_cast<std::uint16_t>(state[off + 1]) << 8);
}
std::uint32_t Mode2RuntimeState::dword(std::uint32_t addr) const {
    return static_cast<std::uint32_t>(word(addr)) |
           (static_cast<std::uint32_t>(word(addr + 2)) << 16);
}
std::uint64_t Mode2RuntimeState::qword(std::uint32_t addr) const {
    return static_cast<std::uint64_t>(dword(addr)) |
           (static_cast<std::uint64_t>(dword(addr + 4)) << 32);
}
std::int32_t Mode2RuntimeState::sword(std::uint32_t addr) const {
    return static_cast<std::int16_t>(word(addr));
}
float Mode2RuntimeState::f32(std::uint32_t addr) const {
    const std::uint32_t bits = dword(addr);
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}
void Mode2RuntimeState::set_word(std::uint32_t addr, std::uint16_t v) {
    if (addr < kStateBase) return;
    const std::uint32_t off = addr - kStateBase;
    if (off + 2 > state.size()) return;
    state[off] = static_cast<std::uint8_t>(v);
    state[off + 1] = static_cast<std::uint8_t>(v >> 8);
}
void Mode2RuntimeState::set_dword(std::uint32_t addr, std::uint32_t v) {
    set_word(addr, static_cast<std::uint16_t>(v));
    set_word(addr + 2, static_cast<std::uint16_t>(v >> 16));
}
void Mode2RuntimeState::set_qword(std::uint32_t addr, std::uint64_t v) {
    set_dword(addr, static_cast<std::uint32_t>(v));
    set_dword(addr + 4, static_cast<std::uint32_t>(v >> 32));
}
void Mode2RuntimeState::set_f32(std::uint32_t addr, float v) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &v, sizeof(bits));
    set_dword(addr, bits);
}
void Mode2RuntimeState::reset() {
    state.fill(0);
    if (chorus_ring.size() != kChorusRingBytes) {
        chorus_ring.assign(kChorusRingBytes, 0);
    } else {
        std::fill(chorus_ring.begin(), chorus_ring.end(), 0);
    }
    if (variation_ring.size() != kVariationRingBytes) {
        variation_ring.assign(kVariationRingBytes, 0);
    } else {
        std::fill(variation_ring.begin(), variation_ring.end(), 0);
    }
    convert.fill(0.0f);
}

// ---------------------------------------------------------------------------
// Coefficient seeding
// ---------------------------------------------------------------------------

void seed_coefficients(Mode2Coefficients& dst, const Mode2SeedWords& seed) {
    dst = Mode2Coefficients{};
    dst.variation_family = seed.variation_family;
    dst.variation_index = seed.variation_index;
    dst.reverb_type = seed.reverb_type;
    dst.chorus_type = seed.chorus_type;
    dst.sample_rate_code = seed.sample_rate_code;
    // dword_CBEB8 is populated by sub_20CF3 (sub_28320) from the template
    // second words.  The caller provides the already-applied table in cba90.
    for (int id = 0; id < 256; ++id) {
        dst.tap[static_cast<std::size_t>(id)] = seed.cba90[id];
    }
    // Template second words are loaded through sub_28320 -> sub_211F9 ->
    // sub_259AC before the main template words are applied.
    const std::uint8_t final_family = dst.variation_family;
    const std::uint8_t final_index = dst.variation_index;
    for (int id = 0; id < 256; ++id) {
        const auto uid = static_cast<std::uint16_t>(id);
        if (secondary_tap_id_valid(dst, uid)) {
            apply_secondary_tap(dst, uid, seed.cba90[id]);
        }
    }
    dst.variation_family = final_family;
    dst.variation_index = final_index;
    for (int id = 0; id < 256; ++id) {
        if (seed.applied_cb910[id] == 0) continue;
        // Replay each sub_282F6 event with the variation family/index that
        // was active when it occurred.  The startup template load applies
        // some ids while variation_index is still zero; those conversions do
        // not run the variation-index-specific secondary writers.
        dst.variation_family = seed.applied_family[id];
        dst.variation_index = seed.applied_index[id];
        apply_word(dst, static_cast<std::uint16_t>(id), seed.cb910[id]);
    }
    dst.variation_family = final_family;
    dst.variation_index = final_index;
}

void apply_word(Mode2Coefficients& dst, std::uint16_t id, std::uint16_t word) {
    apply_21655(dst, id, word);
}

bool seed_from_driver(Mode2Coefficients& dst, const EffectDriver& driver,
                      const std::array<std::uint8_t, 256>* applied_override) {
    if (applied_override == nullptr && !driver.effect_events().empty()) {
        // Replay the exact chronological template/second-word sequence.  The
        // mode-2 secondary writers modify shared scratch tables, so replaying
        // only the final per-id words loses intermediate type-change state.
        Mode2Coefficients coeff;
        coeff.variation_family = driver.variation_family();
        coeff.variation_index = driver.variation_index();
        coeff.reverb_type = driver.reverb_type();
        coeff.chorus_type = driver.chorus_type();
        coeff.sample_rate_code =
            static_cast<std::uint8_t>(driver.sample_rate_code());
        for (int id = 0; id < 256; ++id) {
            const std::uint32_t tap =
                static_cast<std::uint32_t>(
                    driver.read_i32(0xCBEB8u + 4u * static_cast<std::uint32_t>(id))) &
                0xFFFFu;
            coeff.tap[static_cast<std::size_t>(id)] = tap;
        }
        const std::uint8_t final_family = coeff.variation_family;
        const std::uint8_t final_index = coeff.variation_index;
        for (const EffectDriver::EffectWordEvent& ev : driver.effect_events()) {
            coeff.variation_family = ev.family;
            coeff.variation_index = ev.index;
            if (ev.kind == 0) {
                apply_21655(coeff, ev.id, ev.word);
            } else if (ev.kind == 1) {
                if (secondary_tap_id_valid(coeff, ev.id)) {
                    apply_secondary_tap(coeff, ev.id, ev.word);
                }
            }
        }
        coeff.variation_family = final_family;
        coeff.variation_index = final_index;
        coeff.disable_mask =
            static_cast<std::uint32_t>(driver.read_i32(0xCBBA4) & 0xFFFFFFFFu);
        dst = coeff;
        return true;
    }
    Mode2SeedWords seed;
    seed.reverb_type = driver.reverb_type();
    seed.chorus_type = driver.chorus_type();
    seed.variation_family = driver.variation_family();
    seed.variation_index = driver.variation_index();
    seed.sample_rate_code = static_cast<std::uint8_t>(driver.sample_rate_code());
    for (int id = 0; id < 256; ++id) {
        // sub_282F6 stores the applied word in word_CEB58 and feeds that same
        // word to sub_21106/sub_21655.  word_CB910 can differ from the applied
        // word for the queued post-drain updates (ids 2/4/5/7/17), so use the
        // applied word as the conversion input.
        const std::uint16_t applied = driver.get_applied_word(id);
        seed.cb910[static_cast<std::size_t>(id)] = applied;
        const std::uint32_t tap =
            static_cast<std::uint32_t>(driver.read_i32(
                0xCBEB8u + 4u * static_cast<std::uint32_t>(id))) &
            0xFFFFu;
        seed.cba90[static_cast<std::size_t>(id)] =
            static_cast<std::uint16_t>(tap);
        seed.applied_family[static_cast<std::size_t>(id)] =
            driver.was_word_applied(id) ? driver.applied_family(id)
                                       : seed.variation_family;
        seed.applied_index[static_cast<std::size_t>(id)] =
            driver.was_word_applied(id) ? driver.applied_index(id)
                                       : seed.variation_index;
        if (applied_override != nullptr) {
            seed.applied_cb910[static_cast<std::size_t>(id)] =
                (*applied_override)[static_cast<std::size_t>(id)];
        } else {
            seed.applied_cb910[static_cast<std::size_t>(id)] =
                driver.was_word_applied(id) ? 1 : 0;
        }
    }
    seed_coefficients(dst, seed);
    dst.disable_mask = static_cast<std::uint32_t>(
        driver.read_i32(0xCBBA4) & 0xFFFFFFFFu);
    return true;
}

void default_hall1_seed_words(Mode2SeedWords& seed) {
    EffectDriver driver;  // reset(3) reproduces the XP startup state
    seed = Mode2SeedWords{};
    seed.reverb_type = 1;
    seed.chorus_type = 1;
    seed.variation_family = 0;
    seed.variation_index = 1;
    seed.sample_rate_code = 3;
    for (int id = 0; id < 256; ++id) {
        const std::uint16_t applied = driver.get_applied_word(id);
        seed.cb910[static_cast<std::size_t>(id)] = applied;
        seed.cba90[static_cast<std::size_t>(id)] =
            static_cast<std::uint16_t>(
                driver.read_i32(0xCBEB8u + 4u * static_cast<std::uint32_t>(id)) &
                0xFFFF);
        seed.applied_cb910[static_cast<std::size_t>(id)] =
            driver.was_word_applied(id) ? 1 : 0;
        seed.applied_family[static_cast<std::size_t>(id)] =
            driver.was_word_applied(id) ? driver.applied_family(id)
                                       : seed.variation_family;
        seed.applied_index[static_cast<std::size_t>(id)] =
            driver.was_word_applied(id) ? driver.applied_index(id)
                                       : seed.variation_index;
    }
    // The original driver has applied 0x3FC to ids 2, 4, 5, 7 and 17 by the
    // time the first render block drains (sub_208AF subcmd 20).  The native
    // EffectDriver reset currently lacks those queued updates, so fill them
    // in with the post-drain values for the standalone default seed.
    for (int id : {2, 4, 5, 7, 17}) {
        seed.cb910[static_cast<std::size_t>(id)] = 0x3FC;
        seed.applied_cb910[static_cast<std::size_t>(id)] = 1;
        seed.applied_family[static_cast<std::size_t>(id)] =
            seed.variation_family;
        seed.applied_index[static_cast<std::size_t>(id)] =
            seed.variation_index;
    }
}

// ---------------------------------------------------------------------------
// Mode2ReverbState / sub_2B104
// ---------------------------------------------------------------------------

void Mode2ReverbState::reset_state() {
    ring.fill(0);
    cursor = 0;
    cc778 = 0;
    cc77c = 0;
    cc780 = 0;
    cc750 = 0;
    cc758 = 0;
    cc760 = 0;
    cc768 = 0;
    cc770 = 0;
    active = false;
}

void Mode2ReverbState::render_kernel(std::int16_t* slices, int frames) {
    if (frames <= 0) return;
    const Mode2Coefficients& c = coeff;
    std::uint8_t* base = reinterpret_cast<std::uint8_t*>(slices);
    std::uint8_t* v4 = base + 0x2000;  // slice 1

    std::int32_t v5 = cursor;
    auto tap = [&](int id) -> std::uint32_t {
        return static_cast<std::uint16_t>(
            c.tap[static_cast<std::size_t>(id)]);
    };
    auto ring_addr = [&](std::uint32_t word) -> std::uint32_t {
        return static_cast<std::uint32_t>(
            2u * ((static_cast<std::uint32_t>(v5) + word) & 0x7FFCu));
    };
    auto load_ring = [&](std::uint32_t word) -> M64 {
        return load_le64(ring.data() + ring_addr(word));
    };
    auto store_ring = [&](std::uint32_t word, M64 value) {
        store_le64(ring.data() + ring_addr(word), value);
    };

    const M64 cc3d0 = c.qword(0xCC3D0);
    const M64 cc3d8 = c.qword(0xCC3D8);
    const M64 cc3e0 = c.qword(0xCC3E0);
    const M64 cc3e8 = c.qword(0xCC3E8);
    const M64 cc3f0 = c.qword(0xCC3F0);
    const M64 cc3f8 = c.qword(0xCC3F8);
    const M64 cc400 = c.qword(0xCC400);
    const M64 cc408 = c.qword(0xCC408);
    const M64 cc410 = c.qword(0xCC410);
    const M64 cc418 = c.qword(0xCC418);
    const M64 cc420 = c.qword(0xCC420);
    const M64 cc428 = c.qword(0xCC428);
    const M64 cc430 = c.qword(0xCC430);
    const M64 cc438 = c.qword(0xCC438);
    const M64 cc440 = c.qword(0xCC440);
    const M64 cc448 = c.qword(0xCC448);
    const M64 cc450 = c.qword(0xCC450);
    const M64 cc458 = c.qword(0xCC458);
    const M64 cc460 = c.qword(0xCC460);
    const M64 cc468 = c.qword(0xCC468);
    const M64 cc470 = c.qword(0xCC470);
    const M64 cc478 = c.qword(0xCC478);
    const M64 cc480 = c.qword(0xCC480);
    const M64 cc488 = c.qword(0xCC488);
    const M64 cc490 = c.qword(0xCC490);
    const M64 cc498 = c.qword(0xCC498);
    const M64 cc4a0 = c.qword(0xCC4A0);
    const M64 cc4a8 = c.qword(0xCC4A8);
    const M64 cc4b0 = c.qword(0xCC4B0);
    const M64 cc4b8 = c.qword(0xCC4B8);
    const M64 cc4c0 = c.qword(0xCC4C0);
    const M64 cc4d8 = c.qword(0xCC4D8);
    const M64 cc4e0 = c.qword(0xCC4E0);

    int a2 = frames;
    while (a2 > 0) {
        const M64 in0 = load_le64(v4);
        const M64 in1 = load_le64(v4 + 8);
        const M64 v6 = in1;
        const M64 v7 = mm_punpckhwd(in0, v6);
        const M64 v8 = mm_punpcklwd(mm_punpcklwd(in0, v6), v7);
        const M64 v9 = mm_por(mm_cvtsi32_si64(cc778), mm_psllqi(v8, 16));
        cc778 = mm_cvtsi64_si32(mm_psrldi(v7, 16));
        const M64 v10 = mm_pmaddwd(v9, cc3d0);
        const M64 v11 = mm_pmaddwd(v8, cc3d0);
        const M64 v12 = mm_cvtsi32_si64(cc77c);
        const M64 v13 = mm_psradi(mm_paddd(mm_pmaddwd(v12, cc3d8), v10), 9);
        const M64 v14 = mm_packssdw(v13, v13);
        const M64 v15 = mm_psradi(mm_paddd(mm_pmaddwd(v14, cc3d8), v11), 9);
        const M64 v16 = mm_packssdw(v15, v15);
        const M64 v17 = mm_punpcklwd(v14, v16);
        const M64 v18 = mm_psrlqi(
            mm_psradi(mm_paddd(mm_pmaddwd(v16, cc3d8), v10), 9), 32);
        const M64 v19 = mm_packssdw(v18, v18);
        const M64 v20 = mm_psrlqi(
            mm_psradi(mm_paddd(mm_pmaddwd(v19, cc3d8), v11), 9), 32);
        const M64 v21 = mm_packssdw(v20, v20);
        const M64 v22 = mm_punpckldq(v17, mm_punpcklwd(v19, v21));
        cc77c = mm_cvtsi64_si32(mm_pand(
            mm_paddsw(v21, mm_psrlwi(v21, 15)), 0xFFFF0000FFFFULL));

        const M64 v23 =
            mm_pmaddwd(mm_por(v12, mm_psllqi(v22, 16)), cc3e0);
        const M64 v24 = mm_pmaddwd(v22, cc3e0);
        const M64 v25 = mm_psradi(
            mm_paddd(mm_pmaddwd(mm_cvtsi32_si64(cc780), cc3e8), v23), 9);
        const M64 v26 = mm_packssdw(v25, v25);
        const M64 v27 = mm_psradi(mm_paddd(mm_pmaddwd(v26, cc3e8), v24), 9);
        const M64 v28 = mm_packssdw(v27, v27);
        const M64 v29 = mm_punpcklwd(v26, v28);
        const M64 v30 = mm_psrlqi(
            mm_psradi(mm_paddd(mm_pmaddwd(v28, cc3e8), v23), 9), 32);
        const M64 v31 = mm_packssdw(v30, v30);
        const M64 v32 = mm_psrlqi(
            mm_psradi(mm_paddd(mm_pmaddwd(v31, cc3e8), v24), 9), 32);
        const M64 v33 = mm_packssdw(v32, v32);
        const M64 v34 = mm_punpckldq(v29, mm_punpcklwd(v31, v33));
        cc780 = mm_cvtsi64_si32(mm_pand(
            mm_paddsw(v33, mm_psrlwi(v33, 15)), 0xFFFF0000FFFFULL));

        const M64 v35 = load_ring(tap(8));
        const M64 v36 = mm_paddsw(
            mm_packssdw(
                mm_psradi(mm_pmaddwd(mm_punpcklwd(v35, v35), cc3f0), 9),
                mm_psradi(mm_pmaddwd(mm_punpckhwd(v35, v35), cc3f0), 9)),
            v34);
        store_ring(tap(17), mm_round_toward_zero(v36));

        const M64 v37 = load_ring(tap(11));
        const M64 v38 = v35;
        const M64 v39 = mm_punpcklwd(v35, v37);
        const M64 v40 = mm_punpckhwd(v38, v37);
        const M64 v41 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v39, cc3f8), 9),
            mm_psradi(mm_pmaddwd(v40, cc3f8), 9));
        const M64 v42 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v39, cc400), 9),
            mm_psradi(mm_pmaddwd(v40, cc400), 9));
        store_ring(tap(16), mm_round_toward_zero(v41));

        const M64 v43 = load_ring(tap(13));
        const M64 v44 = v42;
        const M64 v45 = mm_punpcklwd(v42, v43);
        const M64 v46 = mm_punpckhwd(v44, v43);
        const M64 v47 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v45, cc408), 9),
            mm_psradi(mm_pmaddwd(v46, cc408), 9));
        const M64 v48 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v45, cc410), 9),
            mm_psradi(mm_pmaddwd(v46, cc410), 9));
        store_ring(tap(21), mm_round_toward_zero(v47));

        const M64 v49 = mm_psrlqi(v48, 16);
        const M64 v50 = load_ring(tap(12));
        const M64 v51 = mm_psradi(
            mm_paddd(mm_pmaddwd(v48, cc420),
                     mm_pmaddwd(mm_por(mm_psllqi(v50, 16), cc758), cc418)),
            9);
        const M64 v52 = mm_psradi(
            mm_paddd(mm_pmaddwd(v49, cc420), mm_pmaddwd(v50, cc418)), 9);
        const M64 v53 =
            mm_punpcklwd(mm_packssdw(v51, v51), mm_packssdw(v52, v52));
        store_ring(tap(31), mm_round_toward_zero(v53));
        cc758 = mm_psrlqi(v50, 48);

        const M64 v54 = load_ring(tap(28));
        const M64 v55 = mm_psradi(
            mm_paddd(mm_pmaddwd(v48, cc430),
                     mm_pmaddwd(mm_por(mm_psllqi(v54, 16), cc760), cc428)),
            9);
        const M64 v56 = mm_psradi(
            mm_paddd(mm_pmaddwd(v49, cc430), mm_pmaddwd(v54, cc428)), 9);
        const M64 v57 =
            mm_punpcklwd(mm_packssdw(v55, v55), mm_packssdw(v56, v56));
        store_ring(tap(33), mm_round_toward_zero(v57));
        cc760 = mm_psrlqi(v54, 48);

        const M64 v58 = load_ring(tap(30));
        const M64 v59 = mm_psradi(
            mm_paddd(mm_pmaddwd(v48, cc440),
                     mm_pmaddwd(mm_por(mm_psllqi(v58, 16), cc768), cc438)),
            9);
        const M64 v60 = mm_psradi(
            mm_paddd(mm_pmaddwd(v49, cc440), mm_pmaddwd(v58, cc438)), 9);
        const M64 v61 =
            mm_punpcklwd(mm_packssdw(v59, v59), mm_packssdw(v60, v60));
        store_ring(tap(34), mm_round_toward_zero(v61));
        cc768 = mm_psrlqi(v58, 48);

        const M64 v62 = load_ring(tap(32));
        const M64 v63 = mm_psradi(
            mm_paddd(mm_pmaddwd(v48, cc450),
                     mm_pmaddwd(mm_por(mm_psllqi(v62, 16), cc770), cc448)),
            9);
        const M64 v64 = mm_psradi(
            mm_paddd(mm_pmaddwd(v49, cc450), mm_pmaddwd(v62, cc448)), 9);
        const M64 v65 =
            mm_punpcklwd(mm_packssdw(v63, v63), mm_packssdw(v64, v64));
        store_ring(tap(35), mm_round_toward_zero(v65));
        cc770 = mm_psrlqi(v62, 48);

        const M64 v66 = load_ring(tap(63));
        const M64 v67 = mm_pmulhw(v66, cc458);
        const M64 v68 = mm_paddsw(
            mm_paddsw(
                mm_paddsw(
                    mm_paddsw(mm_pmulhw(v66, cc460),
                              mm_pmulhw(load_ring(tap(4)), cc470)),
                    mm_pmulhw(load_ring(tap(5)), cc480)),
                mm_pmulhw(load_ring(tap(6)), cc490)),
            mm_pmulhw(load_ring(tap(7)), cc4a0));
        const M64 v69 = load_ring(tap(18));
        const M64 v70 = mm_paddsw(
            mm_paddsw(
                mm_paddsw(
                    mm_paddsw(v67, mm_pmulhw(load_ring(tap(0)), cc468)),
                    mm_pmulhw(load_ring(tap(1)), cc478)),
                mm_pmulhw(load_ring(tap(2)), cc488)),
            mm_pmulhw(load_ring(tap(3)), cc498));

        const M64 v71 = mm_punpcklwd(v70, v69);
        const M64 v72 = mm_punpckhwd(v70, v69);
        const M64 v73 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v71, cc4a8), 9),
            mm_psradi(mm_pmaddwd(v72, cc4a8), 9));
        const M64 v74 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v71, cc4b0), 9),
            mm_psradi(mm_pmaddwd(v72, cc4b0), 9));
        store_ring(tap(24), mm_round_toward_zero(v73));

        const M64 v75 = v74;
        const M64 v76 = load_ring(tap(23));
        const M64 v77 = mm_punpcklwd(v68, v76);
        const M64 v78 = mm_punpckhwd(v68, v76);
        const M64 v79 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v77, cc4b8), 9),
            mm_psradi(mm_pmaddwd(v78, cc4b8), 9));
        const M64 v80 = mm_packssdw(
            mm_psradi(mm_pmaddwd(v77, cc4c0), 9),
            mm_psradi(mm_pmaddwd(v78, cc4c0), 9));
        store_ring(tap(29), mm_round_toward_zero(v79));

        const M64 v81 = v75;
        const M64 v82 = mm_punpcklwd(v75, v80);
        const M64 v83 = mm_punpckhwd(v81, v80);
        const M64 v84 = cc750;
        const M64 v85 = mm_punpcklwd(v84, v84);
        const M64 v86 = mm_punpckhwd(v84, v84);
        store_le64(v4, mm_psllwi(mm_pmulhw(v82, v85), 1));
        store_le64(v4 + 8, mm_psllwi(mm_pmulhw(v83, v86), 1));

        const M64 v87 = mm_paddsw(
            mm_psllwi(mm_pmulhw(v86, cc4e0), 1), cc4d8);
        const M64 v88 = mm_paddsw(
            mm_psllwi(mm_pmulhw(v87, cc4e0), 1), cc4d8);
        const M64 v89 = mm_por(mm_psrlqi(v87, 16), v88);
        const M64 v90 = mm_paddsw(
            mm_psllwi(mm_pmulhw(v88, cc4e0), 1), cc4d8);
        cc750 = mm_por(
            mm_psrlqi(mm_por(mm_psrlqi(v89, 16), v90), 16),
            mm_paddsw(mm_psllwi(mm_pmulhw(v90, cc4e0), 1), cc4d8));

        v4 += 16;
        v5 -= 4;
        a2 -= 4;
    }
    cursor = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(v5) & 0x7FFCu);
}

// ---------------------------------------------------------------------------
// Mode2ChainState / sub_21153
// ---------------------------------------------------------------------------

void render_mode2_chain(Mode2ChainState& state, std::int16_t* slices,
                        int frames) {
    if (frames <= 0) return;
    const Mode2Coefficients& c = state.coeff;
    const std::uint32_t mask = c.disable_mask;
    std::uint8_t* s0 = slice_ptr(slices, 0);
    std::uint8_t* s1 = slice_ptr(slices, 1);
    std::uint8_t* s2 = slice_ptr(slices, 2);
    std::uint8_t* s3 = slice_ptr(slices, 3);

    // sub_2F3B1 dry slice scale.
    scale_slice0(c, s0, frames);
    // sub_2F40D/sub_2F469/sub_2F4C5 effect send slice scales.
    if ((mask & 1u) == 0) {
        scale_slice_qword(s1, frames, c.qword(0xCC380));
    }
    if ((mask & 2u) == 0) {
        scale_slice_qword(s2, frames, c.qword(0xCC3A0));
    }
    if ((mask & 4u) == 0) {
        scale_slice_qword(s3, frames, c.qword(0xCC398));
    }
    // sub_2F78A variation, sub_2F60A chorus, sub_2F521 reverb.
    mix_variation(state, slices, frames);
    mix_chorus(state, slices, frames);
    mix_reverb(state, slices, frames);
}

void Mode2ChainState::reset_state() {
    reverb.coeff = coeff;
    reverb.reset_state();
    runtime.reset();
    // Driver startup gate words (dword_57330/57334/57338) are all 1:
    // silent chunks do not invoke the kernels or advance the reverb cursor
    // until the first nonzero input chunk arrives.
    reverb.active = true;
    chorus_gate = true;
    variation_gate = true;
    slices.fill(0);
}

void Mode2ChainState::render_chain(std::int16_t* slices_inout, int frames) {
    render_mode2_chain(*this, slices_inout, frames);
}

void Mode2ChainState::process_float_ring(float* ring, int frames) {
    if (frames <= 0) return;
    // The original driver's sub_17D9B invokes sub_21153 in 12-frame chunks
    // across each 33.075 kHz block (32 calls for a 384-frame block). Chunking
    // is observable through the dword_57330 reverb gate and cursor updates.
    for (int offset = 0; offset < frames; offset += 12) {
        const int chunk = (frames - offset) < 12 ? (frames - offset) : 12;
        if ((chunk % 4) != 0) break;
        const int count = chunk * 2;
        for (int ch = 0; ch < 4; ++ch) {
            const float* src = ring + static_cast<std::size_t>(ch) * 2048u +
                               static_cast<std::size_t>(offset) * 2u;
            std::int16_t* dst = slices.data() +
                                static_cast<std::size_t>(ch) * kSliceSamples;
            for (int i = 0; i < count; ++i) {
                float v = src[i];
                if (v >= 32767.0f) {
                    dst[i] = 32767;
                } else if (v <= -32768.0f) {
                    dst[i] = -32768;
                } else {
                    dst[i] = static_cast<std::int16_t>(
                        v >= 0.0f ? std::floor(v + 0.5f)
                                  : std::ceil(v - 0.5f));
                }
            }
        }
        render_chain(slices.data(), chunk);
        float* dst = ring + static_cast<std::size_t>(offset) * 2u;
        const std::int16_t* src = slices.data();
        for (int i = 0; i < count; ++i) {
            dst[i] = static_cast<float>(src[i]);
        }
    }
}

bool select_mode2_chorus_kernel(Mode2ChainState& state, int chorus_type) {
    state.chorus_kernel = nullptr;
    state.chorus_context = nullptr;
    switch (chorus_type) {
        case 1:
        case 2:
        case 3:
        case 7:
        case 8:
        case 0x0C:
        case 0x0E:
        case 0x0F:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
            state.chorus_kernel = &render_mode2_chorus_2bc98;
            state.chorus_context = &state;
            return true;
        case 4:
        case 5:
        case 6:
        case 0x0D:
            state.chorus_kernel = &render_mode2_chorus_2b824;
            state.chorus_context = &state;
            return true;
        default:
            return false;
    }
}

bool select_mode2_variation_kernel(Mode2ChainState& state, int family,
                                   int index) {
    state.variation_kernel = nullptr;
    state.variation_context = nullptr;
    mode2::Mode2SliceKernel kernel = nullptr;
    if (family == 0) {
        switch (index) {
            case 1:
                kernel = &render_mode2_var_2e650;
                break;
            case 2:
            case 3:
            case 4:
            case 8:
            case 9:
            case 0x14:
            case 0x16:
                kernel = &render_mode2_var_2e260;
                break;
            case 5:
            case 6:
            case 7:
            case 0x15:
                kernel = &render_mode2_var_2ddd4;
                break;
            case 0x0A:
                kernel = &render_mode2_var_2d684;
                break;
            case 0x0B:
                kernel = &render_mode2_var_2cf40;
                break;
            case 0x0C:
            case 0x0D:
                kernel = &render_mode2_var_2c7fc;
                break;
            case 0x0E:
            case 0x0F:
            case 0x10:
            case 0x11:
                kernel = &render_mode2_var_2c2e0;
                break;
            case 0x13:
                kernel = &render_mode2_var_2c070;
                break;
            default:
                break;
        }
    } else if (family == 1) {
        if (index == 1 || index == 2) {
            kernel = &render_mode2_var_23a94;
        }
    } else if (family == 2) {
        if (index >= 1 && index <= 4) {
            kernel = &render_mode2_var_23ac8;
        } else if (index >= 5 && index <= 7) {
            kernel = &render_mode2_var_2e72c;
        } else if (index == 8) {
            kernel = &render_mode2_var_2ea1c;
        }
    } else if (family == 3) {
        if ((index >= 1 && index <= 8) ||
            (index >= 0x0A && index <= 0x0C)) {
            kernel = &render_mode2_var_2ec20;
        } else if (index == 9) {
            kernel = &render_mode2_var_23afc;
        }
    }
    if (kernel == nullptr) return false;
    state.variation_kernel = kernel;
    state.variation_context = &state;
    return true;
}

void init_default_hall1(Mode2ChainState& state) {
    Mode2SeedWords seed;
    default_hall1_seed_words(seed);
    seed_coefficients(state.coeff, seed);
    state.coeff.disable_mask = 0x380;
    state.reset_state();
}

}  // namespace mode2
}  // namespace sxg
