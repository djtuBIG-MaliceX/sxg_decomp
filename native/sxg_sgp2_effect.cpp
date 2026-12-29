#include "sxg_sgp2_effect.hpp"

#include "sxg_sgp2_effect_data.hpp"
#include "sxg_sgp2_effect_tables.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace sxg::sgp2 {
namespace ed = effectdata;

namespace {

// Small parameter ID arrays from the helper .rdata block.
constexpr uint8_t kIdsA0[12] = {91, 90, 89, 94, 93, 92,
                                100, 99, 98, 103, 102, 101};
constexpr uint8_t kIdsB90[16] = {31, 12, 0, 4, 33, 28, 1, 5,
                                 34, 30, 2, 6, 35, 32, 3, 7};
constexpr uint8_t kIdsB92[2] = {0, 4};
constexpr uint8_t kIdsB96[2] = {1, 5};
constexpr uint8_t kIdsB9A[2] = {2, 6};
constexpr uint8_t kIdsB9E[2] = {3, 7};
constexpr uint8_t kIdsB91[3] = {12, 0, 4};
constexpr uint8_t kIdsB95[3] = {28, 1, 5};
constexpr uint8_t kIdsB99[3] = {30, 2, 6};
constexpr uint8_t kIdsB9D[3] = {32, 3, 7};
constexpr uint8_t kIdsA3[3] = {94, 93, 92};
constexpr uint8_t kIdsA6[3] = {100, 99, 98};
constexpr uint8_t kIdsA9[3] = {103, 102, 101};
constexpr uint8_t kIdsB5[2] = {8, 63};
constexpr uint8_t kIdsChorusB[8] = {0, 4, 1, 5, 2, 6, 3, 7};
constexpr uint8_t kIds973AC[8] = {16, 11, 21, 13, 24, 18, 29, 23};
constexpr uint8_t kReverbFilterAIds[16] = {
    44, 43, 42, 41, 59, 58, 57, 56,
    72, 71, 70, 69, 84, 83, 82, 81};
constexpr uint8_t kIds973B3[1] = {23};
constexpr uint8_t kIds973B8[10] = {27, 32, 28, 29, 30, 31, 33, 34, 35, 36};
constexpr uint8_t kIds973C2[1] = {51};
constexpr uint8_t kIdsF450Rev1[3] = {46, 45, 47};
constexpr uint8_t kIdsF450Rev0[3] = {49, 48, 50};
constexpr uint8_t kIdsF450ChA1[3] = {74, 73, 75};
constexpr uint8_t kIdsF450ChA2[3] = {61, 60, 62};
constexpr uint8_t kIdsF450ChB1[3] = {77, 76, 78};
constexpr uint8_t kIdsF450ChB2[3] = {64, 63, 65};
constexpr uint8_t kIdsChorusAux1[3] = {26, 40, 55};
constexpr uint8_t kIdsChorusAux2[2] = {26, 40};
constexpr uint8_t kIdsChorusAux3[1] = {55};
constexpr uint8_t kIdsChorusA79[2] = {79, 66};
constexpr uint8_t kIdsChorusA80[1] = {80};
constexpr uint8_t kIdsChorusB9[9] = {9, 10, 19, 20, 22, 14, 15, 25, 26};
constexpr uint8_t kIdsChorusB22[3] = {22, 14, 15};
constexpr uint8_t kIdsChorusB9_10[2] = {9, 10};
constexpr uint8_t kIdsChorusA9[1] = {9};
constexpr uint8_t kIdsChorusA37[1] = {37};
constexpr uint8_t kIdsRoute3[3] = {11, 87, 188};
constexpr uint8_t kIdsRoutePair[6] = {11, 87, 188, 12, 88, 189};

float read_f32(const uint8_t* p, int off) {
    float v = 0.0f;
    std::memcpy(&v, p + off, sizeof(v));
    return v;
}
void write_f32(uint8_t* p, int off, float v) {
    std::memcpy(p + off, &v, sizeof(v));
}
int read_i32(const uint8_t* p, int off) {
    int v = 0;
    std::memcpy(&v, p + off, sizeof(v));
    return v;
}
void write_i32(uint8_t* p, int off, int v) {
    std::memcpy(p + off, &v, sizeof(v));
}

int sign_extend_10(int value) {
    value &= 0x3FF;
    if (value > 0x200) value |= ~0x3FF;
    return value;
}

int rate_from_type(uint8_t msb, uint8_t lsb, bool chorus) {
    if (chorus) {
        if (msb >= 0x41 && msb <= 0x43 && lsb < 10) {
            return kSgp2Effect2TypeMap[10 * (msb - 0x41) + lsb];
        }
        return 0;
    }
    if (lsb >= 10) return 0;
    if (msb == 18) return 0;
    if (msb < 16) {
        if (msb <= 4) return kSgp2Effect1TypeMap[10 * msb + lsb];
        return 0;
    }
    if (msb < 20) {
        return kSgp2Effect1TypeMapHigh[10 * (msb - 16) + lsb];
    }
    return 0;
}

}  // namespace

float Sgp2Effect::pf(int byte_offset) const {
    return read_f32(P_.data(), byte_offset);
}
void Sgp2Effect::set_pf(int byte_offset, float value) {
    write_f32(P_.data(), byte_offset, value);
}
int Sgp2Effect::pi(int byte_offset) const {
    return read_i32(P_.data(), byte_offset);
}
void Sgp2Effect::set_pi(int byte_offset, int value) {
    write_i32(P_.data(), byte_offset, value);
}

Sgp2Effect::Sgp2Effect(int sample_rate) : sample_rate_(sample_rate) {
    // Renderer sample-rate setup (sub_10038490).
    r_sample_rate_v2_ = static_cast<float>(sample_rate) / 44100.0f;
    r_rate_v3_ = sample_rate <= 44100 ? 1.0f : r_sample_rate_v2_;
    r_inv_v2_ = 1.0f / r_sample_rate_v2_;
    r_v2_2048_ = r_sample_rate_v2_ * 2048.0f;
    double base = 0.984375;
    switch (sample_rate) {
        case 44100: base = 0.984375; break;
        case 48000: base = 0.986328125; break;
        case 88200: base = 0.98046875; break;
        case 96000: base = 0.994140625; break;
        case 22050: base = 0.9375; break;
        case 11025: base = 0.96875; break;
        default: base = 0.984375; break;
    }
    double smooth = 1.0;
    for (int i = 0; i < 64; ++i) smooth *= base;
    r_smooth_ = static_cast<float>(smooth);
    // sub_10046F00: P[0] = {0,1,1,1}.
    set_pf(0, 0.0f);
    set_pf(4, 1.0f);
    set_pf(8, 1.0f);
    set_pf(12, 1.0f);
    reverb_ring_.assign(kRingReverbFloats, 0.0f);
    chorus_ring_.assign(kRingChorusFloats, 0.0f);
    reset_audio_state();
}

void Sgp2Effect::reset_audio_state() {
    if (reverb_ring_.size() != static_cast<size_t>(kRingReverbFloats))
        reverb_ring_.assign(kRingReverbFloats, 0.0f);
    else
        std::fill(reverb_ring_.begin(), reverb_ring_.end(), 0.0f);
    if (chorus_ring_.size() != static_cast<size_t>(kRingChorusFloats))
        chorus_ring_.assign(kRingChorusFloats, 0.0f);
    else
        std::fill(chorus_ring_.begin(), chorus_ring_.end(), 0.0f);
    r_rev_cursor_ = 0;
    r_chor_cursor_ = 0;
    r_rev_pf_x_ = r_rev_pf_y1_ = r_rev_pf_y2_ = 0.0f;
    for (float& h : r_rev_hist_) h = 0.0f;
    for (int c = 0; c < 2; ++c) {
        r_chor_pf_x_[c] = r_chor_pf_y1_[c] = r_chor_pf_y2_[c] = 0.0f;
    }
    r_chor_phase_ = 0;
    reverb_return_gain_ = 0.0;
    chorus_return_gain_ = 0.0;
    reverb_gate_latched_ = false;
    reverb_mix_latched_ = false;
    reverb_quiet_counter_ = 0;
    chorus_gate_latched_ = false;
    chorus_mix_latched_ = false;
    chorus_quiet_counter_ = 0;
}

int Sgp2Effect::f300(int value) const {
    switch (sample_rate_) {
        case 11025: return (18063 * value) >> 14;
        case 22050: return (18063 * value) >> 13;
        case 33075: return (54189 * value) >> 14;
        default: return (18063 * value) >> 12;
    }
}
int Sgp2Effect::f380(int value) const {
    switch (sample_rate_) {
        case 11025: return (28901 * value) >> 18;
        case 22050: return (28901 * value) >> 17;
        case 33075: return (86703 * value) >> 18;
        default: return (28901 * value) >> 16;
    }
}
int Sgp2Effect::f400(int value) const {
    int c = static_cast<int>(ed::kFilterC[algo_chorus_ % 24]);
    return (value * c) >> 6;
}

void Sgp2Effect::f450(int mode, int value, int q_index, const uint8_t* ids) {
    // First parameter a4 in the reference is the index into the
    // sample-rate-specific frequency table (helper B word passed by caller).
    const float* freq_table = ed::kFilterFreq;
    switch (sample_rate_) {
        case 11025: freq_table = ed::kFilterFreq11025; break;
        case 22050: freq_table = ed::kFilterFreq22050; break;
        case 33075: freq_table = ed::kFilterFreq33075; break;
        case 48000: freq_table = ed::kFilterFreq48000; break;
        case 96000: freq_table = ed::kFilterFreq96000; break;
        default: freq_table = ed::kFilterFreq; break;
    }
    float f = freq_table[std::clamp(value, 0, 61)];
    float v107 = 0.0f, v11 = 0.0f, v84 = 0.0f;
    if (mode == 0) {
        const float qv = ed::kFilterQ[std::clamp(q_index, 0, 127)];
        float denom = f + 1.0f;
        v107 = qv * f / denom;
        v11 = v107;
        v84 = (1.0f - f) / denom;
    } else if (mode == 1) {
        const float qv = ed::kFilterQ[std::clamp(q_index, 0, 127)];
        float denom = f + 1.0f;
        float x = qv / denom;
        v107 = x;
        v11 = -x;
        v84 = (1.0f - f) / denom;
    } else if (mode == 3) {
        float v15 = 1.0f, v94 = 1.0f;
        if (q_index < 64) {
            v94 = ed::kFilterQBelow[std::clamp(64 - q_index, 0, 64)];
        } else {
            v15 = ed::kFilterQ[std::clamp(q_index, 0, 127)];
        }
        float denom = v94 + f;
        v107 = (f + v15) / denom;
        v11 = (f - v15) / denom;
        v84 = (v94 - f) / denom;
    } else if (mode == 18 || mode == 19) {
        // v93 = a, v14 = b in sub_1003F450: below 64 uses f*Qbelow,
        // 64+ uses f and f*Q.
        float a = f, b = f;
        if (q_index < 64) {
            a = f * ed::kFilterQBelow[std::clamp(64 - q_index, 0, 64)];
        } else {
            b = f * ed::kFilterQ[std::clamp(q_index, 0, 127)];
        }
        float denom = a + 1.0f;
        v107 = (b + 1.0f) / denom;
        v11 = (b - 1.0f) / denom;
        v84 = (1.0f - a) / denom;
        if (mode == 18 || mode == 19) {
            v107 *= 1.4142f;
            v11 *= 1.4142f;
        }
    }
    float s1 = v107 * 128.0f;
    float s2 = v11 * 128.0f;
    float s3 = v84 * 512.0f;
    auto round_half_away = [](float x) -> int {
        return static_cast<int>(x >= 0.0f ? x + 0.5f : x - 0.5f);
    };
    int i1 = round_half_away(s1);
    int i2 = round_half_away(s2);
    int i3 = round_half_away(s3);
    float r1 = static_cast<float>(i1) - s1;
    float r2 = static_cast<float>(i2) - s2;
    float sum = r2 + r1;
    if (sum >= -0.5f) {
        if (sum > 0.5f) {
            if (r1 <= r2) --i2; else --i1;
        }
    } else {
        if (r1 > r2) ++i2; else ++i1;
    }
    A(ids[0]) = static_cast<uint16_t>(i1 & 0x3FF);
    A(ids[1]) = static_cast<uint16_t>(i2 & 0x3FF);
    A(ids[2]) = static_cast<uint16_t>(i3 & 0x3FF);
    push_a(3, ids);
}

int Sgp2Effect::f140(int a1, int a2) {
    int v5 = B(112) & 0x7FFF;
    float v10 = static_cast<float>(B(113) & 0x7FFF) * 0.007874016f;
    float v7 = 0.5f, v4 = 0.5f, v8 = 0.0f, v9 = 0.0f;
    if (a1 != 0) {
        int v3 = 8 * a2;
        v7 = static_cast<float>(ed::kPanTable[v3]) * -0.0009765625f;
        v4 = static_cast<float>(ed::kPanTable[v3 + 2]) * -0.0009765625f;
        v8 = 0.5f - v7;
        v9 = 0.5f - v4;
    }
    int left = ed::kAttenCurve[std::clamp(128 - v5, 0, 131)];
    int right = ed::kAttenCurve[std::clamp(v5, 0, 131)];
    A(72) = static_cast<uint16_t>(static_cast<int64_t>(left * v10 * v7) & 0x3FF);
    A(84) = static_cast<uint16_t>(static_cast<int64_t>(right * v10 * v4) & 0x3FF);
    A(71) = static_cast<uint16_t>(static_cast<int64_t>(left * v10 * v8) & 0x3FF);
    A(83) = static_cast<uint16_t>(static_cast<int64_t>(right * v10 * v9) & 0x3FF);
    return A(83);
}

void Sgp2Effect::push_a(int count, const uint8_t* ids) {
    if (suppress_push_) return;
    for (int i = 0; i < count; ++i) renderer_set_a(ids[i], A(ids[i]));
}
void Sgp2Effect::push_a(int id) {
    uint8_t b = static_cast<uint8_t>(id);
    push_a(1, &b);
}
void Sgp2Effect::push_b(int count, const uint8_t* ids) {
    if (suppress_push_) return;
    for (int i = 0; i < count; ++i) renderer_set_b(ids[i], B(ids[i]));
}
void Sgp2Effect::push_b(int id) {
    uint8_t b = static_cast<uint8_t>(id);
    push_b(1, &b);
}

// ---------------------------------------------------------------------------
// Renderer setters (sub_10038AB0 / sub_10038B00 / sub_10038C50 / sub_10038D00)
// ---------------------------------------------------------------------------
void Sgp2Effect::renderer_set_a(int id, uint16_t value) {
    uint8_t conv = ed::kConvTable[id];
    if (conv == 0xFF) return;
    renderer_convert(id, conv, value);
    renderer_update_p(id);
}
void Sgp2Effect::renderer_convert(int id, int conv, int value) {
    double q = 0.0;
    if (conv == 2) {
        int hi = (value & 0x3FF) >> 7;
        int lo = value & 0x7F;
        if (hi == 7) q = 0.0078125 * static_cast<double>(lo);
        else {
            q = static_cast<double>(1 << hi) *
                static_cast<double>(0.00000023841858f) *
                static_cast<double>(lo);
        }
    } else {
        int s = sign_extend_10(value);
        q = static_cast<double>(s) * 0.001953125;
        if (conv == 1) q *= 4.0;
    }
    Q_[id] = static_cast<float>(q);
}
void Sgp2Effect::renderer_set_b(int id, uint16_t value) {
    if (id >= 64 || ed::kDelayTable[id] == 0xFF) return;
    // Family 0 ids used by reverb/chorus; all hit the main switch in 0x38B00.
    switch (id) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9: case 11: case 12: case 13: case 14:
        case 16: case 17: case 18: case 19:
        case 21: case 22: case 23: case 24: case 25: case 27:
        case 28: case 29: case 30: case 31: case 32: case 33: case 34:
        case 35: case 63:
            delay_[id] = static_cast<int>(static_cast<float>(value) * r_rate_v3_);
            break;
        default:
            break;
    }
}

void Sgp2Effect::renderer_update_p(int id) {
    auto set4 = [&](int base, float v) {
        for (int k = 0; k < 4; ++k) set_pf(base + 4 * k, v);
    };
    auto idbase = [](int i) { return 16 * i; };
    if (id == 1 || id == 13) {
        // 0x38D00 case 1/13: Q[13] (byte 52) * Q[1] (byte 4).
        float v = Q_[13] * Q_[1];
        set4(16, v);
        return;
    }
    auto copy4 = [&](int i, float v) { set4(idbase(i), v); };
    switch (id) {
        case 2: case 4: case 5: case 7: case 8: case 0x11:
        case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x1F:
        case 0x20: case 0x21: case 0x22: case 0x23: case 0x24:
        case 0x29: case 0x2A: case 0x2B: case 0x2C: case 0x33:
        case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x42:
        case 0x45: case 0x46: case 0x4F: case 0x50: case 0x51:
        case 0x52: case 0x59: case 0x5A: case 0x5B: case 0x5C:
        case 0x5D: case 0x5E: case 0x60: case 0x61: case 0x62:
        case 0x63: case 0x64: case 0x65: case 0x66: case 0x67:
        case 0x69: case 0x6A:
            copy4(id, Q_[id]);
            return;
        case 3: case 6: case 0x0F: case 0x14: case 0x15: case 0x18:
            copy4(id, 0.0f);
            return;
        case 9: {
            int v = static_cast<int>(static_cast<double>(Q_[id]) * r_inv_v2_ * 16777216.0);
            delay_[(460 - 100) / 4] = v;
            r_chor_phase_inc_ = v;
            return;
        }
        case 0x0B: case 0x57: case 0xBC: {
            float v = (Q_[id] == 0.0f) ? 0.0f : 1.0f - r_smooth_;
            copy4(id, v);
            return;
        }
        case 0x0C: case 0x58: case 0xBD:
            copy4(id, r_smooth_);
            return;
        case 0x0E: case 0x17:
            copy4(id, Q_[id] * 0.5f);
            return;
        case 0x12: case 0x13:
            copy4(id, Q_[id] * 0.35355338f);
            return;
        case 0x16: case 0xBE: {
            float v = Q_[190] * Q_[22];
            set_pf(3052, v);
            set_pf(3048, v);
            set_pf(3044, v);
            set_pf(3040, v);
            return;
        }
        case 0x1A: {
            int v = static_cast<int>(static_cast<double>(Q_[26]) * r_v2_2048_);
            delay_[(472 - 100) / 4] = v;
            r_chor_depth_l_ = v;
            return;
        }
        case 0x25: {
            int v = static_cast<int>(static_cast<double>(Q_[37]) * 4194304.0);
            delay_[(464 - 100) / 4] = v;
            r_chor_phase_off_r_ = v;
            return;
        }
        case 0x28: {
            int v = static_cast<int>(static_cast<double>(Q_[40]) * r_v2_2048_);
            delay_[(476 - 100) / 4] = v;
            r_chor_depth_r_ = v;
            return;
        }
        case 0x2D: case 0x2E: case 0x2F:
        case 0x30: case 0x31: case 0x32:
        case 0x49: case 0x4A: case 0x4B:
        case 0x4C: case 0x4D: case 0x4E:
            set_pf(idbase(id), Q_[id]);
            return;
        case 0x34: {
            int v = static_cast<int>(static_cast<double>(Q_[52]) * 4194304.0);
            delay_[(468 - 100) / 4] = v;
            r_chor_phase_off2_ = v;
            return;
        }
        case 0x37: {
            int v = static_cast<int>(static_cast<double>(Q_[55]) * r_v2_2048_);
            delay_[(480 - 100) / 4] = v;
            r_chor_depth_c_ = v;
            return;
        }
        case 0x3C: case 0x3D: case 0x3E:
        case 0x3F: case 0x40: case 0x41: {
            static constexpr int dst[6] = {1176, 1192, 1208, 1224, 1240, 1256};
            set_pf(dst[id - 0x3C], Q_[id]);
            set_pf(idbase(id), Q_[id]);
            return;
        }
        case 0x47: case 0x48: case 0x53: case 0x54:
            copy4(id, Q_[id]);
            return;
        default:
            return;
    }
}

// ---------------------------------------------------------------------------
// Helper functions
// ---------------------------------------------------------------------------
void Sgp2Effect::helper_ee40(int a2, int a3, const uint8_t* ids) {
    int v14 = static_cast<int>(ed::kAmpCurve[std::clamp(a2, 0, 127)]);
    const uint8_t* tbl = ed::kEarlyTable + 4 * std::clamp(a3, 0, 15);
    for (int i = 0; i < 4; ++i) {
        int off = static_cast<uint8_t>(v14 + tbl[i]);
        int v9 = 2 * off;
        A(ids[3 * i]) = ed::kEarlyB[std::min<int>(v9, 511)];
        uint16_t v = ed::kEarlyA[std::min<int>(v9, 511)];
        A(ids[3 * i + 1]) = v;
        A(ids[3 * i + 2]) = v;
    }
}

void Sgp2Effect::helper_eec0(int a2, int a3, int a4, const uint8_t* ids) {
    int8_t v6 = static_cast<int8_t>(ed::kAmpCurveOffset[std::clamp(a4, 0, 127)]);
    int v7 = (static_cast<uint8_t>(v6) < 0x38)
                 ? 0
                 : (static_cast<int>(v6) - 56);
    int a = std::clamp(a2, 0, 127);
    uint8_t curve = ed::kAmpCurve[a];
    // byte_100951A7[a] (memory before A8) and byte_100951A9[a].
    uint8_t prev = ed::kAmpCurvePrev[std::min(a + 1, 127)];
    uint8_t next = ed::kAmpCurveNext[a];
    auto slope = [&](int diff) {
        // Exact magic-multiply arithmetic from sub_1003EEC0:
        // (int)((uint64)(1717986919 * a3 * diff) >> 32) >> 2.
        int64_t prod = 1717986919LL * static_cast<int64_t>(a3) *
                       static_cast<int64_t>(diff);
        int32_t hi = static_cast<int32_t>(
            static_cast<uint64_t>(prod) >> 32);
        int q = hi / 4;
        if (hi < 0 && hi % 4 != 0) --q;
        return q;
    };
    uint8_t v9 = 0;
    if (a3 < 0) {
        if (a2 != 0) {
            int q = slope(static_cast<int>(curve) - static_cast<int>(prev));
            v9 = static_cast<uint8_t>(static_cast<int>(curve) + (q < 0 ? 1 : 0) + q);
        }
    } else {
        int q = slope(static_cast<int>(next) - static_cast<int>(curve));
        v9 = static_cast<uint8_t>(static_cast<int>(curve) + (q < 0 ? 1 : 0) + q);
    }
    uint8_t v11 = static_cast<uint8_t>(static_cast<int>(v9) + v7);
    int v12 = 2 * static_cast<int>(v11);
    A(ids[0]) = ed::kEarlyB[std::min(v12, 511)];
    if (v11 < 0xCB) {
        uint16_t v = ed::kEarlyA[std::min(v12, 511)];
        A(ids[1]) = v;
        A(ids[2]) = v;
    } else {
        A(ids[1]) = 255;
        A(ids[2]) = 255;
    }
}

void Sgp2Effect::helper_ec20(int a2, int a3, const uint8_t* ids) {
    int v15 = ed::kFilterScaleA[std::clamp(a2, 0, 127)];
    const uint16_t* coef = ed::kFilterCoef + 8 * std::clamp(a3, 0, 3);
    const uint8_t* a4 = ids;
    for (int iter = 0; iter < 4; ++iter) {
        int v7 = coef[2 * iter];
        int v9 = f380(coef[2 * iter + 1]);
        int v18 = f380(v7);
        int v8 = (v15 * ed::kFilterDelayA[iter]) >> 7;
        int v11 = B(a4[0]);
        B(a4[1]) = static_cast<uint16_t>(v11 + v9);
        int result = v11 + v18;
        if (iter & 1) {
            B(a4[2]) = static_cast<uint16_t>(result + v8);
        } else {
            B(a4[2]) = static_cast<uint16_t>(result);
            result += v8;
        }
        B(a4[3]) = static_cast<uint16_t>(result);
        a4 += 4;
    }
}

void Sgp2Effect::helper_ed80(int a2, int a3, int a4, const uint8_t* ids) {
    int v6 = f380(ed::kFilterDelayB[std::clamp(a4, 0, 127)]);
    int v7 = B(ids[0]);
    int v8 = v6 >> 1;
    int v9 = (ed::kFilterScaleA[std::clamp(a2, 0, 127)] *
              ed::kFilterDelayA[std::clamp(a3, 0, 127)]) >> 7;
    B(ids[1]) = static_cast<uint16_t>(v7 + v6);
    if (a3 & 1) {
        B(ids[2]) = static_cast<uint16_t>(v8 + v9 + v7);
        B(ids[3]) = static_cast<uint16_t>(v8 + v7);
    } else {
        B(ids[2]) = static_cast<uint16_t>(v8 + v7);
        B(ids[3]) = static_cast<uint16_t>(v8 + v9 + v7);
    }
}

void Sgp2Effect::helper_efa0(int a2, int a3, int a4, const uint8_t* a6,
                             const uint8_t* a7) {
    int v7 = std::min(a2, 3);
    int v26 = ed::kReverbBaseC[std::clamp(v7, 0, 63)];
    int a5 = 12;  // literal a4 argument at all reverb EFA0 call sites
    const uint16_t* rates = ed::kEnvRates + 8 * std::clamp(a4, 0, 15);
    for (int i = 0; i < 4; ++i) {
        int v14 = rates[2 * i];
        int v12;
        if (i != 3 || a3 != 0) v12 = f380(v14);
        else v12 = f380(rates[2 * i - 2]);
        if (v12 == 0) v12 = 1;
        B(a7[1]) = static_cast<uint16_t>(B(a7[0]) + v12);
        int v16 = rates[2 * i + 1];
        const uint8_t* cur_a7 = a7;
        a7 += 2;
        int v17, v22, v15, v23, v25;
        if (v26 & 1) {
            v17 = (-v16) >> 2;
            v22 = v17;
            v15 = 128 - v17;
            v23 = 512 - v16;
            v25 = v16;
        } else {
            v17 = 128;
            v22 = 128;
            v15 = 0;
            v23 = 0;
            v25 = 0;
        }
        int v24 = v15;
        if (a5 & 1) {
            v22 = 2 * v17;
            v24 = 2 * v15;
        }
        v26 >>= 1;
        a5 >>= 1;
        A(a6[0]) = static_cast<uint16_t>(v22 & 0x3FF);
        A(a6[1]) = static_cast<uint16_t>(v24 & 0x3FF);
        A(a6[2]) = static_cast<uint16_t>(v23 & 0x3FF);
        A(a6[3]) = static_cast<uint16_t>(v25 & 0x3FF);
        a6 += 4;
        (void)cur_a7;
    }
}

void Sgp2Effect::helper_40a30(int value, const uint8_t* ids) {
    A(ids[0]) = ed::kChorusCurve[static_cast<uint8_t>(value)];
    push_a(1, ids);
}
void Sgp2Effect::helper_40ab0(int value, const uint8_t* ids) {
    A(ids[0]) = static_cast<uint16_t>((value << 7) / 127);
    push_a(1, ids);
}
void Sgp2Effect::helper_40a60(int value, const uint8_t* ids) {
    A(ids[0]) = static_cast<uint16_t>((((64 - value) << 9) / 60) & 0x3FF);
    push_a(1, ids);
}

// ---------------------------------------------------------------------------
// Helper initialization and appliers
// ---------------------------------------------------------------------------
void Sgp2Effect::applier_40810(int slot) {
    if (slot == 0) {
        int idx = ed::kReverbBaseIndex[algo_reverb_ % 19];
        const uint16_t* base = ed::kReverbBase + 72 * idx;
        for (int i = 0; i < 45; ++i) A(ed::kReverbAIds[i]) = base[i];
        for (int i = 0; i < 27; ++i) B(ed::kReverbBIds[i]) = base[45 + i];
    } else if (slot == 1) {
        int idx = ed::kChorusBaseIndex[algo_chorus_ % 21];
        const uint16_t* base = ed::kChorusBase + 38 * idx;
        for (int i = 0; i < 28; ++i) A(ed::kChorusAIds[i]) = base[i];
        for (int i = 0; i < 10; ++i) B(ed::kChorusBIds[i]) = base[28 + i];
    } else if (slot == 3) {
        for (int i = 0; i < 23; ++i) A(ed::kRouteAIds[i]) = ed::kRouteBase[i];
    }
}

void Sgp2Effect::applier_41ec0(int slot) {
    if (slot == 0) {
        const uint16_t* src = ed::kHelperReverbPreset + 16 * algo_reverb_;
        for (int i = 0; i < 16; ++i) B(64 + i) = src[i];
    } else if (slot == 1) {
        const uint16_t* src = ed::kHelperChorusPreset + 16 * algo_chorus_;
        for (int i = 0; i < 16; ++i) B(80 + i) = src[i];
    } else if (slot == 3) {
        for (int i = 0; i < 16; ++i) B(112 + i) = ed::kRoutePresetWords[i];
    }
}

void Sgp2Effect::applier_41ab0(int slot) {
    if (slot == 0) {
        push_b(27, ed::kReverbBIds);
        push_a(45, ed::kReverbAIds);
    } else if (slot == 1) {
        push_b(10, ed::kChorusBIds);
        push_a(28, ed::kChorusAIds);
    } else if (slot == 3) {
        push_a(23, ed::kRouteAIds);
    }
}

void Sgp2Effect::applier_419e0(int slot, bool enable) {
    if (slot == 0xFF) {
        if (enable) {
            A(11) = A(87) = A(188) = 0;
        } else {
            A(11) = static_cast<uint16_t>(512 - A(12));
            A(87) = static_cast<uint16_t>(512 - A(88));
            A(188) = static_cast<uint16_t>(512 - A(189));
        }
        push_a(3, kIdsRoute3);
        return;
    }
    int id = kIdsRoutePair[slot];
    int comp = kIdsRoutePair[3 + slot];
    if (enable) {
        A(id) = 0;
    } else {
        A(id) = static_cast<uint16_t>(512 - A(comp));
    }
    push_a(1, &kIdsRoutePair[slot]);
}

void Sgp2Effect::applier_40450(int slot, int index) {
    if (index >= 0xFC) {
        bool do_preset = (index == 0xFD || index == 0xFF);
        applier_40810(slot);
        if (do_preset) applier_41ec0(slot);
        index = 0xFF;
    }
    if (slot == 0) {
        if (algo_reverb_ >= 1 && algo_reverb_ <= 8) applier_40af0(index);
        else if (algo_reverb_ >= 13 && algo_reverb_ <= 18) applier_40af0(index);
        else if (algo_reverb_ == 9 || algo_reverb_ == 10 || algo_reverb_ == 12)
            applier_40e90(index);
    } else if (slot == 1) {
        if ((algo_chorus_ >= 1 && algo_chorus_ <= 6) ||
            algo_chorus_ == 12 || algo_chorus_ == 13 ||
            (algo_chorus_ >= 15 && algo_chorus_ <= 19))
            applier_3e680(index);
        else if (algo_chorus_ == 7 || algo_chorus_ == 8 ||
                 algo_chorus_ == 14 || algo_chorus_ == 20)
            applier_3e960(index);
    } else if (slot == 3) {
        if (index >= 0xFC) {
            // 41B30(0xFF): update route/pan values with pushes suppressed.
            suppress_push_ = true;
            // case 0: reverb pan
            f140(B(75) & 0x7FFF, ed::kReverbRate[algo_reverb_]);
            // case 2: chorus send/return pan
            {
                int b114 = B(114);
                float v4 = static_cast<float>(ed::kAttenCurve[std::clamp(128 - b114, 0, 131)]) * 0.007874016f;
                float v11 = static_cast<float>(ed::kAttenCurve[std::clamp(b114, 0, 131)]) * 0.007874016f;
                A(23) = static_cast<uint16_t>(static_cast<int64_t>(B(115) * v4));
                A(14) = static_cast<uint16_t>(static_cast<int64_t>(B(115) * v11));
                A(18) = static_cast<uint16_t>(static_cast<int16_t>(static_cast<int64_t>(B(116) * v4)) >> 2);
                A(19) = static_cast<uint16_t>(static_cast<int16_t>(static_cast<int64_t>(B(116) * v11)) >> 2);
            }
            suppress_push_ = false;
        }
    }
}

void Sgp2Effect::applier_40af0(int index) {
    if (index == 0xFF) {
        suppress_push_ = true;
        for (int i : {0, 1, 2, 3, 4, 11, 12, 14}) applier_40af0(i);
        suppress_push_ = false;
        return;
    }
    int rate = ed::kReverbRate[algo_reverb_ % 30];
    switch (index) {
        case 0:
            helper_ee40(B(64), rate, kIdsA0);
            push_a(12, kIdsA0);
            break;
        case 1:
            helper_ec20(B(65), rate, kIdsB90);
            push_b(8, kIdsChorusB);
            helper_efa0(B(75), B(65), rate, kReverbFilterAIds, kIds973AC);
            f140(B(75) & 0x7FFF, rate);
            push_b(1, kIds973B3);
            break;
        case 2: case 0xA: {
            int v11 = B(17) + f300(ed::kParamRowTable[B(66) & 127]);
            B(63) = static_cast<uint16_t>(v11);
            B(8) = static_cast<uint16_t>(v11 + f300(ed::kParamRowTable[B(74) & 127]));
            push_b(2, kIdsB5);
            break;
        }
        case 3:
            f450(1, B(67), static_cast<uint8_t>(ed::kFilterAZeroC[algo_reverb_] + 64),
                 kIdsF450Rev1);
            break;
        case 4:
            f450(0, B(68), 64, kIdsF450Rev0);
            break;
        case 11:
            helper_efa0(B(75), B(65), rate, kReverbFilterAIds, kIds973AC);
            f140(B(75) & 0x7FFF, rate);
            push_a(16, kReverbFilterAIds);
            break;
        case 12: {
            int v5 = (static_cast<int>(ed::kParamCurveB[algo_reverb_ % 24]) *
                      static_cast<int16_t>(ed::kParamTable[std::clamp(128 - B(76), 0, 131)])) >> 8;
            A(32) = static_cast<uint16_t>(v5);
            A(27) = static_cast<uint16_t>(v5);
            uint16_t v = ed::kParamTable[B(76) & 127];
            A(36) = A(35) = A(34) = A(33) = v;
            A(31) = A(30) = A(29) = A(28) = v;
            push_a(10, kIds973B8);
            break;
        }
        case 14:
            A(51) = static_cast<uint16_t>(((125 * (static_cast<int>(B(78)) - 64)) >> 4) & 0x3FF);
            push_a(1, kIds973C2);
            break;
        default:
            break;
    }
}

void Sgp2Effect::applier_40e90(int index) {
    if (index == 0xFF) {
        algo_chorus_ = algo_chorus_;  // no-op
        ee_mode_a_ = ed::kEecAlgoA[algo_reverb_ & 7];
        ee_mode_b_ = ed::kEecAlgoB[algo_reverb_ & 7];
        suppress_push_ = true;
        for (int i : {0, 1, 2, 3, 4, 11, 12, 14}) applier_40e90(i);
        suppress_push_ = false;
        return;
    }
    int rate = ed::kReverbRate[algo_reverb_ % 30];
    auto t0 = ed::kEecGainTable[6 * ee_mode_a_];
    auto t1 = ed::kEecGainTable[6 * ee_mode_a_ + 1];
    auto t2 = ed::kEecGainTable[6 * ee_mode_a_ + 2];
    switch (index) {
        case 0:
            helper_eec0(B(64), t0, B(69), kIdsA0);
            helper_eec0(B(64), t1, B(70), kIdsA3);
            helper_eec0(B(64), t2, B(71), kIdsA6);
            if (algo_reverb_ == 9 || algo_reverb_ == 12) {
                helper_eec0(B(64), t1, B(70) + B(72), kIdsA9);
                push_a(12, kIdsA0);
            } else if (algo_reverb_ == 10) {
                helper_eec0(B(64), t2, B(71) + B(72), kIdsA9);
                push_a(12, kIdsA0);
            } else if (algo_reverb_ == 11) {
                helper_eec0(B(64), t0, B(69) + B(72), kIdsA9);
                push_a(12, kIdsA0);
            } else {
                push_a(12, kIdsA0);
            }
            break;
        case 1: {
            const int mb = ee_mode_b_;
            helper_ed80(B(65), 0, B(69), kIdsB90);
            helper_ed80(B(65), ed::kEecModeTable[mb + 1], B(70), kIdsB90 + 4);
            helper_ed80(B(65), ed::kEecModeTable[mb + 2], B(71), kIdsB90 + 8);
            if (algo_reverb_ == 9 || algo_reverb_ == 12) {
                helper_ed80(B(65), ed::kEecModeTable[mb + 3], B(70) + B(72), kIdsB90 + 12);
            } else if (algo_reverb_ == 10) {
                helper_ed80(B(65), ed::kEecModeTable[mb + 3], B(71) + B(72), kIdsB90 + 12);
            } else if (algo_reverb_ == 11) {
                helper_ed80(B(65), ed::kEecModeTable[mb + 3], B(69) + B(72), kIdsB90 + 12);
            }
            push_b(2, kIdsB92);
            push_b(2, kIdsB96);
            push_b(2, kIdsB9A);
            push_b(2, kIdsB9E);
            helper_efa0(B(75), B(65), rate, kReverbFilterAIds, kIds973AC);
            push_b(1, kIds973B3);
            break;
        }
        case 2: case 0xA: {
            int v4 = B(17) + f300(ed::kParamRowTable[B(66) & 127]);
            B(63) = static_cast<uint16_t>(v4);
            B(8) = static_cast<uint16_t>(v4 + f300(ed::kParamRowTable[B(74) & 127]));
            push_b(2, kIdsB5);
            break;
        }
        case 3:
            f450(1, B(67), 64, kIdsF450Rev1);
            break;
        case 4:
            f450(0, B(68), 64, kIdsF450Rev0);
            break;
        case 5:
            helper_eec0(B(64), t0, B(69), kIdsA0);
            helper_ed80(B(65), 0, B(69), kIdsB90);
            push_b(3, kIdsB91);
            push_a(3, kIdsA0);
            if (algo_reverb_ == 11) {
                int v6 = B(69) + B(72);
                helper_eec0(B(64), t0, v6, kIdsA9);
                helper_ed80(B(65), ed::kEecModeTable[ee_mode_b_ + 3], v6, kIdsB90 + 12);
                push_b(3, kIdsB9D);
                push_a(3, kIdsA9);
            }
            break;
        case 6:
            helper_eec0(B(64), t1, B(70), kIdsA3);
            helper_ed80(B(65), ed::kEecModeTable[ee_mode_b_ + 1], B(70), kIdsB90 + 4);
            push_b(3, kIdsB95);
            push_a(3, kIdsA3);
            if (algo_reverb_ == 9) {
                int v6 = B(70) + B(72);
                helper_eec0(B(64), t1, v6, kIdsA9);
                helper_ed80(B(65), ed::kEecModeTable[ee_mode_b_ + 3], v6, kIdsB90 + 12);
                push_b(3, kIdsB9D);
                push_a(3, kIdsA9);
            } else if (algo_reverb_ == 12) {
                int v6 = B(70) + B(72);
                helper_eec0(B(64), t1, v6, kIdsA9);
                helper_ed80(B(65), ed::kEecModeTable[ee_mode_b_ + 3], v6, kIdsB90 + 12);
                push_b(3, kIdsB9D);
                push_a(3, kIdsA9);
            }
            break;
        case 7:
            helper_eec0(B(64), t2, B(71), kIdsA6);
            helper_ed80(B(65), ed::kEecModeTable[ee_mode_b_ + 2], B(71), kIdsB90 + 8);
            push_b(3, kIdsB99);
            push_a(3, kIdsA6);
            if (algo_reverb_ == 10) {
                int v7 = B(71) + B(72);
                helper_eec0(B(64), t2, v7, kIdsA9);
                helper_ed80(B(65), ed::kEecModeTable[ee_mode_b_ + 3], v7, kIdsB90 + 12);
                push_b(3, kIdsB9D);
                push_a(3, kIdsA9);
            }
            break;
        case 8:
            if (algo_reverb_ == 9 || algo_reverb_ == 12) {
                int v6 = B(70) + B(72);
                helper_eec0(B(64), t1, v6, kIdsA9);
                helper_ed80(B(65), ed::kEecModeTable[ee_mode_b_ + 3], v6, kIdsB90 + 12);
            } else if (algo_reverb_ == 10) {
                int v7 = B(71) + B(72);
                helper_eec0(B(64), t2, v7, kIdsA9);
                helper_ed80(B(65), ed::kEecModeTable[ee_mode_b_ + 3], v7, kIdsB90 + 12);
            } else if (algo_reverb_ == 11) {
                int v6 = B(69) + B(72);
                helper_eec0(B(64), t0, v6, kIdsA9);
                helper_ed80(B(65), ed::kEecModeTable[ee_mode_b_ + 3], v6, kIdsB90 + 12);
            }
            push_b(3, kIdsB9D);
            push_a(3, kIdsA9);
            break;
        case 11:
            helper_efa0(B(75), B(65), rate, kReverbFilterAIds, kIds973AC);
            f140(B(75) & 0x7FFF, rate);
            push_a(16, kReverbFilterAIds);
            break;
        case 12: {
            int v5 = (static_cast<int>(ed::kParamCurveB[algo_reverb_ % 24]) *
                      static_cast<int16_t>(ed::kParamTable[std::clamp(128 - B(76), 0, 131)])) >> 8;
            A(32) = static_cast<uint16_t>(v5);
            A(27) = static_cast<uint16_t>(v5);
            uint16_t v = ed::kParamTable[B(76) & 127];
            A(36) = A(35) = A(34) = A(33) = v;
            A(31) = A(30) = A(29) = A(28) = v;
            push_a(10, kIds973B8);
            break;
        }
        case 14:
            A(51) = static_cast<uint16_t>(((125 * (static_cast<int>(B(78)) - 64)) >> 4) & 0x3FF);
            push_a(1, kIds973C2);
            break;
        default:
            break;
    }
}

void Sgp2Effect::applier_3e680(int index) {
    if (index > 14) {
        if (index == 0xFF) {
            int v7 = f400(512);
            A(105) = A(96) = static_cast<uint16_t>(v7);
            if (algo_chorus_ >= 4 && algo_chorus_ < 15) {
                int v9 = f400(512);
                A(106) = A(97) = static_cast<uint16_t>(v9);
            }
            suppress_push_ = true;
            for (int i : {0, 1, 2, 3}) applier_3e680(i);
            suppress_push_ = false;
        }
        return;
    }
    switch (index) {
        case 0:
            helper_40a30(B(80), kIdsChorusA9);
            break;
        case 1: {
            int v = static_cast<uint8_t>(2 * B(81));
            helper_40ab0(v, kIdsChorusAux1);
            helper_40ab0(v, kIdsChorusAux1 + 1);
            helper_40ab0(v, kIdsChorusAux1 + 2);
            break;
        }
        case 2: {
            int v6 = ((94 * (static_cast<int>(B(82)) - 64)) >> 4) & 0x3FF;
            A(66) = static_cast<uint16_t>(v6);
            A(79) = static_cast<uint16_t>(v6);
            push_a(2, kIdsChorusA79);
            break;
        }
        case 3: case 14: {
            int v4 = f300(ed::kChorusRowTable[B(83) & 127]);
            int v5 = B(27);
            B(9) = static_cast<uint16_t>(v5 + v4 + 1);
            B(10) = static_cast<uint16_t>(v5 + v4 + 2);
            B(19) = static_cast<uint16_t>(v5 + v4 + 65);
            B(20) = static_cast<uint16_t>(v5 + v4 + 66);
            if (B(94) == 1) {
                A(80) = 0;
                v5 = (32768 - 24576 - 1) / 2 + 1;
                B(22) = static_cast<uint16_t>(v5);
            } else {
                A(80) = 512;
                B(22) = 0;
            }
            B(14) = static_cast<uint16_t>(v5 + v4 + 1);
            B(15) = static_cast<uint16_t>(v5 + v4 + 2);
            B(25) = static_cast<uint16_t>(v5 + v4 + 65);
            B(26) = static_cast<uint16_t>(v5 + v4 + 66);
            push_a(1, kIdsChorusA80);
            push_b(4, kIdsChorusB9);
            push_b(5, kIdsChorusB9 + 4);
            applier_3e680(5);
            applier_3e680(7);
            break;
        }
        case 5: case 6:
            f450(18, B(85), B(86), kIdsF450ChA1);
            f450(18, B(85), B(86), kIdsF450ChA2);
            break;
        case 7: case 8:
            f450(3, B(87), B(88), kIdsF450ChB1);
            f450(3, B(87), B(88), kIdsF450ChB2);
            break;
        default:
            break;
    }
}

void Sgp2Effect::applier_3e960(int index) {
    if (index == 0xFF) {
        int v10 = f400(512);
        A(105) = A(96) = static_cast<uint16_t>(v10);
        suppress_push_ = true;
        for (int i : {0, 1, 2, 3, 13}) applier_3e960(i);
        suppress_push_ = false;
        return;
    }
    switch (index) {
        case 0:
            helper_40a30(B(80), kIdsChorusA9);
            break;
        case 1: {
            int v = B(81);
            helper_40ab0(v, kIdsChorusAux2);
            helper_40ab0(v, kIdsChorusAux2 + 1);
            break;
        }
        case 2: {
            int v9 = ((125 * (static_cast<int>(B(82)) - 64)) >> 4) & 0x3FF;
            A(66) = static_cast<uint16_t>(v9);
            A(79) = static_cast<uint16_t>(v9);
            push_a(2, kIdsChorusA79);
            break;
        }
        case 3: case 14: {
            int v7 = f300(ed::kChorusRowTable[B(83) & 127]);
            int v8 = B(27);
            B(9) = static_cast<uint16_t>(v8 + v7 + 1);
            B(10) = static_cast<uint16_t>(v8 + v7 + 2);
            if (B(94) == 1) {
                A(80) = 0;
                v8 = (32768 - 24576 - 1) / 2 + 1;
                B(22) = static_cast<uint16_t>(v8);
            } else {
                A(80) = 512;
                B(22) = 0;
            }
            B(14) = static_cast<uint16_t>(v8 + v7 + 1);
            B(15) = static_cast<uint16_t>(v8 + v7 + 2);
            push_a(1, kIdsChorusA80);
            push_b(2, kIdsChorusB9_10);
            push_b(3, kIdsChorusB22);
            applier_3e960(5);
            applier_3e960(7);
            break;
        }
        case 5: case 6:
            f450(18, B(85), B(86), kIdsF450ChA1);
            f450(18, B(85), B(86), kIdsF450ChA2);
            break;
        case 7: case 8:
            f450(3, B(87), B(88), kIdsF450ChB1);
            f450(3, B(87), B(88), kIdsF450ChB2);
            break;
        case 13:
            helper_40a60(B(93), kIdsChorusA37);
            break;
        default:
            break;
    }
}

// ---------------------------------------------------------------------------
// Manager write path
// ---------------------------------------------------------------------------
void Sgp2Effect::init_helper(const uint8_t* default_block) {
    (void)default_block;
    std::fill(std::begin(A_), std::end(A_), 0);
    std::fill(std::begin(B_), std::end(B_), 0);
    P_.fill(0);
    Q_.fill(0);
    delay_.fill(0);
    r_smooth_ = r_smooth_;
    set_pf(0, 0.0f);
    set_pf(4, 1.0f);
    set_pf(8, 1.0f);
    set_pf(12, 1.0f);
    algo_reverb_ = 1;
    algo_chorus_ = 0;
    suppress_push_ = false;
    applier_40810(3);
    applier_40810(0);
    applier_40810(1);
    applier_41ec0(3);
    applier_41ec0(0);
    applier_41ec0(1);
    applier_40450(3, 253);
    applier_41ab0(3);
    applier_40450(0, 253);
    applier_41ab0(0);
    applier_40450(1, 253);
    applier_41ab0(1);
    applier_419e0(0xFF, false);
}

void Sgp2Effect::manager_send_param(int slot, int index, int value) {
    uint16_t v = static_cast<uint16_t>(std::clamp(value, 0, 0xFFFF));
    if (slot == 0) {
        int algo = algo_reverb_;
        const uint16_t* tbl = nullptr;
        if ((algo >= 1 && algo <= 8) || (algo >= 13 && algo <= 18))
            tbl = ed::kClampReverb;
        else if (algo >= 9 && algo <= 12)
            tbl = ed::kClampReverbAlt;
        if (!tbl || index < 0 || index >= 16) return;
        uint16_t lo = tbl[2 * index], hi = tbl[2 * index + 1];
        if (lo == 0 && hi == 0) return;
        int val = std::clamp<int>(v, lo, hi);
        B(64 + index) = static_cast<uint16_t>(val);
        applier_40450(0, index);
    } else if (slot == 1) {
        int algo = algo_chorus_;
        const uint16_t* tbl = nullptr;
        if ((algo >= 1 && algo <= 6) || algo == 12 || algo == 13 ||
            (algo >= 15 && algo <= 20))
            tbl = ed::kClampChorus;
        else if (algo == 7 || algo == 8 || algo == 14)
            tbl = ed::kClampChorusAlt;
        if (!tbl || index < 0 || index >= 16) return;
        uint16_t lo = tbl[2 * index], hi = tbl[2 * index + 1];
        if (lo == 0 && hi == 0) return;
        int val = std::clamp<int>(v, lo, hi);
        B(80 + index) = static_cast<uint16_t>(val);
        applier_40450(1, index);
    }
}

void Sgp2Effect::update_reverb_routing() {
    // E540(0/1) + E720: clamp route controls into helper B112/B113, then
    // compute manager route words for renderer ids 72/71/84/83.
    B(112) = static_cast<uint16_t>(std::clamp<int>(reverb_pan_, 1, 127));
    B(113) = static_cast<uint16_t>(std::clamp<int>(reverb_return_, 0, 127));
    const int rate = ed::kReverbRate[algo_reverb_ % 30];
    float v7 = 0.5f, v4 = 0.5f, v8 = 0.0f, v9 = 0.0f;
    if (reverb_words_[11] != 0) {
        const int base = 8 * rate;
        v7 = static_cast<float>(ed::kPanTable[base]) * -0.0009765625f;
        v4 = static_cast<float>(ed::kPanTable[base + 2]) * -0.0009765625f;
        v8 = 0.5f - v7;
        v9 = 0.5f - v4;
    }
    const float factor = static_cast<float>(static_cast<int>(reverb_return_) &
                                            0x7F) *
                         0.007874016f;
    const float left = static_cast<float>(
        ed::kAttenCurve[std::clamp(128 - static_cast<int>(reverb_pan_), 0, 131)]);
    const float right = static_cast<float>(
        ed::kAttenCurve[std::clamp(static_cast<int>(reverb_pan_), 0, 131)]);
    A(72) = static_cast<uint16_t>(static_cast<int64_t>(left * factor * v7) & 0x3FF);
    A(84) = static_cast<uint16_t>(static_cast<int64_t>(right * factor * v4) & 0x3FF);
    A(71) = static_cast<uint16_t>(static_cast<int64_t>(left * factor * v8));
    A(83) = static_cast<uint16_t>(static_cast<int64_t>(right * factor * v9));
    static constexpr uint8_t kRouteIds[4] = {72, 71, 84, 83};
    push_a(4, kRouteIds);
}

void Sgp2Effect::update_chorus_routing() {
    // E540(2/3/4) + E9E0: route attenuation table composition.
    B(114) = static_cast<uint16_t>(std::clamp<int>(chorus_pan_, 1, 127));
    B(115) = static_cast<uint16_t>(std::clamp<int>(chorus_return_, 0, 127));
    B(116) = static_cast<uint16_t>(
        std::clamp<int>(chorus_send_to_reverb_, 0, 127));
    auto curve350 = [](int index) -> int {
        return (index >= 0 && index < 128) ? ed::kRoutePanCurve350[index] : 0;
    };
    auto curveD8 = [](int index) -> int {
        return (index >= 0 && index < 128) ? ed::kRouteReturnCurveD8[index] : 0;
    };
    auto atten460 = [](int index) -> uint16_t {
        index = std::clamp(index, 0, 127);
        return ed::kRouteAttenTable460[index];
    };
    const int pan = chorus_pan_;
    const int ret = chorus_return_;
    const int send = chorus_send_to_reverb_;
    const int a2 = curve350(pan);
    const int a3 = curve350(128 - pan);
    const int a4 = curveD8(ret);
    const int s = curveD8(send) + 24;
    const uint16_t route23 = atten460(a4 + a3);
    const uint16_t route14 = atten460(a2 + a4);
    const uint16_t route18 = atten460(s + a3);
    const uint16_t route19 = atten460(s + a2);
    A(23) = route23;
    A(14) = route14;
    A(18) = route18;
    A(19) = route19;
    static constexpr uint8_t kRouteIds[4] = {23, 14, 18, 19};
    push_a(4, kRouteIds);
}

void Sgp2Effect::manager_write_type_reverb(uint8_t* xg_block) {
    int algo = rate_from_type(xg_block[0], xg_block[1], false);
    algo_reverb_ = static_cast<uint8_t>(algo);
    reverb_algo_enabled_ = algo >= 1 && algo <= 18;
    const uint16_t* preset = ed::kManagerReverbPreset + 16 * algo;
    for (int i = 0; i < 10; ++i) xg_block[2 + i] = static_cast<uint8_t>(preset[i]);
    for (int i = 0; i < 6; ++i) xg_block[16 + i] = static_cast<uint8_t>(preset[10 + i]);
    for (int i = 0; i < 16; ++i) reverb_words_[i] = preset[i];
    // Type writes do not overwrite the reverb routing controls.
    applier_419e0(0, true);
    // cmd10: select algorithm, initialize static defaults, push base lists.
    applier_40450(0, 255);
    applier_41ab0(0);
    // cmd14: push all 16 preset words through clamp/appliers.
    for (int i = 0; i < 16; ++i) manager_send_param(0, i, reverb_words_[i]);
    applier_419e0(0, false);
}

void Sgp2Effect::manager_write_type_chorus(uint8_t* xg_block) {
    int algo = rate_from_type(xg_block[32], xg_block[33], true);
    algo_chorus_ = static_cast<uint8_t>(algo);
    chorus_algo_enabled_ = (algo >= 1 && algo <= 8) || (algo >= 12 && algo <= 20);
    const uint16_t* preset = ed::kManagerChorusPreset + 16 * algo;
    for (int i = 0; i < 10; ++i) xg_block[34 + i] = static_cast<uint8_t>(preset[i]);
    for (int i = 0; i < 6; ++i) xg_block[48 + i] = static_cast<uint8_t>(preset[10 + i]);
    for (int i = 0; i < 16; ++i) chorus_words_[i] = preset[i];
    applier_419e0(1, true);
    applier_40450(1, 255);
    applier_41ab0(1);
    for (int i = 0; i < 16; ++i) manager_send_param(1, i, chorus_words_[i]);
    applier_419e0(1, false);
}

void Sgp2Effect::reset_config(const uint8_t* default_block) {
    reset_audio_state();
    init_helper(default_block);
    reverb_return_ = default_block[12];
    reverb_pan_ = default_block[13];
    chorus_return_ = default_block[44];
    chorus_pan_ = default_block[45];
    chorus_send_to_reverb_ = default_block[46];
    // Reference reset (sub_1002CA40): load the XG block into the manager
    // parameter words, push it, then send the algorithm/parameter blocks
    // through E3D0 without the normal type-change preset overwrite.
    applier_419e0(0xFF, true);
    int algo_rev = rate_from_type(default_block[0], default_block[1], false);
    int algo_ch = rate_from_type(default_block[32], default_block[33], true);
    for (int i = 0; i < 10; ++i) {
        reverb_words_[i] = default_block[2 + i];
        chorus_words_[i] = default_block[34 + i];
    }
    for (int i = 0; i < 6; ++i) {
        reverb_words_[10 + i] = default_block[16 + i];
        chorus_words_[10 + i] = default_block[48 + i];
    }
    // E130(0/1/2, 0xFC) pushes manager words before the algorithm commands;
    // the reverb helper already has the constructor default algorithm.
    applier_419e0(0xFF, true);
    // E3D0(0): reverb algorithm and 16 parameters.
    algo_reverb_ = static_cast<uint8_t>(algo_rev);
    reverb_algo_enabled_ = algo_rev >= 1 && algo_rev <= 18;
    applier_40450(0, 255);
    applier_41ab0(0);
    for (int i = 0; i < 16; ++i) manager_send_param(0, i, reverb_words_[i]);
    // E3D0(1): chorus algorithm and 16 parameters.
    algo_chorus_ = static_cast<uint8_t>(algo_ch);
    chorus_algo_enabled_ = (algo_ch >= 1 && algo_ch <= 8) ||
                           (algo_ch >= 12 && algo_ch <= 20);
    applier_40450(1, 255);
    applier_41ab0(1);
    for (int i = 0; i < 16; ++i) manager_send_param(1, i, chorus_words_[i]);
    applier_419e0(0xFF, false);
}

void Sgp2Effect::write_xg_byte(int offset, uint8_t value, uint8_t* xg_block) {
    if (offset < 0 || offset >= 128) return;
    xg_block[offset] = value;
    if (offset == 0 || offset == 1) {
        manager_write_type_reverb(xg_block);
    } else if (offset >= 2 && offset <= 11) {
        int idx = offset - 2;
        reverb_words_[idx] = value;
        manager_send_param(0, idx, value);
    } else if (offset >= 16 && offset <= 21) {
        int idx = offset - 6;
        reverb_words_[idx] = value;
        manager_send_param(0, idx, value);
    } else if (offset == 12) {
        reverb_return_ = value;
        update_reverb_routing();
    } else if (offset == 13) {
        reverb_pan_ = value;
        update_reverb_routing();
    } else if (offset == 32 || offset == 33) {
        manager_write_type_chorus(xg_block);
    } else if (offset == 44) {
        chorus_return_ = value;
        update_chorus_routing();
    } else if (offset == 45) {
        chorus_pan_ = value;
        update_chorus_routing();
    } else if (offset == 46) {
        chorus_send_to_reverb_ = value;
        update_chorus_routing();
    } else if (offset >= 34 && offset <= 43) {
        int idx = offset - 34;
        chorus_words_[idx] = value;
        manager_send_param(1, idx, value);
    } else if (offset >= 48 && offset <= 53) {
        int idx = offset - 38;
        chorus_words_[idx] = value;
        manager_send_param(1, idx, value);
    }
}

// ---------------------------------------------------------------------------
// DSP stages
// ---------------------------------------------------------------------------
void Sgp2Effect::reverb_kernel(const double* input, double* out_l,
                               double* out_r) {
    auto c = [&](int id) -> float { return pf(16 * id); };
    auto d = [&](int byte_off) -> uint32_t {
        int idx = (byte_off - 100) / 4;
        int samples = (idx >= 0 && idx < static_cast<int>(delay_.size()))
                          ? delay_[idx]
                          : 0;
        return 4u * (static_cast<uint32_t>(samples) & ~3u);
    };
    // sub_10046F40 prefilter (P45..P50), all single-precision as in the
    // reference SIMD kernel.
    const float p45 = pf(16 * 45), p46 = pf(16 * 46), p47 = pf(16 * 47);
    const float p48 = pf(16 * 48), p49 = pf(16 * 49), p50 = pf(16 * 50);
    float sl[64];
    for (int i = 0; i < 64; ++i) {
        float x = static_cast<float>(input[i]);
        float y1 = x * p46 + r_rev_pf_x_ * p45 + r_rev_pf_y1_ * p47;
        float y2 = y1 * p49 + r_rev_pf_y1_ * p48 + r_rev_pf_y2_ * p50;
        r_rev_pf_x_ = x;
        r_rev_pf_y1_ = y1;
        r_rev_pf_y2_ = y2;
        sl[i] = y2;
    }
    const uint32_t mask = 0x7FFFCu;
    uint32_t pos = static_cast<uint32_t>(r_rev_cursor_);
    auto ring_index = [&](uint32_t del) -> uint32_t {
        return ((pos + del) & mask) >> 2;
    };
    auto load = [&](int field, float o[4]) {
        uint32_t i = ring_index(d(field));
        for (int k = 0; k < 4; ++k) o[k] = reverb_ring_[(i + k) & 0x1FFFFu];
    };
    auto store = [&](int field, const float v[4]) {
        uint32_t i = ring_index(d(field));
        for (int k = 0; k < 4; ++k)
            reverb_ring_[(i + k) & 0x1FFFFu] = v[k];
    };
    auto add4 = [](const float a[4], const float b[4], const float c2[4],
                   const float d2[4], float o[4]) {
        for (int i = 0; i < 4; ++i) o[i] = a[i] + b[i] + c2[i] + d2[i];
    };
    auto prev_lane = [](const float cur[4], float* hist, float o[4]) {
        o[0] = *hist; o[1] = cur[0]; o[2] = cur[1]; o[3] = cur[2];
        *hist = cur[3];
    };
    float a[4], b[4], c2[4], d2[4], e[4], r132[4], r144[4], r148[4];
    float r152[4], r172[4], r192[4], r212[4], r220[4], r228[4], r352[4];
    for (int grp = 0; grp < 16; ++grp) {
        float in[4];
        for (int k = 0; k < 4; ++k) in[k] = sl[grp * 4 + k];
        load(352, r352); load(132, r132);
        float t30[4], t33[4];
        load(100, a); load(104, b); load(108, c2); load(112, d2);
        add4(a, b, c2, d2, e);
        for (int k = 0; k < 4; ++k) t30[k] = r352[k] * c(27) + e[k] * c(28);
        load(116, a); load(120, b); load(124, c2); load(128, d2);
        add4(a, b, c2, d2, e);
        for (int k = 0; k < 4; ++k) t33[k] = r352[k] * c(32) + e[k] * c(33);
        load(144, r144); load(152, r152);
        load(172, r172); load(192, r192);
        float t40[4], t41[4];
        for (int k = 0; k < 4; ++k) t40[k] = r132[k] * c(44) + r144[k] * c(43);
        for (int k = 0; k < 4; ++k) t41[k] = t40[k] * c(59) + r152[k] * c(58);
        for (int k = 0; k < 4; ++k) {
            out_l[grp * 4 + k] =
                static_cast<double>(t30[k] * c(72) + r172[k] * c(71));
            out_r[grp * 4 + k] =
                static_cast<double>(t33[k] * c(84) + r192[k] * c(83));
        }
        load(148, r148); load(212, r212); load(220, r220); load(228, r228);
        float p148[4], p212[4], p220[4], p228[4];
        prev_lane(r148, &r_rev_hist_[0], p148);
        prev_lane(r212, &r_rev_hist_[1], p212);
        prev_lane(r220, &r_rev_hist_[2], p220);
        prev_lane(r228, &r_rev_hist_[3], p228);
        float s224[4], s232[4], s236[4], s240[4];
        float s164[4], s184[4], s196[4], s216[4], s168[4];
        for (int k = 0; k < 4; ++k) {
            s224[k] = t41[k] * c(91) + r148[k] * c(90) + p148[k] * c(89);
            s232[k] = t41[k] * c(94) + r212[k] * c(93) + p212[k] * c(92);
            s236[k] = t41[k] * c(100) + r220[k] * c(99) + p220[k] * c(98);
            s240[k] = t41[k] * c(103) + r228[k] * c(102) + p228[k] * c(101);
            s164[k] = r144[k] * c(41) + r132[k] * c(42);
            s184[k] = r152[k] * c(56) + t40[k] * c(57);
            s196[k] = r172[k] * c(69) + t30[k] * c(70);
            s216[k] = r192[k] * c(81) + t33[k] * c(82);
            s168[k] = in[k] + r132[k] * c(51);
        }
        store(224, s224); store(232, s232); store(236, s236); store(240, s240);
        store(164, s164); store(184, s184); store(196, s196); store(216, s216);
        store(168, s168);
        pos = (pos - 16u) & mask;
    }
    r_rev_cursor_ = static_cast<int>(pos);
}

void Sgp2Effect::chorus_prefilter(double* in_l, double* in_r) {
    const double p73 = pf(16 * 73), p74 = pf(16 * 74), p75 = pf(16 * 75);
    const double p76 = pf(16 * 76), p77 = pf(16 * 77), p78 = pf(16 * 78);
    for (int i = 0; i < 64; ++i) {
        double* ch[2] = {&in_l[i], &in_r[i]};
        for (int c = 0; c < 2; ++c) {
            double x = *ch[c];
            double y1 = x * p74 + r_chor_pf_x_[c] * p73 +
                        r_chor_pf_y1_[c] * p75;
            double y2 = y1 * p77 + r_chor_pf_y1_[c] * p76 +
                        r_chor_pf_y2_[c] * p78;
            r_chor_pf_x_[c] = static_cast<float>(x);
            r_chor_pf_y1_[c] = static_cast<float>(y1);
            r_chor_pf_y2_[c] = static_cast<float>(y2);
            *ch[c] = y2;
        }
    }
}

void Sgp2Effect::chorus_kernel_a(const double* in_l, const double* in_r,
                                 double* out_l, double* out_r) {
    auto c = [&](int id) -> double { return static_cast<double>(pf(16 * id)); };
    auto delay_at = [&](int byte_off) -> int {
        int idx = (byte_off - 100) / 4;
        return (idx >= 0 && idx < static_cast<int>(delay_.size()))
                   ? delay_[idx] : 0;
    };
    const int d9 = delay_at(136), d27 = delay_at(208);
    const int d22 = delay_at(188), d14 = delay_at(156);
    const uint32_t v6 = 4u * (0x8000u - (static_cast<uint32_t>(d27) & ~3u));
    const uint32_t v7 = 4u * (0x8000u - (static_cast<uint32_t>(d22) & ~3u));
    uint32_t base_read_l = (d9 >= d27 + 4) ? (v6 + 4u * d27 - 4u * d9) : (v6 - 16u);
    uint32_t base_read_r = (d14 >= d22 + 4) ? (v7 + 4u * d22 - 4u * d14) : (v7 - 16u);
    const uint32_t mask = 0x1FFFCu;
    const int depth_l = r_chor_depth_l_;
    const int depth_r = r_chor_depth_r_;
    uint32_t cursor = static_cast<uint32_t>(r_chor_cursor_);
    for (int grp = 0; grp < 16; ++grp) {
        int phase = (r_chor_phase_ + r_chor_phase_inc_) & 0x7FFFFF;
        r_chor_phase_ = phase;
        auto lfo = [](int ph, int depth, uint32_t* off, double* frac) {
            uint32_t top = static_cast<uint32_t>(ph) >> 22;
            uint32_t shape = top ? 0x007FFFFFu : 0u;
            int64_t prod = static_cast<int64_t>(depth) *
                           static_cast<int64_t>(static_cast<uint32_t>(ph) ^ shape);
            *off = static_cast<uint32_t>((prod >> 20) & ~3LL);
            *frac = static_cast<double>(prod & 0x3FFFFF) * 0.00000023841858;
        };
        uint32_t mod_l = 0, mod_r = 0;
        double frac_l = 0.0, frac_r = 0.0;
        lfo(phase, depth_l, &mod_l, &frac_l);
        lfo((phase - r_chor_phase_off_r_) & 0x7FFFFF, depth_r, &mod_r, &frac_r);
        uint32_t addr_l = ((base_read_l - mod_l + cursor) & mask) >> 2;
        uint32_t prev_l = ((base_read_l - mod_l - 4u + cursor) & mask) >> 2;
        uint32_t addr_r = ((base_read_r - mod_r + cursor) & mask) >> 2;
        uint32_t prev_r = ((base_read_r - mod_r - 4u + cursor) & mask) >> 2;
        uint32_t store_l = ((v6 + cursor) & mask) >> 2;
        uint32_t store_r = ((v7 + cursor) & mask) >> 2;
        double wl[4], wr[4], il[4], ir[4];
        for (int k = 0; k < 4; ++k) {
            double r0l = chorus_ring_[(addr_l + k) & 0x7FFFu];
            double rpl = chorus_ring_[(prev_l + k) & 0x7FFFu];
            double r0r = chorus_ring_[(addr_r + k) & 0x7FFFu];
            double rpr = chorus_ring_[(prev_r + k) & 0x7FFFu];
            il[k] = r0l + (rpl - r0l) * frac_l;
            ir[k] = r0r + (rpr - r0r) * frac_r;
            const int n = grp * 4 + k;
            wl[k] = in_l[n] + in_r[n] * c(80) + il[k] * c(79);
            wr[k] = in_r[n] + ir[k] * c(66);
            out_l[n] = il[k] * c(96);
            out_r[n] = ir[k] * c(105);
        }
        for (int k = 0; k < 4; ++k) {
            chorus_ring_[(store_r + k) & 0x7FFFu] = static_cast<float>(wr[k]);
            chorus_ring_[(store_l + k) & 0x7FFFu] = static_cast<float>(wl[k]);
        }
        cursor = (cursor + 16u) & mask;
    }
    r_chor_cursor_ = static_cast<int>(cursor);
}

void Sgp2Effect::chorus_kernel_b(const double* in_l, const double* in_r,
                                 double* out_l, double* out_r) {
    auto c = [&](int id) -> double { return static_cast<double>(pf(16 * id)); };
    auto delay_at = [&](int byte_off) -> int {
        int idx = (byte_off - 100) / 4;
        return (idx >= 0 && idx < static_cast<int>(delay_.size()))
                   ? delay_[idx] : 0;
    };
    const int d9 = delay_at(136), d27 = delay_at(208);
    const int d22 = delay_at(188), d14 = delay_at(156);
    const int d19 = delay_at(176), d25 = delay_at(200);
    const uint32_t v7 = 4u * (0x8000u - (static_cast<uint32_t>(d27) & ~3u));
    const uint32_t v8 = 4u * (0x8000u - (static_cast<uint32_t>(d22) & ~3u));
    uint32_t base_l = (d9 >= d27 + 4) ? (v7 + 4u * d27 - 4u * d9) : (v7 - 16u);
    uint32_t base_r = (d14 >= d22 + 4) ? (v8 + 4u * d22 - 4u * d14) : (v8 - 16u);
    uint32_t tap2_l = (d19 >= d27 + 4) ? (v7 + 4u * d27 - 4u * d19) : (v7 - 16u);
    uint32_t tap2_r = (d25 >= d22 + 4) ? (v8 + 4u * d22 - 4u * d25) : (v8 - 16u);
    const uint32_t mask = 0x1FFFCu;
    uint32_t cursor = static_cast<uint32_t>(r_chor_cursor_);
    for (int grp = 0; grp < 16; ++grp) {
        int phase = (r_chor_phase_ + r_chor_phase_inc_) & 0x7FFFFF;
        r_chor_phase_ = phase;
        auto lfo = [](int ph, int depth, uint32_t* off, double* frac) {
            uint32_t top = static_cast<uint32_t>(ph) >> 22;
            uint32_t shape = top ? 0x007FFFFFu : 0u;
            int64_t prod = static_cast<int64_t>(depth) *
                           static_cast<int64_t>(static_cast<uint32_t>(ph) ^ shape);
            *off = static_cast<uint32_t>((prod >> 20) & ~3LL);
            *frac = static_cast<double>(prod & 0x3FFFFF) * 0.00000023841858;
        };
        uint32_t mod_l = 0, mod_r = 0, mod_c = 0;
        double frac_l = 0.0, frac_r = 0.0, frac_c = 0.0;
        lfo(phase, r_chor_depth_l_, &mod_l, &frac_l);
        lfo((phase - r_chor_phase_off_r_) & 0x7FFFFF, r_chor_depth_r_, &mod_r, &frac_r);
        lfo((phase - r_chor_phase_off2_) & 0x7FFFFF, r_chor_depth_c_, &mod_c, &frac_c);
        uint32_t al = ((base_l - mod_l + cursor) & mask) >> 2;
        uint32_t pl = ((base_l - mod_l - 4u + cursor) & mask) >> 2;
        uint32_t ar = ((base_r - mod_r + cursor) & mask) >> 2;
        uint32_t pr = ((base_r - mod_r - 4u + cursor) & mask) >> 2;
        uint32_t ctl = ((tap2_l - mod_c + cursor) & mask) >> 2;
        uint32_t cpl = ((tap2_l - mod_c - 4u + cursor) & mask) >> 2;
        uint32_t ctr = ((tap2_r - mod_c + cursor) & mask) >> 2;
        uint32_t cpr = ((tap2_r - mod_c - 4u + cursor) & mask) >> 2;
        uint32_t sl = ((v7 + cursor) & mask) >> 2;
        uint32_t sr = ((v8 + cursor) & mask) >> 2;
        double wl[4], wr[4], il[4], ir[4], cl[4], cr[4];
        for (int k = 0; k < 4; ++k) {
            double r0l = chorus_ring_[(al + k) & 0x7FFFu];
            double rpl = chorus_ring_[(pl + k) & 0x7FFFu];
            double r0r = chorus_ring_[(ar + k) & 0x7FFFu];
            double rpr = chorus_ring_[(pr + k) & 0x7FFFu];
            il[k] = r0l + (rpl - r0l) * frac_l;
            ir[k] = r0r + (rpr - r0r) * frac_r;
            double c0l = chorus_ring_[(ctl + k) & 0x7FFFu];
            double cplv = chorus_ring_[(cpl + k) & 0x7FFFu];
            double c0r = chorus_ring_[(ctr + k) & 0x7FFFu];
            double cprv = chorus_ring_[(cpr + k) & 0x7FFFu];
            cl[k] = c0l + (cplv - c0l) * frac_c;
            cr[k] = c0r + (cprv - c0r) * frac_c;
            const int n = grp * 4 + k;
            wl[k] = in_l[n] + in_r[n] * c(80) + il[k] * c(79);
            wr[k] = in_r[n] + ir[k] * c(66);
            out_l[n] = il[k] * c(96) + cl[k] * c(97);
            out_r[n] = ir[k] * c(105) + cr[k] * c(106);
        }
        for (int k = 0; k < 4; ++k) {
            chorus_ring_[(sr + k) & 0x7FFFu] = static_cast<float>(wr[k]);
            chorus_ring_[(sl + k) & 0x7FFFu] = static_cast<float>(wl[k]);
        }
        cursor = (cursor + 16u) & mask;
    }
    r_chor_cursor_ = static_cast<int>(cursor);
}

void Sgp2Effect::process_chunk(double* dry_l, double* dry_r,
                               const double* reverb_send,
                               const double* chorus_send_l,
                               const double* chorus_send_r,
                               uint64_t effect_sample_pos) {
    const int block_index = static_cast<int>(effect_sample_pos / 512u);
    auto ramp_coeff = [&](double target) {
        const double step = 5.0 / 64.0;
        if (target < 0.0) {
            const double v = -step * block_index;
            return v <= target ? target : v;
        }
        return target;
    };
    const double dry_scale_l = static_cast<double>(pf(16 * 190));
    const double dry_scale_r = static_cast<double>(pf(16 * 1));
    const double rev_coeff = ramp_coeff(static_cast<double>(pf(16 * 17)));
    const double cho_coeff_l = ramp_coeff(static_cast<double>(pf(16 * 2)));
    const double cho_coeff_r = ramp_coeff(static_cast<double>(pf(16 * 5)));
    double rev_send[64], cho_l[64], cho_r[64];
    for (int i = 0; i < 64; ++i) {
        dry_l[i] *= dry_scale_l;
        dry_r[i] *= dry_scale_r;
        rev_send[i] = reverb_send[i] * rev_coeff;
        cho_l[i] = chorus_send_l[i] * cho_coeff_l;
        cho_r[i] = chorus_send_r[i] * cho_coeff_r;
    }
    constexpr double kHot = 1.0 / 8192.0;
    auto hot1 = [](const double* a, double th) {
        for (int i = 0; i < 64; ++i)
            if (std::fabs(a[i]) >= th) return true;
        return false;
    };
    auto hot2 = [](const double* a, const double* b, double th) {
        for (int i = 0; i < 64; ++i)
            if (std::fabs(a[i]) >= th || std::fabs(b[i]) >= th) return true;
        return false;
    };
    double out_l[64], out_r[64];
    bool reverb_feed_hot = false;
    if (chorus_enabled()) {
        if (!chorus_mix_latched_ && hot2(cho_l, cho_r, kHot)) {
            chorus_gate_latched_ = true;
            chorus_quiet_counter_ = 0;
        }
        if (chorus_gate_latched_) {
            chorus_prefilter(cho_l, cho_r);
            if (algo_chorus_ == 4 || algo_chorus_ == 5 ||
                algo_chorus_ == 6 || algo_chorus_ == 13)
                chorus_kernel_b(cho_l, cho_r, out_l, out_r);
            else
                chorus_kernel_a(cho_l, cho_r, out_l, out_r);
            bool do_mix = false;
            if (hot2(out_l, out_r, kHot)) {
                chorus_mix_latched_ = true;
                chorus_quiet_counter_ = 0;
                do_mix = true;
            } else if (chorus_quiet_counter_ >= 512) {
                chorus_mix_latched_ = false;
            } else {
                chorus_mix_latched_ = true;
                ++chorus_quiet_counter_;
                do_mix = true;
            }
            if (do_mix) {
                const double old_gain = chorus_return_gain_;
                const double ret = static_cast<double>(pf(16 * 11));
                const double next_gain =
                    std::min(1.0, old_gain * static_cast<double>(r_smooth_) + ret);
                chorus_return_gain_ = next_gain;
                const double step = (next_gain - old_gain) * 0.015625;
                const double ret_l = static_cast<double>(pf(16 * 23));
                const double ret_r = static_cast<double>(pf(16 * 14));
                const double send_l = static_cast<double>(pf(16 * 18));
                const double send_r = static_cast<double>(pf(16 * 19));
                for (int i = 0; i < 64; ++i) {
                    const double gain = old_gain + step * i;
                    dry_l[i] += gain * ret_l * out_l[i];
                    dry_r[i] += gain * ret_r * out_r[i];
                    if (reverb_enabled()) {
                        rev_send[i] += gain * (send_l * out_l[i] +
                                               send_r * out_r[i]);
                    }
                }
                reverb_feed_hot = hot1(rev_send, kHot);
            }
        }
    }
    (void)reverb_feed_hot;
    if (reverb_enabled()) {
        if (!reverb_mix_latched_ && hot1(rev_send, kHot)) {
            reverb_gate_latched_ = true;
            reverb_quiet_counter_ = 0;
        }
        if (reverb_gate_latched_) {
            reverb_kernel(rev_send, out_l, out_r);
            bool do_mix = false;
            if (hot2(out_l, out_r, kHot)) {
                reverb_mix_latched_ = true;
                reverb_quiet_counter_ = 0;
                do_mix = true;
            } else if (reverb_quiet_counter_ >= 2048) {
                reverb_mix_latched_ = false;
            } else {
                reverb_mix_latched_ = true;
                ++reverb_quiet_counter_;
                do_mix = true;
            }
            if (do_mix) {
                const double old_gain = reverb_return_gain_;
                const double ret = static_cast<double>(pf(16 * 11));
                const double next_gain =
                    std::min(1.0, old_gain * static_cast<double>(r_smooth_) + ret);
                reverb_return_gain_ = next_gain;
                const double step = (next_gain - old_gain) * 0.015625;
                for (int i = 0; i < 64; ++i) {
                    const double gain = old_gain + step * i;
                    dry_l[i] += gain * out_l[i];
                    dry_r[i] += gain * out_r[i];
                }
            }
        }
    }
}

}  // namespace sxg::sgp2
