#include "sxg_engine.hpp"

#include "sxg_pitch_table.hpp"
#include "sxg_velocity_tables.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace sxg {

namespace {
// Original CC91 send-level table (byte_4F418). The voice field at +104 is
// this byte scaled by 8.
constexpr uint8_t kSendLevel[128] = {
    255, 112, 96, 87, 80, 75, 71, 67, 64, 61, 59, 57, 55, 53, 51, 49,
    48, 47, 45, 44, 43, 42, 41, 40, 39, 38, 37, 36, 35, 34, 33, 33,
    32, 31, 31, 30, 29, 29, 28, 27, 27, 26, 26, 25, 25, 24, 24, 23,
    23, 22, 22, 21, 21, 20, 20, 19, 19, 19, 18, 18, 17, 17, 17, 16,
    16, 16, 15, 15, 14, 14, 14, 13, 13, 13, 13, 12, 12, 12, 11, 11,
    11, 10, 10, 10, 10, 9, 9, 9, 8, 8, 8, 8, 7, 7, 7, 7,
    6, 6, 6, 6, 6, 5, 5, 5, 5, 4, 4, 4, 4, 4, 3, 3,
    3, 3, 3, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 0, 0, 0,
};

// byte_4F990: attenuation curve used by sub_377B6 for note/part level.
constexpr uint8_t kAttenTable[128] = {
    127, 112, 96, 86, 80, 74, 70, 66, 64, 60, 58, 56, 54, 52, 50, 49,
    48, 46, 45, 44, 42, 41, 40, 39, 38, 37, 36, 36, 35, 34, 33, 32,
    32, 31, 30, 30, 29, 28, 28, 27, 26, 26, 25, 25, 24, 24, 23, 23,
    22, 22, 21, 21, 20, 20, 19, 19, 18, 18, 18, 17, 17, 17, 16, 16,
    16, 15, 15, 14, 14, 14, 13, 13, 13, 12, 12, 12, 12, 11, 11, 11,
    10, 10, 10, 10, 9, 9, 9, 8, 8, 8, 8, 7, 7, 7, 7, 6,
    6, 6, 6, 5, 5, 5, 5, 4, 4, 4, 4, 4, 3, 3, 3, 3,
    3, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0,
};

// byte_50C98: DB50XG pan-law nibble table. The right channel uses the
// reversed index (byte_50D17 - pan == byte_50C98[127 - pan]).
constexpr uint8_t kPanNibble[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    3, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5,
    6, 6, 6, 6, 6, 7, 7, 7, 7, 8, 8, 8, 8, 9, 9, 9,
    10, 10, 11, 11, 12, 12, 13, 13, 13, 13, 14, 14, 14, 14, 15, 15,
};

int part_effective_level(const PartState& p) {
    int level = 0;
    if (p.volume != 0 && p.expression != 0) {
        level = ((127 + 1) * (static_cast<int>(p.volume) + 1)) >> 7;
        level = (level * (static_cast<int>(p.expression) + 1)) >> 7;
    }
    return level;
}

// sub_3C0B9/sub_3C062: piecewise key-scaling curve from element bytes 56..63.
int key_scaling_delta(const uint8_t* t, int key) {
    const int b0 = t[0], b1 = t[1], b2 = t[2], b3 = t[3];
    const int v0 = t[4], v1 = t[5], v2 = t[6], v3 = t[7];
    int start = v0, delta = 0, diff = 0, range = 0;
    if (key <= b0) {
        return v0 - 64;
    }
    if (key >= b3) {
        return v3 - 64;
    }
    if (key == b2) {
        return v2 - 64;
    }
    if (key > b2) {
        start = v2;
        delta = v3 - v2;
        diff = key - b2;
        range = b3 - b2;
    } else if (key == b1) {
        return v1 - 64;
    } else if (key > b1) {
        start = v1;
        delta = v2 - v1;
        diff = key - b1;
        range = b2 - b1;
    } else {
        start = v0;
        delta = v1 - v0;
        diff = key - b0;
        range = b1 - b0;
    }
    int value = start;
    if (range != 0 && delta != 0) {
        value = start + (delta * diff) / range;
        if (value < 0) value = 0;
        if (value > 127) value = 127;
    }
    return value - 64;
}

int pitch_eg_curve(const uint8_t* elem, int sound85, int delta) {
    const int mode = elem[17];
    if (delta < 0) {
        const int prod = -(delta * sound85);
        const int v6 = (prod >> 8) & 0xFF;
        int v7 = -75 * (delta + v6);
        int v11 = v7;
        if (mode != 0) {
            const int v8 = mode - 1;
            if (v8 != 0) {
                if (v8 == 2) v7 *= 2;
                return -v7;
            }
        } else {
            v11 = v7 >> 1;
        }
        v11 >>= 1;
        return -v11;
    }
    int v4 = delta;
    if (delta != 0) v4 = delta + 1;
    const int q = (v4 * sound85) >> 8;
    int v10 = 75 * (v4 - (q & 0xFF));
    if (mode == 0) {
        v10 >>= 1;
    } else if (mode != 1) {
        if (mode == 3) v10 = 150 * (v4 - (q & 0xFF));
        return v10;
    }
    v10 >>= 1;
    return v10;
}

int sound_36393(int value, int sound85) {
    if (value < 0) {
        const int prod = -(value * sound85);
        const int q = (prod >> 8) & 0xFF;
        return -((-75 * (value + q)) >> 1);
    }
    int v = value;
    if (v != 0) ++v;
    const int q = (v * sound85) >> 8;
    return (75 * (v - (q & 0xFF))) >> 1;
}

int melodic_pitch_eg_cents(const uint8_t* elem, const PartState& p,
                           int note, int velocity) {
    if (elem == nullptr) return 0;
    const int v8 = static_cast<int>(elem[20]) - 64;
    int sound83 = 0;
    if (v8 != 0) {
        const int a2 = 16 * v8 * (note - static_cast<int>(elem[21]));
        sound83 = (a2 >> 8) & 0xFF;
    }
    const int v19 = static_cast<int>(elem[19]) - 64;
    int sound84 = 0;
    if (v19 != 0) {
        const int v6 = 16 * v19;
        const int v7 = v6 < 0 ? -(v6 * (128 - velocity)) : v6 * velocity;
        sound84 = (v7 >> 8) & 0xFF;
    }
    const int v18 = static_cast<int>(elem[18]) - 64;
    int sound85 = 0;
    if (v18 != 0) {
        const int v6 = v18 <= 0 ? -36 * v18 * velocity
                                : 36 * v18 * (128 - velocity);
        sound85 = (v6 >> 7) & 0xFF;
    }
    int v26 = elem[22];
    const int part_attack = static_cast<int>(p.attack_time) - 64;
    if (part_attack > 0) {
        const int lim = kAttackCurve[part_attack < 64 ? part_attack : 63];
        if (lim < v26) v26 = lim;
    } else {
        v26 -= part_attack >> 1;
        if (v26 > 63) v26 = 63;
    }
    int v3 = v26 + ((64 - static_cast<int>(p.attack_time)) >> 2);
    if (v3 < 0) v3 = 0;
    if (v3 > 63) v3 = 63;
    int v4 = sound83 + v3;
    if (v4 < 0) v4 = 0;
    int v5;
    if (v4 < 63) {
        v5 = sound84 + v4;
        if (v5 > 62) v5 = 62;
    } else {
        v5 = 63;
    }
    int sound64 = kPitchEgTable[v5];
    int sound60 = 0;
    if (sound64 == 0x8000) {
        const int d = static_cast<int>(elem[27]) - 64;
        sound60 = d != 0 ? pitch_eg_curve(elem, sound85, d) : 0;
        return sound60 >> 2;
    }
    const int d26 = static_cast<int>(elem[26]) - 64;
    sound60 = d26 != 0 ? pitch_eg_curve(elem, sound85, d26) : 0;
    // part[98] modulation offset (default 64 -> zero); not yet exposed in XG
    // part state.
    const int d27 = static_cast<int>(elem[27]) - 64;
    const int sound62 = d27 != 0 ? pitch_eg_curve(elem, sound85, d27) : 0;
    if (sound60 > sound62) {
        sound64 = -sound64;
    }
    sound60 += sound64;
    if ((sound64 < 0 && sound60 <= sound62) ||
        (sound64 >= 0 && sound60 >= sound62)) {
        sound60 = sound62;
    }
    return sound60 >> 2;
}

int melodic_sound117(const PreVoiceInfo& info, const uint8_t* elem, int note) {
    if (elem == nullptr) {
        return 0;
    }
    int value = (static_cast<int>(info.id) * static_cast<int>(elem[55])) / 99;
    if (value != 0) {
        value += 2 * key_scaling_delta(elem + 56, note);
        if (value < 0) value = 0;
    }
    if (value > 128) value = 128;
    return value;
}

int melodic_sound118(const uint8_t* elem, int velocity) {
    if (elem == nullptr) {
        return 0;
    }
    int v4 = velocity & 0x7F;
    if (elem[32] != 0) {
        v4 += (36 * static_cast<int>(elem[32]) * (~v4 & 0x7F)) / 256;
        if (v4 > 127) v4 = 127;
    }
    const int curve = elem[64] < 7 ? static_cast<int>(elem[64]) : 0;
    const int index = kVelocityCurves[curve][v4];
    return kVelocityAtten[index];
}

struct MelodicFilter {
    uint32_t cutoff_field = 0x07C00000u;
    uint32_t coefficient_bits = 0x3FB00000u;
    int filter_type = 1;
};

MelodicFilter compute_melodic_filter(const uint8_t* elem, const PartState& p,
                                     int note, int velocity,
                                     const ParamTables& tables) {
    MelodicFilter result;
    if (elem == nullptr) {
        return result;
    }
    int sound26 = 32 * key_scaling_delta(elem + 34, note) +
                  static_cast<int>(kFilterBase[elem[33] & 0x7F]);
    if (sound26 < 0) sound26 = 0;
    if (sound26 > 4095) sound26 = 4095;

    const uint8_t* filter_curve =
        static_cast<int8_t>(elem[5]) < 0 ? kFilterCurveB : kFilterCurveA;
    const int sensitivity = static_cast<int>(elem[42]) - 64;
    int v6 = 0;
    if (sensitivity != 0) {
        if (p.soft_pedal != 0 && sensitivity >= 0) {
            int v3 = velocity - 32;
            if (v3 <= 0) v3 = 1;
            const int v4 = filter_curve[v3];
            v6 = 36 * sensitivity * (128 - v4);
        } else if (sensitivity < 0) {
            v6 = -36 * sensitivity * filter_curve[velocity & 0x7F];
        } else {
            const int v4 = filter_curve[velocity & 0x7F];
            v6 = 36 * sensitivity * (128 - v4);
        }
    }
    const int sound90 = (v6 >> 7) & 0xFF;

    const int v8 = static_cast<int>(elem[44]) - 64;
    int sound91 = 0;
    if (v8 != 0) {
        const int a2 = 16 * v8 * (note - static_cast<int>(elem[45]));
        sound91 = (a2 >> 8) & 0xFF;
    }
    const int a3 = static_cast<int>(elem[43]) - 64;
    int sound92 = 0;
    if (a3 != 0) {
        const int v6b = 16 * a3;
        const int v7 = v6b < 0 ? -(v6b * (128 - velocity))
                               : v6b * velocity;
        sound92 = (v7 >> 8) & 0xFF;
    }

    int part_attack = p.attack_time;
    if (part_attack < 64 && elem[51] < elem[50]) {
        part_attack = 64;
    }
    int a1 = static_cast<int>(static_cast<int8_t>(elem[46]));
    if (part_attack != 64) {
        const int v3 = kResonanceClamp[part_attack & 0x7F];
        const bool keep = part_attack <= 64 ? (a1 >= v3) : (a1 <= v3);
        if (!keep) {
            a1 = v3;
        }
    }
    int sound74 = 0;
    if (a1 >= 63) {
        sound74 = 0x8000;
    } else {
        int v4 = sound91 + a1;
        if (v4 < 0) v4 = 0;
        int v5;
        if (v4 < 63) {
            v5 = sound92 + v4;
            if (v5 < 0) v5 = 0;
            if (v5 > 62) v5 = 62;
        } else {
            v5 = 63;
        }
        sound74 = kFilterTime[v5];
    }

    int sound28;
    if (sound74 == 0x8000) {
        const int v11 = 2 * static_cast<int>(elem[51]) - 128;
        const int v12 = (v11 - ((v11 * sound90) >> 8)) << 6;
        sound28 = v12 >> 2;
    } else {
        const int v13 = 2 * static_cast<int>(elem[50]) - 128;
        const int sound70 = (v13 - ((v13 * sound90) >> 8)) << 6;
        sound28 = sound70 >> 2;
    }

    const int part_cutoff = 16 * (static_cast<int>(p.brightness) - 64);
    int cutoff = part_cutoff + sound26 + sound28;
    if (cutoff <= 2048) cutoff = 1;
    if (cutoff > 4095) cutoff = 4095;
    const int word_cutoff = cutoff & 0x7FF;

    const int v3b = static_cast<int>(elem[77]) - 64;
    int v4b = 0;
    if (v3b != 0) {
        const int v5b = v3b <= 0 ? -18 * v3b * velocity
                                 : 18 * v3b * (128 - velocity);
        v4b = (v5b >> 8) & 0xFF;
    }
    int v6c = static_cast<int>(elem[31]) - v4b;
    if (v6c < 0) v6c = 0;
    int v2c = static_cast<int>(p.resonance) - 64;
    if (v2c >= 0) {
        if (v2c < v6c) v2c = v6c;
    } else {
        v2c += v6c;
        if (v2c < 0) v2c = 0;
    }
    const int filter_type = (v2c >> 1) & 0x1F;
    result.filter_type = filter_type;

    int param = word_cutoff + 106;  // engine+0x6E0E0 cutoff offset
    if (param > 2047) param = 2047;
    if (param >= 1920 && filter_type < 4) param = 1920;
    result.cutoff_field = param != 0
        ? (static_cast<uint32_t>(param | 0x800) << 15)
        : 0u;
    if (static_cast<size_t>(filter_type) < tables.table47bc0.size()) {
        const float value = tables.table47bc0[static_cast<size_t>(filter_type)];
        std::memcpy(&result.coefficient_bits, &value, sizeof(value));
    }
    return result;
}

uint32_t part_gain_index(const PartState& p, int sound117 = 86,
                         int sound118 = 5, int sound119 = 0) {
    const int level = part_effective_level(p);
    int v10 = sound117;
    if (level == 0) {
        v10 = 0;
    } else {
        int scaled = (sound117 * level) >> 7;
        if (scaled == 0) scaled = 1;
        v10 = scaled;
    }
    if (v10 < 0) v10 = 0;
    if (v10 > 128) v10 = 128;
    int v12 = sound118 + sound119 +
              static_cast<int>(kAttenTable[static_cast<size_t>(v10)]);
    if (v12 > 127) {
        v12 = 127;
    }
    return static_cast<uint32_t>(16 * v12);
}

void part_pan_levels(int pan, uint32_t& left, uint32_t& right) {
    pan = pan < 0 ? 0 : (pan > 127 ? 127 : pan);
    // sub_35D37 packs two 4-bit attenuation indices; sub_16DE4 parameter
    // 1473 scales the left nibble into +248 and the right into +252.
    left = 32u * kPanNibble[pan];
    right = 32u * kPanNibble[127 - pan];
}

int part_pitch_offset_cents(const PartState& p) {
    const int delta = static_cast<int>(p.pitch_bend) - 8192;
    const int bend = (delta * static_cast<int>(p.pitch_bend_range) * 100) / 8192;
    return bend + static_cast<int>(p.fine_tune_cents) +
           static_cast<int>(p.coarse_tune_semitones) * 100;
}

// XG drum-channel program change selects a 256-byte kit block in metadata
// section 4. This is the original program-to-block mapping.
constexpr uint8_t kDrumKitBlock[128] = {
    11, 12, 12, 12, 12, 12, 12, 12, 13, 13, 13, 13, 13, 13, 13, 13,
    14, 14, 14, 14, 14, 14, 14, 14, 15, 16, 16, 16, 16, 16, 16, 16,
    17, 17, 17, 17, 17, 17, 17, 17, 18, 18, 18, 18, 18, 18, 18, 18,
    19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19,
    19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19,
    19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19,
    19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19,
    19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19,
};
// dword_47CC0 (envelope rate table from sxgxgwdm.sys .rdata).
constexpr uint32_t kEnvRateTable[128] = {
    16u, 18u, 20u, 22u, 24u, 26u, 28u, 30u,
    32u, 36u, 40u, 44u, 48u, 52u, 56u, 60u,
    64u, 72u, 80u, 88u, 96u, 104u, 112u, 120u,
    128u, 144u, 160u, 176u, 192u, 208u, 224u, 240u,
    256u, 288u, 320u, 352u, 384u, 416u, 448u, 480u,
    512u, 576u, 640u, 704u, 768u, 832u, 896u, 960u,
    1024u, 1152u, 1280u, 1408u, 1536u, 1664u, 1792u, 1920u,
    2048u, 2304u, 2560u, 2816u, 3072u, 3328u, 3584u, 3840u,
    4096u, 4608u, 5120u, 5632u, 6144u, 6656u, 7168u, 7680u,
    8192u, 9216u, 10240u, 11264u, 12288u, 13312u, 14336u, 15360u,
    16384u, 18432u, 20480u, 22528u, 24576u, 26624u, 28672u, 30720u,
    32768u, 40960u, 49152u, 57344u, 65536u, 73728u, 81920u, 90112u,
    98304u, 114688u, 131072u, 147456u, 163840u, 180224u, 196608u, 212992u,
    229376u, 262144u, 294912u, 327680u, 360448u, 393216u, 425984u, 458752u,
    491520u, 557056u, 622592u, 688128u, 753664u, 819200u, 884736u, 950272u,
    1015808u, 1015808u, 1015808u, 1015808u, 1015808u, 1015808u, 1015808u, 1015808u,
};

// byte_511E0 (CC72 release-time curve from sxgxgwdm.sys .rdata).
constexpr uint8_t kReleaseCurve[96] = {
    46, 46, 45, 44, 44, 43, 42, 41, 41, 41, 40, 39, 38, 37, 36, 35,
    34, 34, 33, 33, 33, 32, 32, 31, 31, 30, 30, 29, 29, 28, 28, 27,
    27, 26, 26, 25, 25, 25, 24, 24, 23, 23, 22, 22, 21, 21, 20, 20,
    20, 19, 18, 18, 17, 17, 17, 16, 16, 15, 14, 14, 14, 13, 13, 12,
    12, 11, 11, 10, 10, 9, 9, 9, 8, 8, 7, 7, 6, 6, 5, 5,
    4, 4, 3, 3, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
};

constexpr uint32_t kTable480D0[4] = {0, 0, 0x07FFFFFFu, 0x07FFFFFFu};
constexpr uint32_t kTable480F0[4] = {0, 0x03FFFFFFu, 0xFBFFFFFFu, 0xF8000000u};

void put_u32(VoiceParamState& v, int off, uint32_t value) {
    std::memcpy(v.bytes.data() + off, &value, sizeof(value));
}
uint32_t get_u32(const VoiceParamState& v, int off) {
    uint32_t value;
    std::memcpy(&value, v.bytes.data() + off, sizeof(value));
    return value;
}

uint16_t pitch_word_from_cents(int cents) {
    int octave;
    int index;
    if (cents < 0) {
        octave = cents / 1200;
        index = (-cents) % 1200;
    } else {
        octave = cents / 1200 + 1;
        index = 1200 - (cents % 1200);
    }
    uint16_t frac = pitch_table::kPitchFraction[index];
    if (octave >= -8) {
        if (octave > 7) {
            octave = 7;
        }
        return static_cast<uint16_t>((frac & 0x0FFFu) |
                                     ((octave & 0x0F) << 12));
    }
    while (octave != -8) {
        ++octave;
        frac = static_cast<uint16_t>(static_cast<int16_t>(frac) / 2);
    }
    return static_cast<uint16_t>((frac & 0x0FFFu) | (0x8u << 12));
}

uint32_t pitch_rate_from_word(uint16_t word, int rate_hz) {
    const uint32_t low = word & 0x0FFFu;
    const int octave = (word >> 12) & 0x0Fu;
    // Native rendering runs the voice at the output rate directly (the
    // original driver used an internal 33075 Hz path plus an upsample at
    // 44.1 kHz). Use the output rate so pitch matches the original output.
    const int divisor = rate_hz > 0 ? rate_hz : 22050;
    int64_t rate = static_cast<int64_t>(705600) * low / divisor;
    if (octave != 0) {
        if (octave >= 8) {
            rate >>= (16 - octave);
        } else {
            rate <<= octave;
        }
    }
    return static_cast<uint32_t>(rate);
}
uint32_t envelope_rate_scale(int rate_hz);

void init_note_template(VoiceParamState& v, uint32_t rate_scale,
                        const uint8_t* elem, int note, const PartState& part,
                        int velocity, const ParamTables& tables) {
    v.bytes.fill(0);
    const struct { int off; uint32_t value; } fields[] = {
        {24, 0xC00C00C2u}, {60, 0x000073B0u}, {64, 0x03FF0000u},
        {68, 0x07C00000u}, {72, 0x07C00000u}, {76, 0x00000120u},
        {80, 0x00000040u}, {84, 0x00000040u}, {104, 0x000000D8u},
        {112, 0x000007F8u}, {116, 0x000007F8u}, {120, 0x000007FFu},
        {124, 0x3FB00000u}, {244, 0x00000120u}, {248, 0x00000040u},
        {252, 0x00000040u}, {256, 32768u * rate_scale},
        {260, kEnvRateTable[121] * rate_scale},
        {268, kEnvRateTable[121] * rate_scale},
        {280, 0x00700000u}, {284, 0x07FF0000u},
        {288, kEnvRateTable[121] * rate_scale},
        {292, 448u * rate_scale}, {296, 0x1742E800u},
        {300, 15360u * rate_scale}, {304, 0x000480D0u},
        {308, 0x000480F0u}, {332, 0x03FF0000u},
        {336, 0x00000002u}, {340, 0x0000F73Bu},
    };
    for (const auto& f : fields) {
        put_u32(v, f.off, f.value);
    }
    if (elem != nullptr) {
        // sub_353F7/sub_3C239: initial release/filter envelope parameters
        // from the selected prevoice element. sound[106] is the sample
        // record's pitch-dependent offset.
        const int sound106 =
            (16 * (static_cast<int>(elem[66]) - 64) *
             (note - static_cast<int>(elem[67]))) /
            256;
        const uint8_t f45c9 =
            static_cast<uint8_t>(-2 * (static_cast<int>(elem[73]) + 1));
        put_u32(v, 280, static_cast<uint32_t>(f45c9) << 19);
        int level = sound106 + static_cast<int>(elem[70]);
        if (level <= 0) {
            level = 1;
        } else if (level > 63) {
            level = 63;
        }
        const uint32_t release_index = static_cast<uint32_t>(2 * level);
        put_u32(v, 292, kEnvRateTable[release_index & 127u] * rate_scale);

        // sub_3C394/sub_3C429/sub_3C1E1: attack/envelope start mode.
        int attack = static_cast<int>(elem[69]);
        const int delta = static_cast<int>(part.attack_time) - 64;
        if (delta > 0) {
            const int limit = kAttackCurve[delta < 64 ? delta : 63];
            if (limit < attack) attack = limit;
        } else {
            attack -= delta >> 1;
            if (attack > 63) attack = 63;
        }
        if (attack == 0) attack = 4;
        int c7 = 2 * attack;
        if (c7 == 126) c7 = 255;
        uint32_t flags = get_u32(v, 24);
        if (static_cast<int8_t>(c7) >= 0) {
            const uint32_t rate =
                rate_scale * tables.table47ec0[static_cast<size_t>(c7) & 0x7Fu];
            put_u32(v, 268, rate);
            put_u32(v, 288, rate);
            put_u32(v, 332, 0x07F80000u);
            put_u32(v, 336, 1u);
            flags = (flags & ~3u) | 1u;
        } else {
            const uint32_t rate =
                rate_scale * kEnvRateTable[static_cast<size_t>(c7) & 0x7Fu];
            put_u32(v, 268, rate);
            put_u32(v, 288, rate);
            put_u32(v, 332, 0x03FF0000u);
            put_u32(v, 336, 2u);
            flags = (flags & ~3u) | 2u;
        }
        put_u32(v, 24, flags);
    }
}

bool in_section(const Metadata& meta, size_t section, size_t offset,
                size_t need) {
    if (section >= meta.section_offsets.size()) {
        return false;
    }
    const size_t size = meta.section_sizes[section];
    return offset <= size && need <= size - offset &&
           meta.section_offsets[section] + offset + need <= meta.bytes.size();
}

// Dynamic drum note lookup (sub_39EDF/sub_3A916/sub_3BBE6).
// Section 4 contains 256-byte kit blocks; each word selects a descriptor in
// section 5. Descriptor bytes 19..27 hold the sample bounds/flags, while
// bytes 1/18/29 feed the pitch calculation.
bool drum_lookup(const Metadata& meta, int program, int note,
                 SampleRecord& rec, int& pitch_cents, int& release_base) {
    if (program < 0 || program >= 128 || note < 13 || note > 91) {
        return false;
    }
    const size_t block_index = kDrumKitBlock[program];
    const size_t block_offset = block_index * 256;
    if (!in_section(meta, 4, block_offset, 256)) {
        return false;
    }
    const uint8_t* block =
        meta.bytes.data() + meta.section_offsets[4] + block_offset;
    const uint16_t desc_offset =
        static_cast<uint16_t>(block[2 * note]) |
        (static_cast<uint16_t>(block[2 * note + 1]) << 8);
    if (desc_offset == 0xFFFFu) {
        return false;
    }
    if (!in_section(meta, 5, desc_offset, 32)) {
        return false;
    }
    const uint8_t* d =
        meta.bytes.data() + meta.section_offsets[5] + desc_offset;

    rec = SampleRecord{};
    rec.a_before = (static_cast<uint32_t>(d[19]) << 8) | d[20];
    rec.b_after = (static_cast<uint32_t>(d[21]) << 16) |
                  (static_cast<uint32_t>(d[22]) << 8) | d[23];
    rec.anchor = (static_cast<uint32_t>(d[24]) << 16) |
                 (static_cast<uint32_t>(d[25]) << 8) | d[26];
    rec.flags12 = d[27];
    rec.byte13 = d[28];
    rec.key_low = static_cast<uint8_t>(note);
    rec.key_high = static_cast<uint8_t>(note);
    rec.base_key_candidate = d[1];
    rec.tone_candidate = d[2];
    release_base = d[14];

    const int8_t tuning = static_cast<int8_t>(d[29]);
    const int8_t pitch_byte = static_cast<int8_t>(d[1] - 64);
    // The generated per-key table always contributes p28[0] = p28[1] = 64.
    const int v6 = static_cast<int>(tuning) + 64 - static_cast<int>(d[18]);
    pitch_cents = 100 * v6 + static_cast<int>(pitch_byte);
    return true;
}

uint32_t envelope_rate_scale(int rate_hz) {
    // dword_6E0DC after command 5 configuration in the original engine.
    if (rate_hz == 44100) {
        return 170u;
    }
    if (rate_hz == 11025) {
        return 512u;
    }
    return 256u;
}

// sub_3C2CC: convert element release byte + part CC72 into the 0..126
// release parameter used by command-12 parameter 1280.
int melodic_release_index(uint8_t element72, int sound106, int release_time) {
    const int delta = release_time - 64;
    int value;
    if (delta > 0) {
        const int curve_index = 1 + delta;  // sound[109] default = 1
        value = kReleaseCurve[curve_index < 0 ? 0 : (curve_index >= 96 ? 95 : curve_index)];
        if (value >= element72) {
            value = element72;
        }
    } else {
        value = element72;
        if (element72 <= 0x37u) {
            value = element72 - (delta >> 1);
            if (value > 55) {
                value = 55;
            }
        }
    }
    int level = sound106 + value;
    if (level <= 0) {
        level = 1;
    } else if (level > 63) {
        level = 63;
    }
    return 2 * level;
}

void apply_release(VoiceParamState& voice, uint32_t step) {
    const uint32_t current = get_u32(voice, 64);
    // Command-12 parameter 1280/1281 release transition (sub_16DE4):
    // flags |= 0x20, release target 0x07f80000, sustain target 0x07ff0000,
    // and the rate from dword_47CC0 * dword_6E0DC.
    put_u32(voice, 24, get_u32(voice, 24) | 0x20u);
    put_u32(voice, 264, 0x07F80000u);
    put_u32(voice, 268, step);
    put_u32(voice, 276, current);
    put_u32(voice, 280, 0x07F80000u);
    put_u32(voice, 284, 0x07FF0000u);
    put_u32(voice, 288, 0x07FF0000u);
    put_u32(voice, 292, step);
}
}  // namespace

void NativeEngine::configure(const ParamTables& param_tables,
                             const StaticTables& render_tables,
                             const std::vector<uint8_t>& wave,
                             const Metadata* metadata) {
    metadata_ = metadata;
    params_ = VoiceParamEngine{};
    params_.tables = &param_tables;
    params_.rate_hz = 22050;
    params_.pitch_scale = 256;
    params_.pitch_bias = 256;
    params_.pending_initial = 128;
    params_.flags_6E0F0 = 0x40000000;
    params_.group_data.fill(0);
    params_.pending_frames.fill(0);
    params_.diagnostics.fill(0);
    for (int i = 0; i < 512; ++i) {
        params_.voices[static_cast<size_t>(i)] = &primary_[static_cast<size_t>(i)];
        params_.spare_voices[static_cast<size_t>(i)] = &spare_[static_cast<size_t>(i)];
    }
    voice_note_.fill(-1);
    voice_channel_.fill(-1);
    voice_pending_release_.fill(0);
    voice_held_sustain_.fill(0);
    voice_held_sostenuto_.fill(0);
    voice_sostenuto_captured_.fill(0);
    voice_base_pitch_cents_.fill(0);
    reset_all_parts();
    reset_all_voices(params_);

    render_tables_.phase_table = render_tables.phase_table.data();
    render_tables_.decay_table = render_tables.decay_table.data();
    render_tables_.gain_table = render_tables.gain_table.data();
    render_tables_.table304 = kTable480D0;
    render_tables_.table308 = kTable480F0;
    env_.wave = wave.empty() ? nullptr : wave.data();
    env_.wave_size = wave.size();
    env_.tables = &render_tables_;
    env_.output = nullptr;

    reverb_buffer_.assign(0x8000, 0.0f);
    init_default_reverb_state(reverb_);
    reverb_.buffer = reverb_buffer_.data();

    // Original all-effects-on configuration (CBBA4=0x386). Slice 1 is the
    // reverb send path; slices 2/3 are bypassed by the ported driver mask.
    effects_ = EffectConfig{};
    effects_.disable_mask = 0x386u;
    effects_.dry_l = -1.0f;
    effects_.dry_r = -1.0f;
    effects_.slice1_gain = -0.03125f;
    effects_.slice2_l = -0.03125f;
    effects_.slice2_r = -0.03125f;
    effects_.slice3_l = -0.03125f;
    effects_.slice3_r = -0.03125f;
    effects_.kernel_slice1 = &render_reverb_kernel;
    effects_.kernel_context = &reverb_;
    effect_state_ = dsp::EffectState{};
    ring_.assign(4 * 2048, 0.0f);
    temp_.clear();
    for (auto& slice : ring_states_) {
        slice[0] = 0.0f;
        slice[1] = 0.0f;
    }
    out_state_[0] = 0.0f;
    out_state_[1] = 0.0f;
}

void NativeEngine::reset_voices() {
    reset_all_voices(params_);
    voice_note_.fill(-1);
    voice_channel_.fill(-1);
    voice_pending_release_.fill(0);
    voice_held_sustain_.fill(0);
    voice_held_sostenuto_.fill(0);
    voice_sostenuto_captured_.fill(0);
    voice_base_pitch_cents_.fill(0);
}

void NativeEngine::set_sample_rate(int rate_hz) {
    if (rate_hz > 0) {
        params_.rate_hz = rate_hz;
        params_.pitch_scale = envelope_rate_scale(rate_hz);
        // Original 44.1 kHz uses a 33.075 kHz voice clock (ratio 3/4);
        // native renders voices at 44.1 kHz directly, so scale per-128-frame
        // control increments to preserve original envelope/filter timing.
        env_.control_num = rate_hz == 44100 ? 3 : 1;
        env_.control_den = rate_hz == 44100 ? 4 : 1;
    }
}

void NativeEngine::deactivate_index(int index) {
    if (index < 0 || index >= 512) {
        return;
    }
    deactivate_voice(params_, index);
    voice_note_[static_cast<size_t>(index)] = -1;
    voice_channel_[static_cast<size_t>(index)] = -1;
    voice_pending_release_[static_cast<size_t>(index)] = 0;
    voice_held_sustain_[static_cast<size_t>(index)] = 0;
    voice_held_sostenuto_[static_cast<size_t>(index)] = 0;
    voice_sostenuto_captured_[static_cast<size_t>(index)] = 0;
}

void NativeEngine::release_voice(int index, int channel) {
    if (index < 0 || index >= 512 ||
        channel < 0 || channel >= 16) {
        return;
    }
    VoiceParamState* voice = params_.voices[static_cast<size_t>(index)];
    if (voice == nullptr) {
        deactivate_index(index);
        return;
    }
    const uint8_t release = parts_[static_cast<size_t>(channel)].release_time;
    if (release == 0) {
        deactivate_index(index);
        return;
    }
    const uint32_t scale = envelope_rate_scale(params_.rate_hz);
    const int base = voice_release_base_[static_cast<size_t>(index)];
    const int release_index = voice_drum_[static_cast<size_t>(index)] != 0
        ? base
        : melodic_release_index(
              static_cast<uint8_t>(base),
              voice_sound106_[static_cast<size_t>(index)],
              release);
    const uint32_t step =
        scale * kEnvRateTable[static_cast<uint32_t>(release_index) & 127u];
    apply_release(*voice, step);
    voice_note_[static_cast<size_t>(index)] = -1;
    // Keep the channel association until the renderer retires the voice so
    // All Sound Off / Reset All Controllers can still reach its release tail.
    voice_pending_release_[static_cast<size_t>(index)] = 0;
    voice_held_sustain_[static_cast<size_t>(index)] = 0;
    voice_held_sostenuto_[static_cast<size_t>(index)] = 0;
    voice_sostenuto_captured_[static_cast<size_t>(index)] = 0;
}

void NativeEngine::all_notes_off() {
    reset_voices();
}

void NativeEngine::all_notes_off(int channel) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    const PartState& p = parts_[static_cast<size_t>(channel)];
    for (int i = 0; i < 512; ++i) {
        if (voice_channel_[static_cast<size_t>(i)] != channel ||
            voice_note_[static_cast<size_t>(i)] < 0) {
            continue;
        }
        voice_note_[static_cast<size_t>(i)] = -1;
        const bool sustain = p.sustain != 0;
        const bool sostenuto =
            p.sostenuto != 0 && voice_sostenuto_captured_[static_cast<size_t>(i)] != 0;
        if (sustain || sostenuto) {
            voice_pending_release_[static_cast<size_t>(i)] = 1;
            voice_held_sustain_[static_cast<size_t>(i)] = sustain ? 1 : 0;
            voice_held_sostenuto_[static_cast<size_t>(i)] = sostenuto ? 1 : 0;
        } else {
            release_voice(i, channel);
        }
    }
}

void NativeEngine::all_sound_off(int channel) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    for (int i = 0; i < 512; ++i) {
        if (voice_channel_[static_cast<size_t>(i)] == channel) {
            deactivate_index(i);
        }
    }
}

void NativeEngine::reset_all_parts() {
    for (auto& p : parts_) {
        p.reset_xg();
    }
    drum_setup_.fill(DrumSetupOverride{});
}

void NativeEngine::reset_controllers() {
    for (int ch = 0; ch < 16; ++ch) {
        reset_controllers(ch);
    }
}

void NativeEngine::reset_controllers(int channel) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    parts_[static_cast<size_t>(channel)].apply_cc(121, 0);
    // Releasing Hold1/Sostenuto can release notes that were waiting on them.
    for (int i = 0; i < 512; ++i) {
        if (voice_channel_[static_cast<size_t>(i)] != channel) {
            continue;
        }
        voice_sostenuto_captured_[static_cast<size_t>(i)] = 0;
        if (voice_pending_release_[static_cast<size_t>(i)] != 0) {
            voice_held_sustain_[static_cast<size_t>(i)] = 0;
            voice_held_sostenuto_[static_cast<size_t>(i)] = 0;
            release_voice(i, channel);
        }
    }
    refresh_voice_pitch(channel);
}

void NativeEngine::refresh_voice_pitch(int channel) {
    const int offset = part_pitch_offset_cents(parts_[static_cast<size_t>(channel)]);
    for (int i = 0; i < 512; ++i) {
        if (voice_channel_[static_cast<size_t>(i)] != channel) {
            continue;
        }
        VoiceParamState* voice = params_.voices[static_cast<size_t>(i)];
        if (voice == nullptr) {
            continue;
        }
        const uint16_t word = pitch_word_from_cents(
            static_cast<int>(voice_base_pitch_cents_[static_cast<size_t>(i)]) + offset);
        put_u32(*voice, 340, word);
        put_u32(*voice, 60, pitch_rate_from_word(word, params_.rate_hz));
    }
}

void NativeEngine::apply_rpn_nrpn(int channel) {
    // Part-level RPN/NRPN values are applied by PartState. Drum Setup NRPNs
    // use MSB 0x14..0x1F with LSB = drum note number.
    PartState& p = parts_[static_cast<size_t>(channel)];
    if (channel == 9 && p.nrpn_msb >= 0x14 && p.nrpn_msb <= 0x1F) {
        const int note = p.nrpn_lsb & 0x7F;
        const uint8_t value =
            static_cast<uint8_t>((p.data_entry >> 7) & 0x7Fu);
        DrumSetupOverride& d =
            drum_setup_[static_cast<size_t>(note)];
        switch (p.nrpn_msb) {
            case 0x14: d.cutoff = value; d.mask |= 1u << 0; break;
            case 0x15: d.resonance = value; d.mask |= 1u << 1; break;
            case 0x16: d.attack = value; d.mask |= 1u << 2; break;
            case 0x17: d.decay = value; d.mask |= 1u << 3; break;
            case 0x18: d.pitch_coarse = value; d.mask |= 1u << 4; break;
            case 0x19: d.pitch_fine = value; d.mask |= 1u << 5; break;
            case 0x1A: d.level = value; d.mask |= 1u << 6; break;
            case 0x1C: d.pan = value; d.mask |= 1u << 7; break;
            case 0x1D: d.reverb_send = value; d.mask |= 1u << 8; break;
            case 0x1E: d.chorus_send = value; d.mask |= 1u << 9; break;
            case 0x1F: d.variation_send = value; d.mask |= 1u << 10; break;
            default: break;
        }
    }
    // RPN pitch-range / fine / coarse changes affect sounding voices.
    refresh_voice_pitch(channel);
}

void NativeEngine::control_change(int channel, int cc, int value) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    const uint8_t v = static_cast<uint8_t>(
        value < 0 ? 0 : (value > 127 ? 127 : value));
    PartState& p = parts_[static_cast<size_t>(channel)];
    p.apply_cc(static_cast<uint8_t>(cc), v);
    switch (cc) {
        case 6:
        case 38:
        case 96:
        case 97:
            apply_rpn_nrpn(channel);
            break;
        case 7:
        case 11:
        case 67:
        case 10:
            // DB50XG stores these in part state and applies them when the
            // next note is started; active voices keep their current fields.
            break;
        case 64:
            if (v < 64) {
                for (int i = 0; i < 512; ++i) {
                    if (voice_channel_[static_cast<size_t>(i)] != channel) {
                        continue;
                    }
                    voice_held_sustain_[static_cast<size_t>(i)] = 0;
                    if (voice_pending_release_[static_cast<size_t>(i)] != 0 &&
                        voice_held_sostenuto_[static_cast<size_t>(i)] == 0) {
                        release_voice(i, channel);
                    }
                }
            }
            break;
        case 66:
            if (v >= 64) {
                for (int i = 0; i < 512; ++i) {
                    if (voice_channel_[static_cast<size_t>(i)] == channel &&
                        voice_note_[static_cast<size_t>(i)] >= 0) {
                        voice_sostenuto_captured_[static_cast<size_t>(i)] = 1;
                    }
                }
            } else {
                for (int i = 0; i < 512; ++i) {
                    if (voice_channel_[static_cast<size_t>(i)] != channel) {
                        continue;
                    }
                    voice_sostenuto_captured_[static_cast<size_t>(i)] = 0;
                    voice_held_sostenuto_[static_cast<size_t>(i)] = 0;
                    if (voice_pending_release_[static_cast<size_t>(i)] != 0 &&
                        voice_held_sustain_[static_cast<size_t>(i)] == 0) {
                        release_voice(i, channel);
                    }
                }
            }
            break;
        case 91:
        case 93:
        case 94:
            // Applied to the next note's voice template, matching sub_36F41.
            break;
        case 120:
            all_sound_off(channel);
            break;
        case 121:
            reset_controllers(channel);
            break;
        case 123:
        case 124:
        case 125:
            all_notes_off(channel);
            break;
        case 126:
        case 127:
            all_sound_off(channel);
            break;
        default:
            break;
    }
}

void NativeEngine::program_change(int channel, int program) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    parts_[static_cast<size_t>(channel)].apply_program(
        static_cast<uint8_t>(program < 0 ? 0 : (program > 127 ? 127 : program)));
}

void NativeEngine::pitch_bend(int channel, int lsb, int msb) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    parts_[static_cast<size_t>(channel)].apply_pitch_bend(
        static_cast<uint8_t>(lsb), static_cast<uint8_t>(msb));
    refresh_voice_pitch(channel);
}

void NativeEngine::channel_pressure(int channel, int value) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    parts_[static_cast<size_t>(channel)].channel_pressure =
        static_cast<uint8_t>(value < 0 ? 0 : (value > 127 ? 127 : value));
}

void NativeEngine::poly_aftertouch(int channel, int note, int value) {
    if (channel < 0 || channel >= 16 || note < 0 || note > 127) {
        return;
    }
    parts_[static_cast<size_t>(channel)].poly_pressure[static_cast<size_t>(note)] =
        static_cast<uint8_t>(value < 0 ? 0 : (value > 127 ? 127 : value));
}

int NativeEngine::release_time(int channel) const {
    if (channel < 0 || channel >= 16) {
        return 64;
    }
    return parts_[static_cast<size_t>(channel)].release_time;
}

int NativeEngine::reverb_send(int channel) const {
    if (channel < 0 || channel >= 16) {
        return 40;
    }
    return parts_[static_cast<size_t>(channel)].reverb_send;
}

bool NativeEngine::note_on(int channel, int note, int velocity,
                           int bank_msb, int bank_lsb, int program) {
    if (velocity <= 0) {
        note_off(channel, note);
        return false;
    }
    if (metadata_ == nullptr || params_.tables == nullptr ||
        channel < 0 || channel >= 16) {
        return false;
    }
    PartState& part = parts_[static_cast<size_t>(channel)];
    part.bank_msb = static_cast<uint8_t>(bank_msb & 0x7F);
    part.bank_lsb = static_cast<uint8_t>(bank_lsb & 0x7F);
    part.program = static_cast<uint8_t>(program & 0x7F);
    const bool is_drum = (channel == 9);
    SampleRecord drum_record{};
    int drum_pitch_cents = 0;
    int drum_release_base = 0;
    const DrumSetupOverride* drum_override = nullptr;
    PreVoiceInfo pre_info{};
    std::array<const uint8_t*, 2> elements{};
    std::array<const SampleRecord*, 2> records{};
    int element_count = 0;
    if (is_drum) {
        if (!drum_lookup(*metadata_, program, note, drum_record,
                         drum_pitch_cents, drum_release_base)) {
            return false;
        }
        if (note >= 0 && note < 128) {
            drum_override = &drum_setup_[static_cast<size_t>(note)];
        }
        elements[0] = nullptr;
        records[0] = &drum_record;
        element_count = 1;
    } else {
        const uint8_t* pre = find_prevoice(*metadata_, 1,
                                           static_cast<uint8_t>(bank_msb),
                                           static_cast<uint8_t>(bank_lsb),
                                           static_cast<uint8_t>(program), &pre_info);
        if (pre == nullptr) {
            pre = find_prevoice(*metadata_, 1, 0, 0,
                                static_cast<uint8_t>(program), &pre_info);
        }
        if (pre == nullptr) {
            return false;
        }
        for (int i = 0; i < pre_info.element_count && element_count < 2; ++i) {
            const uint8_t* e = prevoice_element(pre_info, i);
            if (e == nullptr) {
                continue;
            }
            if (note < e[1] || note > e[2] ||
                velocity < e[3] || velocity > e[4]) {
                continue;
            }
            const SampleRecord* r =
                find_sample_record(*metadata_, e, static_cast<uint8_t>(note));
            if (r == nullptr) {
                continue;
            }
            elements[static_cast<size_t>(element_count)] = e;
            records[static_cast<size_t>(element_count)] = r;
            ++element_count;
        }
        if (element_count == 0) {
            return false;
        }
    }

    auto spawn_voice = [&](const uint8_t* elem, const SampleRecord* rec) -> bool {
        int voice_index = -1;
        for (int i = 0; i < 512; ++i) {
            const uint32_t mask = params_.active_mask[static_cast<size_t>(i >> 5)];
            if ((mask & (1u << (i & 31))) == 0) {
                voice_index = i;
                break;
            }
        }
        if (voice_index < 0) {
            voice_index = select_steal_candidate(params_);
            if (voice_index < 0) {
                voice_index = 0;
            } else {
                steal_voice(params_, voice_index);
                voice_note_[static_cast<size_t>(voice_index)] = -1;
                voice_channel_[static_cast<size_t>(voice_index)] = -1;
            }
        }
        VoiceParamState* voice = params_.voices[static_cast<size_t>(voice_index)];
        if (voice == nullptr) {
            return false;
        }
        init_note_template(*voice, envelope_rate_scale(params_.rate_hz), elem, note, part, velocity, *params_.tables);
        {
            uint32_t a = rec->a_before;
            if (elem != nullptr) {
                const uint32_t pitch_term =
                    static_cast<uint32_t>(elem[76]) |
                    (static_cast<uint32_t>(elem[75]) << 7);
                a = a > pitch_term ? a - pitch_term : 0;
            }
            put_u32(*voice, 320, a);
            put_u32(*voice, 324, rec->b_after);
            put_u32(*voice, 328, rec->anchor);
        }
        uint32_t flags = get_u32(*voice, 24);
        voice->bytes[25] &= static_cast<uint8_t>(~2u);
        if (rec->is_8bit()) {
            flags &= ~0x200u;
        } else {
            flags |= 0x200u;
        }
        put_u32(*voice, 24, flags);
        put_u32(*voice, 52, static_cast<uint32_t>(rec->flags12 & 0x3Fu) << 9);
        const int element_tune = elem != nullptr
            ? static_cast<int>(elem[14]) - 64
            : 0;
        int pitch_cents =
            is_drum
                ? drum_pitch_cents
                : 100 * (note + (elem != nullptr ? static_cast<int>(elem[13]) - 64 : 0) -
                         static_cast<int>(rec->base_key_candidate)) +
                      static_cast<int>(static_cast<int8_t>(rec->tone_candidate)) +
                      element_tune;
        if (!is_drum && elem != nullptr) {
            pitch_cents += melodic_pitch_eg_cents(elem, part, note, velocity);
        }
        if (drum_override != nullptr) {
            if ((drum_override->mask & (1u << 4)) != 0) {
                pitch_cents += (static_cast<int>(drum_override->pitch_coarse) - 64) * 100;
            }
            if ((drum_override->mask & (1u << 5)) != 0) {
                pitch_cents += static_cast<int>(drum_override->pitch_fine) - 64;
            }
        }
        const int sound117 = is_drum ? 128 : melodic_sound117(pre_info, elem, note);
        const int sound118 = is_drum ? 0 : melodic_sound118(elem, velocity);
        uint32_t gain = part_gain_index(part, sound117, sound118, 0);
        if (drum_override != nullptr && (drum_override->mask & (1u << 6)) != 0) {
            PartState level_part = part;
            level_part.volume = drum_override->level;
            level_part.expression = 127;
            level_part.soft_pedal = 0;
            gain = part_gain_index(level_part);
        }
        put_u32(*voice, 76, gain);
        put_u32(*voice, 244, gain);
        uint32_t left = 64, right = 64;
        const int pan = (drum_override != nullptr && (drum_override->mask & (1u << 7)) != 0)
            ? drum_override->pan : part.pan;
        part_pan_levels(pan, left, right);
        put_u32(*voice, 80, left);
        put_u32(*voice, 84, right);
        put_u32(*voice, 248, left);
        put_u32(*voice, 252, right);
        const uint8_t rev_send =
            (drum_override != nullptr && (drum_override->mask & (1u << 8)) != 0)
                ? drum_override->reverb_send : part.reverb_send;
        const uint8_t cho_send =
            (drum_override != nullptr && (drum_override->mask & (1u << 9)) != 0)
                ? drum_override->chorus_send : part.chorus_send;
        const uint8_t var_send =
            (drum_override != nullptr && (drum_override->mask & (1u << 10)) != 0)
                ? drum_override->variation_send : part.variation_send;
        put_u32(*voice, 104, static_cast<uint32_t>(kSendLevel[rev_send & 0x7Fu]) * 8u);
        // S-YXG50's chorus-send path indexes byte_4F418 with CC93/2.
        put_u32(*voice, 112,
                static_cast<uint32_t>(kSendLevel[(cho_send >> 1) & 0x7Fu]) * 8u);
        put_u32(*voice, 116, static_cast<uint32_t>(kSendLevel[var_send & 0x7Fu]) * 8u);
        if (!is_drum && elem != nullptr && params_.tables != nullptr) {
            const MelodicFilter filter =
                compute_melodic_filter(elem, part, note, velocity, *params_.tables);
            put_u32(*voice, 72, filter.cutoff_field);
            put_u32(*voice, 124, filter.coefficient_bits);
            uint32_t voice_flags = get_u32(*voice, 24);
            if (filter.filter_type == 4) {
                voice_flags |= 0x4000u;
            } else {
                voice_flags &= ~0x4000u;
            }
            put_u32(*voice, 24, voice_flags);
        }
        const int total_pitch_cents = pitch_cents + part_pitch_offset_cents(part);
        const uint16_t pitch_word = pitch_word_from_cents(total_pitch_cents);
        put_u32(*voice, 340, pitch_word);
        put_u32(*voice, 60, pitch_rate_from_word(pitch_word, params_.rate_hz));
        params_.pending_frames[static_cast<size_t>(voice_index)] = params_.pending_initial;
        start_voice(params_, voice_index);
        voice_release_base_[static_cast<size_t>(voice_index)] =
            is_drum ? static_cast<uint8_t>(drum_release_base)
                    : (elem != nullptr ? elem[72] : 0);
        if (is_drum) {
            voice_sound106_[static_cast<size_t>(voice_index)] = 0;
            voice_drum_[static_cast<size_t>(voice_index)] = 1;
        } else {
            int sound106 = 0;
            if (elem != nullptr) {
                sound106 = (16 * (static_cast<int>(elem[66]) - 64) *
                            (note - static_cast<int>(elem[67]))) /
                           256;
            }
            voice_sound106_[static_cast<size_t>(voice_index)] =
                static_cast<int8_t>(sound106);
            voice_drum_[static_cast<size_t>(voice_index)] = 0;
        }
        voice_note_[static_cast<size_t>(voice_index)] = static_cast<int16_t>(note);
        voice_channel_[static_cast<size_t>(voice_index)] = static_cast<int8_t>(channel);
        voice_base_pitch_cents_[static_cast<size_t>(voice_index)] =
            static_cast<int16_t>(pitch_cents);
        voice_pending_release_[static_cast<size_t>(voice_index)] = 0;
        voice_held_sustain_[static_cast<size_t>(voice_index)] = 0;
        voice_held_sostenuto_[static_cast<size_t>(voice_index)] = 0;
        voice_sostenuto_captured_[static_cast<size_t>(voice_index)] = 0;
        return true;
    };

    bool started = false;
    for (int i = 0; i < element_count; ++i) {
        if (spawn_voice(elements[static_cast<size_t>(i)],
                        records[static_cast<size_t>(i)])) {
            started = true;
        }
    }
    return started;
}

void NativeEngine::note_off(int channel, int note) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    const PartState& part = parts_[static_cast<size_t>(channel)];
    for (int i = 0; i < 512; ++i) {
        if (voice_note_[static_cast<size_t>(i)] != note ||
            voice_channel_[static_cast<size_t>(i)] != channel) {
            continue;
        }
        voice_note_[static_cast<size_t>(i)] = -1;
        const bool sustain = part.sustain != 0;
        const bool sostenuto =
            part.sostenuto != 0 && voice_sostenuto_captured_[static_cast<size_t>(i)] != 0;
        if (sustain || sostenuto) {
            voice_pending_release_[static_cast<size_t>(i)] = 1;
            voice_held_sustain_[static_cast<size_t>(i)] = sustain ? 1 : 0;
            voice_held_sostenuto_[static_cast<size_t>(i)] = sostenuto ? 1 : 0;
        } else {
            release_voice(i, channel);
        }
    }
}

bool NativeEngine::render_block(int frames, int16_t* pcm, int ratio,
                                int master_l, int master_r) {
    if (frames <= 0 || pcm == nullptr) {
        return true;
    }
    if (temp_.size() < static_cast<size_t>(frames) * 2) {
        temp_.resize(static_cast<size_t>(frames) * 2);
    }
    return render_engine_block(params_, env_, frames, ring_.data(), ring_states_,
                               out_state_, temp_.data(), pcm, ratio, master_l,
                               master_r, &effects_, &effect_state_);
}

}  // namespace sxg
