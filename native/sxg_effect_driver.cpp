#include "sxg_effect_driver.hpp"

#include "sxg_effect_tables.inc"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>

namespace sxg {
namespace {

constexpr uint32_t kTblBase = effect_tables::kBaseVa;

inline const uint8_t* tbl(uint32_t va) {
    return effect_tables::kBlob + (va - kTblBase);
}
inline uint8_t t8(uint32_t va) { return tbl(va)[0]; }
inline int8_t ti8(uint32_t va) { return static_cast<int8_t>(t8(va)); }
inline uint16_t t16(uint32_t va) {
    uint16_t v;
    std::memcpy(&v, tbl(va), sizeof(v));
    return v;
}
inline int16_t ti16(uint32_t va) {
    int16_t v;
    std::memcpy(&v, tbl(va), sizeof(v));
    return v;
}
inline uint32_t t32(uint32_t va) {
    uint32_t v;
    std::memcpy(&v, tbl(va), sizeof(v));
    return v;
}
inline int32_t ti32(uint32_t va) {
    int32_t v;
    std::memcpy(&v, tbl(va), sizeof(v));
    return v;
}
inline float tf32(uint32_t va) {
    float v;
    std::memcpy(&v, tbl(va), sizeof(v));
    return v;
}
// Table accessor that permits negative indices (used for the half-size
// filter tables addressed backwards from unk_4C9F8 / unk_4CA60).
inline float tf32_at(int32_t va) {
    float v;
    std::memcpy(&v, tbl(static_cast<uint32_t>(va)), sizeof(v));
    return v;
}
inline uint16_t t16_at(int32_t va) {
    uint16_t v;
    std::memcpy(&v, tbl(static_cast<uint32_t>(va)), sizeof(v));
    return v;
}
inline int16_t ti16_at(int32_t va) {
    int16_t v;
    std::memcpy(&v, tbl(static_cast<uint32_t>(va)), sizeof(v));
    return v;
}
inline uint8_t t8_at(int32_t va) {
    return tbl(static_cast<uint32_t>(va))[0];
}

inline float bit_float(uint32_t bits) {
    float f;
    std::memcpy(&f, &bits, sizeof(f));
    return f;
}
inline uint32_t float_bits(float f) {
    uint32_t u;
    std::memcpy(&u, &f, sizeof(u));
    return u;
}

// sub_27FAD: (int) truncation of a float.
inline int16_t trunc_i16(float v) {
    return static_cast<int16_t>(static_cast<int32_t>(v));
}
// sub_27FDC: returns (float)(a / b).
inline double div_f32(float a, float b) {
    return static_cast<double>(static_cast<float>(a / b));
}
// x87 comparison flags used by the decompiler's rounding sequence: the
// original adds +0.5 for non-negative values and -0.5 for negative values.
inline float round_half(float v) {
    return v < 0.0f ? v - 0.5f : v + 0.5f;
}

inline const uint8_t* routing_ptr(uint32_t va) {
    return effect_tables::kRoutingBlob + (va - effect_tables::kRoutingBaseVa);
}
inline int routing8(uint32_t va) {
    return static_cast<int>(*routing_ptr(va));
}
inline int16_t routing16(uint32_t va) {
    int16_t v;
    std::memcpy(&v, routing_ptr(va), sizeof(v));
    return v;
}
inline int routing_gain(int arg) {
    if (arg < 0) arg = 0;
    if (arg > 127) arg = 127;
    return routing16(0x50008u + 2u * static_cast<uint32_t>(arg));
}
inline int routing_atten(int value) {
    if (value < 0) value = 0;
    if (value > 127) value = 127;
    return routing8(0x4FA60u + static_cast<uint32_t>(value));
}
inline int routing_pan0(int pan) {
    if (pan < 0) pan = 0;
    if (pan > 127) pan = 127;
    return routing8(0x50108u + static_cast<uint32_t>(pan));
}
inline int routing_pan1(int pan) {
    if (pan < 0) pan = 0;
    if (pan > 127) pan = 127;
    return routing8(0x50188u - static_cast<uint32_t>(pan));
}

constexpr uint32_t kWordCB910 = 0xCB910;
constexpr uint32_t kWordCBA90 = 0xCBA90;

}  // namespace

EffectDriver::EffectDriver() {
    // Smoothing/parameter words are queued once per block or control change;
    // keep the event queue allocation-free in steady-state rendering.
    effect_events_.reserve(64);
    reset(3);
}

uint8_t* EffectDriver::p(uint32_t addr) {
    return mem_.data() + (addr - kMemBase);
}
const uint8_t* EffectDriver::p(uint32_t addr) const {
    return mem_.data() + (addr - kMemBase);
}
uint8_t EffectDriver::r8(uint32_t addr) const { return *p(addr); }
void EffectDriver::w8(uint32_t addr, uint8_t v) { *p(addr) = v; }
uint16_t EffectDriver::r16(uint32_t addr) const {
    uint16_t v;
    std::memcpy(&v, p(addr), sizeof(v));
    return v;
}
void EffectDriver::w16(uint32_t addr, uint16_t v) {
    std::memcpy(p(addr), &v, sizeof(v));
}
int16_t EffectDriver::ri16(uint32_t addr) const {
    return static_cast<int16_t>(r16(addr));
}
uint32_t EffectDriver::r32(uint32_t addr) const {
    uint32_t v;
    std::memcpy(&v, p(addr), sizeof(v));
    return v;
}
void EffectDriver::w32(uint32_t addr, uint32_t v) {
    std::memcpy(p(addr), &v, sizeof(v));
}
int32_t EffectDriver::ri32(uint32_t addr) const {
    return static_cast<int32_t>(r32(addr));
}
float EffectDriver::rf(uint32_t addr) const {
    float v;
    std::memcpy(&v, p(addr), sizeof(v));
    return v;
}
void EffectDriver::wf(uint32_t addr, float v) {
    std::memcpy(p(addr), &v, sizeof(v));
}
float EffectDriver::read_f32(uint32_t addr) const { return rf(addr); }
int32_t EffectDriver::read_i32(uint32_t addr) const { return ri32(addr); }
uint16_t EffectDriver::get_param(int which, int index) const {
    if (index < 0 || index >= 16) return 0;
    return param_word(which, index);
}
uint16_t EffectDriver::get_applied_word(int id) const {
    if (id < 0 || id >= 256) return 0;
    return r16(0xCEB58u + 2u * static_cast<uint32_t>(id));
}
bool EffectDriver::was_word_applied(int id) const {
    if (id < 0 || id >= 256) return false;
    return applied_mask_[static_cast<std::size_t>(id)] != 0;
}
uint8_t EffectDriver::applied_family(int id) const {
    if (id < 0 || id >= 256) return 0;
    return applied_family_[static_cast<std::size_t>(id)];
}
uint8_t EffectDriver::applied_index(int id) const {
    if (id < 0 || id >= 256) return 0;
    return applied_index_[static_cast<std::size_t>(id)];
}
uint16_t EffectDriver::get_target_word(int id) const {
    if (id < 0 || id >= 256) return 0;
    return r16(0xCB910u + 2u * static_cast<uint32_t>(id));
}
void EffectDriver::start_mode2_smoothing_words() {
    struct StartupWord {
        uint16_t id;
        uint16_t pre_drain;
    };
    static constexpr StartupWord kStartupWords[] = {
        {2, 0x264}, {4, 0x380}, {5, 0x264}, {7, 0x380}, {17, 0x300},
    };
    for (const StartupWord& entry : kStartupWords) {
        const uint16_t current = get_applied_word(entry.id);
        if (current == 0 || current == entry.pre_drain) {
            effect_events_.push_back(EffectWordEvent{
                entry.id, 0x3FC, 0, r8(0xCB908), r8(0xCB90B)});
            w16(0xCEB58u + 2u * static_cast<uint32_t>(entry.id), 0x3FC);
        }
    }
}
bool EffectDriver::step_mode2_smoothing_words() {
    // Only the startup routing words fade from 0x3FC toward their template
    // targets.  All other word updates (parameter/type/route changes) are
    // applied immediately through sub_282F6 and must not be slewed here.
    static constexpr uint16_t kStartupFadeIds[] = {2, 4, 5, 7, 17};
    bool changed = false;
    for (uint16_t id : kStartupFadeIds) {
        const uint16_t target = get_target_word(id);
        const uint16_t applied = get_applied_word(id);
        if (applied == target) continue;
        uint16_t next = applied;
        if (applied > target) {
            next = static_cast<uint16_t>(
                applied - target <= 4 ? target : applied - 4);
        } else {
            next = static_cast<uint16_t>(
                target - applied <= 4 ? target : applied + 4);
        }
        effect_events_.push_back(EffectWordEvent{
            id, next, 0, r8(0xCB908), r8(0xCB90B)});
        w16(0xCEB58u + 2u * static_cast<uint32_t>(id), next);
        // Apply the startup fade through sub_21106 as well so mode-1
        // coefficients (including CBBC8/CBBD4) follow the same fade.
        f21106(id, next);
        changed = true;
    }
    return changed;
}

int EffectDriver::sample_rate_code() const { return r8(0xCBB90); }
uint8_t EffectDriver::reverb_type() const { return r8(0xCB909); }
uint8_t EffectDriver::chorus_type() const { return r8(0xCB90A); }
uint8_t EffectDriver::variation_family() const { return r8(0xCB908); }
uint8_t EffectDriver::variation_index() const { return r8(0xCB90B); }
bool EffectDriver::variation_active() const {
    return r8(0xCB908) != 0 || r8(0xCB90B) != 0;
}

uint32_t EffectDriver::param_base(int which) const {
    return 0xCBB10 + 0x20u * static_cast<uint32_t>(which);
}
uint16_t EffectDriver::param_word(int which, int index) const {
    if (index < 0 || index >= 16) return 0;
    return r16(param_base(which) + 2u * static_cast<uint32_t>(index));
}
void EffectDriver::set_param_word(int which, int index, uint16_t value) {
    if (index < 0 || index >= 16) return;
    w16(param_base(which) + 2u * static_cast<uint32_t>(index), value);
}

void EffectDriver::reset(int sample_rate_code) {
    mem_.fill(0);
    routing_43_mode_ = false;
    resetting_ = true;
    effect_events_.clear();
    applied_mask_.fill(0);
    applied_family_.fill(0);
    applied_index_.fill(0);
    insertion_routing_target_.fill(0);
    insertion_routing_current_.fill(0);
    shadow_chorus_return_ = 64;
    shadow_chorus_pan_ = 64;
    shadow_chorus_send_reverb_ = 0;
    shadow_variation_return_ = 64;
    shadow_variation_pan_ = 64;
    shadow_variation_send_reverb_ = 0;
    shadow_variation_send_chorus_ = 0;
    shadow_variation_connection_ = 0;
    // The driver constructor (sub_2069C) initializes the shared effect-3
    // template with effect rate code 1 (22.05 kHz); the normal command-5
    // sample-rate switch later only changes byte_CBB90.  Reproduce that
    // ordering so the effect-3 coefficient values match the original.
    w8(0xCBB90, 1);
    w8(0xCBB93, 0);
    w16(0xCB90C, 0x6000);
    w16(0xCB90E, 0x8000);
    e980(3);
    {
        static const uint16_t kEffect3Defaults[16] = {
            0x40, 0x40, 0x40, 0x40, 0x00, 0x40, 0x7f, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
        };
        for (int i = 0; i < 16; ++i) set_param_word(3, i, kEffect3Defaults[i]);
    }
    f363(3);
    // sub_1F2BB(0xFF, 0): reverb/chorus mix defaults.
    w16(0xCB926, static_cast<uint16_t>(512u - r32(0xCB928)));
    const uint16_t v2 = static_cast<uint16_t>(512u - r32(0xCB9C0));
    w16(0xCBA88, static_cast<uint16_t>(512u - r32(0xCBA8A)));
    w16(0xCB9BE, v2);
    f243(3, tbl(0x4C4E0));
    reset_dsp_state(3);

    w8(0xCBB90, static_cast<uint8_t>(sample_rate_code));
    // Normal command 14/9 startup arms the three default effect types.
    set_reverb_type(1);
    set_chorus_type(1);
    set_variation_type(0, 1);
    // Effect-3 template routing (steady-state values after the driver's
    // startup coefficient smoothing completes).
    e1fd(255);
    static const uint8_t kRoutingIds[] = {
        3, 4, 6, 7, 14, 15, 18, 19, 20, 21, 23, 24, 71, 72, 83, 84
    };
    f243(static_cast<int>(sizeof(kRoutingIds)), kRoutingIds);
    resetting_ = false;
}

void EffectDriver::set_sample_rate_code(int code) {
    if (code < 0 || code > 3) return;
    w8(0xCBB90, static_cast<uint8_t>(code));
}

void EffectDriver::set_routing_43_mode(bool enabled) {
    if (routing_43_mode_ == enabled) return;
    routing_43_mode_ = enabled;
    apply_connection_routing_targets();
}

void EffectDriver::refresh_rate_mix_defaults() {
    e980(3);
    for (int which = 0; which < 3; ++which) reset_mix_balance(which);
    // XG System On clears the variation connection routing applied words
    // before the active mix complements are restored.
    f282f6(24, 0);
    f282f6(15, 0);
    for (int which = 0; which < 3; ++which) refresh_mix_balance(which);
}

void EffectDriver::reset_mix_balance(int which) {
    static constexpr uint8_t kMixIds[3] = {11, 87, 188};
    if (which < 0 || which >= 3) return;
    w16(kWordCB910 + 2u * static_cast<std::uint32_t>(kMixIds[which]), 0);
    f282f6(kMixIds[which], 0);
}

void EffectDriver::refresh_mix_balance(int which) {
    static constexpr uint8_t kMixIds[3] = {11, 87, 188};
    static constexpr uint8_t kCompIds[3] = {12, 88, 189};
    if (which < 0 || which >= 3) return;
    const bool active =
        which == 0 ? r8(0xCB909) != 0
                   : (which == 1 ? r8(0xCB90A) != 0
                                 : !(r8(0xCB908) == 0 && r8(0xCB90B) == 0));
    const std::uint16_t word = active
        ? static_cast<std::uint16_t>(
              512u - r16(kWordCB910 + 2u * static_cast<std::uint32_t>(kCompIds[which])))
        : 0;
    w16(kWordCB910 + 2u * static_cast<std::uint32_t>(kMixIds[which]), word);
    f282f6(kMixIds[which], word);
}

void EffectDriver::reset_dsp_state(int which) {
    // Equivalent to sub_20975/sub_211A4 dynamic accumulator clears.  Only
    // the accumulator globals are cleared; coefficient state is retained.
    auto clear = [&](uint32_t base, int count) {
        for (int i = 0; i < count; ++i) wf(base + 4u * static_cast<uint32_t>(i), 0.0f);
    };
    if (which == 0 || which == 1 || which == 2 || which == 3) {
        // Clear the shared runtime accumulator block CC000..CC06C.
        for (uint32_t a = 0xCC000; a <= 0xCC068; a += 4) wf(a, 0.0f);
    }
    if (which == 1) {
        clear(0xCBFDC, 10);  // CBFFC..CBFDC
    } else if (which == 2) {
        clear(0xCBFB8, 18);  // CBFB8..CBFFC
    } else if (which == 0 || which == 3) {
        clear(0xCBFB8, 18);
        clear(0xCBFDC, 10);
    }
    // MMX table accumulator (sub_211A4).
    if (which == 0) clear(0xCC750, 14);
    else if (which == 1) clear(0xCC788, 6);
    else if (which == 2 || which == 0xFF) clear(0xCC7A0, 30);
}

// ---------------------------------------------------------------------------
// Small conversion helpers

int16_t EffectDriver::f1ee5c(uint16_t a1) const {
    switch (sample_rate_code()) {
        case 0: return static_cast<int16_t>((18063 * static_cast<int32_t>(a1)) >> 12);
        case 1: return static_cast<int16_t>((18063 * static_cast<int32_t>(a1)) >> 13);
        case 2: return static_cast<int16_t>((18063 * static_cast<int32_t>(a1)) >> 14);
        case 3: return static_cast<int16_t>((54189 * static_cast<int32_t>(a1)) >> 14);
        default: return 0;
    }
}

int16_t EffectDriver::f1ee34(int a1) const {
    return static_cast<int16_t>(((125 * (a1 - 64)) >> 4) & 0x3FF);
}

int16_t EffectDriver::f1ee48(int a1) const {
    return static_cast<int16_t>(((94 * (a1 - 64)) >> 4) & 0x3FF);
}

int16_t EffectDriver::f1eeb4(uint16_t a1) const {
    switch (sample_rate_code()) {
        case 0: return static_cast<int16_t>((28901 * static_cast<int32_t>(a1)) >> 16);
        case 1: return static_cast<int16_t>((28901 * static_cast<int32_t>(a1)) >> 17);
        case 2: return static_cast<int16_t>((28901 * static_cast<int32_t>(a1)) >> 18);
        case 3: return static_cast<int16_t>((86703 * static_cast<int32_t>(a1)) >> 18);
        default: return 0;
    }
}

int16_t EffectDriver::f1ef0c(int16_t a1) const {
    return static_cast<int16_t>((static_cast<int32_t>(a1) * static_cast<int>(t8(0x4B690 + (r8(0xCB90A) & 0xFFu)))) >> 6);
}

int16_t EffectDriver::f1ef28(int16_t a1) const {
    const int idx = 23 * static_cast<int>(r8(0xCB908)) + static_cast<int>(r8(0xCB90B));
    return static_cast<int16_t>((static_cast<int32_t>(a1) * static_cast<int>(t8(0x4B6A8u + static_cast<uint32_t>(idx)))) >> 6);
}

// ---------------------------------------------------------------------------
// Coefficient write pipeline (mode-1 x87 path)

void EffectDriver::f20d88(uint16_t id) {
    double v1 = 4.0;
    const int code = r8(0xCBB90);
    if (code != 0) {
        switch (code) {
            case 1:
                wf(0xCC370, 2.0f);
                w32(0xCC374, 1149239296u);  // 1024.0
                break;
            case 2:
                wf(0xCC370, 4.0f);
                w32(0xCC374, 1140850688u);  // 512.0
                break;
            case 3:
                wf(0xCC370, static_cast<float>(div_f32(4.0f, 3.0f)));
                w32(0xCC374, 1153433600u);  // 1536.0
                break;
            default:
                break;
        }
    } else {
        w32(0xCC374, 1157627904u);  // 2048.0
        wf(0xCC370, 1.0f);
    }

    auto coeff = [&](int idx) -> float {
        return rf(0xCC070u + 4u * static_cast<uint32_t>(idx));
    };
    auto set_coeff = [&](int idx, float v) {
        wf(0xCBBB8u + 4u * static_cast<uint32_t>(idx), v);
    };

    const float cc370 = rf(0xCC370);
    const float cc374 = rf(0xCC374);

    if (id > 0x1A) {
        if (id != 40 && id != 55) {
            if (id == 190) {
                wf(0xCBEB0, rf(0xCC0C8) * rf(0xCC368));
                return;
            }
            // Other ids > 0x1A fall through to the family switch below.
        } else {
            const float v7 = bit_float(r32(0xCC374));
            set_coeff(id, static_cast<float>(static_cast<double>(v7) *
                                             static_cast<double>(coeff(id))));
            return;
        }
    } else {
        switch (id) {
            case 1:
            case 0x0D:
                wf(0xCBBBC, rf(0xCC0A4) * rf(0xCC074));
                return;
            case 9:
                set_coeff(9, static_cast<float>(static_cast<double>(cc370) *
                                                static_cast<double>(coeff(9)) * v1));
                return;
            case 0x1A: {
                const float v7 = bit_float(r32(0xCC374));
                set_coeff(0x1A, static_cast<float>(static_cast<double>(v7) *
                                                   static_cast<double>(coeff(0x1A))));
                return;
            }
            default:
                break;
        }
    }

    if (id == 22) {
        wf(0xCBEB0, rf(0xCC0C8) * rf(0xCC368));
        return;
    }

    const int family = r8(0xCB908);
    if (family == 0) {
        switch (id) {
            case 0x6D:
            case 0x70: {
                wf(0xCBEB4, rf(0xCC230) * rf(0xCC224) * rf(0xCC24C) * cc370 *
                                 static_cast<float>(v1));
                return;
            }
            case 0x71:
            case 0x7B:
            case 0x8A:
            case 0x8F: {
                const float v = static_cast<float>(
                    1.0 - static_cast<double>(cc370) * static_cast<double>(coeff(id)) * v1);
                set_coeff(id, v >= 0.0f ? v : 0.0f);
                return;
            }
            case 0x72:
            case 0x7C:
            case 0x8B:
            case 0x90: {
                const float v = static_cast<float>(
                    v1 * (static_cast<double>(cc370) * static_cast<double>(coeff(id))));
                set_coeff(id, v <= 1.0f ? v : 1.0f);
                return;
            }
            case 0x75:
            case 0x76:
            case 0x85:
            case 0x86:
            case 0x95:
            case 0x96:
            case 0xA5: {
                set_coeff(id, static_cast<float>(static_cast<double>(cc374) *
                                                 static_cast<double>(coeff(id))));
                return;
            }
            case 0x77: {
                set_coeff(id, static_cast<float>(
                    static_cast<double>(cc370) * static_cast<double>(coeff(id)) * v1));
                wf(0xCBEB4, rf(0xCC230) * rf(0xCC224) * rf(0xCC24C) * cc370 *
                                 static_cast<float>(v1));
                return;
            }
            default:
                return;
        }
    }
    if (family == 1) {
        if (id == 121) {
            set_coeff(id, static_cast<float>(static_cast<double>(cc370) *
                                             static_cast<double>(coeff(id))));
            return;
        }
        if (id > 0x81 && ((id >= 0x82 && id <= 0x83) ||
                          (id >= 0x9D && id <= 0x9E))) {
            set_coeff(id, static_cast<float>(static_cast<double>(coeff(id)) * 8.0));
        }
        return;
    }
    if (family == 2) {
        if (id == 118 || id == 122 || id == 125 || id == 128) {
            wf(0xCBD90, rf(0xCC270) * rf(0xCC264) * rf(0xCC258) * rf(0xCC248));
            return;
        }
        if (id <= 0x90) return;
        if (id > 0x96) {
            if (id == 161) {
                w32(0xCBE3C, r32(0xCC2F4));
            }
            return;
        }
        wf(0xCBEB4, rf(0xCC2C8) + rf(0xCC2C4) + rf(0xCC2C0) + rf(0xCC2BC) +
                        rf(0xCC2B8) + rf(0xCC2B4));
        return;
    }
    if (family == 3) {
        if (id == 126) {
            wf(0xCBDB0, static_cast<float>(static_cast<double>(cc370) *
                                            static_cast<double>(rf(0xCC268)) * v1));
            wf(0xCBEB4, static_cast<float>(static_cast<double>(cc370) *
                                             static_cast<double>(tf32(0x4CFCCu))));
            return;
        }
        if (id > 0x85 && id <= 0x87) {
            set_coeff(id, static_cast<float>(static_cast<double>(coeff(id)) * 8.0));
        }
        return;
    }
}

void EffectDriver::f21106(uint16_t id, uint16_t word) {
    const int family = r8(0xCB908);
    const int8_t conv = ti8(0x4CBC0u + 192u * static_cast<uint32_t>(family) + id);
    if (conv == -1) return;
    const uint16_t w = word & 0x3FF;
    double result;
    if (conv == 2) {
        const int hi = w >> 7;
        const int lo = w & 0x7F;
        double s;
        if (hi == 7) {
            s = 0.0078125;
        } else {
            s = static_cast<double>(1 << hi) * 0.00000023841858f;
        }
        result = s * static_cast<double>(lo);
    } else {
        uint16_t signed_w = w;
        if (signed_w > 0x200) signed_w |= 0xFC00;
        result = static_cast<double>(static_cast<int16_t>(signed_w)) * 0.001953125;
        if (conv == 1) result *= 4.0;
    }
    const float value = static_cast<float>(result);
    wf(0xCC070u + 4u * id, value);
    wf(0xCBBB8u + 4u * id, value);
    f20d88(id);
}

void EffectDriver::f20cf3(uint16_t id, uint16_t word) {
    const int family = r8(0xCB908);
    if (ti8(0x4CEC0u + 64u * static_cast<uint32_t>(family) + id) != -1) {
        w32(0xCBEB8u + 4u * id, word);
    }
}

void EffectDriver::f282f6(uint16_t id, uint16_t word) {
    effect_events_.push_back(EffectWordEvent{
        id, word, 0, r8(0xCB908), r8(0xCB90B)});
    w16(0xCEB58u + 2u * static_cast<uint32_t>(id), word);
    if (id < 256) {
        applied_mask_[id] = 1;
        applied_family_[id] = r8(0xCB908);
        applied_index_[id] = r8(0xCB90B);
    }
    f21106(id, word);
}

void EffectDriver::f28320(uint16_t id, uint16_t word) {
    effect_events_.push_back(EffectWordEvent{
        id, word, 1, r8(0xCB908), r8(0xCB90B)});
    f20cf3(id, word);
}

void EffectDriver::f243(int count, const uint8_t* ids) {
    if (r8(0xCBB93) != 0 || count == 0) return;
    for (int i = 0; i < count; ++i) {
        const uint8_t id = ids[i];
        f282f6(id, r16(kWordCB910 + 2u * id));
    }
}

void EffectDriver::f27f(int count, const uint8_t* ids) {
    if (r8(0xCBB93) != 0 || count == 0) return;
    for (int i = 0; i < count; ++i) {
        const uint8_t id = ids[i];
        f28320(id, r16(kWordCBA90 + 2u * id));
    }
}

// ---------------------------------------------------------------------------
// Template loading / defaults

void EffectDriver::e980(int which) {
    const uint8_t* ids_first = nullptr;
    int first_count = 0;
    const uint8_t* ids_second = nullptr;
    int second_count = 0;
    uint32_t data_va = 0;

    if (which == 0) {
        const int type = r8(0xCB909);
        data_va = 0x49AF0u + 144u * t8(0x4B28Cu + static_cast<uint32_t>(type));
        ids_first = tbl(0x4C9B0);
        first_count = 45;
        ids_second = tbl(0x4C9E0);
        second_count = 27;
    } else if (which == 1) {
        const int type = r8(0xCB90A);
        data_va = 0x49D30u + 76u * t8(0x4B2A0u + static_cast<uint32_t>(type));
        ids_first = tbl(0x4C9FC);
        first_count = 28;
        // sub_1E980 passes &unk_4C9FC for both the first and second
        // chorus copies (the second copy takes its first ten IDs).
        ids_second = tbl(0x4C9FC);
        second_count = 10;
    } else if (which == 2) {
        const int family = r8(0xCB908);
        const int index = r8(0xCB90B);
        uint32_t map_va = 0x4B2B8u;
        uint32_t table_va = 0x49F48u;
        if (family == 1) {
            map_va = 0x4B2D0u;
            table_va = 0x4A868u;
        } else if (family == 2) {
            map_va = 0x4B2D4u;
            table_va = 0x4AAE8u;
        } else if (family == 3) {
            map_va = 0x4B2E0u;
            table_va = 0x4AE38u;
        }
        data_va = table_va + 212u * t8(map_va + static_cast<uint32_t>(index));
        ids_first = tbl(0x4CA28);
        first_count = 79;
        ids_second = nullptr;  // generated below (string 0x24..0x3E)
        second_count = 27;
    } else {
        data_va = 0x4B25Cu;
        ids_first = tbl(0x4CA94);
        first_count = 23;
        second_count = 0;
    }

    const uint8_t* src = tbl(data_va);
    int off = 0;
    for (int i = 0; i < first_count; ++i) {
        uint16_t w;
        std::memcpy(&w, src + off, 2);
        off += 2;
        w16(kWordCB910 + 2u * ids_first[i], w);
    }
    if (second_count > 0) {
        for (int i = 0; i < second_count; ++i) {
            uint16_t w;
            std::memcpy(&w, src + off, 2);
            off += 2;
            const uint8_t id = (which == 2)
                ? static_cast<uint8_t>(0x24 + i)
                : ids_second[i];
            w16(kWordCBA90 + 2u * id, w);
        }
    }

    if (which == 3) {
        const int code = r8(0xCBB90);
        uint16_t val = 504;
        if (code == 1) val = 496;
        else if (code == 2) val = 480;
        else if (code == 3) val = 500;
        w16(0xCBA8A, val);
        w16(0xCB9C0, val);
        w16(0xCB928, val);
    }
}

void EffectDriver::e631(int which) {
    if (which == 0) {
        const int type = r8(0xCB909);
        const uint8_t* src = tbl(0x487D0u + 32u * static_cast<uint32_t>(type));
        for (int i = 0; i < 16; ++i) {
            uint16_t w;
            std::memcpy(&w, src + 2 * i, 2);
            set_param_word(0, i, w);
        }
    } else if (which == 1) {
        const int type = r8(0xCB90A);
        const uint8_t* src = tbl(0x48A30u + 32u * static_cast<uint32_t>(type));
        for (int i = 0; i < 16; ++i) {
            uint16_t w;
            std::memcpy(&w, src + 2 * i, 2);
            set_param_word(1, i, w);
        }
    } else if (which == 2) {
        const int family = r8(0xCB908);
        const int index = r8(0xCB90B);
        uint32_t table_va = 0x48CD0u;
        if (family == 1) table_va = 0x48FB0u;
        else if (family == 2) table_va = 0x49010u;
        else if (family == 3) table_va = 0x49130u;
        const uint8_t* src = tbl(table_va + 32u * static_cast<uint32_t>(index));
        for (int i = 0; i < 16; ++i) {
            uint16_t w;
            std::memcpy(&w, src + 2 * i, 2);
            set_param_word(2, i, w);
        }
    } else {
        for (int i = 0; i < 16; ++i) set_param_word(3, i, 0x40);
    }
}

void EffectDriver::f363(int which) {
    static const uint8_t kVarSecondIds[] = {
        0x24,0x25,0x26,0x27,0x28,0x29,0x2a,0x2b,0x2c,0x2d,0x2e,0x2f,
        0x30,0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x38,0x39,0x3a,0x3b,
        0x3c,0x3d,0x3e
    };
    if (which == 0) {
        f27f(27, tbl(0x4C9E0));
        f243(45, tbl(0x4C9B0));
    } else if (which == 1) {
        f27f(10, tbl(0x4CA18));
        f243(28, tbl(0x4C9FC));
    } else if (which == 2) {
        f27f(27, kVarSecondIds);
        f243(79, tbl(0x4CA28));
    } else {
        f243(23, tbl(0x4CA94));
    }
}

// Aliases used by set_*_type below.
void EffectDriver::f1e980(int which) { e980(which); }
void EffectDriver::f1e631(int which) { e631(which); }
void EffectDriver::f1f363(int which) { f363(which); }

// ---------------------------------------------------------------------------
// Small coefficient helpers

void EffectDriver::f20264(uint8_t a1, const uint8_t* ids) {
    w16(kWordCB910 + 2u * ids[0], t16(0x4CAC0u + 2u * static_cast<uint32_t>(a1)));
    f243(1, ids);
}

void EffectDriver::f202bf(uint8_t a1, const uint8_t* ids) {
    w16(kWordCB910 + 2u * ids[0],
        static_cast<uint16_t>((static_cast<int>(a1) << 7) / 127));
    f243(1, ids);
}

void EffectDriver::f2028b(uint8_t a1, const uint8_t* ids) {
    const int v = static_cast<int>(a1);
    const int expr = ((64 - v) << 9) / 60;
    w16(kWordCB910 + 2u * ids[0], static_cast<uint16_t>(expr & 0x3FF));
    f243(1, ids);
}

void EffectDriver::f20102(int a1, int a2, int a3, const uint8_t* a4) {
    const float v23 = tf32(0x4C7F8u + 4u * static_cast<uint32_t>(a3 & 0xFF));
    float v4 = 0.0f;
    float v24 = 0.0f;
    if ((a1 & 0xFF) == 0) {
        const float v8 = static_cast<float>(a2 & 0xFF) + 8.0f;
        const float v21 = v8;
        const float v26 = static_cast<float>(div_f32(v21, 18.0f));
        v4 = v8 * v23;
        const float v7 = 1.0f - v26;
        v24 = v7 * v23;
    } else if ((a1 & 0xFF) == 1) {
        const float v6 = static_cast<float>(a2 & 0xFF) + 8.0f;
        const float v20 = v6;
        const float v25 = static_cast<float>(div_f32(v20, 18.0f));
        v4 = v6 * v23;
        const float v7 = v25 - 1.0f;
        v24 = v7 * v23;
    } else if ((a1 & 0xFF) == 2) {
        v4 = v23;
        v24 = 0.0f;
    } else {
        v24 = 0.0f;
        v4 = 0.0f;
    }
    if (r8(0xCBB90) != 0) {
        v4 = v23;
        v24 = 0.0f;
    }
    const float v10 = v4 * 512.0f;
    const float v15 = v24 * 512.0f;
    const float v22 = round_half(v10);
    const float v27 = round_half(v15);
    w16(kWordCB910 + 2u * a4[0], static_cast<uint16_t>(trunc_i16(v22) & 0x3FF));
    w16(kWordCB910 + 2u * a4[1], static_cast<uint16_t>(trunc_i16(v27) & 0x3FF));
    f243(2, a4);
}

void EffectDriver::f1eb6c(uint16_t a1, uint16_t a2, const uint8_t* a3) {
    const char v3 = static_cast<char>(t8(0x4B4D8u + (a1 & 0xFF)));
    const uint8_t* v5 = tbl(0x4B520u + 4u * a2);
    for (int i = 0; i < 4; ++i) {
        const int v6 = a3[0];
        const int idx = static_cast<uint8_t>(v3 + v5[i]);
        const int16_t v8 = ti16(0x4BE8Au + 4u * static_cast<uint32_t>(idx));
        const int16_t result = ti16(0x4BE88u + 4u * static_cast<uint32_t>(idx));
        w16(kWordCB910 + 2u * static_cast<uint32_t>(v6), static_cast<uint16_t>(v8));
        w16(kWordCB910 + 2u * static_cast<uint32_t>(a3[1]), static_cast<uint16_t>(result));
        w16(kWordCB910 + 2u * static_cast<uint32_t>(a3[2]), static_cast<uint16_t>(result));
        a3 += 3;
    }
}

void EffectDriver::f1ef4f(uint16_t a1, uint16_t a2, const uint8_t* a3) {
    const uint8_t* v3 = tbl(0x4B2F0u + 16u * a2);
    uint8_t v22 = 0;
    const uint16_t v21 = t8(0x4B338u + static_cast<uint32_t>(a1));
    for (; v22 < 4; ++v22) {
        uint16_t w0, w1;
        std::memcpy(&w0, v3, 2);
        std::memcpy(&w1, v3 + 2, 2);
        v3 += 4;
        const int16_t v23 = f1eeb4(w0);
        const int16_t v7 = f1eeb4(w1);
        int v8 = 0;
        const uint16_t table = t16(0x4B330u + 2u * v22);
        const int code = r8(0xCBB90);
        if (code != 0) {
            if (code == 1) {
                v8 = (static_cast<int>(v21) * table) >> 8;
            } else if (code == 2) {
                v8 = (static_cast<int>(v21) * table) >> 9;
            } else if (code == 3) {
                v8 = (3 * static_cast<int>(v21) * table) >> 9;
            }
        } else {
            v8 = (static_cast<int>(v21) * table) >> 7;
        }
        const int16_t v11 = ri16(kWordCBA90 + 2u * a3[0]);
        const uint8_t v13 = a3[1];
        const uint8_t v15 = a3[2];
        w16(kWordCBA90 + 2u * v13, static_cast<uint16_t>(v11 + v7));
        int16_t v16;
        if ((v22 & 1) != 0) {
            w16(kWordCBA90 + 2u * v15,
                static_cast<uint16_t>(v23 + v11 + v8));
            v16 = static_cast<int16_t>(v23 + v11);
        } else {
            const int16_t v17 = static_cast<int16_t>(v11 + v23);
            v16 = static_cast<int16_t>(v23 + v8 + v11);
            w16(kWordCBA90 + 2u * v15, static_cast<uint16_t>(v17));
        }
        const uint8_t result_id = a3[3];
        a3 += 4;
        w16(kWordCBA90 + 2u * result_id, static_cast<uint16_t>(v16));
    }
}

void EffectDriver::f1eca6(int16_t a1, uint16_t a2) {
    float v17, v18, v19, v20;
    if (a1 != 0) {
        const uint32_t v2 = 16u * static_cast<uint32_t>(a2);
        const float v3 = static_cast<float>(t16(0x4B602u + v2));
        const float v4 = static_cast<float>(t16(0x4B606u + v2));
        v17 = static_cast<float>(div_f32(v3, 1024.0f) * -1.0f);
        v18 = static_cast<float>(div_f32(v4, 1024.0f) * -1.0f);
        v19 = 0.5f - v17;
        v20 = 0.5f - v18;
    } else {
        v18 = 0.5f;
        v17 = 0.5f;
        v20 = 0.0f;
        v19 = 0.0f;
    }
    const float v21 = static_cast<float>(
        div_f32(static_cast<float>(r16(0xCBB72) & 0x7FFFu), 127.0f));
    const int v8 = static_cast<int>(r16(0xCBB70) & 0x7FFFu);
    const int16_t left_tap = ti16_at(0x4BA10 - 2 * v8);
    const int16_t right_tap = ti16(0x4B910u + 2u * static_cast<uint32_t>(v8));
    const float v13 = static_cast<float>(
        static_cast<double>(left_tap) * v21 * v17);
    w16(kWordCB910 + 2u * 72, static_cast<uint16_t>(trunc_i16(v13) & 0x3FF));
    const float v14 = static_cast<float>(
        static_cast<double>(right_tap) * v21 * v18);
    w16(kWordCB910 + 2u * 84, static_cast<uint16_t>(trunc_i16(v14) & 0x3FF));
    const float v15 = static_cast<float>(
        static_cast<double>(left_tap) * v21 * v19);
    w16(kWordCB910 + 2u * 71, static_cast<uint16_t>(trunc_i16(v15) & 0x3FF));
    const float v16 = static_cast<float>(
        static_cast<double>(right_tap) * v21 * v20);
    w16(kWordCB910 + 2u * 83, static_cast<uint16_t>(trunc_i16(v16) & 0x3FF));
}

// sub_1E1FD: reverb/chorus/variation return-pan/send routing builder.
void EffectDriver::e1fd(int a1) {
    if (a1 > 8) {
        if (a1 == 9) {
            e1fd(5);
            const uint16_t w = (r16(0xCBB82) == 1) ? 0x296u : 0x380u;
            w16(kWordCB910 + 2u * 7, w);
            w16(kWordCB910 + 2u * 4, w);
            rebuild(2, 9);
            return;
        }
        if (a1 == 255) {
            w8(0xCBB93, 1);
            e1fd(0);
            e1fd(2);
            e1fd(9);
            w8(0xCBB93, 0);
            return;
        }
        return;
    }
    if (a1 >= 5) {
        const int pan = r16(0xCBB7A);
        const int ret = r16(0xCBB7C);
        const int send_rev = r16(0xCBB7E);
        const int send_cho = r16(0xCBB80);
        const int16_t pan_tap = ti16_at(0x4BA10 - 2 * pan);
        const int16_t tbl_tap = ti16(0x4B910u + 2u * static_cast<uint32_t>(pan));
        if (r16(0xCBB82) == 1) {
            const float fpan = static_cast<float>(
                div_f32(static_cast<float>(pan_tap), 127.0f));
            const float ftbl = static_cast<float>(
                div_f32(static_cast<float>(tbl_tap), 127.0f));
            w16(kWordCB910 + 2u * 24, static_cast<uint16_t>(trunc_i16(static_cast<float>(ret * fpan))));
            w16(kWordCB910 + 2u * 15, static_cast<uint16_t>(trunc_i16(static_cast<float>(ret * ftbl))));
            w16(kWordCB910 + 2u * 20, static_cast<uint16_t>(static_cast<int16_t>(trunc_i16(static_cast<float>(send_rev * fpan))) >> 2));
            w16(kWordCB910 + 2u * 21, static_cast<uint16_t>(static_cast<int16_t>(trunc_i16(static_cast<float>(send_rev * ftbl))) >> 2));
            w16(kWordCB910 + 2u * 3, static_cast<uint16_t>(static_cast<int16_t>(trunc_i16(static_cast<float>(send_cho * fpan))) >> 1));
            w16(kWordCB910 + 2u * 6, static_cast<uint16_t>(static_cast<int16_t>(trunc_i16(static_cast<float>(send_cho * ftbl))) >> 1));
        } else {
            const float fpan = static_cast<float>(
                div_f32(static_cast<float>(pan_tap * ret), 127.0f));
            const float ftbl = static_cast<float>(
                div_f32(static_cast<float>(tbl_tap * ret), 127.0f));
            w16(kWordCB910 + 2u * 24, static_cast<uint16_t>(trunc_i16(fpan)));
            w16(kWordCB910 + 2u * 15, static_cast<uint16_t>(trunc_i16(ftbl)));
            const float qpan = static_cast<float>(div_f32(fpan, 179.61f));
            const float qtbl = static_cast<float>(div_f32(ftbl, 179.61f));
            w16(kWordCB910 + 2u * 20, static_cast<uint16_t>(static_cast<int16_t>(trunc_i16(static_cast<float>(send_rev * qpan))) >> 1));
            w16(kWordCB910 + 2u * 21, static_cast<uint16_t>(static_cast<int16_t>(trunc_i16(static_cast<float>(send_rev * qtbl))) >> 1));
            w16(kWordCB910 + 2u * 3, static_cast<uint16_t>(trunc_i16(static_cast<float>(send_cho * qpan))));
            w16(kWordCB910 + 2u * 6, static_cast<uint16_t>(trunc_i16(static_cast<float>(send_cho * qtbl))));
        }
        return;
    }
    if (a1 <= 1) {
        const int16_t mode = static_cast<int16_t>(r32(0xCBB26) & 0xFFFF7FFF);
        f1eca6(mode, t16(0x4BE20u + 2u * static_cast<uint32_t>(r8(0xCB909))));
        return;
    }
    if (a1 <= 4) {
        const int pan = r16(0xCBB74);
        const int ret = r16(0xCBB76);
        const int send = r16(0xCBB78);
        const int16_t pan_tap = ti16_at(0x4BA10 - 2 * pan);
        const int16_t tbl_tap = ti16(0x4B910u + 2u * static_cast<uint32_t>(pan));
        const float fpan = static_cast<float>(
            div_f32(static_cast<float>(pan_tap), 127.0f));
        const float ftbl = static_cast<float>(
            div_f32(static_cast<float>(tbl_tap), 127.0f));
        w16(kWordCB910 + 2u * 23, static_cast<uint16_t>(trunc_i16(static_cast<float>(ret * fpan))));
        w16(kWordCB910 + 2u * 14, static_cast<uint16_t>(trunc_i16(static_cast<float>(ret * ftbl))));
        w16(kWordCB910 + 2u * 18, static_cast<uint16_t>(static_cast<int16_t>(trunc_i16(static_cast<float>(send * fpan))) >> 2));
        w16(kWordCB910 + 2u * 19, static_cast<uint16_t>(static_cast<int16_t>(trunc_i16(static_cast<float>(send * ftbl))) >> 2));
        return;
    }
}

void EffectDriver::apply_insertion_routing(int volume, int expression, int pan,
                                           int reverb_send, int chorus_send,
                                           int master_volume) {
    // Port of sub_38A61.  byte_50188 is an attenuation table indexed by
    // master/part volume and expression; routing_pan0/1 handle left/right
    // pan; the reverb/chorus offsets use +24 and +8/+24 respectively.
    auto clamp7 = [](int v) {
        if (v < 0) return 0;
        if (v > 127) return 127;
        return v;
    };
    auto vol_atten = [&](int v) {
        return routing8(0x50188u + static_cast<uint32_t>(clamp7(v)));
    };
    const int total = vol_atten(master_volume) + vol_atten(volume) +
                      vol_atten(expression);
    if (pan == 0) pan = 64;
    const int left = total + routing_pan1(pan);
    const int right = total + routing_pan0(pan);
    const int rev = routing_atten(clamp7(reverb_send));
    const int cho = routing_atten(clamp7(chorus_send)) +
                    (routing_43_mode_ ? 8 : 24);
    static constexpr uint16_t kIds[6] = {24, 15, 20, 21, 3, 6};
    const uint16_t words[6] = {
        static_cast<uint16_t>(routing_gain(left)),
        static_cast<uint16_t>(routing_gain(right)),
        static_cast<uint16_t>(routing_gain(left + rev + 24)),
        static_cast<uint16_t>(routing_gain(right + rev + 24)),
        static_cast<uint16_t>(routing_gain(left + cho)),
        static_cast<uint16_t>(routing_gain(right + cho)),
    };
    for (int i = 0; i < 6; ++i) {
        insertion_routing_target_[static_cast<size_t>(i)] = words[i];
        insertion_routing_current_[static_cast<size_t>(i)] = words[i];
        f282f6(kIds[i], words[i]);
    }
}

void EffectDriver::set_insertion_routing_targets(int volume, int expression,
                                                 int pan, int reverb_send,
                                                 int chorus_send,
                                                 int master_volume) {
    // Port of sub_3878F: update the target globals (dword_F4620..) only;
    // the current words (word_F4640..) ease toward them in sub_38E0F.
    auto clamp7 = [](int v) {
        if (v < 0) return 0;
        if (v > 127) return 127;
        return v;
    };
    auto vol_atten = [&](int v) {
        return routing8(0x50188u + static_cast<uint32_t>(clamp7(v)));
    };
    const int total = vol_atten(master_volume) + vol_atten(volume) +
                      vol_atten(expression);
    if (pan == 0) pan = 64;
    const int left = total + routing_pan1(pan);
    const int right = total + routing_pan0(pan);
    const int rev = routing_atten(clamp7(reverb_send));
    const int cho = routing_atten(clamp7(chorus_send)) +
                    (routing_43_mode_ ? 8 : 24);
    insertion_routing_target_[0] = static_cast<uint16_t>(routing_gain(left));
    insertion_routing_target_[1] = static_cast<uint16_t>(routing_gain(right));
    insertion_routing_target_[2] = static_cast<uint16_t>(routing_gain(left + rev + 24));
    insertion_routing_target_[3] = static_cast<uint16_t>(routing_gain(right + rev + 24));
    insertion_routing_target_[4] = static_cast<uint16_t>(routing_gain(left + cho));
    insertion_routing_target_[5] = static_cast<uint16_t>(routing_gain(right + cho));
}

bool EffectDriver::step_insertion_routing() {
    // Port of sub_38DCD/sub_38E0F: move each current routing word up to
    // eight units toward its target per command-17 drain and apply through
    // sub_3F333 (the driver word update path).
    static constexpr uint16_t kIds[6] = {24, 15, 20, 21, 3, 6};
    bool changed = false;
    for (int i = 0; i < 6; ++i) {
        const int target = insertion_routing_target_[static_cast<size_t>(i)];
        int current = insertion_routing_current_[static_cast<size_t>(i)];
        if (current == target) continue;
        int diff = current - target;
        if ((diff < 0 ? -diff : diff) >= 8) {
            current += diff > 0 ? -8 : 8;
        } else {
            current = target;
        }
        insertion_routing_current_[static_cast<size_t>(i)] =
            static_cast<uint16_t>(current);
        f282f6(kIds[i], static_cast<uint16_t>(current));
        changed = true;
    }
    return changed;
}

void EffectDriver::apply_connection_routing_targets() {
    // Port of sub_38882: system-variation routing writes target globals
    // only; the current words (word_F4640..) step toward them through
    // sub_38E0F on command-17 drains.
    if (shadow_variation_connection_ != 1) return;
    const int pan = shadow_variation_pan_ & 0x7F;
    const int v0 = routing_pan0(pan);
    const int v1 = routing_pan1(pan);
    const int ret = routing_atten(shadow_variation_return_);
    const int send_rev = routing_atten(shadow_variation_send_reverb_);
    const int send_cho = routing_atten(shadow_variation_send_chorus_);
    const int chorus_offset = routing_43_mode_ ? 21 : 37;
    insertion_routing_target_[0] = static_cast<uint16_t>(routing_gain(ret + v1));
    insertion_routing_target_[1] = static_cast<uint16_t>(routing_gain(ret + v0));
    insertion_routing_target_[2] = static_cast<uint16_t>(routing_gain(send_rev + 24 + v1));
    insertion_routing_target_[3] = static_cast<uint16_t>(routing_gain(send_rev + 24 + v0));
    insertion_routing_target_[4] = static_cast<uint16_t>(routing_gain(send_cho + chorus_offset + v1));
    insertion_routing_target_[5] = static_cast<uint16_t>(routing_gain(send_cho + chorus_offset + v0));
}

void EffectDriver::apply_chorus_routing_targets() {
    const int pan = shadow_chorus_pan_ & 0x7F;
    const int v0 = routing_pan0(pan);
    const int v1 = routing_pan1(pan);
    const int ret = routing_atten(shadow_chorus_return_);
    const int send_rev = routing_atten(shadow_chorus_send_reverb_);
    f282f6(23, static_cast<uint16_t>(routing_gain(ret + v1)));
    f282f6(14, static_cast<uint16_t>(routing_gain(ret + v0)));
    f282f6(18, static_cast<uint16_t>(routing_gain(send_rev + 24 + v1)));
    f282f6(19, static_cast<uint16_t>(routing_gain(send_rev + 24 + v0)));
}

void EffectDriver::set_effect3_param(int index, int value) {
    if (index < 0 || index >= 16) return;
    if (!clamp_param(3, index, value)) return;
    set_param_word(3, index, static_cast<uint16_t>(value));
    static const uint8_t kDirectReverbIds[] = {71, 72, 83, 84};
    if (index <= 1) {
        e1fd(index);
        f243(static_cast<int>(sizeof(kDirectReverbIds)), kDirectReverbIds);
    } else if (index <= 4) {
        if (index == 2) shadow_chorus_pan_ = static_cast<uint8_t>(value);
        else if (index == 3) shadow_chorus_return_ = static_cast<uint8_t>(value);
        else shadow_chorus_send_reverb_ = static_cast<uint8_t>(value);
        e1fd(index);
        apply_chorus_routing_targets();
    } else if (index <= 9) {
        if (index == 5) shadow_variation_pan_ = static_cast<uint8_t>(value);
        else if (index == 6) shadow_variation_return_ = static_cast<uint8_t>(value);
        else if (index == 7) shadow_variation_send_reverb_ = static_cast<uint8_t>(value);
        else if (index == 8) shadow_variation_send_chorus_ = static_cast<uint8_t>(value);
        else shadow_variation_connection_ = static_cast<uint8_t>(value);
        e1fd(index);
        apply_connection_routing_targets();
        if (index == 9) refresh_mix_balance(2);
    } else {
        e1fd(index);
    }
}

void EffectDriver::f1ebda(uint16_t a1, int16_t a2, uint16_t a3, const uint8_t* a4) {
    const int v4 = static_cast<int8_t>(t8(0x4B530u + a3));
    int v5 = 0;
    const int v6 = (static_cast<uint8_t>(v4) < 0x38) ? 0 : (v4 - 56);
    if (a2 < 0) {
        if (a1 != 0) {
            const int v7 = t8(0x4B4D8u + a1);
            const int v9 = t8(0x4B4D8u + a1 - 1);
            const int v8 = v7;
            v5 = v7 + (a2 * (v8 - v9)) / 10;
        }
    } else {
        const int v7 = t8(0x4B4D8u + a1);
        const int v8 = t8(0x4B4D9u + a1);
        v5 = v7 + (a2 * (v8 - v7)) / 10;
    }
    const int v11 = (v5 + v6) & 0xFF;
    const uint32_t tbl_off = 4u * static_cast<uint32_t>(v11);
    w16(kWordCB910 + 2u * a4[0], t16(0x4BE8Au + tbl_off));
    if (v11 < 0xCB) {
        const uint16_t v12 = t16(0x4BE88u + tbl_off);
        w16(kWordCB910 + 2u * a4[1], v12);
        w16(kWordCB910 + 2u * a4[2], v12);
    } else {
        w16(kWordCB910 + 2u * a4[1], 255);
        w16(kWordCB910 + 2u * a4[2], 255);
    }
}

void EffectDriver::f1f064(uint16_t a1, uint8_t a2, uint16_t a3, const uint8_t* a4) {
    const uint16_t v4 = static_cast<uint16_t>(f1eeb4(t16(0x4B348u + 2u * a3)));
    const int16_t v5 = ri16(kWordCBA90 + 2u * a4[0]);
    const int16_t v6 = static_cast<int16_t>(v4 >> 1);
    const int v7 = (static_cast<int>(t8(0x4B338u + a1)) *
                    static_cast<int>(t16(0x4B330u + 2u * a2))) >> 7;
    w16(kWordCBA90 + 2u * a4[1], static_cast<uint16_t>(v5 + v4));
    if ((a2 & 1) != 0) {
        w16(kWordCBA90 + 2u * a4[2], static_cast<uint16_t>(v6 + v5 + v7));
    } else {
        w16(kWordCBA90 + 2u * a4[2], static_cast<uint16_t>(v5 + v6));
    }
    const int16_t v8 = (a2 & 1) != 0 ? static_cast<int16_t>(v6 + v5 + v7)
                                     : static_cast<int16_t>(v5 + v7 + v6);
    w16(kWordCBA90 + 2u * a4[3], static_cast<uint16_t>(v8));
}

// sub_1F0F9: filter coefficient generator.
void EffectDriver::f1f0f9(uint16_t a1, int16_t a2, uint16_t a3, uint8_t a4,
                          const uint8_t* a5, const uint8_t* a6) {
    if (a1 > 3) a1 = 3;
    uint8_t v24 = t8(0x4B678u + a1);
    uint8_t a4s = a4;
    int32_t ecx = 0x4B5F8 + 16 * static_cast<int32_t>(a3);
    const uint8_t* id_a6 = a6;
    const uint8_t* id_a5 = a5;
    for (int i = 0; i < 4; ++i) {
        uint16_t wv;
        if (i == 3 && a2 == 0) {
            std::memcpy(&wv, tbl(static_cast<uint32_t>(ecx - 4)), 2);
        } else {
            std::memcpy(&wv, tbl(static_cast<uint32_t>(ecx)), 2);
        }
        int16_t v9 = f1eeb4(wv);
        ecx += 2;
        if (v9 == 0) v9 = 1;
        const int16_t v14 = ti16_at(ecx);
        ecx += 2;
        const uint8_t src_id = id_a6[0];
        const uint8_t dst_id = id_a6[1];
        id_a6 += 2;
        const int16_t sum = static_cast<int16_t>(v9 + ri16(kWordCBA90 + 2u * src_id));
        w16(kWordCBA90 + 2u * dst_id, static_cast<uint16_t>(sum));

        int16_t v21, v22lo, v18, v22hi;
        if ((v24 & 1) != 0) {
            const int16_t v17 = static_cast<int16_t>(((-static_cast<int>(v14)) >> 2));
            v21 = v17;
            v22hi = v14;
            v22lo = static_cast<int16_t>(128 - v17);
            v18 = static_cast<int16_t>(512 - v14);
        } else {
            v18 = 0;
            v21 = 128;
            v22lo = 0;
            v22hi = 0;
        }
        if ((a4s & 1) != 0) {
            v21 = static_cast<int16_t>(v21 * 2);
            v22lo = static_cast<int16_t>(v22lo * 2);
        }
        w16(kWordCB910 + 2u * id_a5[0], static_cast<uint16_t>(v21 & 0x3FF));
        w16(kWordCB910 + 2u * id_a5[1], static_cast<uint16_t>(v22lo & 0x3FF));
        w16(kWordCB910 + 2u * id_a5[2], static_cast<uint16_t>(v18 & 0x3FF));
        w16(kWordCB910 + 2u * id_a5[3], static_cast<uint16_t>(v22hi & 0x3FF));
        id_a5 += 4;
        v24 >>= 1;
        a4s >>= 1;
    }
}

// ---------------------------------------------------------------------------
// sub_1F3C6: shared 2nd-order filter coefficient generator.

namespace {
struct Filter5 {
    double c1 = 0.0;  // [ebp-4]  -> v182
    double c2 = 0.0;  // [ebp+24] -> v209
    double c3 = 0.0;  // [ebp-12] -> v175
    double c4 = 0.0;  // [ebp-16] -> v172
    double c5 = 0.0;  // [ebp+20] -> v12
};
}  // namespace

void EffectDriver::f1f3c6(int a1, int a2, int a3, int a4, int a5, const uint8_t* a6) {
    const int code = r8(0xCBB90);
    const int ia3 = a3 & 0xFF;
    const int ia4 = a4 & 0xFF;
    const int ia5 = a5 & 0xFF;
    double v6 = 0.0;
    switch (code) {
        case 0: v6 = tf32(0x4C4E8u + 4u * ia3); break;
        case 1: v6 = tf32(0x4C5E0u + 4u * ia3); break;
        case 2: v6 = tf32(0x4C6D8u + 4u * ia3); break;
        case 3: v6 = tf32(0x4C7D0u + 4u * ia3); break;
        default: break;
    }
    const double v161 = v6;
    const double flt7 = (ia4 >= 0 && ia4 < 128) ? tf32(0x4C7F8u + 4u * ia4) : 0.0;
    Filter5 f{};
    const int mode = a2 & 0xFF;
    switch (mode) {
        case 0: {
            const double v195 = v6 + 1.0;
            const double r = (flt7 * v6) / v195;
            f.c1 = r;
            f.c2 = r;
            f.c4 = (1.0 - v161) / v195;
            break;
        }
        case 1: {
            const double v195 = v6 + 1.0;
            const double r = flt7 / v195;
            f.c1 = r;
            f.c2 = -r;
            f.c4 = (1.0 - v161) / v195;
            break;
        }
        case 2:
        case 0x12:
        case 0x13: {
            double v177;
            double v163;
            if (ia4 < 0x40) {
                v177 = v6 * tf32_at(0x4C9F8 - 4 * ia4);
                v163 = v6;
            } else {
                v177 = v6;
                v163 = v6 * flt7;
            }
            const double denom = v177 + 1.0;
            f.c1 = (v163 + 1.0) / denom;
            f.c2 = (v163 - 1.0) / denom;
            f.c4 = (1.0 - v177) / denom;
            if (mode == 18 || mode == 19) {
                f.c1 *= 1.4142;
                f.c2 *= 1.4142;
            }
            break;
        }
        case 3:
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11: {
            double v178;
            double v18;
            if (ia4 < 0x40) {
                v178 = tf32_at(0x4C9F8 - 4 * ia4);
                v18 = 1.0;
            } else {
                v178 = 1.0;
                v18 = flt7;
            }
            const double denom = v178 + v6;
            f.c1 = (v18 + v6) / denom;
            f.c2 = (v161 - v18) / denom;
            f.c4 = (v178 - v161) / denom;
            break;
        }
        case 4:
        case 5: {
            const double v198 = v6 * v6;
            const double v179 = (ia5 != 0) ? (v6 * 10.0) / static_cast<double>(ia5) : 0.0;
            const double denom = v198 + v179 + 1.0;
            const double num = (mode == 4) ? (v198 * flt7) : flt7;
            const double r = num / denom;
            f.c1 = r;
            f.c3 = r;
            f.c2 = (mode == 4) ? (2.0 * r) : (-2.0 * r);
            f.c4 = (2.0 - 2.0 * v198) / denom;
            f.c5 = (v179 - 1.0 - v198) / denom;
            break;
        }
        case 6: {
            const double v198 = v6 * v6;
            if (ia4 >= 0x40) {
                const double v26 = v6 * tf32(0x4C860u + 4u * ia4);
                const double v165 = v26 * v26;
                const double v203 = (v6 + v6) + v198 + 1.0;
                f.c1 = (v26 + v26 + v165 + 1.0) / v203;
                f.c2 = (v165 + v165 - 2.0) / v203;
                f.c3 = (1.0 - v26 - v26 + v165) / v203;
                f.c4 = (2.0 - 2.0 * v198) / v203;
                f.c5 = ((v6 + v6) - 1.0 - v198) / v203;
            } else {
                const double v33 = v6 * tf32_at(0x4CA60 - 4 * ia4);
                const double v166 = v33 * v33;
                const double v204 = (v33 + v33) + v166 + 1.0;
                f.c1 = ((v6 + v6) + v198 + 1.0) / v204;
                f.c2 = (v198 + v198 - 2.0) / v204;
                f.c3 = (1.0 - v161 - v161 + v198) / v204;
                f.c4 = (2.0 - v166 - v166) / v204;
                f.c5 = ((v33 + v33) - 1.0 - v166) / v204;
            }
            break;
        }
        case 0xA: {
            const double v198 = v6 * v6;
            const double v179 = (ia5 != 0) ? (v6 * 10.0) / static_cast<double>(ia5) : 0.0;
            const double other = (ia4 < 0x40) ? (v179 * tf32_at(0x4C9F8 - 4 * ia4))
                                              : (v179 * flt7);
            const double X = (ia4 < 0x40) ? v179 : other;
            const double Y = (ia4 < 0x40) ? other : v179;
            const double denom = v198 + Y + 1.0;
            f.c1 = (v198 + X + 1.0) / denom;
            f.c2 = (v198 + v198 - 2.0) / denom;
            f.c4 = -f.c2;
            f.c3 = (1.0 - X + v198) / denom;
            f.c5 = (Y - 1.0 - v198) / denom;
            break;
        }
        default: {
            // Unported filter shapes: return safe zero coefficients.
            break;
        }
    }

    if ((a1 & 0xFF) == 1) {
        float x1 = round_half(static_cast<float>(f.c1 * 128.0));
        float x2 = round_half(static_cast<float>(f.c2 * 128.0));
        float x3 = round_half(static_cast<float>(f.c4 * 512.0));
        const double o1 = f.c1 * 128.0;
        const double o2 = f.c2 * 128.0;
        const double o3 = f.c4 * 512.0;
        const double r1 = static_cast<double>(trunc_i16(x1)) - o1;
        const double r2 = static_cast<double>(trunc_i16(x2)) - o2;
        const double sum = r2 + r1;
        if (sum < -0.5) {
            if (r1 > r2) x2 += 1.0f;
            else x1 += 1.0f;
        } else if (sum > 0.5) {
            if (r1 > r2) x1 -= 1.0f;
            else x2 -= 1.0f;
        }
        // Third coefficient residue is independent (the original only folds
        // the first two for the 3-coefficient form).
        (void)r1;
        (void)o3;
        w16(kWordCB910 + 2u * a6[0], static_cast<uint16_t>(trunc_i16(x1) & 0x3FF));
        w16(kWordCB910 + 2u * a6[1], static_cast<uint16_t>(trunc_i16(x2) & 0x3FF));
        w16(kWordCB910 + 2u * a6[2], static_cast<uint16_t>(trunc_i16(x3) & 0x3FF));
        f243(3, a6);
        return;
    }

    float x[5];
    const double orig[5] = {f.c1 * 128.0, f.c2 * 128.0, f.c3 * 128.0,
                            f.c4 * 128.0, f.c5 * 128.0};
    x[0] = round_half(static_cast<float>(orig[0]));
    x[1] = round_half(static_cast<float>(orig[1]));
    x[2] = round_half(static_cast<float>(orig[2]));
    x[3] = round_half(static_cast<float>(orig[3]));
    x[4] = round_half(static_cast<float>(orig[4]));
    const double rr[5] = {
        static_cast<double>(trunc_i16(x[0])) - orig[0],
        static_cast<double>(trunc_i16(x[1])) - orig[1],
        static_cast<double>(trunc_i16(x[2])) - orig[2],
        static_cast<double>(trunc_i16(x[3])) - orig[3],
        static_cast<double>(trunc_i16(x[4])) - orig[4],
    };
    const double sum3 = rr[1] + rr[0] + rr[2];
    if (sum3 < -0.5) {
        if (rr[1] <= rr[2]) {
            if (rr[0] <= rr[1]) x[0] += 1.0f;
            else x[1] += 1.0f;
        } else {
            if (rr[0] <= rr[2]) x[0] += 1.0f;
            else x[2] += 1.0f;
        }
    } else if (sum3 > 0.5) {
        if (rr[1] <= rr[2]) {
            if (rr[0] <= rr[2]) x[2] -= 1.0f;
            else x[0] -= 1.0f;
        } else if (rr[0] <= rr[1]) {
            x[1] -= 1.0f;
        } else {
            x[0] -= 1.0f;
        }
    }
    const double sum2 = rr[3] + rr[4];
    if (sum2 < -0.5) {
        if (rr[3] <= rr[4]) x[3] += 1.0f;
        else x[4] += 1.0f;
    } else if (sum2 > 0.5) {
        if (rr[3] > rr[4]) x[3] -= 1.0f;
        else x[4] -= 1.0f;
    }
    for (int i = 0; i < 5; ++i) {
        w16(kWordCB910 + 2u * a6[i],
            static_cast<uint16_t>(trunc_i16(x[i]) & 0x3FF));
    }
    f243(5, a6);
}

// ---------------------------------------------------------------------------
// Per-type builders

namespace {
const uint8_t kStr_minus_dot89[] = {45,46,56,57};
const uint8_t kStr_89[] = {56,57};
const uint8_t kStr_34minus89[] = {51,52,59,45,46,56,57};
const uint8_t kStr_paren34minus89[] = {40,41,51,52,59,45,46,56,57};
const uint8_t kStr_semi_minus89[] = {59,45,46,56,57};
const uint8_t kStr_colon_paren34minus89[] = {58,40,41,51,52,59,45,46,56,57};
const uint8_t kStr_reverb_ids[] = {44,43,42,41,59,58,57,57,56,72,71,70,69,84,69,83,82,81};
}  // namespace

// --- 0x1AB44: family 0 index 8/9/0x16 modulation delay (flanger/etc.) --------
void EffectDriver::b_1ab44(int a1) {
    if (a1 == 255) {
        w8(0xCBB93, 1);
        b_1ab44(0);
        b_1ab44(1);
        b_1ab44(2);
        b_1ab44(3);
        b_1ab44(13);
        w8(0xCBB93, 0);
        return;
    }
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    int mode = a1 & 0xFF;
    if (mode == 0) {
        f20264(r8(0xCBB50), tbl(0x481E6));
        return;
    }
    if (mode == 1) {
        const int8_t v9 = static_cast<int8_t>(r8(0xCBB52));
        f202bf(static_cast<uint8_t>(v9), tbl(0x481F1));
        f202bf(static_cast<uint8_t>(v9), tbl(0x481F4));
        return;
    }
    if (mode == 2) {
        const int16_t v = f1ee34(r16(0xCBB54));
        w16(0xCBA6E, static_cast<uint16_t>(v));
        w16(0xCBA66, static_cast<uint16_t>(v));
        f243(2, tbl(0x48210));
        return;
    }
    if (mode == 3) {
        const int16_t v4 = f1ee5c(t16(0x4BB20u + 2u * static_cast<uint32_t>(r16(0xCBB56))));
        w16(0xCBAE0, static_cast<uint16_t>(r16(0xCBB04) + v4 + 1));
        w16(0xCBAE2, static_cast<uint16_t>(r16(0xCBB04) + v4 + 2));
        int16_t hi;
        if (r16(0xCBB6C) != 0) {
            w16(0xCBA64, 0);
            hi = static_cast<int16_t>((0xFFFFu - r16(0xCB90E)) / 2u + 1u);
            w16(0xCBB06, static_cast<uint16_t>(hi));
        } else {
            w16(0xCBA64, 512);
            hi = 0;
            w16(0xCBB06, 0);
        }
        const int16_t v6 = static_cast<int16_t>(v4 + hi);
        w16(0xCBAEA, static_cast<uint16_t>(v6 + 1));
        w16(0xCBAEC, static_cast<uint16_t>(v6 + 2));
        f243(1, tbl(0x48220));
        f27f(2, kStr_paren34minus89);
        f27f(3, kStr_semi_minus89);
        b_1ab44(5);
        b_1ab44(7);
        mode = 9;
    }
    if (mode >= 5 && mode <= 6) {
        const int sel = (r16(0xCBB82) != 0 || r16(0xCBB6C) != 0) ? 19 : 2;
        const int a3 = r8(0xCBB5A);
        const int a4 = r8(0xCBB5C);
        f1f3c6(1, sel, a3, a4, 0, tbl(0x481D0));
        f1f3c6(1, sel, a3, a4, 0, tbl(0x481D8));
        return;
    }
    if (mode == 7 || mode == 8) {
        const int a3 = r8(0xCBB5E);
        const int a4 = r8(0xCBB60);
        f1f3c6(1, 3, a3, a4, 0, tbl(0x481D4));
        f1f3c6(1, 3, a3, a4, 0, tbl(0x481DC));
        return;
    }
    if (mode == 13) {
        f2028b(r8(0xCBB6A), tbl(0x481EA));
        return;
    }
    if (mode != 9) return;
    const int16_t v8a = ti16_at(0x4BA10 - 2 * static_cast<int>(v1));
    int16_t v8 = v8a;
    if (r16(0xCBB6C) == 1) {
        v8 = static_cast<int16_t>(7 * static_cast<int>(v8) / 10);
    }
    w16(0xCBA80, static_cast<uint16_t>(v8));
    w16(0xCBA74, static_cast<uint16_t>(v8));
    int16_t v8b = ti16(0x4B910u + 2u * static_cast<uint32_t>(v1));
    if (r16(0xCBB6C) == 0 && r16(0xCBB82) == 0) {
        v8b = static_cast<int16_t>(7 * static_cast<int>(v8b) / 10);
    }
    const int16_t v82 = f1ef28(v8b);
    w16(0xCBA82, static_cast<uint16_t>(v82));
    w16(0xCBA78, static_cast<uint16_t>(v82));
    f243(2, tbl(0x48224));
    f243(2, tbl(0x48227));
}

// --- 0x1B0F9: family 0 index 0x0F Delay L,R --------------------------------
void EffectDriver::b_1b0f9(int a1) {
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    if (a1 == 255) {
        w8(0xCBB93, 1);
        b_1b0f9(0); b_1b0f9(1); b_1b0f9(2); b_1b0f9(3);
        b_1b0f9(4); b_1b0f9(5); b_1b0f9(9); b_1b0f9(12); b_1b0f9(14);
        w8(0xCBB93, 0);
        return;
    }
    const int m = a1 & 0xFF;
    if (m > 4) {
        if (m == 5) {
            f20102(0, r8(0xCBB5A), 64, tbl(0x481E0));
            f20102(0, r8(0xCBB5A), 64, tbl(0x481E4));
            return;
        }
        if (m == 9) {
            const int16_t v5a = ti16(0x4BA18u + 2u * v1);
            const int16_t v5 = (r16(0xCBB82) == 0) ? static_cast<int16_t>(v5a >> 1) : v5a;
            const int16_t v4 = ti16_at(0x4BB18 - 2 * static_cast<int>(v1));
            w16(0xCBA80, static_cast<uint16_t>(v4));
            w16(0xCBA74, static_cast<uint16_t>(v4));
            w16(0xCBA86, static_cast<uint16_t>(v5));
            w16(0xCBA7A, static_cast<uint16_t>(v5));
            f243(1, tbl(0x48224));
            f243(2, tbl(0x48226));
            f243(1, tbl(0x48229));
            return;
        }
        if (m <= 0xD) {
            const int a3 = r8(0xCBB68);
            const int a4 = r8(0xCBB6A);
            f1f3c6(1, 2, a3, a4, 0, tbl(0x481D0));
            f1f3c6(1, 2, a3, a4, 0, tbl(0x481D8));
            return;
        }
        if (m <= 0xF) {
            const int a3 = r8(0xCBB6C);
            const int a4 = r8(0xCBB6E);
            f1f3c6(1, 3, a3, a4, 0, tbl(0x481D4));
            f1f3c6(1, 3, a3, a4, 0, tbl(0x481DC));
            return;
        }
        return;
    }
    if (m == 4) {
        const int val = static_cast<int>(r16(0xCBB58)) - 64;
        const int16_t w = static_cast<int16_t>((125 * val >> 5) & 0x3FF);
        w16(0xCBA68, static_cast<uint16_t>(w));
        w16(0xCBA66, static_cast<uint16_t>(w));
        f243(1, tbl(0x48210));
        f243(1, tbl(0x48212));
        return;
    }
    if (m == 0) {
        w16(0xCBAF6, static_cast<uint16_t>(r16(0xCBB04) + f1ee5c(r16(0xCBB50))));
        f27f(1, kStr_34minus89);
        return;
    }
    if (m == 1) {
        w16(0xCBB00, static_cast<uint16_t>(r16(0xCBB04) + f1ee5c(r16(0xCBB52))));
        f27f(1, kStr_89);
        return;
    }
    if (m == 2) {
        w16(0xCBAE0, static_cast<uint16_t>(r16(0xCBB04) + f1ee5c(r16(0xCBB54))));
        f27f(1, kStr_paren34minus89);
        return;
    }
    if (m == 3) {
        w16(0xCBAEA, static_cast<uint16_t>(r16(0xCBB04) + f1ee5c(r16(0xCBB56))));
        f27f(1, kStr_minus_dot89);
        return;
    }
}

// --- 0x1AE55: family 0 index 0x0E Delay L,C,R ------------------------------
void EffectDriver::b_1ae55(int a1) {
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    if (a1 == 255) {
        w8(0xCBB93, 1);
        b_1ae55(0); b_1ae55(1); b_1ae55(2); b_1ae55(3); b_1ae55(4);
        b_1ae55(5); b_1ae55(6); b_1ae55(12); b_1ae55(14);
        w8(0xCBB93, 0);
        return;
    }
    const int m = a1 & 0xFF;
    switch (m) {
        case 0:
            w16(0xCBAF6, static_cast<uint16_t>(r16(0xCBB04) + f1ee5c(r16(0xCBB50))));
            f27f(1, kStr_34minus89);
            return;
        case 1:
            w16(0xCBAEA, static_cast<uint16_t>(r16(0xCBB04) + f1ee5c(r16(0xCBB52))));
            f27f(1, kStr_minus_dot89);
            return;
        case 2:
            w16(0xCBB00, static_cast<uint16_t>(r16(0xCBB04) + f1ee5c(r16(0xCBB54))));
            f27f(1, kStr_89);
            return;
        case 3:
            w16(0xCBAE0, static_cast<uint16_t>(r16(0xCBB04) + f1ee5c(r16(0xCBB56))));
            f27f(1, kStr_paren34minus89);
            return;
        case 4:
            w16(0xCBA66, static_cast<uint16_t>(f1ee34(r16(0xCBB58))));
            f243(1, tbl(0x48210));
            return;
        case 5:
        case 9: {
            const int16_t v5a = ti16(0x4BA18u + 2u * v1);
            const int16_t v5 = (r16(0xCBB82) == 0) ? static_cast<int16_t>(v5a >> 1) : v5a;
            const int16_t v4 = ti16_at(0x4BB18 - 2 * static_cast<int>(v1));
            w16(0xCBA80, static_cast<uint16_t>(v4));
            w16(0xCBA74, static_cast<uint16_t>(v4));
            w16(0xCBA82, static_cast<uint16_t>(v5));
            w16(0xCBA7A, static_cast<uint16_t>(v5));
            const float v6 = static_cast<float>(
                static_cast<double>(v5) * tf32(0x4B710u + 4u * static_cast<uint32_t>(r16(0xCBB5A))));
            const int16_t v86 = trunc_i16(v6);
            w16(0xCBA86, static_cast<uint16_t>(v86));
            w16(0xCBA7C, static_cast<uint16_t>(v86));
            f243(1, tbl(0x48224));
            f243(4, tbl(0x48226));
            f243(1, tbl(0x4822B));
            return;
        }
        case 6:
            f20102(0, r16(0xCBB5C) & 0xFF, 64, tbl(0x481E0));
            return;
        case 7: case 8: case 10: case 11:
            return;
        case 12: case 13: {
            const int a3 = r8(0xCBB68);
            const int a4 = r8(0xCBB6A);
            f1f3c6(1, 2, a3, a4, 0, tbl(0x481D0));
            f1f3c6(1, 2, a3, a4, 0, tbl(0x481D8));
            return;
        }
        case 14: case 15: {
            const int a3 = r8(0xCBB6C);
            const int a4 = r8(0xCBB6E);
            f1f3c6(1, 3, a3, a4, 0, tbl(0x481D4));
            f1f3c6(1, 3, a3, a4, 0, tbl(0x481DC));
            return;
        }
        default:
            return;
    }
}

// --- 0x1B666: family 0 index 0x11 Cross Delay ------------------------------
void EffectDriver::b_1b666(int a1) {
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    if (a1 == 255) {
        w8(0xCBB93, 1);
        b_1b666(3); b_1b666(0); b_1b666(1); b_1b666(4); b_1b666(12); b_1b666(14);
        w8(0xCBB93, 0);
        return;
    }
    int m = a1 & 0xFF;
    if (m <= 4) {
        switch (m) {
            case 4:
                f20102(0, r8(0xCBB58), 64, tbl(0x481E0));
                f20102(0, r8(0xCBB58), 64, tbl(0x481E4));
                return;
            case 0: {
                const uint16_t v4 = (r16(0xCBB56) == 1) ? r16(0xCBB06) : r16(0xCBB04);
                w16(0xCBAEA, static_cast<uint16_t>(v4 + f1ee5c(r16(0xCBB50))));
                f27f(1, kStr_minus_dot89);
                return;
            }
            case 1: {
                const uint16_t v3 = (r16(0xCBB56) == 1) ? r16(0xCBB04) : r16(0xCBB06);
                w16(0xCBAE0, static_cast<uint16_t>(v3 + f1ee5c(r16(0xCBB52))));
                f27f(1, kStr_paren34minus89);
                return;
            }
            case 2:
                if (r16(0xCBB56) == 1) {
                    w16(0xCBA6E, 0);
                    w16(0xCBA66, 0);
                    const int16_t v = f1ee34(r16(0xCBB54));
                    w16(0xCBA6C, static_cast<uint16_t>(v));
                    w16(0xCBA68, static_cast<uint16_t>(v));
                } else {
                    const int16_t v = f1ee34(r16(0xCBB54));
                    w16(0xCBA6E, static_cast<uint16_t>(v));
                    w16(0xCBA66, static_cast<uint16_t>(v));
                    w16(0xCBA6C, 0);
                    w16(0xCBA68, 0);
                }
                f243(4, tbl(0x48210));
                return;
            case 3: {
                if (r16(0xCBB56) != 0) {
                    if (r16(0xCBB56) == 1) {
                        w16(0xCBA64, 512);
                        w16(0xCBA6A, 0);
                        w16(0xCBB04, static_cast<uint16_t>((0xFFFFu - r16(0xCB90E)) / 2u + 1u));
                        w16(0xCBB06, 1);
                        goto LAB_16_1b666;
                    }
                    w16(0xCBA64, 0);
                    w16(0xCBA6A, 512);
                } else {
                    w16(0xCBA64, 512);
                    w16(0xCBA6A, 0);
                }
                w16(0xCBB04, 1);
                w16(0xCBB06, static_cast<uint16_t>((0xFFFFu - r16(0xCB90E)) / 2u + 1u));
            LAB_16_1b666:
                f243(2, tbl(0x48220));
                f27f(1, kStr_colon_paren34minus89);
                f27f(1, kStr_semi_minus89);
                b_1b666(2);
                m = 9;
                break;
            }
        }
    }
    if (m == 9) {
        const int16_t v7a = ti16(0x4BA18u + 2u * v1);
        const int16_t v7 = (r16(0xCBB56) < 2) ? static_cast<int16_t>(v7a >> 1) : v7a;
        const int16_t v6 = ti16_at(0x4BB18 - 2 * static_cast<int>(v1));
        w16(0xCBA80, static_cast<uint16_t>(v6));
        w16(0xCBA74, static_cast<uint16_t>(v6));
        w16(0xCBA82, static_cast<uint16_t>(v7));
        w16(0xCBA78, static_cast<uint16_t>(v7));
        f243(2, tbl(0x48224));
        f243(2, tbl(0x48227));
        return;
    }
    if (m > 0xB) {
        if (m <= 0xD) {
            const int a3 = r8(0xCBB68);
            const int a4 = r8(0xCBB6A);
            f1f3c6(1, 2, a3, a4, 0, tbl(0x481D0));
            f1f3c6(1, 2, a3, a4, 0, tbl(0x481D8));
            return;
        }
        if (m <= 0xF) {
            const int a3 = r8(0xCBB6C);
            const int a4 = r8(0xCBB6E);
            f1f3c6(1, 3, a3, a4, 0, tbl(0x481D4));
            f1f3c6(1, 3, a3, a4, 0, tbl(0x481DC));
            return;
        }
    }
}

// --- 0x1C8BD: family 1 index 1 Phaser1 --------------------------------------
void EffectDriver::b_1c8bd(int a1) {
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    if (a1 == 255) {
        w8(0xCBB93, 1);
        b_1c8bd(0); b_1c8bd(1); b_1c8bd(3); b_1c8bd(5);
        b_1c8bd(7); b_1c8bd(9); b_1c8bd(10);
        w8(0xCBB93, 0);
        w16(0xCBA1A, (r16(0xCBB82) == 1) ? 512 : 256);
        w16(0xCBA18, (r16(0xCBB82) == 1) ? 512 : 256);
        return;
    }
    const int m = a1 & 0xFF;
    if (m <= 8) {
        if (m >= 7) {
            const int a3 = r8(0xCBB5E);
            const int a4 = r8(0xCBB60);
            f1f3c6(1, 3, a3, a4, 0, tbl(0x48274));
            f1f3c6(1, 3, a3, a4, 0, tbl(0x4827C));
            return;
        }
        if (m != 0) {
            if (m <= 2) {
                const int16_t v = static_cast<int16_t>((r16(0xCBB54) << 9) / 127);
                w16(0xCBA4A, static_cast<uint16_t>(v));
                w16(0xCBA14, static_cast<uint16_t>(v));
                const int16_t v2 = static_cast<int16_t>(
                    (r16(0xCBB52) * (512 - v)) / 127);
                w16(0xCBA4C, static_cast<uint16_t>(v2));
                w16(0xCBA16, static_cast<uint16_t>(v2));
                f243(2, tbl(0x48288));
                f243(2, tbl(0x48284));
                return;
            }
            if (m == 3) {
                w16(0xCBA1E, static_cast<uint16_t>(f1ee34(r16(0xCBB56))));
                f243(1, tbl(0x4828E));
                return;
            }
            if (m > 4 && m <= 6) {
                const int a3 = r8(0xCBB5A);
                const int a4 = r8(0xCBB5C);
                f1f3c6(1, 2, a3, a4, 0, tbl(0x48270));
                f1f3c6(1, 2, a3, a4, 0, tbl(0x48278));
                return;
            }
        } else {
            f20264(r8(0xCBB50), tbl(0x4827F));
            return;
        }
        return;
    }
    if (m == 9) {
        const int16_t v4 = ti16_at(0x4BA10 - 2 * static_cast<int>(v1));
        const int16_t v5 = ti16(0x4B910u + 2u * v1);
        w16(0xCBA5C, static_cast<uint16_t>(v4));
        w16(0xCBA54, static_cast<uint16_t>(v4));
        w16(0xCBA5E, static_cast<uint16_t>(v5));
        f243(1, tbl(0x48298));
        f243(2, tbl(0x4829C));
        // HIWORD(dword_CBB62) is variation parameter 11 (word_CBB64).
        if (r16(0xCBB64) >= 9) {
            w16(0xCBA5A, static_cast<uint16_t>(v5));
            f243(1, tbl(0x4829B));
        } else {
            w16(0xCBA58, static_cast<uint16_t>(v5));
            f243(1, tbl(0x4829A));
        }
        return;
    }
    if (m == 10) {
        // The original branches on HIWORD(dword_CBB62) == word_CBB64.
        const int stage = r16(0xCBB64);
        if (stage <= 6) {
            const int16_t v4 = ti16(0x4B910u + 2u * v1);
            w16(0xCBA06, 512);
            w16(0xCBA0C, 512);
            w16(0xCBA08, 0);
            w16(0xCBA0A, 0);
            w16(0xCBA10, 0);
            w16(0xCBA58, static_cast<uint16_t>(v4));
            w16(0xCBA5A, 0);
        } else if (stage == 7 || stage == 8) {
            w16(0xCBA08, stage == 7 ? 512 : 0);
            w16(0xCBA0A, stage == 7 ? 0 : 512);
            const int16_t v3 = ti16(0x4B910u + 2u * v1);
            w16(0xCBA0C, 512);
            w16(0xCBA10, 0);
            w16(0xCBA58, static_cast<uint16_t>(v3));
            w16(0xCBA5A, 0);
            w16(0xCBA06, 0);
        } else {
            w16(0xCBA08, stage == 9 ? 512 : 0);
            w16(0xCBA0A, stage == 9 ? 0 : 512);
            const int16_t v5 = ti16(0x4B910u + 2u * v1);
            w16(0xCBA0C, 0);
            w16(0xCBA10, 512);
            w16(0xCBA58, 0);
            w16(0xCBA5A, static_cast<uint16_t>(v5));
            w16(0xCBA06, 0);
        }
        f243(4, tbl(0x48290));
        f243(1, tbl(0x48295));
        f243(2, tbl(0x4829A));
        return;
    }
}

// --- 0x1D1C3 / 0x1D597: amp simulator helpers ------------------------------
void EffectDriver::b_1d1c3(uint16_t a1, uint16_t a2) {
    const uint16_t w = static_cast<uint16_t>(499u * a1 / 127u + 13u);
    w16(0xCBA04, w);
    w16(0xCB9FC, w);
    const double v5 = (a1 > 0xAu) ? (52.0 * 52.0) : (static_cast<double>(w) * static_cast<double>(w));
    const double v4 = 13.0 * 13.0;
    const float scale = static_cast<float>(div_f32(static_cast<float>(v4), static_cast<float>(v5)));
    const float v6 = static_cast<float>(static_cast<double>(scale) *
                                         static_cast<double>(tf32(0x4B710u + 4u * a2)) * 512.0);
    int16_t v2 = trunc_i16(v6);
    if (v2 == 0) v2 = a2 != 0 ? 1 : 0;
    w16(0xCBA52, static_cast<uint16_t>(v2));
    f243(2, tbl(0x482D0));
    f243(1, tbl(0x482D4));
}

void EffectDriver::b_1d597() {
    const uint8_t b62 = r8(0xCBB64);  // BYTE2(dword_CBB62): param11 low byte
    const uint16_t v = static_cast<uint16_t>(255 - b62);
    w16(0xCBA32, 0);
    w16(0xCBA16, 512);
    w16(0xCBA1E, v);
    w16(0xCBA24, v);
    w16(0xCBA2A, v);
    w16(0xCBA30, v);
    w16(0xCBA34, 102);
    w16(0xCBA36, 102);
    w16(0xCBA38, 102);
    w16(0xCBA3A, 102);
    w16(0xCBA3C, 102);
    f243(5, tbl(0x482D8));
    const float v0 = static_cast<float>(r16(0xCBA1E));
    const float w = static_cast<float>(div_f32(v0, 128.0f));
    float poly = w;
    poly = static_cast<float>(poly + 1.0f);
    poly = static_cast<float>(poly * w);
    poly = static_cast<float>(poly + 1.0f);
    poly = static_cast<float>(poly * w);
    poly = static_cast<float>(poly + 1.0f);
    poly = static_cast<float>(poly * w);
    poly = static_cast<float>(poly + 1.0f);
    const float p = static_cast<float>(div_f32(poly, 5.0f));
    w16(0xCBA0A, static_cast<uint16_t>(trunc_i16(static_cast<float>(div_f32(512.0f, p)))));
    w16(0xCBA10, 512);
    f243(2, tbl(0x482D2));
}

// --- 0x1D85F: family 2 index 7 GUITAR AMP SIMULATOR -------------------------
void EffectDriver::b_1d85f(int a1) {
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    const int m = a1 & 0xFF;
    if (m == 0) {
        b_1d1c3(r16(0xCBB50), r16(0xCBB56));
        return;
    }
    if (m == 1) {
        const uint32_t off = 13u * static_cast<uint32_t>(r16(0xCBB52));
        const int idx = static_cast<int>(r16(0xCBB52));
        (void)idx;
        f1f3c6(1, t8(0x4834Cu + off), t8(0x4834Eu + off),
               static_cast<uint8_t>(t8(0x4834Du + off) + 3), 0, tbl(0x482B4));
        f1f3c6(1, t8(0x4834Fu + off), t8(0x48351u + off),
               static_cast<uint8_t>(t8(0x48350u + off) + 3), 0, tbl(0x482B8));
        f1f3c6(1, t8(0x48352u + off), t8(0x48354u + off),
               t8(0x48353u + off), 0, tbl(0x482C4));
        f1f3c6(2, t8(0x48355u + off), t8(0x48357u + off),
               t8(0x48356u + off), t8(0x48358u + off), tbl(0x482C8));
        // fall through to mode 2
        const int amp_type = r16(0xCBB52);
        const int a4 = (amp_type == 1) ? 62 : ((amp_type != 3 ? 1 : 0) + 69);
        f1f3c6(1, 0, r8(0xCBB54), a4, 0, tbl(0x482C0));
        return;
    }
    switch (m) {
        case 2: {
            const int amp_type = r16(0xCBB52);
            const int a4 = (amp_type == 1) ? 62 : ((amp_type != 3 ? 1 : 0) + 69);
            f1f3c6(1, 0, r8(0xCBB54), a4, 0, tbl(0x482C0));
            return;
        }
        case 3:
            b_1d1c3(r16(0xCBB50), r16(0xCBB56));
            return;
        case 9: {
            const int16_t v4 = ti16_at(0x4BA10 - 2 * static_cast<int>(v1));
            int16_t v6 = ti16(0x4B910u + 2u * v1);
            w16(0xCBA72, static_cast<uint16_t>(v4));
            w16(0xCBA6A, static_cast<uint16_t>(v4));
            if (r16(0xCBB82) == 0) v6 = static_cast<int16_t>(v6 >> 1);
            const int16_t v76 = f1ef28(v6);
            w16(0xCBA76, static_cast<uint16_t>(v76));
            w16(0xCBA70, static_cast<uint16_t>(v76));
            f243(1, tbl(0x48328));
            f243(1, tbl(0x4832A));
            f243(1, tbl(0x4832C));
            f243(1, tbl(0x4832E));
            return;
        }
        case 10:
            b_1d597();
            return;
        case 255:
            w8(0xCBB93, 1);
            b_1d85f(0); b_1d85f(1); b_1d85f(9); b_1d85f(10);
            w8(0xCBB93, 0);
            return;
        default:
            return;
    }
}

// --- 0x1DDF1: family 3 index 9 AUTO WAH(LFO) --------------------------------
void EffectDriver::b_1ddf1(int a1) {
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    const int m = a1 & 0xFF;
    if (m <= 6) {
        if (m >= 5) {
            f1f3c6(1, 2, r8(0xCBB5A), r16(0xCBB5C) & 0xFF, 0, tbl(0x48650));
            f1f3c6(1, 2, r8(0xCBB5A), r16(0xCBB5C) & 0xFF, 0, tbl(0x48658));
            return;
        }
        if (m == 0) {
            f20264(r8(0xCBB50), tbl(0x4865F));
            return;
        }
        if (m <= 2) {
            const int idx = r16(0xCBB54);
            w16(0xCBA1E, ti16(0x486B8u + 2u * static_cast<uint32_t>(idx)));
            const int v2 = r16(0xCBB52) *
                ((r16(0xCBA1E) - 512) & 0x3FF) / 127;
            w16(0xCBA1C, static_cast<uint16_t>(v2));
            f243(1, tbl(0x48661));
            f243(1, tbl(0x48660));
            return;
        }
        if (m != 3) return;
        const uint16_t v56 = r16(0xCBB56);
        if (v56 > 0xA) {
            const float v5 = static_cast<float>(v56);
            const double r = div_f32(-5120.0f, v5);
            const int16_t w = static_cast<int16_t>(trunc_i16(static_cast<float>(r)) & 0x3FF);
            w16(0xCBA3C, static_cast<uint16_t>(w));
            w16(0xCBA22, static_cast<uint16_t>(w));
        } else {
            w16(0xCBA3C, 513);
            w16(0xCBA22, 513);
        }
        f243(2, tbl(0x486A8));
        return;
    }
    if (m <= 8) {
        f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x48654));
        f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x4865C));
        return;
    }
    if (m == 9) {
        const int16_t v4 = ti16_at(0x4BA10 - 2 * static_cast<int>(v1));
        const int16_t v3 = ti16(0x4B910u + 2u * v1);
        w16(0xCBA66, static_cast<uint16_t>(v4));
        w16(0xCBA82, static_cast<uint16_t>(v4));
        w16(0xCBA6A, static_cast<uint16_t>(v3));
        w16(0xCBA84, static_cast<uint16_t>(v3));
        f243(2, tbl(0x486AC));
        f243(2, tbl(0x486AF));
        return;
    }
    if (m == 255) {
        w8(0xCBB93, 1);
        b_1ddf1(0); b_1ddf1(1); b_1ddf1(3); b_1ddf1(5); b_1ddf1(7); b_1ddf1(9);
        w8(0xCBB93, 0);
    }
}

// --- 0x1DA8B: family 3 index 1..8/A..C early-reflection/reverb styles --------
void EffectDriver::b_1da8b(int a1) {
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    const int m = a1 & 0xFF;
    const uint8_t family_idx = r8(0xCB90B);
    if (m == 255) {
        w8(0xCBB93, 1);
        b_1da8b(0); b_1da8b(1); b_1da8b(2); b_1da8b(3); b_1da8b(4);
        b_1da8b(9); b_1da8b(11); b_1da8b(12); b_1da8b(14);
        w8(0xCBB93, 0);
        w16(0xCB9EC, (r16(0xCBB82) == 1) ? 512 : 256);
        w16(0xCB9EA, (r16(0xCBB82) == 1) ? 512 : 256);
        return;
    }
    if (m > 9) {
        switch (m) {
            case 10: {
                const int16_t v13 = static_cast<int16_t>(
                    r16(0xCBADE) + f1ee5c(t16(0x4BC20u + 2u * static_cast<uint32_t>(r16(0xCBB54)))));
                const int16_t v14 = ti16(0x4BC20u + 2u * static_cast<uint32_t>(r16(0xCBB64)));
                w16(0xCBAE4, static_cast<uint16_t>(v13));
                w16(0xCBAD8, static_cast<uint16_t>(v13 + f1ee5c(static_cast<uint16_t>(v14))));
                f27f(2, tbl(0x48699));
                return;
            }
            case 11:
                f1f0f9(r16(0xCBB66), static_cast<int16_t>(r16(0xCBB52)),
                       t16(0x4BE20u + 2u * family_idx), 12,
                       tbl(0x48688), tbl(0x48680));
                f243(16, tbl(0x48688));
                return;
            case 12: {
                const int v12 = r16(0xCBB68);
                const int16_t v50 = static_cast<int16_t>(
                    (ti16_at(0x4BB18 - 2 * static_cast<int>(v12)) *
                     static_cast<int>(t8(0x4C488u + family_idx))) >> 8);
                const int16_t v4e = ti16(0x4BA18u + 2u * static_cast<uint32_t>(v12));
                w16(0xCBA50, static_cast<uint16_t>(v50));
                w16(0xCBA36, static_cast<uint16_t>(v50));
                w16(0xCBA4E, static_cast<uint16_t>(v4e));
                w16(0xCBA4C, static_cast<uint16_t>(v4e));
                w16(0xCBA4A, static_cast<uint16_t>(v4e));
                w16(0xCBA48, static_cast<uint16_t>(v4e));
                w16(0xCBA34, static_cast<uint16_t>(v4e));
                w16(0xCBA32, static_cast<uint16_t>(v4e));
                w16(0xCBA30, static_cast<uint16_t>(v4e));
                w16(0xCBA2E, static_cast<uint16_t>(v4e));
                f243(10, tbl(0x4869C));
                return;
            }
            case 14:
                w16(0xCB9FA, static_cast<uint16_t>(f1ee34(r16(0xCBB6C))));
                f243(1, tbl(0x486A6));
                return;
            default:
                return;
        }
    }
    if (m == 9) {
        const int16_t v11 = ti16_at(0x4BB18 - 2 * static_cast<int>(v1));
        const int16_t v10 = ti16(0x4BA18u + 2u * v1);
        w16(0xCBA68, static_cast<uint16_t>(v11));
        w16(0xCBA82, static_cast<uint16_t>(v11));
        w16(0xCBA6C, static_cast<uint16_t>(v10));
        w16(0xCBA86, static_cast<uint16_t>(v10));
        f243(1, tbl(0x486AC));
        f243(1, tbl(0x486AE));
        f243(2, tbl(0x486B1));
        return;
    }
    if (m == 0) {
        f1eb6c(r16(0xCBB50), t16(0x4BE20u + 2u * family_idx), tbl(0x48674));
        f243(12, tbl(0x48674));
        return;
    }
    if (m == 2) {
        const int16_t v13 = static_cast<int16_t>(
            r16(0xCBADE) + f1ee5c(t16(0x4BC20u + 2u * static_cast<uint32_t>(r16(0xCBB54)))));
        const int16_t v14 = ti16(0x4BC20u + 2u * static_cast<uint32_t>(r16(0xCBB64)));
        w16(0xCBAE4, static_cast<uint16_t>(v13));
        w16(0xCBAD8, static_cast<uint16_t>(v13 + f1ee5c(static_cast<uint16_t>(v14))));
        f27f(2, tbl(0x48699));
        return;
    }
    if (m == 3) {
        f1f3c6(1, 1, r8(0xCBB56), 64, 0, tbl(0x48650));
        return;
    }
    if (m == 4) {
        f1f3c6(1, 0, r8(0xCBB58), 64, 0, tbl(0x48654));
        return;
    }
    if (m == 1) {
        f1ef4f(static_cast<uint16_t>(r16(0xCBB52)), t16(0x4BE20u + 2u * family_idx), tbl(0x48664));
        uint8_t tmp[8];
        const uint8_t* v4 = tbl(0x48667);
        for (int i = 0; i < 4; ++i) {
            tmp[2 * i] = *(v4 - 1);
            tmp[2 * i + 1] = *v4;
            v4 += 4;
        }
        f27f(8, tmp);
        f1f0f9(r16(0xCBB66), static_cast<int16_t>(r16(0xCBB52)),
               t16(0x4BE20u + 2u * family_idx), 12,
               tbl(0x48688), tbl(0x48680));
        f27f(1, tbl(0x48687));
    }
}

// --- Stubs for builders not yet ported --------------------------------------
void EffectDriver::b_19723(int a1) {
    const int type = r8(0xCB909);
    const int m = a1 & 0xFF;
    const uint16_t type_tbl = static_cast<uint16_t>(t16(0x4BE20u + 2u * static_cast<uint32_t>(type)));
    auto label23 = [&]() {
        const int16_t v10 = static_cast<int16_t>(
            r16(0xCBAB2) +
            f1ee5c(static_cast<uint16_t>(t16(0x4BC20u + 2u * static_cast<uint32_t>(r16(0xCBB14))))));
        const int16_t v11 = static_cast<int16_t>(t16(0x4BC20u + 2u * static_cast<uint32_t>(r16(0xCBB24))));
        w16(0xCBB0E, static_cast<uint16_t>(v10));
        w16(0xCBAA0, static_cast<uint16_t>(v10 + f1ee5c(static_cast<uint16_t>(v11))));
        f27f(2, tbl(0x4812D));
    };
    if (m == 255) {
        w8(0xCBB93, 1);
        for (int k : {0, 1, 2, 3, 4, 11, 12, 14}) b_19723(k);
        w8(0xCBB93, 0);
        return;
    }
    if (m > 4) {
        if (m == 10) { label23(); return; }
        if (m == 11) {
            f1f0f9(static_cast<uint16_t>(r16(0xCBB26)), static_cast<int16_t>(r16(0xCBB12)),
                   type_tbl, 12, tbl(0x4CAAC), tbl(0x48124));
            f1eca6(static_cast<int16_t>(r16(0xCBB26)), type_tbl);
            f243(16, tbl(0x4CAAC));
            return;
        }
        if (m == 12) {
            const int v9 = r16(0xCBB28);
            const int16_t v = static_cast<int16_t>(
                (ti16_at(0x4BB18 - 2 * v9) * static_cast<int>(t8(0x4C488u + static_cast<uint32_t>(type)))) >> 8);
            w16(0xCB950, static_cast<uint16_t>(v));
            w16(0xCB946, static_cast<uint16_t>(v));
            const uint16_t v2 = t16(0x4BA18u + 2u * static_cast<uint32_t>(v9));
            w16(0xCB958, v2); w16(0xCB956, v2); w16(0xCB954, v2); w16(0xCB952, v2);
            w16(0xCB94E, v2); w16(0xCB94C, v2); w16(0xCB94A, v2); w16(0xCB948, v2);
            f243(10, tbl(0x48130));
            return;
        }
        if (m == 14) {
            w16(0xCB976, static_cast<uint16_t>(f1ee34(r16(0xCBB2C))));
            f243(1, tbl(0x4813A));
            return;
        }
        return;
    }
    if (m == 4) {
        f1f3c6(1, 0, r8(0xCBB18), 64, 0, tbl(0x48104));
        return;
    }
    if (m == 0) {
        f1eb6c(r16(0xCBB10), type_tbl, tbl(0x48118));
        f243(12, tbl(0x48118));
        return;
    }
    if (m == 1) {
        f1ef4f(static_cast<uint16_t>(r16(0xCBB12)), type_tbl, tbl(0x48108));
        uint8_t tmp[8];
        const uint8_t* v4 = tbl(0x4810B);
        for (int i = 0; i < 4; ++i) {
            tmp[2 * i] = *(v4 - 1);
            tmp[2 * i + 1] = *v4;
            v4 += 4;
        }
        f27f(8, tmp);
        f1f0f9(static_cast<uint16_t>(r16(0xCBB26)), static_cast<int16_t>(r16(0xCBB12)),
               type_tbl, 12, tbl(0x4CAAC), tbl(0x48124));
        f1eca6(static_cast<int16_t>(r16(0xCBB26)), type_tbl);
        f27f(1, tbl(0x4812B));
        return;
    }
    if (m == 2) { label23(); return; }
    if (m == 3) {
        const uint8_t b = static_cast<uint8_t>(t8(0x4813Cu + static_cast<uint32_t>(type)) + 64);
        f1f3c6(1, 1, r8(0xCBB16), static_cast<int>(b), 0, tbl(0x48100));
        return;
    }
}

void EffectDriver::b_19a39(int a1) {
    const int type = r8(0xCB909) & 0xFF;
    const int m = a1 & 0xFF;
    const uint16_t type_tbl = static_cast<uint16_t>(t16(0x4BE20u + 2u * static_cast<uint32_t>(type)));
    const int cb95 = r8(0xCBB95);
    const int cb94 = r8(0xCBB94);
    auto w48176 = [&]() -> uint16_t { return t16(0x48176u + 12u * static_cast<uint32_t>(cb95)); };
    auto w48178 = [&]() -> uint16_t { return t16(0x48178u + 12u * static_cast<uint32_t>(cb95)); };
    auto w4817a = [&]() -> uint16_t { return t16(0x4817Au + 12u * static_cast<uint32_t>(cb95)); };
    auto hi1a = [&]() -> uint16_t { return r16(0xCBB1C); };
    auto lo1e = [&]() -> uint16_t { return r16(0xCBB1E); };
    auto hi1e = [&]() -> uint16_t { return r16(0xCBB20); };
    auto p48161 = [&]() -> uint8_t { return t8(0x48161u + static_cast<uint32_t>(cb94)); };
    auto p48162 = [&]() -> uint8_t { return t8(0x48162u + static_cast<uint32_t>(cb94)); };
    auto p48163 = [&]() -> uint8_t { return t8(0x48163u + static_cast<uint32_t>(cb94)); };
    auto do_label21 = [&]() {
        if (type == 9 || type == 12) {
            const uint16_t v2 = hi1a();
            f1f064(r16(0xCBB12), p48163(), static_cast<uint16_t>(hi1e() + v2), tbl(0x48114));
        } else if (type == 10) {
            const uint16_t v2 = lo1e();
            f1f064(r16(0xCBB12), p48163(), static_cast<uint16_t>(hi1e() + v2), tbl(0x48114));
        } else if (type == 11) {
            const uint16_t v2 = r16(0xCBB1A);
            f1f064(r16(0xCBB12), p48163(), static_cast<uint16_t>(hi1e() + v2), tbl(0x48114));
        }
        f27f(3, tbl(0x48115));
    };
    switch (m) {
        case 0:
            f1ebda(r16(0xCBB10), static_cast<int16_t>(w48176()), r16(0xCBB1A), tbl(0x48118));
            f1ebda(r16(0xCBB10), static_cast<int16_t>(w48178()), r16(0xCBB1C), tbl(0x4811B));
            f1ebda(r16(0xCBB10), static_cast<int16_t>(w4817a()), r16(0xCBB1E), tbl(0x4811E));
            if (type == 9 || type == 12) {
                f1ebda(r16(0xCBB10), static_cast<int16_t>(w48178()),
                       static_cast<uint16_t>(hi1a() + hi1e()), tbl(0x48121));
            } else if (type == 10) {
                f1ebda(r16(0xCBB10), static_cast<int16_t>(w4817a()),
                       static_cast<uint16_t>(lo1e() + hi1e()), tbl(0x48121));
            } else if (type == 11) {
                f1ebda(r16(0xCBB10), static_cast<int16_t>(w48176()),
                       static_cast<uint16_t>(r16(0xCBB1A) + hi1e()), tbl(0x48121));
            }
            f243(12, tbl(0x48118));
            return;
        case 1:
            f1f064(r16(0xCBB12), 0, r16(0xCBB1A), tbl(0x48108));
            f1f064(r16(0xCBB12), p48161(), r16(0xCBB1C), tbl(0x4810C));
            f1f064(r16(0xCBB12), p48162(), r16(0xCBB1E), tbl(0x48110));
            do_label21();
            f27f(2, tbl(0x4810A));
            f27f(2, tbl(0x4810E));
            f27f(2, tbl(0x48112));
            f27f(2, tbl(0x48116));
            f1f0f9(static_cast<uint16_t>(r16(0xCBB26)), static_cast<int16_t>(r16(0xCBB12)),
                   type_tbl, 12, tbl(0x4CAAC), tbl(0x48124));
            f27f(1, tbl(0x4812B));
            return;
        case 2: case 10: {
            const int16_t v3 = static_cast<int16_t>(
                r16(0xCBAB2) +
                f1ee5c(static_cast<uint16_t>(t16(0x4BC20u + 2u * static_cast<uint32_t>(r16(0xCBB14))))));
            const int16_t v9 = static_cast<int16_t>(
                t16(0x4BC20u + 2u * static_cast<uint32_t>(r16(0xCBB24))));
            w16(0xCBB0E, static_cast<uint16_t>(v3));
            w16(0xCBAA0, static_cast<uint16_t>(v3 + f1ee5c(static_cast<uint16_t>(v9))));
            f27f(2, tbl(0x4812D));
            return;
        }
        case 3:
            f1f3c6(1, 1, r8(0xCBB16), 64, 0, tbl(0x48100));
            return;
        case 4:
            f1f3c6(1, 0, r8(0xCBB18), 64, 0, tbl(0x48104));
            return;
        case 5:
            f1ebda(r16(0xCBB10), static_cast<int16_t>(w48176()), r16(0xCBB1A), tbl(0x48118));
            f1f064(r16(0xCBB12), 0, r16(0xCBB1A), tbl(0x48108));
            f27f(3, tbl(0x48109));
            f243(3, tbl(0x48118));
            if (type == 11) {
                f1ebda(r16(0xCBB10), static_cast<int16_t>(w48176()),
                       static_cast<uint16_t>(r16(0xCBB1A) + hi1e()), tbl(0x48121));
                f1f064(r16(0xCBB12), p48163(),
                       static_cast<uint16_t>(r16(0xCBB1A) + hi1e()), tbl(0x48114));
                f27f(3, tbl(0x48115));
                f243(3, tbl(0x48121));
            }
            return;
        case 6:
            f1ebda(r16(0xCBB10), static_cast<int16_t>(w48178()), r16(0xCBB1C), tbl(0x4811B));
            f1f064(r16(0xCBB12), p48161(), r16(0xCBB1C), tbl(0x4810C));
            f27f(3, tbl(0x4810D));
            f243(3, tbl(0x4811B));
            if (type == 9 || type == 12) {
                f1ebda(r16(0xCBB10), static_cast<int16_t>(w48178()),
                       static_cast<uint16_t>(hi1a() + hi1e()), tbl(0x48121));
                f1f064(r16(0xCBB12), p48163(),
                       static_cast<uint16_t>(hi1a() + hi1e()), tbl(0x48114));
                f27f(3, tbl(0x48115));
                f243(3, tbl(0x48121));
            }
            return;
        case 7:
            f1ebda(r16(0xCBB10), static_cast<int16_t>(w4817a()), r16(0xCBB1E), tbl(0x4811E));
            f1f064(r16(0xCBB12), p48162(), r16(0xCBB1E), tbl(0x48110));
            f27f(3, tbl(0x48111));
            f243(3, tbl(0x4811E));
            if (type == 10) {
                f1ebda(r16(0xCBB10), static_cast<int16_t>(w4817a()),
                       static_cast<uint16_t>(lo1e() + hi1e()), tbl(0x48121));
                f1f064(r16(0xCBB12), p48163(),
                       static_cast<uint16_t>(lo1e() + hi1e()), tbl(0x48114));
                f27f(3, tbl(0x48115));
                f243(3, tbl(0x48121));
            }
            return;
        case 8:
            if (type == 9 || type == 12) {
                f1ebda(r16(0xCBB10), static_cast<int16_t>(w48178()),
                       static_cast<uint16_t>(hi1a() + hi1e()), tbl(0x48121));
            } else if (type == 10) {
                f1ebda(r16(0xCBB10), static_cast<int16_t>(w4817a()),
                       static_cast<uint16_t>(lo1e() + hi1e()), tbl(0x48121));
            } else if (type == 11) {
                f1ebda(r16(0xCBB10), static_cast<int16_t>(w48176()),
                       static_cast<uint16_t>(r16(0xCBB1A) + hi1e()), tbl(0x48121));
            }
            if (type == 9 || type == 12 || type == 10 || type == 11) {
                const uint16_t v2 = (type == 9 || type == 12) ? hi1a()
                    : (type == 10 ? lo1e() : r16(0xCBB1A));
                f1f064(r16(0xCBB12), p48163(),
                       static_cast<uint16_t>(v2 + hi1e()), tbl(0x48114));
            }
            f27f(3, tbl(0x48115));
            f243(3, tbl(0x48121));
            return;
        case 11:
            f1f0f9(static_cast<uint16_t>(r16(0xCBB26)), static_cast<int16_t>(r16(0xCBB12)),
                   type_tbl, 12, tbl(0x4CAAC), tbl(0x48124));
            f1eca6(static_cast<int16_t>(r16(0xCBB26)), type_tbl);
            f243(16, tbl(0x4CAAC));
            return;
        case 12: {
            const int v4 = r16(0xCBB28);
            const int16_t v = static_cast<int16_t>(
                (ti16_at(0x4BB18 - 2 * v4) * static_cast<int>(t8(0x4C488u + static_cast<uint32_t>(type)))) >> 8);
            w16(0xCB950, static_cast<uint16_t>(v));
            w16(0xCB946, static_cast<uint16_t>(v));
            const uint16_t v2 = t16(0x4BA18u + 2u * static_cast<uint32_t>(v4));
            w16(0xCB958, v2); w16(0xCB956, v2); w16(0xCB954, v2); w16(0xCB952, v2);
            w16(0xCB94E, v2); w16(0xCB94C, v2); w16(0xCB94A, v2); w16(0xCB948, v2);
            f243(10, tbl(0x48130));
            return;
        }
        case 14:
            w16(0xCB976, static_cast<uint16_t>(f1ee34(r16(0xCBB2C))));
            f243(1, tbl(0x4813A));
            return;
        case 255: {
            const int idx = type & 7;
            const uint8_t v7 = t8(0x48150u + static_cast<uint32_t>(idx));
            const uint8_t v8 = t8(0x48158u + static_cast<uint32_t>(idx));
            w8(0xCBB93, 1);
            w8(0xCBB95, v7);
            w8(0xCBB94, v8);
            for (int k : {0, 1, 2, 3, 4, 11, 12, 14}) b_19a39(k);
            w8(0xCBB93, 0);
            return;
        }
        default:
            return;
    }
}
void EffectDriver::b_1a2fd(int a1) {
    const int m = a1 & 0xFF;
    if (m <= 6) {
        if (m >= 5) {
            f1f3c6(1, 18, r8(0xCBB3A), r8(0xCBB3C), 0, tbl(0x481A0));
            f1f3c6(1, 18, r8(0xCBB3A), r8(0xCBB3C), 0, tbl(0x481A8));
            return;
        }
        if (m == 0) {
            f20264(r16(0xCBB30) & 0xFF, tbl(0x481AF));
            return;
        }
        if (m == 1) {
            const uint8_t v = static_cast<uint8_t>(2 * r8(0xCBB32));
            f202bf(v, tbl(0x481B4));
            f202bf(v, tbl(0x481B5));
            f202bf(v, tbl(0x481B6));
            return;
        }
        if (m == 2) {
            const uint16_t v = static_cast<uint16_t>(f1ee48(r16(0xCBB34)));
            w16(0xCB994, v);
            w16(0xCB9AE, v);
            f243(2, tbl(0x481B8));
            return;
        }
        if (m == 3) {
            // LABEL_11
            const int16_t v2 = f1ee5c(static_cast<uint16_t>(
                t16(0x4BB20u + 2u * static_cast<uint32_t>(r16(0xCBB36)))));
            int16_t v3 = static_cast<int16_t>(r16(0xCBAC6));
            const uint16_t base = static_cast<uint16_t>(v3 + v2);
            w16(0xCBAA2, static_cast<uint16_t>(base + 1));
            w16(0xCBAA4, static_cast<uint16_t>(base + 2));
            w16(0xCBAB6, static_cast<uint16_t>(base + 65));
            w16(0xCBAB8, static_cast<uint16_t>(base + 66));
            if (r16(0xCBB4C) == 1) {
                w16(0xCB9B0, 0);
                v3 = static_cast<int16_t>(
                    (static_cast<uint16_t>(r16(0xCB90E) - r16(0xCB90C) - 1) / 2) + 1);
                w16(0xCBABC, static_cast<uint16_t>(v3));
            } else {
                w16(0xCBABC, 0);
                w16(0xCB9B0, 512);
            }
            const uint16_t v4 = static_cast<uint16_t>(v2 + v3);
            w16(0xCBAAC, static_cast<uint16_t>(v4 + 1));
            w16(0xCBAAE, static_cast<uint16_t>(v4 + 2));
            w16(0xCBAC2, static_cast<uint16_t>(v4 + 65));
            w16(0xCBAC4, static_cast<uint16_t>(v4 + 66));
            f243(1, tbl(0x481C6));
            f27f(4, tbl(0x481BD));
            f27f(5, tbl(0x481C1));
            b_1a2fd(5);
            b_1a2fd(7);
            return;
        }
        return;
    }
    if (m >= 7 && m <= 8) {
        f1f3c6(1, 3, r8(0xCBB3E), r8(0xCBB40), 0, tbl(0x481A4));
        f1f3c6(1, 3, r8(0xCBB3E), r8(0xCBB40), 0, tbl(0x481AC));
        return;
    }
    if (m == 14) {
        // LABEL_11 (same as m == 3 path)
        const int16_t v2 = f1ee5c(static_cast<uint16_t>(
            t16(0x4BB20u + 2u * static_cast<uint32_t>(r16(0xCBB36)))));
        int16_t v3 = static_cast<int16_t>(r16(0xCBAC6));
        const uint16_t base = static_cast<uint16_t>(v3 + v2);
        w16(0xCBAA2, static_cast<uint16_t>(base + 1));
        w16(0xCBAA4, static_cast<uint16_t>(base + 2));
        w16(0xCBAB6, static_cast<uint16_t>(base + 65));
        w16(0xCBAB8, static_cast<uint16_t>(base + 66));
        if (r16(0xCBB4C) == 1) {
            w16(0xCB9B0, 0);
            v3 = static_cast<int16_t>(
                (static_cast<uint16_t>(r16(0xCB90E) - r16(0xCB90C) - 1) / 2) + 1);
            w16(0xCBABC, static_cast<uint16_t>(v3));
        } else {
            w16(0xCBABC, 0);
            w16(0xCB9B0, 512);
        }
        const uint16_t v4 = static_cast<uint16_t>(v2 + v3);
        w16(0xCBAAC, static_cast<uint16_t>(v4 + 1));
        w16(0xCBAAE, static_cast<uint16_t>(v4 + 2));
        w16(0xCBAC2, static_cast<uint16_t>(v4 + 65));
        w16(0xCBAC4, static_cast<uint16_t>(v4 + 66));
        f243(1, tbl(0x481C6));
        f27f(4, tbl(0x481BD));
        f27f(5, tbl(0x481C1));
        b_1a2fd(5);
        b_1a2fd(7);
        return;
    }
    if (m == 255) {
        w16(0xCB9E2, static_cast<uint16_t>(f1ef0c(512)));
        w16(0xCB9D0, r16(0xCB9E2));
        const int type = r8(0xCB90A);
        if (type >= 4 && type < 0x0F) {
            w16(0xCB9E4, static_cast<uint16_t>(f1ef0c(512)));
            w16(0xCB9D2, r16(0xCB9E4));
        }
        w8(0xCBB93, 1);
        b_1a2fd(0); b_1a2fd(1); b_1a2fd(2); b_1a2fd(3);
        w8(0xCBB93, 0);
    }
}

void EffectDriver::b_1a59a(int a1) {
    const int m = a1 & 0xFF;
    if (m <= 6) {
        if (m >= 5) {
            f1f3c6(1, 18, r8(0xCBB3A), r8(0xCBB3C), 0, tbl(0x481A0));
            f1f3c6(1, 18, r8(0xCBB3A), r8(0xCBB3C), 0, tbl(0x481A8));
            return;
        }
        if (m == 0) {
            f20264(r16(0xCBB30) & 0xFF, tbl(0x481AF));
            return;
        }
        if (m == 1) {
            const uint8_t v = r8(0xCBB32);
            f202bf(v, tbl(0x481B4));
            f202bf(v, tbl(0x481B5));
            return;
        }
        if (m == 2) {
            const uint16_t v = static_cast<uint16_t>(f1ee34(r16(0xCBB34)));
            w16(0xCB994, v);
            w16(0xCB9AE, v);
            f243(2, tbl(0x481B8));
            return;
        }
        if (m == 3) {
            const int16_t v2 = f1ee5c(static_cast<uint16_t>(
                t16(0x4BB20u + 2u * static_cast<uint32_t>(r16(0xCBB36)))));
            int16_t v3 = static_cast<int16_t>(r16(0xCBAC6));
            const uint16_t base = static_cast<uint16_t>(v3 + v2);
            w16(0xCBAA2, static_cast<uint16_t>(base + 1));
            w16(0xCBAA4, static_cast<uint16_t>(base + 2));
            if (r16(0xCBB4C) == 1) {
                w16(0xCB9B0, 0);
                v3 = static_cast<int16_t>(
                    (static_cast<uint16_t>(r16(0xCB90E) - r16(0xCB90C) - 1) / 2) + 1);
                w16(0xCBABC, static_cast<uint16_t>(v3));
            } else {
                w16(0xCBABC, 0);
                w16(0xCB9B0, 512);
            }
            const uint16_t v4 = static_cast<uint16_t>(v2 + v3);
            w16(0xCBAAC, static_cast<uint16_t>(v4 + 1));
            w16(0xCBAAE, static_cast<uint16_t>(v4 + 2));
            f243(1, tbl(0x481C6));
            f27f(2, tbl(0x481BD));
            f27f(3, tbl(0x481C1));
            b_1a59a(5);
            b_1a59a(7);
            return;
        }
        return;
    }
    if (m >= 7 && m <= 8) {
        f1f3c6(1, 3, r8(0xCBB3E), r8(0xCBB40), 0, tbl(0x481A4));
        f1f3c6(1, 3, r8(0xCBB3E), r8(0xCBB40), 0, tbl(0x481AC));
        return;
    }
    if (m == 13) {
        f2028b(r8(0xCBB4A), tbl(0x481B0));
        return;
    }
    if (m == 14) {
        const int16_t v2 = f1ee5c(static_cast<uint16_t>(
            t16(0x4BB20u + 2u * static_cast<uint32_t>(r16(0xCBB36)))));
        int16_t v3 = static_cast<int16_t>(r16(0xCBAC6));
        const uint16_t base = static_cast<uint16_t>(v3 + v2);
        w16(0xCBAA2, static_cast<uint16_t>(base + 1));
        w16(0xCBAA4, static_cast<uint16_t>(base + 2));
        if (r16(0xCBB4C) == 1) {
            w16(0xCB9B0, 0);
            v3 = static_cast<int16_t>(
                (static_cast<uint16_t>(r16(0xCB90E) - r16(0xCB90C) - 1) / 2) + 1);
            w16(0xCBABC, static_cast<uint16_t>(v3));
        } else {
            w16(0xCBABC, 0);
            w16(0xCB9B0, 512);
        }
        const uint16_t v4 = static_cast<uint16_t>(v2 + v3);
        w16(0xCBAAC, static_cast<uint16_t>(v4 + 1));
        w16(0xCBAAE, static_cast<uint16_t>(v4 + 2));
        f243(1, tbl(0x481C6));
        f27f(2, tbl(0x481BD));
        f27f(3, tbl(0x481C1));
        b_1a59a(5);
        b_1a59a(7);
        return;
    }
    if (m == 255) {
        w16(0xCB9E2, static_cast<uint16_t>(f1ef0c(512)));
        w16(0xCB9D0, r16(0xCB9E2));
        w8(0xCBB93, 1);
        b_1a59a(0); b_1a59a(1); b_1a59a(2); b_1a59a(3); b_1a59a(13);
        w8(0xCBB93, 0);
    }
}
// --- shared modulation coefficient helpers ---------------------------------

// sub_1BC23: write one modulation-depth coefficient (linear across -127..127).
void EffectDriver::b_1bc23(const uint8_t* ids, int a2) {
    const int8_t v = static_cast<int8_t>(a2);
    int16_t w;
    if (v == 127) {
        w = 513;
    } else if (v == -127) {
        w = 511;
    } else {
        const int32_t num = static_cast<int32_t>(v) * 512;
        w = static_cast<int16_t>((num / -127) & 0x3FF);
    }
    w16(kWordCB910 + 2u * ids[0], static_cast<uint16_t>(w));
    f243(1, ids);
}

// sub_1BC6A: build a four-entry filter block, with a special curve for the
// 0x4820C id group used by auto-pan/phaser paths.
void EffectDriver::b_1bc6a(const uint8_t* ids, int a2) {
    if (a2 == 0) {
        w16(kWordCB910 + 2u * ids[0], 927);
        w16(kWordCB910 + 2u * ids[1], 1023);
        w16(kWordCB910 + 2u * ids[2], 256);
    } else {
        int16_t v7;
        if (ids == tbl(0x4820C)) {
            const int v4 = static_cast<int>(r16(0xCB9EA) >> 7) *
                           static_cast<int>(r16(0xCB9F0) >> 7);
            int base = static_cast<int>(r32(0xCB9FE) & 0x380u);
            int add = 0;
            if (v4 >= 2) {
                if (v4 >= 4) {
                    if (v4 >= 8) add = (v4 >= 16) ? 512 : 384;
                    else add = 256;
                } else {
                    add = 128;
                }
            }
            const int v5 = base + add;
            if (v5 >= 896) {
                v7 = 895;
            } else {
                v7 = static_cast<int16_t>((r32(0xCB9FE) & 0x7Fu) |
                                          static_cast<uint32_t>(v5));
            }
        } else {
            v7 = static_cast<int16_t>(r32(0xCB9FE) & 0xFFFFu);
        }
        w16(kWordCB910 + 2u * ids[1], static_cast<uint16_t>(v7));
        w16(kWordCB910 + 2u * ids[0], static_cast<uint16_t>(v7));
        const int16_t v8 = static_cast<int16_t>(v7 >> 4);
        const int16_t v3 = v8 <= 10 ? v8 : 10;
        w16(kWordCB910 + 2u * ids[2], static_cast<uint16_t>(v3 + 245));
    }
    w16(kWordCB910 + 2u * ids[3], 960);
    f243(4, ids);
}

// sub_1BDAF: shared four-entry filter block for variation builders.
void EffectDriver::b_1bdaf(const uint8_t* ids) {
    const uint32_t raw = r32(0xCB9FE);
    const int16_t v1 = static_cast<int16_t>(raw & 0xFFFFu);
    if (ids == tbl(0x4820C)) {
        int16_t v2;
        if (static_cast<uint16_t>((raw & 0x380u) + 128u) >= 0x380u) {
            v2 = 895;
        } else {
            v2 = static_cast<int16_t>((raw & 0x7Fu) |
                                      ((raw & 0x380u) + 128u));
        }
        w16(kWordCB910 + 2u * ids[0], static_cast<uint16_t>(raw & 0xFFFFu));
        w16(kWordCB910 + 2u * ids[1], static_cast<uint16_t>(v2));
    } else {
        const int8_t b = static_cast<int8_t>(raw & 0xFFu);
        w16(kWordCB910 + 2u * ids[0], static_cast<uint16_t>(
            (raw & 0x380u) |
            ((static_cast<int>(b) >> 1) & 0x3F)));
        w16(kWordCB910 + 2u * ids[1], static_cast<uint16_t>(v1));
    }
    w16(kWordCB910 + 2u * ids[2], 256);
    w16(kWordCB910 + 2u * ids[3], 960);
    f243(4, ids);
}

// sub_1D08E: clamp 0..191 and map through word_4BE88.
int16_t EffectDriver::b_1d08e(int a1) const {
    int16_t v = static_cast<int16_t>(a1);
    if (v >= 0) {
        if (v > 191) v = 191;
    } else {
        v = 0;
    }
    return ti16(0x4BE88u + 4u * static_cast<uint32_t>(v));
}

// sub_1D0AE: early-reflection tap coefficient generator.
void EffectDriver::b_1d0ae() {
    const int idx = r8(0xCB90B);
    uint16_t v0;
    if (idx == 3) {
        v0 = static_cast<uint16_t>(r16(0xCBB50) + 6);
    } else if (idx == 4) {
        v0 = static_cast<uint16_t>(r16(0xCBB50) + 8);
    } else {
        v0 = r16(0xCBB50);
    }
    const int v11 = static_cast<int>(
        t8(0x48380u + static_cast<uint32_t>(r16(0xCBB52) & 0xFFu)));
    const int v2 = static_cast<int>(
        t8(0x48400u + static_cast<uint32_t>(r16(0xCBB64) & 0xFFu))) - 128;
    const int16_t v3 = f1ee5c(
        t16(0x4BC20u + 2u * static_cast<uint32_t>(r16(0xCBB56))));
    const int v4 = 0xFFFF - static_cast<int>(r16(0xCB90E));
    const uint16_t v10 = static_cast<uint16_t>(r16(0xCBAEA) + v3);
    const uint8_t* id_a = tbl(0x48304);
    const uint8_t* id_b = tbl(0x48314);
    for (int i = 0; i < 14; ++i) {
        const uint32_t off = 56u * static_cast<uint32_t>(v0) +
                             4u * static_cast<uint32_t>(i);
        const uint16_t tap = ti16(0x48410u + off);
        const int16_t tap_off = ti16(0x48410u + off + 2u);
        const int term = (v11 * static_cast<int>(f1eeb4(tap))) / 10;
        int16_t v7;
        int16_t result;
        if (static_cast<int>(v10) + term > v4) {
            v7 = static_cast<int16_t>(v4);
            result = 0;
        } else {
            v7 = static_cast<int16_t>(static_cast<int>(v10) + term);
            if (tap_off <= 0) {
                result = static_cast<int16_t>(
                    (-static_cast<int>(b_1d08e(v2 - tap_off))) & 0x3FF);
            } else {
                result = b_1d08e(tap_off + v2);
            }
        }
        w16(kWordCBA90 + 2u * static_cast<uint32_t>(id_a[i]),
            static_cast<uint16_t>(v7));
        w16(kWordCB910 + 2u * static_cast<uint32_t>(id_b[i]),
            static_cast<uint16_t>(result));
    }
}

// sub_1E027: variation reverb/auto-wah type-9 modulation coefficient helper.
void EffectDriver::b_1e027(int16_t a1) {
    const int16_t v2 = ti16_at(0x4BB18 - 2 * static_cast<int>(a1));
    const int16_t v1 = ti16(0x4BA18u + 2u * static_cast<uint32_t>(a1));
    w16(0xCBA68, static_cast<uint16_t>(v2));
    w16(0xCBA82, static_cast<uint16_t>(v2));
    w16(0xCBA6C, static_cast<uint16_t>(v1));
    w16(0xCBA86, static_cast<uint16_t>(v1));
    f243(1, tbl(0x486AC));
    f243(1, tbl(0x486AE));
    f243(2, tbl(0x486B1));
}

// --- 0x1A801: chorus/celeste (family 0 idx 2..7,0x14,0x15) and delay delays
void EffectDriver::b_1a801(int a1) {
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    int m = a1 & 0xFF;
    if (m <= 6) {
        if (m >= 5) {
            const int sel = (r16(0xCBB82) != 0 || r16(0xCBB6C) != 0) ? 19 : 2;
            f1f3c6(1, sel, r8(0xCBB5A), r8(0xCBB5C), 0, tbl(0x481D0));
            f1f3c6(1, sel, r8(0xCBB5A), r8(0xCBB5C), 0, tbl(0x481D8));
            return;
        }
        if (m == 0) {
            f20264(r8(0xCBB50), tbl(0x481E6));
            return;
        }
        if (m == 1) {
            const uint8_t v9 = static_cast<uint8_t>(2u * r8(0xCBB52));
            f202bf(v9, tbl(0x481F1));
            f202bf(v9, tbl(0x481F4));
            f202bf(v9, tbl(0x481F7));
            f202bf(v9, tbl(0x481F9));
            return;
        }
        if (m == 2) {
            const int16_t v = f1ee48(r16(0xCBB54));
            w16(0xCBA6E, static_cast<uint16_t>(v));
            w16(0xCBA66, static_cast<uint16_t>(v));
            f243(2, tbl(0x48210));
            return;
        }
        if (m != 3) return;
    } else {
        if (m < 7) return;
        if (m <= 8) {
            f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x481D4));
            f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x481DC));
            return;
        }
        if (m != 9 && m != 14) {
            if (m == 255) {
                w8(0xCBB93, 1);
                b_1a801(0);
                b_1a801(1);
                b_1a801(2);
                b_1a801(3);
                w8(0xCBB93, 0);
            }
            return;
        }
    }

    if (m == 3 || m == 14) {
        const int16_t v3 = f1ee5c(
            t16(0x4BB20u + 2u * static_cast<uint32_t>(r16(0xCBB56))));
        const uint16_t d04 = r16(0xCBB04);
        w16(0xCBAE0, static_cast<uint16_t>(d04 + v3 + 1));
        w16(0xCBAE2, static_cast<uint16_t>(d04 + v3 + 2));
        w16(0xCBAF8, static_cast<uint16_t>(d04 + v3 + 66));
        w16(0xCBAF6, static_cast<uint16_t>(d04 + v3 + 65));
        int16_t v4;
        if (r16(0xCBB6C) != 0) {
            w16(0xCBA64, 0);
            v4 = static_cast<int16_t>(
                ((0xFFFFu - r16(0xCB90E)) / 2u) + 1u);
            w16(0xCBB06, static_cast<uint16_t>(v4));
        } else {
            w16(0xCBA64, 512);
            v4 = static_cast<int16_t>(d04);
            w16(0xCBB06, 0);
        }
        const int16_t v5 = static_cast<int16_t>(v3 + v4);
        w16(0xCBAEA, static_cast<uint16_t>(v5 + 1));
        w16(0xCBAEC, static_cast<uint16_t>(v5 + 2));
        w16(0xCBB00, static_cast<uint16_t>(v5 + 65));
        w16(0xCBB02, static_cast<uint16_t>(v5 + 66));
        f243(1, tbl(0x48220));
        f27f(4, tbl(0x48215));
        f27f(5, tbl(0x48219));
        b_1a801(5);
        b_1a801(7);
        m = 9;
    }

    if (m == 9) {
        const int16_t v7a = ti16_at(0x4BA10 - 2 * static_cast<int>(v1));
        int16_t v7 = v7a;
        if (r16(0xCBB6C) == 1) {
            v7 = static_cast<int16_t>(7 * static_cast<int>(v7) / 10);
        }
        int16_t v82 = ti16(0x4B910u + 2u * static_cast<uint32_t>(v1));
        w16(0xCBA80, static_cast<uint16_t>(v7));
        w16(0xCBA74, static_cast<uint16_t>(v7));
        if (r16(0xCBB6C) == 0 && r16(0xCBB82) == 0) {
            v82 = static_cast<int16_t>(7 * static_cast<int>(v82) / 10);
        }
        const int16_t v82s = f1ef28(v82);
        w16(0xCBA82, static_cast<uint16_t>(v82s));
        w16(0xCBA78, static_cast<uint16_t>(v82s));
        if (r8(0xCB90B) >= 5) {
            const int16_t v86 = f1ef28(v82);
            w16(0xCBA86, static_cast<uint16_t>(v86));
            w16(0xCBA7A, static_cast<uint16_t>(v86));
        }
        f243(6, tbl(0x48224));
    }
}

// --- 0x1B394: ECHO (family 0 idx 0x10) -------------------------------------
void EffectDriver::b_1b394(int a1) {
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    const int m = a1 & 0xFF;
    switch (m) {
        case 0:
            w16(0xCBAE0, static_cast<uint16_t>(
                r16(0xCBB04) + f1ee5c(r16(0xCBB50))));
            f27f(1, tbl(0x48215));
            return;
        case 1:
            w16(0xCBA66, static_cast<uint16_t>(f1ee34(r16(0xCBB52))));
            f243(1, tbl(0x48210));
            return;
        case 2:
            w16(0xCBAEA, static_cast<uint16_t>(
                r16(0xCBB06) + f1ee5c(r16(0xCBB54))));
            f27f(1, tbl(0x4821a));
            return;
        case 3:
            w16(0xCBA6E, static_cast<uint16_t>(f1ee34(r16(0xCBB56))));
            f243(1, tbl(0x48211));
            return;
        case 4:
            f20102(0, r8(0xCBB58), 64, tbl(0x481E0));
            f20102(0, r8(0xCBB58), 64, tbl(0x481E4));
            return;
        case 5:
            w16(0xCBAF6, static_cast<uint16_t>(
                r16(0xCBB04) + f1ee5c(r16(0xCBB5A))));
            f27f(1, tbl(0x48217));
            return;
        case 6:
            w16(0xCBB00, static_cast<uint16_t>(
                r16(0xCBB06) + f1ee5c(r16(0xCBB5C))));
            f27f(1, tbl(0x4821C));
            return;
        case 7:
        case 9: {
            const int16_t v4 = ti16_at(0x4BB18 - 2 * static_cast<int>(v1));
            const int16_t v5 = ti16(0x4BA18u + 2u * static_cast<uint32_t>(v1));
            w16(0xCBA82, static_cast<uint16_t>(v5));
            w16(0xCBA78, static_cast<uint16_t>(v5));
            w16(0xCBA80, static_cast<uint16_t>(v4));
            w16(0xCBA74, static_cast<uint16_t>(v4));
            const float prod = static_cast<float>(static_cast<double>(v5) *
                static_cast<double>(tf32(0x4B710u +
                    4u * static_cast<uint32_t>(r16(0xCBB5E)))));
            const int16_t v86 = trunc_i16(prod);
            w16(0xCBA86, static_cast<uint16_t>(v86));
            w16(0xCBA7A, static_cast<uint16_t>(v86));
            f243(6, tbl(0x48224));
            return;
        }
        case 0x0C:
        case 0x0D:
            f1f3c6(1, 2, r8(0xCBB68), r8(0xCBB6A), 0, tbl(0x481D0));
            f1f3c6(1, 2, r8(0xCBB68), r8(0xCBB6A), 0, tbl(0x481D8));
            return;
        case 0x0E:
        case 0x0F:
            f1f3c6(1, 3, r8(0xCBB6C), r8(0xCBB6E), 0, tbl(0x481D4));
            f1f3c6(1, 3, r8(0xCBB6C), r8(0xCBB6E), 0, tbl(0x481DC));
            return;
        case 0xFF:
            w16(0xCBB06, static_cast<uint16_t>(
                ((0xFFFFu - r16(0xCB90E)) / 2u) + 1u));
            w8(0xCBB93, 1);
            b_1b394(0); b_1b394(1); b_1b394(2); b_1b394(3); b_1b394(4);
            b_1b394(5); b_1b394(6); b_1b394(7); b_1b394(12); b_1b394(14);
            w8(0xCBB93, 0);
            return;
        default:
            return;
    }
}

// --- 0x1B9A0: family 0 idx 0x12 (unused) -----------------------------------
void EffectDriver::b_1b9a0(int a1) {
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    const int m = a1 & 0xFF;
    if (m <= 8) {
        if (m >= 7) {
            f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x481D4));
            f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x481DC));
            return;
        }
        if (m == 0) {
            w16(0xCBAF6, static_cast<uint16_t>(
                r16(0xCBB04) + f1ee5c(
                    t16(0x4BB20u + 2u * static_cast<uint32_t>(r16(0xCBB50))))));
            f27f(1, tbl(0x48217));
            return;
        }
        if (m != 1) {
            if (m > 4 && m <= 6) {
                f1f3c6(1, 2, r8(0xCBB5A), r8(0xCBB5C), 0, tbl(0x481D0));
                f1f3c6(1, 2, r8(0xCBB5A), r8(0xCBB5C), 0, tbl(0x481D8));
            }
            return;
        }
    } else if (m != 9) {
        if (m == 255) {
            w8(0xCBB93, 1);
            b_1b9a0(0); b_1b9a0(1); b_1b9a0(5); b_1b9a0(7);
            w8(0xCBB93, 0);
        }
        return;
    }
    const int16_t v4 = ti16_at(0x4BA10 - 2 * static_cast<int>(v1));
    int16_t v5 = ti16(0x4B910u + 2u * static_cast<uint32_t>(v1));
    w16(0xCBA7E, static_cast<uint16_t>(v4));
    w16(0xCBA74, static_cast<uint16_t>(v4));
    int16_t v7 = v5;
    if (r16(0xCBB82) == 0) {
        v7 = static_cast<int16_t>(v5 >> 1);
        v5 = static_cast<int16_t>(v5 >> 1);
    }
    if (v7 == 512) {
        v5 = 511;
        v7 = 511;
    }
    int16_t v6 = static_cast<int16_t>((-static_cast<int>(v5)) & 0x3FF);
    if (r16(0xCBB52) == 1) {
        w16(0xCBA7A, static_cast<uint16_t>(v6));
        v6 = v7;
    } else {
        w16(0xCBA7A, static_cast<uint16_t>(v7));
    }
    w16(0xCBA84, static_cast<uint16_t>(v6));
    f243(1, tbl(0x48224));
    f243(1, tbl(0x48226));
    f243(2, tbl(0x4822C));
}

// --- 0x1BB73: 2-band EQ stereo (family 0 idx 0x13) --------------------------
void EffectDriver::b_1bb73(int a1) {
    const int m = a1 & 0xFF;
    if (m <= 1) {
        f1f3c6(1, 2, r8(0xCBB50), r8(0xCBB52), 0, tbl(0x481D0));
        f1f3c6(1, 2, r8(0xCBB50), r8(0xCBB52), 0, tbl(0x481D8));
    } else if (m <= 3) {
        f1f3c6(1, 3, r8(0xCBB54), r8(0xCBB56), 0, tbl(0x481D4));
        f1f3c6(1, 3, r8(0xCBB54), r8(0xCBB56), 0, tbl(0x481DC));
    } else if (m == 0xFF) {
        w8(0xCBB93, 1);
        b_1bb73(0);
        b_1bb73(2);
        w8(0xCBB93, 0);
    }
}

// --- 0x1BE48: SYMPHONIC (family 0 idx 0x0A) --------------------------------
void EffectDriver::b_1be48(int a1) {
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    const int m = a1 & 0xFF;
    if (m > 6) {
        if (m >= 7) {
            if (m <= 8) {
                f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x481D4));
                f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x481DC));
            } else if (m == 9) {
                const int16_t v5 = ti16_at(0x4BA10 - 2 * static_cast<int>(v1));
                const int16_t v6 = ti16(0x4B910u + 2u * static_cast<uint32_t>(v1));
                w16(0xCBA80, static_cast<uint16_t>(v5));
                w16(0xCBA74, static_cast<uint16_t>(v5));
                int16_t v9 = v6;
                if (r16(0xCBB82) == 0) v9 = static_cast<int16_t>(v6 >> 1);
                const int16_t v84 = f1ef28(
                    static_cast<int16_t>((10 * static_cast<int>(v9)) / 7));
                w16(0xCBA84, static_cast<uint16_t>(v84));
                w16(0xCBA82, static_cast<uint16_t>(v84));
                w16(0xCBA7A, static_cast<uint16_t>(v84));
                w16(0xCBA78, static_cast<uint16_t>(v84));
                f243(5, tbl(0x48224));
                f243(1, tbl(0x4822D));
            } else if (m == 255) {
                w8(0xCBB93, 1);
                b_1be48(0); b_1be48(1); b_1be48(2);
                b_1be48(5); b_1be48(7); b_1be48(9);
                w8(0xCBB93, 0);
            }
        }
        return;
    }
    if (m >= 5) {
        f1f3c6(1, 2, r8(0xCBB5A), r8(0xCBB5C), 0, tbl(0x481D0));
        f1f3c6(1, 2, r8(0xCBB5A), r8(0xCBB5C), 0, tbl(0x481D8));
        return;
    }
    if (m == 0) {
        f20264(r8(0xCBB50), tbl(0x481E6));
        b_1bdaf(tbl(0x48200));
        b_1bdaf(tbl(0x48204));
        b_1bdaf(tbl(0x48208));
        return;
    }
    if (m == 1) {
        // sub_1BE48 mode 1 reads the 32-bit word at 0xCBB52.
        const int32_t raw = ri32(0xCBB52);
        const uint8_t v7 = static_cast<uint8_t>((raw * 5) >> 2);
        f202bf(v7, tbl(0x481F1));
        f202bf(v7, tbl(0x481F4));
        f202bf(v7, tbl(0x481F7));
        const uint8_t v8 = static_cast<uint8_t>((raw * 3) >> 3);
        f202bf(v8, tbl(0x481F2));
        f202bf(v8, tbl(0x481F5));
        f202bf(v8, tbl(0x481F8));
        return;
    }
    if (m == 2) {
        const int16_t v3 = static_cast<int16_t>(
            r16(0xCBB04) +
            f1ee5c(t16(0x4BB20u + 2u * static_cast<uint32_t>(r16(0xCBB54)))));
        w16(0xCBAE0, static_cast<uint16_t>(v3 + 1));
        w16(0xCBAE2, static_cast<uint16_t>(v3 + 2));
        w16(0xCBAF6, static_cast<uint16_t>(v3 + 65));
        w16(0xCBAF8, static_cast<uint16_t>(v3 + 66));
        w16(0xCBAEA, static_cast<uint16_t>(v3 + 129));
        w16(0xCBAEC, static_cast<uint16_t>(v3 + 130));
        f27f(4, tbl(0x48215));
        f27f(2, tbl(0x4821A));
    }
}

// --- 0x1C104: ROTARY SPEAKER (family 0 idx 0x0B) ---------------------------
void EffectDriver::b_1c104(int a1) {
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    const int m = a1 & 0xFF;
    if (m > 8) {
        if (m == 9) {
            const int16_t v3 = ti16_at(0x4BA10 - 2 * static_cast<int>(v1));
            int16_t v4 = ti16(0x4B910u + 2u * static_cast<uint32_t>(v1));
            w16(0xCBA80, static_cast<uint16_t>(v3));
            w16(0xCBA74, static_cast<uint16_t>(v3));
            if (r16(0xCBB82) == 0) {
                v4 = static_cast<int16_t>(7 * static_cast<int>(v4) / 10);
            }
            const int16_t v86 = f1ef28(v4);
            w16(0xCBA86, static_cast<uint16_t>(v86));
            w16(0xCBA7C, static_cast<uint16_t>(v86));
            w16(0xCBA84, static_cast<uint16_t>(v86));
            w16(0xCBA82, static_cast<uint16_t>(v86));
            w16(0xCBA7A, static_cast<uint16_t>(v86));
            w16(0xCBA78, static_cast<uint16_t>(v86));
            f243(6, tbl(0x48224));
            f243(1, tbl(0x4822B));
            f243(1, tbl(0x4822D));
        } else if (m == 255) {
            w8(0xCBB93, 1);
            b_1c104(0); b_1c104(1); b_1c104(5);
            b_1c104(7); b_1c104(9);
            w8(0xCBB93, 0);
        }
        return;
    }
    if (m >= 7) {
        f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x481D4));
        f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x481DC));
        return;
    }
    if (m == 0) {
        f20264(r8(0xCBB50), tbl(0x481E6));
        b_1bdaf(tbl(0x48200));
        b_1bdaf(tbl(0x48204));
        b_1bdaf(tbl(0x48208));
        b_1bdaf(tbl(0x4820C));
        return;
    }
    if (m == 1) {
        const int8_t v5 = (r16(0xCBB52) >= 0x20)
            ? 127
            : static_cast<int8_t>(static_cast<uint8_t>(4u * r8(0xCBB52)));
        b_1bc23(tbl(0x481F0), v5);
        b_1bc23(tbl(0x481F3), v5);
        b_1bc23(tbl(0x481F6), v5);
        const uint8_t v6 = static_cast<uint8_t>(r8(0xCBB52) >> 1);
        f202bf(v6, tbl(0x481F1));
        f202bf(v6, tbl(0x481F4));
        f202bf(v6, tbl(0x481F7));
        f202bf(v6, tbl(0x481F9));
        return;
    }
    if (m > 4 && m <= 6) {
        const int sel = (r16(0xCBB82) != 0) ? 19 : 2;
        f1f3c6(1, sel, r8(0xCBB5A), r8(0xCBB5C), 0, tbl(0x481D0));
        f1f3c6(1, sel, r8(0xCBB5A), r8(0xCBB5C), 0, tbl(0x481D8));
    }
}

// --- 0x1C372: TREMOLO (family 0 idx 0x0C) ----------------------------------
void EffectDriver::b_1c372(int a1) {
    const int m = a1 & 0xFF;
    if (m > 8) {
        if (m == 13) {
            f2028b(r8(0xCBB6A), tbl(0x481EA));
            return;
        }
        if (m != 14) {
            if (m == 255) {
                w8(0xCBB93, 1);
                b_1c372(0); b_1c372(1); b_1c372(2);
                b_1c372(13); b_1c372(14);
                w8(0xCBB93, 0);
            }
            return;
        }
        if (r16(0xCBB6C) != 0) {
            w16(0xCBA64, 0);
            const int16_t v82 = f1ef28(512);
            w16(0xCBA82, static_cast<uint16_t>(v82));
            w16(0xCBA78, static_cast<uint16_t>(v82));
            w16(0xCBB06, 1024);
            w32(0xCBAEA, 67240961u);
        } else {
            w16(0xCBA64, 512);
            const int16_t v82 = f1ef28(r16(0xCBB82) != 0 ? 512 : 362);
            w16(0xCBA82, static_cast<uint16_t>(v82));
            w16(0xCBA78, static_cast<uint16_t>(v82));
            w16(0xCBB06, 0);
            w16(0xCBAEA, static_cast<uint16_t>(r16(0xCBB04) + 1));
            w16(0xCBAEC, static_cast<uint16_t>(r16(0xCBB04) + 2));
        }
        f243(1, tbl(0x48220));
        f243(1, tbl(0x48225));
        f243(1, tbl(0x48228));
        f27f(3, tbl(0x48219));
        b_1c372(5);
        // continue into the mode-7 filter path below.
        f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x481D4));
        f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x481DC));
        return;
    }
    if (m >= 7) {
        f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x481D4));
        f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x481DC));
        return;
    }
    if (m == 0) {
        f20264(r8(0xCBB50), tbl(0x481E6));
        b_1bc6a(tbl(0x48200), 1);
        b_1bc6a(tbl(0x48204), 1);
        return;
    }
    if (m == 1) {
        const int8_t v3 = static_cast<int8_t>(r8(0xCBB52));
        b_1bc23(tbl(0x481F0), v3);
        b_1bc23(tbl(0x481F3), v3);
        return;
    }
    if (m == 2) {
        const uint8_t v2 = static_cast<uint8_t>(r8(0xCBB54) >> 2);
        f202bf(v2, tbl(0x481F1));
        f202bf(v2, tbl(0x481F4));
        return;
    }
    if (m > 4 && m <= 6) {
        const int sel = (r16(0xCBB82) != 0 || r16(0xCBB6C) != 0) ? 19 : 2;
        f1f3c6(1, sel, r8(0xCBB5A), r8(0xCBB5C), 0, tbl(0x481D0));
        f1f3c6(1, sel, r8(0xCBB5A), r8(0xCBB5C), 0, tbl(0x481D8));
    }
}

// --- 0x1C5F7: AUTO PAN (family 0 idx 0x0D) ---------------------------------
void EffectDriver::b_1c5f7(int a1) {
    const int m = a1 & 0xFF;
    if (m <= 3) {
        if (m == 0) {
            f20264(r8(0xCBB50), tbl(0x481E6));
            if (r16(0xCBB56) < 5) {
                b_1bc6a(tbl(0x48200), 1);
                b_1bc6a(tbl(0x48204), 1);
            }
            return;
        }
        if (m == 1) {
            int8_t v3 = static_cast<int8_t>(r8(0xCBB52));
            if (r16(0xCBB56) >= 5) v3 = static_cast<int8_t>(-v3);
            b_1bc23(tbl(0x481F0), v3);
            b_1bc23(tbl(0x481F3), v3);
            return;
        }
        if (m == 2) {
            const int dir = r16(0xCBB56);
            const uint8_t v5 = (dir == 3 || dir == 4)
                ? static_cast<uint8_t>(r8(0xCBB54) >> 2)
                : 0;
            f202bf(v5, tbl(0x481F1));
            f202bf(v5, tbl(0x481F4));
            return;
        }
        // m == 3: direction-dependent filter setup followed by modes 1 and 2.
        const int dir = r16(0xCBB56);
        if (dir < 5) {
            int aa = 64;
            int v4 = 64;
            switch (dir) {
                case 0: v4 = 124; aa = 64; break;
                case 1: aa = 84; v4 = 64; break;
                case 2: v4 = 84; aa = 64; break;
                case 3: aa = 94; v4 = 64; break;
                case 4: v4 = 94; aa = 64; break;
            }
            f2028b(static_cast<uint8_t>(aa), tbl(0x481E8));
            f2028b(static_cast<uint8_t>(v4), tbl(0x481EA));
            b_1bc6a(tbl(0x48200), 1);
            b_1bc6a(tbl(0x48204), 1);
        } else {
            f2028b(64, tbl(0x481E8));
            f2028b(124, tbl(0x481EA));
            w16(0xCBA06, 1023);
            w16(0xCB9F2, 1023);
            w16(0xCBA08, 1023);
            w16(0xCB9F4, 1023);
            w16(0xCBA04, 832);
            w16(0xCB9EE, 832);
            w16(0xCBA0A, 512);
            w16(0xCB9F6, 512);
            f243(4, tbl(0x48200));
            f243(4, tbl(0x48204));
        }
        b_1c5f7(1);
        b_1c5f7(2);
        return;
    }
    if (m >= 5) {
        if (m <= 6) {
            f1f3c6(1, 2, r8(0xCBB5A), r8(0xCBB5C), 0, tbl(0x481D0));
            f1f3c6(1, 2, r8(0xCBB5A), r8(0xCBB5C), 0, tbl(0x481D8));
        } else if (m <= 8) {
            f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x481D4));
            f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x481DC));
        } else if (m == 255) {
            const int16_t v = f1ef28(r16(0xCBB82) != 0 ? 724 : 362);
            w16(0xCBA82, static_cast<uint16_t>(v));
            w16(0xCBA78, static_cast<uint16_t>(v));
            w8(0xCBB93, 1);
            b_1c5f7(0); b_1c5f7(3); b_1c5f7(5); b_1c5f7(7);
            w8(0xCBB93, 0);
        }
    }
}

// --- 0x1CC4A: PHASER2 (family 1 idx 2) -------------------------------------
void EffectDriver::b_1cc4a(int a1) {
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    const int m = a1 & 0xFF;
    if (m > 8) {
        switch (m) {
            case 9: {
                const int16_t v4 = ti16_at(0x4BA10 - 2 * static_cast<int>(v1));
                const int16_t v3 = ti16(0x4B910u + 2u * static_cast<uint32_t>(v1));
                w16(0xCBA5C, static_cast<uint16_t>(v4));
                w16(0xCBA54, static_cast<uint16_t>(v4));
                w16(0xCBA5E, static_cast<uint16_t>(v3));
                w16(0xCBA56, static_cast<uint16_t>(v3));
                f243(2, tbl(0x48298));
                f243(2, tbl(0x4829C));
                return;
            }
            case 10: {
                const int mode = r16(0xCBB64);
                if (mode <= 3) {
                    w16(0xCBA0C, 512);
                    w16(0xCBA06, 512);
                    w16(0xCBA0E, 0);
                    w16(0xCBA08, 0);
                    w16(0xCBA10, 0);
                    w16(0xCBA0A, 0);
                } else {
                    if (mode == 4) {
                        w16(0xCBA0E, 512);
                        w16(0xCBA08, 512);
                        w16(0xCBA10, 0);
                        w16(0xCBA0A, 0);
                    } else {
                        w16(0xCBA0E, 0);
                        w16(0xCBA08, 0);
                        w16(0xCBA10, 512);
                        w16(0xCBA0A, 512);
                    }
                    w16(0xCBA0C, 0);
                    w16(0xCBA06, 0);
                }
                f243(6, tbl(0x48290));
                return;
            }
            case 12:
                f2028b(r8(0xCBB68), tbl(0x48281));
                return;
            case 255:
                w8(0xCBB93, 1);
                b_1cc4a(0); b_1cc4a(1); b_1cc4a(3); b_1cc4a(5);
                b_1cc4a(7); b_1cc4a(9); b_1cc4a(10); b_1cc4a(12);
                w8(0xCBB93, 0);
                return;
            default:
                return;
        }
    }
    if (m >= 7) {
        f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x48274));
        f1f3c6(1, 3, r8(0xCBB5E), r8(0xCBB60), 0, tbl(0x4827C));
        return;
    }
    if (m == 0) {
        f20264(r8(0xCBB50), tbl(0x4827F));
        return;
    }
    if (m <= 2) {
        const uint16_t w14 = static_cast<uint16_t>(
            (static_cast<uint32_t>(r16(0xCBB54)) << 9) / 127u);
        w16(0xCBA14, w14);
        w16(0xCBA16, static_cast<uint16_t>(
            static_cast<uint32_t>(r16(0xCBB52)) * (512u - w14) / 127u));
        const uint16_t w4a = static_cast<uint16_t>(
            480u * static_cast<uint32_t>(r16(0xCBB54)) / 127u);
        w16(0xCBA4A, w4a);
        w16(0xCBA4C, static_cast<uint16_t>(
            static_cast<uint32_t>(r16(0xCBB52)) * (512u - w4a) / 127u));
        f243(2, tbl(0x48288));
        f243(2, tbl(0x48284));
        return;
    }
    if (m == 3) {
        const int16_t v = f1ee34(r16(0xCBB56));
        w16(0xCBA52, static_cast<uint16_t>(v));
        w16(0xCBA1C, static_cast<uint16_t>(v));
        f243(2, tbl(0x4828C));
        return;
    }
    if (m > 4 && m <= 6) {
        f1f3c6(1, 2, r8(0xCBB5A), r8(0xCBB5C), 0, tbl(0x48270));
        f1f3c6(1, 2, r8(0xCBB5A), r8(0xCBB5C), 0, tbl(0x48278));
    }
}

// --- 0x1CF3D: 3-band EQ mono (family 2 idx 8) ------------------------------
void EffectDriver::b_1cf3d(int a1) {
    const int m = a1 & 0xFF;
    if (m != 0 && m <= 3) {
        f1f3c6(2, 10, r8(0xCBB52), r8(0xCBB54), r8(0xCBB56),
               tbl(0x482C8));
        return;
    }
    if (m == 4 || m == 6) {
        const int16_t p4 = static_cast<int16_t>(r16(0xCBB58));
        const int v2 = (static_cast<int>(p4) - 64) / 2;
        f1f3c6(1, 3, r8(0xCBB5C),
               static_cast<uint8_t>(v2 + 64), 0, tbl(0x482C0));
        f1f3c6(1, 3, r8(0xCBB5C),
               static_cast<uint8_t>(static_cast<int>(p4) - v2), 0, tbl(0x482C4));
        return;
    }
    if (m == 0 || m == 5) {
        const int16_t p0 = static_cast<int16_t>(r16(0xCBB50));
        const int v3 = (static_cast<int>(p0) - 64) / 2;
        f1f3c6(1, 2, r8(0xCBB5A),
               static_cast<uint8_t>(v3 + 64), 0, tbl(0x482B4));
        f1f3c6(1, 2, r8(0xCBB5A),
               static_cast<uint8_t>(static_cast<int>(p0) - v3), 0, tbl(0x482B8));
        return;
    }
    if (m == 255) {
        w8(0xCBB93, 1);
        b_1cf3d(0);
        b_1cf3d(1);
        b_1cf3d(4);
        if (r16(0xCBB82) == 1) {
            w16(0xCB9EC, 512);
            w16(0xCB9EA, 512);
        } else {
            w16(0xCB9EC, 256);
            w16(0xCB9EA, 256);
        }
        w8(0xCBB93, 0);
    }
}

// --- 0x1D288: EARLY REF1/2, GATE REVERB, REVERSE GATE (family 2 idx 1..4) --
void EffectDriver::b_1d288(int a1) {
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    const int m = a1 & 0xFF;
    const uint16_t early_type = t16(
        0x4BE48u + 12u * static_cast<uint32_t>(r8(0xCB90B)) +
        2u * static_cast<uint32_t>(r16(0xCBB50)));
    switch (m) {
        case 0:
            b_1d0ae();
            f1f0f9(r16(0xCBB66), static_cast<int16_t>(r16(0xCBB54)),
                   early_type, 0, tbl(0x482F0), tbl(0x482E8));
            f243(14, tbl(0x48314));
            f27f(14, tbl(0x48304));
            f243(16, tbl(0x482F0));
            f27f(8, tbl(0x482E8));
            return;
        case 1:
        case 3:
            b_1d0ae();
            f243(14, tbl(0x48314));
            f27f(14, tbl(0x48304));
            return;
        case 2: {
            const int16_t v4 = static_cast<int16_t>(
                t8(0x48340u + static_cast<uint32_t>(r16(0xCBB54))));
            w16(0xCBB08, static_cast<uint16_t>(v4 + r16(0xCBB0A)));
            w16(0xCBAF6, static_cast<uint16_t>(r16(0xCBB0C) + v4));
            f27f(2, tbl(0x48326));
            f1f0f9(r16(0xCBB66), static_cast<int16_t>(r16(0xCBB54)),
                   early_type, 0, tbl(0x482F0), tbl(0x482E8));
            f27f(1, tbl(0x482EF));
            return;
        }
        case 4:
            w16(0xCBA1C, static_cast<uint16_t>(f1ee34(r16(0xCBB58))));
            f243(1, tbl(0x48300));
            return;
        case 5:
            f1f3c6(1, 1, r8(0xCBB5A), 64, 0, tbl(0x482B4));
            return;
        case 6:
            f1f3c6(1, 0, r8(0xCBB5C), 64, 0, tbl(0x482B8));
            return;
        case 9: {
            const int16_t v6 = ti16_at(0x4BB18 - 2 * static_cast<int>(v1));
            const int16_t v5 = ti16(0x4BA18u + 2u * static_cast<uint32_t>(v1));
            w16(0xCBA72, static_cast<uint16_t>(v6));
            w16(0xCBA6A, static_cast<uint16_t>(v6));
            w16(0xCBA74, static_cast<uint16_t>(v5));
            w16(0xCBA6E, static_cast<uint16_t>(v5));
            f243(2, tbl(0x48328));
            f243(2, tbl(0x4832C));
            return;
        }
        case 10:
            b_1d0ae();
            f243(14, tbl(0x48314));
            return;
        case 11:
            f1f0f9(r16(0xCBB66), static_cast<int16_t>(r16(0xCBB54)),
                   early_type, 0, tbl(0x482F0), tbl(0x482E8));
            f243(16, tbl(0x482F0));
            return;
        case 12: {
            const int16_t v3 = static_cast<int16_t>(
                t8(0x48333u + static_cast<uint32_t>(r16(0xCBB68))));
            f1f3c6(1, 0, v3, 64, 0, tbl(0x482BC));
            return;
        }
        case 255:
            w8(0xCBB93, 1);
            b_1d288(0); b_1d288(2); b_1d288(4); b_1d288(5);
            b_1d288(6); b_1d288(9); b_1d288(12);
            if (r16(0xCBB82) == 1) {
                w16(0xCB9EC, 512);
                w16(0xCB9EA, 512);
            } else {
                w16(0xCB9EC, 256);
                w16(0xCB9EA, 256);
            }
            w8(0xCBB93, 0);
            return;
        default:
            return;
    }
}

// --- 0x1D689: DISTORTION / OVERDRIVE (family 2 idx 5..6) -------------------
void EffectDriver::b_1d689(int a1) {
    const uint16_t v1 = (r16(0xCBB82) == 1) ? 127 : r16(0xCBB62);
    const int m = a1 & 0xFF;
    if (m > 8) {
        if (m == 9) {
            const int16_t v4 = ti16_at(0x4BA10 - 2 * static_cast<int>(v1));
            int16_t v5 = ti16(0x4B910u + 2u * static_cast<uint32_t>(v1));
            w16(0xCBA72, static_cast<uint16_t>(v4));
            w16(0xCBA6A, static_cast<uint16_t>(v4));
            if (r16(0xCBB82) == 0) v5 = static_cast<int16_t>(v5 >> 1);
            const int16_t v76 = f1ef28(v5);
            w16(0xCBA76, static_cast<uint16_t>(v76));
            w16(0xCBA70, static_cast<uint16_t>(v76));
            f243(1, tbl(0x48328));
            f243(1, tbl(0x4832A));
            f243(1, tbl(0x4832C));
            f243(1, tbl(0x4832E));
        } else if (m == 10) {
            b_1d597();
        } else if (m == 255) {
            w8(0xCBB93, 1);
            if (r8(0xCB90B) == 5) {
                f1f3c6(1, 1, 0, 70, 0, tbl(0x482B4));
                f1f3c6(1, 0, 54, 70, 0, tbl(0x482B8));
            } else {
                f1f3c6(1, 1, 8, 70, 0, tbl(0x482B4));
                f1f3c6(1, 0, 44, 70, 0, tbl(0x482B8));
            }
            b_1d689(0); b_1d689(1); b_1d689(3);
            b_1d689(6); b_1d689(9); b_1d689(10);
            w8(0xCBB93, 0);
        }
        return;
    }
    if (m >= 6) {
        f1f3c6(2, 10, r8(0xCBB5C), r8(0xCBB5E), r8(0xCBB60),
               tbl(0x482C8));
        return;
    }
    if (m == 0) {
        b_1d1c3(r16(0xCBB50), r16(0xCBB58));
        return;
    }
    if (m <= 2) {
        f1f3c6(1, 2, r8(0xCBB52), r8(0xCBB54), 0, tbl(0x482C4));
        return;
    }
    if (m == 3) {
        f1f3c6(1, 0, r8(0xCBB56), 67, 0, tbl(0x482C0));
        return;
    }
    if (m == 4) {
        b_1d1c3(r16(0xCBB50), r16(0xCBB58));
    }
}

// --- 0x1E07C: KARAOKE1..3 (family 3 idx 0x0A..0x0C) ------------------------
void EffectDriver::b_1e07c(int a1) {
    const int m = a1 & 0xFF;
    if (m == 0) {
        const int16_t v = static_cast<int16_t>(
            r16(0xCBB0C) +
            f1ee5c(t16(0x4BD20u + 2u * static_cast<uint32_t>(r16(0xCBB50)))));
        w16(0xCBAEE, static_cast<uint16_t>(v));
        w16(0xCBAE6, static_cast<uint16_t>(v));
        w16(0xCBAF8, static_cast<uint16_t>(v));
        f27f(3, tbl(0x48665));
        return;
    }
    switch (m) {
        case 1: {
            // sub_1E07C mode 1 uses the 32-bit word at 0xCBB52.
            const int32_t raw = ri32(0xCBB52);
            const int16_t w = static_cast<int16_t>(
                ((125 * (raw - 64)) >> 5) & 0x3FF);
            w16(0xCBA5A, static_cast<uint16_t>(w));
            w16(0xCBA5C, static_cast<uint16_t>(w));
            f243(2, tbl(0x48675));
            return;
        }
        case 2:
            f1f3c6(1, 1, r8(0xCBB54), 64, 0, tbl(0x48650));
            return;
        case 3:
            f1f3c6(1, 0, r8(0xCBB56), 64, 0, tbl(0x48654));
            return;
        case 9:
            b_1e027(static_cast<int16_t>(r16(0xCBB62)));
            return;
        case 10:
            f1f0f9(r16(0xCBB64), 10, t16(0x4BE26), 0,
                   tbl(0x48688), tbl(0x48680));
            f243(16, tbl(0x48688));
            return;
        case 255:
            w8(0xCBB93, 1);
            b_1e07c(0); b_1e07c(1); b_1e07c(2);
            b_1e07c(3); b_1e07c(9); b_1e07c(10);
            if (r16(0xCBB82) == 1) {
                w16(0xCB9EC, 362);
                w16(0xCB9EA, 362);
            } else {
                w16(0xCB9EC, 181);
                w16(0xCB9EA, 181);
            }
            w8(0xCBB93, 0);
            return;
        default:
            return;
    }
}

// ---------------------------------------------------------------------------
// Type dispatch and public API

void EffectDriver::rebuild(int which, int param) {
    if (which == 0) {
        const int type = r8(0xCB909);
        if (type == 0) return;
        if (type <= 8) b_19723(param);
        else if (type <= 0xA || type == 0xC) b_19a39(param);
        else if (type > 0xC && type <= 0x12) b_19723(param);
        return;
    }
    if (which == 1) {
        const int type = r8(0xCB90A);
        if (type == 0) return;
        switch (type) {
            case 1: case 2: case 3: case 4: case 5: case 6:
            case 0xC: case 0xD: case 0xF: case 0x10: case 0x11:
            case 0x12: case 0x13:
                b_1a2fd(param);
                return;
            case 7: case 8: case 0xE: case 0x14:
                b_1a59a(param);
                return;
            case 9: case 0xA: case 0xB:
                return;
            default:
                return;
        }
    }
    if (which == 2) {
        const int family = r8(0xCB908);
        const int idx = r8(0xCB90B);
        switch (family) {
            case 0:
                switch (idx) {
                    case 1: return;  // no builder; template supplies coefficients
                    case 2: case 3: case 4: case 5: case 6: case 7:
                    case 0x14: case 0x15:
                        b_1a801(param); return;
                    case 8: case 9: case 0x16:
                        b_1ab44(param); return;
                    case 0xA: b_1be48(param); return;
                    case 0xB: b_1c104(param); return;
                    case 0xC: b_1c372(param); return;
                    case 0xD: b_1c5f7(param); return;
                    case 0xE: b_1ae55(param); return;
                    case 0xF: b_1b0f9(param); return;
                    case 0x10: b_1b394(param); return;
                    case 0x11: b_1b666(param); return;
                    case 0x12: b_1b9a0(param); return;
                    case 0x13: b_1bb73(param); return;
                    default: return;
                }
            case 1:
                if (idx == 1) b_1c8bd(param);
                else if (idx == 2) b_1cc4a(param);
                return;
            case 2:
                if (idx >= 1 && idx <= 4) b_1d288(param);
                else if (idx == 5 || idx == 6) b_1d689(param);
                else if (idx == 7) b_1d85f(param);
                else if (idx == 8) b_1cf3d(param);
                return;
            case 3:
                if (idx >= 1 && idx <= 8) b_1da8b(param);
                else if (idx == 9) b_1ddf1(param);
                else if (idx >= 0xA && idx <= 0xC) b_1e07c(param);
                return;
            default:
                return;
        }
    }
}

void EffectDriver::set_reverb_type(int internal_type) {
    w8(0xCB909, static_cast<uint8_t>(internal_type));
    reset_dsp_state(0);
    e980(0);
    e631(0);
    rebuild(0, 255);
    f363(0);
    if (!resetting_) refresh_mix_balance(0);
    // f363(0) applies the reverb template to the reverb return taps from the
    // current template words; recompute the pan/return taps for this type.
    e1fd(0);
    static const uint8_t kReverbTapIds[] = {71, 72, 83, 84};
    f243(static_cast<int>(sizeof(kReverbTapIds)), kReverbTapIds);
}
void EffectDriver::set_chorus_type(int internal_type) {
    w8(0xCB90A, static_cast<uint8_t>(internal_type));
    reset_dsp_state(1);
    e980(1);
    e631(1);
    rebuild(1, 255);
    f363(1);
    if (!resetting_) refresh_mix_balance(1);
    // Types using the long stereo chorus delay kernel need the driver's
    // base delay offsets (CBA90[19,20,25,26] -> CBEB8) reset alongside the
    // builder.
    if (internal_type == 7 || internal_type == 8 ||
        internal_type == 0x0E || internal_type == 0x14) {
        w16(0xCBA90u + 2u * 19, 0x47);
        w16(0xCBA90u + 2u * 20, 0x48);
        w16(0xCBA90u + 2u * 25, 0x1047);
        w16(0xCBA90u + 2u * 26, 0x0000);
        f28320(19, 0x47);
        f28320(20, 0x48);
        f28320(25, 0x1047);
        f28320(26, 0x0000);
    }
}
void EffectDriver::set_variation_type(int family, int index) {
    if (!resetting_ &&
        (r8(0xCB908) != family || r8(0xCB90B) != index)) {
        // The original engine closes out the previous variation type's mix
        // target before switching to the new family/index.
        reset_mix_balance(2);
    }
    w8(0xCB908, static_cast<uint8_t>(family));
    w8(0xCB90B, static_cast<uint8_t>(index));
    reset_dsp_state(2);
    e980(2);
    e631(2);
    rebuild(2, 255);
    f363(2);
    if (!resetting_) refresh_mix_balance(2);
}

void EffectDriver::set_reverb_param(int index, int value) {
    if (index < 0 || index >= 16) return;
    if (!clamp_param(0, index, value)) return;
    set_param_word(0, index, static_cast<uint16_t>(value & 0x7FFF));
    rebuild(0, index);
}
void EffectDriver::set_chorus_param(int index, int value) {
    if (index < 0 || index >= 16) return;
    if (!clamp_param(1, index, value)) return;
    set_param_word(1, index, static_cast<uint16_t>(value & 0x7FFF));
    rebuild(1, index);
}
bool EffectDriver::clamp_param(int which, int index, int& value) const {
    if (index < 0 || index >= 16) return false;
    uint32_t table = 0;
    if (which == 0) {
        const int type = r8(0xCB909);
        if (type == 0) return false;
        if (type > 8 && type <= 0x0C) table = 0x49330u;
        else if (type > 0x12) return false;
        else table = 0x492F0u;
    } else if (which == 1) {
        switch (r8(0xCB90A)) {
            case 1: case 2: case 3: case 4: case 5: case 6:
            case 0x0C: case 0x0D: case 0x0F: case 0x10: case 0x11:
            case 0x12: case 0x13: case 0x14:
                table = 0x49370u; break;
            case 7: case 8: case 0x0E:
                table = 0x493B0u; break;
            default: return false;
        }
    } else if (which == 2) {
        const int family = r8(0xCB908);
        const int idx = r8(0xCB90B);
        if (family == 0) {
            switch (idx) {
                case 2: case 3: case 4: case 5: case 6: case 7:
                case 0x14: case 0x15: table = 0x494B0u; break;
                case 8: case 9: case 0x16: table = 0x494F0u; break;
                case 0x0A: table = 0x49530u; break;
                case 0x0B: table = 0x49570u; break;
                case 0x0C: table = 0x495B0u; break;
                case 0x0D: table = 0x495F0u; break;
                case 0x0E: table = 0x49630u; break;
                case 0x0F: table = 0x49670u; break;
                case 0x10: table = 0x496B0u; break;
                case 0x11: table = 0x496F0u; break;
                case 0x13: table = 0x49770u; break;
                default: return false;
            }
        } else if (family == 1) {
            if (idx == 1) table = 0x49830u;
            else if (idx == 2) table = 0x49870u;
            else return false;
        } else if (family == 2) {
            if (idx >= 1 && idx <= 2) table = 0x498B0u;
            else if (idx >= 3 && idx <= 4) table = 0x498F0u;
            else if (idx >= 5 && idx <= 6) table = 0x49930u;
            else if (idx == 7) table = 0x49970u;
            else if (idx == 8) table = 0x499B0u;
            else return false;
        } else if (family == 3) {
            if (idx >= 1 && idx <= 8) table = 0x499F0u;
            else if (idx == 9) table = 0x49A30u;
            else if (idx >= 0x0A && idx <= 0x0C) table = 0x49A70u;
            else return false;
        } else {
            return false;
        }
    } else if (which == 3) {
        table = 0x49AB0u;
    } else {
        return false;
    }
    const uint16_t lo = t16(table + 4u * static_cast<uint32_t>(index));
    const uint16_t hi = t16(table + 4u * static_cast<uint32_t>(index) + 2u);
    if (lo == 0 && hi == 0) return false;
    if (value < static_cast<int>(lo)) value = lo;
    else if (value > static_cast<int>(hi)) value = hi;
    return true;
}

void EffectDriver::set_variation_param(int index, int value) {
    if (index < 0 || index >= 16) return;
    if (!clamp_param(2, index, value)) return;
    set_param_word(2, index, static_cast<uint16_t>(value & 0x3FFF));
    rebuild(2, index);
}

}  // namespace sxg
