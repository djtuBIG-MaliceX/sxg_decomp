#include "sxg_engine.hpp"
#include "sxg_effect_presets.hpp"
#include "sxg_effect_sync.hpp"
#include "sxg_sysex_tables.hpp"

#include "sxg_pitch_table.hpp"
#include "sxg_velocity_tables.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace sxg {

namespace {
// Original CC91 send-level table (byte_4F418). The voice field at +104 is
// this byte scaled by 8.
// sub_3A883 key-on delay table (byte_503C8), indexed by MIDI note.  The
// driver applies the delayed element-74 amplitude target after this countdown.
constexpr uint8_t kKeyOnDelayTable[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 150, 5, 5, 5, 5, 8, 5,
    5, 5, 5, 8, 5, 10, 10, 5, 5, 20, 5, 23, 5, 20, 28, 18,
    15, 70, 13, 103, 70, 118, 5, 40, 5, 75, 48, 125, 5, 8, 5, 10,
    10, 18, 30, 15, 20, 5, 5, 5, 10, 5, 8, 5, 5, 5, 8, 8,
    5, 60, 5, 20, 83, 5, 5, 5, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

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
};constexpr uint8_t kPanLeftTable[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 1, 2, 2, 2, 2, 2, 2, 2, 2, 4, 4, 4,
    4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6, 6, 7,
    7, 7, 7, 7, 7, 8, 8, 8, 10, 10, 10, 10, 11, 11, 11, 12,
    12, 12, 13, 13, 13, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 15,
};
constexpr uint8_t kPanRightTable[128] = {
    15, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 13, 13, 13, 12, 12,
    12, 11, 11, 11, 10, 10, 10, 10, 8, 8, 8, 7, 7, 7, 7, 7,
    7, 6, 6, 6, 6, 6, 5, 5, 5, 5, 5, 5, 5, 4, 4, 4,
    4, 4, 4, 2, 2, 2, 2, 2, 2, 2, 2, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
// byte_4F498: pan compensation added to chorus/variation send values
// (sub_36F41) before they are stored as voice attenuation offsets.
constexpr uint8_t kSendPanOffset[128] = {
    0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3,
    3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 6, 6, 6, 6, 6,
    6, 7, 7, 7, 7, 7, 8, 8, 8, 8, 8, 8, 8, 9, 9, 9,
    9, 9, 9, 12, 12, 12, 12, 12, 12, 12, 12, 14, 16, 16, 16, 16,
    16, 16, 16, 16, 14, 12, 12, 12, 12, 12, 12, 12, 12, 9, 9, 9,
    9, 9, 9, 8, 8, 8, 8, 8, 8, 8, 7, 7, 7, 7, 7, 6,
    6, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3, 3, 3,
    3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0,
};

constexpr uint8_t kElementPanOffset[15] = {
    0, 10, 19, 28, 37, 46, 55, 64, 73, 82, 91, 100, 109, 118, 127
};


int part_effective_level(const PartState& p, int master_volume = 127) {
    if (master_volume <= 0 || p.volume == 0 || p.expression == 0) {
        return 0;
    }
    int level = ((master_volume + 1) * (static_cast<int>(p.volume) + 1)) >> 7;
    if (level == 0) level = 1;
    level = (level * (static_cast<int>(p.expression) + 1)) >> 7;
    if (level == 0) level = 1;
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

// byte_511E0 (CC72 release-time curve from sxgxgwdm.sys .rdata).
constexpr uint8_t kReleaseCurve[96] = {
    46, 46, 45, 44, 44, 43, 42, 41, 41, 41, 40, 39, 38, 37, 36, 35,
    34, 34, 33, 33, 33, 32, 32, 31, 31, 30, 30, 29, 29, 28, 28, 27,
    27, 26, 26, 25, 25, 25, 24, 24, 23, 23, 22, 22, 21, 21, 20, 20,
    20, 19, 18, 18, 17, 17, 17, 16, 16, 15, 14, 14, 14, 13, 13, 12,
    12, 11, 11, 10, 10, 9, 9, 9, 8, 8, 7, 7, 6, 6, 5, 5,
    4, 4, 3, 3, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
};

// sub_35F74 / sub_35ED7: filter velocity and key scaling offsets.
int filter_velocity_offset(const uint8_t* elem, const PartState& p, int velocity) {
    const uint8_t* curve =
        static_cast<int8_t>(elem[5]) < 0 ? kFilterCurveB : kFilterCurveA;
    const int sensitivity = static_cast<int>(elem[42]) - 64;
    int v6 = 0;
    if (sensitivity != 0) {
        if (p.soft_pedal != 0 && sensitivity >= 0) {
            int v3 = velocity - 32;
            if (v3 <= 0) v3 = 1;
            v6 = 36 * sensitivity * (128 - curve[v3]);
        } else if (sensitivity < 0) {
            v6 = -36 * sensitivity * curve[velocity & 0x7F];
        } else {
            v6 = 36 * sensitivity * (128 - curve[velocity & 0x7F]);
        }
    }
    return (v6 >> 7) & 0xFF;
}

int filter_key_offset(const uint8_t* elem, int note) {
    const int delta = static_cast<int>(elem[44]) - 64;
    if (delta == 0) return 0;
    const int value = 16 * delta * (note - static_cast<int>(elem[45]));
    // sub_361D5 stores the low byte into work-item +91; sub_35F12 then
    // adds it through a signed char, so negative offsets stay negative.
    return static_cast<int8_t>((value >> 8) & 0xFF);
}

int filter_velocity_scale(const uint8_t* elem, int velocity) {
    const int delta = static_cast<int>(elem[43]) - 64;
    if (delta == 0) return 0;
    const int v = 16 * delta;
    const int value = v < 0 ? -(v * (128 - velocity)) : v * velocity;
    // sub_35ED7 returns BYTE1(v7) as a signed char.
    return static_cast<int8_t>((value >> 8) & 0xFF);
}

// sub_35F12: filter EG rate from element level byte and part time.
int filter_eg_rate(const uint8_t* elem, const FilterEgState& state,
                   int level_byte, int part_time) {
    int a1 = static_cast<int8_t>(level_byte);
    if (part_time != 64) {
        const int v3 = kResonanceClamp[part_time & 0x7F];
        const bool keep = part_time <= 64 ? (a1 >= v3) : (a1 <= v3);
        if (!keep) a1 = v3;
    }
    if (a1 >= 63) return static_cast<int16_t>(0x8000);
    // sub_35F12 keeps v4/v5 in char temporaries (8-bit signed wrap).  A
    // negative key offset for notes below the split point must not become
    // an unsigned 254 and force the rate to the instant 0x8000 entry.
    int8_t v4 = static_cast<int8_t>(
        static_cast<uint8_t>(state.key_scale) +
        static_cast<uint8_t>(static_cast<int8_t>(a1)));
    if (v4 < 0) v4 = 0;
    int v5;
    if (v4 < 63) {
        int8_t tmp = static_cast<int8_t>(
            static_cast<uint8_t>(state.vel_scale) + v4);
        if (tmp < 0) tmp = 0;
        v5 = tmp > 62 ? 62 : tmp;
    } else {
        v5 = 63;
    }
    return static_cast<int16_t>(kFilterTime[v5]);
}

// sub_35FE9: filter EG target level from element level byte.
int16_t filter_eg_target(const FilterEgState& state, int level_byte) {
    const int v = 2 * level_byte - 128;
    const int value = (v - ((v * static_cast<int>(state.vel_curve)) >> 8)) << 6;
    return static_cast<int16_t>(value);
}

void filter_eg_set_target(FilterEgState& s, int level_byte) {
    const int16_t target = filter_eg_target(s, level_byte);
    const bool rising = s.level <= target;
    s.target = target;
    if (!rising && s.rate != static_cast<int16_t>(0x8000)) {
        s.rate = static_cast<int16_t>(-s.rate);
    }
}

FilterEgState make_filter_eg(const uint8_t* elem, const PartState& p,
                             int note, int velocity) {
    FilterEgState s;
    if (elem == nullptr) return s;
    s.elem = elem;
    s.note = static_cast<uint8_t>(note);
    s.velocity = static_cast<uint8_t>(velocity);
    s.vel_curve = filter_velocity_offset(elem, p, velocity);
    s.key_scale = filter_key_offset(elem, note);
    s.vel_scale = filter_velocity_scale(elem, velocity);
    int attack = static_cast<int>(p.attack_time);
    if (attack < 64 && elem[51] < elem[50]) attack = 64;
    s.rate = filter_eg_rate(elem, s, elem[46], attack);
    if (s.rate == static_cast<int16_t>(0x8000)) {
        s.target = filter_eg_target(s, elem[51]);
        s.level = s.target;
    } else {
        s.level = filter_eg_target(s, elem[50]);
        filter_eg_set_target(s, elem[51]);
    }
    s.stage = 0;
    s.initialized = true;
    return s;
}

void filter_eg_transition(FilterEgState& s, const PartState& p) {
    const uint8_t* elem = s.elem;
    if (elem == nullptr) return;
    s.level = s.target;
    const int old = s.stage;
    s.stage = static_cast<uint8_t>(old + 1);
    if (old != 0) {
        if (old - 1 != 0) return;
    } else {
        if (elem[51] != elem[52]) {
            s.rate = filter_eg_rate(elem, s, elem[47], 64);
            filter_eg_set_target(s, elem[52]);
            return;
        }
        s.stage = 2;
    }
    if (elem[52] == elem[53]) {
        s.stage = 3;
        return;
    }
    s.rate = filter_eg_rate(elem, s, elem[48], p.decay_time);
    filter_eg_set_target(s, elem[53]);
}

void filter_eg_advance(FilterEgState& s, const PartState& p) {
    if (!s.initialized || s.elem == nullptr) return;
    if (s.stage == 3 || s.stage == 5) return;
    bool transition = false;
    if (s.rate == static_cast<int16_t>(0x8000)) {
        transition = true;
    } else {
        const int value = static_cast<int>(s.level) + static_cast<int>(s.rate);
        s.level = static_cast<int16_t>(value);
        if (s.rate < 0 ? s.level <= s.target : s.level >= s.target) {
            transition = true;
        }
    }
    if (transition) filter_eg_transition(s, p);
}

void filter_eg_release(FilterEgState& s, const PartState& p) {
    if (!s.initialized || s.elem == nullptr) return;
    const uint8_t* elem = s.elem;
    if (elem[53] == elem[54] && s.stage == 3) {
        s.stage = 5;
        return;
    }
    s.stage = 4;
    s.rate = filter_eg_rate(elem, s, elem[49], p.release_time);
    filter_eg_set_target(s, elem[54]);
}

// sub_36411: pitch EG rate from element level byte and part time.
int pitch_eg_rate(const uint8_t* elem, const PitchEgState& state,
                  int level_byte, int part_time) {
    int8_t v3 = static_cast<int8_t>(
        static_cast<int8_t>(level_byte) +
        static_cast<int8_t>(static_cast<int8_t>(64 - part_time) >> 2));
    if (v3 < 0) v3 = 0;
    if (v3 > 63) v3 = 63;
    int8_t v4 = static_cast<int8_t>(
        static_cast<uint8_t>(state.key_scale) + v3);
    if (v4 < 0) v4 = 0;
    int v5;
    if (v4 < 63) {
        int8_t v5s = static_cast<int8_t>(
            static_cast<uint8_t>(state.vel_scale) + v4);
        if (v5s < 0) v5s = 0;
        v5 = v5s > 62 ? 62 : v5s;
    } else {
        v5 = 63;
    }
    return static_cast<int16_t>(kPitchEgTable[v5]);
}

int pitch_eg_value(const PitchEgState& s, int level_byte) {
    const int delta = level_byte - 64;
    return delta != 0 ? pitch_eg_curve(s.elem, s.vel_curve, delta) : 0;
}

void pitch_eg_set_target(PitchEgState& s, int level_byte) {
    const int target = pitch_eg_value(s, level_byte);
    const bool rising = s.level <= target;
    s.target = static_cast<int16_t>(target);
    if (!rising && s.rate != static_cast<int16_t>(0x8000)) {
        s.rate = static_cast<int16_t>(-s.rate);
    }
}

PitchEgState make_pitch_eg(const uint8_t* elem, const PartState& p,
                           int note, int velocity) {
    PitchEgState s;
    if (elem == nullptr) return s;
    s.elem = elem;
    s.note = static_cast<uint8_t>(note);
    s.velocity = static_cast<uint8_t>(velocity);
    const int v8 = static_cast<int>(elem[20]) - 64;
    int sound83 = 0;
    if (v8 != 0) {
        const int a2 = 16 * v8 * (note - static_cast<int>(elem[21]));
        // sub_3666C stores the low byte of a2>>8 into work-item +83;
        // sub_36411 adds it through a signed char.
        sound83 = static_cast<int8_t>((a2 >> 8) & 0xFF);
    }
    const int v19 = static_cast<int>(elem[19]) - 64;
    int sound84 = 0;
    if (v19 != 0) {
        const int v6 = 16 * v19;
        const int v7 = v6 < 0 ? -(v6 * (128 - velocity)) : v6 * velocity;
        // sub_363D5 returns BYTE1(v7) as a signed char.
        sound84 = static_cast<int8_t>((v7 >> 8) & 0xFF);
    }
    const int v18 = static_cast<int>(elem[18]) - 64;
    int sound85 = 0;
    if (v18 != 0) {
        const int v6 = v18 <= 0 ? -36 * v18 * velocity
                                : 36 * v18 * (128 - velocity);
        sound85 = (v6 >> 7) & 0xFF;
    }
    s.key_scale = sound83;
    s.vel_scale = sound84;
    s.vel_curve = sound85;

    int attack = elem[22];
    const int peg_attack_off = static_cast<int>(p.xg_raw[0x6A]) - 64;
    if (peg_attack_off > 0) {
        const int lim = kAttackCurve[peg_attack_off < 64 ? peg_attack_off : 63];
        if (lim < attack) attack = lim;
    } else {
        attack -= peg_attack_off >> 1;
        if (attack > 63) attack = 63;
    }
    s.rate = pitch_eg_rate(elem, s, attack, p.attack_time);
    if (s.rate == static_cast<int16_t>(0x8000)) {
        s.target = static_cast<int16_t>(pitch_eg_value(s, elem[27]));
        s.level = s.target;
    } else {
        int level = pitch_eg_value(s, elem[26]);
        if (p.xg_raw[0x69] != 64) {
            level += sound_36393(static_cast<int>(p.xg_raw[0x69]) - 64,
                                 s.vel_curve);
        }
        s.level = static_cast<int16_t>(level);
        pitch_eg_set_target(s, elem[27]);
    }
    s.stage = 0;
    s.initialized = true;
    return s;
}

void pitch_eg_transition(PitchEgState& s, const PartState& p) {
    const uint8_t* elem = s.elem;
    if (elem == nullptr) return;
    const int old = s.stage;
    s.level = s.target;
    s.stage = static_cast<uint8_t>(old + 1);
    if (old != 0) {
        if (old - 1 != 0) return;
    } else {
        if (elem[27] != elem[28]) {
            s.rate = pitch_eg_rate(elem, s, elem[23], 64);
            pitch_eg_set_target(s, elem[28]);
            return;
        }
        s.stage = 2;
    }
    if (elem[28] == elem[29]) {
        s.stage = 3;
        return;
    }
    s.rate = pitch_eg_rate(elem, s, elem[24], p.decay_time);
    pitch_eg_set_target(s, elem[29]);
}

void pitch_eg_advance(PitchEgState& s, const PartState& p) {
    if (!s.initialized || s.elem == nullptr) return;
    if (s.stage == 3 || s.stage == 5) return;
    bool transition = false;
    if (s.rate == static_cast<int16_t>(0x8000)) {
        transition = true;
    } else {
        const int value = static_cast<int>(s.level) + static_cast<int>(s.rate);
        s.level = static_cast<int16_t>(value);
        if (s.rate < 0 ? s.level <= s.target : s.level >= s.target) {
            transition = true;
        }
    }
    if (transition) pitch_eg_transition(s, p);
}

void pitch_eg_release(PitchEgState& s, const PartState& p) {
    if (!s.initialized || s.elem == nullptr) return;
    const uint8_t* elem = s.elem;
    if (elem[29] == elem[30] && s.stage == 3 && p.xg_raw[0x6B] == 64) {
        s.stage = 5;
        return;
    }
    s.stage = 4;
    int v12 = elem[25];
    const int rel_off = static_cast<int>(p.xg_raw[0x6C]) - 64;
    if (rel_off > 0) {
        const int lim = kReleaseCurve[rel_off < 95 ? rel_off : 95];
        if (v12 > lim) v12 = lim;
    } else {
        v12 -= rel_off >> 1;
        if (v12 > 63) v12 = 63;
    }
    s.rate = pitch_eg_rate(elem, s, v12, p.release_time);
    int target = pitch_eg_value(s, elem[30]);
    if (p.xg_raw[0x6B] != 64) {
        target += sound_36393(static_cast<int>(p.xg_raw[0x6B]) - 64,
                              s.vel_curve);
    }
    const bool rising = s.level <= target;
    s.target = static_cast<int16_t>(target);
    if (!rising && s.rate != static_cast<int16_t>(0x8000)) {
        s.rate = static_cast<int16_t>(-s.rate);
    }
}

// Driver sub_3BE91 + sub_3BF26: convert the played key into the key used
// to select a 16-byte sample record in section 16.  Element byte 15 selects
// the key-scaling curve around element byte 16; element byte 13 is a
// signed transpose (64 = no shift); part note shift and master transpose
// are applied afterwards.
int melodic_sample_lookup_key(const uint8_t* elem, int note,
                              int note_shift, int transpose) {
    if (elem == nullptr) {
        return 0;
    }
    const int center = static_cast<int>(static_cast<int8_t>(elem[16]));
    const int scale_index = static_cast<int>(elem[15]);
    int key = center;
    if (scale_index != 5) {
        if (scale_index == 0) {
            key = note;
        } else {
            static constexpr int kPitchKeyScale[8] = {
                100, 50, 20, 10, 5, 0, 0, 0};
            const int pct = kPitchKeyScale[scale_index & 7];
            const int delta = note - center;
            const int product = delta * pct;
            if (delta >= 0) {
                key = product / 100 + center;
            } else {
                const int magnitude = -product;
                const int quotient = magnitude / 100;
                const int remainder = magnitude % 100;
                key = center - quotient - (remainder != 0 ? 1 : 0);
            }
        }
    }
    key += static_cast<int>(elem[13]) - 64 + note_shift + transpose;
    if (key < 0) key = 0;
    if (key > 127) key = 127;
    return key;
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

void put_u32(VoiceParamState& v, int off, uint32_t value);
uint32_t get_u32(const VoiceParamState& v, int off);

// byte_4F018: filter cutoff smoothing rate-index curve (driver .rdata).
constexpr uint8_t kFilterSmoothDelta[128] = {
    34, 42, 47, 50, 52, 55, 57, 58, 59, 60, 61, 63, 64, 65, 65, 66,
    66, 67, 68, 68, 69, 69, 70, 71, 71, 72, 72, 73, 73, 73, 74, 74,
    74, 74, 75, 75, 75, 76, 76, 76, 77, 77, 77, 77, 78, 78, 78, 79,
    79, 79, 79, 80, 80, 80, 81, 81, 81, 81, 81, 81, 81, 82, 82, 82,
    82, 82, 82, 82, 83, 83, 83, 83, 83, 83, 84, 84, 84, 84, 84, 84,
    84, 85, 85, 85, 85, 85, 85, 85, 86, 86, 86, 86, 86, 86, 86, 87,
    87, 87, 87, 87, 87, 87, 88, 88, 88, 88, 88, 88, 89, 89, 89, 89,
    89, 89, 89, 89, 89, 89, 89, 89, 89, 89, 89, 89, 89, 89, 89, 89,
};

struct MelodicFilter {
    uint32_t cutoff_field = 0x07C00000u;
    uint32_t coefficient_bits = 0x3FB00000u;
    int filter_type = 1;
    int part_offset = 0;
    int cutoff_code = 1;
};

int part_aftertouch_filter_units(const PartState& p, int note);

MelodicFilter compute_melodic_filter(const uint8_t* elem, const PartState& p,
                                     int note, int velocity,
                                     const ParamTables& tables,
                                     int filter_eg_offset = 0,
                                     bool has_filter_eg = false) {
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
    const int part_aftertouch = part_aftertouch_filter_units(p, note);
    const int dynamic_offset = has_filter_eg ? filter_eg_offset : sound28;
    // sub_35D9D clamps the base+dynamic cutoff (sound26 + filter-EG/velocity
    // offset) to 4095 before adding the part brightness/controller offset.
    // Clamping only the final sum lets a low CC74 offset pull a saturated
    // base cutoff down instead of leaving it closed by the part offset.
    int base_cutoff = sound26 + dynamic_offset;
    if (base_cutoff > 4095) base_cutoff = 4095;
    int cutoff = part_cutoff + part_aftertouch + base_cutoff;
    if (cutoff <= 2048) cutoff = 1;
    if (cutoff > 4095) cutoff = 4095;
    result.part_offset = part_cutoff + part_aftertouch;
    result.cutoff_code = cutoff;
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

MelodicFilter compute_drum_filter(const PartState& p, int note,
                                  const uint8_t* desc,
                                  const ParamTables& tables,
                                  const NativeEngine::DrumSetupOverride* d,
                                  bool xg_mode) {
    MelodicFilter result;
    // XG NRPN 14/15 and SysEx drum setup replace the neutral 64 override
    // values stored in the driver's per-note drum setup records. In GS
    // mode (sub_35B96/sub_35BCE) the override byte itself is the index.
    const int desc11 = desc != nullptr ? static_cast<int>(desc[11]) : 127;
    int cutoff_index = desc11;
    if (xg_mode) {
        const int cutoff_override =
            (d != nullptr && (d->mask & 1u) != 0) ? static_cast<int>(d->cutoff) : 64;
        cutoff_index = desc11 + cutoff_override - 64;
    } else if (d != nullptr && (d->mask & 1u) != 0) {
        cutoff_index = static_cast<int>(d->cutoff);
    }
    if (cutoff_index < 0) cutoff_index = 0;
    if (cutoff_index > 127) cutoff_index = 127;
    int cutoff = static_cast<int>(kFilterBase[static_cast<size_t>(cutoff_index)]) +
                 16 * (static_cast<int>(p.brightness) - 64) +
                 part_aftertouch_filter_units(p, note);
    if (cutoff <= 2048) cutoff = 1;
    if (cutoff > 4095) cutoff = 4095;
    result.part_offset = 16 * (static_cast<int>(p.brightness) - 64) +
                         part_aftertouch_filter_units(p, note);
    result.cutoff_code = cutoff;
    const int word_cutoff = cutoff & 0x7FF;

    const int desc12 = desc != nullptr ? static_cast<int>(desc[12]) : 16;
    int resonance_index = desc12;
    if (xg_mode) {
        const int resonance_override =
            (d != nullptr && (d->mask & 2u) != 0) ? static_cast<int>(d->resonance) : 64;
        resonance_index = desc12 + resonance_override - 64;
        if (resonance_index < 0) resonance_index = 0;
        if (resonance_index > 127) resonance_index = 127;
    } else if (d != nullptr && (d->mask & 2u) != 0) {
        resonance_index = static_cast<int>(d->resonance);
    }
    if (resonance_index < 0) resonance_index = 0;
    if (resonance_index > 127) resonance_index = 127;
    const int v6c = resonance_index >> 1;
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
                         int sound118 = 5, int sound119 = 0,
                         int master_volume = 127) {
    const int level = part_effective_level(p, master_volume);
    int v10 = sound117;
    if (level == 0) {
        v10 = 0;
    } else {
        int scaled = (sound117 * level) >> 7;
        if (scaled == 0) scaled = 1;
        v10 = scaled;
    }
    if (v10 < 0) v10 = 0;
    if (v10 > 127) v10 = 127;
    int v12 = sound118 +
              static_cast<int>(kAttenTable[static_cast<size_t>(v10)]);
    if (v12 < 0) v12 = 0;
    if (v12 > 127) v12 = 127;
    // Voice field 76 is an attenuation index: lower values are louder.
    uint32_t gain = static_cast<uint32_t>(16 * v12);
    if (sound119 > 0) {
        // MW/CAT/AC amplitude control is a percentage curve: the upper half
        // boosts nearly exponentially (probed values 64/96/127 give
        // 1.0/2.85/3.4x RMS), while the lower half attenuates to silence at 0.
        const int inv = 127 - sound119;
        const long long inv2 = static_cast<long long>(inv) * inv;
        const long long inv4 = inv2 * inv2;
        const int reduction = 127 - static_cast<int>(
            (127LL * inv4) / (127LL * 127 * 127 * 127));
        gain = (gain * static_cast<uint32_t>(127 - reduction)) / 127u;
    } else if (sound119 < 0) {
        int add = -sound119;
        if (add > 127) add = 127;
        const uint32_t headroom = gain < 2032u ? 2032u - gain : 0u;
        gain += (headroom * static_cast<uint32_t>(add)) / 127u;
    }
    return gain;
}

void part_pan_levels(int pan, const uint8_t* elem,
                     uint32_t& left, uint32_t& right) {
    pan = pan < 0 ? 0 : (pan > 127 ? 127 : pan);
    int element_pan = 64;
    if (elem != nullptr) {
        const int code = elem[65] & 0x7F;
        if (code < 15) {
            element_pan = kElementPanOffset[code];
        }
    }
    // sub_35503 stores the element pan position in voice+122; sub_35D37
    // adds the part-pan nibble (byte_50C98 / byte_50D17) to the element pan
    // tables (byte_4EF10 / byte_4EF8F) indexed by element pan only.
    int l = static_cast<int>(kPanNibble[pan]) +
            static_cast<int>(kPanLeftTable[element_pan]);
    int r = static_cast<int>(kPanNibble[127 - pan]) +
            static_cast<int>(kPanRightTable[element_pan]);
    if (l > 15) l = 15;
    if (r > 15) r = 15;
    left = 32u * static_cast<uint32_t>(l);
    right = 32u * static_cast<uint32_t>(r);
}

int part_pitch_offset_cents(const PartState& p) {
    const int bend = static_cast<int>(p.pitch_bend_cents);
    auto pitch_ctrl = [](uint8_t control, uint8_t value) -> int {
        int c = static_cast<int>(control) - 64;
        if (c < -24) c = -24;
        if (c > 24) c = 24;
        return (c * static_cast<int>(value) * 100) / 127;
    };
    const int mod_pitch =
        pitch_ctrl(p.xg_raw[0x1D], p.modulation) +
        pitch_ctrl(p.xg_raw[0x5A], p.ac_value[0]) +
        pitch_ctrl(p.xg_raw[0x61], p.ac_value[1]);
    return bend + mod_pitch + static_cast<int>(p.fine_tune_cents) +
           static_cast<int>(p.coarse_tune_semitones) * 100 +
           static_cast<int>(p.detune);
}

int part_aftertouch_pitch_cents(const PartState& p, int note) {
    auto clamp_ctrl = [](int v) { return v < -24 ? -24 : (v > 24 ? 24 : v); };
    int cents = 0;
    if (p.channel_pressure != 0) {
        const int ctrl = clamp_ctrl(static_cast<int>(p.xg_raw[0x4D]) - 64);
        cents += (ctrl * static_cast<int>(p.channel_pressure) * 100) / 127;
    }
    if (note >= 36 && note <= 97 &&
        p.poly_pressure[static_cast<size_t>(note)] != 0) {
        const int ctrl = clamp_ctrl(static_cast<int>(p.xg_raw[0x53]) - 64);
        cents += (ctrl * static_cast<int>(p.poly_pressure[static_cast<size_t>(note)]) * 100) / 127;
    }
    return cents;
}

int part_aftertouch_amp_atten(const PartState& p, int note) {
    int amp = 0;
    auto amp_ctrl = [](uint8_t control, uint8_t value) -> int {
        return ((static_cast<int>(control) - 64) * static_cast<int>(value)) / 127;
    };
    const int bend_delta = static_cast<int>(p.pitch_bend) - 8192;
    if (bend_delta != 0) {
        const int bend_value = bend_delta / 64;
        amp += ((static_cast<int>(p.xg_raw[0x25]) - 64) * bend_value) / 127;
    }
    amp += amp_ctrl(p.xg_raw[0x1F], p.modulation);
    amp += amp_ctrl(p.xg_raw[0x5C], p.ac_value[0]);
    amp += amp_ctrl(p.xg_raw[0x63], p.ac_value[1]);
    if (p.channel_pressure != 0) {
        amp += ((static_cast<int>(p.xg_raw[0x4F]) - 64) *
                static_cast<int>(p.channel_pressure)) / 127;
    }
    if (note >= 36 && note <= 97 &&
        p.poly_pressure[static_cast<size_t>(note)] != 0) {
        amp += ((static_cast<int>(p.xg_raw[0x55]) - 64) *
                static_cast<int>(p.poly_pressure[static_cast<size_t>(note)])) / 127;
    }
    return amp < -127 ? -127 : (amp > 127 ? 127 : amp);
}

int part_aftertouch_filter_units(const PartState& p, int note) {
    int units = 0;
    // sub_35C45 / sub_35D9D direct filter matrix: values are cutoff words
    // (0..4095), not the small normalized offsets used by the old port.
    const int bend_delta = static_cast<int>(p.pitch_bend) - 8192;
    if (bend_delta != 0) {
        units += (bend_delta * (static_cast<int>(p.xg_raw[0x24]) - 64)) >> 8;
    }
    auto filter_ctrl = [&units](uint8_t control, uint8_t value) {
        if (value == 0) return;
        const int ctrl = static_cast<int>(control) - 64;
        if (ctrl != 0) units += (ctrl * static_cast<int>(value)) >> 2;
    };
    filter_ctrl(p.xg_raw[0x1E], p.modulation);
    filter_ctrl(p.xg_raw[0x4E], p.channel_pressure);
    filter_ctrl(p.xg_raw[0x5B], p.ac_value[0]);
    filter_ctrl(p.xg_raw[0x62], p.ac_value[1]);
    if (note >= 36 && note <= 97) {
        filter_ctrl(p.xg_raw[0x54], p.poly_pressure[static_cast<size_t>(note)]);
    }
    return units;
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


constexpr uint32_t kTable480D0[4] = {0, 0, 0x07FFFFFFu, 0x07FFFFFFu};
constexpr uint32_t kTable480F0[4] = {0, 0x03FFFFFFu, 0xFBFFFFFFu, 0xF8000000u};
// Driver tables used to turn element LFO bytes into voice LFO fields:
// byte_4EE68 (wave selector), byte_4F698 (filter depth), byte_4F8D0
// (speed index).  Values match sxgxgwdm.sys .rdata.
constexpr uint8_t kLfoWaveSelect[8] = {0, 64, 64, 64, 0, 0, 20, 0};
constexpr uint8_t kLfoFilterDepth[32] = {
    0, 2, 4, 8, 12, 16, 24, 32, 40, 48, 56, 64, 80, 96, 112, 127,
    0, 6, 12, 18, 24, 30, 36, 42, 50, 58, 64, 72, 80, 88, 96, 104,
};
constexpr uint8_t kLfoSpeedMap[64] = {
    0, 9, 16, 20, 24, 26, 28, 30, 32, 33, 34, 35, 36, 37, 38, 39,
    40, 41, 41, 42, 42, 42, 43, 43, 44, 44, 45, 45, 46, 46, 47, 47,
    48, 48, 49, 49, 49, 49, 49, 50, 50, 50, 50, 51, 51, 51, 51, 52,
    52, 52, 52, 53, 53, 53, 53, 54, 54, 54, 54, 55, 55, 55, 55, 56,
};
// Driver tables byte_4E110/byte_4E190 (part vibrato depth -> element LFO
// pitch depth), byte_4F6A8/byte_4F728 (controller LFO PMOD -> pitch depth)
// and byte_4F7A8 (minimum pitch depth index -> voice LFO depth byte).
constexpr uint8_t kLfoVibratoDepthXG[128] = {
    193, 193, 193, 193, 193, 199, 199, 199, 199, 199, 199, 199, 199, 199, 199, 208,
    208, 208, 208, 208, 208, 208, 208, 208, 208, 212, 212, 212, 212, 212, 212, 212,
    212, 212, 212, 212, 212, 225, 225, 225, 225, 225, 225, 225, 225, 225, 225, 225,
    225, 225, 232, 232, 232, 232, 232, 241, 241, 241, 241, 241, 244, 247, 249, 251,
    0, 5, 7, 9, 12, 15, 15, 15, 15, 15, 24, 24, 24, 24, 24, 31,
    31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 44, 44, 44, 44,
    44, 44, 44, 44, 44, 44, 44, 44, 48, 48, 48, 48, 48, 48, 48, 48,
    48, 48, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 63, 63, 63, 63,
};
constexpr uint8_t kLfoVibratoDepthGS[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 1, 1, 2, 2, 3, 3, 4, 5, 5, 6, 6, 7, 8, 8, 9,
    9, 10, 10, 11, 12, 12, 13, 14, 14, 15, 15, 16, 17, 18, 18, 19,
    19, 20, 20, 21, 22, 22, 23, 23, 24, 24, 25, 26, 26, 27, 28, 28,
    29, 30, 31, 32, 36, 38, 42, 44, 52, 63, 63, 63, 63, 63, 63, 63,
};
constexpr uint8_t kLfoPitchDepthXG[128] = {
    0, 6, 12, 18, 24, 30, 36, 42, 50, 58, 64, 72, 80, 88, 96, 104,
    112, 120, 128, 136, 144, 152, 160, 168, 176, 184, 184, 192, 192, 200, 200, 208,
    208, 216, 216, 224, 224, 224, 232, 232, 232, 240, 240, 240, 240, 240, 248, 248,
    248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248,
    248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248,
    248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248,
    248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248,
    248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248,
};
constexpr uint8_t kLfoPitchDepthGS[128] = {
    0, 6, 18, 26, 42, 46, 52, 56, 60, 72, 88, 96, 104, 112, 120, 128,
    128, 136, 144, 144, 152, 160, 160, 168, 176, 184, 184, 192, 192, 200, 200, 208,
    208, 216, 216, 224, 224, 224, 232, 232, 232, 240, 240, 240, 240, 240, 248, 248,
    248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248,
    248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248,
    248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248,
    248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248,
    248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248, 248,
};
constexpr uint8_t kLfoDelayTable[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2,
    2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4,
    4, 5, 5, 5, 5, 5, 6, 6, 6, 6, 7, 7, 7, 8, 8, 8,
    9, 9, 9, 10, 10, 10, 11, 11, 11, 12, 12, 13, 14, 15, 16, 18,
    18, 19, 19, 19, 20, 21, 22, 23, 24, 26, 28, 30, 33, 35, 38, 38,
    39, 40, 41, 41, 42, 43, 44, 44, 45, 48, 51, 55, 59, 63, 68, 72,
    77, 81, 87, 93, 99, 107, 114, 123, 131, 138, 149, 159, 168, 183, 195, 206,
};
constexpr uint8_t kLfoMinPitchDepth[256] = {
    0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30,
    32, 34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62,
    64, 64, 64, 64, 72, 72, 72, 72, 80, 80, 80, 80, 88, 88, 88, 88,
    96, 96, 96, 96, 104, 104, 104, 104, 112, 112, 112, 112, 120, 120, 120, 120,
    128, 128, 128, 128, 136, 136, 136, 136, 144, 144, 144, 144, 152, 152, 152, 152,
    160, 160, 160, 160, 168, 168, 168, 168, 176, 176, 176, 176, 184, 184, 184, 184,
    192, 192, 192, 192, 200, 200, 200, 200, 208, 208, 208, 208, 216, 216, 216, 216,
    224, 224, 224, 224, 232, 232, 232, 232, 240, 240, 240, 240, 248, 248, 248, 248,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 4,
    4, 5, 6, 7, 8, 9, 9, 10, 10, 10, 11, 11, 12, 12, 13, 13,
    14, 14, 14, 15, 15, 15, 17, 17, 17, 17, 19, 19, 19, 21, 21, 21,
    23, 23, 23, 25, 25, 25, 27, 27, 29, 29, 29, 29, 29, 31, 31, 31,
    31, 31, 31, 31, 31, 31, 31, 31, 31, 38, 38, 38, 38, 38, 38, 38,
    38, 38, 38, 38, 38, 38, 38, 46, 46, 46, 46, 46, 46, 46, 46, 46,
    46, 46, 46, 46, 53, 53, 53, 53, 53, 53, 53, 53, 63, 63, 63, 63,
};

void put_u32(VoiceParamState& v, int off, uint32_t value) {
    std::memcpy(v.bytes.data() + off, &value, sizeof(value));
}
uint32_t get_u32(const VoiceParamState& v, int off) {
    uint32_t value;
    std::memcpy(&value, v.bytes.data() + off, sizeof(value));
    return value;
}

// Driver sub_37520/sub_3736A/sub_37448 controller LFO depth matrices and
// sub_371C8/sub_37237/sub_372E8 element/voice LFO depth chains.
int part_lfo_pmod_ctrl(const PartState& p) {
    int v = 0;
    // Driver sub_37520 reads the raw 0..127 Bend LFO PMOD byte directly
    // (`*(char*)(part+38)`); it is not a 64-centered control value. Default 0
    // means pitch bend does not alter the LFO pitch-modulation depth.
    const int bend_depth = static_cast<int>(p.xg_raw[0x26]);
    if (bend_depth != 0 && p.pitch_bend != 8192) {
        int q = static_cast<int>(p.pitch_bend) / 64 - 128;
        if (q < 0) q = -q;
        v += q * bend_depth / 128;
    }
    auto add = [&v](uint8_t control, uint8_t value) {
        if (control != 0 && value != 0) {
            v += static_cast<int>(control) * static_cast<int>(value) / 128;
        }
    };
    add(p.xg_raw[0x20], p.modulation);
    add(p.xg_raw[0x50], p.channel_pressure);
    add(p.xg_raw[0x5D], p.ac_value[0]);
    add(p.xg_raw[0x64], p.ac_value[1]);
    if (v < 0) v = 0;
    if (v > 127) v = 127;
    return v;
}

int part_lfo_fmod_ctrl(const PartState& p) {
    int v = 0;
    // Driver sub_3736A uses the raw 0..127 Bend LFO FMOD byte directly.
    const int bend_depth = static_cast<int>(p.xg_raw[0x27]);
    if (bend_depth != 0) {
        int q = (static_cast<int>(p.pitch_bend) - 8192) / 256;
        if (q < 0) q = -q;
        v += bend_depth * q / 256;
    }
    auto add = [&v](uint8_t control, uint8_t value) {
        if (control != 0 && value != 0) {
            v += static_cast<int>(control) * static_cast<int>(value) / 1024;
        }
    };
    add(p.xg_raw[0x21], p.modulation);
    add(p.xg_raw[0x51], p.channel_pressure);
    add(p.xg_raw[0x5E], p.ac_value[0]);
    add(p.xg_raw[0x65], p.ac_value[1]);
    return v;
}

int part_lfo_amod_ctrl(const PartState& p) {
    int v = 0;
    // Driver sub_37448 uses the raw 0..127 Bend LFO AMOD byte directly.
    const int bend_depth = static_cast<int>(p.xg_raw[0x28]);
    if (bend_depth != 0) {
        int q = (static_cast<int>(p.pitch_bend) - 8192) / 256;
        if (q < 0) q = -q;
        v += bend_depth * q / 256;
    }
    auto add = [&v](uint8_t control, uint8_t value) {
        if (control != 0 && value != 0) {
            v += static_cast<int>(control) * static_cast<int>(value) / 1024;
        }
    };
    add(p.xg_raw[0x22], p.modulation);
    add(p.xg_raw[0x52], p.channel_pressure);
    add(p.xg_raw[0x5F], p.ac_value[0]);
    add(p.xg_raw[0x66], p.ac_value[1]);
    if (v < 0) v = 0;
    if (v > 127) v = 127;
    return v;
}

int lfo_amp_depth_index(const PartState& p, const uint8_t* elem, int note) {
    int v = part_lfo_amod_ctrl(p);
    if (note >= 36 && note <= 97 &&
        p.poly_pressure[static_cast<size_t>(note)] != 0 &&
        p.xg_raw[0x58] != 0) {
        v += static_cast<int>(p.xg_raw[0x58]) *
             static_cast<int>(p.poly_pressure[static_cast<size_t>(note)]) / 1024;
    }
    if (v > 15) v = 15;
    int elem_depth = elem != nullptr ? static_cast<int>(elem[12]) : 0;
    if (elem_depth > 15) elem_depth = 15;
    return v > elem_depth ? v : elem_depth;
}

int lfo_filter_depth_index(const PartState& p, const uint8_t* elem, int note) {
    int v = part_lfo_fmod_ctrl(p);
    if (note >= 36 && note <= 97 &&
        p.poly_pressure[static_cast<size_t>(note)] != 0 &&
        p.xg_raw[0x57] != 0) {
        v += static_cast<int>(p.xg_raw[0x57]) *
             static_cast<int>(p.poly_pressure[static_cast<size_t>(note)]) / 1024;
    }
    if (v < 0) v = 0;
    if (v > 22) v = 22;
    int elem_depth = elem != nullptr ? static_cast<int>(elem[11]) : 0;
    if (elem_depth > 31) elem_depth = 31;
    if (v != 0) {
        v = (v == 1) ? 4 : ((v + 1) >> 1) + 4;
    }
    if (v >= elem_depth) {
        int raw = 8 * kLfoFilterDepth[static_cast<size_t>(v)];
        if (raw > 0xE0) raw = -32;
        return raw & 0xE0;
    }
    return (2 * kLfoFilterDepth[static_cast<size_t>(elem_depth)]) & 0xE0;
}

int lfo_pitch_controller_depth_index(const PartState& p, int note,
                                     bool xg_mode) {
    int v = part_lfo_pmod_ctrl(p);
    if (note >= 36 && note <= 97 &&
        p.poly_pressure[static_cast<size_t>(note)] != 0 &&
        p.xg_raw[0x56] != 0) {
        v += static_cast<int>(p.xg_raw[0x56]) *
             static_cast<int>(p.poly_pressure[static_cast<size_t>(note)]) / 128;
        if (v > 127) v = 127;
    }
    const uint8_t* pitch_table =
        xg_mode ? kLfoPitchDepthXG : kLfoPitchDepthGS;
    return pitch_table[static_cast<size_t>(v) & 0x7Fu];
}

// Driver sub_32A77 target depth branch and fade step for the base pitch LFO.
// 0.022 s per work-item tick matches the measured original/VST onset for
// part and element vibrato delays.
constexpr float kLfoBaseTickSeconds = 0.022f;

struct LfoBaseSetup {
    uint16_t delay_units = 0;
    uint8_t target_depth = 0;
    uint8_t fade_step = 0;
    bool immediate = true;
};

LfoBaseSetup lfo_base_setup(const PartState& p, const uint8_t* elem,
                            bool xg_mode) {
    LfoBaseSetup out;
    if (elem == nullptr) return out;
    // sub_32A77: descriptor byte 8 delay in ~10 ms units (n*3/4 + 3),
    // combined with the part vibrato delay table (byte_4DF90).
    int elem_delay = 0;
    if (elem[8] != 0) {
        elem_delay = ((3 * static_cast<int>(elem[8])) >> 2) + 3;
    }
    const int part_delay =
        static_cast<int>(p.vibrato_delay) & 0x7F;
    const int part_table =
        static_cast<int>(kLfoDelayTable[static_cast<size_t>(part_delay)]);
    int delay = elem_delay;
    if (part_delay < 64) {
        delay = std::min(elem_delay, part_table);
    } else if (part_delay > 64) {
        delay = std::max(elem_delay, part_table);
    }
    out.delay_units = static_cast<uint16_t>(std::max(0, delay));

    const uint8_t* vib_table =
        xg_mode ? kLfoVibratoDepthXG : kLfoVibratoDepthGS;
    const int v8 = vib_table[static_cast<size_t>(p.vibrato_depth) & 0x7Fu];
    const int v9 = static_cast<int>(elem[10]);
    const bool doubled = v8 >= v9 || (elem[5] & 7u) >= 2u;
    int target;
    if (doubled) {
        target = (2 * v8) & 0xFF;
    } else if (xg_mode) {
        int tmp = v9 + v8;
        if (tmp < 0) tmp = 0;
        target = tmp & 0xFF;
    } else {
        // GS mode keeps the descriptor depth directly (sub_32A77).
        target = v9 & 0xFF;
    }
    int step = target / (static_cast<int>(elem[9]) + 1);
    if (step == 0) step = 1;
    const int max_step = doubled ? 5 : 20;
    if (step > max_step) step = max_step;
    out.target_depth = static_cast<uint8_t>(target);
    out.fade_step = static_cast<uint8_t>(step);
    out.immediate = (delay == 0 && elem[9] == 0);
    return out;
}

// Current work-item +100 base pitch depth after delay countdown and fade
// increments (sub_3245E). State 0 counts the delay down and transitions to
// the fade on the tick where it reaches zero; each tick after that adds the
// fade step up to the target.
uint8_t lfo_base_depth_at(const LfoBaseSetup& setup, float elapsed_seconds) {
    if (setup.immediate || setup.target_depth == 0) {
        return setup.target_depth;
    }
    if (!(elapsed_seconds > 0.0f)) return 0;
    const float adjusted = elapsed_seconds + 1e-4f;
    const int ticks =
        static_cast<int>(adjusted / kLfoBaseTickSeconds);
    if (ticks <= 0) return 0;
    int increments;
    if (setup.delay_units > 0) {
        if (ticks < static_cast<int>(setup.delay_units)) return 0;
        increments = ticks - static_cast<int>(setup.delay_units) + 1;
    } else {
        increments = ticks;
    }
    const int value = increments * static_cast<int>(setup.fade_step);
    if (value >= static_cast<int>(setup.target_depth)) {
        return setup.target_depth;
    }
    return static_cast<uint8_t>(value);
}

int lfo_speed_index(const PartState& p, const uint8_t* elem) {
    int v = elem != nullptr ? static_cast<int>(elem[7]) : 0;
    if (elem != nullptr && elem[0] == 0xFF) v = 0;
    const int rate = static_cast<int>(p.vibrato_rate) & 0x7F;
    if (rate != 64) {
        // sub_375ED indexes byte_4F828[rate + voice+101]; in XG mode
        // voice+101 is 14 (sub_37170). byte_4F828 is the second half of
        // byte_4F7A8; indices 128..141 clamp to its final value 63.
        const int index = rate + 14 < 127 ? rate + 14 : 127;
        const int limit = kLfoMinPitchDepth[128 + index];
        if (rate <= 64) {
            if (v > limit) v = limit;
        } else {
            if (v < limit) v = limit;
        }
    }
    return kLfoSpeedMap[static_cast<size_t>(v) & 0x3Fu];
}

int lfo_pitch_depth_index(const PartState& p, int note, bool xg_mode,
                          bool is_drum, uint8_t base_depth) {
    const int mapped = lfo_pitch_controller_depth_index(p, note, xg_mode);
    const int base =
        is_drum ? 0 : static_cast<int>(kLfoMinPitchDepth[base_depth]);
    return mapped > base ? mapped : base;
}

// Current pitch-LFO rate offset (voice field 56 minus field 60) for the
// phase/output already latched by the renderer's last 128-frame control
// segment. Mirrors the renderer formula without advancing field 20:
// wave = (table308[(phase & 0x6000000) >> 25] ^ phase) >> 16,
// delta = (wave * field100) >> 10.
int32_t current_pitch_lfo_delta(const VoiceParamState& voice) {
    const uint32_t flags = get_u32(voice, 24);
    if ((flags & 0x40u) != 0) return 0;
    const uint32_t phase = get_u32(voice, 20) & 0x7FFFFFFu;
    const uint32_t index = (phase & 0x6000000u) >> 25;
    // render_voice_to_ring substitutes a zero table when voice flag 0x80
    // is clear, matching sub_16DE4's 0x480C0/0x480E0 table selection.
    const uint32_t table_value =
        (flags & 0x80u) != 0 ? kTable480F0[index] : 0u;
    const int32_t wave =
        (static_cast<int32_t>(table_value) ^ static_cast<int32_t>(phase)) >> 16;
    const int32_t depth = static_cast<int32_t>(get_u32(voice, 100));
    if (depth == 0) return 0;
    return (wave * depth) >> 10;
}

void sync_lfo_gate(VoiceParamState& v) {
    uint32_t flags = get_u32(v, 24);
    if (get_u32(v, 100) != 0 || get_u32(v, 96) != 0 ||
        get_u32(v, 92) != 0) {
        flags &= ~0x40u;
    } else {
        flags |= 0x40u;
        put_u32(v, 316, 0);
        put_u32(v, 312, 0);
        put_u32(v, 20, 0);
    }
    put_u32(v, 24, flags);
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

// Driver sub_36866 portamento rate table at VA 0x4F318. Portamento advances
// at the 432/448-frame command-17 drain tick; below time 24 the driver steps
// by 2*table cents per tick, while >= 24 splits the word into a 2*high-byte
// base step plus a low-byte accumulator (see advance_portamento_tick).
constexpr uint16_t kPortaRateTable[128] = {
    1080, 1080, 840, 600, 480, 420, 360, 304,
    240, 228, 210, 193, 183, 165, 150, 135,
    120, 113, 103, 93, 84, 74, 65, 57,
    11520, 11040, 10560, 10080, 9600, 9120, 8640, 8160,
    7680, 7440, 7200, 6960, 6720, 6480, 6240, 6000,
    5760, 5520, 5280, 5040, 4800, 4560, 4320, 4080,
    3840, 3760, 3680, 3600, 3520, 3440, 3360, 3280,
    3200, 3120, 3040, 2960, 2880, 2800, 2720, 2640,
    2560, 2480, 2400, 2320, 2240, 2160, 2080, 2000,
    1920, 1840, 1760, 1680, 1600, 1520, 1440, 1360,
    1280, 1216, 1152, 1088, 1024, 960, 896, 832,
    768, 744, 720, 696, 672, 648, 624, 600,
    576, 552, 528, 504, 480, 456, 432, 408,
    384, 368, 352, 336, 320, 304, 288, 272,
    256, 240, 224, 208, 192, 176, 160, 144,
    128, 112, 96, 80, 64, 48, 32, 16
};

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
                        int velocity, const ParamTables& tables,
                        bool xg_mode, bool is_drum, uint8_t lfo_base_depth) {
    v.bytes.fill(0);
    const struct { int off; uint32_t value; } fields[] = {
        {24, 0x000800C2u}, {60, 0x000073B0u}, {64, 0x03FF0000u},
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
        const uint8_t lfo_wave = kLfoWaveSelect[elem[5] & 7u];
        if ((lfo_wave & 0x40u) != 0) {
            flags |= 0x80u;
            put_u32(v, 304, 0x000480D0u);
            put_u32(v, 308, 0x000480F0u);
        } else {
            flags &= ~0x80u;
            put_u32(v, 304, 0x000480C0u);
            put_u32(v, 308, 0x000480E0u);
        }
        const uint32_t lfo_speed = static_cast<uint32_t>(lfo_speed_index(part, elem));
        put_u32(v, 300,
                rate_scale * tables.table47d40[static_cast<size_t>(lfo_speed) & 0x3Fu]);
        const int amp_depth = lfo_amp_depth_index(part, elem, note);
        const int filter_depth = lfo_filter_depth_index(part, elem, note);
        const int pitch_depth = lfo_pitch_depth_index(
            part, note, xg_mode, is_drum, lfo_base_depth);
        put_u32(v, 344, static_cast<uint32_t>(pitch_depth));
        put_u32(v, 348, static_cast<uint32_t>(32 * amp_depth));
        put_u32(v, 352, static_cast<uint32_t>(4 * filter_depth));
        const bool double_depth = (flags & 0x80u) != 0;
        const int depth_scale = double_depth ? 2 : 1;
        put_u32(v, 92,
                static_cast<uint32_t>(depth_scale * 32 * amp_depth));
        put_u32(v, 96,
                static_cast<uint32_t>(depth_scale * 4 * filter_depth));
        if (get_u32(v, 100) != 0 || get_u32(v, 96) != 0 ||
            get_u32(v, 92) != 0) {
            flags &= ~0x40u;
        } else {
            flags |= 0x40u;
            put_u32(v, 316, 0u);
            put_u32(v, 312, 0u);
            put_u32(v, 20, 0u);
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

// XG bank-row maps from metadata sections 8 (MSB map), 9 (LSB map) and
// 10 (GM2 MSB 121 LSB map). Mirrors find_prevoice()'s mode-1 selection.
bool xg_bank_row(const Metadata& meta, uint8_t bank_msb, uint8_t bank_lsb,
                 uint8_t* row, bool basic_voice_map = false) {
    if (bank_msb == 121) {
        return metadata_map_byte(meta, 10, bank_lsb, basic_voice_map, row);
    }
    uint8_t mapped = 0;
    if (!metadata_map_byte(meta, 8, bank_msb, basic_voice_map, &mapped)) {
        return false;
    }
    if (mapped == 1) {
        return metadata_map_byte(meta, 9, bank_lsb, basic_voice_map, row);
    }
    *row = mapped;
    return true;
}

// Classic S-YXG50 metadata sections 0..3 hold the 128-entry drum
// program-to-kit-block maps (GS, XG bank 127, SFX bank 126, GM2/GS bank 120).
bool drum_map_block(const Metadata& meta, uint8_t voice_mode,
                    uint8_t bank_msb, uint8_t bank_lsb, int program,
                    size_t* block, bool basic_voice_map = false) {
    if (program < 0 || program >= 128) {
        return false;
    }
    size_t section = 1;
    if (meta.layout == RomLayout::SxgBig) {
        section = (voice_mode == 0) ? 0 : 1;
        if (voice_mode != 0) {
            if (bank_msb == 126) section = 2;
            else if (bank_msb == 120) section = 3;
        }
    } else if (voice_mode == 0) {
        section = 0;
    } else if (bank_msb == 126) {
        if (bank_lsb != 0) {
            *block = 20;  // sub_3AF5F '~' with nonzero LSB
            return true;
        }
        section = 2;
    } else if (bank_msb == 120) {
        section = 3;
    }
    uint8_t mapped = 0;
    if (!metadata_map_byte(meta, section, static_cast<size_t>(program),
                           basic_voice_map, &mapped)) {
        return false;
    }
    *block = mapped;
    return true;
}

bool drum_program_valid(const Metadata& meta, uint8_t voice_mode,
                        uint8_t bank_msb, uint8_t bank_lsb, int program,
                        bool basic_voice_map = false) {
    size_t block = 0;
    if (!drum_map_block(meta, voice_mode, bank_msb, bank_lsb, program, &block,
                        basic_voice_map)) {
        return false;
    }
    if (program == 0) {
        return true;
    }
    size_t base_block = 0;
    if (!drum_map_block(meta, voice_mode, bank_msb, bank_lsb, 0, &base_block,
                        basic_voice_map)) {
        return false;
    }
    return block != base_block;
}

// Dynamic drum note lookup (sub_39EDF/sub_3A916/sub_3BBE6).
// Section 4 contains 256-byte kit blocks; each word selects a descriptor in
// section 5. Descriptor bytes 19..27 hold the sample bounds/flags, while
// bytes 1/18/29 feed the pitch calculation.
int drum_delayed_decay_level(const uint8_t* desc) {
    return desc != nullptr ? (static_cast<int>(desc[15]) >> 1) : 0;
}

bool drum_lookup(const Metadata& meta, int program, int note,
                 SampleRecord& rec, int& pitch_cents, int& release_base,
                 const uint8_t** descriptor_out = nullptr,
                 uint8_t voice_mode = 1, uint8_t bank_msb = 0x7F,
                 uint8_t bank_lsb = 0, bool basic_voice_map = false) {
    if (program < 0 || program >= 128 || note < 13 || note > 91) {
        return false;
    }
    size_t block_index = 0;
    if (!drum_map_block(meta, voice_mode, bank_msb, bank_lsb, program,
                        &block_index, basic_voice_map)) {
        if (!meta.big_layout) {
            return false;
        }
        // Preserve the legacy fallback for patched big tables whose drum
        // program map row is absent.
        block_index = kDrumKitBlock[program];
    }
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
    if (!in_section(meta, 5, desc_offset, 30)) {
        return false;
    }
    const uint8_t* d =
        meta.bytes.data() + meta.section_offsets[5] + desc_offset;
    if (descriptor_out != nullptr) *descriptor_out = d;

    decode_drum_sample_record(meta, d, rec);
    rec.key_low = static_cast<uint8_t>(note);
    rec.key_high = static_cast<uint8_t>(note);
    rec.base_key_candidate = d[1];
    rec.tone_candidate = d[2];
    release_base = d[14];

    const int8_t tuning = static_cast<int8_t>(d[29]);
    const int8_t pitch_byte = static_cast<int8_t>(d[1] - 64);
    // Root key moved from +0x12 to +0x0A in the big/patched drum descriptor
    // (SXG-Create-NF, TyRUS, Vampire); RU/YmF and classic keep +0x12.
    const bool big_root = meta.layout == RomLayout::SxgBig ||
                          meta.layout == RomLayout::TyRus ||
                          meta.layout == RomLayout::Vampire;
    const int root_key = big_root ? static_cast<int>(d[10])
                                  : static_cast<int>(d[18]);
    // The generated per-key table always contributes p28[0] = p28[1] = 64.
    const int v6 = static_cast<int>(tuning) + 64 - root_key;
    pitch_cents = 100 * v6 + static_cast<int>(pitch_byte);
    return true;
}

uint32_t envelope_rate_scale(int rate_hz) {
    // dword_6E0DC after command 5 configuration in the original engine.
    if (rate_hz == 44100 || rate_hz == 33075) {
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


namespace {
int clamp7(int v) { return v < 0 ? 0 : (v > 127 ? 127 : v); }
int clamp_val(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

void kernel_2367c(float* ring, int frames, void* ctx) {
    render_effect_2367c(ring, frames, *static_cast<Effect2367cState*>(ctx));
}
void kernel_23308(float* ring, int frames, void* ctx) {
    render_effect_23308(ring, frames, *static_cast<Effect23308State*>(ctx));
}
void kernel_22e80(float* ring, int frames, void* ctx) {
    render_effect_22e80(ring, frames, *static_cast<Effect22e80State*>(ctx));
}
void kernel_22994(float* ring, int frames, void* ctx) {
    render_effect_22994(ring, frames, *static_cast<Effect22994State*>(ctx));
}
void kernel_22518(float* ring, int frames, void* ctx) {
    render_effect_22518(ring, frames, *static_cast<Effect22518State*>(ctx));
}
void kernel_23b30(float* ring, int frames, void* ctx) {
    if (ctx != nullptr) {
        render_effect_23b30(ring + 6144, frames, *static_cast<Effect23b30State*>(ctx));
    }
}
void kernel_23fa6(float* ring, int frames, void* ctx) {
    if (ctx != nullptr) {
        render_effect_23fa6(ring + 6144, frames, *static_cast<Effect23fa6State*>(ctx));
    }
}
void kernel_2442c(float* ring, int frames, void* ctx) {
    if (ctx != nullptr) {
        render_effect_2442c(ring, frames, *static_cast<Effect2442cState*>(ctx));
    }
}
void kernel_simple_amp(float* ring, int frames, void* ctx) {
    auto* s = static_cast<SimpleAmpState*>(ctx);
    if (s == nullptr) return;
    float* data = ring + 6144;
    for (int i = 0; i < frames; ++i, data += 2) {
        const float in_l = data[0];
        const float in_r = data[1];
        float l = std::tanh(in_l * s->drive) * s->output;
        float r = std::tanh(in_r * s->drive) * s->output;
        s->lp_l += s->lpf * (l - s->lp_l);
        s->lp_r += s->lpf * (r - s->lp_r);
        data[0] = s->lp_l;
        data[1] = s->lp_r;
    }
}
}  // namespace

void NativeEngine::reset_effect_dsp() {
    applied_reverb_type_ = -1;
    applied_chorus_type_ = -1;
    mode2_reset_pending_ = true;
    init_default_reverb_state(reverb_);
    if (!reverb_buffer_.empty()) reverb_.buffer = reverb_buffer_.data();
    chorus_21e4c_ = Effect21e4cState{};
    chorus_21af4_ = Effect21af4State{};
    var_23944_ = VariationState{};
    var_220f8_ = Variation220f8State{};
    var_2225c_ = Variation2225cState{};
    var_24798_ = Variation24798State{};
    var_2499c_ = Variation2499cState{};
    var_24de3_ = Variation24de3State{};
    var_22518_ = Effect22518State{};
    var_22994_ = Effect22994State{};
    var_22e80_ = Effect22e80State{};
    var_23308_ = Effect23308State{};
    var_2367c_ = Effect2367cState{};
    var_23b30_ = Effect23b30State{};
    var_23fa6_ = Effect23fa6State{};
    var_2442c_ = Effect2442cState{};
    if (!chorus_delay_.empty()) {
        chorus_21e4c_.delay = chorus_delay_.data();
        chorus_21af4_.delay = chorus_delay_.data();
    }
    if (!variation_delay_.empty()) {
        var_2225c_.buffer = variation_delay_.data();
        var_2499c_.buffer = variation_delay_.data();
        var_23fa6_.delay = variation_delay_.data();
        var_2367c_.delay = variation_delay_.data();
        var_23308_.delay = variation_delay_.data();
        var_22994_.delay = variation_delay_.data();
        var_22e80_.delay = variation_delay_.data();
        var_22518_.delay = variation_delay_.data();
        var_23fa6_.delay = variation_delay_.data();
    }

    // Default driver chorus coefficient state captured from the original
    // startup configuration at 44.1 kHz (sub_2069C + sub_1A2FD/sub_1A59A).
    // These are the actual driver globals, not generic filter values.
    auto init_chorus_common = [](auto& s) {
        s.cbce0 = 1.4140625f; s.cbcdc = -1.2890625f; s.cbce4 = 0.91015625f;
        s.cbce8 = -0.4296875f; s.cbcec = 1.0f; s.cbcf0 = 0.4296875f;
        s.cbcac = 1.4140625f; s.cbca8 = -1.2890625f; s.cbcb0 = 0.91015625f;
        s.cbcb4 = -0.4296875f; s.cbcb8 = 1.0f; s.cbcbc = 0.4296875f;
        s.cbc20 = 324.0f; s.cbc4c = 1.0f; s.cbc58 = 324.0f;
        s.cbcf4 = 0.1484375f; s.cbd38 = 0.984375f;
        s.cbcc0 = 0.1484375f; s.cbcf8 = 1.0f; s.cbd5c = 0.984375f;
        s.cbd18 = 0.96875f; s.cbd14 = 0.03125f;
        s.cbbdc = 0.00006103515625f;
        s.cc068 = 1.0f;
        s.cbedc = 566; s.cbee0 = 567; s.cbef0 = 566; s.cbef4 = 567;
        s.cbf24 = 0; s.cbf10 = 0;
    };
    init_chorus_common(chorus_21e4c_);
    init_chorus_common(chorus_21af4_);
    chorus_21af4_.cbc88 = 0.0f;
    chorus_21af4_.cbc94 = 324.0f;
    chorus_21af4_.cbd60 = 0.0f;
    chorus_21af4_.cbd3c = 0.0f;
    chorus_21af4_.cbf04 = 630;
    chorus_21af4_.cbf08 = 631;
    chorus_21af4_.cbf1c = 630;
    chorus_21af4_.cbf20 = 631;

    // Default delay/echo coefficient set for variation type 0x05/0x06.
    var_23308_.cbd94 = 0.0001f;
    var_23308_.cbd8c = 1000.0f;
    var_23308_.cbd9c = 0.33f;
    var_23308_.cbdcc = 1000.0f;
    var_23308_.cbdd8 = 0.66f;
    var_23308_.cbe0c = 1000.0f;
    var_23308_.cbdb0 = 0.0f; var_23308_.cbdb4 = 1.0f; var_23308_.cbdb8 = 0.0f;
    var_23308_.cbe54 = 0.0f; var_23308_.cbe58 = 1.0f; var_23308_.cbe5c = 0.0f;
    var_23308_.cbe18 = 0.0f; var_23308_.cbe1c = 1.0f; var_23308_.cbe20 = 0.0f;
    var_23308_.cbe24 = 0.0f; var_23308_.cbe28 = 1.0f; var_23308_.cbe2c = 0.0f;
    var_23308_.cbf58 = 0; var_23308_.cbf5c = 1;
    var_23308_.cbf6c = 1200; var_23308_.cbf70 = 1201;
    var_23308_.cbf84 = 2400; var_23308_.cbf88 = 2401;
    var_23308_.cbf98 = 3600; var_23308_.cbf9c = 3601;
    var_23308_.cbfa0 = 0; var_23308_.cbfa4 = 1;
    var_23308_.cbe64 = 0.5f; var_23308_.cbe88 = 0.5f; var_23308_.cbe80 = 0.5f;
    var_23308_.cbe74 = 0.5f; var_23308_.cbe60 = 0.3f;
    var_23308_.cbe9c = 0.5f; var_23308_.cbe98 = 0.5f; var_23308_.cbea4 = 0.3f;
    var_23308_.cc058 = 0.0f; var_23308_.cbeac = 0.999f; var_23308_.cbea8 = 0.01f;
    var_amp_ = SimpleAmpState{};
    var_23944_.cc058 = 0.6f;
    var_23944_.cbeac = 1.0f;
    var_23944_.cbea8 = 0.0f;
}

void NativeEngine::reset_xg_effects() {
    for (auto& e : xg_effects_) {
        e = XgEffectState{};
        e.return_level = 64;
        e.pan = 64;
        e.part = 127;
        e.control_depth = {{0, 0, 0, 0, 0}};
    }
    // Normal startup arms all three effect type bytes to 1 (HALL1 / CHORUS1
    // / variation type 1), matching command 14/9 0x01010001 in normal driver
    // initialization. Enables are applied by update_effect_config().
    xg_effects_[0].type_msb = 1;
    xg_effects_[0].type_lsb = 0;
    xg_effects_[0].internal_type = 1;
    xg_effects_[0].active = true;
    xg_effects_[1].type_msb = 0x41;
    xg_effects_[1].type_lsb = 0;
    xg_effects_[1].internal_type = 1;
    xg_effects_[1].active = true;
    xg_effects_[2].type_msb = 1;
    xg_effects_[2].type_lsb = 0;
    xg_effects_[2].var_family = 0;
    xg_effects_[2].var_index = 1;
    xg_effects_[2].return_level = 64;
    xg_effects_[2].active = true;
    var_control_smoothed_ = 0;
    var_control_target_ = 0;
    master_volume_ = 127;
    master_tune_cents_ = 0;
    master_fine_tune_cents_ = 0;
    master_coarse_tune_semitones_ = 0;
    master_attenuation_ = 0;
    master_attenuation_level_ = 0;
    transpose_semitones_ = 0;
    insertion_routing_immediate_ = true;
    effect_driver_initialized_ = false;
    effect_driver_rate_code_ = -1;
    applied_reverb_driver_type_ = -1;
    applied_chorus_driver_type_ = -1;
    applied_var_driver_family_ = -1;
    applied_var_driver_index_ = -1;
    reset_effect_dsp();
}

namespace {
// XG Effect1 reverb Type MSB/LSB -> driver internal reverb type index
// (verified against the original driver's XG SysEx parser): Hall 1/2 -> 1/2,
// Room 1/2/3 -> 3/4/5, Stage 1/2 -> 6/7, Plate -> 8, White Room -> 9,
// Tunnel -> 10, Basement -> 12.  Unknown codes disable the effect.
int xg_reverb_internal_type(uint8_t msb, uint8_t lsb) {
    switch (msb) {
        case 0x01:
            if (lsb == 6) return 16;
            if (lsb == 7) return 17;
            return lsb == 1 ? 2 : 1;
        case 0x02:
            if (lsb == 5) return 13;
            if (lsb == 6) return 14;
            if (lsb == 7) return 15;
            return lsb == 1 ? 4 : (lsb == 2 ? 5 : 3);
        case 0x03: return lsb == 1 ? 7 : 6;
        case 0x04: return lsb == 7 ? 18 : 8;
        case 0x10: return 9;
        case 0x11: return 10;
        case 0x13: return 12;
        default: return 0;
    }
}

// XG Effect2 type bytes -> driver internal chorus type (verified against the
// original driver's XG SysEx parser, including the 41/42/43 LSB extensions).
int xg_chorus_internal_type(uint8_t msb, uint8_t lsb) {
    switch (msb) {
        case 0x41:
            switch (lsb) {
                case 0x01: return 2;
                case 0x02: return 3;
                case 0x03: return 0x0F;
                case 0x04: return 0x10;
                case 0x05: return 0x11;
                case 0x06: return 0x12;
                case 0x07: return 0x13;
                case 0x08: return 0x0C;
                default: return 1;
            }
        case 0x42:
            switch (lsb) {
                case 0x01: return 5;
                case 0x02: return 6;
                case 0x08: return 0x0D;
                default: return 4;
            }
        case 0x43:
            switch (lsb) {
                case 0x01: return 8;
                case 0x07: return 0x14;
                case 0x08: return 0x0E;
                default: return 7;
            }
        default:
            return 0;
    }
}

// XG Effect3 variation type bytes -> driver internal family/index.
// Unrecognised non-zero XG MSBs map to family 0 index 1 (the THRU program).
void xg_variation_internal_type(uint8_t msb, uint8_t lsb, uint8_t& family,
                                uint8_t& index) {
    family = 0;
    index = 1;
    switch (msb) {
        case 0x00: family = 0; index = 0; break;
        case 0x01:
            family = 3;
            index = (lsb == 1) ? 2 : 1;
            break;
        case 0x02:
            family = 3;
            index = (lsb == 1) ? 4 : ((lsb == 2) ? 5 : 3);
            break;
        case 0x03:
            family = 3;
            index = (lsb == 1) ? 7 : 6;
            break;
        case 0x04: family = 3; index = 8; break;
        case 0x05: family = 0; index = 14; break;
        case 0x06: family = 0; index = 15; break;
        case 0x07: family = 0; index = 16; break;
        case 0x08: family = 0; index = 17; break;
        case 0x09:
            family = 2;
            index = (lsb == 1) ? 2 : 1;
            break;
        case 0x0A: family = 2; index = 3; break;
        case 0x0B: family = 2; index = 4; break;
        case 0x14:
            family = 3;
            index = static_cast<uint8_t>(10 + (lsb <= 2 ? lsb : 0));
            break;
        case 0x41:
            family = 0;
            index = (lsb == 8) ? 20
                               : static_cast<uint8_t>(2 + (lsb <= 2 ? lsb : 0));
            break;
        case 0x42:
            family = 0;
            index = (lsb == 8) ? 21
                               : static_cast<uint8_t>(5 + (lsb <= 2 ? lsb : 0));
            break;
        case 0x43:
            family = 0;
            if (lsb == 8) index = 22;
            else if (lsb == 1) index = 9;
            else index = 8;
            break;
        case 0x44: family = 0; index = 10; break;
        case 0x45: family = 0; index = 11; break;
        case 0x46: family = 0; index = 12; break;
        case 0x47: family = 0; index = 13; break;
        case 0x48:
            family = 1;
            index = (lsb == 8) ? 2 : 1;
            break;
        case 0x49: family = 2; index = 5; break;
        case 0x4A: family = 2; index = 6; break;
        case 0x4B: family = 2; index = 7; break;
        case 0x4C: family = 2; index = 8; break;
        case 0x4D: family = 0; index = 19; break;
        case 0x4E: family = 3; index = 9; break;
        default: break;
    }
}

void mode2_float_23a94(int16_t* buffer, float* chunk, int frames, void* ctx) {
    render_effect_23a94(buffer, chunk, frames,
                        *static_cast<Effect23b30State*>(ctx));
}
void mode2_float_23ac8(int16_t* buffer, float* chunk, int frames, void* ctx) {
    render_effect_23ac8(buffer, chunk, frames,
                        *static_cast<Effect23fa6State*>(ctx));
}
void mode2_float_23afc(int16_t* buffer, float* chunk, int frames, void* ctx) {
    render_effect_23afc(buffer, chunk, frames,
                        *static_cast<Variation24de3State*>(ctx));
}

int effect_rate_code_for_internal(int internal_rate_hz) {
    switch (internal_rate_hz) {
        case 44100: return 0;
        case 22050: return 1;
        case 11025: return 2;
        case 33075: return 3;
        default: return internal_rate_hz >= 33075 ? 3 : (internal_rate_hz >= 22050 ? 1 : 2);
    }
}
}  // namespace

constexpr uint8_t kGsReverbTypeMap[8] = {3, 4, 5, 1, 2, 8, 0, 0};

constexpr uint8_t kGsReverbResetParams[16] = {
    18, 10, 8, 13, 49, 0, 0, 0, 0, 40, 0, 3, 52, 7, 64, 0,
};

constexpr uint8_t kGsReverbMacroParams[8][16] = {
    {16, 10, 12, 20, 48, 0, 0, 0, 0, 40, 0, 3, 53, 8, 64, 0},
    {16, 10, 18, 6, 46, 0, 0, 0, 0, 40, 0, 3, 49, 8, 64, 0},
    {18, 10, 20, 15, 54, 0, 0, 0, 0, 40, 0, 3, 50, 8, 64, 0},
    {20, 10, 8, 4, 46, 0, 0, 0, 0, 40, 0, 3, 64, 8, 64, 0},
    {18, 10, 8, 18, 54, 0, 0, 0, 0, 40, 0, 3, 50, 7, 64, 0},
    {18, 10, 6, 20, 54, 0, 0, 0, 0, 40, 0, 3, 64, 5, 64, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

constexpr uint8_t kGsReverbCharacterParams[8][16] = {
    {13, 10, 12, 20, 54, 0, 0, 0, 0, 40, 0, 3, 53, 8, 64, 0},
    {18, 10, 18, 6, 54, 0, 0, 0, 0, 40, 0, 3, 49, 8, 64, 0},
    {18, 10, 20, 15, 54, 0, 0, 0, 0, 40, 0, 3, 50, 8, 64, 0},
    {18, 10, 8, 4, 54, 0, 0, 0, 0, 40, 0, 3, 64, 8, 64, 0},
    {18, 10, 8, 18, 54, 0, 0, 0, 0, 40, 0, 3, 50, 7, 64, 0},
    {13, 10, 6, 20, 54, 0, 0, 0, 0, 40, 0, 3, 64, 5, 64, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

constexpr uint8_t kGsReverbPreLpfMap[8] = {54, 52, 50, 48, 46, 45, 44, 43};

constexpr uint8_t kGsReverbTimeMap[128] = {
    0, 0, 1, 1, 1, 1, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4,
    5, 5, 5, 5, 6, 6, 6, 6, 7, 7, 7, 8, 8, 8, 8, 9,
    9, 9, 10, 10, 10, 10, 11, 11, 11, 12, 12, 12, 12, 13, 13, 13,
    14, 14, 14, 14, 15, 15, 15, 15, 16, 16, 16, 17, 17, 17, 17, 18,
    18, 18, 19, 19, 19, 19, 20, 20, 20, 21, 21, 21, 21, 22, 22, 22,
    23, 23, 23, 23, 24, 24, 24, 24, 25, 25, 25, 26, 26, 26, 26, 27,
    27, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41,
    42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57,
};

constexpr uint8_t kGsChorusMacroParams[8][4] = {
    {8, 6, 64, 112}, {24, 25, 66, 80}, {8, 25, 68, 80}, {24, 21, 72, 64},
    {5, 32, 96, 127}, {2, 6, 120, 127}, {0, 127, 64, 127}, {0, 127, 104, 127},
};

void NativeEngine::refresh_insertion_routing_for_part(int channel) {
    const XgEffectState& var = xg_effects_[2];
    if (var.connection != 0 || var.part >= 16 || var.part != channel) {
        return;
    }
    if (effect_driver_initialized_) {
        const PartState& selected = parts_[var.part];
        effect_driver_.set_insertion_routing_targets(
            selected.volume, selected.expression, selected.pan,
            selected.reverb_send, selected.chorus_send, master_volume_);
    }
    update_effect_config();
}

void NativeEngine::refresh_insertion_routing_for_master() {
    const XgEffectState& var = xg_effects_[2];
    if (var.connection != 0 || var.part >= 16) {
        return;
    }
    if (effect_driver_initialized_) {
        const PartState& selected = parts_[var.part];
        effect_driver_.set_insertion_routing_targets(
            selected.volume, selected.expression, selected.pan,
            selected.reverb_send, selected.chorus_send, master_volume_);
    }
    update_effect_config();
}

void NativeEngine::update_effect_config() {
    XgEffectState& rev = xg_effects_[0];
    XgEffectState& cho = xg_effects_[1];
    XgEffectState& var = xg_effects_[2];
    const bool use_driver_reverb = rev.gs_reverb_macro < 0;
    const int reverb_internal_type = rev.gs_reverb_macro >= 0
        ? (rev.gs_reverb_macro <= 5 ? 1 : 0)  // GS macro selection uses the base reverb; character picks coefficients
        : rev.internal_type;
    const bool rev_on = reverb_enabled_ && reverb_internal_type > 0;
    bool cho_on = false;
    effects_.kernel_slice2 = nullptr;
    effects_.kernel_context2 = nullptr;
    const int cho_type = cho.internal_type;
    switch (cho_type) {
        case 1: case 2: case 3: case 7: case 8: case 0xC: case 0xE:
        case 0xF: case 0x10: case 0x11: case 0x12: case 0x13: case 0x14:
            cho_on = true;
            effects_.kernel_slice2 = [](float* r, int n, void* c) {
                render_effect_21e4c(r, n, *static_cast<Effect21e4cState*>(c));
            };
            effects_.kernel_context2 = &chorus_21e4c_;
            break;
        case 4: case 5: case 6: case 0xD:
            cho_on = true;
            effects_.kernel_slice2 = [](float* r, int n, void* c) {
                render_effect_21af4(r, n, *static_cast<Effect21af4State*>(c));
            };
            effects_.kernel_context2 = &chorus_21af4_;
            break;
        default:
            break;
    }
    if (!chorus_enabled_) {
        cho_on = false;
        effects_.kernel_slice2 = nullptr;
        effects_.kernel_context2 = nullptr;
    }
    // Chorus EQ and parameter coefficients come from the exact driver effect
    // driver below; keep the pipeline EQ bypassed.
    effects_.cho_eq_low_gain = 1.0f;
    effects_.cho_eq_high_gain = 1.0f;
    effects_.cho_eq_low_alpha = 0.08f;
    effects_.cho_eq_high_alpha = 0.45f;
    bool var_on = false;
    bool var_simple_selected = false;
    effects_.kernel_slice3 = nullptr;
    effects_.kernel_context3 = nullptr;
    const int var_msb = var.type_msb & 0x7F;
    const int var_lsb = var.type_lsb & 0x7F;
    const int var_family = var.var_family;
    const int var_index = var.var_index;
    // Match the driver's sub_1632B variation dispatch using the internal
    // family/index pair produced by the XG type mapping.
    bool var_wired = false;
    if (var_family == 0) {
        switch (var_index) {
            case 1:
                var_on = var_wired = true;
                effects_.kernel_slice3 = &render_variation_kernel;
                effects_.kernel_context3 = &var_23944_;
                break;
            case 2: case 3: case 4: case 8: case 9: case 0x14: case 0x16:
                var_on = var_wired = true;
                effects_.kernel_slice3 = &kernel_2367c;
                effects_.kernel_context3 = &var_2367c_;
                break;
            case 5: case 6: case 7: case 0x15:
                var_on = var_wired = true;
                effects_.kernel_slice3 = &kernel_23308;
                effects_.kernel_context3 = &var_23308_;
                break;
            case 0x0A:
                var_on = var_wired = true;
                effects_.kernel_slice3 = &kernel_22e80;
                effects_.kernel_context3 = &var_22e80_;
                break;
            case 0x0B:
                var_on = var_wired = true;
                effects_.kernel_slice3 = &kernel_22994;
                effects_.kernel_context3 = &var_22994_;
                break;
            case 0x0C: case 0x0D:
                var_on = var_wired = true;
                effects_.kernel_slice3 = &kernel_22518;
                effects_.kernel_context3 = &var_22518_;
                break;
            case 0x0E: case 0x0F: case 0x10: case 0x11:
                var_on = var_wired = true;
                effects_.kernel_slice3 = &render_variation_2225c_kernel;
                effects_.kernel_context3 = &var_2225c_;
                break;
            case 0x13:
                var_on = var_wired = true;
                effects_.kernel_slice3 = &render_variation_220f8_kernel;
                effects_.kernel_context3 = &var_220f8_;
                break;
            default:
                break;
        }
    } else if (var_family == 1 && (var_index == 1 || var_index == 2)) {
        var_on = var_wired = true;
        effects_.kernel_slice3 = &kernel_23b30;
        effects_.kernel_context3 = &var_23b30_;
    } else if (var_family == 2) {
        if (var_index >= 1 && var_index <= 4) {
            var_on = var_wired = true;
            effects_.kernel_slice3 = &kernel_23fa6;
            effects_.kernel_context3 = &var_23fa6_;
        } else if (var_index >= 5 && var_index <= 7) {
            var_on = var_wired = true;
            effects_.kernel_slice3 = &kernel_2442c;
            effects_.kernel_context3 = &var_2442c_;
        } else if (var_index == 8) {
            var_on = var_wired = true;
            effects_.kernel_slice3 = &render_variation_24798_kernel;
            effects_.kernel_context3 = &var_24798_;
        }
    } else if (var_family == 3) {
        if ((var_index >= 1 && var_index <= 8) || (var_index >= 0x0A && var_index <= 0x0C)) {
            var_on = var_wired = true;
            effects_.kernel_slice3 = &render_variation_2499c_kernel;
            effects_.kernel_context3 = &var_2499c_;
        } else if (var_index == 9) {
            var_on = var_wired = true;
            effects_.kernel_slice3 = &render_variation_24de3_kernel;
            effects_.kernel_context3 = &var_24de3_;
        }
    }
    if (!var_wired && var_family == 0 && var_index == 0) {
        // Internal type 0 disables the variation stage.
    } else if (!var_wired && var_msb >= 0x01 && var_msb <= 0x4E) {
        if (!(var_msb == 0x4E && var_lsb == 0x40)) {
            var_on = true;
            var_simple_.type_msb = var.type_msb;
            var_simple_.type_lsb = var.type_lsb;
            for (size_t i = 0; i < var.params.size(); ++i) {
                var_simple_.params[i] = static_cast<uint8_t>(var.params[i] & 0x7Fu);
            }
            var_simple_.sample_rate = params_.rate_hz > 0
                ? params_.rate_hz : output_rate_hz_;
            effects_.kernel_slice3 = &render_variation_simple_kernel;
            effects_.kernel_context3 = &var_simple_;
            var_simple_selected = true;
        }
    }
    if (!variation_enabled_) {
        var_on = false;
        var_simple_selected = false;
        effects_.kernel_slice3 = nullptr;
        effects_.kernel_context3 = nullptr;
    }
    effects_.kernel_slice1 = rev_on ? &render_reverb_kernel : nullptr;
    effects_.kernel_context = rev_on ? &reverb_ : nullptr;
    // Apply the original driver's reverb/chorus type coefficient builders
    // only when the selected type changes; live edit parameters afterwards
    // must not be overwritten by a type preset.
    const int reverb_preset_type = rev_on ? reverb_internal_type : 0;
    const int reverb_character = (rev.gs_reverb_macro >= 0 && rev_on)
        ? static_cast<int>(rev.character) : -1;
    if (reverb_preset_type != applied_reverb_type_ ||
        reverb_character != applied_reverb_character_) {
        if (rev.gs_reverb_macro >= 0 && rev_on && rev.character <= 5) {
            apply_reverb_gs_character_preset(reverb_, rev.character);
        } else if (reverb_preset_type > 0 && reverb_preset_type < 20) {
            apply_reverb_type_preset(reverb_, reverb_preset_type);
        } else {
            init_default_reverb_state(reverb_);
            if (!reverb_buffer_.empty()) reverb_.buffer = reverb_buffer_.data();
        }
        reverb_output_base_ = {reverb_.cbcd4, reverb_.cbcd8,
                               reverb_.cbd04, reverb_.cbd08};
        applied_reverb_type_ = reverb_preset_type;
        applied_reverb_character_ = reverb_character;
    }
    if (!use_driver_reverb) {
        const float rev_scale_calc = rev.return_level == 0 ? 0.0f
            : static_cast<float>(rev.return_level) / 64.0f;
        reverb_.cbcd4 = reverb_output_base_[0] * rev_scale_calc;
        reverb_.cbcd8 = reverb_output_base_[1] * rev_scale_calc;
        reverb_.cbd04 = reverb_output_base_[2] * rev_scale_calc;
        reverb_.cbd08 = reverb_output_base_[3] * rev_scale_calc;
    }
    const int chorus_preset_type = cho_on ? cho_type : 0;
    if (chorus_preset_type != applied_chorus_type_) {
        if (chorus_preset_type > 0 && chorus_preset_type <= 20) {
            apply_chorus_type_preset(chorus_21e4c_, chorus_21af4_,
                                     chorus_preset_type);
        }
        applied_chorus_type_ = chorus_preset_type;
    }
    const int effect_rate_code = effect_rate_code_for_internal(params_.rate_hz);
    if (!effect_driver_initialized_ || effect_driver_rate_code_ != effect_rate_code) {
        effect_driver_.reset(effect_rate_code);
        effect_driver_.start_mode2_smoothing_words();
        mode2_smooth_frames_until_tick_ = 0;
        mode2_smooth_schedule_index_ = 0;
        effect_driver_initialized_ = true;
        effect_driver_rate_code_ = effect_rate_code;
        // EffectDriver::reset already arms the driver's default effect types
        // (reverb 1, chorus 1, variation 0:1); mirror that state so the first
        // config sync does not rebuild the same type and clear its routing.
        applied_reverb_driver_type_ = effect_driver_.reverb_type();
        applied_chorus_driver_type_ = effect_driver_.chorus_type();
        applied_var_driver_family_ = effect_driver_.variation_family();
        applied_var_driver_index_ = effect_driver_.variation_index();
        for (int i = 0; i < 16; ++i) {
            rev.params[i] = effect_driver_.get_param(0, i);
            cho.params[i] = effect_driver_.get_param(1, i);
            var.params[i] = effect_driver_.get_param(2, i);
        }
    }
    if (applied_chorus_driver_type_ != cho_type) {
        effect_driver_.set_chorus_type(cho_type);
        applied_chorus_driver_type_ = cho_type;
        for (int i = 0; i < 16; ++i) cho.params[i] = effect_driver_.get_param(1, i);
    }
    // Original byte_F4543: XG chorus type MSB 0x43 uses the alternate
    // variation routing offset (21 instead of 37).
    effect_driver_.set_routing_43_mode((cho.type_msb & 0x7Fu) == 0x43u);
    for (int i = 0; i < 16; ++i) {
        const uint16_t target = static_cast<uint16_t>(cho.params[i] & 0x7FFFu);
        if (target != effect_driver_.get_param(1, i)) {
            effect_driver_.set_chorus_param(i, target);
            cho.params[i] = effect_driver_.get_param(1, i);
        }
    }
    if (applied_var_driver_family_ != var_family ||
        applied_var_driver_index_ != var_index) {
        effect_driver_.set_variation_type(var_family, var_index);
        applied_var_driver_family_ = var_family;
        applied_var_driver_index_ = var_index;
        for (int i = 0; i < 16; ++i) var.params[i] = effect_driver_.get_param(2, i);
    }
    const int var_control_index = variation_control_param_index();
    for (int i = 0; i < 16; ++i) {
        uint16_t target = static_cast<uint16_t>(var.params[i] & 0x3FFFu);
        if (i == var_control_index) {
            // Driver sub_38F80/sub_3F0AC(2, index): control depths add the
            // smoothed byte_F4906 offset to the low 7 bits of the selected
            // parameter (clamped 0..127). The stored XG parameter remains the
            // unmodulated base value.
            int effective = static_cast<int>(var.params[i] & 0x7Fu) +
                            static_cast<int>(var_control_smoothed_);
            if (effective < 0) effective = 0;
            if (effective > 127) effective = 127;
            target = static_cast<uint16_t>(effective);
        }
        if (target != effect_driver_.get_param(2, i)) {
            effect_driver_.set_variation_param(i, target);
            if (i != var_control_index) {
                var.params[i] = effect_driver_.get_param(2, i);
            }
        }
    }
    auto apply_effect3 = [&](int index, int value) {
        if (effect_driver_.get_param(3, index) !=
            static_cast<uint16_t>(value)) {
            effect_driver_.set_effect3_param(index, value);
        }
    };
    apply_effect3(0, rev.pan);
    apply_effect3(1, rev.return_level);
    apply_effect3(2, cho.pan);
    apply_effect3(3, cho.return_level);
    apply_effect3(4, cho.send_to_reverb);
    apply_effect3(5, var.pan);
    apply_effect3(6, var.return_level);
    apply_effect3(7, var.send_to_reverb);
    apply_effect3(8, var.send_to_chorus);
    apply_effect3(9, var.connection);
    if (use_driver_reverb) {
        if (applied_reverb_driver_type_ != reverb_internal_type) {
            effect_driver_.set_reverb_type(reverb_internal_type);
            applied_reverb_driver_type_ = reverb_internal_type;
            for (int i = 0; i < 16; ++i) {
                rev.params[i] = effect_driver_.get_param(0, i);
            }
        }
        for (int i = 0; i < 16; ++i) {
            const uint16_t target = static_cast<uint16_t>(rev.params[i] & 0x7FFFu);
            if (target != effect_driver_.get_param(0, i)) {
                effect_driver_.set_reverb_param(i, target);
                rev.params[i] = effect_driver_.get_param(0, i);
            }
        }
    } else if (applied_reverb_driver_type_ != reverb_internal_type) {
        effect_driver_.set_reverb_type(reverb_internal_type);
        applied_reverb_driver_type_ = reverb_internal_type;
    }
    if (var.connection == 0 && var.part < 16) {
        if (insertion_routing_immediate_) {
            const PartState& selected = parts_[var.part];
            effect_driver_.apply_insertion_routing(
                selected.volume, selected.expression, selected.pan,
                selected.reverb_send, selected.chorus_send, master_volume_);
            insertion_routing_immediate_ = false;
        }
    }
    sync_chorus_21e4c(effect_driver_, chorus_21e4c_);
    sync_chorus_21af4(effect_driver_, chorus_21af4_);
    sync_effect_23308(effect_driver_, var_23308_);
    sync_effect_2367c(effect_driver_, var_2367c_);
    sync_effect_23b30(effect_driver_, var_23b30_);
    sync_effect_23fa6(effect_driver_, var_23fa6_);
    sync_effect_2442c(effect_driver_, var_2442c_);
    sync_effect_22994(effect_driver_, var_22994_);
    sync_effect_22e80(effect_driver_, var_22e80_);
    sync_effect_22518(effect_driver_, var_22518_);
    sync_variation_23944(effect_driver_, var_23944_);
    sync_variation_220f8(effect_driver_, var_220f8_);
    sync_variation_2225c(effect_driver_, var_2225c_);
    sync_variation_24798(effect_driver_, var_24798_);
    sync_variation_2499c(effect_driver_, var_2499c_);
    sync_variation_24de3(effect_driver_, var_24de3_);
    // GS pre-LPF values 1..7 apply a gentle one-pole low-pass to effect sends.
    effects_.pre_lpf1 = rev.pre_lpf == 0 ? 0.0f
        : std::max(0.10f, 0.95f - 0.11f * static_cast<float>(rev.pre_lpf));
    effects_.pre_lpf2 = cho.pre_lpf == 0 ? 0.0f
        : std::max(0.10f, 0.95f - 0.11f * static_cast<float>(cho.pre_lpf));
    effects_.pre_hpf1 = 0.0f;
    if (rev_on && !use_driver_reverb) {
        // XG reverb parameters 4/5: HPF cutoff (0..52) and LPF cutoff
        // (0x22..0x3C) filter the send before the reverb kernel.
        const float hpf_param = static_cast<float>(rev.params[3] & 0x7Fu);
        if (hpf_param > 0.0f) {
            effects_.pre_hpf1 = std::min(
                0.90f, 0.80f * hpf_param / 52.0f);
        }
        const float lpf_param = static_cast<float>(rev.params[4] & 0x7Fu);
        if (lpf_param >= 34.0f) {
            const float norm = std::min(
                1.0f, (lpf_param - 34.0f) / 26.0f);
            effects_.pre_lpf1 = 0.15f + 0.60f * norm;
        }
    }
    // Apply reverb edit parameters when present; keep the exact ported
    // default coefficients when the patch has not sent any reverb edit data.
    float rev_wet_gain = 1.0f;
    bool rev_has_params = false;
    for (uint16_t v : rev.params) {
        if ((v & 0x7Fu) != 0) { rev_has_params = true; break; }
    }
    if (rev_on && rev_has_params && !use_driver_reverb) {
        const float rt = static_cast<float>(rev.params[0] & 0x7Fu);
        if (rt > 0.0f && rev.gs_reverb_macro < 0) {
            const float norm = std::min(1.0f, rt / 69.0f);
            reverb_.cbc74 = 0.90f + 0.090f * norm;
            reverb_.cbc9c = 0.90f + 0.090f * norm;
            reverb_.cbcd0 = 0.90f + 0.090f * norm;
            reverb_.cbd00 = 0.90f + 0.090f * norm;
        } else if (rt > 0.0f && rev.gs_reverb_macro >= 0) {
            // GS time edits only nudge the captured macro preset's main
            // feedback; the old 0.90..0.99 rebuild over-brightened and
            // over-lengthened GS plate tails (MIRROR 1.20x -> 0.93x).
            const float delta = (rt >= 64.0f)
                ? (rt - 64.0f) * 0.00010f
                : (rt - 64.0f) * 0.00014f;
            reverb_.cbc74 += delta;
            if (reverb_.cbc74 > 0.995f) reverb_.cbc74 = 0.995f;
        }
        const float diffusion = static_cast<float>(rev.params[1] & 0x7Fu) / 10.0f;
        if (diffusion > 0.0f) {
            const float a = std::min(0.95f, 0.35f + 0.6f * diffusion);
            reverb_.cbc5c = a;
            reverb_.cbc60 = 1.0f - a;
            reverb_.cbc98 = a;
            reverb_.cbc9c = 1.0f - a;
        }
        const float init_delay = static_cast<float>(rev.params[2] & 0x7Fu);
        const float rev_delay = static_cast<float>(rev.params[10] & 0x7Fu);
        if (init_delay > 0.0f || rev_delay > 0.0f) {
            const int32_t adjust = static_cast<int32_t>(
                init_delay * 8.0f + rev_delay * 4.0f);
            reverb_.cbed8 = 18850 - adjust;
            reverb_.cbefc = 18427 - adjust;
        }
        const float density = static_cast<float>(rev.params[11] & 0x7Fu);
        if (density > 0.0f) {
            const float a = std::min(
                0.95f, std::max(0.35f, 0.35f + density * 0.02f));
            reverb_.cbc5c = a;
            reverb_.cbc60 = 1.0f - a;
            reverb_.cbc98 = a;
            reverb_.cbc9c = 1.0f - a;
        }
        const float feedback = static_cast<float>(rev.params[14] & 0x7Fu);
        if (feedback > 0.0f) {
            const float delta = (feedback - 64.0f) * 0.0005f;
            reverb_.cbc74 = std::max(
                0.70f, std::min(0.995f, reverb_.cbc74 + delta));
            reverb_.cbc9c = std::max(
                0.70f, std::min(0.995f, reverb_.cbc9c + delta));
            reverb_.cbcd0 = std::max(
                0.70f, std::min(0.995f, reverb_.cbcd0 + delta));
            reverb_.cbd00 = std::max(
                0.70f, std::min(0.995f, reverb_.cbd00 + delta));
        }
        const float wet_param = static_cast<float>(rev.params[9] & 0x7Fu) / 127.0f;
        if (wet_param > 0.0f) {
            rev_wet_gain = wet_param;
        }
        const float er_bal = static_cast<float>(rev.params[12] & 0x7Fu);
        if (er_bal > 0.0f && er_bal != 64.0f) {
            const float b = (er_bal - 64.0f) / 63.0f;
            reverb_.cbcd4 *= 1.0f + 0.5f * b;
            reverb_.cbcd8 *= 1.0f + 0.5f * b;
            reverb_.cbd04 *= 1.0f - 0.5f * b;
            reverb_.cbd08 *= 1.0f - 0.5f * b;
        }
        // Type-specific spatial parameters (White Room/Tunnel/Basement):
        // width/height/depth/wall-vary map onto the early-reflection and
        // diffusion coefficients of the ported reverb kernel.
        const float width_p = static_cast<float>(rev.params[5] & 0x7Fu);
        if (width_p > 0.0f) {
            const float w = 0.80f + 0.40f * std::min(1.0f, width_p / 37.0f);
            reverb_.cbc24 *= w;
            reverb_.cbc38 *= w;
        }
        const float height_p = static_cast<float>(rev.params[6] & 0x7Fu);
        if (height_p > 0.0f) {
            const int adj = static_cast<int>(height_p * 0.5f);
            reverb_.cbee4 = std::max(200, 941 + adj);
            reverb_.cbeec = std::max(200, 1988 + adj);
        }
        const float depth_p = static_cast<float>(rev.params[7] & 0x7Fu);
        if (depth_p > 0.0f) {
            const int adj = static_cast<int>(depth_p * 0.25f);
            reverb_.cbed8 = std::max(200, reverb_.cbed8 - adj);
            reverb_.cbefc = std::max(200, reverb_.cbefc - adj);
        }
        const float wall_p = static_cast<float>(rev.params[8] & 0x7Fu);
        if (wall_p > 0.0f) {
            const float a = std::min(0.95f, 0.35f + wall_p * 0.01f);
            reverb_.cbc5c = a;
            reverb_.cbc60 = 1.0f - a;
            reverb_.cbc98 = a;
            reverb_.cbc9c = 1.0f - a;
        }
    }

    // CBBA4 mask: bit0/1/2 disable slices; 0x10/0x20/0x40 mix to dry;
    // 0x80/0x100/0x200 route each stage into the next effect slice.
    uint32_t mask = 0x386u;
    if (rev_on) {
        mask &= ~1u;
        mask &= ~0x10u;
    } else {
        mask |= 1u;
    }
    if (cho_on) {
        mask &= ~(2u | 0x80u | 0x20u);
    } else {
        mask |= 2u;
    }
    if (var_on) {
        mask &= ~(4u | 0x40u | 0x100u | 0x200u);
    } else {
        mask |= 4u;
    }
    effects_.disable_mask = mask;
    xg_effects_[0].active = rev_on;
    xg_effects_[1].active = cho_on;
    xg_effects_[2].active = var_on;
    // Driver reverb bus uses the normalized 1/32 send scalar with inverted
    // polarity and 48x makeup; return level scales the kernel output taps.
    effects_.slice1_gain = -1.77f;
    const float cho_scale = cho.return_level == 0 ? 0.0f
        : static_cast<float>(cho.return_level) / 64.0f;
    effects_.slice2_l = -0.03125f * cho_scale * 48.0f;
    effects_.slice2_r = -0.03125f * cho_scale * 48.0f;
    const float var_scale = var.return_level == 0 ? 0.0f
        : static_cast<float>(var.return_level) / 64.0f;
    // The simple fallback effects use the same unit-space DSP as the
    // ported kernels' normalized coefficients; compensate for the driver's
    // 1/32 send scaling so their wet path remains audible at normal returns.
    float var_makeup = 1.0f;
    if (var_simple_selected) {
        if (var_msb == 0x4B) {
            // Amp Simulator is a wet-only, post-distortion gain stage; run it
            // at the driver send scalar so its saturator sees the real level.
            var_makeup = 1.0f;
        } else if (var_msb == 0x49 || var_msb == 0x4A) {
            var_makeup = 80.0f;
        } else if ((var_msb >= 0x0C && var_msb <= 0x13) ||
                   (var_msb >= 0x41 && var_msb <= 0x44)) {
            var_makeup = 200.0f;
        } else if (var_msb <= 0x0B || (var_msb >= 0x14 && var_msb <= 0x16)) {
            var_makeup = 12.0f;
        } else {
            var_makeup = 8.0f;
        }
    }
    effects_.slice3_l = -0.03125f * var_scale * var_makeup;
    effects_.slice3_r = -0.03125f * var_scale * var_makeup;
    variation_send_l_ = effects_.slice3_l;
    variation_send_r_ = effects_.slice3_r;
    variation_simple_selected_ = var_simple_selected;

    // Return panning: 0 = hard left, 64 = center, 127 = hard right.
    auto pan_gains = [](uint8_t pan, float& left, float& right) {
        const float p = static_cast<float>(pan > 127 ? 127 : pan);
        left = p <= 64.0f ? 1.0f : (127.0f - p) / 63.0f;
        right = p >= 64.0f ? 1.0f : p / 64.0f;
    };
    float rev_pl = 1.0f, rev_pr = 1.0f;
    pan_gains(rev.pan, rev_pl, rev_pr);
    effects_.slice1_to0_l = rev_pl * rev_wet_gain;
    effects_.slice1_to0_r = rev_pr * rev_wet_gain;
    float cho_pl = 1.0f, cho_pr = 1.0f;
    pan_gains(cho.pan, cho_pl, cho_pr);
    float cho_wet_gain = 1.0f;
    if ((cho.params[9] & 0x7Fu) != 0) {
        cho_wet_gain = static_cast<float>(cho.params[9] & 0x7Fu) / 127.0f;
    }
    // Original driver chorus return is ~3.78x the previous 0.355 return
    // scalar (measured against isolated CC93=127 chorus probe: native wet
    // 0.0150 RMS vs original 0.0636, shape correlation 0.954).
    effects_.slice2_to0_l = 0.35546875f * 3.78f * cho_pl * cho_wet_gain;
    effects_.slice2_to0_r = 0.35546875f * 3.78f * cho_pr * cho_wet_gain;
    float var_pl = 1.0f, var_pr = 1.0f;
    pan_gains(var.pan, var_pl, var_pr);
    effects_.slice3_to0_l = 0.70703125f * var_pl;
    effects_.slice3_to0_r = 0.70703125f * var_pr;

    // Effect-to-effect routing from Effect1 send levels.
    const bool var_to_cho = var_on && cho_on && var.send_to_chorus != 0;
    effects_.slice3_to2_l = var_to_cho
        ? (static_cast<float>(var.send_to_chorus) / 127.0f) * 0.70703125f : 0.0f;
    effects_.slice3_to2_r = effects_.slice3_to2_l;
    if (!var_to_cho) mask |= 0x200u;
    const bool var_to_rev = var_on && rev_on && var.send_to_reverb != 0;
    effects_.slice3_to1_l = var_to_rev
        ? (static_cast<float>(var.send_to_reverb) / 127.0f) * 0.70703125f : 0.0f;
    effects_.slice3_to1_r = effects_.slice3_to1_l;
    if (!var_to_rev) mask |= 0x100u;
    const bool cho_to_rev = cho_on && rev_on && cho.send_to_reverb != 0;
    effects_.slice2_to1_l = cho_to_rev
        ? (static_cast<float>(cho.send_to_reverb) / 127.0f) * 0.70703125f : 0.0f;
    effects_.slice2_to1_r = effects_.slice2_to1_l;
    if (!cho_to_rev) mask |= 0x80u;
    effects_.disable_mask = mask;

    // Exact driver routing/mix scalars (sub_25565/sub_25374/sub_251F5/
    // sub_250E0) as produced by the effect template and effect-3 routing
    // parameters.
    const float fallback_s3_l = effects_.slice3_l;
    const float fallback_s3_r = effects_.slice3_r;
    const float fallback_s3_to2_l = effects_.slice3_to2_l;
    const float fallback_s3_to2_r = effects_.slice3_to2_r;
    const float fallback_s3_to1_l = effects_.slice3_to1_l;
    const float fallback_s3_to1_r = effects_.slice3_to1_r;
    const float fallback_s3_to0_l = effects_.slice3_to0_l;
    const float fallback_s3_to0_r = effects_.slice3_to0_r;
    effects_.dry_l = effect_driver_.read_f32(0xCBEB0);
    effects_.dry_r = effect_driver_.read_f32(0xCBBBC);
    effects_.slice1_gain = effect_driver_.read_f32(0xCBBFC);
    effects_.slice2_l = effect_driver_.read_f32(0xCBBC0);
    effects_.slice2_r = effect_driver_.read_f32(0xCBBCC);
    effects_.slice2_to1_l = effect_driver_.read_f32(0xCBC00);
    effects_.slice2_to1_r = effect_driver_.read_f32(0xCBC04);
    effects_.slice2_to0_l = effect_driver_.read_f32(0xCBC14);
    effects_.slice2_to0_r = effect_driver_.read_f32(0xCBBF0);
    effects_.slice3_l = effect_driver_.read_f32(0xCBBC8);
    effects_.slice3_r = effect_driver_.read_f32(0xCBBD4);
    effects_.slice3_to2_l = effect_driver_.read_f32(0xCBBC4);
    effects_.slice3_to2_r = effect_driver_.read_f32(0xCBBD0);
    effects_.slice3_to1_l = effect_driver_.read_f32(0xCBC08);
    effects_.slice3_to1_r = effect_driver_.read_f32(0xCBC0C);
    effects_.slice3_to0_l = effect_driver_.read_f32(0xCBC18);
    effects_.slice3_to0_r = effect_driver_.read_f32(0xCBBF4);
    if (var_simple_selected) {
        effects_.slice3_l = fallback_s3_l;
        effects_.slice3_r = fallback_s3_r;
        effects_.slice3_to2_l = fallback_s3_to2_l;
        effects_.slice3_to2_r = fallback_s3_to2_r;
        effects_.slice3_to1_l = fallback_s3_to1_l;
        effects_.slice3_to1_r = fallback_s3_to1_r;
        effects_.slice3_to0_l = fallback_s3_to0_l;
        effects_.slice3_to0_r = fallback_s3_to0_r;
    }
    variation_send_l_ = effects_.slice3_l;
    variation_send_r_ = effects_.slice3_r;
    if (use_driver_reverb) {
        sync_reverb_216f4(effect_driver_, reverb_);
        effects_.slice1_to0_l = 1.0f;
        effects_.slice1_to0_r = 1.0f;
    }
    {
        uint32_t mask2 = 0;
        if (!rev_on) mask2 |= 1u;
        if (!cho_on) mask2 |= 2u;
        if (!var_on) mask2 |= 4u;
        auto zero_word = [&](int id) {
            return effect_driver_.get_applied_word(id) == 0;
        };
        if (zero_word(71) && zero_word(72) &&
            zero_word(83) && zero_word(84)) {
            mask2 |= 0x10u;
        }
        if (zero_word(23) && zero_word(14)) mask2 |= 0x20u;
        if (zero_word(24) && zero_word(15)) mask2 |= 0x40u;
        if ((zero_word(18) && zero_word(19)) || (mask2 & 1u)) {
            mask2 |= 0x80u;
        }
        if ((zero_word(20) && zero_word(21)) || (mask2 & 1u)) {
            mask2 |= 0x100u;
        }
        if ((zero_word(3) && zero_word(6)) || (mask2 & 2u)) {
            mask2 |= 0x200u;
        }
        effects_.disable_mask = mask2;
    }
    rebuild_mode2_coefficients();
    if (mode2_ready_) {
        mode2::select_mode2_chorus_kernel(mode2_chain_,
                                          cho_on ? cho_type : 0);
        mode2_chain_.float_variation_kernel = nullptr;
        mode2_chain_.float_variation_context = nullptr;
        if (var_on) {
            if (var_family == 1 && (var_index == 1 || var_index == 2)) {
                mode2_chain_.float_variation_kernel = &mode2_float_23a94;
                mode2_chain_.float_variation_context = &var_23b30_;
            } else if (var_family == 2 && var_index >= 1 &&
                       var_index <= 4) {
                mode2_chain_.float_variation_kernel = &mode2_float_23ac8;
                mode2_chain_.float_variation_context = &var_23fa6_;
            } else if (var_family == 3 && var_index == 9) {
                mode2_chain_.float_variation_kernel = &mode2_float_23afc;
                mode2_chain_.float_variation_context = &var_24de3_;
            }
        }
        mode2::select_mode2_variation_kernel(
            mode2_chain_, var_on ? var_family : 0, var_on ? var_index : 0);
    }
}

void NativeEngine::rebuild_mode2_coefficients() {
    if (!effect_driver_initialized_) {
        mode2_ready_ = false;
        return;
    }
    EffectDriver driver = effect_driver_;
    mode2::Mode2Coefficients coeff;
    if (!mode2::seed_from_driver(coeff, driver)) {
        mode2_ready_ = false;
        return;
    }
    coeff.disable_mask = effects_.disable_mask;
    const bool reset_state =
        !mode2_ready_ || mode2_reset_pending_ ||
        mode2_chain_.coeff.reverb_type != coeff.reverb_type ||
        mode2_chain_.coeff.sample_rate_code != coeff.sample_rate_code;
    mode2_chain_.coeff = coeff;
    mode2_chain_.reverb.coeff = coeff;
    if (reset_state) {
        mode2_chain_.reset_state();
    }
    mode2_ready_ = true;
    mode2_reset_pending_ = false;
}

void NativeEngine::advance_mode2_smoothing(int frames) {
    if (!mode2_ready_) {
        mode2_smooth_frames_until_tick_ = 0;
        return;
    }
    bool changed = false;
    if (mode2_smooth_frames_until_tick_ <= 0) {
        do {
            if (effect_driver_.step_mode2_smoothing_words()) changed = true;
            mode2_smooth_frames_until_tick_ +=
                eg_tick_schedule_[mode2_smooth_schedule_index_ & 15];
            ++mode2_smooth_schedule_index_;
        } while (mode2_smooth_frames_until_tick_ <= 0);
        if (changed) {
            // sub_21106 updates the mode-1 coefficient globals too; resync the
            // effect config snapshot and mode-2 coefficients.
            update_effect_config();
        }
    }
    mode2_smooth_frames_until_tick_ -= frames;
}

void NativeEngine::apply_xg_parameter(uint32_t address, const uint8_t* data, size_t len) {
    if (data == nullptr || len == 0) {
        return;
    }
    const uint8_t hi = static_cast<uint8_t>((address >> 16) & 0x7Fu);
    const uint8_t mid = static_cast<uint8_t>((address >> 8) & 0x7Fu);
    const uint8_t lo = static_cast<uint8_t>(address & 0x7Fu);

    if (hi == 0x00 && mid == 0x00) {
        switch (lo) {
            case 0x00: // Master Tune: original ignores nibble 0, clamps 1..3.
                if (len >= 4) {
                    const int d1 = clamp_val(static_cast<int>(data[1] & 0x7Fu), 0, 7);
                    const int d2 = clamp_val(static_cast<int>(data[2] & 0x7Fu), 0, 15);
                    const int d3 = clamp_val(static_cast<int>(data[3] & 0x7Fu), 0, 15);
                    const int raw = ((d1 << 8) | (d2 << 4) | d3) - 0x400;
                    master_tune_cents_ = clamp_val(raw / 10, -102, 102);
                    for (int ch = 0; ch < 16; ++ch) refresh_voice_pitch(ch);
                }
                break;
            case 0x04: // Master Volume
                master_volume_ = static_cast<uint8_t>(clamp7(data[0]));
                for (int ch = 0; ch < 16; ++ch) refresh_voice_gain(ch);
                refresh_insertion_routing_for_master();
                break;
            case 0x05: // Master Attenuation (state only; audio-inert)
                master_attenuation_ = static_cast<uint8_t>(clamp7(data[0]));
                master_attenuation_level_ =
                    sysex_tables::kMasterAttenuation[127 - master_attenuation_];
                break;
            case 0x06: // Transpose
                transpose_semitones_ = clamp_val(static_cast<int>(data[0]) - 64, -24, 24);
                for (int ch = 0; ch < 16; ++ch) refresh_voice_pitch(ch);
                break;
            case 0x7D: { // Drum Setup Reset: data selects table 0..7.
                const int table = static_cast<int>(data[0] & 0x7Fu);
                if (table < 8) {
                    if (table == 0) {
                        drum_setup_.fill(DrumSetupOverride{});
                    } else if (DrumSetupOverride* d = drum_setup_table_mut(table, 0)) {
                        (void)d;
                        drum_setup_extra_[static_cast<size_t>(table - 1)].fill(
                            DrumSetupOverride{});
                    }
                }
                break;
            }
            case 0x7E: // XG System On
                if ((data[0] & 0x7Fu) == 0) {
                    all_notes_off();
                    voice_mode_ = 1;
                    gm_mode_ = 0;
                    reset_all_parts();
                    reset_xg_effects();
                    // The original XG System On handler resets the
                    // variation effect to the XG default Delay type
                    // (family 0, internal index 0x0E), unlike the normal
                    // driver startup state (index 1).
                    xg_effects_[2].type_msb = 0x05;
                    xg_effects_[2].type_lsb = 0;
                    xg_effects_[2].var_family = 0;
                    xg_effects_[2].var_index = 0x0E;
                    update_effect_config();
                }
                break;
            case 0x7F: // All Parameter Reset
                all_notes_off();
                voice_mode_ = 1;
                gm_mode_ = 0;
                reset_all_parts();
                reset_xg_effects();
                xg_effects_[2].type_msb = 0x05;
                xg_effects_[2].type_lsb = 0;
                xg_effects_[2].var_family = 0;
                xg_effects_[2].var_index = 0x0E;
                update_effect_config();
                effect_driver_.refresh_rate_mix_defaults();
                xg_effects_[0].params[12] = 0x34;
                update_effect_config();
                break;
            default:
                break;
        }
        return;
    }

    if (hi == 0x02 && mid == 0x01) {
        bool effect_changed = false;
        if (lo == 0x00 && len >= 2) {
            xg_effects_[0].type_msb = data[0] & 0x7F;
            xg_effects_[0].type_lsb = data[1] & 0x7F;
            xg_effects_[0].internal_type = static_cast<uint8_t>(
                xg_reverb_internal_type(xg_effects_[0].type_msb,
                                        xg_effects_[0].type_lsb));
            xg_effects_[0].gs_reverb_macro = -1;
            effect_changed = true;
        } else if (lo >= 0x02 && lo <= 0x0B) {
            xg_effects_[0].params[lo - 0x02] = data[0] & 0x7F;
            effect_changed = true;
        } else if (lo == 0x0C) {
            xg_effects_[0].return_level = data[0] & 0x7F;
            effect_changed = true;
        } else if (lo == 0x0D) {
            xg_effects_[0].pan = data[0] & 0x7F;
            effect_changed = true;
        } else if (lo >= 0x10 && lo <= 0x15) {
            xg_effects_[0].params[10 + (lo - 0x10)] = data[0] & 0x7F;
            effect_changed = true;
        } else if (lo == 0x20 && len >= 2) {
            xg_effects_[1].type_msb = data[0] & 0x7F;
            xg_effects_[1].type_lsb = data[1] & 0x7F;
            xg_effects_[1].internal_type = static_cast<uint8_t>(
                xg_chorus_internal_type(xg_effects_[1].type_msb,
                                        xg_effects_[1].type_lsb));
            reset_effect_dsp();
            effect_changed = true;
        } else if (lo >= 0x22 && lo <= 0x2B) {
            xg_effects_[1].params[lo - 0x22] = data[0] & 0x7F;
            effect_changed = true;
        } else if (lo == 0x2C) {
            xg_effects_[1].return_level = data[0] & 0x7F;
            effect_changed = true;
        } else if (lo == 0x2D) {
            xg_effects_[1].pan = data[0] & 0x7F;
            effect_changed = true;
        } else if (lo == 0x2E) {
            xg_effects_[1].send_to_reverb = data[0] & 0x7F;
            effect_changed = true;
        } else if (lo >= 0x30 && lo <= 0x35) {
            xg_effects_[1].params[10 + (lo - 0x30)] = data[0] & 0x7F;
            effect_changed = true;
        } else if (lo == 0x40 && len >= 2) {
            xg_effects_[2].type_msb = data[0] & 0x7F;
            xg_effects_[2].type_lsb = data[1] & 0x7F;
            xg_variation_internal_type(xg_effects_[2].type_msb,
                                       xg_effects_[2].type_lsb,
                                       xg_effects_[2].var_family,
                                       xg_effects_[2].var_index);
            insertion_routing_immediate_ = true;
            reset_effect_dsp();
            effect_changed = true;
        } else if (lo >= 0x42 && lo <= 0x55) {
            const size_t index = (lo - 0x42) / 2;
            if (index < 16) {
                if (((lo - 0x42) & 1u) == 0) {
                    const uint16_t msb = static_cast<uint16_t>(data[0] & 0x7Fu);
                    const uint16_t lsb = len >= 2
                        ? static_cast<uint16_t>(data[1] & 0x7Fu)
                        : static_cast<uint16_t>(xg_effects_[2].params[index] & 0x7Fu);
                    xg_effects_[2].params[index] =
                        static_cast<uint16_t>((msb << 7) | lsb);
                } else {
                    xg_effects_[2].params[index] =
                        static_cast<uint16_t>((xg_effects_[2].params[index] & 0x3F80u) |
                                              (data[0] & 0x7Fu));
                }
                effect_changed = true;
            }
        } else if (lo == 0x56) {
            xg_effects_[2].return_level = data[0] & 0x7F;
            effect_changed = true;
        } else if (lo == 0x57) {
            xg_effects_[2].pan = data[0] & 0x7F;
            effect_changed = true;
        } else if (lo == 0x58) {
            xg_effects_[2].send_to_reverb = data[0] & 0x7F;
            effect_changed = true;
        } else if (lo == 0x59) {
            xg_effects_[2].send_to_chorus = data[0] & 0x7F;
            effect_changed = true;
        } else if (lo == 0x5A) {
            xg_effects_[2].connection = data[0] & 0x7F;
            if (xg_effects_[2].connection == 0) {
                // sub_3F783(9): insertion refresh resets byte_F4906.
                var_control_smoothed_ = 0;
                var_control_target_ = 0;
                insertion_routing_immediate_ = true;
            }
            effect_changed = true;
        } else if (lo == 0x5B) {
            xg_effects_[2].part = data[0] & 0x7F;
            insertion_routing_immediate_ = true;
            effect_changed = true;
        } else if (lo >= 0x5C && lo <= 0x60) {
            xg_effects_[2].control_depth[lo - 0x5C] =
                static_cast<int8_t>(static_cast<int>(data[0] & 0x7F) - 64);
            effect_changed = true;
        } else if (lo >= 0x70 && lo <= 0x75) {
            xg_effects_[2].params[10 + (lo - 0x70)] = data[0] & 0x7F;
            effect_changed = true;
        }
        if (effect_changed) {
            update_effect_config();
        }
        return;
    }

    if (hi == 0x08) {
        const size_t channel = static_cast<size_t>(mid & 0x0F);
        PartState& p = parts_[channel];
        bool program_changed = false;
        bool routing_changed = false;
        bool pitch_dirty = false;
        bool filter_dirty = false;
        bool gain_dirty = false;
        bool sends_dirty = false;
        bool envelope_dirty = false;
        bool eg_rates_dirty = false;
        size_t pos = 0;
        while (pos < len) {
            const int low = static_cast<int>(lo) + static_cast<int>(pos);
            const uint8_t value = data[pos] & 0x7F;
            if (low < static_cast<int>(p.xg_raw.size())) {
                p.xg_raw[static_cast<size_t>(low)] = value;
            }
            if (low >= 0x30 && low <= 0x40) {
                p.xg_raw[static_cast<size_t>(low)] = value ? 1 : 0;
            }
            switch (low) {
                case 0x00: {
                    // XG spec Table 3-7 lists 08 nn 00 as 00H-20H (0-32),
                    // but the observed original WDM parser clamps to 0-64
                    // (33 and 64 stored unchanged, 65+ -> 64). Mirror driver.
                    const int requested = clamp_val(static_cast<int>(value), 0, 64);
                    int total = requested;
                    for (size_t other = 0; other < parts_.size(); ++other) {
                        if (other != channel) total += parts_[other].element_reserve;
                    }
                    if (total <= 512) {
                        p.element_reserve = static_cast<uint8_t>(requested);
                    }
                    break;
                }
                case 0x01:
                    p.bank_msb = value;
                    p.bank_from_sysex = true;
                    break;
                case 0x02:
                    p.bank_lsb = value;
                    p.bank_from_sysex = true;
                    break;
                case 0x03:
                    p.program = static_cast<uint8_t>(value & 0x7F);
                    p.sysex_program_locked = true;
                    p.bank_from_sysex = true;
                    program_changed = true;
                    break;
                case 0x04: p.rcv_channel = value >= 0x40 ? 127 : value; break;
                case 0x05: p.mono_poly = value ? 1 : 0; break;
                case 0x06: {
                    int assign = clamp_val(static_cast<int>(value), 0, 2);
                    // XG manufacturer 0x43: 2 -> 1 only when part mode is
                    // normal (sub_3CABF checks byte300 == 67 || part_mode==0).
                    if (assign == 2 && p.part_mode == 0) {
                        assign = 1;
                    }
                    p.key_assign = static_cast<uint8_t>(assign);
                    p.assign_mode = static_cast<uint8_t>(assign);
                    break;
                }
                case 0x07: {
                    int mode = static_cast<int>(value);
                    if (voice_mode_ == 1) {
                        if (mode >= 10) mode = 1;
                    } else if (mode == 1) {
                        mode = 2;
                    }
                    p.part_mode = static_cast<uint8_t>(clamp_val(mode, 0, 9));
                    break;
                }
                case 0x08:
                    p.note_shift = static_cast<int8_t>(
                        clamp_val(static_cast<int>(value), 40, 88) - 64);
                    pitch_dirty = true;
                    break;
                case 0x09:
                    if (pos + 1 < len) {
                        const int b1 = clamp_val(static_cast<int>(value), 0, 15);
                        const int b2 = clamp_val(
                            static_cast<int>(data[pos + 1] & 0x7Fu), 0, 15);
                        p.xg_raw[0x09] = static_cast<uint8_t>(b1);
                        p.xg_raw[0x0A] = static_cast<uint8_t>(b2);
                        const int raw = (b1 << 4) | b2;
                        // XG multipart detune is a 14-bit nibble-packed
                        // value centered at 0x80, in 0.1 Hz units at A3
                        // (220 Hz): 00 00..0F 0F maps -12.8..+12.7 Hz.
                        const int tenths = raw - 0x80;
                        const double ratio = 1.0 + (static_cast<double>(tenths) / 10.0) / 220.0;
                        p.detune = static_cast<int16_t>(
                            std::llround(1200.0 * std::log2(ratio)));
                        pitch_dirty = true;
                        ++pos;
                    }
                    break;
                case 0x0B: p.volume = value; gain_dirty = true; routing_changed = true; break;
                case 0x0C: p.velocity_sense_depth = value; break;
                case 0x0D: p.velocity_sense_offset = value; break;
                case 0x0E: p.pan = value; gain_dirty = true; routing_changed = true; break;
                case 0x0F: p.note_limit_low = value; break;
                case 0x10: p.note_limit_high = value; break;
                case 0x11: p.dry_level = value; break;
                case 0x12: p.chorus_send = value; sends_dirty = true; routing_changed = true; break;
                case 0x13: p.reverb_send = value; sends_dirty = true; routing_changed = true; break;
                case 0x14: p.variation_send = value; sends_dirty = true; break;
                case 0x15: p.vibrato_rate = value; pitch_dirty = true; break;
                case 0x16: p.vibrato_depth = value; pitch_dirty = true; break;
                case 0x17: p.vibrato_delay = value; pitch_dirty = true; break;
                case 0x18: p.brightness = value; filter_dirty = true; break;
                case 0x19: p.resonance = value; filter_dirty = true; break;
                case 0x1A:
                    p.attack_time = value;
                    envelope_dirty = true;
                    eg_rates_dirty = true;
                    break;
                case 0x1B:
                    p.decay_time = value;
                    envelope_dirty = true;
                    eg_rates_dirty = true;
                    break;
                case 0x1C: p.release_time = value; break;
                case 0x1D: case 0x1E: case 0x1F:
                case 0x20: case 0x21: case 0x22:
                case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28:
                    if (low == 0x23) {
                        p.pitch_bend_range = static_cast<uint8_t>(
                            clamp_val(static_cast<int>(value) - 64, 0,
                                      p.allow_extended_pitch_bend ? 127 : 24));
                    }
                    pitch_dirty = true;
                    filter_dirty = true;
                    gain_dirty = true;
                    break;
                case 0x59: case 0x60:
                    p.xg_raw[static_cast<size_t>(low)] =
                        static_cast<uint8_t>(clamp_val(static_cast<int>(value), 0, 0x5F));
                    pitch_dirty = true;
                    filter_dirty = true;
                    gain_dirty = true;
                    break;
                case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46:
                case 0x47: case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C:
                    p.scale_tuning[static_cast<size_t>(low - 0x41)] =
                        static_cast<int8_t>(clamp_val(static_cast<int>(value) - 64, -64, 63));
                    pitch_dirty = true;
                    break;
                case 0x67: p.portamento = value ? 1 : 0; break;
                case 0x68: p.portamento_time = value; break;
                case 0x6D: p.velocity_limit_low = static_cast<uint8_t>(clamp_val(static_cast<int>(value), 1, 127)); break;
                case 0x6E: p.velocity_limit_high = value; break;
                default: break;
            }
            ++pos;
        }
        if (program_changed) {
            resolve_active_patch(static_cast<int>(channel));
        }
        // Apply live changes to active voices where the parameter is continuous.
        if ((lo >= 0x0B && lo <= 0x14) || gain_dirty) {
            refresh_voice_gain(static_cast<int>(channel));
            refresh_voice_pan(static_cast<int>(channel));
        }
        if ((lo >= 0x0B && lo <= 0x14) || sends_dirty) {
            refresh_voice_sends(static_cast<int>(channel));
        }
        if (routing_changed) {
            refresh_insertion_routing_for_part(static_cast<int>(channel));
        }
        if (filter_dirty) refresh_voice_filter(static_cast<int>(channel));
        if (envelope_dirty) refresh_voice_envelope(static_cast<int>(channel));
        if (eg_rates_dirty) refresh_voice_eg_rates(static_cast<int>(channel));
        if (pitch_dirty) refresh_voice_pitch(static_cast<int>(channel));
        if (lo == 0x1C) {
            // release time is sampled at note-off in the original engine
        }
        return;
    }

    if (hi >= 0x30 && hi <= 0x37) {
        const int table = static_cast<int>(hi & 0x07u);
        const int note = mid & 0x7F;
        if (note < 13 || note > 91) return;
        DrumSetupOverride* d = drum_setup_table_mut(table, note);
        if (d == nullptr) return;
        const uint8_t value = data[0] & 0x7F;
        switch (lo) {
            case 0x00: d->pitch_coarse = value; d->mask |= 1u << 4; break;
            case 0x01: d->pitch_fine = value; d->mask |= 1u << 5; break;
            case 0x02: d->level = value; d->mask |= 1u << 6; break;
            case 0x03: d->alt_group = value; d->mask |= 1u << 13; break;
            case 0x04: d->pan = value; d->mask |= 1u << 7; break;
            case 0x05: d->reverb_send = value; d->mask |= 1u << 8; break;
            case 0x06: d->chorus_send = value; d->mask |= 1u << 9; break;
            case 0x07: d->variation_send = value; d->mask |= 1u << 10; break;
            case 0x08: d->key_assign = value ? 1 : 0; d->mask |= 1u << 14; break;
            case 0x09: d->rcv_note_off = value ? 1 : 0; d->mask |= 1u << 11; break;
            case 0x0A: d->rcv_note_on = value ? 1 : 0; d->mask |= 1u << 12; break;
            case 0x0B: d->cutoff = value; d->mask |= 1u << 0; break;
            case 0x0C: d->resonance = value; d->mask |= 1u << 1; break;
            case 0x0D: d->attack = value; d->mask |= 1u << 2; break;
            case 0x0E: d->decay = value; d->mask |= 1u << 3; break;
            case 0x0F: d->decay2 = value; d->mask |= 1u << 15; break;
            default: break;
        }
        return;
    }
}

void NativeEngine::apply_gs_parameter(uint32_t address, const uint8_t* data, size_t len) {
    if (data == nullptr || len == 0) return;
    const uint8_t hi = static_cast<uint8_t>((address >> 16) & 0x7Fu);
    const uint8_t mid = static_cast<uint8_t>((address >> 8) & 0x7Fu);
    const uint8_t lo = static_cast<uint8_t>(address & 0x7Fu);
    if (hi == 0x00 && mid == 0x00 && lo == 0x7F) {
        // 88 Single Module Mode (payload 0) is classified as legacy GS Reset;
        // 88 Double Module Mode (payload 1) is ignored by the original SGP2
        // dispatch (no 16-part x2 module split), so it is an explicit no-op.
        return;
    }
    if (hi == 0x40 && mid == 0x00) {
        switch (lo) {
            case 0x00:
                if (len >= 4) {
                    const int d1 = clamp_val(static_cast<int>(data[1] & 0x7Fu), 0, 7);
                    const int d2 = clamp_val(static_cast<int>(data[2] & 0x7Fu), 0, 15);
                    const int d3 = clamp_val(static_cast<int>(data[3] & 0x7Fu), 0, 15);
                    const int raw = ((d1 << 8) | (d2 << 4) | d3) - 0x400;
                    master_tune_cents_ = clamp_val(raw / 10, -102, 102);
                    for (int ch = 0; ch < 16; ++ch) refresh_voice_pitch(ch);
                }
                return;
            case 0x04:
                master_volume_ = static_cast<uint8_t>(clamp7(data[0]));
                for (int ch = 0; ch < 16; ++ch) refresh_voice_gain(ch);
                refresh_insertion_routing_for_master();
                return;
            case 0x05:
                transpose_semitones_ = clamp_val(
                    clamp_val(static_cast<int>(data[0] & 0x7Fu), 40, 88) - 64,
                    -24, 24);
                for (int ch = 0; ch < 16; ++ch) refresh_voice_pitch(ch);
                return;
            case 0x06: return;  // GS Master Panorama: original driver ignores it
            case 0x7F:
                // Exit GS Mode (40 00 7F 7F) is not handled by SGP2.OLD or
                // the original parser; keep the handler explicit as a no-op.
                return;
            default: return;
        }
    }
    if (hi == 0x40 && mid == 0x01) {
        static constexpr uint8_t kGsPartToChannel[16] = {
            9, 0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 12, 13, 14, 15
        };
        if (lo >= 0x10 && lo <= 0x1F) {
            // 16-byte element reserve array; sum must not exceed 512.
            std::array<int, 16> values{};
            for (int i = 0; i < 16; ++i) {
                values[static_cast<size_t>(i)] =
                    parts_[kGsPartToChannel[i]].element_reserve;
            }
            int sum = 0;
            for (int i = 0; i < 16; ++i) {
                const size_t input = static_cast<size_t>((lo - 0x10) + i);
                if (input < len) {
                    values[static_cast<size_t>(i)] =
                        clamp_val(static_cast<int>(data[input] & 0x7Fu), 0, 64);
                }
                sum += values[static_cast<size_t>(i)];
            }
            if (sum <= 512) {
                for (int i = 0; i < 16; ++i) {
                    const uint8_t ch = kGsPartToChannel[i];
                    parts_[static_cast<size_t>(ch)].element_reserve =
                        static_cast<uint8_t>(values[static_cast<size_t>(i)]);
                }
            }
            return;
        }
        const uint8_t value = data[0] & 0x7F;
        switch (lo) {
            case 0x30: { // REVERB MACRO
                static constexpr uint8_t kMsb[8] = {2, 2, 2, 1, 1, 4, 0, 0};
                static constexpr uint8_t kLsb[8] = {0, 1, 2, 0, 1, 0, 0, 0};
                XgEffectState& rev = xg_effects_[0];
                const int idx = value < 8 ? value : 7;
                rev.gs_reverb_macro = -1;
                rev.character = 0;
                rev.pre_lpf = 0;
                rev.type_msb = kMsb[idx];
                rev.type_lsb = kLsb[idx];
                rev.internal_type = kGsReverbTypeMap[idx];
                update_effect_config();
                for (int i = 0; i < 16; ++i) {
                    rev.params[i] = kGsReverbMacroParams[idx][i];
                }
                update_effect_config();
                break;
            }
            case 0x31: { // REVERB CHARACTER
                static constexpr uint8_t kMsb[8] = {2, 2, 2, 1, 1, 4, 0, 0};
                static constexpr uint8_t kLsb[8] = {0, 1, 2, 0, 1, 0, 0, 0};
                XgEffectState& rev = xg_effects_[0];
                const int idx = value < 8 ? value : 7;
                rev.gs_reverb_macro = -1;
                rev.character = value;
                rev.pre_lpf = 0;
                rev.type_msb = kMsb[idx];
                rev.type_lsb = kLsb[idx];
                rev.internal_type = kGsReverbTypeMap[idx];
                update_effect_config();
                for (int i = 0; i < 16; ++i) {
                    rev.params[i] = kGsReverbCharacterParams[idx][i];
                }
                update_effect_config();
                break;
            }
            case 0x32: // REVERB PRE-LPF
                xg_effects_[0].pre_lpf = 0;
                xg_effects_[0].params[4] =
                    kGsReverbPreLpfMap[value < 8 ? value : 7];
                update_effect_config();
                break;
            case 0x33: xg_effects_[0].return_level = value; update_effect_config(); break; // REVERB LEVEL
            case 0x34: // REVERB TIME
                xg_effects_[0].params[0] = kGsReverbTimeMap[value & 0x7F];
                update_effect_config();
                break;
            case 0x35: // DELAY FEEDBACK: ignored by the original driver
                break;
            case 0x36: case 0x37: break;
            case 0x38: { // CHORUS MACRO
                XgEffectState& cho = xg_effects_[1];
                cho.type_msb = 0x41;
                cho.type_lsb = 0;
                cho.internal_type = 1;
                update_effect_config();
                const int idx = value < 8 ? value : 7;
                for (int i = 0; i < 4; ++i) {
                    cho.params[i] = kGsChorusMacroParams[idx][i];
                }
                update_effect_config();
                break;
            }
            case 0x39: // CHORUS PRE-LPF: ignored by the original driver
                break;
            case 0x3A: xg_effects_[1].return_level = value; update_effect_config(); break;
            case 0x3B: // FEEDBACK
                xg_effects_[1].params[2] = static_cast<uint8_t>(64 + (value >> 1));
                update_effect_config();
                break;
            case 0x3C: xg_effects_[1].params[3] = value; update_effect_config(); break; // DELAY
            case 0x3D: // RATE
                xg_effects_[1].params[0] = static_cast<uint8_t>(
                    std::min(127, static_cast<int>(value) * 8 / 3));
                update_effect_config();
                break;
            case 0x3E: // DEPTH
                xg_effects_[1].params[1] = static_cast<uint8_t>(
                    std::min(127, static_cast<int>(value) * 4 / 3));
                update_effect_config();
                break;
            case 0x3F: xg_effects_[1].send_to_reverb = value; update_effect_config(); break;
            default: break;
        }
        return;
    }
    if (hi == 0x41 && data != nullptr && len >= 1) {
        // GS Drum Setup: 41 mP rr where m=0/1 selects Map1/Map2 and
        // P=1..8: play note, level, assign group, pan, reverb send,
        // chorus send, RX note off, RX note on. Original accepts notes 25..88.
        const int map = (mid >> 4) & 0x01;
        const int param = mid & 0x0F;
        const int note = lo;
        if (param >= 1 && param <= 8 && note >= 25 && note <= 88) {
            DrumSetupOverride* d = drum_setup_table_mut(map, note);
            if (d == nullptr) return;
            const uint8_t value = data[0] & 0x7Fu;
            switch (param) {
                case 1:
                    // GS Drum Setup parameter 1 is the per-note coarse pitch
                    // (centered at 0x40), despite the legacy "Play Note
                    // Number" label in some GS tables.
                    d->pitch_coarse = value;
                    d->mask |= (1u << 4) | (1u << 16);
                    break;
                case 2: d->level = value; d->mask |= 1u << 6; break;
                case 3: d->alt_group = value; d->mask |= 1u << 13; break;
                case 4: d->pan = value; d->mask |= 1u << 7; break;
                case 5: d->reverb_send = value; d->mask |= 1u << 8; break;
                case 6: d->chorus_send = value; d->mask |= 1u << 9; break;
                case 7: d->rcv_note_off = value ? 1 : 0; d->mask |= 1u << 11; break;
                case 8: d->rcv_note_on = value ? 1 : 0; d->mask |= 1u << 12; break;
                default: break;
            }
        }
        return;
    }
    if (hi == 0x40 && (mid & 0xF0u) == 0x10u) {
        // GS Part block: Block IDs 1..9 -> channels 0..8, 0 -> channel 9,
        // A..F -> channels 10..15.
        static constexpr uint8_t kGsPartToChannel[16] = {
            9, 0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 12, 13, 14, 15
        };
        const uint8_t channel = kGsPartToChannel[mid & 0x0Fu];
        PartState& p = parts_[static_cast<size_t>(channel)];
        const uint8_t value = data[0] & 0x7F;
        switch (lo) {
            case 0x00:
                // GS Tone Number is a two-byte field starting at offset 0:
                // [bank MSB, program]. Offset 0x01 alone is ignored.
                if (len >= 2) {
                    p.bank_msb = static_cast<uint8_t>(data[0] & 0x7Fu);
                    p.bank_lsb = 0;
                    p.program = static_cast<uint8_t>(data[1] & 0x7Fu);
                    p.sysex_program_locked = true;
                    p.bank_from_sysex = true;
                    resolve_active_patch(static_cast<int>(channel));
                }
                break;
            case 0x01:
                break; // P.C. VALUE alone is not accepted by the original parser
            case 0x02:
                p.rcv_channel = value >= 0x40 ? 127 : value;
                break; // Rx CHANNEL (0..15; 16=off)
            case 0x03: case 0x04: case 0x05: case 0x06: case 0x07:
            case 0x08: case 0x09: case 0x0A: case 0x0B: case 0x0C:
            case 0x0D: case 0x0E: case 0x0F: case 0x10: case 0x11:
            case 0x12:
                // GS receive switches share the XG multipart receive byte
                // map at 08 nn 30..40; 03 Pitch Bend maps to 0x30.
                p.xg_raw[static_cast<size_t>(0x30 + (lo - 0x03))] =
                    value ? 1 : 0;
                break;
            case 0x13: p.mono_poly = value ? 1 : 0; break;
            case 0x14: {
                int assign = clamp_val(static_cast<int>(value), 0, 2);
                if (assign == 2) assign = 1;  // Roland manufacturer forces 2->1
                p.assign_mode = static_cast<uint8_t>(assign);
                p.key_assign = static_cast<uint8_t>(assign);
                break;
            }
            case 0x15: {
                int mode = 0;
                if (value == 1) mode = 2;
                else if (value == 2) mode = 3;
                else if (value >= 3) mode = 2;
                p.part_mode = static_cast<uint8_t>(mode);
                break;
            }
            case 0x16:
                p.note_shift = static_cast<int8_t>(
                    clamp_val(static_cast<int>(value), 40, 88) - 64);
                refresh_voice_pitch(channel);
                break;
            case 0x17: {
                if (len >= 2) {
                    const int b1 = clamp_val(static_cast<int>(data[0] & 0x7Fu), 0, 15);
                    const int b2 = clamp_val(static_cast<int>(data[1] & 0x7Fu), 0, 15);
                    p.xg_raw[0x09] = static_cast<uint8_t>(b1);
                    p.xg_raw[0x0A] = static_cast<uint8_t>(b2);
                    const int raw = (b1 << 4) | b2;
                    const int tenths = raw - 0x80;
                    const double ratio =
                        1.0 + (static_cast<double>(tenths) / 10.0) / 220.0;
                    p.detune = static_cast<int16_t>(
                        std::llround(1200.0 * std::log2(ratio)));
                    refresh_voice_pitch(channel);
                }
                break;
            }
            case 0x18: break;
            case 0x19:
                p.volume = value;
                refresh_voice_gain(channel);
                refresh_insertion_routing_for_part(channel);
                break;
            case 0x1A: p.velocity_sense_depth = value; break;
            case 0x1B: p.velocity_sense_offset = value; break;
            case 0x1C:
                p.pan = value;
                refresh_voice_pan(channel);
                refresh_insertion_routing_for_part(channel);
                break;
            case 0x1D: p.note_limit_low = value; break;
            case 0x1E: p.note_limit_high = value; break;
            case 0x1F:
                p.xg_raw[0x59] = static_cast<uint8_t>(
                    clamp_val(static_cast<int>(value), 0, 0x5F));
                break; // CC1 controller number
            case 0x20:
                p.xg_raw[0x60] = static_cast<uint8_t>(
                    clamp_val(static_cast<int>(value), 0, 0x5F));
                break; // CC2 controller number
            case 0x21:
                p.chorus_send = value;
                refresh_voice_sends(channel);
                refresh_insertion_routing_for_part(channel);
                break;
            case 0x22:
                p.reverb_send = value;
                refresh_voice_sends(channel);
                refresh_insertion_routing_for_part(channel);
                break;
            case 0x23:
                p.xg_raw[0x40] = value ? 1 : 0;
                break; // BANK SELECT receive switch
            case 0x30: p.vibrato_rate = value; refresh_voice_pitch(channel); break;
            case 0x31: p.vibrato_depth = value; refresh_voice_pitch(channel); break;
            case 0x32: p.brightness = value; refresh_voice_filter(channel); break;
            case 0x33: p.resonance = value; refresh_voice_filter(channel); break;
            case 0x34: p.attack_time = value; refresh_voice_envelope(channel); refresh_voice_eg_rates(channel); break;
            case 0x35: p.decay_time = value; refresh_voice_envelope(channel); refresh_voice_eg_rates(channel); break;
            case 0x36: p.release_time = value; break;
            case 0x37: p.vibrato_delay = value; refresh_voice_pitch(channel); break;
            case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45:
            case 0x46: case 0x47: case 0x48: case 0x49: case 0x4A: case 0x4B:
                if (voice_mode_ == 0) {
                    p.scale_tuning[static_cast<size_t>(lo - 0x40)] =
                        static_cast<int8_t>(static_cast<int>(value) - 64);
                    refresh_voice_pitch(channel);
                }
                break;
            default: break;
        }
        return;
    }
    if (hi == 0x40 && (mid & 0xF0u) == 0x20u) {
        static constexpr uint8_t kGsPartToChannel[16] = {
            9, 0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 12, 13, 14, 15
        };
        const uint8_t channel = kGsPartToChannel[mid & 0x0Fu];
        PartState& p = parts_[static_cast<size_t>(channel)];
        const uint8_t value = data[0] & 0x7F;
        // GS 40 2n xx maps directly onto the XG part modulation matrix:
        // MOD -> MW (0x1D..), BEND (0x23..), CAF -> channel pressure
        // (0x4D..), PAF -> poly pressure (0x53..), CC1/CC2 -> AC1/AC2
        // (0x5A../0x61..). LFO1 pitch/filter/amp depths follow each block.
        bool pitch_dirty = false, gain_dirty = false, filter_dirty = false;
        switch (lo) {
            case 0x00: {
                const uint8_t clamped = static_cast<uint8_t>(
                    clamp_val(static_cast<int>(value), 40, 88));
                p.xg_raw[0x1D] = clamped;
                pitch_dirty = true;
                break;
            }
            case 0x01: p.xg_raw[0x1E] = value; filter_dirty = true; break;
            case 0x02: p.xg_raw[0x1F] = value; gain_dirty = true; break;
            case 0x04: p.xg_raw[0x20] = value; pitch_dirty = true; break;
            case 0x05: p.xg_raw[0x21] = value; filter_dirty = true; break;
            case 0x06: p.xg_raw[0x22] = value; gain_dirty = true; break;
            case 0x10:
                p.pitch_bend_range = static_cast<uint8_t>(
                    clamp_val(static_cast<int>(value) - 64, 0,
                              p.allow_extended_pitch_bend ? 127 : 24));
                p.xg_raw[0x23] = value;
                pitch_dirty = true;
                break;
            case 0x11: p.xg_raw[0x24] = value; filter_dirty = true; break;
            case 0x12: p.xg_raw[0x25] = value; gain_dirty = true; break;
            case 0x14: p.xg_raw[0x26] = value; pitch_dirty = true; break;
            case 0x15: p.xg_raw[0x27] = value; filter_dirty = true; break;
            case 0x16: p.xg_raw[0x28] = value; gain_dirty = true; break;
            case 0x20: p.xg_raw[0x4D] = value; pitch_dirty = true; break;
            case 0x21: p.xg_raw[0x4E] = value; filter_dirty = true; break;
            case 0x22: p.xg_raw[0x4F] = value; gain_dirty = true; break;
            case 0x24: p.xg_raw[0x50] = value; pitch_dirty = true; break;
            case 0x25: p.xg_raw[0x51] = value; filter_dirty = true; break;
            case 0x26: p.xg_raw[0x52] = value; gain_dirty = true; break;
            case 0x30: p.xg_raw[0x53] = value; pitch_dirty = true; break;
            case 0x31: p.xg_raw[0x54] = value; filter_dirty = true; break;
            case 0x32: p.xg_raw[0x55] = value; gain_dirty = true; break;
            case 0x34: p.xg_raw[0x56] = value; pitch_dirty = true; break;
            case 0x35: p.xg_raw[0x57] = value; filter_dirty = true; break;
            case 0x36: p.xg_raw[0x58] = value; gain_dirty = true; break;
            case 0x40: p.xg_raw[0x5A] = value; pitch_dirty = true; break;
            case 0x41: p.xg_raw[0x5B] = value; filter_dirty = true; break;
            case 0x42: p.xg_raw[0x5C] = value; gain_dirty = true; break;
            case 0x44: p.xg_raw[0x5D] = value; pitch_dirty = true; break;
            case 0x45: p.xg_raw[0x5E] = value; filter_dirty = true; break;
            case 0x46: p.xg_raw[0x5F] = value; gain_dirty = true; break;
            case 0x50: p.xg_raw[0x61] = value; pitch_dirty = true; break;
            case 0x51: p.xg_raw[0x62] = value; filter_dirty = true; break;
            case 0x52: p.xg_raw[0x63] = value; gain_dirty = true; break;
            case 0x54: p.xg_raw[0x64] = value; pitch_dirty = true; break;
            case 0x55: p.xg_raw[0x65] = value; filter_dirty = true; break;
            case 0x56: p.xg_raw[0x66] = value; gain_dirty = true; break;
            default: break;
        }
        if (pitch_dirty) refresh_voice_pitch(channel);
        if (filter_dirty) refresh_voice_filter(channel);
        if (gain_dirty) refresh_voice_gain(channel);
        return;
    }
}

void NativeEngine::apply_universal_realtime09(uint8_t sub_id,
                                              const uint8_t* data,
                                              size_t len) {
    if (data == nullptr) return;
    if (sub_id == 0x02) {
        // SGP2.OLD's real-time 0x7F dispatch table (0x10057B20) implements
        // only 09/01 (channel pressure) and 09/03 (CC); the poly-pressure
        // destination form 09/02 is not handled, so keep it an explicit no-op.
        return;
    }
    if (sub_id == 0x01) {
        if (len < 1) return;
        const int channel = static_cast<int>(data[0] & 0x0F);
        PartState& p = parts_[static_cast<size_t>(channel)];
        // Reference handler sub_10007240 resets all six destination depths
        // to defaults, then scans the pp/rr pairs for each destination (the
        // first matching pair wins; trailing pairs and unknown pp are ignored).
        static constexpr uint8_t kDefaults[6] = {64, 64, 64, 0, 0, 0};
        for (int i = 0; i < 6; ++i) p.xg_raw[0x4D + i] = kDefaults[i];
        for (int i = 0; i < 6; ++i) {
            int value = kDefaults[i];
            for (size_t off = 1; off + 1 < len; off += 2) {
                if (static_cast<int>(data[off] & 0x7F) == i) {
                    value = static_cast<int>(data[off + 1] & 0x7F);
                    break;
                }
            }
            switch (i) {
                case 0:
                    p.xg_raw[0x4D] = static_cast<uint8_t>(
                        clamp_val(value, 40, 88));
                    break;
                case 1: p.xg_raw[0x4E] = static_cast<uint8_t>(value); break;
                case 2: p.xg_raw[0x4F] = static_cast<uint8_t>(value); break;
                case 3: p.xg_raw[0x50] = static_cast<uint8_t>(value); break;
                case 4:
                    p.xg_raw[0x51] =
                        sysex_tables::kMasterControlTable51EA0[value];
                    break;
                case 5:
                    p.xg_raw[0x52] =
                        sysex_tables::kMasterControlTable51F20[value];
                    break;
                default: break;
            }
        }
        refresh_voice_pitch(channel);
        refresh_voice_gain(channel);
        refresh_voice_filter(channel);
        return;
    }
    if (sub_id == 0x03) {
        if (len < 2) return;
        const int channel = static_cast<int>(data[0] & 0x0F);
        const int cc_number = static_cast<int>(data[1] & 0x7F);
        if (!(cc_number != 0 &&
              (cc_number < 0x20 || cc_number > 0x3F) &&
              cc_number < 0x60)) {
            return;
        }
        PartState& p = parts_[static_cast<size_t>(channel)];
        if (p.xg_raw[0x60] != static_cast<uint8_t>(cc_number)) {
            p.ac_value[1] = 0;
            p.xg_raw[0x60] = static_cast<uint8_t>(cc_number);
        }
        static constexpr uint8_t kDefaults[6] = {64, 64, 64, 0, 0, 0};
        for (int i = 0; i < 6; ++i) p.xg_raw[0x61 + i] = kDefaults[i];
        for (int i = 0; i < 6; ++i) {
            int value = kDefaults[i];
            for (size_t off = 2; off + 1 < len; off += 2) {
                if (static_cast<int>(data[off] & 0x7F) == i) {
                    value = static_cast<int>(data[off + 1] & 0x7F);
                    break;
                }
            }
            switch (i) {
                case 0:
                    p.xg_raw[0x61] = static_cast<uint8_t>(
                        clamp_val(value, 40, 88));
                    break;
                case 1: p.xg_raw[0x62] = static_cast<uint8_t>(value); break;
                case 2: p.xg_raw[0x63] = static_cast<uint8_t>(value); break;
                case 3: p.xg_raw[0x64] = static_cast<uint8_t>(value); break;
                case 4:
                    p.xg_raw[0x65] =
                        sysex_tables::kMasterControlTable51EA0[value];
                    break;
                case 5:
                    p.xg_raw[0x66] =
                        sysex_tables::kMasterControlTable51F20[value];
                    break;
                default: break;
            }
        }
        refresh_voice_pitch(channel);
        refresh_voice_gain(channel);
        refresh_voice_filter(channel);
    }
}

void NativeEngine::apply_universal_realtime0a(const uint8_t* data,
                                              size_t len) {
    if (data == nullptr || len < 2) return;
    const int channel = static_cast<int>(data[0] & 0x0F);
    const int note = static_cast<int>(data[1] & 0x7F);
    if (note < 13 || note > 91) return;
    const PartState& p = parts_[static_cast<size_t>(channel)];
    if (p.part_mode <= 1) return;
    const int table = clamp_val(static_cast<int>(p.part_mode) - 2, 0, 7);
    DrumSetupOverride* d = drum_setup_table_mut(table, note);
    if (d == nullptr) return;
    // Reference handler sub_10007430 processes every cc/vv pair after the
    // channel+note header; unsupported selectors are explicit no-ops.
    for (size_t off = 2; off + 1 < len; off += 2) {
        const int selector = static_cast<int>(data[off] & 0x7F);
        const int value = static_cast<int>(data[off + 1] & 0x7F);
        switch (selector) {
            case 7:  // CC7 -> level
                d->level = static_cast<uint8_t>(value);
                d->mask |= 1u << 6;
                break;
            case 10: // CC10 -> pan (0 maps to 1)
                d->pan = static_cast<uint8_t>(value == 0 ? 1 : value);
                d->mask |= 1u << 7;
                break;
            case 91:
                d->reverb_send = static_cast<uint8_t>(value);
                d->mask |= 1u << 8;
                break;
            case 93:
                d->chorus_send = static_cast<uint8_t>(value);
                d->mask |= 1u << 9;
                break;
            default:
                // SGP2.OLD sub_100182C0 handles only selectors 7/10/91/93;
                // other Key-Based Instrument Controller selectors are ignored.
                break;
        }
    }
}

void NativeEngine::apply_global_parameter_control(const uint8_t* data,
                                                  size_t len) {
    if (data == nullptr || len < 7) return;
    if (data[0] != 0x01 || data[1] != 0x01 || data[2] != 0x01) return;
    const uint16_t mode = static_cast<uint16_t>(
        (static_cast<uint16_t>(data[3] & 0x7F) << 8) |
        static_cast<uint16_t>(data[4] & 0x7F));
    const int selector = static_cast<int>(data[5] & 0x7F);
    const int value = static_cast<int>(data[6] & 0x7F);
    if (mode == 0x0101) {
        // Mode 1: reverb type / reverb time (CF180/181 and CF182).
        if (selector == 0) {
            int idx = value;
            if (idx >= 9 || (idx >= 5 && idx <= 7)) idx = 4;
            const uint8_t msb = sysex_tables::kGpcReverbTypePairs[2 * idx];
            const uint8_t lsb = sysex_tables::kGpcReverbTypePairs[2 * idx + 1];
            xg_effects_[0].type_msb = msb;
            xg_effects_[0].type_lsb = lsb;
            xg_effects_[0].internal_type = static_cast<uint8_t>(
                xg_reverb_internal_type(msb, lsb));
            xg_effects_[0].gs_reverb_macro = -1;
            update_effect_config();
        } else if (selector == 1) {
            xg_effects_[0].gs_reverb_macro = -1;
            xg_effects_[0].params[0] =
                sysex_tables::kGpcReverbTimeTable[value];
            update_effect_config();
        }
    } else if (mode == 0x0102) {
        // Mode 2: chorus type and chorus matrix parameters.
        switch (selector) {
            case 0: {
                int idx = value >= 6 ? 2 : value;
                const uint8_t msb = sysex_tables::kGpcChorusTypePairs[2 * idx];
                const uint8_t lsb = sysex_tables::kGpcChorusTypePairs[2 * idx + 1];
                xg_effects_[1].type_msb = msb;
                xg_effects_[1].type_lsb = lsb;
                xg_effects_[1].internal_type = static_cast<uint8_t>(
                    xg_chorus_internal_type(msb, lsb));
                xg_effects_[1].send_to_reverb = 0;
                reset_effect_dsp();
                update_effect_config();
                break;
            }
            case 1:
                xg_effects_[1].params[0] =
                    sysex_tables::kGpcChorusParam0Table[value];
                update_effect_config();
                break;
            case 2:
                xg_effects_[1].params[1] =
                    xg_effects_[1].type_msb == 0x41
                        ? sysex_tables::kGpcChorusParam1A[value]
                        : sysex_tables::kGpcChorusParam1B[value];
                update_effect_config();
                break;
            case 3:
                xg_effects_[1].params[2] =
                    xg_effects_[1].type_msb == 0x41
                        ? sysex_tables::kGpcChorusParam2A[value]
                        : sysex_tables::kGpcChorusParam2B[value];
                update_effect_config();
                break;
            case 4:
                xg_effects_[1].send_to_reverb = static_cast<uint8_t>(value);
                update_effect_config();
                break;
            default: break;
        }
    }
}

void NativeEngine::apply_midi_tuning_scale(const uint8_t* data, size_t len) {
    if (data == nullptr || len < 15) return;
    const uint32_t mask =
        (static_cast<uint32_t>(data[0] & 0x03) << 14) |
        (static_cast<uint32_t>(data[1] & 0x7F) << 7) |
        static_cast<uint32_t>(data[2] & 0x7F);
    for (int channel = 0; channel < 16; ++channel) {
        if ((mask & (1u << channel)) == 0) continue;
        PartState& p = parts_[static_cast<size_t>(channel)];
        for (int i = 0; i < 12; ++i) {
            p.scale_tuning[static_cast<size_t>(i)] = static_cast<int8_t>(
                clamp_val(static_cast<int>(data[3 + i] & 0x7F) - 64,
                          -64, 63));
        }
        refresh_voice_pitch(channel);
    }
}

void NativeEngine::active_sensing() {
    active_sensing_seen_ = true;
    active_sensing_frame_ = render_frame_;
}

void NativeEngine::sysex(const std::vector<uint8_t>& bytes) {
    if (bytes.size() < 3 || bytes[0] != 0xF0) {
        return;
    }
    const SysExInfo info = classify_sysex(bytes);
    switch (info.kind) {
        case SysExKind::GmReset:
            all_notes_off();
            voice_mode_ = 1;
            gm_mode_ = 1;
            reset_all_parts();
            for (auto& part : parts_) {
                // GM mode ignores Bank Select and NRPN messages.
                part.xg_raw[0x40] = 0;  // Bank Select receive disabled
                part.xg_raw[0x37] = 0;  // NRPN receive disabled
            }
            reset_xg_effects();
            update_effect_config();
            break;
        case SysExKind::GmOff:
            all_notes_off();
            voice_mode_ = 1;
            gm_mode_ = 0;
            reset_all_parts();
            reset_xg_effects();
            update_effect_config();
            break;
        case SysExKind::Gm2Reset:
            all_notes_off();
            voice_mode_ = 1;
            gm_mode_ = 2;
            reset_all_parts();
            for (int ch = 0; ch < 16; ++ch) {
                PartState& part = parts_[static_cast<size_t>(ch)];
                part.bank_lsb = 0;
                part.program = 0;
                part.bank_msb = part.part_mode != 0 ? 120 : 121;
                resolve_active_patch(ch);
            }
            reset_xg_effects();
            // GM2 On arms the reference reverb/chorus types: sub_3CDCE(4)
            // loads reverb (1,7) and sub_3CE06(2) loads chorus (0x41,5).
            xg_effects_[0].type_msb = 1;
            xg_effects_[0].type_lsb = 7;
            xg_effects_[0].internal_type = 17;
            xg_effects_[1].type_msb = 0x41;
            xg_effects_[1].type_lsb = 5;
            xg_effects_[1].internal_type = 17;
            update_effect_config();
            break;
        case SysExKind::Tg300bOn:
        case SysExKind::GsReset:
            all_notes_off();
            voice_mode_ = 0;  // GS / TG300B bank/index path
            gm_mode_ = 0;
            reset_all_parts();
            if (parts_.size() > 9) {
                parts_[9].part_mode = 2;      // GS default internal Map1
                parts_[9].key_assign = 0;     // GS part 10 defaults to Single
                parts_[9].assign_mode = 0;
            }
            reset_xg_effects();
            xg_effects_[0].type_msb = 1;
            xg_effects_[0].type_lsb = 1;
            xg_effects_[0].internal_type = 2;
            xg_effects_[0].gs_reverb_macro = -1;
            xg_effects_[0].character = 0;
            xg_effects_[0].pre_lpf = 0;
            xg_effects_[1].type_msb = 0x41;
            xg_effects_[1].type_lsb = 0;
            xg_effects_[1].internal_type = 1;
            update_effect_config();
            for (int i = 0; i < 16; ++i) {
                xg_effects_[0].params[i] = kGsReverbResetParams[i];
            }
            xg_effects_[1].params[0] = 6;
            xg_effects_[1].params[1] = 54;
            xg_effects_[1].params[2] = 77;
            xg_effects_[1].params[3] = 106;
            update_effect_config();
            break;
        case SysExKind::XgReset:
            all_notes_off();
            voice_mode_ = 1;
            gm_mode_ = 0;
            reset_all_parts();
            reset_xg_effects();
            xg_effects_[2].type_msb = 0x05;
            xg_effects_[2].type_lsb = 0;
            xg_effects_[2].var_family = 0;
            xg_effects_[2].var_index = 0x0E;
            update_effect_config();
            // Original XG reset reloads the rate-dependent mix defaults and
            // reverb edit parameter 12 (the driver constructor starts with
            // the 22.05 kHz mix value 496 and param 12 = 50).
            effect_driver_.refresh_rate_mix_defaults();
            xg_effects_[0].params[12] = 0x34;
            update_effect_config();
            break;
        case SysExKind::MasterVolume:
            if (info.payload.size() >= 2) {
                master_volume_ = static_cast<uint8_t>(
                    clamp7(static_cast<int>(info.payload[1] & 0x7Fu)));
                for (int ch = 0; ch < 16; ++ch) refresh_voice_gain(ch);
                refresh_insertion_routing_for_master();
            }
            break;
        case SysExKind::MasterFineTuning:
            if (info.payload.size() >= 2) {
                const int ll = static_cast<int>(info.payload[0] & 0x7Fu);
                const int mm = static_cast<int>(info.payload[1] & 0x7Fu);
                const int fine =
                    (100 * (ll + ((mm - 64) << 7))) / 8192;
                master_fine_tune_cents_ = clamp_val(fine, -100, 100);
                for (int ch = 0; ch < 16; ++ch) refresh_voice_pitch(ch);
            }
            break;
        case SysExKind::MasterCoarseTuning:
            if (info.payload.size() >= 2) {
                const int mm = static_cast<int>(info.payload[1] & 0x7Fu);
                master_coarse_tune_semitones_ =
                    clamp_val(mm - 64, -12, 12);
                for (int ch = 0; ch < 16; ++ch) refresh_voice_pitch(ch);
            }
            break;
        case SysExKind::GlobalParameterControl:
            apply_global_parameter_control(info.payload.data(),
                                           info.payload.size());
            break;
        case SysExKind::UniversalRealtime09:
            apply_universal_realtime09(info.sub_id, info.payload.data(),
                                       info.payload.size());
            break;
        case SysExKind::UniversalRealtime0A:
            apply_universal_realtime0a(info.payload.data(),
                                       info.payload.size());
            break;
        case SysExKind::MidiTuningScale:
            apply_midi_tuning_scale(info.payload.data(), info.payload.size());
            break;
        case SysExKind::MasterTuning:
            if (info.payload.size() >= 3) {
                const int d0 = clamp_val(
                    static_cast<int>(info.payload[0] & 0x7Fu), 0, 15);
                const int d1 = clamp_val(
                    static_cast<int>(info.payload[1] & 0x7Fu), 0, 15);
                int v = clamp_val(16 * d0 + d1, 28, 228);
                master_tune_cents_ = clamp_val((5 * v - 640) / 5, -100, 100);
                for (int ch = 0; ch < 16; ++ch) refresh_voice_pitch(ch);
            }
            break;
        case SysExKind::XgParameter:
            if (info.has_address) {
                apply_xg_parameter(info.address, info.payload.data(),
                                   info.payload.size());
            }
            break;
        case SysExKind::GsParameter:
            if (info.has_address) {
                apply_gs_parameter(info.address, info.payload.data(),
                                   info.payload.size());
            }
            break;
        case SysExKind::XgBulkDump: {
            if (info.model_id == 0x4B) {
                // QS300 user-voice bulk dump: retain the raw block for query
                // and future voice import; it does not alter live XG state.
                if (!info.payload.empty()) {
                    qs300_bulk_ = info.payload;
                    qs300_bulk_address_ = info.address;
                }
                break;
            }
            if (!info.has_address || info.payload.empty()) {
                break;
            }
            const uint32_t base = info.address;
            const uint8_t hi = static_cast<uint8_t>((base >> 16) & 0x7Fu);
            const uint8_t mid = static_cast<uint8_t>((base >> 8) & 0x7Fu);
            const uint8_t lo = static_cast<uint8_t>(base & 0x7Fu);
            const uint8_t* data = info.payload.data();
            const size_t len = info.payload.size();
            if (hi == 0x08) {
                // Multi Part bulk data is a contiguous stream of 0x70-byte
                // part records. Feed one part record at a time so detune and
                // other multi-byte parameters stay aligned.
                size_t off = 0;
                int part = mid & 0x0F;
                while (off < len && part < 16) {
                    size_t chunk = 0x70;
                    if (off == 0 && lo != 0) {
                        chunk = 0x70 - lo;
                    }
                    if (chunk > len - off) chunk = len - off;
                    const uint32_t addr =
                        (static_cast<uint32_t>(0x08) << 16) |
                        (static_cast<uint32_t>(part) << 8) |
                        (off == 0 ? lo : 0);
                    apply_xg_parameter(addr, data + off, chunk);
                    off += chunk;
                    ++part;
                }
                break;
            }
            if (hi == 0x02 && mid == 0x01) {
                size_t off = 0;
                while (off < len) {
                    const uint32_t addr = base + static_cast<uint32_t>(off);
                    const uint8_t low = static_cast<uint8_t>(addr & 0x7Fu);
                    size_t step = 1;
                    if (low == 0x00 || low == 0x20 || low == 0x40) {
                        step = 2;
                    } else if (low >= 0x42 && low <= 0x55 &&
                               ((low - 0x42) & 1u) == 0) {
                        step = 2;
                    }
                    if (step > len - off) step = len - off;
                    apply_xg_parameter(addr, data + off, step);
                    off += step;
                }
                break;
            }
            if (hi == 0x00 && mid == 0x00) {
                size_t off = 0;
                while (off < len) {
                    const uint32_t addr = base + static_cast<uint32_t>(off);
                    const uint8_t low = static_cast<uint8_t>(addr & 0x7Fu);
                    const size_t step = (low == 0x00) ? 4 : 1;
                    const size_t n = step > len - off ? len - off : step;
                    apply_xg_parameter(addr, data + off, n);
                    off += n;
                }
                break;
            }
            // Drum setup and everything else: byte-addressed parameters.
            for (size_t off = 0; off < len; ++off) {
                const uint32_t addr = base + static_cast<uint32_t>(off);
                const uint8_t b = data[off];
                apply_xg_parameter(addr, &b, 1);
            }
            break;
        }
        default:
            break;
    }
}

void NativeEngine::configure(const ParamTables& param_tables,
                             const StaticTables& render_tables,
                             const std::vector<uint8_t>& wave,
                             const Metadata* metadata) {
    configure(param_tables, render_tables,
              wave.empty() ? nullptr : wave.data(), wave.size(), metadata);
}

void NativeEngine::configure(const ParamTables& param_tables,
                             const StaticTables& render_tables,
                             const uint8_t* wave, size_t wave_size,
                             const Metadata* metadata) {
    metadata_ = metadata;
    if (!mu_basic_voice_map_explicit_) {
        mu_basic_voice_map_ =
            metadata != nullptr && metadata->has_voice_map_appendix &&
            metadata->voice_map_default_basic;
    }
    params_ = VoiceParamEngine{};
    params_.tables = &param_tables;
    params_.rate_hz = 22050;
    params_.pitch_scale = 256;
    params_.pitch_bias = 256;
    params_.pending_initial = 128;
    // Command 4/2 enables the bit-30 kernel path; command 4/3 enables the
    // per-voice filter update path (bit 27, sub_1826A case 3).
    params_.flags_6E0F0 = 0xC8000000;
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
    voice_element_.fill(nullptr);
    voice_drum_desc_.fill(nullptr);
    voice_velocity_.fill(0);
    voice_sound117_.fill(0);
    voice_sound118_.fill(0);
    voice_is_drum_.fill(0);
    voice_ext_drum_.fill(0);
    voice_alt_group_.fill(0);
    voice_instance_.fill(0);
    next_note_instance_ = 1;
    voice_attack_time_.fill(64);
    voice_decay_time_.fill(64);
    part_last_note_.fill(-1);
    part_last_pressed_note_.fill(60);
    voice_porta_offset_cents_.fill(0);
    voice_porta_accum_.fill(0);
    voice_porta_active_.fill(0);
    voice_lfo_phase_.fill(0.0f);
    voice_lfo_base_delay_.fill(0);
    voice_lfo_base_target_.fill(0);
    voice_lfo_base_step_.fill(0);
    voice_lfo_base_immediate_.fill(0);
    for (auto& st : filter_eg_) st = FilterEgState{};
    for (auto& st : pitch_eg_) st = PitchEgState{};
    eg_tick_index_ = 0;
    eg_frames_until_tick_ = 0;
    controller_tick_index_ = 0;
    controller_chunk_remaining_ = 0;
    reset_voice_pool();
    reset_all_parts();
    reset_all_voices(params_);

    render_tables_.phase_table = render_tables.phase_table.data();
    render_tables_.decay_table = render_tables.decay_table.data();
    render_tables_.gain_table = render_tables.gain_table.data();
    render_tables_.table304 = kTable480D0;
    render_tables_.table308 = kTable480F0;
    env_.wave = wave_size == 0 ? nullptr : wave;
    env_.wave_size = wave_size;
    env_.wave_chunks = nullptr;
    env_.wave_chunk_count = 0;
    env_.wave_chunk_shift = 0;
    env_.wave_chunk_mask = 0;
    env_.tables = &render_tables_;
    env_.output = nullptr;

    reverb_buffer_.assign(0x8000, 0.0f);
    chorus_delay_.assign(0x2000, 0.0f);
    variation_delay_.assign(0x8000, 0.0f);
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
    reset_xg_effects();
    update_effect_config();
}

void NativeEngine::set_mu_basic_voice_map(bool basic) {
    mu_basic_voice_map_ = basic;
    mu_basic_voice_map_explicit_ = true;
    if (metadata_ != nullptr) {
        for (int ch = 0; ch < 16; ++ch) {
            resolve_active_patch(ch);
        }
    }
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
    voice_element_.fill(nullptr);
    voice_drum_desc_.fill(nullptr);
    voice_velocity_.fill(0);
    voice_sound117_.fill(0);
    voice_sound118_.fill(0);
    voice_is_drum_.fill(0);
    voice_ext_drum_.fill(0);
    voice_alt_group_.fill(0);
    voice_instance_.fill(0);
    next_note_instance_ = 1;
    voice_attack_time_.fill(64);
    voice_decay_time_.fill(64);
    part_last_note_.fill(-1);
    part_last_pressed_note_.fill(60);
    voice_porta_offset_cents_.fill(0);
    voice_porta_accum_.fill(0);
    voice_porta_active_.fill(0);
    voice_lfo_phase_.fill(0.0f);
    voice_lfo_base_delay_.fill(0);
    voice_lfo_base_target_.fill(0);
    voice_lfo_base_step_.fill(0);
    voice_lfo_base_immediate_.fill(0);
    for (auto& st : filter_eg_) st = FilterEgState{};
    for (auto& st : pitch_eg_) st = PitchEgState{};
    eg_tick_index_ = 0;
    eg_frames_until_tick_ = 0;
    reset_voice_pool();
}

void NativeEngine::configure(const ParamTables& param_tables,
                             const StaticTables& render_tables,
                             const bank::WaveBank& wave_bank,
                             const Metadata* metadata) {
    if (wave_bank.has_chunked_stage1()) {
        configure(param_tables, render_tables, nullptr,
                  wave_bank.stage1_size(), metadata);
        wave_chunks_.clear();
        wave_chunks_.reserve(wave_bank.stage1_chunks.size());
        for (const auto& chunk : wave_bank.stage1_chunks) {
            wave_chunks_.push_back(chunk.data());
        }
        env_.wave_chunks = wave_chunks_.data();
        env_.wave_chunk_count = wave_chunks_.size();
        const size_t chunk_size = wave_bank.stage1_chunk_size;
        size_t shift = 0;
        while ((size_t{1} << shift) < chunk_size) {
            ++shift;
        }
        env_.wave_chunk_shift = shift;
        env_.wave_chunk_mask = chunk_size - 1;
        return;
    }
    configure(param_tables, render_tables, wave_bank.stage1_data(),
              wave_bank.stage1_size(), metadata);
}

void NativeEngine::set_sample_rate(int rate_hz) {
    if (rate_hz > 0) {
        output_rate_hz_ = rate_hz;
        // The driver renders voices at 33.075 kHz when the output is
        // 44.1 kHz, then upsamples the four ring slices by 4/3 (ratio code 3).
        const int internal_rate = rate_hz == 44100 ? 33075 : rate_hz;
        params_.rate_hz = internal_rate;
        params_.pitch_scale = envelope_rate_scale(internal_rate);
        env_.control_num = 1;
        env_.control_den = 1;
        env_.filter_coeff_scale = 1.0f;
        if (!reverb_buffer_.empty()) {
            update_effect_config();
        }
    }
}

void NativeEngine::set_polyphony(int voices) {
    if (voices < kMinPolyphony) {
        voices = kMinPolyphony;
    } else if (voices > kMaxPolyphony) {
        voices = kMaxPolyphony;
    }
    if (voices == polyphony_) {
        return;
    }
    resize_voice_pool(voices);
}

void NativeEngine::reset_voice_pool() {
    for (int i = 0; i < 512; ++i) {
        voice_pool_free_ring_[static_cast<size_t>(i)] =
            static_cast<int16_t>(i);
    }
    voice_pool_free_ring_[512] = -2;
    voice_pool_head_ = 0;
    voice_pool_tail_ = 512;
    voice_pool_inactive_.fill(-1);
    voice_pool_inactive_top_ = -1;
    voice_part_next_.fill(-1);
    voice_part_head_.fill(-1);
    voice_part_tail_.fill(-1);
    voice_chain_count_.fill(0);
    voice_chain_next_.fill(-1);
    voice_priority_byte_.fill(0);
    voice_held_.fill(0);
    voice_mark_.fill(0);
    work_refresh_word_ = 0;
    controller_pitch_dirty_ = 0;
    controller_filter_dirty_ = 0;
    controller_envelope_dirty_ = 0;
    controller_eg_rates_dirty_ = 0;
    const int target =
        std::clamp(polyphony_, kMinPolyphony, kMaxPolyphony);
    polyphony_ = 512;
    resize_voice_pool(target);
}

int NativeEngine::voice_pool_free_count() const {
    int count = voice_pool_tail_ - voice_pool_head_;
    if (count < 0) {
        count += 513;
    }
    return count;
}

int NativeEngine::pop_voice_pool_slot() {
    if (voice_pool_free_count() <= 0) {
        return -1;
    }
    const int slot =
        voice_pool_free_ring_[static_cast<size_t>(voice_pool_head_)];
    voice_pool_free_ring_[static_cast<size_t>(voice_pool_head_)] = -2;
    ++voice_pool_head_;
    if (voice_pool_head_ > 512) {
        voice_pool_head_ = 0;
    }
    if (slot < 0 || slot >= 512) {
        return -1;
    }
    return slot;
}

void NativeEngine::push_voice_pool_slot(int slot) {
    if (slot < 0 || slot >= 512) {
        return;
    }
    voice_pool_free_ring_[static_cast<size_t>(voice_pool_tail_)] =
        static_cast<int16_t>(slot);
    ++voice_pool_tail_;
    if (voice_pool_tail_ > 512) {
        voice_pool_tail_ = 0;
    }
}

int NativeEngine::pop_voice_inactive_slot() {
    if (voice_pool_inactive_top_ < 0) {
        return -1;
    }
    const int slot =
        voice_pool_inactive_[static_cast<size_t>(voice_pool_inactive_top_)];
    voice_pool_inactive_[static_cast<size_t>(voice_pool_inactive_top_)] = -1;
    --voice_pool_inactive_top_;
    return slot;
}

void NativeEngine::push_voice_inactive_slot(int slot) {
    if (slot < 0 || slot >= 512 || voice_pool_inactive_top_ >= 511) {
        return;
    }
    ++voice_pool_inactive_top_;
    voice_pool_inactive_[static_cast<size_t>(voice_pool_inactive_top_)] =
        static_cast<int16_t>(slot);
}

void NativeEngine::attach_voice_to_part(int slot, int channel) {
    if (slot < 0 || slot >= 512 || channel < 0 || channel >= 16) {
        return;
    }
    voice_part_next_[static_cast<size_t>(slot)] = -1;
    const int tail = voice_part_tail_[static_cast<size_t>(channel)];
    if (tail >= 0 && tail < 512) {
        voice_part_next_[static_cast<size_t>(tail)] =
            static_cast<int16_t>(slot);
    } else {
        voice_part_head_[static_cast<size_t>(channel)] =
            static_cast<int16_t>(slot);
    }
    voice_part_tail_[static_cast<size_t>(channel)] =
        static_cast<int16_t>(slot);
}

void NativeEngine::detach_voice_from_part(int slot, int channel) {
    if (slot < 0 || slot >= 512) {
        return;
    }
    auto unlink_from = [&](int ch) {
        int prev = -1;
        int cur = voice_part_head_[static_cast<size_t>(ch)];
        while (cur >= 0 && cur < 512) {
            if (cur == slot) {
                const int next =
                    voice_part_next_[static_cast<size_t>(cur)];
                if (prev >= 0) {
                    voice_part_next_[static_cast<size_t>(prev)] =
                        static_cast<int16_t>(next);
                } else {
                    voice_part_head_[static_cast<size_t>(ch)] =
                        static_cast<int16_t>(next);
                }
                if (voice_part_tail_[static_cast<size_t>(ch)] == slot) {
                    voice_part_tail_[static_cast<size_t>(ch)] =
                        static_cast<int16_t>(prev);
                }
                voice_part_next_[static_cast<size_t>(slot)] = -1;
                return true;
            }
            prev = cur;
            cur = voice_part_next_[static_cast<size_t>(cur)];
        }
        return false;
    };
    if (channel >= 0 && channel < 16 && unlink_from(channel)) {
        return;
    }
    for (int ch = 0; ch < 16; ++ch) {
        if (unlink_from(ch)) {
            return;
        }
    }
}

void NativeEngine::part_voice_counts(int channel, int* total,
                                     int* held) const {
    int count_total = 0;
    int count_held = 0;
    if (channel >= 0 && channel < 16) {
        int cur = voice_part_head_[static_cast<size_t>(channel)];
        while (cur >= 0 && cur < 512) {
            if ((params_.active_mask[static_cast<size_t>(cur >> 5)] &
                 (1u << (cur & 31))) != 0) {
                ++count_total;
                if (voice_held_[static_cast<size_t>(cur)] != 0) {
                    ++count_held;
                }
            }
            cur = voice_part_next_[static_cast<size_t>(cur)];
        }
    }
    if (total != nullptr) *total = count_total;
    if (held != nullptr) *held = count_held;
}

void NativeEngine::set_reverb_enabled(bool enabled) {
    if (reverb_enabled_ == enabled) return;
    reverb_enabled_ = enabled;
    if (!reverb_buffer_.empty()) update_effect_config();
}

void NativeEngine::set_chorus_enabled(bool enabled) {
    if (chorus_enabled_ == enabled) return;
    chorus_enabled_ = enabled;
    if (!reverb_buffer_.empty()) update_effect_config();
}

void NativeEngine::set_variation_enabled(bool enabled) {
    if (variation_enabled_ == enabled) return;
    variation_enabled_ = enabled;
    if (!reverb_buffer_.empty()) update_effect_config();
}

void NativeEngine::set_lag_free_controllers(bool lag_free) {
    if (lag_free == lag_free_controllers_) return;
    lag_free_controllers_ = lag_free;
    if (lag_free_controllers_) {
        // Switching back to immediate mode: flush any deferred updates rather
        // than leaving the last controller change unapplied.
        const uint16_t pitch = controller_pitch_dirty_;
        const uint16_t filter = controller_filter_dirty_;
        const uint16_t envelope = controller_envelope_dirty_;
        const uint16_t eg_rates = controller_eg_rates_dirty_;
        controller_pitch_dirty_ = 0;
        controller_filter_dirty_ = 0;
        controller_envelope_dirty_ = 0;
        controller_eg_rates_dirty_ = 0;
        for (int ch = 0; ch < 16; ++ch) {
            const uint16_t bit = static_cast<uint16_t>(1u << ch);
            if ((pitch & bit) != 0) apply_voice_pitch_refresh(ch);
            if ((filter & bit) != 0) apply_voice_filter_refresh(ch);
            if ((envelope & bit) != 0) apply_voice_envelope_refresh(ch);
            if ((eg_rates & bit) != 0) apply_voice_eg_rates_refresh(ch);
        }
    }
}

void NativeEngine::advance_controller_scheduler_frames(int frames) {
    if (lag_free_controllers_ || frames <= 0) return;
    int remaining = frames;
    while (remaining > 0) {
        if (controller_chunk_remaining_ <= 0) {
            run_controller_dirty_tick();
            run_controller_rotation_tick();
            ++controller_tick_index_;
            controller_chunk_remaining_ =
                eg_tick_schedule_[controller_tick_index_ & 15u];
        }
        const int take = std::min(remaining, controller_chunk_remaining_);
        controller_chunk_remaining_ -= take;
        remaining -= take;
    }
}

int NativeEngine::voice_chain_score(int slot) {
    if (slot < 0 || slot >= 512) {
        return 0;
    }
    int count = voice_chain_count_[static_cast<size_t>(slot)];
    if (count <= 0) {
        count = 1;
    }
    int result = 0;
    int cur = slot;
    for (int i = 0; i < count; ++i) {
        if (cur < 0 || cur >= 512) {
            break;
        }
        voice_mark_[static_cast<size_t>(cur)] = 1;
        result = std::max(
            result, static_cast<int>(voice_priority_byte_[static_cast<size_t>(cur)]));
        const int next = voice_chain_next_[static_cast<size_t>(cur)];
        if (next < 0 || next >= 512 || next == cur) {
            break;
        }
        cur = next;
    }
    return result;
}

int NativeEngine::select_part_voice_chain(int channel, bool released_only) {
    if (channel < 0 || channel >= 16) {
        return -1;
    }
    voice_mark_.fill(0);
    int min_note = 256;
    if (!released_only) {
        int cur = voice_part_head_[static_cast<size_t>(channel)];
        while (cur >= 0 && cur < 512) {
            if ((params_.active_mask[static_cast<size_t>(cur >> 5)] &
                 (1u << (cur & 31))) != 0) {
                const int note = voice_note_[static_cast<size_t>(cur)] < 0
                    ? 255 : static_cast<int>(voice_note_[static_cast<size_t>(cur)]);
                if (note < min_note) {
                    min_note = note;
                }
            }
            cur = voice_part_next_[static_cast<size_t>(cur)];
        }
    }
    int best = -1;
    int best_score = 256;
    int alternative = -1;
    int alternative_score = 256;
    int cur = voice_part_head_[static_cast<size_t>(channel)];
    while (cur >= 0 && cur < 512) {
        const int next = voice_part_next_[static_cast<size_t>(cur)];
        if ((params_.active_mask[static_cast<size_t>(cur >> 5)] &
             (1u << (cur & 31))) == 0 ||
            voice_mark_[static_cast<size_t>(cur)] != 0) {
            cur = next;
            continue;
        }
        if (released_only &&
            voice_held_[static_cast<size_t>(cur)] != 0) {
            cur = next;
            continue;
        }
        const int note = voice_note_[static_cast<size_t>(cur)] < 0
            ? 255 : static_cast<int>(voice_note_[static_cast<size_t>(cur)]);
        const int score = voice_chain_score(cur);
        if (best < 0 || score < best_score) {
            best = cur;
            best_score = score;
        }
        if (!released_only && note != min_note &&
            (alternative < 0 || score < alternative_score)) {
            alternative = cur;
            alternative_score = score;
        }
        cur = next;
    }
    if (!released_only && best >= 0 && alternative >= 0) {
        const int best_note = voice_note_[static_cast<size_t>(best)] < 0
            ? 255 : static_cast<int>(voice_note_[static_cast<size_t>(best)]);
        if (best_note == min_note) {
            return alternative;
        }
    }
    return best;
}

int NativeEngine::select_global_voice_victim() {
    voice_mark_.fill(0);
    int best = -1;
    int best_score = 256;
    for (int i = 0; i < 512; ++i) {
        if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
             (1u << (i & 31))) == 0 ||
            voice_mark_[static_cast<size_t>(i)] != 0) {
            continue;
        }
        const int score = voice_chain_score(i);
        if (best < 0 || score < best_score) {
            best = i;
            best_score = score;
        }
    }
    return best;
}

int NativeEngine::select_voice_steal_victim(int requesting_channel) {
    // Driver sub_3940A: scan parts in descending internal part order. The
    // XG driver's part order is drum channel 9 first, then channels 0..8 and
    // 10..15; scanning descending picks channel 15 first and channel 9 last.
    static constexpr int kPartToChannel[16] = {
        9, 0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 12, 13, 14, 15};
    std::array<int, 16> total{};
    std::array<int, 16> held{};
    for (int ch = 0; ch < 16; ++ch) {
        part_voice_counts(ch, &total[static_cast<size_t>(ch)],
                          &held[static_cast<size_t>(ch)]);
    }
    const int fallback =
        requesting_channel >= 0 && requesting_channel < 16 &&
                total[static_cast<size_t>(requesting_channel)] != 0
            ? requesting_channel : -1;
    int over_reserve = -1;
    for (int p = 15; p >= 0; --p) {
        const int ch = kPartToChannel[p];
        const int count = total[static_cast<size_t>(ch)];
        const int reserve =
            static_cast<int>(parts_[static_cast<size_t>(ch)].element_reserve);
        if (count != 0 && count > reserve) {
            if (over_reserve < 0) {
                over_reserve = ch;
            }
            if (count > held[static_cast<size_t>(ch)]) {
                const int victim = select_part_voice_chain(ch, true);
                if (victim >= 0) {
                    return victim;
                }
            }
        }
    }
    if (over_reserve >= 0) {
        return select_part_voice_chain(over_reserve, false);
    }
    if (fallback >= 0) {
        return select_part_voice_chain(fallback, false);
    }
    return -1;
}

void NativeEngine::unlink_voice_from_chain(int slot) {
    if (slot < 0 || slot >= 512) {
        return;
    }
    const int count = voice_chain_count_[static_cast<size_t>(slot)];
    if (count <= 1) {
        voice_chain_count_[static_cast<size_t>(slot)] = 0;
        voice_chain_next_[static_cast<size_t>(slot)] = -1;
        return;
    }
    const int next_after = voice_chain_next_[static_cast<size_t>(slot)];
    int prev = slot;
    int node = next_after;
    int guard = 0;
    while (node != slot && node >= 0 && node < 512 && guard <= count + 1) {
        prev = node;
        node = voice_chain_next_[static_cast<size_t>(node)];
        ++guard;
    }
    if (prev != slot) {
        voice_chain_next_[static_cast<size_t>(prev)] =
            static_cast<int16_t>(next_after);
    }
    const int new_count = count - 1;
    int cur = next_after;
    for (int i = 0; i < new_count; ++i) {
        if (cur < 0 || cur >= 512 || cur == slot) {
            break;
        }
        voice_chain_count_[static_cast<size_t>(cur)] =
            static_cast<uint8_t>(new_count);
        if (new_count == 1) {
            voice_chain_next_[static_cast<size_t>(cur)] =
                static_cast<int16_t>(cur);
        }
        cur = voice_chain_next_[static_cast<size_t>(cur)];
    }
    voice_chain_count_[static_cast<size_t>(slot)] = 0;
    voice_chain_next_[static_cast<size_t>(slot)] = -1;
}

int NativeEngine::free_voice_chain(int slot) {
    if (slot < 0 || slot >= 512) {
        return 0;
    }
    int count = voice_chain_count_[static_cast<size_t>(slot)];
    if (count <= 0) {
        count = 1;
    }
    int cur = slot;
    int freed = 0;
    for (int i = 0; i < count; ++i) {
        if (cur < 0 || cur >= 512) {
            break;
        }
        const int next = voice_chain_next_[static_cast<size_t>(cur)];
        const bool active =
            (params_.active_mask[static_cast<size_t>(cur >> 5)] &
             (1u << (cur & 31))) != 0;
        const int channel = voice_channel_[static_cast<size_t>(cur)];
        if (active) {
            steal_voice(params_, cur);
        }
        detach_voice_from_part(cur, channel);
        voice_chain_count_[static_cast<size_t>(cur)] = 0;
        voice_chain_next_[static_cast<size_t>(cur)] = -1;
        clear_voice_metadata(cur);
        push_voice_pool_slot(cur);
        ++freed;
        if (next == slot && i + 1 < count) {
            break;
        }
        cur = next;
    }
    return freed;
}

void NativeEngine::retire_voice_slot(int slot, bool steal_to_spare) {
    if (slot < 0 || slot >= 512) {
        return;
    }
    const bool active =
        (params_.active_mask[static_cast<size_t>(slot >> 5)] &
         (1u << (slot & 31))) != 0;
    const int channel = voice_channel_[static_cast<size_t>(slot)];
    if (active) {
        if (steal_to_spare) {
            steal_voice(params_, slot);
        } else {
            deactivate_voice(params_, slot);
        }
    }
    detach_voice_from_part(slot, channel);
    voice_chain_count_[static_cast<size_t>(slot)] = 0;
    voice_chain_next_[static_cast<size_t>(slot)] = -1;
    clear_voice_metadata(slot);
    if (active) {
        push_voice_pool_slot(slot);
    }
}

bool NativeEngine::allocate_note_voice_slots(int channel, int needed,
                                             std::array<int, 2>* slots) {
    if (slots == nullptr || needed <= 0 || needed > 2) {
        return false;
    }
    slots->fill(-1);
    int remaining = needed - voice_pool_free_count();
    while (remaining > 0) {
        const int victim = select_voice_steal_victim(channel);
        if (victim < 0) {
            return false;
        }
        const int freed = free_voice_chain(victim);
        if (freed <= 0) {
            return false;
        }
        remaining -= freed;
    }
    for (int i = 0; i < needed; ++i) {
        const int slot = pop_voice_pool_slot();
        if (slot < 0 || slot >= 512) {
            for (int j = 0; j < i; ++j) {
                push_voice_pool_slot((*slots)[static_cast<size_t>(j)]);
            }
            return false;
        }
        (*slots)[static_cast<size_t>(i)] = slot;
    }
    return true;
}

void NativeEngine::resize_voice_pool(int new_size) {
    if (new_size < kMinPolyphony) {
        new_size = kMinPolyphony;
    } else if (new_size > kMaxPolyphony) {
        new_size = kMaxPolyphony;
    }
    const int old_size = polyphony_;
    if (new_size == old_size) {
        return;
    }
    if (new_size < old_size) {
        // Driver sub_3342B shrink path: drain low-priority voices while
        // (512 - free ring count) > new target, then move old-new free
        // slots from the ring head to the inactive LIFO stack.
        while (512 - voice_pool_free_count() > new_size) {
            const int victim = select_global_voice_victim();
            if (victim < 0) {
                break;
            }
            const int freed = free_voice_chain(victim);
            if (freed <= 0) {
                break;
            }
        }
        const int moves = old_size - new_size;
        for (int i = 0; i < moves; ++i) {
            const int slot = pop_voice_pool_slot();
            if (slot < 0) {
                break;
            }
            push_voice_inactive_slot(slot);
        }
    } else {
        const int moves = new_size - old_size;
        for (int i = 0; i < moves; ++i) {
            const int slot = pop_voice_inactive_slot();
            if (slot >= 0 && slot < 512) {
                push_voice_pool_slot(slot);
            }
        }
    }
    polyphony_ = new_size;
}

void NativeEngine::clear_voice_metadata(int index) {
    if (index < 0 || index >= 512) {
        return;
    }
    voice_note_[static_cast<size_t>(index)] = -1;
    voice_channel_[static_cast<size_t>(index)] = -1;
    voice_pending_release_[static_cast<size_t>(index)] = 0;
    voice_held_sustain_[static_cast<size_t>(index)] = 0;
    voice_held_sostenuto_[static_cast<size_t>(index)] = 0;
    voice_sostenuto_captured_[static_cast<size_t>(index)] = 0;
    voice_element_[static_cast<size_t>(index)] = nullptr;
    voice_drum_desc_[static_cast<size_t>(index)] = nullptr;
    voice_velocity_[static_cast<size_t>(index)] = 0;
    voice_is_drum_[static_cast<size_t>(index)] = 0;
    voice_ext_drum_[static_cast<size_t>(index)] = 0;
    voice_porta_offset_cents_[static_cast<size_t>(index)] = 0;
    voice_porta_accum_[static_cast<size_t>(index)] = 0;
    voice_porta_active_[static_cast<size_t>(index)] = 0;
    voice_lfo_phase_[static_cast<size_t>(index)] = 0.0f;
    filter_eg_[static_cast<size_t>(index)] = FilterEgState{};
    pitch_eg_[static_cast<size_t>(index)] = PitchEgState{};
    voice_delayed_decay_pending_[static_cast<size_t>(index)] = 0;
    voice_delayed_decay_target_[static_cast<size_t>(index)] = 0;
    voice_delayed_decay_rate_[static_cast<size_t>(index)] = 0;
    voice_priority_byte_[static_cast<size_t>(index)] = 0;
    voice_held_[static_cast<size_t>(index)] = 0;
    voice_mark_[static_cast<size_t>(index)] = 0;
}

void NativeEngine::deactivate_index(int index) {
    if (index < 0 || index >= 512) {
        return;
    }
    if ((params_.active_mask[static_cast<size_t>(index >> 5)] &
         (1u << (index & 31))) == 0) {
        clear_voice_metadata(index);
        return;
    }
    unlink_voice_from_chain(index);
    retire_voice_slot(index, false);
}

void NativeEngine::release_voice_mono(int index, int channel) {
    if (index < 0 || index >= 512 ||
        channel < 0 || channel >= 16) {
        return;
    }
    // Mono Note On replacement calls sub_37B76 then sub_3952A, which clears
    // the voice active flag immediately so the old layers do not overlap the
    // replacement note. Mono Note Off still uses release_voice() below.
    (void)channel;
    deactivate_index(index);
}

void NativeEngine::retune_mono_voice(int index, int channel, int new_note,
                                     int velocity) {
    if (index < 0 || index >= 512 || channel < 0 || channel >= 16) return;
    const int old_note = voice_note_[static_cast<size_t>(index)];
    if (old_note < 0 || old_note >= 128 || new_note < 0 || new_note >= 128) return;
    const PartState& part = parts_[static_cast<size_t>(channel)];
    auto target_base = [&](int base_cents, int note_key) {
        int value = base_cents + part_pitch_offset_cents(part) +
                    static_cast<int>(part.note_shift) * 100 +
                    master_pitch_offset_cents();
        if (note_key >= 0 && note_key < 128) {
            value += static_cast<int>(
                part.scale_tuning[static_cast<size_t>(note_key % 12)]);
        }
        value += part_aftertouch_pitch_cents(part, note_key);
        return value;
    };
    const int peg_cents =
        static_cast<int>(pitch_eg_[static_cast<size_t>(index)].level) >> 2;
    const int old_abs =
        target_base(static_cast<int>(voice_base_pitch_cents_[static_cast<size_t>(index)]),
                    old_note) +
        peg_cents;
    voice_base_pitch_cents_[static_cast<size_t>(index)] =
        static_cast<int16_t>(static_cast<int>(
            voice_base_pitch_cents_[static_cast<size_t>(index)]) +
            (new_note - old_note) * 100);
    voice_note_[static_cast<size_t>(index)] = static_cast<int16_t>(new_note);
    voice_velocity_[static_cast<size_t>(index)] =
        static_cast<uint8_t>(velocity & 0x7F);
    const int new_abs =
        target_base(static_cast<int>(voice_base_pitch_cents_[static_cast<size_t>(index)]),
                    new_note) +
        peg_cents;
    int offset = 0;
    if (part.portamento != 0 && part.portamento_time > 0) {
        offset = old_abs - new_abs;
        if (offset < -32767) offset = -32767;
        if (offset > 32767) offset = 32767;
    }
    voice_porta_offset_cents_[static_cast<size_t>(index)] =
        static_cast<int16_t>(offset);
    voice_porta_accum_[static_cast<size_t>(index)] = 0;
    voice_porta_active_[static_cast<size_t>(index)] = offset != 0 ? 1 : 0;
}

void NativeEngine::advance_portamento_tick() {
    for (int i = 0; i < 512; ++i) {
        if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
             (1u << (i & 31))) == 0) continue;
        if (voice_is_drum_[static_cast<size_t>(i)] != 0) continue;
        if (voice_porta_active_[static_cast<size_t>(i)] == 0) continue;
        const int ch = voice_channel_[static_cast<size_t>(i)];
        if (ch < 0 || ch >= 16) continue;
        const PartState& part = parts_[static_cast<size_t>(ch)];
        int time = static_cast<int>(part.portamento_time);
        if (time <= 0) {
            voice_porta_offset_cents_[static_cast<size_t>(i)] = 0;
            voice_porta_accum_[static_cast<size_t>(i)] = 0;
            voice_porta_active_[static_cast<size_t>(i)] = 0;
            continue;
        }
        if (time > 127) time = 127;
        const int target = 0;
        int current = static_cast<int>(voice_porta_offset_cents_[static_cast<size_t>(i)]);
        if (current == target) {
            voice_porta_accum_[static_cast<size_t>(i)] = 0;
            voice_porta_active_[static_cast<size_t>(i)] = 0;
            continue;
        }
        int16_t accum = voice_porta_accum_[static_cast<size_t>(i)];
        const int v2 = static_cast<int>(kPortaRateTable[static_cast<size_t>(time)]);
        if (time >= 24) {
            const int low2 = 2 * (v2 & 0xFF);
            const int high2 = 2 * (v2 >> 8);
            if (target <= current) {
                accum = static_cast<int16_t>(static_cast<int>(accum) - low2);
                const int v12 = static_cast<int>(accum);
                int next = current - high2;
                const int v14 = v12 / 256;
                if (v14 != 0) {
                    next += v14;
                    accum = static_cast<int16_t>(
                        static_cast<uint8_t>(static_cast<unsigned>(v12) & 0xFFu));
                }
                current = target <= next ? next : target;
            } else {
                accum = static_cast<int16_t>(static_cast<int>(accum) + low2);
                const int v9 = static_cast<int>(accum);
                int next = current + high2;
                const int v11 = v9 / 256;
                if (v11 != 0) {
                    next += v11;
                    accum = static_cast<int16_t>(
                        static_cast<uint8_t>(static_cast<unsigned>(v9) & 0xFFu));
                }
                current = target >= next ? next : target;
            }
        } else {
            const int step = 2 * v2;
            if (target > current) {
                const int next = current + step;
                current = target >= next ? next : target;
            } else {
                const int next = current - step;
                current = target > next ? target : next;
            }
        }
        voice_porta_offset_cents_[static_cast<size_t>(i)] =
            static_cast<int16_t>(current);
        voice_porta_accum_[static_cast<size_t>(i)] = accum;
        if (current == 0) {
            voice_porta_active_[static_cast<size_t>(i)] = 0;
        }
    }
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
    // CC72=0 is the fastest release setting, not an immediate voice kill:
    // driver sub_3C2CC still maps it through the release curve/parameter
    // (element72 + 32, clamped to 55) before the envelope runs. Hard
    // deactivating here silently dropped short notes whose Note Off fell
    // before the first render block.
    const int base = voice_release_base_[static_cast<size_t>(index)];
    const int release_index = voice_drum_[static_cast<size_t>(index)] != 0
        ? 80  // sub_3C52C sets the drum release rate index to 80
        : melodic_release_index(
              static_cast<uint8_t>(base),
              voice_sound106_[static_cast<size_t>(index)],
              release);
    // Driver sub_3571E queues parameter 1280 (release_index | 0x80) then
    // parameter 1281 (0xFF). For release_index >= 0x60, sub_16DE4 routes
    // through sub_16D60/steal_voice into the spare/tail pool; the native
    // engine renders that tail in place, so apply the same field snapshot
    // without dropping the voice. Lower indices use the exact command-12
    // path, including sub_16858's stage-dependent target/rate snapshot.
    if (release_index >= 0x60) {
        const uint32_t current = get_u32(*voice, 64);
        put_u32(*voice, 24, get_u32(*voice, 24) | 0x20u);
        put_u32(*voice, 280, current);
        put_u32(*voice, 276, current);
        put_u32(*voice, 292, 0x07FF0000u);
        put_u32(*voice, 288, 0x07FF0000u);
        refresh_voice_control_state(params_, index);
        // The driver's raw sub_17A14 spare-tail loop invokes the voice
        // callback immediately and does not apply the active voice's
        // 128-frame pending delay.
        params_.pending_frames[static_cast<size_t>(index)] = 0;
    } else {
        const int low = index % 32;
        const int group = index / 32;
        const uint32_t encoded =
            1280u + static_cast<uint32_t>(2 * ((group << 11) + low));
        apply_voice_param(params_, encoded,
                          static_cast<uint32_t>(release_index) | 0x80u);
        apply_voice_param(params_, encoded + 1u, 0xFFu);
    }
    voice_delayed_decay_pending_[static_cast<size_t>(index)] = 0;
    release_eg(index, channel);
    voice_held_[static_cast<size_t>(index)] = 0;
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

int NativeEngine::resolve_part(int midi_channel) const {
    if (midi_channel < 0 || midi_channel >= 16) return midi_channel;
    // XG/GS Multi Part Rx Channel: parts listen on their assigned MIDI
    // channel. Defaults are identity (part i -> channel i).
    for (size_t p = 0; p < parts_.size(); ++p) {
        if (parts_[p].rcv_channel == static_cast<uint8_t>(midi_channel)) {
            return static_cast<int>(p);
        }
    }
    return midi_channel;
}

NativeEngine::PartTargets NativeEngine::resolve_parts(int midi_channel) const {
    PartTargets targets;
    if (midi_channel < 0 || midi_channel >= 16) {
        targets.values[targets.count++] = midi_channel;
        return targets;
    }
    for (size_t p = 0; p < parts_.size(); ++p) {
        if (parts_[p].rcv_channel == static_cast<uint8_t>(midi_channel)) {
            targets.values[targets.count++] = static_cast<int>(p);
        }
    }
    // No part listening on this channel: the original driver drops events.
    return targets;
}

void NativeEngine::all_notes_off(int midi_channel) {
    if (midi_channel < 0 || midi_channel >= 16) return;
    for (int ch : resolve_parts(midi_channel)) all_notes_off_part(ch);
}

void NativeEngine::all_notes_off_part(int channel) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    mono_note_count_[static_cast<size_t>(channel)] = 0;
    part_last_note_[static_cast<size_t>(channel)] = -1;
    part_last_velocity_[static_cast<size_t>(channel)] = 0;
    const PartState& p = parts_[static_cast<size_t>(channel)];
    for (int i = 0; i < 512; ++i) {
        if (voice_channel_[static_cast<size_t>(i)] != channel ||
            voice_note_[static_cast<size_t>(i)] < 0) {
            continue;
        }
        const int note = voice_note_[static_cast<size_t>(i)];
        if (voice_is_drum_[static_cast<size_t>(i)] != 0) {
            // Driver sub_3A883 copies drum descriptor byte 9 into the voice
            // receive-Note-Off flag; sub_3A818/sub_36CE1 honor Note Off only
            // when that flag is nonzero. An explicit drum-setup Rcv Note Off
            // override takes precedence. All Notes Off must not truncate
            // one-shot samples either.
            const uint8_t* desc = voice_drum_desc_[static_cast<size_t>(i)];
            bool receives_note_off = desc != nullptr && desc[9] != 0;
            if (note >= 0 && note < 128) {
                const DrumSetupOverride* d = drum_setup_for(channel, note);
                if (d != nullptr && (d->mask & (1u << 11)) != 0) {
                    receives_note_off = d->rcv_note_off != 0;
                }
            }
            if (!receives_note_off) {
                continue;
            }
        }
        voice_held_[static_cast<size_t>(i)] = 0;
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

void NativeEngine::all_sound_off(int midi_channel) {
    if (midi_channel < 0 || midi_channel >= 16) return;
    for (int ch : resolve_parts(midi_channel)) all_sound_off_part(ch);
}

void NativeEngine::all_sound_off_part(int channel) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    mono_note_count_[static_cast<size_t>(channel)] = 0;
    part_last_note_[static_cast<size_t>(channel)] = -1;
    part_last_velocity_[static_cast<size_t>(channel)] = 0;
    for (int i = 0; i < 512; ++i) {
        if (voice_channel_[static_cast<size_t>(i)] == channel) {
            deactivate_index(i);
        }
    }
}

void NativeEngine::flush_mode_change_notes(int channel) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    // Driver sub_33546 (called from the CC126/CC127 handlers sub_33DF4 and
    // sub_33E0C): hard-stop every active voice on the part through
    // sub_3952A + sub_37BAA, the same immediate path used by CC120 All Sound
    // Off. This is not the CC123 release path: Hold1/Sostenuto cannot defer
    // it and one-shot drums do not survive it. The part mono state is then
    // cleared: held-key count (part+213) = 0, mono flags (part+218) = 0, and
    // the current mono note (part+203) resets to 60. The driver leaves the
    // saved mono voice slots (part+214) and last Note On velocity (part+219)
    // intact.
    for (int i = 0; i < 512; ++i) {
        if (voice_channel_[static_cast<size_t>(i)] == channel) {
            deactivate_index(i);
        }
    }
    mono_note_count_[static_cast<size_t>(channel)] = 0;
    part_last_note_[static_cast<size_t>(channel)] = 60;
    part_last_pressed_note_[static_cast<size_t>(channel)] = 60;
}

void NativeEngine::reset_all_parts() {
    for (size_t ch = 0; ch < parts_.size(); ++ch) {
        PartState& p = parts_[ch];
        // XG Table 3-7 defaults; part 10 (channel 9) is the drum part with
        // element reserve 0 and Bank Select MSB 0x7F.
        p.reset_xg_channel(static_cast<uint8_t>(ch));
        p.allow_extended_pitch_bend = allow_extended_pitch_bend_;
    }
    for (int ch = 0; ch < 16; ++ch) {
        resolve_active_patch(ch);
    }
    drum_setup_.fill(DrumSetupOverride{});
    drum_setup_shared_.fill(DrumSetupOverride{});
    for (auto& table : drum_setup_extra_) {
        table.fill(DrumSetupOverride{});
    }
    part_last_note_.fill(-1);
    part_last_pressed_note_.fill(60);
}

void NativeEngine::reset_controllers() {
    for (int ch = 0; ch < 16; ++ch) {
        reset_controllers_part(ch);
    }
}

void NativeEngine::reset_controllers(int midi_channel) {
    if (midi_channel < 0 || midi_channel >= 16) return;
    for (int ch : resolve_parts(midi_channel)) reset_controllers_part(ch);
}

void NativeEngine::reset_controllers_part(int channel) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    parts_[static_cast<size_t>(channel)].apply_cc(121, 0);
    refresh_insertion_routing_for_part(channel);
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

void NativeEngine::init_filter_eg(int index, int channel, int note, int velocity) {
    if (index < 0 || index >= 512 || channel < 0 || channel >= 16) return;
    const uint8_t* elem = voice_element_[static_cast<size_t>(index)];
    if (elem == nullptr || voice_is_drum_[static_cast<size_t>(index)] != 0) {
        filter_eg_[static_cast<size_t>(index)] = FilterEgState{};
        return;
    }
    filter_eg_[static_cast<size_t>(index)] =
        make_filter_eg(elem, parts_[static_cast<size_t>(channel)], note, velocity);
}

void NativeEngine::init_pitch_eg(int index, int channel, int note, int velocity) {
    if (index < 0 || index >= 512 || channel < 0 || channel >= 16) return;
    const uint8_t* elem = voice_element_[static_cast<size_t>(index)];
    if (elem == nullptr || voice_is_drum_[static_cast<size_t>(index)] != 0) {
        pitch_eg_[static_cast<size_t>(index)] = PitchEgState{};
        return;
    }
    pitch_eg_[static_cast<size_t>(index)] =
        make_pitch_eg(elem, parts_[static_cast<size_t>(channel)], note, velocity);
}

void NativeEngine::update_voice_filter_smoothing(int index, int channel,
                                                 int part_offset,
                                                 int cutoff_code, bool drum) {
    if (index < 0 || index >= 512 || channel < 0 || channel >= 16) return;
    VoiceParamState* voice = params_.voices[static_cast<size_t>(index)];
    if (voice == nullptr) return;
    const uint32_t scale = envelope_rate_scale(params_.rate_hz);
    if (drum) {
        // sub_328A7 drum path: sub_35B55 fixes the smoothing index at 65.
        filter_smooth_part_cutoff_[static_cast<size_t>(index)] =
            static_cast<int16_t>(part_offset);
        filter_smooth_total_cutoff_[static_cast<size_t>(index)] =
            static_cast<int16_t>(cutoff_code);
        filter_smooth_rate_[static_cast<size_t>(index)] = 65;
        put_u32(*voice, 260, scale * kEnvRateTable[65]);
        return;
    }
    const uint8_t v4 = static_cast<uint8_t>(
        filter_smooth_counter_[static_cast<size_t>(index)]);
    uint8_t v5 = v4;
    uint8_t rate = 0;
    if (v4 == static_cast<uint8_t>(-16)) {
        // sub_35AB7 initial branch (sub_35474 spawn setup).
        rate = 127;
        filter_smooth_part_cutoff_[static_cast<size_t>(index)] =
            static_cast<int16_t>(part_offset);
        filter_smooth_rate_[static_cast<size_t>(index)] = 127;
        filter_smooth_total_cutoff_[static_cast<size_t>(index)] =
            static_cast<int16_t>(cutoff_code);
    } else {
        if (part_offset !=
            static_cast<int>(
                filter_smooth_part_cutoff_[static_cast<size_t>(index)])) {
            filter_smooth_part_cutoff_[static_cast<size_t>(index)] =
                static_cast<int16_t>(part_offset);
            v5 = 0x80;
        }
        if (v5 >= 0xC0) {
            const int delta = std::abs(
                cutoff_code -
                static_cast<int>(
                    filter_smooth_total_cutoff_[static_cast<size_t>(index)]));
            const int half = delta >> 1;
            uint8_t v6 = half >= 128 ? 96 : kFilterSmoothDelta[half];
            if (v5 >= 0xC1) {
                if (v6 < filter_smooth_rate_[static_cast<size_t>(index)]) {
                    v6 = filter_smooth_rate_[static_cast<size_t>(index)];
                }
                filter_smooth_counter_[static_cast<size_t>(index)] =
                    static_cast<int8_t>(v4 - 1);
            }
            rate = v6;
        } else {
            filter_smooth_counter_[static_cast<size_t>(index)] =
                static_cast<int8_t>(v5 + 1);
            rate = 65;
        }
        filter_smooth_rate_[static_cast<size_t>(index)] = rate;
        filter_smooth_total_cutoff_[static_cast<size_t>(index)] =
            static_cast<int16_t>(cutoff_code);
    }
    put_u32(*voice, 260, scale * kEnvRateTable[rate & 127]);
}

void NativeEngine::apply_voice_eg(int index, int channel,
                                  bool update_smoothing) {
    if (index < 0 || index >= 512 || channel < 0 || channel >= 16) return;
    if ((params_.active_mask[static_cast<size_t>(index >> 5)] &
         (1u << (index & 31))) == 0) return;
    if (voice_is_drum_[static_cast<size_t>(index)] != 0) return;
    VoiceParamState* voice = params_.voices[static_cast<size_t>(index)];
    const uint8_t* elem = voice_element_[static_cast<size_t>(index)];
    if (voice == nullptr || elem == nullptr || params_.tables == nullptr) return;
    const PartState& part = parts_[static_cast<size_t>(channel)];
    const int note = filter_eg_[static_cast<size_t>(index)].initialized
        ? static_cast<int>(filter_eg_[static_cast<size_t>(index)].note)
        : voice_note_[static_cast<size_t>(index)];
    const int velocity = static_cast<int>(voice_velocity_[static_cast<size_t>(index)]);
    const FilterEgState& fe = filter_eg_[static_cast<size_t>(index)];
    if (note >= 0) {
        const MelodicFilter filter = compute_melodic_filter(
            elem, part, note, velocity, *params_.tables,
            static_cast<int>(fe.level) >> 2, fe.initialized);
        put_u32(*voice, 72, filter.cutoff_field);
        put_u32(*voice, 124, filter.coefficient_bits);
        uint32_t vf = get_u32(*voice, 24);
        if (filter.filter_type == 4) vf |= 0x4000u;
        else vf &= ~0x4000u;
        put_u32(*voice, 24, vf);
        if (update_smoothing) {
            update_voice_filter_smoothing(index, channel, filter.part_offset,
                                          filter.cutoff_code, false);
        }
    }
    const int base = static_cast<int>(voice_base_pitch_cents_[static_cast<size_t>(index)]) +
                     (static_cast<int>(pitch_eg_[static_cast<size_t>(index)].level) >> 2) +
                     part_pitch_offset_cents(part) +
                     static_cast<int>(part.note_shift) * 100 +
                     master_pitch_offset_cents() +
                     ((note >= 0 && note < 128)
                          ? static_cast<int>(part.scale_tuning[
                                static_cast<size_t>(note % 12)])
                          : 0) +
                     part_aftertouch_pitch_cents(part, note) +
                     static_cast<int>(
                         voice_porta_offset_cents_[static_cast<size_t>(index)]);
    const uint16_t word = pitch_word_from_cents(base);
    put_u32(*voice, 340, word);
    put_u32(*voice, 60, pitch_rate_from_word(word, params_.rate_hz));
}

void NativeEngine::release_eg(int index, int channel) {
    if (index < 0 || index >= 512 || channel < 0 || channel >= 16) return;
    if (voice_is_drum_[static_cast<size_t>(index)] != 0) return;
    const PartState& part = parts_[static_cast<size_t>(channel)];
    filter_eg_release(filter_eg_[static_cast<size_t>(index)], part);
    pitch_eg_release(pitch_eg_[static_cast<size_t>(index)], part);
    apply_voice_eg(index, channel, false);
}

int NativeEngine::variation_control_param_index() const {
    const XgEffectState& var = xg_effects_[2];
    if (var.connection != 0 || var.part == 127 || var.part >= 16) return -1;
    const int msb = var.type_msb & 0x7F;
    if (msb == 0) return -1;
    // sub_38FA0 checks MSB > 0x44 before selecting param 1:
    // 0x45..0x47 and 0x49..0x4B target param 1; 0x4E targets param 3;
    // 0x41..0x44, 0x48 and other types target param 10 (dry/wet).
    if (msb > 0x44) {
        if (msb <= 0x47) return 0;
        if (msb <= 0x48) return 9;
        if (msb <= 0x4B) return 0;
        if (msb == 0x4E) return 2;
    }
    return 9;
}

uint8_t NativeEngine::variation_f4542() const {
    // Driver sub_33224: byte_50208[variation type MSB] selects whether a
    // system variation send adds the element pan compensation byte.
    const XgEffectState& var = xg_effects_[2];
    const int msb = var.type_msb & 0x7F;
    switch (msb) {
        case 0x07:
        case 0x40:
        case 0x43:
        case 0x4D:
        case 0x4E:
            return 1;
        case 0x41:
        case 0x42:
        case 0x46:
            // byte_CF1CE: low byte of variation parameter 15.
            return static_cast<uint8_t>(var.params[14] & 0x7Fu);
        case 0x48:
            return var.type_lsb == 8 ? 1 : 0;
        case 0x08:
            // byte_CF1B2: low byte of variation parameter 4 (cross delay
            // input select == L&R).
            return (var.params[3] & 0x7Fu) == 2 ? 1 : 0;
        default:
            return 0;
    }
}

int NativeEngine::compute_variation_control_target() const {
    const XgEffectState& var = xg_effects_[2];
    if (var.connection != 0 || var.part >= 16) return 0;
    const PartState& part = parts_[var.part];
    const auto depth = [&](int i) {
        return static_cast<int>(static_cast<int8_t>(var.control_depth[static_cast<size_t>(i)]));
    };
    int value = 0;
    if (depth(1) != 0) {
        value = depth(1) *
                (static_cast<int>(static_cast<int16_t>(part.pitch_bend)) - 32) / 32;
    }
    if (depth(0) != 0) value += depth(0) * part.modulation / 64;
    if (depth(2) != 0) value += depth(2) * part.channel_pressure / 64;
    if (depth(3) != 0) value += depth(3) * part.ac_value[0] / 64;
    if (depth(4) != 0) value += depth(4) * part.ac_value[1] / 64;
    if (value > 127) value = 127;
    if (value < -127) value = -127;
    return value;
}

void NativeEngine::advance_variation_control() {
    const XgEffectState& var = xg_effects_[2];
    if (var.connection != 0 || var.part == 127 || var.part >= 16) return;
    const int target = compute_variation_control_target();
    if (target == static_cast<int>(var_control_smoothed_)) return;
    var_control_target_ = static_cast<int8_t>(target);
    if (target < static_cast<int>(var_control_smoothed_)) {
        var_control_smoothed_ = static_cast<int8_t>(var_control_smoothed_ - 4);
    } else {
        var_control_smoothed_ = static_cast<int8_t>(var_control_smoothed_ + 4);
    }
    if (variation_control_param_index() >= 0) update_effect_config();
}

void NativeEngine::advance_eg_tick() {
    for (int i = 0; i < 512; ++i) {
        if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
             (1u << (i & 31))) == 0) continue;
        const int ch = voice_channel_[static_cast<size_t>(i)];
        if (ch < 0 || ch >= 16) continue;
        if (voice_is_drum_[static_cast<size_t>(i)] != 0) continue;
        const PartState& part = parts_[static_cast<size_t>(ch)];
        const bool filter_active =
            filter_eg_[static_cast<size_t>(i)].stage != 3 &&
            filter_eg_[static_cast<size_t>(i)].stage != 5;
        filter_eg_advance(filter_eg_[static_cast<size_t>(i)], part);
        pitch_eg_advance(pitch_eg_[static_cast<size_t>(i)], part);
        apply_voice_eg(i, ch, filter_active);
    }
    advance_portamento_tick();
    advance_variation_control();
    if (effect_driver_.step_insertion_routing()) {
        update_effect_config();
    }
    eg_frames_until_tick_ += static_cast<int32_t>(
        eg_tick_schedule_[(++eg_tick_index_) & 15u]);
}

void NativeEngine::refresh_voice_eg_rates(int channel) {
    if (channel < 0 || channel >= 16) return;
    if (!lag_free_controllers_) {
        controller_eg_rates_dirty_ |= static_cast<uint16_t>(1u << channel);
        return;
    }
    apply_voice_eg_rates_refresh(channel);
}

void NativeEngine::apply_voice_eg_rates_refresh(int channel) {
    if (channel < 0 || channel >= 16) return;
    const PartState& part = parts_[static_cast<size_t>(channel)];
    for (int i = 0; i < 512; ++i) {
        if (voice_channel_[static_cast<size_t>(i)] != channel) continue;
        if (voice_is_drum_[static_cast<size_t>(i)] != 0) continue;
        FilterEgState& fe = filter_eg_[static_cast<size_t>(i)];
        PitchEgState& pe = pitch_eg_[static_cast<size_t>(i)];
        if (fe.initialized && fe.elem != nullptr && fe.stage != 3 && fe.stage != 5) {
            int attack = static_cast<int>(part.attack_time);
            if (attack < 64 && fe.elem[51] < fe.elem[50]) attack = 64;
            if (fe.stage == 4) {
                fe.rate = filter_eg_rate(fe.elem, fe, fe.elem[49], part.release_time);
            } else if (fe.stage == 0) {
                fe.rate = filter_eg_rate(fe.elem, fe, fe.elem[46], attack);
            } else if (fe.stage == 1) {
                fe.rate = filter_eg_rate(fe.elem, fe, fe.elem[47], 64);
            } else if (fe.stage == 2) {
                fe.rate = filter_eg_rate(fe.elem, fe, fe.elem[48], part.decay_time);
            }
            if (fe.level > fe.target && fe.rate != static_cast<int16_t>(0x8000)) {
                fe.rate = static_cast<int16_t>(-fe.rate);
            }
        }
        if (pe.initialized && pe.elem != nullptr && pe.stage != 3 && pe.stage != 5) {
            if (pe.stage == 4) {
                pe.rate = pitch_eg_rate(pe.elem, pe, pe.elem[25], part.release_time);
            } else if (pe.stage == 0) {
                int attack = pe.elem[22];
                const int delta = static_cast<int>(part.xg_raw[0x6A]) - 64;
                if (delta > 0) {
                    const int lim = kAttackCurve[delta < 64 ? delta : 63];
                    if (lim < attack) attack = lim;
                } else {
                    attack -= delta >> 1;
                    if (attack > 63) attack = 63;
                }
                pe.rate = pitch_eg_rate(pe.elem, pe, attack, part.attack_time);
            } else if (pe.stage == 1) {
                pe.rate = pitch_eg_rate(pe.elem, pe, pe.elem[23], 64);
            } else if (pe.stage == 2) {
                pe.rate = pitch_eg_rate(pe.elem, pe, pe.elem[24], part.decay_time);
            }
            if (pe.level > pe.target && pe.rate != static_cast<int16_t>(0x8000)) {
                pe.rate = static_cast<int16_t>(-pe.rate);
            }
        }
        apply_voice_eg(i, channel, false);
    }
}

void NativeEngine::apply_voice_lfo_update(int index, int channel,
                                          float elapsed) {
    if (index < 0 || index >= 512 || channel < 0 || channel >= 16) return;
    VoiceParamState* voice = params_.voices[static_cast<size_t>(index)];
    if (voice == nullptr) return;
    const PartState& rp = parts_[static_cast<size_t>(channel)];
    const int note_i = voice_note_[static_cast<size_t>(index)];
    const uint8_t* elem = voice_element_[static_cast<size_t>(index)];
    const bool legacy_drum =
        voice_is_drum_[static_cast<size_t>(index)] != 0 &&
        voice_ext_drum_[static_cast<size_t>(index)] == 0;
    if (elem == nullptr || legacy_drum) return;
    put_u32(*voice, 348,
            static_cast<uint32_t>(32 * lfo_amp_depth_index(rp, elem, note_i)));
    put_u32(*voice, 352,
            static_cast<uint32_t>(4 * lfo_filter_depth_index(rp, elem, note_i)));
    const LfoBaseSetup lfo_base{
        voice_lfo_base_delay_[static_cast<size_t>(index)],
        voice_lfo_base_target_[static_cast<size_t>(index)],
        voice_lfo_base_step_[static_cast<size_t>(index)],
        voice_lfo_base_immediate_[static_cast<size_t>(index)] != 0};
    put_u32(*voice, 344,
            static_cast<uint32_t>(lfo_pitch_depth_index(
                rp, note_i, voice_mode_ != 0, legacy_drum,
                lfo_base_depth_at(lfo_base, elapsed))));
    if (params_.tables != nullptr) {
        put_u32(*voice, 300,
                envelope_rate_scale(params_.rate_hz) *
                    params_.tables->table47d40[
                        static_cast<size_t>(lfo_speed_index(rp, elem)) & 0x3Fu]);
    }
}

void NativeEngine::refresh_voice_pitch(int channel) {
    if (channel < 0 || channel >= 16) return;
    if (!lag_free_controllers_) {
        controller_pitch_dirty_ |= static_cast<uint16_t>(1u << channel);
        return;
    }
    apply_voice_pitch_refresh(channel);
}

void NativeEngine::run_controller_dirty_tick() {
    if (lag_free_controllers_) return;
    const uint16_t pitch = controller_pitch_dirty_;
    const uint16_t filter = controller_filter_dirty_;
    const uint16_t envelope = controller_envelope_dirty_;
    const uint16_t eg_rates = controller_eg_rates_dirty_;
    controller_pitch_dirty_ = 0;
    controller_filter_dirty_ = 0;
    controller_envelope_dirty_ = 0;
    controller_eg_rates_dirty_ = 0;
    for (int ch = 0; ch < 16; ++ch) {
        const uint16_t bit = static_cast<uint16_t>(1u << ch);
        if ((pitch & bit) != 0) apply_voice_pitch_refresh(ch);
        if ((filter & bit) != 0) apply_voice_filter_refresh(ch);
        if ((envelope & bit) != 0) apply_voice_envelope_refresh(ch);
        if ((eg_rates & bit) != 0) apply_voice_eg_rates_refresh(ch);
    }
}

void NativeEngine::apply_voice_pitch_refresh(int channel) {
    if (channel < 0 || channel >= 16) return;
    const PartState& rp = parts_[static_cast<size_t>(channel)];
    const int offset = part_pitch_offset_cents(rp) +
                       static_cast<int>(rp.note_shift) * 100 +
                       master_pitch_offset_cents();
    for (int i = 0; i < 512; ++i) {
        if (voice_channel_[static_cast<size_t>(i)] != channel) {
            continue;
        }
        VoiceParamState* voice = params_.voices[static_cast<size_t>(i)];
        if (voice == nullptr) {
            continue;
        }
        const int note_i = voice_note_[static_cast<size_t>(i)];
        const int at_cents = part_aftertouch_pitch_cents(rp, note_i);
        const int peg_cents =
            static_cast<int>(pitch_eg_[static_cast<size_t>(i)].level) >> 2;
        const int scale_cents =
            (note_i >= 0 && note_i < 128)
                ? static_cast<int>(rp.scale_tuning[static_cast<size_t>(note_i % 12)])
                : 0;
        const uint16_t word = pitch_word_from_cents(
            static_cast<int>(voice_base_pitch_cents_[static_cast<size_t>(i)]) +
            offset + at_cents + peg_cents + scale_cents +
            static_cast<int>(voice_porta_offset_cents_[static_cast<size_t>(i)]));
        const int32_t new_rate = pitch_rate_from_word(word, params_.rate_hz);
        put_u32(*voice, 340, word);
        put_u32(*voice, 60, static_cast<uint32_t>(new_rate));
        if (lag_free_controllers_) {
            apply_voice_lfo_update(i, channel, voice_lfo_phase_[static_cast<size_t>(i)]);
        }
        refresh_pitch_lfo(*voice, params_.rate_hz);
        sync_lfo_gate(*voice);
        // Fast MIDI can apply controls between 128-frame voice control
        // segments. Recompute the live per-sample increment from the
        // current LFO phase/output at the new base pitch instead of carrying
        // the old rate-space delta: field100 (pitch_lfo_scaled) depends on
        // the new pitch word (field340), so a stale delta would change the
        // vibrato depth during pitch bends. Sgp2Engine likewise includes its
        // current LFO pitch output in every post-bend pitch update.
        put_u32(*voice, 56,
                static_cast<uint32_t>(static_cast<int32_t>(new_rate) +
                                      current_pitch_lfo_delta(*voice)));
    }
}


void NativeEngine::run_controller_rotation_tick() {
    if (lag_free_controllers_) return;
    // Driver sub_32BF5(4): word_F4528 advances four residues per command-17
    // drain; each residue processes 16 work items (indices residue + 32*k),
    // so every work item is refreshed once every eight driver ticks.
    for (int step = 0; step < 4; ++step) {
        ++work_refresh_word_;
        if (work_refresh_word_ >= 32) work_refresh_word_ = 0;
        for (int i = 0; i < 512; ++i) {
            if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
                 (1u << (i & 31))) == 0) continue;
            if ((i & 31) != static_cast<int>(work_refresh_word_)) {
                continue;
            }
            const int channel = voice_channel_[static_cast<size_t>(i)];
            if (channel < 0 || channel >= 16) continue;
            apply_voice_gain_update(i, channel);
            apply_voice_pan_update(i, channel);
            apply_voice_sends_update(i, channel);
            apply_voice_lfo_update(i, channel,
                                   voice_lfo_phase_[static_cast<size_t>(i)]);
        }
    }
}

void NativeEngine::apply_voice_gain_update(int index, int channel) {
    if (index < 0 || index >= 512 || channel < 0 || channel >= 16) return;
    VoiceParamState* voice = params_.voices[static_cast<size_t>(index)];
    if (voice == nullptr) return;
    const PartState& part = parts_[static_cast<size_t>(channel)];
    PartState level_part = part;
    const int note = voice_note_[static_cast<size_t>(index)];
    if (voice_is_drum_[static_cast<size_t>(index)] != 0 && note >= 0) {
        const DrumSetupOverride& d = drum_setup_[static_cast<size_t>(note)];
        if ((d.mask & (1u << 6)) != 0) {
            level_part.volume = d.level;
            level_part.expression = 127;
            level_part.soft_pedal = 0;
        }
    }
    const bool variation_inserted =
        xg_effects_[2].connection == 0 &&
        xg_effects_[2].part != 127 &&
        xg_effects_[2].part < 16 &&
        static_cast<int>(xg_effects_[2].part) == channel;
    int master_for_gain = static_cast<int>(master_volume_);
    if (variation_inserted) {
        level_part.volume = 127;
        level_part.expression = 127;
        level_part.soft_pedal = 0;
        master_for_gain = 127;
    }
    const uint32_t gain = part_gain_index(
        level_part, voice_sound117_[static_cast<size_t>(index)],
        voice_sound118_[static_cast<size_t>(index)],
        part_aftertouch_amp_atten(part, note), master_for_gain);
    put_u32(*voice, 76, gain);
    put_u32(*voice, 244, gain);
}

void NativeEngine::refresh_voice_gain(int channel) {
    if (channel < 0 || channel >= 16) return;
    if (!lag_free_controllers_) return;
    for (int i = 0; i < 512; ++i) {
        if (voice_channel_[static_cast<size_t>(i)] != channel) continue;
        apply_voice_gain_update(i, channel);
    }
}

void NativeEngine::refresh_voice_filter(int channel) {
    if (channel < 0 || channel >= 16) return;
    if (!lag_free_controllers_) {
        controller_filter_dirty_ |= static_cast<uint16_t>(1u << channel);
        return;
    }
    apply_voice_filter_refresh(channel);
}

void NativeEngine::apply_voice_filter_refresh(int channel) {
    if (channel < 0 || channel >= 16) return;
    const PartState& part = parts_[static_cast<size_t>(channel)];
    for (int i = 0; i < 512; ++i) {
        if (voice_channel_[static_cast<size_t>(i)] != channel) continue;
        VoiceParamState* voice = params_.voices[static_cast<size_t>(i)];
        if (voice == nullptr) continue;
        if (voice_is_drum_[static_cast<size_t>(i)] != 0 &&
            voice_ext_drum_[static_cast<size_t>(i)] == 0) {
            const uint8_t* desc = voice_drum_desc_[static_cast<size_t>(i)];
            const int note = voice_note_[static_cast<size_t>(i)];
            if (desc == nullptr || params_.tables == nullptr || note < 0) continue;
            const MelodicFilter filter = compute_drum_filter(
                part, note, desc, *params_.tables,
                drum_setup_for(channel, note), voice_mode_ != 0);
            put_u32(*voice, 72, filter.cutoff_field);
            put_u32(*voice, 124, filter.coefficient_bits);
            uint32_t vf = get_u32(*voice, 24);
            if (filter.filter_type == 4) vf |= 0x4000u;
            else vf &= ~0x4000u;
            put_u32(*voice, 24, vf);
            update_voice_filter_smoothing(i, channel, filter.part_offset,
                                          filter.cutoff_code, true);
            continue;
        }
        const uint8_t* elem = voice_element_[static_cast<size_t>(i)];
        if (elem == nullptr || params_.tables == nullptr) continue;
        const int note = voice_note_[static_cast<size_t>(i)];
        if (note < 0) continue;
        const FilterEgState& fe = filter_eg_[static_cast<size_t>(i)];
        const MelodicFilter filter = compute_melodic_filter(
            elem, part, note, voice_velocity_[static_cast<size_t>(i)],
            *params_.tables,
            static_cast<int>(fe.level) >> 2, fe.initialized);
        put_u32(*voice, 72, filter.cutoff_field);
        put_u32(*voice, 124, filter.coefficient_bits);
        uint32_t vf = get_u32(*voice, 24);
        if (filter.filter_type == 4) vf |= 0x4000u;
        else vf &= ~0x4000u;
        put_u32(*voice, 24, vf);
        update_voice_filter_smoothing(i, channel, filter.part_offset,
                                      filter.cutoff_code, false);
    }
}

void NativeEngine::refresh_voice_envelope(int channel) {
    if (channel < 0 || channel >= 16) return;
    if (!lag_free_controllers_) {
        controller_envelope_dirty_ |= static_cast<uint16_t>(1u << channel);
        return;
    }
    apply_voice_envelope_refresh(channel);
}

void NativeEngine::apply_voice_envelope_refresh(int channel) {
    if (channel < 0 || channel >= 16) return;
    const PartState& part = parts_[static_cast<size_t>(channel)];
    for (int i = 0; i < 512; ++i) {
        if (voice_channel_[static_cast<size_t>(i)] != channel) continue;
        if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
             (1u << (i & 31))) == 0) continue;
        VoiceParamState* voice = params_.voices[static_cast<size_t>(i)];
        if (voice == nullptr) continue;
        const int old_a = voice_attack_time_[static_cast<size_t>(i)];
        const int new_a = part.attack_time;
        if (old_a != new_a) {
            const float ratio = std::pow(2.0f, -static_cast<float>(new_a - old_a) / 64.0f);
            put_u32(*voice, 268, static_cast<uint32_t>(get_u32(*voice, 268) * ratio));
            put_u32(*voice, 288, static_cast<uint32_t>(get_u32(*voice, 288) * ratio));
            voice_attack_time_[static_cast<size_t>(i)] = static_cast<uint8_t>(new_a);
        }
        const int old_d = voice_decay_time_[static_cast<size_t>(i)];
        const int new_d = part.decay_time;
        if (old_d != new_d) {
            const float ratio = std::pow(2.0f, -static_cast<float>(new_d - old_d) / 64.0f);
            put_u32(*voice, 288, static_cast<uint32_t>(get_u32(*voice, 288) * ratio));
            voice_decay_time_[static_cast<size_t>(i)] = static_cast<uint8_t>(new_d);
            if (voice_is_drum_[static_cast<size_t>(i)] != 0 &&
                voice_ext_drum_[static_cast<size_t>(i)] == 0) {
                const uint8_t* desc = voice_drum_desc_[static_cast<size_t>(i)];
                int level = drum_delayed_decay_level(desc);
                const int cc75_delta = new_d - 64;
                const int adjust = cc75_delta > 0
                    ? (112 * cc75_delta) >> 8 : cc75_delta >> 2;
                level -= adjust;
                if (level < 0) level = 0;
                if (level > 63) level = 63;
                voice_delayed_decay_rate_[static_cast<size_t>(i)] =
                    static_cast<uint8_t>(2 * level);
            }
        }
    }
}

void NativeEngine::apply_voice_pan_update(int index, int channel) {
    if (index < 0 || index >= 512 || channel < 0 || channel >= 16) return;
    VoiceParamState* voice = params_.voices[static_cast<size_t>(index)];
    if (voice == nullptr) return;
    const PartState& part = parts_[static_cast<size_t>(channel)];
    uint32_t left = 64, right = 64;
    int pan = part.pan;
    const int note = voice_note_[static_cast<size_t>(index)];
    const uint8_t* elem = voice_element_[static_cast<size_t>(index)];
    const uint8_t* desc = voice_drum_desc_[static_cast<size_t>(index)];
    const DrumSetupOverride* d =
        (voice_is_drum_[static_cast<size_t>(index)] != 0 && note >= 0)
            ? drum_setup_for(channel, note) : nullptr;
    if (d != nullptr && (d->mask & (1u << 7)) != 0) {
        pan = d->pan;
    }
    part_pan_levels(pan, elem, left, right);
    const bool variation_inserted =
        xg_effects_[2].connection == 0 &&
        xg_effects_[2].part != 127 &&
        xg_effects_[2].part < 16 &&
        static_cast<int>(xg_effects_[2].part) == channel;
    if (variation_inserted) {
        part_pan_levels(64, elem, left, right);
        left = left > 64 ? left - 64 : 0;
        right = right > 64 ? right - 64 : 0;
    }
    if (voice_is_drum_[static_cast<size_t>(index)] != 0 &&
        voice_ext_drum_[static_cast<size_t>(index)] == 0 &&
        desc != nullptr &&
        (d == nullptr || (d->mask & (1u << 7)) == 0)) {
        const int dp = desc[4];
        if (dp != 0) {
            int l = kDrumPanOffset[dp & 0x7F] + kPanNibble[pan];
            int r = kDrumPanOffset[127 - (dp & 0x7F)] + kPanNibble[127 - pan];
            if (l > 15) l = 15;
            if (r > 15) r = 15;
            left = 32u * static_cast<uint32_t>(l);
            right = 32u * static_cast<uint32_t>(r);
        }
    }
    put_u32(*voice, 80, left);
    put_u32(*voice, 84, right);
    put_u32(*voice, 248, left);
    put_u32(*voice, 252, right);
}

void NativeEngine::refresh_voice_pan(int channel) {
    if (channel < 0 || channel >= 16) return;
    if (!lag_free_controllers_) return;
    for (int i = 0; i < 512; ++i) {
        if (voice_channel_[static_cast<size_t>(i)] != channel) continue;
        apply_voice_pan_update(i, channel);
    }
}

void NativeEngine::apply_voice_sends_update(int index, int channel) {
    if (index < 0 || index >= 512 || channel < 0 || channel >= 16) return;
    VoiceParamState* voice = params_.voices[static_cast<size_t>(index)];
    if (voice == nullptr) return;
    const PartState& part = parts_[static_cast<size_t>(channel)];
    uint8_t rev = part.reverb_send;
    uint8_t cho = part.chorus_send;
    uint8_t var = part.variation_send;
    const int note = voice_note_[static_cast<size_t>(index)];
    const DrumSetupOverride* d =
        (voice_is_drum_[static_cast<size_t>(index)] != 0 && note >= 0)
            ? drum_setup_for(channel, note) : nullptr;
    const uint8_t* desc = voice_drum_desc_[static_cast<size_t>(index)];
    if (voice_is_drum_[static_cast<size_t>(index)] != 0 &&
        voice_ext_drum_[static_cast<size_t>(index)] == 0 &&
        (desc != nullptr || d != nullptr)) {
        // Drum setup send bytes are per-note scaling factors applied to
        // the part send, matching sub_36F41 (default: descriptor bytes).
        int rev_scale = desc != nullptr ? desc[5] : 127;
        int cho_scale = desc != nullptr ? desc[6] : 127;
        int var_scale = desc != nullptr ? desc[7] : 127;
        if (d != nullptr && d->mask != 0) {
            if ((d->mask & (1u << 8)) != 0) rev_scale = d->reverb_send;
            if ((d->mask & (1u << 9)) != 0) cho_scale = d->chorus_send;
            if ((d->mask & (1u << 10)) != 0) var_scale = d->variation_send;
        }
        rev = static_cast<uint8_t>((static_cast<int>(part.reverb_send) * rev_scale) >> 7);
        cho = static_cast<uint8_t>((static_cast<int>(part.chorus_send) * cho_scale) >> 7);
        var = static_cast<uint8_t>((static_cast<int>(part.variation_send) * var_scale) >> 7);
    }
    const bool variation_inserted =
        xg_effects_[2].connection == 0 &&
        xg_effects_[2].part != 127 &&
        static_cast<int>(xg_effects_[2].part) == channel;
    if (xg_effects_[2].connection == 0) {
        // Driver sub_36F41: the inserted part is routed exclusively
        // through the variation slot. Its direct dry path and its
        // reverb/chorus sends are zeroed; non-selected parts keep dry and
        // reverb/chorus sends but have zero variation send.
        if (variation_inserted) {
            rev = 0;
            cho = 0;
            var = 127;
        } else {
            var = 0;
        }
    }
    // Insertion wiring (Variation Connection 0, selected Variation Part)
    // replaces the part's direct dry path with the variation slot; the
    // variation kernel owns the dry/wet balance. Original/VST probe:
    // variation type 0 on an inserted part is silent instead of dry.
    put_u32(*voice, 108,
            static_cast<uint32_t>(variation_inserted ? 2040u : 0u));
    put_u32(*voice, 104, static_cast<uint32_t>(kSendLevel[rev & 0x7F]) * 8u);
    const uint32_t cho_index = voice_is_drum_[static_cast<size_t>(index)] != 0
        ? static_cast<uint32_t>(cho & 0x7F)
        : static_cast<uint32_t>((cho >> 1) & 0x7F);
    int element_pan = 64;
    const uint8_t* elem = voice_element_[static_cast<size_t>(index)];
    if (elem != nullptr) {
        const int code = elem[65] & 0x7F;
        if (code < 15) element_pan = kElementPanOffset[code];
    }
    const int send_pan_off = kSendPanOffset[element_pan & 0x7F];
    const bool routing43 = (xg_effects_[1].type_msb & 0x7Fu) == 0x43u;
    auto send_byte = [&](uint32_t value, bool add_pan) -> uint32_t {
        int v = static_cast<int>(kSendLevel[value & 0x7Fu]) +
                (add_pan ? send_pan_off : 0);
        if (v > 255) v = 255;
        return static_cast<uint32_t>(v);
    };
    const bool var_add_pan =
        xg_effects_[2].connection == 1 && variation_f4542() == 0;
    put_u32(*voice, 112,
            send_byte(cho_index, !routing43) * 8u);
    put_u32(*voice, 116,
            send_byte(var & 0x7Fu, var_add_pan) * 8u);
}

void NativeEngine::refresh_voice_sends(int channel) {
    if (channel < 0 || channel >= 16) return;
    if (!lag_free_controllers_) return;
    for (int i = 0; i < 512; ++i) {
        if (voice_channel_[static_cast<size_t>(i)] != channel) continue;
        apply_voice_sends_update(i, channel);
    }
}

NativeEngine::DrumSetupOverride* NativeEngine::drum_setup_table_mut(
    int table, int note) {
    if (note < 0 || note >= 128) return nullptr;
    if (table <= 0) return &drum_setup_[static_cast<size_t>(note)];
    if (table >= 8) return nullptr;
    return &drum_setup_extra_[static_cast<size_t>(table - 1)]
                            [static_cast<size_t>(note)];
}

const NativeEngine::DrumSetupOverride* NativeEngine::drum_setup_for(int channel, int note) const {
    if (note < 0 || note >= 128 || channel < 0 || channel >= 16) return nullptr;
    const PartState& p = parts_[static_cast<size_t>(channel)];
    const uint8_t mode = p.part_mode;
    if (voice_mode_ == 0) {
        // GS internal part modes 2/3 select drum tables 0/1 via
        // sub_39639(part_mode - 2); mode 1 is retained as a legacy table 0
        // alias for callers that still use the public 1/2 numbering.
        if (mode == 0) return nullptr;
        if (mode == 1) return &drum_setup_table(0, note);
        return &drum_setup_table(std::min<int>(mode - 2, 7), note);
    }
    if (mode >= 2) {
        return &drum_setup_table(std::min<int>(mode - 2, 7), note);
    }
    if (channel != 9) {
        return &drum_setup_shared_[static_cast<size_t>(note)];
    }
    return &drum_setup_[static_cast<size_t>(note)];
}

void NativeEngine::apply_rpn_nrpn(int channel) {
    // Part-level RPN/NRPN values are applied by PartState. Drum Setup NRPNs
    // use MSB 0x14..0x1F with LSB = drum note number.
    PartState& p = parts_[static_cast<size_t>(channel)];
    if (p.nrpn_msb >= 0x14 && p.nrpn_msb <= 0x1F && p.nrpn_lsb >= 0) {
        const int note = p.nrpn_lsb & 0x7F;
        const uint8_t value =
            static_cast<uint8_t>((p.data_entry >> 7) & 0x7Fu);
        DrumSetupOverride& d =
            (channel == 9 ? drum_setup_ : drum_setup_shared_)
                [static_cast<size_t>(note)];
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
    } else if (p.nrpn_msb == 0x24 || p.nrpn_msb == 0x25 ||
               (p.nrpn_msb >= 0x30 && p.nrpn_msb <= 0x3F) ||
               p.nrpn_msb == 0x40 || p.nrpn_msb == 0x41) {
        // Optional XG drum NRPN effect blocks: 0x24/0x25 HPF cutoff and
        // reserved HPF resonance, 0x30..0x3F EQ gain/frequency/reserved
        // parameters, 0x40 velocity pitch sensitivity, and 0x41 velocity
        // LPF cutoff sensitivity. NativeEngine has no drum HPF/EQ or
        // velocity-sensitivity override DSP; recognize the handlers as
        // explicit no-ops. The original S-YXG50 driver also ignores them.
    }
    // Driver sub_33964 updates stored RPN/NRPN state and descriptor bytes
    // without refreshing sounding voices. Pitch-bend sensitivity is cached
    // by apply_pitch_bend() on the next Pitch Bend message, and drum setup
    // overrides apply to subsequent Note On events.
}

void NativeEngine::control_change(int midi_channel, int cc, int value) {
    if (midi_channel < 0 || midi_channel >= 16) return;
    for (int ch : resolve_parts(midi_channel)) control_change_part(ch, cc, value);
}

void NativeEngine::control_change_part(int channel, int cc, int value) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    const uint8_t v = static_cast<uint8_t>(
        value < 0 ? 0 : (value > 127 ? 127 : value));
    PartState& p = parts_[static_cast<size_t>(channel)];
    const uint8_t old_decay_time = p.decay_time;
    if (p.xg_raw[0x33] == 0) {
        return; // Rcv CONTROL CHANGE off
    }
    if ((cc == 0 || cc == 32) && p.xg_raw[0x40] == 0) return;
    if (cc == 1 && p.xg_raw[0x38] == 0) return;
    if (cc == 7 && p.xg_raw[0x39] == 0) return;
    if (cc == 10 && p.xg_raw[0x3A] == 0) return;
    if (cc == 11 && p.xg_raw[0x3B] == 0) return;
    if (cc == 64 && p.xg_raw[0x3C] == 0) return;
    if (cc == 65 && p.xg_raw[0x3D] == 0) return;
    if (cc == 66 && p.xg_raw[0x3E] == 0) return;
    if (cc == 67 && p.xg_raw[0x3F] == 0) return;
    if ((cc == 100 || cc == 101) && p.xg_raw[0x36] == 0) return;
    if ((cc == 98 || cc == 99) &&
        (gm_mode_ == 1 || p.xg_raw[0x37] == 0)) {
        return;
    }
    p.apply_cc(static_cast<uint8_t>(cc), v);
    bool matrix_changed = false;
    if (cc < 96) {
        if (static_cast<uint8_t>(cc) == p.xg_raw[0x59]) {
            p.ac_value[0] = v;
            matrix_changed = true;
        }
        if (static_cast<uint8_t>(cc) == p.xg_raw[0x60]) {
            p.ac_value[1] = v;
            matrix_changed = true;
        }
    }
    if (matrix_changed) {
        refresh_voice_pitch(channel);
        refresh_voice_gain(channel);
        refresh_voice_filter(channel);
    }
    switch (cc) {
        case 6:
        case 38:
        case 96:
        case 97:
            if (p.nrpn_msb == 1 && p.nrpn_lsb == 0x64 &&
                p.decay_time != old_decay_time) {
                const int delta = static_cast<int>(p.decay_time) -
                                  static_cast<int>(old_decay_time);
                const float factor = std::pow(2.0f, -static_cast<float>(delta) / 64.0f);
                for (int i = 0; i < 512; ++i) {
                    if (voice_channel_[static_cast<size_t>(i)] != channel) continue;
                    VoiceParamState* voice = params_.voices[static_cast<size_t>(i)];
                    if (voice == nullptr) continue;
                    uint32_t r268 = static_cast<uint32_t>(get_u32(*voice, 268) * factor);
                    uint32_t r288 = static_cast<uint32_t>(get_u32(*voice, 288) * factor);
                    if (r268 > 0x2A000000u) r268 = 0x2A000000u;
                    if (r288 > 0x2A000000u) r288 = 0x2A000000u;
                    put_u32(*voice, 268, r268);
                    put_u32(*voice, 288, r288);
                    if (voice_is_drum_[static_cast<size_t>(i)] != 0) {
                        const uint8_t* desc = voice_drum_desc_[static_cast<size_t>(i)];
                        int level = drum_delayed_decay_level(desc);
                        const int cc75_delta = static_cast<int>(p.decay_time) - 64;
                        const int adjust = cc75_delta > 0
                            ? (112 * cc75_delta) >> 8 : cc75_delta >> 2;
                        level -= adjust;
                        if (level < 0) level = 0;
                        if (level > 63) level = 63;
                        voice_delayed_decay_rate_[static_cast<size_t>(i)] =
                            static_cast<uint8_t>(2 * level);
                    }
                }
            }
            apply_rpn_nrpn(channel);
            break;
        case 1:
            refresh_voice_pitch(channel);
            refresh_voice_gain(channel);
            refresh_voice_filter(channel);
            break;
        case 7:
        case 11:
        case 67:
            refresh_voice_gain(channel);
            refresh_voice_envelope(channel);
            if (cc == 7 || cc == 11) {
                refresh_insertion_routing_for_part(channel);
            }
            break;
        case 10:
            refresh_voice_pan(channel);
            refresh_insertion_routing_for_part(channel);
            break;
        case 71:
        case 74:
            refresh_voice_filter(channel);
            break;
        case 72:
        case 73:
        case 75:
            refresh_voice_envelope(channel);
            refresh_voice_eg_rates(channel);
            refresh_voice_filter(channel);
            refresh_voice_pitch(channel);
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
            // Applied to active voices (sub_36F41) and to the insertion
            // routing when this part is selected.
            refresh_voice_sends(channel);
            refresh_insertion_routing_for_part(channel);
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
            // Mono Mode: the presence of CC126 enables mono mode for any
            // value 0..127 (the synth ignores the controller value).
            p.mono_poly = 0;
            flush_mode_change_notes(channel);
            break;
        case 127:
            // Poly Mode: the presence of CC127 restores poly mode for any
            // value 0..127 (the synth ignores the controller value).
            p.mono_poly = 1;
            flush_mode_change_notes(channel);
            break;
        default:
            break;
    }
}

void NativeEngine::program_change(int midi_channel, int program) {
    if (midi_channel < 0 || midi_channel >= 16) return;
    for (int ch : resolve_parts(midi_channel)) program_change_part(ch, program);
}

void NativeEngine::resolve_active_patch(int channel) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    PartState& p = parts_[static_cast<size_t>(channel)];
    const uint8_t pending_msb = p.bank_msb & 0x7F;
    const uint8_t pending_lsb = p.bank_lsb & 0x7F;
    const uint8_t pending_program = p.program & 0x7F;
    auto set_active = [&](uint8_t msb, uint8_t lsb, uint8_t program,
                          bool valid = true) {
        p.active_bank_msb = msb;
        p.active_bank_lsb = lsb;
        p.active_program = program;
        p.active_patch_valid = valid;
    };
    if (metadata_ == nullptr) {
        set_active(pending_msb, pending_lsb, pending_program, true);
        return;
    }
    if (voice_mode_ != 1) {
        // GS/TG300B keeps the part-mode-based drum selection; its fallback
        // rules are handled by the GS bank tables rather than XG capital
        // tone slots.
        set_active(pending_msb, pending_lsb, pending_program, true);
        return;
    }

    uint8_t msb = pending_msb;
    uint8_t lsb = pending_lsb;
    if (gm_mode_ == 1 && channel == 9 && !p.bank_from_sysex) {
        msb = 0x7F;
        lsb = 0;
    } else if (p.xg_raw[0x40] == 0 && !p.bank_from_sysex) {
        msb = (p.part_mode != 0) ? 0x7F : 0;
        lsb = 0;
    } else if (gm_mode_ == 0 && channel == 9 && p.part_mode != 0 &&
               !p.bank_from_sysex && !xg_channel10_melodic_bank_select_ &&
               msb != 0x7F) {
        // Preserve the default XG channel-10 drum policy used by
        // note_on_part (channel10_melodic_bank_select opts out).
        msb = 0x7F;
        lsb = 0;
    }

    // XG bank 127 and GM2/GS bank 120: invalid or missing kit programs keep
    // the last valid kit selected in that same drum bank. The initial slot
    // is program 0 (well-tempered default kit).
    if (msb == 127 || msb == 120) {
        uint8_t& saved =
            (msb == 127) ? p.saved_drum_program_127 : p.saved_drum_program_120;
        uint8_t chosen = pending_program;
        if (!drum_program_valid(*metadata_, voice_mode_, msb, 0, chosen,
                                mu_basic_voice_map_)) {
            chosen = saved;
            if (!drum_program_valid(*metadata_, voice_mode_, msb, 0,
                                    chosen, mu_basic_voice_map_)) {
                chosen = 0;
            }
        }
        saved = chosen;
        set_active(msb, lsb, chosen, true);
        return;
    }

    // Bank 126 is the SFX drum bank: program 2..127 map to the empty kit
    // block 0 in metadata section 2, which naturally silences the part.
    if (msb == 126) {
        set_active(126, lsb, pending_program, true);
        return;
    }

    // MSB 0 variation banks: an unassigned LSB row falls back to the last
    // resolved LSB in this bank; a missing program in an assigned row falls
    // back to bank 0 / LSB 0 (metadata rows normally alias that capital
    // tone, with the explicit fallback covering sparse patched tables).
    if (msb == 0) {
        uint8_t row = 0xFF;
        uint8_t base_row = 0xFF;
        const bool have_row =
            xg_bank_row(*metadata_, 0, lsb, &row, mu_basic_voice_map_);
        const bool have_base =
            xg_bank_row(*metadata_, 0, 0, &base_row, mu_basic_voice_map_);
        // LSB 0 is the capital bank itself (its metadata row equals the base
        // row), so it must select LSB 0 rather than the last variation LSB.
        const bool assigned =
            (lsb == 0) || (have_row && have_base && row != base_row);
        uint8_t active_lsb = assigned ? lsb : p.saved_bank0_lsb;
        auto find_valid = [&](uint8_t target_lsb,
                              PreVoiceInfo* info_out) -> const uint8_t* {
            const uint8_t* candidate =
                find_prevoice(*metadata_, voice_mode_, 0, target_lsb,
                              pending_program, info_out, mu_basic_voice_map_);
            if (candidate == nullptr ||
                prevoice_is_placeholder(*metadata_, candidate,
                                        pending_program)) {
                return nullptr;
            }
            return candidate;
        };
        PreVoiceInfo info{};
        const uint8_t* pre = find_valid(active_lsb, &info);
        if (pre == nullptr) {
            active_lsb = 0;
            pre = find_valid(0, &info);
        }
        if (assigned) {
            p.saved_bank0_lsb = lsb;
        }
        set_active(0, active_lsb, pending_program, pre != nullptr);
        return;
    }

    // MSB 121 (GM2 capital/variation tones): an unassigned LSB row falls
    // back to the last resolved LSB in this bank; missing programs in an
    // assigned row already alias the bank's LSB 0 capital tone.
    if (msb == 121) {
        uint8_t row = 0;
        const bool have_row =
            xg_bank_row(*metadata_, 121, lsb, &row, mu_basic_voice_map_);
        const bool assigned = have_row && row != 0;
        uint8_t active_lsb = assigned ? lsb : p.saved_bank121_lsb;
        PreVoiceInfo info{};
        const uint8_t* pre = find_prevoice(*metadata_, voice_mode_, 121,
                                           active_lsb, pending_program, &info,
                                           mu_basic_voice_map_);
        if (pre == nullptr) {
            active_lsb = 0;
            pre = find_prevoice(*metadata_, voice_mode_, 121, 0,
                                pending_program, &info, mu_basic_voice_map_);
        }
        if (assigned) {
            p.saved_bank121_lsb = lsb;
        }
        set_active(121, active_lsb, pending_program, pre != nullptr);
        return;
    }

    // Other banks resolve exactly; missing banks/programs must not borrow
    // the GM bank 0/0 tone (the legacy note_on fallback did that by mistake).
    PreVoiceInfo info{};
    const uint8_t* pre = find_prevoice(*metadata_, voice_mode_, msb, lsb,
                                       pending_program, &info,
                                       mu_basic_voice_map_);
    set_active(msb, lsb, pending_program, pre != nullptr);
}

void NativeEngine::program_change_part(int channel, int program) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    PartState& p = parts_[static_cast<size_t>(channel)];
    if (p.xg_raw[0x32] == 0) return;
    if (p.xg_raw[0x40] == 0 && !p.bank_from_sysex) {
        p.bank_msb = 0;
        p.bank_lsb = 0;
    }
    p.apply_program(
        static_cast<uint8_t>(program < 0 ? 0 : (program > 127 ? 127 : program)));
    resolve_active_patch(channel);
    if (p.part_mode != 0 && voice_mode_ != 0) {
        drum_setup_.fill(DrumSetupOverride{});
        drum_setup_shared_.fill(DrumSetupOverride{});
    }
}

void NativeEngine::pitch_bend(int midi_channel, int lsb, int msb) {
    if (midi_channel < 0 || midi_channel >= 16) return;
    for (int ch : resolve_parts(midi_channel)) pitch_bend_part(ch, lsb, msb);
}

void NativeEngine::pitch_bend_part(int channel, int lsb, int msb) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    if (parts_[static_cast<size_t>(channel)].xg_raw[0x30] == 0) return;
    parts_[static_cast<size_t>(channel)].apply_pitch_bend(
        static_cast<uint8_t>(lsb), static_cast<uint8_t>(msb));
    refresh_voice_pitch(channel);
}

void NativeEngine::channel_pressure(int midi_channel, int value) {
    if (midi_channel < 0 || midi_channel >= 16) return;
    for (int ch : resolve_parts(midi_channel)) channel_pressure_part(ch, value);
}

void NativeEngine::channel_pressure_part(int channel, int value) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    if (parts_[static_cast<size_t>(channel)].xg_raw[0x31] == 0) return;
    parts_[static_cast<size_t>(channel)].channel_pressure =
        static_cast<uint8_t>(value < 0 ? 0 : (value > 127 ? 127 : value));
    refresh_voice_pitch(channel);
    refresh_voice_gain(channel);
    refresh_voice_filter(channel);
}

void NativeEngine::poly_aftertouch(int midi_channel, int note, int value) {
    if (midi_channel < 0 || midi_channel >= 16 || note < 0 || note > 127) return;
    for (int ch : resolve_parts(midi_channel)) poly_aftertouch_part(ch, note, value);
}

void NativeEngine::poly_aftertouch_part(int channel, int note, int value) {
    if (channel < 0 || channel >= 16 || note < 0 || note > 127) {
        return;
    }
    if (parts_[static_cast<size_t>(channel)].xg_raw[0x34] == 0) return;
    parts_[static_cast<size_t>(channel)].poly_pressure[static_cast<size_t>(note)] =
        static_cast<uint8_t>(value < 0 ? 0 : (value > 127 ? 127 : value));
    refresh_voice_pitch(channel);
    refresh_voice_gain(channel);
    refresh_voice_filter(channel);
}

int NativeEngine::release_time(int channel) const {
    if (channel < 0 || channel >= 16) {
        return 64;
    }
    channel = resolve_part(channel);
    return parts_[static_cast<size_t>(channel)].release_time;
}

int NativeEngine::reverb_send(int channel) const {
    if (channel < 0 || channel >= 16) {
        return 40;
    }
    channel = resolve_part(channel);
    return parts_[static_cast<size_t>(channel)].reverb_send;
}

bool NativeEngine::note_on(int midi_channel, int note, int velocity,
                           int bank_msb, int bank_lsb, int program) {
    if (velocity <= 0) {
        note_off(midi_channel, note);
        return false;
    }
    if (midi_channel < 0 || midi_channel >= 16) return false;
    bool started = false;
    for (int ch : resolve_parts(midi_channel)) {
        if (note_on_part(ch, note, velocity, bank_msb, bank_lsb, program)) {
            started = true;
        }
    }
    return started;
}

bool NativeEngine::note_on_part(int channel, int note, int velocity,
                                int bank_msb, int bank_lsb, int program) {
    if (metadata_ == nullptr || params_.tables == nullptr ||
        channel < 0 || channel >= 16) {
        return false;
    }
    PartState& part = parts_[static_cast<size_t>(channel)];
    if (part.xg_raw[0x35] == 0) {
        return false; // Rcv NOTE MESSAGE off
    }
    if (!part.sysex_program_locked) {
        if (!part.bank_from_sysex) {
            if (gm_mode_ == 1 && channel == 9) {
                // GM1 reserves channel 10 for drums regardless of Bank
                // Select.
                bank_msb = 0x7F;
                bank_lsb = 0;
            } else if (part.xg_raw[0x40] == 0) {
                // GM mode disables Bank Select. The default drum part keeps
                // its internal drum bank; other parts use bank 0.
                if (part.part_mode != 0) {
                    bank_msb = 0x7F;
                } else {
                    bank_msb = 0;
                }
                bank_lsb = 0;
            }
            if (voice_mode_ == 1 && gm_mode_ == 0 && channel == 9 &&
                part.part_mode != 0 &&
                !xg_channel10_melodic_bank_select_ &&
                bank_msb != 0x7F) {
                // Default XG drum part stays on the drum table when Bank
                // Select tries to choose a melodic bank. Set
                // channel10_melodic_bank_select=true in config.ini to opt
                // in.
                bank_msb = 0x7F;
                bank_lsb = 0;
            }
            part.bank_msb = static_cast<uint8_t>(bank_msb & 0x7F);
            part.bank_lsb = static_cast<uint8_t>(bank_lsb & 0x7F);
        }
        part.program = static_cast<uint8_t>(program & 0x7F);
    }
    if (!part.active_patch_valid) {
        return false;  // committed patch has no voice (capital fallback silent)
    }
    const uint8_t active_msb = part.active_bank_msb;
    const uint8_t active_lsb = part.active_bank_lsb;
    const uint8_t active_program = part.active_program;
    if (note < static_cast<int>(part.note_limit_low) ||
        note > static_cast<int>(part.note_limit_high) ||
        velocity < static_cast<int>(part.velocity_limit_low) ||
        velocity > static_cast<int>(part.velocity_limit_high)) {
        return false;
    }
    // XG Velocity Sense Depth/Offset (Multi Part bytes 0x0C/0x0D).
    {
        const int depth = static_cast<int>(part.velocity_sense_depth);
        const int offset = static_cast<int>(part.velocity_sense_offset);
        if (depth != 64 || offset != 64) {
            // Driver sub_3CA24: velocity*depth/64 + 2*offset - 128,
            // clamped to MIDI velocity 1..127.
            int adjusted = (velocity * depth) / 64 + 2 * offset - 128;
            if (adjusted <= 0) adjusted = 1;
            if (adjusted > 127) adjusted = 127;
            velocity = adjusted;
        }
    }
    // XG bank MSB 127 selects the XG drum table; banks 120 and 126 select
    // the GM2/GS and SFX drum tables respectively (sub_3AF5F cases 'x'/'~').
    // GS keeps the part-mode drum-channel selection.
    // XG Part Mode: 0=Normal, nonzero=Drum/Drums1/Drums2. Any nonzero
    // part mode selects the drum path even on non-default channels (Arizu
    // channel7/8 probe: original/VST play drums with part_mode 2/4 and
    // bank 0). Preserve the channel-10 opt-in that allows melodic bank
    // selection on part index 9 when enabled.
    const bool channel10_melodic_sysex =
        channel == 9 && part.bank_from_sysex && active_msb != 0x7F &&
        active_msb != 0x78 && active_msb != 0x7E;
    const bool is_drum = voice_mode_ == 1
        ? ((active_msb == 0x7F || active_msb == 0x78 ||
            active_msb == 0x7E) ||
           (part.part_mode != 0 &&
            !(channel == 9 &&
              (xg_channel10_melodic_bank_select_ ||
               channel10_melodic_sysex))))
        : (part.part_mode != 0);
    // Original driver/VST: mono voice allocation is bypassed while
    // portamento is enabled, so every gliding note allocates a new voice
    // like polyphonic portamento. Keep the fixed mono shared-voice path
    // behind fix_broken_legato_porta=true.
    const bool broken_mono_porta =
        !is_drum && part.mono_poly == 0 && part.portamento != 0 &&
        !fix_broken_legato_porta_;
    const bool mono_effective =
        !is_drum && part.mono_poly == 0 && !broken_mono_porta;
    // The preferred legato fix retunes in place only while portamento is
    // active. Without portamento both the driver and VST reinitialize the
    // saved mono slots with the new note's zone/sample and a fresh envelope.
    const bool mono_retune_fix =
        fix_broken_legato_porta_ && part.portamento != 0;
    // The XG portamento starting pitch is the last real Note On, including
    // after the previous note has been released. Capture it before recording
    // this Note On so newly spawned voices glide from the previous key.
    const int portamento_source_note =
        static_cast<int>(part_last_pressed_note_[static_cast<size_t>(channel)]);
    const int porta_source = part.portamento_control != 0xFF
        ? static_cast<int>(part.portamento_control)
        : portamento_source_note;
    const bool portamento_key_active =
        !is_drum && part.portamento != 0 && porta_source >= 0 &&
        porta_source != note;
    // Driver sub_3BE91 under portamento: descending uses the source key and
    // ascending uses the target key for the transformed sample-lookup/pitch
    // key, i.e. always the higher of the two played keys.
    const int melodic_pitch_note =
        portamento_key_active ? std::max(porta_source, note) : note;
    SampleRecord drum_record{};
    int drum_pitch_cents = 0;
    int drum_release_base = 0;
    const DrumSetupOverride* drum_override = nullptr;
    const uint8_t* drum_descriptor = nullptr;
    PreVoiceInfo pre_info{};
    std::array<const uint8_t*, 2> elements{};
    std::array<const SampleRecord*, 2> records{};
    int element_count = 0;
    bool ext_drum_voice = false;
    if (is_drum) {
        if (note >= 0 && note < 128) {
            drum_override = drum_setup_for(channel, note);
            if (drum_override != nullptr &&
                (drum_override->mask & (1u << 12)) != 0 &&
                drum_override->rcv_note_on == 0) {
                return false;
            }
        }
        if (!drum_lookup(*metadata_, active_program, note, drum_record,
                         drum_pitch_cents, drum_release_base, &drum_descriptor,
                         voice_mode_, active_msb, active_lsb,
                         mu_basic_voice_map_)) {
            return false;
        }
        // Classic and big SXG-Create-NF tables resolve drum keys whose
        // descriptor points to an external voice (section 6 offsets are
        // 16-bit in classic tables and 32-bit in big tables).
        {
            size_t ext_available = 0;
            const uint8_t* ext_voice =
                find_drum_ext_voice(*metadata_, drum_descriptor, &ext_available);
            if (ext_voice != nullptr && ext_available >= 2) {
                PreVoiceInfo ext_info{};
                init_prevoice_info(*metadata_, ext_voice, ext_available,
                                   &ext_info);
                for (int i = 0; i < ext_info.element_count && element_count < 2; ++i) {
                    const uint8_t* e = prevoice_element(ext_info, i);
                    if (e == nullptr) continue;
                    if (note < e[1] || note > e[2] ||
                        velocity < e[3] || velocity > e[4]) {
                        continue;
                    }
                    // Ext drum voices track reference key 0x40 plus drum
                    // coarse tune for pitch; element[13] is the wave slot
                    // used to pick the matching multi-sample record.
                    const SampleRecord* r =
                        find_sample_record(*metadata_, e, e[13]);
                    if (r == nullptr) continue;
                    elements[static_cast<size_t>(element_count)] = e;
                    records[static_cast<size_t>(element_count)] = r;
                    ++element_count;
                }
                if (element_count > 0) {
                    pre_info = ext_info;
                    ext_drum_voice = true;
                }
            }
        }
        if (!ext_drum_voice) {
            elements[0] = nullptr;
            records[0] = &drum_record;
            element_count = 1;
        }
    } else {
        const uint8_t* pre = find_prevoice(*metadata_, voice_mode_,
                                           active_msb, active_lsb,
                                           active_program, &pre_info,
                                           mu_basic_voice_map_);
        if (pre == nullptr && (active_msb == 0 || active_msb == 121)) {
            pre = find_prevoice(*metadata_, voice_mode_, active_msb, 0,
                                active_program, &pre_info,
                                mu_basic_voice_map_);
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
            const int lookup_key = melodic_sample_lookup_key(
                e, melodic_pitch_note, static_cast<int>(part.note_shift),
                transpose_semitones_);
            const SampleRecord* r = find_sample_record(
                *metadata_, e, static_cast<uint8_t>(lookup_key));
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

    // RPN/CC Mono Mode (CC126): monophonic parts release the previous note
    // before starting the new one. Poly mode (default) keeps full polyphony.
    // Held notes are kept in an 8-entry stack so Note Off can restore the
    // highest still-held key, matching sub_3A263's mono retrigger path.
    if (!mono_retriggering_) {
        part_last_velocity_[static_cast<size_t>(channel)] =
            static_cast<uint8_t>(velocity);
        part_last_pressed_note_[static_cast<size_t>(channel)] =
            static_cast<int8_t>(note);
    }
    if (mono_effective && !mono_retriggering_) {
        auto& notes = mono_notes_[static_cast<size_t>(channel)];
        auto& vels = mono_notes_vel_[static_cast<size_t>(channel)];
        uint8_t& count = mono_note_count_[static_cast<size_t>(channel)];
        int found = -1;
        for (uint8_t k = 0; k < count; ++k) {
            if (notes[static_cast<size_t>(k)] == static_cast<uint8_t>(note)) {
                found = static_cast<int>(k);
                break;
            }
        }
        if (found >= 0) {
            vels[static_cast<size_t>(found)] = static_cast<uint8_t>(velocity);
        } else {
            if (count < 8) {
                notes[static_cast<size_t>(count)] = static_cast<uint8_t>(note);
                vels[static_cast<size_t>(count)] = static_cast<uint8_t>(velocity);
                ++count;
            } else {
                for (int k = 1; k < 8; ++k) {
                    notes[static_cast<size_t>(k - 1)] = notes[static_cast<size_t>(k)];
                    vels[static_cast<size_t>(k - 1)] = vels[static_cast<size_t>(k)];
                }
                notes[7] = static_cast<uint8_t>(note);
                vels[7] = static_cast<uint8_t>(velocity);
            }
        }
    }
    if (mono_effective) {
        int active_layers = 0;
        for (int i = 0; i < 512; ++i) {
            if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
                 (1u << (i & 31))) == 0) continue;
            if (voice_channel_[static_cast<size_t>(i)] != channel) continue;
            if (voice_note_[static_cast<size_t>(i)] < 0) continue;
            ++active_layers;
        }
        // Fixed legato portamento reuses the active mono voice by retuning
        // its pitch in place (portamento only decides whether the retune
        // glides or jumps). The original/VST bug stops the old voice and
        // starts the target note's zone in the saved mono slots instead.
        if (mono_retune_fix && !mono_retriggering_ &&
            active_layers == element_count) {
            for (int i = 0; i < 512; ++i) {
                if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
                     (1u << (i & 31))) == 0) continue;
                if (voice_channel_[static_cast<size_t>(i)] != channel) continue;
                if (voice_note_[static_cast<size_t>(i)] < 0) continue;
                retune_mono_voice(i, channel, note, velocity);
            }
            part_last_note_[static_cast<size_t>(channel)] = static_cast<int8_t>(note);
            return true;
        }
        if (active_layers > 0) {
            for (int i = 0; i < 512; ++i) {
                if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
                     (1u << (i & 31))) == 0) continue;
                if (voice_channel_[static_cast<size_t>(i)] != channel) continue;
                if (voice_note_[static_cast<size_t>(i)] < 0) continue;
                release_voice_mono(i, channel);
            }
        }
    }

    // Assign Mode / Key Assign 0 (SINGLE): a new note releases the previous
    // instance of the same key on the part (the driver leaves its fast
    // release tail active, verified with GS Assign Mode 0 probes). Default
    // Limited Multi keeps repeated notes layered.
    bool single_assign =
        (voice_mode_ == 0) ? (part.assign_mode == 0) : (part.key_assign == 0);
    if (is_drum && drum_override != nullptr &&
        (drum_override->mask & (1u << 14)) != 0) {
        single_assign = drum_override->key_assign == 0;
    }
    if (single_assign) {
        for (int i = 0; i < 512; ++i) {
            if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
                 (1u << (i & 31))) == 0) continue;
            if (voice_channel_[static_cast<size_t>(i)] != channel) continue;
            if (voice_note_[static_cast<size_t>(i)] != note) continue;
            release_voice(i, channel);
        }
    }

    const uint32_t note_instance = next_note_instance_++;
    auto spawn_voice = [&](const uint8_t* elem, const SampleRecord* rec,
                           int voice_index) -> bool {
        VoiceParamState* voice = params_.voices[static_cast<size_t>(voice_index)];
        if (voice == nullptr) {
            return false;
        }
        const bool legacy_drum_voice = is_drum && !ext_drum_voice;
        const LfoBaseSetup lfo_base =
            lfo_base_setup(part, elem, voice_mode_ != 0);
        voice_lfo_base_delay_[static_cast<size_t>(voice_index)] =
            lfo_base.delay_units;
        voice_lfo_base_target_[static_cast<size_t>(voice_index)] =
            lfo_base.target_depth;
        voice_lfo_base_step_[static_cast<size_t>(voice_index)] =
            lfo_base.fade_step;
        voice_lfo_base_immediate_[static_cast<size_t>(voice_index)] =
            lfo_base.immediate ? 1 : 0;
        init_note_template(*voice, envelope_rate_scale(params_.rate_hz), elem,
                           note, part, velocity, *params_.tables,
                           voice_mode_ != 0, legacy_drum_voice,
                           lfo_base_depth_at(lfo_base, 0.0f));
        if ((!is_drum || ext_drum_voice) && elem != nullptr) {
            filter_eg_[static_cast<size_t>(voice_index)] =
                make_filter_eg(elem, part, note, velocity);
            pitch_eg_[static_cast<size_t>(voice_index)] =
                make_pitch_eg(elem, part, note, velocity);
        } else {
            filter_eg_[static_cast<size_t>(voice_index)] = FilterEgState{};
            pitch_eg_[static_cast<size_t>(voice_index)] = PitchEgState{};
        }
        bool drum_zero_start = false;
        if (legacy_drum_voice) {
            const uint32_t scale = envelope_rate_scale(params_.rate_hz);
            int desc_attack =
                drum_descriptor != nullptr ? static_cast<int>(drum_descriptor[13]) : 0;
            int desc_decay = drum_descriptor != nullptr
                                 ? static_cast<int>(drum_descriptor[14])
                                 : drum_release_base;
            int desc_decay2 =
                drum_descriptor != nullptr ? static_cast<int>(drum_descriptor[15]) : 0;
            if (drum_override != nullptr) {
                if ((drum_override->mask & 4u) != 0) {
                    desc_attack = clamp_val(
                        desc_attack + static_cast<int>(drum_override->attack) - 64,
                        0, 127);
                }
                if ((drum_override->mask & 8u) != 0) {
                    desc_decay = clamp_val(
                        desc_decay + static_cast<int>(drum_override->decay) - 64,
                        0, 127);
                }
                if ((drum_override->mask & (1u << 15)) != 0) {
                    desc_decay2 = clamp_val(
                        desc_decay2 + static_cast<int>(drum_override->decay2) - 64,
                        0, 127);
                }
            }
            const int release_index = desc_decay;
            const uint32_t drum_env_rate =
                kEnvRateTable[static_cast<uint32_t>(release_index) & 127u] * scale;
            put_u32(*voice, 268, drum_env_rate);
            put_u32(*voice, 288, drum_env_rate);
            put_u32(*voice, 292, drum_env_rate);
            put_u32(*voice, 276, 4u << 19);  // stage-0 target (sub_3BD70)
            put_u32(*voice, 280, 4u << 19);  // sub_3BD70 byte_F45C9 = 4
            put_u32(*voice, 300, scale * params_.tables->table47d40[52]);
            const MelodicFilter drum_filter = compute_drum_filter(
                part, note, drum_descriptor, *params_.tables, drum_override,
                voice_mode_ != 0);
            put_u32(*voice, 72, drum_filter.cutoff_field);
            put_u32(*voice, 124, drum_filter.coefficient_bits);
            uint32_t vf = get_u32(*voice, 24);
            if (drum_filter.filter_type == 4) {
                vf |= 0x4000u;
            } else {
                vf &= ~0x4000u;
            }
            filter_smooth_part_cutoff_[static_cast<size_t>(voice_index)] =
                static_cast<int16_t>(drum_filter.part_offset);
            filter_smooth_total_cutoff_[static_cast<size_t>(voice_index)] =
                static_cast<int16_t>(drum_filter.cutoff_code);
            filter_smooth_rate_[static_cast<size_t>(voice_index)] = 127;
            filter_smooth_counter_[static_cast<size_t>(voice_index)] =
                static_cast<int8_t>(0x80);
            // sub_3C187/sub_3C52C: convert the descriptor attack byte and
            // part CC73 into the drum envelope attack value. Values above
            // 64 use kAttackCurve and are capped by descriptor/2+33; lower
            // values add the CC73 reduction before the +33 offset. The
            // result is doubled, clamped to at least 32, and 127 maps to the
            // negative (template/delayed) path.
            const int a4 = desc_attack >> 1;
            const int delta = static_cast<int>(part.attack_time) - 64;
            int attack_c7;
            if (delta > 0) {
                const int cap = a4 + 33;
                int attack = kAttackCurve[delta < 64 ? delta : 63];
                if (attack > cap) attack = cap;
                attack_c7 = 2 * attack;
            } else {
                int attack = 2 * a4;
                if (attack < 94) {
                    attack -= delta;
                    if (attack > 94) attack = 94;
                }
                attack_c7 = attack + 33;
            }
            if (attack_c7 < 4) attack_c7 = 4;
            if (attack_c7 < 32) attack_c7 = 32;
            bool special_attack = false;
            if (attack_c7 >= 128) {
                attack_c7 = 126 - attack_c7;
                special_attack = true;
            } else if (attack_c7 == 127) {
                attack_c7 = -1;
            }
            if (attack_c7 >= 0) {
                const uint32_t attack_rate =
                    scale * params_.tables->table47ec0[
                        static_cast<size_t>(attack_c7) & 0x7Fu];
                put_u32(*voice, 268, attack_rate);
                put_u32(*voice, 288, attack_rate);
                put_u32(*voice, 276, 0u);         // sub_357FB 1217(0xFF): target 0
                put_u32(*voice, 280, 4u << 19);   // stage-1 target 4
                put_u32(*voice, 292, drum_env_rate);
                put_u32(*voice, 332, 0x07F80000u);
                put_u32(*voice, 336, 1u);
                vf = (vf & ~3u) | 1u;
            } else {
                put_u32(*voice, 332, 0x03FF0000u);
                put_u32(*voice, 336, 2u);
                if (special_attack) {
                    // sub_3C52C special mode (descriptor byte 13 > 94):
                    // stage 0 targets zero, then stage 1 decays directly to
                    // the silent target using the wrapped attack index and
                    // descriptor byte 15 as the stage rate.
                    const uint32_t special_index =
                        static_cast<uint32_t>(attack_c7) & 0x7Fu;
                    const uint32_t special_rate =
                        scale * params_.tables->table47cc0[special_index & 0x7Fu];
                    put_u32(*voice, 268, special_rate);
                    put_u32(*voice, 288, special_rate);
                    put_u32(*voice, 276, 0u);
                    const uint32_t decay_index =
                        static_cast<uint32_t>(desc_decay2) & 0x7Fu;
                    put_u32(*voice, 292,
                            scale * params_.tables->table47cc0[decay_index]);
                    put_u32(*voice, 280, 0x07F80000u);
                } else {
                    // Negative attack path (param 1217 value 0): sub_318BA
                    // sets the stage-0 target to zero, so the envelope moves
                    // straight to stage 1 instead of spending the whole
                    // stage-0 time ramping to 4<<19.
                    put_u32(*voice, 276, 0u);
                    drum_zero_start = true;
                }
            }
            put_u32(*voice, 24, vf);
        }
        if (legacy_drum_voice) {
            // XG NRPN 01 64 / part EG Decay Time applies to the drum
            // envelope decay stage (initial level -> target at field 276).
            {
                const int offset = static_cast<int>(part.decay_time) - 64;
                if (offset != 0) {
                    const float factor = std::pow(2.0f, -static_cast<float>(offset) / 64.0f);
                    uint32_t r268 = static_cast<uint32_t>(get_u32(*voice, 268) * factor);
                    uint32_t r288 = static_cast<uint32_t>(get_u32(*voice, 288) * factor);
                    if (r268 > 0x2A000000u) r268 = 0x2A000000u;
                    if (r288 > 0x2A000000u) r288 = 0x2A000000u;
                    put_u32(*voice, 268, r268);
                    put_u32(*voice, 288, r288);
                }
            }
        }
        {
            uint32_t a = rec->a_before;
            if (elem != nullptr) {
                const uint32_t pitch_term =
                    has_wide_pitch_trim(metadata_->layout)
                        ? ((static_cast<uint32_t>(elem[75]) << 8) |
                           static_cast<uint32_t>(elem[76]))
                        : (static_cast<uint32_t>(elem[76]) |
                           (static_cast<uint32_t>(elem[75]) << 7));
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
        const int pitch_note =
            ext_drum_voice ? 64 : melodic_pitch_note;
        // sub_3BE91: element byte 15 selects the pitch key-scale table
        // {100%, 50%, 20%, 10%, 5%, 0%} around element byte 16's center
        // key.  This is what makes SFX patches (Seashore, Synth Drum,
        // Helicopter, Gunshot, etc.) track less than normal instruments.
        static constexpr int kPitchKeyScale[6] = {100, 50, 20, 10, 5, 0};
        int key_cents = pitch_note * 100;
        if (elem != nullptr) {
            const int center = static_cast<int>(elem[16]);
            const int idx = static_cast<int>(elem[15]);
            const int pct = idx >= 5 ? 0 : kPitchKeyScale[idx & 7];
            key_cents = center * 100 + (pitch_note - center) * pct;
        }
        int pitch_cents =
            legacy_drum_voice
                ? drum_pitch_cents
                : key_cents +
                      100 * ((elem != nullptr ? static_cast<int>(elem[13]) - 64 : 0) -
                             static_cast<int>(rec->base_key_candidate)) +
                      static_cast<int>(static_cast<int8_t>(rec->tone_candidate)) +
                      element_tune;
        if (drum_override != nullptr) {
            if ((drum_override->mask & (1u << 4)) != 0) {
                // GS Drum Setup parameter 1 replaces the descriptor's base
                // coarse pitch; XG Drum Setup pitch coarse is a signed
                // offset from 0x40.
                // GS "Play Note Number" is centered at note 60 in the
                // original driver's drum pitch path (probe: values
                // 52/57/64/69 produce -8/-3/+4/+8 semitone shifts over the
                // plain note).
                const int base = (drum_override->mask & (1u << 16)) != 0 ? 60 : 64;
                pitch_cents += (static_cast<int>(drum_override->pitch_coarse) - base) * 100;
            }
            if ((drum_override->mask & (1u << 5)) != 0) {
                pitch_cents += static_cast<int>(drum_override->pitch_fine) - 64;
            }
        }
        int sound117 = legacy_drum_voice
            ? 128 : melodic_sound117(pre_info, elem, pitch_note);
        int sound118 = legacy_drum_voice ? 0 : melodic_sound118(elem, velocity);
        if (is_drum && drum_descriptor != nullptr) {
            // sub_377B6: in XG drum mode the per-key drum descriptor level
            // byte scales the voice volume for internal and ext drum voices
            // alike. Ext voices carry their base level in the pre-voice
            // element (element[55]*prevoice id/99), not in the element alone.
            if (legacy_drum_voice) {
                sound118 = kVelocityAtten[kDrumVelocityCurve[velocity & 0x7F]];
            }
            const int v3 = drum_descriptor[2];
            sound117 = v3 == 0 ? 0 : ((sound117 * (v3 + 1)) >> 7);
            if (sound117 == 0 && v3 != 0) sound117 = 1;
        }
        const int at_amp = part_aftertouch_amp_atten(part, note);
        const bool variation_inserted =
            xg_effects_[2].connection == 0 &&
            xg_effects_[2].part != 127 &&
            xg_effects_[2].part < 16 &&
            static_cast<int>(xg_effects_[2].part) == channel;
        uint32_t gain = part_gain_index(
            part, sound117, sound118, at_amp, static_cast<int>(master_volume_));
        if (drum_override != nullptr && (drum_override->mask & (1u << 6)) != 0) {
            PartState level_part = part;
            level_part.volume = drum_override->level;
            level_part.expression = 127;
            level_part.soft_pedal = 0;
            gain = part_gain_index(
                level_part, sound117, sound118, at_amp,
                static_cast<int>(master_volume_));
        }
        if (variation_inserted) {
            // sub_376C6/sub_377B6: the inserted part routes its volume and
            // expression through the variation return routing (sub_38A61)
            // and uses full level at the voice itself (part[283] = 0x80).
            PartState level_part = part;
            level_part.volume = 127;
            level_part.expression = 127;
            level_part.soft_pedal = 0;
            gain = part_gain_index(level_part, sound117, sound118, at_amp, 127);
        }
        put_u32(*voice, 76, gain);
        put_u32(*voice, 244, gain);
        uint32_t left = 64, right = 64;
        const int pan = (drum_override != nullptr && (drum_override->mask & (1u << 7)) != 0)
            ? drum_override->pan : part.pan;
        part_pan_levels(pan, elem, left, right);
        if (variation_inserted) {
            // sub_35D37: insertion removes the part pan from the voice; the
            // part pan is applied by the variation routing instead.
            part_pan_levels(64, elem, left, right);
            left = left > 64 ? left - 64 : 0;
            right = right > 64 ? right - 64 : 0;
        }
        if (legacy_drum_voice && drum_descriptor != nullptr &&
            (drum_override == nullptr ||
             (drum_override->mask & (1u << 7)) == 0)) {
            const int dp = drum_descriptor[4];
            if (dp != 0) {
                int l = kDrumPanOffset[dp & 0x7F] + kPanNibble[pan];
                int r = kDrumPanOffset[127 - (dp & 0x7F)] + kPanNibble[127 - pan];
                if (l > 15) l = 15;
                if (r > 15) r = 15;
                left = 32u * static_cast<uint32_t>(l);
                right = 32u * static_cast<uint32_t>(r);
            }
        }
        put_u32(*voice, 80, left);
        put_u32(*voice, 84, right);
        put_u32(*voice, 248, left);
        put_u32(*voice, 252, right);
        uint8_t rev_send = part.reverb_send;
        uint8_t cho_send = part.chorus_send;
        uint8_t var_send = part.variation_send;
        if (legacy_drum_voice && (drum_descriptor != nullptr || drum_override != nullptr)) {
            // Sub_36F41 scales each part send by the per-note drum setup
            // byte; defaults come from descriptor bytes 5/6/7.
            int rev_scale = drum_descriptor != nullptr ? drum_descriptor[5] : 127;
            int cho_scale = drum_descriptor != nullptr ? drum_descriptor[6] : 127;
            int var_scale = drum_descriptor != nullptr ? drum_descriptor[7] : 127;
            if (drum_override != nullptr && drum_override->mask != 0) {
                if ((drum_override->mask & (1u << 8)) != 0)
                    rev_scale = drum_override->reverb_send;
                if ((drum_override->mask & (1u << 9)) != 0)
                    cho_scale = drum_override->chorus_send;
                if ((drum_override->mask & (1u << 10)) != 0)
                    var_scale = drum_override->variation_send;
            }
            rev_send = static_cast<uint8_t>((static_cast<int>(part.reverb_send) * rev_scale) >> 7);
            cho_send = static_cast<uint8_t>((static_cast<int>(part.chorus_send) * cho_scale) >> 7);
            var_send = static_cast<uint8_t>((static_cast<int>(part.variation_send) * var_scale) >> 7);
        }
        // Variation connection 0 is insertion: only the selected part is
        // routed through slice3 (and CC94 has no effect in that mode).
        if (xg_effects_[2].connection == 0) {
            if (variation_inserted) {
                rev_send = 0;
                cho_send = 0;
                var_send = 127;
            } else {
                var_send = 0;
            }
        }
        // The inserted part's dry path moves into the variation slot; the
        // variation kernel performs the dry/wet mix (type 0 is silent).
        put_u32(*voice, 108,
                static_cast<uint32_t>(variation_inserted ? 2040u : 0u));
        put_u32(*voice, 104, static_cast<uint32_t>(kSendLevel[rev_send & 0x7Fu]) * 8u);
        // sub_36F41: the reverb send never adds the pan compensation
        // byte_4F498[element_pan]. Chorus adds it unless byte_F4543 is set
        // (chorus type MSB 0x43); variation adds it only in system mode
        // (connection == 1) when byte_F4542 is zero.
        int element_pan = 64;
        if (elem != nullptr) {
            const int code = elem[65] & 0x7F;
            if (code < 15) element_pan = kElementPanOffset[code];
        }
        const int send_pan_off = kSendPanOffset[element_pan & 0x7F];
        const bool routing43 = (xg_effects_[1].type_msb & 0x7Fu) == 0x43u;
        auto send_byte = [&](uint8_t value, bool add_pan) -> uint8_t {
            int v = static_cast<int>(kSendLevel[value & 0x7Fu]) +
                    (add_pan ? send_pan_off : 0);
            if (v > 255) v = 255;
            return static_cast<uint8_t>(v);
        };
        const bool var_add_pan =
            xg_effects_[2].connection == 1 && variation_f4542() == 0;
        put_u32(*voice, 112,
                static_cast<uint32_t>(send_byte(cho_send, !routing43)) * 8u);
        put_u32(*voice, 116,
                static_cast<uint32_t>(send_byte(var_send, var_add_pan)) * 8u);
        if ((!is_drum || ext_drum_voice) && elem != nullptr && params_.tables != nullptr) {
            const FilterEgState& fe = filter_eg_[static_cast<size_t>(voice_index)];
            const MelodicFilter filter =
                compute_melodic_filter(elem, part, note, velocity, *params_.tables,
                                       static_cast<int>(fe.level) >> 2, fe.initialized);
            put_u32(*voice, 72, filter.cutoff_field);
            put_u32(*voice, 124, filter.coefficient_bits);
            uint32_t voice_flags = get_u32(*voice, 24);
            if (filter.filter_type == 4) {
                voice_flags |= 0x4000u;
            } else {
                voice_flags &= ~0x4000u;
            }
            put_u32(*voice, 24, voice_flags);
            filter_smooth_part_cutoff_[static_cast<size_t>(voice_index)] =
                static_cast<int16_t>(filter.part_offset);
            filter_smooth_total_cutoff_[static_cast<size_t>(voice_index)] =
                static_cast<int16_t>(filter.cutoff_code);
            filter_smooth_rate_[static_cast<size_t>(voice_index)] = 127;
            filter_smooth_counter_[static_cast<size_t>(voice_index)] =
                static_cast<int8_t>(-63);
        }
        const int peg_cents =
            legacy_drum_voice ? 0
                              : static_cast<int>(pitch_eg_[static_cast<size_t>(voice_index)].level) >> 2;
        // Driver sub_36971: v5 = byte_50D18[elem[15]] * (target - source).
        // Descending portamento keeps the source key's sample/pitch base and
        // glides by v5; ascending uses the target base and starts at -v5.
        // Native stores a fixed final base plus an offset that always glides
        // to zero, so bake the negative descending shift into the base and
        // start at -v5. CC5=0 snaps to the final base.
        int porta_shift = 0;
        int porta_offset = 0;
        if (portamento_key_active && elem != nullptr) {
            static constexpr int kDriverKeyScale[16] = {
                100, 50, 20, 10, 5, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7};
            const int scale_index = static_cast<int>(elem[15]);
            const int pct = scale_index < 16
                ? kDriverKeyScale[scale_index & 15] : 0;
            porta_shift = pct * (note - porta_source);
            if (porta_shift < -32767) porta_shift = -32767;
            if (porta_shift > 32767) porta_shift = 32767;
            if (porta_shift < 0) pitch_cents += porta_shift;
            if (part.portamento_time > 0) porta_offset = -porta_shift;
        }
        int total_pitch_cents = pitch_cents + peg_cents + part_pitch_offset_cents(part) +
                                static_cast<int>(part.note_shift) * 100 +
                                master_pitch_offset_cents();
        if (note >= 0 && note < 128) {
            total_pitch_cents += static_cast<int>(
                part.scale_tuning[static_cast<size_t>(note % 12)]);
        }
        total_pitch_cents += part_aftertouch_pitch_cents(part, note);
        const int start_pitch_cents = total_pitch_cents + porta_offset;
        // The driver sets voice flag bit 31 when chorus/variation sends are
        // active; the renderer only emits slices 2/3 for those voices.
        {
            uint32_t vf = get_u32(*voice, 24);
            if (cho_send != 0 || var_send != 0) vf |= 0x80000000u;
            else vf &= ~0x80000000u;
            put_u32(*voice, 24, vf);
        }
        const uint16_t pitch_word = pitch_word_from_cents(start_pitch_cents);
        put_u32(*voice, 340, pitch_word);
        put_u32(*voice, 60, pitch_rate_from_word(pitch_word, params_.rate_hz));
        refresh_pitch_lfo(*voice, params_.rate_hz);
        sync_lfo_gate(*voice);
        params_.pending_frames[static_cast<size_t>(voice_index)] = params_.pending_initial;
        int alt_group = 0;
        if (is_drum) {
            if (drum_override != nullptr && (drum_override->mask & (1u << 13)) != 0) {
                alt_group = drum_override->alt_group;
            } else if (drum_descriptor != nullptr) {
                alt_group = drum_descriptor[3];
            }
            if (alt_group > 0) {
                for (int i = 0; i < 512; ++i) {
                    if (i == voice_index) continue;
                    if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
                         (1u << (i & 31))) == 0) continue;
                    if (voice_is_drum_[static_cast<size_t>(i)] != 0 &&
                        voice_channel_[static_cast<size_t>(i)] == channel &&
                        voice_alt_group_[static_cast<size_t>(i)] == alt_group) {
                        // Alt Group is an exclusive hard stop (hi-hat open/
                        // closed/pedal choke), including external drum voices
                        // such as the VampireXG analog kit.
                        deactivate_index(i);
                    }
                }
            }
        }
        start_voice(params_, voice_index);
        if (is_drum && drum_zero_start) {
            // Negative attack path starts the one-shot drum envelope at zero;
            // positive CC73 paths seed field64 from field332 (0x07f80000).
            put_u32(*voice, 64, 0u);
        }
        if ((!is_drum || ext_drum_voice) && elem != nullptr && params_.tables != nullptr) {
            int sound106 = (16 * (static_cast<int>(elem[66]) - 64) *
                            (note - static_cast<int>(elem[67]))) / 256;
            const int cc75_delta = static_cast<int>(part.decay_time) - 64;
            const int adjust = cc75_delta > 0
                ? (112 * cc75_delta) >> 8 : cc75_delta >> 2;
            int level = static_cast<int>(elem[71]) + sound106 - adjust;
            if (level < 0) level = 0;
            if (level > 63) level = 63;
            voice_delayed_decay_rate_[static_cast<size_t>(voice_index)] =
                static_cast<uint8_t>(2 * level);
            voice_delayed_decay_target_[static_cast<size_t>(voice_index)] =
                static_cast<uint8_t>(-2 * (static_cast<int>(elem[74]) + 1));
            // sub_327C3/sub_35758: once the initial stage-1 amplitude
            // envelope reaches its element-73 target, the work item applies
            // the delayed element-74 target and element-71 rate.
            voice_delayed_decay_pending_[static_cast<size_t>(voice_index)] = 1;
        } else if (legacy_drum_voice) {
            // sub_3BD70/sub_3C52C: drum work items start with target 4
            // (0x00200000); after it is reached the delayed phase applies
            // target -1 (0x07F80000, silent), with the rate from descriptor
            // byte 15 via sub_3C272 (including the CC75 decay offset).
            const int descriptor_level =
                drum_delayed_decay_level(drum_descriptor);
            const int cc75_delta = static_cast<int>(part.decay_time) - 64;
            const int adjust = cc75_delta > 0
                ? (112 * cc75_delta) >> 8 : cc75_delta >> 2;
            int level = descriptor_level - adjust;
            if (level < 0) level = 0;
            if (level > 63) level = 63;
            voice_delayed_decay_rate_[static_cast<size_t>(voice_index)] =
                static_cast<uint8_t>(2 * level);
            voice_delayed_decay_target_[static_cast<size_t>(voice_index)] = 255;
            voice_delayed_decay_pending_[static_cast<size_t>(voice_index)] = 1;
        } else {
            voice_delayed_decay_pending_[static_cast<size_t>(voice_index)] = 0;
        }
        voice_release_base_[static_cast<size_t>(voice_index)] =
            legacy_drum_voice ? static_cast<uint8_t>(drum_release_base)
                    : (elem != nullptr ? elem[72] : 0);
        if (legacy_drum_voice) {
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
        voice_element_[static_cast<size_t>(voice_index)] = elem;
        voice_drum_desc_[static_cast<size_t>(voice_index)] = drum_descriptor;
        voice_alt_group_[static_cast<size_t>(voice_index)] = static_cast<uint8_t>(alt_group);
        voice_instance_[static_cast<size_t>(voice_index)] = note_instance;
        voice_velocity_[static_cast<size_t>(voice_index)] = static_cast<uint8_t>(velocity & 0x7F);
        voice_lfo_phase_[static_cast<size_t>(voice_index)] = 0.0f;
        voice_sound117_[static_cast<size_t>(voice_index)] = static_cast<uint8_t>(sound117);
        voice_sound118_[static_cast<size_t>(voice_index)] = static_cast<uint8_t>(sound118);
        voice_priority_byte_[static_cast<size_t>(voice_index)] =
            static_cast<uint8_t>(-1 - 2 * sound118);
        voice_held_[static_cast<size_t>(voice_index)] = 1;
        voice_mark_[static_cast<size_t>(voice_index)] = 0;
        attach_voice_to_part(voice_index, channel);
        voice_is_drum_[static_cast<size_t>(voice_index)] = is_drum ? 1 : 0;
        voice_ext_drum_[static_cast<size_t>(voice_index)] = ext_drum_voice ? 1 : 0;
        voice_porta_offset_cents_[static_cast<size_t>(voice_index)] =
            static_cast<int16_t>(porta_offset);
        voice_porta_accum_[static_cast<size_t>(voice_index)] = 0;
        voice_porta_active_[static_cast<size_t>(voice_index)] =
            porta_offset != 0 ? 1 : 0;
        voice_lfo_phase_[static_cast<size_t>(voice_index)] = 0.0f;
        voice_attack_time_[static_cast<size_t>(voice_index)] = part.attack_time;
        voice_decay_time_[static_cast<size_t>(voice_index)] = part.decay_time;
        if (!lag_free_controllers_) {
            apply_voice_lfo_update(voice_index, channel, 0.0f);
        }
        if (note >= 0 && note < 128) {
            part_last_note_[static_cast<size_t>(channel)] = static_cast<int8_t>(note);
        }
        return true;
    };

    // Driver sub_3C901 allocates every layer slot before any voice setup,
    // stealing whole note chains when the pool has fewer free slots than
    // the new note needs. Layers of one note are linked into a cyclic chain
    // (voice+128 count / voice+130 next) for whole-note stealing.
    std::array<int, 2> allocated_slots{{-1, -1}};
    if (!allocate_note_voice_slots(channel, element_count, &allocated_slots)) {
        return false;
    }
    for (int i = 0; i < element_count; ++i) {
        const int slot = allocated_slots[static_cast<size_t>(i)];
        voice_chain_count_[static_cast<size_t>(slot)] =
            static_cast<uint8_t>(element_count);
        voice_chain_next_[static_cast<size_t>(slot)] = static_cast<int16_t>(
            allocated_slots[static_cast<size_t>((i + 1) % element_count)]);
    }
    bool started = false;
    for (int i = 0; i < element_count; ++i) {
        const int slot = allocated_slots[static_cast<size_t>(i)];
        if (spawn_voice(elements[static_cast<size_t>(i)],
                        records[static_cast<size_t>(i)], slot)) {
            started = true;
        } else {
            const bool active =
                (params_.active_mask[static_cast<size_t>(slot >> 5)] &
                 (1u << (slot & 31))) != 0;
            if (active) {
                deactivate_index(slot);
            } else {
                voice_chain_count_[static_cast<size_t>(slot)] = 0;
                voice_chain_next_[static_cast<size_t>(slot)] = -1;
                push_voice_pool_slot(slot);
            }
        }
    }
    return started;
}

void NativeEngine::note_off(int midi_channel, int note) {
    if (midi_channel < 0 || midi_channel >= 16) return;
    for (int ch : resolve_parts(midi_channel)) note_off_part(ch, note);
}

void NativeEngine::note_off_part(int channel, int note) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    const PartState& part = parts_[static_cast<size_t>(channel)];
    if (part.xg_raw[0x35] == 0) return;
    const bool broken_mono_porta =
        part.part_mode == 0 && part.mono_poly == 0 &&
        part.portamento != 0 && !fix_broken_legato_porta_;
    const bool mono_effective =
        part.part_mode == 0 && part.mono_poly == 0 && !broken_mono_porta;
    const bool mono_retune_fix =
        fix_broken_legato_porta_ && part.portamento != 0;
    bool mono_resume_current = false;
    int mono_resume_note = -1;
    int mono_resume_velocity = 0;
    if (mono_effective) {
        auto& notes = mono_notes_[static_cast<size_t>(channel)];
        auto& vels = mono_notes_vel_[static_cast<size_t>(channel)];
        uint8_t& count = mono_note_count_[static_cast<size_t>(channel)];
        for (uint8_t k = 0; k < count; ++k) {
            if (notes[static_cast<size_t>(k)] == static_cast<uint8_t>(note)) {
                for (uint8_t j = k; j + 1 < count; ++j) {
                    notes[static_cast<size_t>(j)] = notes[static_cast<size_t>(j + 1)];
                    vels[static_cast<size_t>(j)] = vels[static_cast<size_t>(j + 1)];
                }
                --count;
                break;
            }
        }
        if (part_last_note_[static_cast<size_t>(channel)] == note &&
            count > 0) {
            mono_resume_current = true;
            for (uint8_t k = 0; k < count; ++k) {
                const int candidate = static_cast<int>(notes[static_cast<size_t>(k)]);
                if (candidate > mono_resume_note) {
                    mono_resume_note = candidate;
                }
            }
            // Original sub_3A263 restores with part+219, the most recent
            // note-on velocity, rather than the velocity saved for the
            // restored key.
            mono_resume_velocity =
                static_cast<int>(part_last_velocity_[static_cast<size_t>(channel)]);
        }
    }
    // A Note Off releases the oldest active note instance for this key;
    // repeated same-key retriggers leave newer instances sounding, as the
    // driver does (verified with two-overlap / one-Note-Off probes).
    uint32_t oldest_instance = 0;
    bool have_instance = false;
    for (int i = 0; i < 512; ++i) {
        if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
             (1u << (i & 31))) == 0) continue;
        if (voice_note_[static_cast<size_t>(i)] != note ||
            voice_channel_[static_cast<size_t>(i)] != channel) {
            continue;
        }
        const uint32_t id = voice_instance_[static_cast<size_t>(i)];
        if (!have_instance || id < oldest_instance) {
            have_instance = true;
            oldest_instance = id;
        }
    }
    if (mono_retune_fix && mono_resume_current &&
        mono_resume_note >= 0) {
        bool retuned = false;
        for (int i = 0; i < 512; ++i) {
            if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
                 (1u << (i & 31))) == 0) continue;
            if (voice_channel_[static_cast<size_t>(i)] != channel) continue;
            if (voice_note_[static_cast<size_t>(i)] != note) continue;
            retune_mono_voice(i, channel, mono_resume_note,
                              mono_resume_velocity);
            retuned = true;
        }
        if (retuned) {
            part_last_note_[static_cast<size_t>(channel)] =
                static_cast<int8_t>(mono_resume_note);
            return;
        }
    }
    if (!have_instance) {
        if (mono_resume_current && mono_resume_note >= 0 && mono_resume_velocity > 0) {
            mono_retriggering_ = true;
            note_on_part(channel, mono_resume_note, mono_resume_velocity,
                         part.bank_msb, part.bank_lsb, part.program);
            mono_retriggering_ = false;
            if (!mono_retune_fix) {
                part_last_pressed_note_[static_cast<size_t>(channel)] =
                    static_cast<int8_t>(mono_resume_note);
            }
        }
        return;
    }
    for (int i = 0; i < 512; ++i) {
        if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
             (1u << (i & 31))) == 0) continue;
        if (voice_note_[static_cast<size_t>(i)] != note ||
            voice_channel_[static_cast<size_t>(i)] != channel ||
            voice_instance_[static_cast<size_t>(i)] != oldest_instance) {
            continue;
        }
        if (voice_is_drum_[static_cast<size_t>(i)] != 0) {
            // Driver sub_3A883 copies drum descriptor byte 9 into the voice
            // receive-Note-Off flag. Most one-shot percussion descriptors
            // clear it and ignore Note Off (e.g. Analog Kit note 61); notes
            // with byte 9 set (e.g. note 28, roll/whistle voices) release on
            // Note Off. An explicit drum-setup Rcv Note Off override wins.
            const uint8_t* desc = voice_drum_desc_[static_cast<size_t>(i)];
            bool receives_note_off = desc != nullptr && desc[9] != 0;
            if (note >= 0 && note < 128) {
                const DrumSetupOverride* d = drum_setup_for(channel, note);
                if (d != nullptr && (d->mask & (1u << 11)) != 0) {
                    receives_note_off = d->rcv_note_off != 0;
                }
            }
            if (!receives_note_off) {
                // Reference sub_3A818 leaves both the note field (voice+126)
                // and held flag (voice+8) set; the voice is protected by the
                // part reserve until its envelope retires the slot.
                continue;
            }
        }
        voice_held_[static_cast<size_t>(i)] = 0;
        voice_note_[static_cast<size_t>(i)] = -1;
        const bool sustain = part.sustain != 0;
        const bool sostenuto =
            part.sostenuto != 0 && voice_sostenuto_captured_[static_cast<size_t>(i)] != 0;
        if (sustain || sostenuto) {
            voice_pending_release_[static_cast<size_t>(i)] = 1;
            voice_held_sustain_[static_cast<size_t>(i)] = sustain ? 1 : 0;
            voice_held_sostenuto_[static_cast<size_t>(i)] = sostenuto ? 1 : 0;
        } else {
            // Mono Note Off follows the normal amplitude-envelope release
            // phase instead of cutting the last mono voice immediately.
            release_voice(i, channel);
        }
    }
    if (mono_resume_current && mono_resume_note >= 0 && mono_resume_velocity > 0) {
        mono_retriggering_ = true;
        note_on_part(channel, mono_resume_note, mono_resume_velocity,
                     part.bank_msb, part.bank_lsb, part.program);
        mono_retriggering_ = false;
        if (!mono_retune_fix) {
            part_last_pressed_note_[static_cast<size_t>(channel)] =
                static_cast<int8_t>(mono_resume_note);
        }
    }
}

bool NativeEngine::render_block(int frames, int16_t* pcm, int ratio,
                                int master_l, int master_r,
                                RenderEventCallback callback,
                                void* callback_context,
                                const PluginBus* plugin_bus) {
    if (frames <= 0 || pcm == nullptr) {
        return true;
    }
    if (temp_.size() < static_cast<size_t>(frames) * 2) {
        temp_.resize(static_cast<size_t>(frames) * 2);
    }
    if (active_sensing_seen_ && output_rate_hz_ > 0) {
        const uint64_t timeout = static_cast<uint64_t>(output_rate_hz_) * 3 / 10;
        if (render_frame_ > active_sensing_frame_ + timeout) {
            all_notes_off();
            active_sensing_seen_ = false;
        }
    }
    render_frame_ += static_cast<uint64_t>(frames);
    (void)ratio;
    const int mix_ratio = output_rate_hz_ == 44100 ? 3 : 4;
    const int output_ratio = mix_ratio;
    const int ml = master_l;
    const int mr = master_r;

    auto prepare_effect_control = [&]() {
        // Ported driver kernels receive XG variation control depths through
        // the driver's parameter update path (advance_variation_control ->
        // sub_38F80/sub_3F0AC), not as a wet-drive gain. Only the non-driver
        // simple fallback uses the legacy normalized control scalar.
        if (variation_simple_selected_) {
            float control_sum = 0.0f;
            const XgEffectState& var_fx = xg_effects_[2];
            for (int ch = 0; ch < 16; ++ch) {
                if (var_fx.connection == 0 && var_fx.part != 127 &&
                    static_cast<int>(var_fx.part) != ch) {
                    continue;
                }
                const PartState& p = parts_[static_cast<size_t>(ch)];
                const float vals[5] = {
                    static_cast<float>(p.modulation) / 127.0f,
                    (static_cast<float>(p.pitch_bend) - 8192.0f) / 8192.0f,
                    static_cast<float>(p.channel_pressure) / 127.0f,
                    static_cast<float>(p.ac_value[0]) / 127.0f,
                    static_cast<float>(p.ac_value[1]) / 127.0f,
                };
                for (int i = 0; i < 5; ++i) {
                    control_sum +=
                        (static_cast<float>(
                             var_fx.control_depth[static_cast<size_t>(i)]) /
                         64.0f) *
                        vals[i];
                }
            }
            var_simple_.control[0] =
                std::max(-1.0f, std::min(1.0f, control_sum));
        }
        var_simple_.sample_rate = params_.rate_hz > 0
            ? params_.rate_hz : output_rate_hz_;
        effects_.slice3_l = variation_send_l_;
        effects_.slice3_r = variation_send_r_;
    };

    auto process_delayed_decay = [&]() {
        for (int i = 0; i < 512; ++i) {
            if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
                 (1u << (i & 31))) == 0) continue;
            VoiceParamState* voice = params_.voices[static_cast<size_t>(i)];
            if (voice == nullptr) continue;
            if (voice_delayed_decay_pending_[static_cast<size_t>(i)] == 0) continue;
            if (params_.tables == nullptr) {
                voice_delayed_decay_pending_[static_cast<size_t>(i)] = 0;
                continue;
            }
            const uint32_t stage = get_u32(*voice, 272);
            const uint32_t current = get_u32(*voice, 64);
            const uint32_t target = get_u32(*voice, 264);
            const bool released = (get_u32(*voice, 24) & 0x20u) != 0;
            if (released) {
                voice_delayed_decay_pending_[static_cast<size_t>(i)] = 0;
            } else if (stage == 1u && current == target) {
                // Driver work items see a reached target on the following
                // 432/448 drain before applying the delayed stage.
                if (voice_delayed_decay_pending_[static_cast<size_t>(i)] == 1) {
                    voice_delayed_decay_pending_[static_cast<size_t>(i)] = 2;
                } else {
                    const uint8_t rate_byte =
                        voice_delayed_decay_rate_[static_cast<size_t>(i)] & 0x7Fu;
                    put_u32(*voice, 292,
                            static_cast<uint32_t>(params_.pitch_scale *
                                static_cast<int32_t>(params_.tables->table47cc0[rate_byte])));
                    put_u32(*voice, 280,
                            static_cast<uint32_t>(
                                voice_delayed_decay_target_[static_cast<size_t>(i)]) << 19);
                    put_u32(*voice, 264, get_u32(*voice, 280));
                    put_u32(*voice, 268, get_u32(*voice, 292));
                    if (voice_drum_[static_cast<size_t>(i)] != 0) {
                        // Legacy descriptor drums move to their final silent
                        // stage; ext drum voices follow the melodic delayed
                        // decay target from their pre-voice element instead.
                        put_u32(*voice, 272, 2u);
                    }
                    voice_delayed_decay_pending_[static_cast<size_t>(i)] = 0;
                }
            }
        }
    };

    auto prepare_voice_state = [&](int chunk_frames) {
        const float block_seconds = output_rate_hz_ > 0
            ? static_cast<float>(chunk_frames) /
                  static_cast<float>(output_rate_hz_) : 0.0f;
        // Apply the driver-tick portamento offset after the EG-tick refresh;
        // otherwise the per-tick voice pitch refresh overwrites the pitch.
        for (int i = 0; i < 512; ++i) {
            if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
                 (1u << (i & 31))) == 0) continue;
            const int ch = voice_channel_[static_cast<size_t>(i)];
            if (ch < 0 || ch >= 16) continue;
            VoiceParamState* voice = params_.voices[static_cast<size_t>(i)];
            if (voice == nullptr) continue;
            const PartState& part = parts_[static_cast<size_t>(ch)];
            const int porta_note_i = voice_note_[static_cast<size_t>(i)];
            const int base = static_cast<int>(voice_base_pitch_cents_[static_cast<size_t>(i)]) +
                       (static_cast<int>(pitch_eg_[static_cast<size_t>(i)].level) >> 2) +
                       part_pitch_offset_cents(part) +
                       static_cast<int>(part.note_shift) * 100 +
                       master_pitch_offset_cents() +
                       ((porta_note_i >= 0 && porta_note_i < 128)
                            ? static_cast<int>(part.scale_tuning[
                                  static_cast<size_t>(porta_note_i % 12)])
                            : 0) +
                       part_aftertouch_pitch_cents(part, porta_note_i);
            const int total =
                base + static_cast<int>(voice_porta_offset_cents_[static_cast<size_t>(i)]);
            const uint16_t word = pitch_word_from_cents(total);
            put_u32(*voice, 340, word);
            put_u32(*voice, 60, pitch_rate_from_word(word, params_.rate_hz));
            const float elapsed =
                voice_lfo_phase_[static_cast<size_t>(i)] + block_seconds;
            voice_lfo_phase_[static_cast<size_t>(i)] = elapsed;
            if (lag_free_controllers_) {
                apply_voice_lfo_update(i, ch, elapsed);
            }
            refresh_pitch_lfo(*voice, params_.rate_hz);
            sync_lfo_gate(*voice);
        }
    };

    auto post_render_maintenance = [&]() {
        for (int i = 0; i < 512; ++i) {
            if ((params_.active_mask[static_cast<size_t>(i >> 5)] &
                 (1u << (i & 31))) == 0) continue;
            VoiceParamState* voice = params_.voices[static_cast<size_t>(i)];
            if (voice == nullptr) continue;
            // sub_327C3/sub_357C5: refresh the driver voice+114 steal
            // priority byte from the work-item envelope diagnostics. v2 is
            // the diagnostics[group*256 + (slot%32)|0x40] byte
            // (update_voice_diagnostics out[64]): completed-stage bit 0x40,
            // active-stage bit 0x80, and field120>>5 amplitude attenuation.
            {
                const uint32_t stage = get_u32(*voice, 272);
                const int stage_target_off =
                    4 * (static_cast<int>(stage) + 69);
                const bool stage_done =
                    stage_target_off >= 0 && stage_target_off <= 360 &&
                    get_u32(*voice, 64) == get_u32(*voice, stage_target_off);
                const uint8_t query = static_cast<uint8_t>(
                    (stage_done ? 0x40u : 0u) |
                    (stage == 0 ? 0u : 0x80u) |
                    ((get_u32(*voice, 120) >> 5) & 0x3Fu));
                int priority = static_cast<int>(~static_cast<int>(4 * query)) & 0xFC;
                if ((query & 0x80u) != 0) {
                    int attenuation = 2 * static_cast<int>(voice_sound118_[static_cast<size_t>(i)]);
                    if (attenuation > 0xC0) attenuation = 0xC0;
                    priority = priority >= attenuation
                        ? priority - attenuation : 0;
                }
                voice_priority_byte_[static_cast<size_t>(i)] =
                    static_cast<uint8_t>(std::clamp(priority, 0, 255));
            }
            // sub_17A14: once the EG enters the near-silent region
            // (field64 > 0x05FF0000) while still short of its current stage
            // target, the driver steals the voice into the spare/work list so
            // the active slot is immediately reusable. Without this, voices
            // with high sustain targets accumulate until the pool fills.
            const uint32_t stage = get_u32(*voice, 272);
            if (stage < 2u) {
                const uint32_t current = get_u32(*voice, 64);
                const uint32_t stage_target =
                    get_u32(*voice, static_cast<int>(276u + 4u * stage));
                if (current < stage_target && current > 0x05FF0000u) {
                    retire_voice_slot(i, true);
                    continue;
                }
            }
            if (get_u32(*voice, 24) & 0x20000u) {
                deactivate_index(i);
            }
        }
    };

    auto render_chunk = [&](int chunk_frames) -> bool {
        prepare_effect_control();
        prepare_voice_state(chunk_frames);
        VoiceRenderEnv block_env = env_;
        block_env.fast_midi = fast_midi_mode_;
        const bool silent_chunk = render_engine_block(
            params_, block_env, chunk_frames, ring_.data(), ring_states_,
            out_state_, temp_.data(), pcm,
            mix_ratio, output_ratio, ml, mr, &effects_, &effect_state_,
            callback, callback_context,
            (mode2_ready_ && mode2_effects_enabled_) ? &mode2_chain_ : nullptr,
            plugin_bus);
        post_render_maintenance();
        return silent_chunk;
    };

    if (!lag_free_controllers_) {
        advance_controller_scheduler_frames(frames);
    }
    advance_mode2_smoothing(frames);
    bool eg_tick = false;
    while (eg_frames_until_tick_ <= 0) {
        advance_eg_tick();
        eg_tick = true;
    }
    if (eg_tick) process_delayed_decay();
    const bool silent = render_chunk(frames);
    eg_frames_until_tick_ -= frames;
    return silent;
}

}  // namespace sxg
