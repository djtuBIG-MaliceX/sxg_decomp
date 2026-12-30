#include "sxg_sgp2_engine.hpp"
#include "sxg_sgp2_effect_tables.hpp"
#include "sxg_sgp2_eg_tables.hpp"
#include "sxg_sgp2_filter_tables.hpp"
#include "sxg_sgp2_lfo_tables.hpp"
#include "sxg_sgp2_pitch_tables.hpp"
#include "sxg_sgp2_setup_tables.hpp"
#include "sxg_sysex.hpp"
#include "sxg_sysex_tables.hpp"

#include <algorithm>
#include <cmath>

namespace sxg {

Sgp2Engine::Sgp2Engine() : voices_(kMaxVoices), gs_drum_setup_(8) {}

namespace {

int clamp_int(int v, int lo, int hi);

constexpr double kPi = 3.14159265358979323846;
// SGP2.OLD byte_10069920: controller-destination depth scaling used for
// Universal Realtime 09/01 and 09/03 destination selector 5.
constexpr uint8_t kSgp2ControllerScale[128] = {
    0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2,
    3, 3, 3, 3, 4, 4, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6,
    6, 6, 7, 7, 7, 7, 8, 8, 8, 8, 9, 9, 9, 9, 10, 10,
    10, 11, 11, 11, 12, 12, 12, 13, 13, 13, 14, 14, 14, 15, 15, 15,
    16, 16, 16, 17, 17, 17, 18, 18, 19, 19, 20, 20, 21, 21, 21, 22,
    22, 23, 24, 24, 25, 26, 27, 27, 28, 28, 29, 30, 30, 31, 31, 32,
    33, 33, 34, 35, 37, 38, 38, 39, 40, 41, 41, 43, 44, 46, 47, 48,
    49, 51, 54, 55, 56, 59, 62, 63, 63, 63, 63, 63, 63, 63, 63, 63};
// Global scaling for the reference level-to-gain lookup, calibrated against
// the SGP2 reference renderer.
constexpr double kSgp2SetupGainScale = 4.85;
// Reference controller time mapping tables (SGP2.OLD 0x10058D80 /
// 0x10058E00) applied by helper sub_1000B660 / sub_1000B940.
constexpr uint16_t kSgp2Cc73AttackLimit[64] = {
    127, 88, 81, 76, 72, 69, 66, 63, 60, 58, 56, 53, 51, 49, 47, 45,
    43, 42, 40, 39, 37, 36, 34, 33, 32, 31, 29, 28, 27, 26, 25, 24,
    23, 22, 21, 20, 20, 19, 18, 17, 16, 16, 15, 14, 13, 13, 12, 11,
    11, 10, 9, 9, 9, 9, 8, 7, 7, 6, 5, 5, 4, 4, 3, 3};
constexpr uint16_t kSgp2Cc72ReleaseLimit[64] = {
    127, 90, 89, 87, 85, 83, 82, 80, 79, 77, 76, 75, 74, 73, 72, 72,
    71, 69, 67, 66, 65, 64, 63, 61, 60, 59, 57, 57, 56, 54, 53, 52,
    51, 50, 49, 48, 48, 46, 45, 44, 43, 42, 41, 41, 40, 39, 38, 37,
    36, 36, 35, 34, 33, 33, 32, 32, 31, 30, 29, 28, 27, 27, 26, 26};

// SGP2 portamento speed table. SGP2 part+99 stores CC5 and sub_10016740
// returns speed = 127 - CC5; this 128-entry provider table (offset +0x58 in
// the S-YXG2006LE parameter object) gives the pitch transition step in
// fixed units per 64-sample engine tick. One fixed unit is 75/4096 cents
// (sub_10014D20), so cents/sec = table[127 - CC5] * 75/4096 *
// sample_rate/64. Probe-verified against SGP2.OLD for CC5 4..126.
constexpr uint32_t kSgp2PortamentoRateTable[128] = {
    1, 2, 3, 4, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15, 16,
    17, 19, 20, 22, 23, 25, 26, 28, 30, 32, 34, 36, 38, 40, 42, 44,
    46, 49, 51, 54, 56, 59, 62, 65, 67, 70, 73, 77, 80, 83, 86, 90,
    93, 97, 100, 104, 108, 112, 115, 119, 123, 128, 132, 136, 140, 145, 149, 153,
    158, 168, 173, 178, 184, 190, 196, 202, 209, 216, 224, 232, 240, 249, 258, 268,
    278, 289, 301, 313, 326, 340, 355, 370, 387, 405, 424, 444, 465, 489, 514, 540,
    569, 600, 634, 670, 710, 753, 799, 850, 906, 968, 1036, 1111, 1194, 1288, 1392, 1509,
    1642, 1794, 1965, 2166, 2401, 2679, 3000, 3396, 3897, 4507, 5313, 6383, 7992, 10451, 15096, 47554,
};

// Mirror sub_10035AA0: period index -> phase increment per 64-sample tick.
uint32_t sgp2_lfo_phase_increment(int period, double sample_rate) {
    int code = 0;
    double v3 = 0.0;
    if (period <= 0) {
        code = 0;
    } else if (period <= 534) {
        const uint64_t value =
            (2042448811ull * ((static_cast<uint64_t>(period) << 19) +
                              2205000ull)) >> 32;
        code = static_cast<int>(value >> 21);
        code = clamp_int(code, 1, 63);
    } else if (period <= 1072) {
        int v = ((period << 19) + 2205000) / 4410000 - 64;
        code = clamp_int(v, 0, 63) | 0x40;
    } else if (period <= 2145) {
        int v = ((period << 18) + 2205000) / 4410000 - 64;
        code = clamp_int(v, 0, 63) | 0x80;
    } else if (period <= 4290) {
        int v = ((period << 17) + 2205000) / 4410000 - 64;
        code = clamp_int(v, 0, 63) | 0xC0;
    } else if (period <= 8546) {
        int v = ((period << 15) + 2205000) / 4410000 - 32;
        code = clamp_int(v, 0, 31) | 0x60;
    } else if (period <= 17092) {
        int v = ((period << 14) + 2205000) / 4410000 - 32;
        code = clamp_int(v, 0, 31) | 0x80;
    } else if (period <= 34184) {
        int v = ((period << 13) + 2205000) / 4410000 - 32;
        code = clamp_int(v, 0, 31) | 0xA0;
    } else if (period <= 68368) {
        int v = ((period << 12) + 2205000) / 4410000 - 32;
        code = clamp_int(v, 0, 31) | 0xC0;
    } else if (period < 136736) {
        int v = static_cast<int>(
            (220872704LL * period) / 4410000 - 32);
        code = clamp_int(v, 0, 31) | 0xE0;
    } else {
        code = 255;
    }
    if (period > 4290) {
        const int low = code & 0x1F;
        const int high = code >> 5;
        if (high != 0) {
            v3 = static_cast<double>(low) /
                     static_cast<double>(1 << (6 - high)) +
                 static_cast<double>((1 << high) >> 1);
        } else {
            v3 = static_cast<double>(low) * 0.03125;
        }
    } else {
        const int group = code >> 6;
        const int low = code & 0x3F;
        const int div_shift = 7 - ((1 << group) >> 2);
        v3 = static_cast<double>(low) /
                 static_cast<double>(1 << div_shift) +
             static_cast<double>((1 << group) >> 1) * 0.5;
    }
    const double rate = sample_rate > 1.0 ? sample_rate : 44100.0;
    const double result =
        v3 * 10.766602 / rate * 67108864.0;
    return static_cast<uint32_t>(static_cast<int64_t>(result)) & 0xFFFFFu;
}

// Convert the reference fixed-point cutoff used by the filter module
// (sub_100333a0) into the Chamberlin SVF coefficient.
double sgp2_filter_coefficient(int fixed_cutoff) {
    fixed_cutoff = std::clamp(fixed_cutoff, 0x80000, 0x100000);
    const int shifted = fixed_cutoff >> 8;
    const int frac = shifted & 0xFF;
    const int exp = shifted >> 8;
    const int shift = 24 - exp;
    if (shift <= 0) {
        return 1.0;
    }
    if (shift > 30) {
        return 0.0;
    }
    const double value =
        static_cast<double>(256 + frac) / static_cast<double>(1 << shift);
    return value > 1.0 ? 1.0 : value;
}

double clamp01(double v) {
    return v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v);
}

int clamp_int(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

// SGP2's pitch/level table byte_10062C20 maps 0..63 to 0..63 and 64..127 to
// -64..-1 (a signed 7-bit value stored as a byte).
int signed7(uint8_t value) {
    return value < 64 ? static_cast<int>(value)
                      : static_cast<int>(value) - 128;
}

// word_100630A0: 0..126 map to themselves, 127 maps to 128, 128..255 to
// -128..-1.  Used by every reference key/velocity/pan level curve.
int level_curve_value(uint8_t value) {
    if (value < 127) return static_cast<int>(value);
    if (value == 127) return 128;
    return static_cast<int>(value) - 256;
}

int floor_div_pow2(int value, int shift) {
    const int denom = 1 << shift;
    return value >= 0 ? value / denom
                      : -static_cast<int>((-static_cast<int64_t>(value) +
                                           denom - 1) / denom);
}

// Reference pitch conversion quantizes the fixed pitch word to the
// 1024-entry-per-octave table: fixed = (cents << 12) / 75, table index =
// fixed >> 6, effective cents = index * 75 / 64.
double quantize_sgp2_pitch_ratio(double cents) {
    const int64_t fixed_wide =
        static_cast<int64_t>(cents * 4096.0 / 75.0);
    const int fixed = static_cast<int>(
        fixed_wide > 2147483647LL ? 2147483647LL
        : (fixed_wide < -2147483648LL ? -2147483648LL : fixed_wide));
    const int idx = floor_div_pow2(fixed, 6);
    const double effective_cents =
        static_cast<double>(idx) * 75.0 / 64.0;
    return std::pow(2.0, effective_cents / 1200.0);
}

// SGP2 amplitude levels are Q12 attenuation values; 0 is full scale and
// values approaching 0xFFFFF silence. Mirrors sub_10031A60.
double level_to_gain(int level) {
    if (level < 0) {
        return 1.0;
    }
    if (level < 0xFFFFF) {
        const int exponent = (level >> 16) & 0xFF;
        const unsigned mantissa =
            (static_cast<unsigned>(~level) & 0xFFFFu) | 0x10000u;
        const double denom =
            static_cast<double>(1u << exponent) * 131071.0;
        return static_cast<double>(mantissa) / denom;
    }
    return 0.0;
}

// Mirrors sub_10031AB0: convert a linear gain back to the Q12 attenuation
// level used by the amplitude envelope state machine.
int gain_to_level(double gain) {
    int64_t value = static_cast<int64_t>(gain * 131071.0);
    if (value <= 0) {
        return 0xFFFFF;
    }
    int shift = 0;
    while ((value & 0x10000) == 0) {
        value = static_cast<int64_t>(static_cast<uint32_t>(value) << 1);
        ++shift;
    }
    return (shift << 16) |
           static_cast<int>(static_cast<uint16_t>(~value));
}

// Mirrors sub_10031A10: advance a 64-frame counter toward target, returning
// true when the counter is done. Note the reference sets the counter and
// returns false when it lands exactly on the target; the next call reports
// completion.
bool advance_counter_64(int& value, int target) {
    if (value == target) {
        return true;
    }
    if (value > target) {
        value = target;
        return true;
    }
    const int next = value + 64;
    value = next;
    if (next > target) {
        value = target;
        return true;
    }
    return false;
}

// Reference voice slot LFO phase seed (sub_10035F00):
// *(LFO+9) = (68157440 * slot / 360) & 0xFFFFF with 32-bit signed
// multiply/divide semantics. The 32-bit product overflows for slots >= 32,
// which is intentional and matches SGP2.OLD.
uint32_t sgp2_lfo_slot_phase_seed(size_t slot) {
    const int32_t product = static_cast<int32_t>(
        static_cast<uint32_t>(slot) * 68157440u);
    return static_cast<uint32_t>(product / 360) & 0xFFFFFu;
}

// Mirrors sub_100319D0: move toward target, returning true on arrival.
bool ramp_level(int& value, int target, int rate) {
    if (value == target) {
        return true;
    }
    if (value < target) {
        value += rate;
        if (value > target) {
            value = target;
            return true;
        }
    } else {
        value -= rate;
        if (value < target) {
            value = target;
            return true;
        }
    }
    return false;
}

}  // namespace

void Sgp2Engine::configure(const sgp2::Metadata& metadata,
                           const std::vector<uint8_t>& wave_plain,
                           int sample_rate, int polyphony) {
    bank::WaveBank canonical =
        bank::WaveBank::from_sgp2_decoded(metadata, wave_plain);
    configure(metadata, std::move(canonical), sample_rate, polyphony);
}

void Sgp2Engine::configure(const sgp2::Metadata& metadata,
                           bank::WaveBank wave_bank,
                           int sample_rate, int polyphony) {
    slot_lfo_phase_state_.fill(0);
    metadata_ = metadata;
    wave_bank_ = std::move(wave_bank);
    wave_ = wave_bank_.data();
    wave_bytes_ = wave_bank_.bytes();
    sample_rate_ = sample_rate > 0 ? sample_rate : 44100;
    effect_ = sgp2::Sgp2Effect(sample_rate_);
    apply_effect_enables();
    polyphony_ = std::clamp(polyphony, 1, kMaxElementSlots);
    ready_ = wave_ != nullptr && wave_bytes_ >= 2 &&
             wave_bank_.samples.size() >= metadata_.samples.size();
    reset();
    init_lfo_shared_source();
}

// sub_10031CF0 / sub_100323F0 manager constructor: the shared LFSR starts at
// (x=1, y=0) and exposes value = x * 2^-35 + y / 8 (clamped to 1.0).
void Sgp2Engine::init_lfo_shared_source() {
    lfo_rand_x_ = 1;
    lfo_rand_y_ = 0;
    lfo_shared_value_ = static_cast<double>(lfo_rand_x_) *
                            2.9103830456733704e-11 +
                        static_cast<double>(lfo_rand_y_) * 0.125;
}

// One sub_100323F0 step (called once per voice slot in sub_10036B00).
void Sgp2Engine::step_lfo_shared_source() {
    const uint32_t old_x = lfo_rand_x_;
    const uint32_t old_y = lfo_rand_y_;
    uint32_t new_x = 0;
    uint32_t new_y = 0;
    if (old_x == 0 && old_y == 0) {
        new_x = 1;
        new_y = 0;
    } else {
        new_y = (old_x >> 31) | ((old_y & 3u) << 1);
        new_x = (old_x << 1) ^ ((old_x >> 1) & 1u) ^ ((old_y >> 2) & 1u);
    }
    lfo_rand_x_ = new_x;
    lfo_rand_y_ = new_y;
    double v = static_cast<double>(new_x) * 2.9103830456733704e-11 +
               static_cast<double>(new_y) * 0.125;
    if (v > 1.0) v = 1.0;
    lfo_shared_value_ = v;
}

void Sgp2Engine::set_sample_rate(int rate_hz) {
    if (rate_hz > 0 && rate_hz != sample_rate_) {
        sample_rate_ = rate_hz;
        effect_ = sgp2::Sgp2Effect(sample_rate_);
        apply_effect_enables();
        reset_effect1_parameters();
        effect_.reset_audio_state();
        effect_sample_pos_ = 0;
    }
}

void Sgp2Engine::set_polyphony(int voices) {
    const int clamped = std::clamp(voices, 1, kMaxElementSlots);
    if (clamped == polyphony_) {
        return;
    }
    polyphony_ = clamped;
    reset_voice_allocator();
    const uint64_t period = std::max<uint64_t>(
        1, static_cast<uint64_t>(sample_rate_) * 120 / 1000);
    next_priority_update_frame_ = render_frame_ + period;
}

int Sgp2Engine::clamp_channel(int channel) const {
    return channel < 0 ? 0 : (channel >= kPartCount ? kPartCount - 1 : channel);
}

int Sgp2Engine::clamp_note(int note) const {
    return note < 0 ? 0 : (note > 127 ? 127 : note);
}

const sgp2::DrumSetupEntry* Sgp2Engine::drum_factory_entry(
    const sgp2::Voice& voice_meta, int note) const {
    if (voice_meta.field1 == 0) {
        return nullptr;
    }
    // SGP2 metadata section 8 stores 79 drum-setup entries (notes 13..91)
    // per kit; voice header byte +6 selects the kit row.
    constexpr int kFirstDrumNote = 13;
    constexpr int kDrumNoteCount = 79;
    const int kit = static_cast<int>(voice_meta.header[6]);
    const int note_index = clamp_note(note) - kFirstDrumNote;
    if (kit < 0 || note_index < 0 || note_index >= kDrumNoteCount) {
        return nullptr;
    }
    const size_t slot = static_cast<size_t>(kit) * kDrumNoteCount +
                        static_cast<size_t>(note_index);
    if (slot >= metadata_.drum_setup.size()) {
        return nullptr;
    }
    return &metadata_.drum_setup[slot];
}

int Sgp2Engine::drum_alt_group(const sgp2::Voice& voice_meta,
                               int note) const {
    const sgp2::DrumSetupEntry* entry = drum_factory_entry(voice_meta, note);
    return entry != nullptr ? static_cast<int>(entry->raw[3] & 0x7Fu) : 0;
}

int Sgp2Engine::cc73_attack_index_unclamped(int base, int cc) {
    cc = clamp_int(cc, 0, 127);
    if (cc < 64) {
        return base + (64 - cc);
    }
    if (cc > 64) {
        const int limit =
            static_cast<int>(kSgp2Cc73AttackLimit[cc - 64]);
        return std::min(base, limit);
    }
    return base;
}

int Sgp2Engine::apply_cc73_attack_index(int base, int cc) {
    return clamp_int(cc73_attack_index_unclamped(base, cc), 0, 126);
}

int Sgp2Engine::apply_cc73_decay1_index(int base, int cc, bool drum) {
    cc = clamp_int(cc, 0, 127);
    if (!drum && cc > 64) {
        // sub_1000BEE0: ((127 - cc) >> 1) + 4 (arithmetic floor).
        const int limit = ((127 - cc) >> 1) + 4;
        base = std::min(base, limit);
    }
    return std::clamp(base, 1, 127);
}

int Sgp2Engine::apply_cc75_index(int base, int cc, bool allow_zero) {
    if (allow_zero && base == 0) {
        return 0;
    }
    const int c = clamp_int(cc, 0, 127) - 64;
    if (c == 0) {
        return clamp_int(base, allow_zero ? 0 : 1, 127);
    }
    int result;
    if (c < 0) {
        // sub_1000BF30 uses an arithmetic right shift (floor).
        const int floor_half = -((-c + 1) / 2);
        result = base - floor_half;
    } else {
        result = base - ((c * 112) >> 7);
    }
    return clamp_int(result, allow_zero ? 0 : 1, 127);
}

int Sgp2Engine::apply_cc72_release_index(int base, int cc, bool drum) {
    base = clamp_int(base, 1, 127);
    cc = clamp_int(cc, 0, 127);
    if (drum) {
        return base;
    }
    if (cc < 64) {
        if (base > 110) {
            return base;
        }
        return std::clamp(std::min(base + (64 - cc), 110), 1, 127);
    }
    if (cc > 64) {
        return std::clamp(
            std::min(base,
                     static_cast<int>(kSgp2Cc72ReleaseLimit[cc - 64])),
            1, 127);
    }
    return base;
}

void Sgp2Engine::refresh_voice_amp_rates(Voice& voice) const {
    if (!voice.eg_available) {
        return;
    }
    const int ch = clamp_channel(voice.channel);
    const Part& p = parts_[static_cast<size_t>(ch)];
    const int attack_time = p.attack_time;
    const int decay_time = p.decay_time;
    // The key/velocity/drum rate offsets are folded into the base indices
    // at note start (sub_1000B5F0..sub_1000B8D0), before CC73/CC75 map them.
    const int attack_index =
        apply_cc73_attack_index(voice.base_attack_index, attack_time);
    const int decay1_index = apply_cc73_decay1_index(
        voice.base_decay1_index, attack_time, voice.drum_voice);
    const int decay2_index = apply_cc75_index(
        voice.base_decay2_index, decay_time, false);
    const int release_index = apply_cc72_release_index(
        voice.base_release_index, p.release_time, voice.drum_voice);
    const int release2_index = apply_cc75_index(
        voice.base_release2_index, decay_time, true);
    const double rate_scale =
        static_cast<double>(sample_rate_) / 44100.0;
    auto scaled_rate = [&](uint32_t rate) {
        return std::max(1, static_cast<int>(std::lround(rate * rate_scale)));
    };
    voice.eg_attack_rate =
        scaled_rate(sgp2::kSgp2AttackRate[attack_index]);
    voice.eg_decay1_rate =
        scaled_rate(sgp2::kSgp2DecayRate[decay1_index]);
    voice.eg_decay2_rate =
        scaled_rate(sgp2::kSgp2DecayRate[decay2_index]);
    voice.eg_release_rate =
        scaled_rate(sgp2::kSgp2ReleaseRate[release_index]);
    voice.eg_release2_rate =
        scaled_rate(sgp2::kSgp2DecayRate[release2_index]);
    voice.eg_decay1_index = decay1_index;
    voice.eg_decay2_index = decay2_index;
    voice.eg_release_high = release_index >= 96;
    voice.eg_release_slope_flag = release_index >= 96;
}

void Sgp2Engine::refresh_part_amp_rates(int channel) {
    const int ch = clamp_channel(channel);
    for (auto& voice : voices_) {
        if (voice.active && voice.channel == ch) {
            refresh_voice_amp_rates(voice);
        }
    }
}

void Sgp2Engine::refresh_active_filter_cutoff(int channel) {
    const int ch = clamp_channel(channel);
    const Part& part = parts_[static_cast<size_t>(ch)];
    const int cc74 = clamp_int(part.filter_cutoff, 0, 127);
    const int cc74_eff = cc74 == 127 ? 128 : cc74;
    for (auto& voice : voices_) {
        if (!voice.active || voice.channel != ch || !voice.filter_active) {
            continue;
        }
        if (voice.filter_override_cutoff >= 0) {
            continue;
        }
        const int cutoff_offset = clamp_int(
            (cc74_eff - 64) * 75 + voice.filter_matrix_offset, -4800, 4800);
        const int cutoff_hz = clamp_int(
            voice.filter_base_hz + cutoff_offset, 4800, 19200);
        voice.filter_cutoff_hz = static_cast<double>(cutoff_hz);
        voice.filter_target_cutoff = static_cast<int>(
            static_cast<double>(cutoff_hz) * 4096.0 / 75.0);
    }
}

bool Sgp2Engine::drum_receives_note_off(const sgp2::Voice& voice_meta,
                                        int note) const {
    if (voice_meta.field1 == 0) {
        return true;
    }
    const sgp2::DrumSetupEntry* entry = drum_factory_entry(voice_meta, note);
    if (entry == nullptr) {
        return false;
    }
    // Section-8 byte +9 is the drum-setup Note Off receive flag. One-shot
    // percussion entries leave it clear and ignore Note Off (the preset's
    // built-in envelope decays them naturally); sustaining drum voices such
    // as roll/whistle set it and release on Note Off, matching the S-YXG50
    // descriptor bytes 14/15 rule.
    return entry->raw[9] != 0;
}

// Default XG/GM channel-10 drum policy. Explicit drum/SFX banks (127 XG,
// 120 GM2/GS, 118, and 126 SFX) are already drum banks; melodic bank changes
// (including MSB 0) are redirected to XG bank 127 unless config.ini opts in.
const Sgp2Engine::GsDrumOverride* Sgp2Engine::gs_drum_override(
    int channel, int note) const {
    if (note < 0 || note >= 128) {
        return nullptr;
    }
    const int ch = clamp_channel(channel);
    const int mode = parts_[static_cast<size_t>(ch)].gs_part_mode;
    int map = 0;
    if (mode >= 2) {
        map = clamp_int(mode - 2, 0, 7);
    } else if (mode == 1) {
        map = 0;
    }
    return &gs_drum_setup_[static_cast<size_t>(map)]
                          [static_cast<size_t>(note)];
}

Sgp2Engine::GsDrumOverride* Sgp2Engine::gs_drum_override_mut(
    int channel, int note) {
    if (note < 0 || note >= 128) {
        return nullptr;
    }
    const int ch = clamp_channel(channel);
    const int mode = parts_[static_cast<size_t>(ch)].gs_part_mode;
    int map = 0;
    if (mode >= 2) {
        map = clamp_int(mode - 2, 0, 7);
    } else if (mode == 1) {
        map = 0;
    }
    return &gs_drum_setup_[static_cast<size_t>(map)]
                          [static_cast<size_t>(note)];
}

int Sgp2Engine::resolve_midi_part(int channel) const {
    if (channel < 0 || channel >= kPartCount) {
        return -1;
    }
    for (size_t p = 0; p < parts_.size(); ++p) {
        if (parts_[p].rcv_channel == static_cast<uint8_t>(channel)) {
            return static_cast<int>(p);
        }
    }
    return -1;
}

bool Sgp2Engine::normalize_channel10_bank(int channel, int* bank_msb,
                                          int* bank_lsb) const {
    if (channel != 9 || xg_channel10_melodic_bank_select_ ||
        bank_msb == nullptr) {
        return false;
    }
    const int msb = *bank_msb & 0x7F;
    if (msb == 0x7F || msb == 0x78 || msb == 0x76 || msb == 0x7E) {
        return false;
    }
    *bank_msb = 0x7F;
    if (bank_lsb != nullptr) {
        *bank_lsb = 0;
    }
    return true;
}

Sgp2Engine::Part Sgp2Engine::make_default_part(int channel) const {
    Part p;
    p.channel = clamp_channel(channel);
    p.rcv_channel = static_cast<uint8_t>(p.channel);
    // GM/XG default channel-10 drum bank; other parts default to bank 0.
    const bool drum_channel = p.channel == 9;
    p.element_reserve = drum_channel ? 0 : 2;
    p.bank_msb = p.active_bank_msb = drum_channel ? 0x7F : 0;
    p.bank_lsb = p.active_bank_lsb = 0;
    p.program = 0;
    // XG spec Table 3-7 default Part Mode: normal, part 10 = drum (2).
    p.gs_part_mode = drum_channel ? 2 : 0;
    // XG Multi Part defaults (XG spec Table 3-7, v1 pp.32-34).
    p.xg_raw.fill(0);
    p.xg_raw[0x00] = static_cast<uint8_t>(p.element_reserve);
    p.xg_raw[0x01] = static_cast<uint8_t>(p.bank_msb);
    p.xg_raw[0x02] = static_cast<uint8_t>(p.bank_lsb);
    p.xg_raw[0x03] = static_cast<uint8_t>(p.program);
    p.xg_raw[0x04] = p.rcv_channel;
    p.xg_raw[0x05] = 1;  // Mono/Poly Mode: Poly
    p.xg_raw[0x06] = 1;  // Same Note Number Key On Assign: Multi
    p.xg_raw[0x07] = static_cast<uint8_t>(p.gs_part_mode);
    p.xg_raw[0x08] = 0x40;  // Note Shift center
    p.xg_raw[0x09] = 0x08;  // Detune nibble pack high (0x80 center)
    p.xg_raw[0x0A] = 0x00;  // Detune nibble pack low
    p.xg_raw[0x0B] = 0x64;  // Volume 100
    p.xg_raw[0x0C] = 0x40;  // Velocity Sense Depth
    p.xg_raw[0x0D] = 0x40;  // Velocity Sense Offset
    p.xg_raw[0x0E] = 0x40;  // Pan center
    p.xg_raw[0x0F] = 0x00;  // Note Limit Low
    p.xg_raw[0x10] = 0x7F;  // Note Limit High
    p.xg_raw[0x11] = 0x7F;  // Dry Level
    p.xg_raw[0x12] = 0x00;  // Chorus Send
    p.xg_raw[0x13] = 0x28;  // Reverb Send 40
    p.xg_raw[0x14] = 0x00;  // Variation Send
    for (int i = 0x15; i <= 0x1C; ++i) p.xg_raw[static_cast<size_t>(i)] = 64;
    p.xg_raw[0x1D] = 64; p.xg_raw[0x1E] = 64; p.xg_raw[0x1F] = 64;
    p.xg_raw[0x20] = 0x0A; p.xg_raw[0x21] = 0; p.xg_raw[0x22] = 0;
    p.xg_raw[0x23] = 0x42; p.xg_raw[0x24] = 64; p.xg_raw[0x25] = 64;
    p.xg_raw[0x26] = 0; p.xg_raw[0x27] = 0; p.xg_raw[0x28] = 0;
    for (int i = 0x30; i <= 0x40; ++i) p.xg_raw[static_cast<size_t>(i)] = 1;
    for (int i = 0x41; i <= 0x4C; ++i) p.xg_raw[static_cast<size_t>(i)] = 64;
    p.xg_raw[0x4D] = 64; p.xg_raw[0x4E] = 64; p.xg_raw[0x4F] = 64;
    p.xg_raw[0x50] = 0; p.xg_raw[0x51] = 0; p.xg_raw[0x52] = 0;
    p.xg_raw[0x53] = 64; p.xg_raw[0x54] = 64; p.xg_raw[0x55] = 64;
    p.xg_raw[0x56] = 0; p.xg_raw[0x57] = 0; p.xg_raw[0x58] = 0;
    p.xg_raw[0x59] = 0x10; p.xg_raw[0x5A] = 64; p.xg_raw[0x5B] = 64;
    p.xg_raw[0x5C] = 64; p.xg_raw[0x5D] = 0; p.xg_raw[0x5E] = 0;
    p.xg_raw[0x5F] = 0;
    p.xg_raw[0x60] = 0x11; p.xg_raw[0x61] = 64; p.xg_raw[0x62] = 64;
    p.xg_raw[0x63] = 64; p.xg_raw[0x64] = 0; p.xg_raw[0x65] = 0;
    p.xg_raw[0x66] = 0;
    p.xg_raw[0x67] = 0; p.xg_raw[0x68] = 0;
    p.xg_raw[0x69] = 64; p.xg_raw[0x6A] = 64; p.xg_raw[0x6B] = 64;
    p.xg_raw[0x6C] = 64; p.xg_raw[0x6D] = 0; p.xg_raw[0x6E] = 127;
    return p;
}

bool Sgp2Engine::try_resolve_voice(int bank_msb, int bank_lsb, int program,
                                   uint16_t* voice_index) const {
    return metadata_.lookup_voice(
        static_cast<uint8_t>(bank_msb & 0x7F),
        static_cast<uint8_t>(bank_lsb & 0x7F),
        static_cast<uint8_t>(program & 0x7F), voice_index);
}

void Sgp2Engine::resolve_part_patch(Part& part, int bank_msb, int bank_lsb,
                                    int program) {
    // GS mode (after a GS Reset SysEx): the GS Bank Select MSB is the GS
    // variation number stored in the SGP2 metadata's bank-119 LSB rows.
    // GS rhythm parts (channel 10) ignore Bank Select and always address
    // the GM2/GS drum bank 120/0.
    if (gs_mode_) {
        if (part.channel == 9 || part.gs_part_mode != 0) {
            bank_msb = 120;
            bank_lsb = 0;
        } else {
            bank_lsb = bank_msb & 0x7F;
            bank_msb = 119;
        }
    } else if (!part.bank_from_sysex) {
        normalize_channel10_bank(part.channel, &bank_msb, &bank_lsb);
    }
    const int msb = bank_msb & 0x7F;
    const int lsb = bank_lsb & 0x7F;
    const int prog = program & 0x7F;
    uint16_t voice_index = 0;
    auto set_silent = [&]() {
        part.active_bank_msb = msb;
        part.active_bank_lsb = lsb;
        part.active_voice = 0;
        part.active_voice_valid = false;
        part.program = prog;
    };
    auto set_active = [&](int active_msb, int active_lsb, int active_prog,
                          uint16_t vi) {
        part.active_bank_msb = active_msb;
        part.active_bank_lsb = active_lsb;
        part.active_voice = vi;
        part.active_voice_valid = true;
        part.program = active_prog;
    };

    // Drum banks ignore the bank LSB and retain their own last valid
    // program when the requested kit does not exist (SGP2.OLD XG/GS
    // capital-tone fallback). Bank 126 is an SFX bank with a normal
    // program map: unmapped programs silence the part instead.
    int* saved_drum = nullptr;
    if (msb == 127) {
        saved_drum = &part.saved_drum_127;
    } else if (msb == 120) {
        saved_drum = &part.saved_drum_120;
    } else if (msb == 118) {
        saved_drum = &part.saved_drum_118;
    }
    if (saved_drum != nullptr) {
        int chosen = prog;
        if (!try_resolve_voice(msb, 0, chosen, &voice_index)) {
            chosen = *saved_drum;
            if (!try_resolve_voice(msb, 0, chosen, &voice_index)) {
                chosen = 0;
                if (!try_resolve_voice(msb, 0, 0, &voice_index)) {
                    set_silent();
                    return;
                }
            }
        }
        *saved_drum = chosen;
        set_active(msb, 0, chosen, voice_index);
        return;
    }

    // Bank 0 and 119 variation rows: an unassigned LSB row falls back to
    // the last resolved LSB for that bank; a missing program in a valid
    // variation row falls back to the bank's capital tone (LSB 0).
    if (msb == 0 || msb == 119) {
        int& saved_lsb =
            (msb == 0) ? part.saved_bank0_lsb : part.saved_bank119_lsb;
        const bool row_assigned = metadata_.has_bank_row(
            static_cast<uint8_t>(msb), static_cast<uint8_t>(lsb));
        const int lookup_lsb = row_assigned ? lsb : saved_lsb;
        if (try_resolve_voice(msb, lookup_lsb, prog, &voice_index)) {
            if (row_assigned) {
                saved_lsb = lsb;
            }
            set_active(msb, lookup_lsb, prog, voice_index);
            return;
        }
        if (try_resolve_voice(msb, 0, prog, &voice_index)) {
            if (row_assigned) {
                saved_lsb = lsb;
            }
            set_active(msb, 0, prog, voice_index);
            return;
        }
        set_silent();
        return;
    }

    // GM2 bank 121 has no motion in its fallback LSB: any missing
    // variation row/program resolves to the bank's capital LSB 0 tone.
    if (msb == 121) {
        if (try_resolve_voice(121, lsb, prog, &voice_index)) {
            set_active(121, lsb, prog, voice_index);
            return;
        }
        if (try_resolve_voice(121, 0, prog, &voice_index)) {
            set_active(121, 0, prog, voice_index);
            return;
        }
        set_silent();
        return;
    }

    // Other banks (SFX bank 64, bank 126, unknown MSBs) resolve exactly;
    // a missing bank/program silences the part rather than retaining a
    // previous voice.
    if (try_resolve_voice(msb, lsb, prog, &voice_index)) {
        set_active(msb, lsb, prog, voice_index);
        return;
    }
    set_silent();
}

void Sgp2Engine::commit_part_patch(Part& part, int bank_msb, int bank_lsb,
                                   int program) {
    part.bank_msb = bank_msb & 0x7F;
    part.bank_lsb = bank_lsb & 0x7F;
    const int old_mode = part.gs_part_mode;
    resolve_part_patch(part, part.bank_msb, part.bank_lsb, program & 0x7F);
    if (!part.active_voice_valid) {
        return;
    }
    const bool drum_patch =
        metadata_.voices[part.active_voice].field1 != 0;
    if (drum_patch) {
        // Reference sub_10026AA0/sub_1001B350: a drum patch commit resets
        // the active drum-setup table selected by the current part mode;
        // drum patches on a normal/drum-mode part switch to setup table 0
        // (part mode 2), which is why default XG drum parts accept the
        // drum-setup NRPNs.
        if (old_mode >= 2) {
            const int table = clamp_int(old_mode - 2, 0, 7);
            gs_drum_setup_[static_cast<size_t>(table)]
                .fill(GsDrumOverride{});
        } else {
            part.gs_part_mode = 2;
        }
    } else {
        // Melodic/other voice commits return the part to normal mode.
        part.gs_part_mode = 0;
    }
}

void Sgp2Engine::reset_all_parts() {
    for (int ch = 0; ch < kPartCount; ++ch) {
        Part part = make_default_part(ch);
        commit_part_patch(part, part.bank_msb, part.bank_lsb, part.program);
        parts_[static_cast<size_t>(ch)] = part;
    }
}

void Sgp2Engine::reset_controllers_part(int part) {
    const int ch = clamp_channel(part);
    Part& p = parts_[static_cast<size_t>(ch)];
    // SGP2.OLD Reset All Controllers resets the performance controllers
    // (expression, modulation, pedals, pitch bend, aftertouch and
    // portamento control) but leaves channel volume/pan, effect sends and
    // the sound controllers CC71-CC78 untouched. In particular a sequencer
    // STOP that sends CC121=0 must not reset CC71-75 (timbre/resonance,
    // release/attack/decay times and brightness) or CC76-78.
    p.expression = 127;
    p.bend = 8192;
    p.modulation = 0;
    p.channel_pressure = 0;
    p.poly_pressure.fill(0);
    p.sustain = false;
    p.sostenuto = false;
    p.soft_pedal = false;
    p.portamento = false;
    // Reset All Controllers clears pedal state; any voices held only by a
    // pedal are released now, while physically held notes keep sounding.
    for (auto& voice : voices_) {
        if (!voice.active || voice.channel != ch) {
            continue;
        }
        voice.sostenuto_captured = false;
        if (voice.sustained || voice.sostenuto_held) {
            voice.sustained = false;
            voice.sostenuto_held = false;
            release_voice(voice);
        }
    }
}

void Sgp2Engine::reset_controllers(int channel) {
    if (channel < 0 || channel >= kPartCount) {
        return;
    }
    const int ch = resolve_midi_part(channel);
    if (ch < 0) {
        return;
    }
    reset_controllers_part(ch);
}

void Sgp2Engine::reset_controllers() {
    for (int ch = 0; ch < kPartCount; ++ch) {
        reset_controllers_part(ch);
    }
}

void Sgp2Engine::reset() {
    reset_voice_allocator();
    slot_lfo_phase_state_.fill(0);
    gs_mode_ = false;
    gm_mode_ = false;
    active_sensing_seen_ = false;
    active_sensing_frame_ = 0;
    render_frame_ = 0;
    reset_master_state();
    for (auto& table : gs_drum_setup_) table.fill(GsDrumOverride{});
    reset_all_parts();
    next_age_ = 1;
    tick_phase_ = 0;
    reset_effect1_parameters();
    effect_.reset_audio_state();
    effect_sample_pos_ = 0;
}

void Sgp2Engine::reset_master_state() {
    master_volume_ = 127;
    master_tune_cents_ = 0;
    master_fine_tune_cents_ = 0;
    master_coarse_tune_semitones_ = 0;
    master_attenuation_ = 0;
    master_attenuation_level_ = 0;
    transpose_semitones_ = 0;
}

void Sgp2Engine::apply_effect_enables() {
    effect_.set_reverb_enabled(reverb_enabled_);
    effect_.set_chorus_enabled(chorus_enabled_);
}

void Sgp2Engine::reset_effect1_parameters() {
    for (size_t i = 0; i < effect1_params_.size(); ++i) {
        effect1_params_[i] = sgp2::kSgp2Effect1Defaults[i];
    }
    effect_.reset_config(effect1_params_.data());
}

// sub_1001A750 / sub_10019CB0 (curve 0/255) part level curve.  The reference
// folds CC7 volume and CC11 expression into the setup level through the
// 257-entry attenuation table; with the shipped part config the per-key table
// and curve offsets are zero, so the curve reduces to this attenuation value.
int Sgp2Engine::part_level_curve(int channel) const {
    const Part& p = parts_[static_cast<size_t>(clamp_channel(channel))];
    auto scale = [](int value) -> int {
        value = std::clamp(value, 0, 127);
        return value >= 127 ? 256 : 2 * value;
    };
    const int combined = (scale(p.volume) * scale(p.expression)) >> 8;
    const int idx = std::clamp(combined, 0, 255);
    return static_cast<int>(sgp2::kSgp2PartGainAttenuation[idx]);
}

void Sgp2Engine::apply_part_gains(int channel) {
    const int ch = clamp_channel(channel);
    const Part& p = parts_[static_cast<size_t>(ch)];
    auto gain_curve = [](int volume, int expression) {
        auto scale = [](int value) -> int {
            value = std::clamp(value, 0, 127);
            return value >= 127 ? 256 : 2 * value;
        };
        const int combined = (scale(volume) * scale(expression)) >> 8;
        return static_cast<int>(
            sgp2::kSgp2PartGainAttenuation[std::clamp(combined, 0, 255)]);
    };
    for (auto& voice : voices_) {
        if (!voice.active || voice.channel != ch) {
            continue;
        }
        const int part_curve = gain_curve(p.volume, p.expression);
        const int base_level = clamp_int(
            voice.setup_level_base + part_curve, 0, 255);
        voice.dry_base_level = base_level;
        voice.part_curve_level = part_curve;
        // CC10 shifts the setup pan position by (value - 64), and a drum
        // setup panorama override (reference entry field 4) adds its own
        // centered offset (sub_10014AF0) on top.  A drum pan value of 0
        // takes the reference zero-pan pan class, which ignores both the
        // part pan and the tone pan position and uses a fixed pan position.
        int pan_position;
        if (voice.gs_pan_override == 0) {
            pan_position = 17;
        } else {
            int pan_offset = p.pan - 64;
            if (voice.gs_pan_override > 0) {
                pan_offset += voice.gs_pan_override - 64;
            }
            pan_position = clamp_int(
                voice.base_pan_position + pan_offset, 1, 127);
        }
        int pan_left = 8 +
            static_cast<int>(sgp2::kSgp2PanAttenuation[pan_position]) +
            static_cast<int>(sgp2::kSgp2PanAttenuation[64]);
        int pan_right = 8 +
            static_cast<int>(sgp2::kSgp2PanAttenuation[128 - pan_position]) +
            static_cast<int>(sgp2::kSgp2PanAttenuation[64]);
        pan_left = clamp_int(pan_left, 0, 255);
        pan_right = clamp_int(pan_right, 0, 255);
        voice.pan_sum_l = 8 + pan_left;
        voice.pan_sum_r = 8 + pan_right;
        voice.dry_level_l = voice.dry_base_level + voice.pan_sum_l;
        voice.dry_level_r = voice.dry_base_level + voice.pan_sum_r;
        voice.setup_gain_l = level_to_gain(voice.dry_level_l << 12);
        voice.setup_gain_r = level_to_gain(voice.dry_level_r << 12);

        // Setup level/pan and part curve (sub_10019CB0) already include
        // CC7/CC11; the sole remaining scalar is the calibrated bus scale.
        voice.gain = kSgp2SetupGainScale;
        voice.pan_l = voice.setup_gain_l;
        voice.pan_r = voice.setup_gain_r;
        // Filter setup cutoff (element+316) already includes the part CC74
        // offset applied in start_zone_voice.
        if (voice.filter_active) {
            voice.filter_target_cutoff = static_cast<int>(
                voice.filter_cutoff_hz * 4096.0 / 75.0);
        }
    }
}

void Sgp2Engine::update_voice_pitch(Voice& voice, double bend_semitones) {
    double semitones = bend_semitones + voice.portamento_remaining_cents / 100.0;
    if (voice.channel >= 0 && voice.channel < kPartCount) {
        const Part& p = parts_[static_cast<size_t>(voice.channel)];
        semitones += static_cast<double>(p.coarse_tune_semitones) +
                     static_cast<double>(p.fine_tune_cents) / 100.0 +
                     static_cast<double>(p.note_shift) +
                     static_cast<double>(p.detune_cents) / 100.0;
        if (voice.note >= 0 && voice.note < 128) {
            semitones += static_cast<double>(
                             p.scale_tuning[static_cast<size_t>(voice.note % 12)]) /
                         100.0;
        }
        semitones += static_cast<double>(master_tune_cents_) / 100.0 +
                     static_cast<double>(master_fine_tune_cents_) / 100.0 +
                     static_cast<double>(master_coarse_tune_semitones_) +
                     static_cast<double>(transpose_semitones_);
        auto pitch_ctrl = [](uint8_t control, uint8_t value) -> int {
            int c = static_cast<int>(control) - 64;
            if (c < -24) c = -24;
            if (c > 24) c = 24;
            return (c * static_cast<int>(value) * 100) / 127;
        };
        int matrix_cents =
            pitch_ctrl(p.xg_raw[0x1D], static_cast<uint8_t>(p.modulation)) +
            pitch_ctrl(p.xg_raw[0x5A], p.ac_value[0]) +
            pitch_ctrl(p.xg_raw[0x61], p.ac_value[1]);
        if (p.channel_pressure != 0) {
            auto clamp_ctrl = [](int v) { return v < -24 ? -24 : (v > 24 ? 24 : v); };
            matrix_cents +=
                clamp_ctrl(static_cast<int>(p.xg_raw[0x4D]) - 64) *
                p.channel_pressure * 100 / 127;
        }
        if (voice.note >= 36 && voice.note <= 97 &&
            p.poly_pressure[static_cast<size_t>(voice.note)] != 0) {
            auto clamp_ctrl = [](int v) { return v < -24 ? -24 : (v > 24 ? 24 : v); };
            matrix_cents +=
                clamp_ctrl(static_cast<int>(p.xg_raw[0x53]) - 64) *
                p.poly_pressure[static_cast<size_t>(voice.note)] * 100 / 127;
        }
        semitones += static_cast<double>(matrix_cents) / 100.0;
        if (voice.lfo_available) {
            // LFO output 0 (voice+284) is in the same fixed pitch units as
            // element+268: cents = fixed * 75 / 4096.
            const double lfo_cents =
                static_cast<double>(voice.lfo_pitch_output) * 75.0 / 4096.0;
            semitones += lfo_cents / 100.0;
        }
    }
    if (voice.pitch_eg_available) {
        const double pe_cents =
            static_cast<double>(voice.pitch_eg_level) * 75.0 / 4096.0;
        semitones += pe_cents / 100.0;
    }
    const double total_cents = voice.base_cents + semitones * 100.0;
    voice.pitch_ratio = quantize_sgp2_pitch_ratio(total_cents) *
        (static_cast<double>(sample_rate_) / 44100.0);
}

void Sgp2Engine::recompute_filter_coefficient(Voice& voice) {
    if (!voice.filter_active) {
        return;
    }
    voice.svf_f_start = voice.svf_f_target;
    int fixed = voice.filter_current_cutoff;
    if (voice.filter_key_follow) {
        fixed += voice.filter_eg_level;
    }
    fixed = std::clamp(fixed, 0x80000, 0x100000);
    if (voice.filter_vel_follow) {
        fixed += voice.lfo_filter_add;
        fixed = std::clamp(fixed, 0x80000, 0x100000);
    }
    if (fixed > voice.filter_cap) {
        fixed = voice.filter_cap;
    }
    if (voice.filter_vel_follow) {
        fixed -= voice.lfo_filter_sub;
    }
    voice.svf_f_target = sgp2_filter_coefficient(fixed);
}

Sgp2Engine::MatrixLfoDepths Sgp2Engine::matrix_lfo_depths(
        const Part& p, int note) const {
    auto curve_byte = [](int v) -> int {
        v = clamp_int(v, 0, 127);
        return v == 127 ? 128 : v;
    };
    int sum_pitch = 0;
    int sum_filter = 0;
    int sum_amp = 0;
    auto add = [&](int source, int pitch_depth, int filter_depth,
                   int amp_depth) {
        if (source <= 0) return;
        const int s = curve_byte(source);
        sum_pitch += s * curve_byte(pitch_depth);
        sum_filter += s * curve_byte(filter_depth);
        sum_amp += s * curve_byte(amp_depth);
    };
    // Reference sub_1001A370 / sub_1001A030 matrix sources and the
    // sub_1001AE30 / sub_1001AEE0 / sub_1001AF90 depth curves.
    add(p.modulation, p.xg_raw[0x20], p.xg_raw[0x21], p.xg_raw[0x22]);
    if (p.bend != 8192) {
        int b = std::abs(p.bend - 8192) / 64;
        if (b > 127) b = 127;
        add(b, p.xg_raw[0x26], p.xg_raw[0x27], p.xg_raw[0x28]);
    }
    add(p.channel_pressure, p.xg_raw[0x50], p.xg_raw[0x51],
        p.xg_raw[0x52]);
    if (note >= 36 && note <= 97 && p.gs_part_mode == 0) {
        add(p.poly_pressure[static_cast<size_t>(note)],
            p.xg_raw[0x56], p.xg_raw[0x57], p.xg_raw[0x58]);
    }
    add(p.ac_value[0], p.xg_raw[0x5D], p.xg_raw[0x5E], p.xg_raw[0x5F]);
    add(p.ac_value[1], p.xg_raw[0x64], p.xg_raw[0x65], p.xg_raw[0x66]);
    MatrixLfoDepths d;
    d.pitch = clamp_int((10 * sum_pitch) >> 7, 0, 1280);
    d.filter = clamp_int((75 * sum_filter) >> 8, 0, 4800);
    d.amp = clamp_int(sum_amp >> 8, 0, 64);
    return d;
}

int Sgp2Engine::matrix_amp_offset(const Part& p, int note) const {
    auto amp_curve = [](int source, int depth) -> int {
        source = clamp_int(source, 0, 127);
        depth = clamp_int(depth, 0, 127);
        if (source == 0 || depth == 64) return 0;
        // SGP2.OLD word_1006A5E0 combines the source value and 64-centered
        // depth through the 257-entry attenuation curve. The table is
        // symmetric around depth 64; this expression reproduces the exact
        // endpoints and matches the reference probe response in between.
        const int idx = source == 127 ? 0 : 2 * (127 - source) + 1;
        const int g = static_cast<int>(
            sgp2::kSgp2PartGainAttenuation[clamp_int(idx, 0, 255)]);
        return (g * (64 - depth)) / 64;
    };
    int offset = amp_curve(p.modulation, p.xg_raw[0x1F]);
    if (p.bend != 8192) {
        int b = std::abs(p.bend - 8192) / 64;
        if (b > 127) b = 127;
        offset += amp_curve(b, p.xg_raw[0x25]);
    }
    offset += amp_curve(p.channel_pressure, p.xg_raw[0x4F]);
    if (note >= 36 && note <= 97 && p.gs_part_mode == 0) {
        offset += amp_curve(p.poly_pressure[static_cast<size_t>(note)],
                            p.xg_raw[0x55]);
    }
    offset += amp_curve(p.ac_value[0], p.xg_raw[0x5C]);
    offset += amp_curve(p.ac_value[1], p.xg_raw[0x63]);
    return offset;
}

void Sgp2Engine::update_lfo_tick(Voice& voice, size_t slot) {
    if (!voice.lfo_available) {
        return;
    }
    auto wave = [&](int index) -> double {
        const uint32_t p =
            (voice.lfo_phase + voice.lfo_phase_off[index]) & 0xFFFFFu;
        if (voice.lfo_wave_type == 5) {
            // sub_100362b0 / sub_10036390 sawtooth family.
            const int s = static_cast<int>(p) - 0x80000;
            return static_cast<double>(s) * voice.lfo_slope[index] +
                   voice.lfo_bias[index];
        }
        // sub_10036400 / sub_100364e0 triangle family (type 6; type 8
        // fallback uses the same phase folding).
        uint32_t q = p;
        if (q & 0x80000u) {
            q ^= 0xFFFFFu;
        }
        const int s = static_cast<int>(q) - 0x40000;
        return static_cast<double>(s) * voice.lfo_slope[index] +
               voice.lfo_bias[index];
    };

    const Part& p = parts_[static_cast<size_t>(voice.channel)];
    {
        int effective_period = voice.lfo_base_period;
        const int rate = clamp_int(p.vibrato_rate, 0, 127);
        if (rate != 64) {
            const int mapped = sgp2::kSgp2VibratoRatePeriod[rate];
            if (rate < 64) {
                effective_period = std::min(mapped, effective_period);
            } else {
                effective_period = std::max(mapped, effective_period);
            }
        }
        voice.lfo_phase_inc =
            sgp2_lfo_phase_increment(effective_period, sample_rate_);
    }
    double fade = 1.0;
    if (voice.lfo_delay_state == 0) {
        if (voice.lfo_delay_counter < voice.lfo_delay_target) {
            voice.lfo_delay_counter += 64;
            if (voice.lfo_delay_counter > voice.lfo_delay_target) {
                voice.lfo_delay_counter = voice.lfo_delay_target;
            }
        }
        if (voice.lfo_delay_counter >= voice.lfo_delay_target &&
            !voice.filter_gate) {
            voice.lfo_delay_state = voice.lfo_fade_target > 0 ? 1 : 2;
            voice.lfo_delay_counter = 0;
        }
        fade = 0.0;
    } else if (voice.lfo_delay_state == 1) {
        if (voice.lfo_delay_counter < voice.lfo_delay_target) {
            voice.lfo_delay_counter += 64;
            if (voice.lfo_delay_counter > voice.lfo_delay_target) {
                voice.lfo_delay_counter = voice.lfo_delay_target;
            }
        }
        if (voice.lfo_delay_counter >= voice.lfo_delay_target &&
            !voice.filter_gate) {
            voice.lfo_delay_state = 2;
            fade = 1.0;
        } else if (voice.lfo_fade_target > 0) {
            fade = static_cast<double>(voice.lfo_delay_counter) /
                   static_cast<double>(voice.lfo_fade_target);
            fade = clamp01(fade);
        } else {
            fade = 1.0;
        }
    }
    const MatrixLfoDepths matrix = matrix_lfo_depths(p, voice.note);
    const int curve3 = matrix.pitch;
    const int offset0 = static_cast<int>(
        (static_cast<int64_t>(curve3) * 4096) / 75);
    const int curve5 = matrix.amp;
    const int offset1 = curve5 << 12;
    const int curve4 = matrix.filter;
    const int offset2 = static_cast<int>(
        (static_cast<int64_t>(curve4) * 4096) / 75);
    int vibrato_depth_word = 0;
    if (p.vibrato_depth > 64) {
        vibrato_depth_word =
            ((p.vibrato_depth - 64) * 400 + 31) / 63;
    }
    const int depth_a_fixed = static_cast<int>(
        (static_cast<int64_t>(vibrato_depth_word) * 4096) / 75);

    const double depth_a =
        voice.lfo_depth_fade[0] ? fade * depth_a_fixed : depth_a_fixed;
    const int preset_pitch_depth = static_cast<int>(
        voice.lfo_depth_fade[0]
            ? fade * static_cast<double>(voice.lfo_depth_fixed[0])
            : voice.lfo_depth_fixed[0]);
    const double depth_b = voice.lfo_depth_fade[1]
        ? fade * voice.lfo_depth_fixed[1]
        : voice.lfo_depth_fixed[1];
    const double depth_c = voice.lfo_depth_fade[2]
        ? fade * voice.lfo_depth_fixed[2]
        : voice.lfo_depth_fixed[2];
    int v13 = static_cast<int>(depth_a) + offset0 + preset_pitch_depth;
    int v5 = static_cast<int>(depth_b) + offset1;
    int v14 = static_cast<int>(depth_c) + offset2;
    v13 = clamp_int(v13, 0, voice.lfo_max_fixed[0]);
    v5 = clamp_int(v5, 0, voice.lfo_max_fixed[1]);
    v14 = clamp_int(v14, 0, voice.lfo_max_fixed[2]);

    double w0 = 0.0;
    double w1 = 0.0;
    double w2 = 0.0;
    if (voice.lfo_wave_type == 8) {
        // sub_100366E0: waveform 8 samples the shared LFSR value when the
        // phase crosses a 0xC0000 quadrant boundary (or at voice init).
        if (voice.lfo_wave8_latch) {
            voice.lfo_wave8_sample = lfo_shared_value_;
            voice.lfo_wave8_latch = false;
        }
        w0 = voice.lfo_wave8_sample * voice.lfo_slope[0] +
             voice.lfo_bias[0];
        w1 = voice.lfo_wave8_sample * voice.lfo_slope[1] +
             voice.lfo_bias[1];
        w2 = voice.lfo_wave8_sample * voice.lfo_slope[2] +
             voice.lfo_bias[2];
    } else {
        w0 = wave(0);
        w1 = wave(1);
        w2 = wave(2);
    }
    voice.lfo_pitch_output = static_cast<int>(v13 * w0);
    voice.lfo_amp_output = static_cast<int>(v5 * w1);
    voice.lfo_filter_sub = static_cast<int>(v14 * w2);
    voice.lfo_filter_add = voice.lfo_output3_enabled
        ? static_cast<int>(v14 * 0.5)
        : 0;
    {
        const uint32_t old_phase = voice.lfo_phase;
        voice.lfo_phase =
            (voice.lfo_phase + voice.lfo_phase_inc) & 0xFFFFFu;
        if (slot < slot_lfo_phase_state_.size()) {
            slot_lfo_phase_state_[slot] = voice.lfo_phase;
        }
        if (voice.lfo_wave_type == 8 &&
            ((old_phase ^ voice.lfo_phase) & 0xC0000u) != 0) {
            voice.lfo_wave8_latch = true;
        }
    }
}

void Sgp2Engine::update_pitch_eg_tick(Voice& voice) {
    if (!voice.pitch_eg_available) {
        return;
    }
    auto transition = [&]() {
        switch (voice.pitch_eg_state) {
            case 0:
            case 2:
                if (voice.pitch_eg_level != voice.pitch_eg_target[0]) {
                    voice.pitch_eg_state = 1;
                } else if (voice.pitch_eg_level != voice.pitch_eg_target[1]) {
                    voice.pitch_eg_state = 3;
                } else if (voice.pitch_eg_level != voice.pitch_eg_target[2]) {
                    voice.pitch_eg_state = 5;
                } else {
                    voice.pitch_eg_state = 7;
                }
                break;
            case 1:
                if (voice.pitch_eg_level != voice.pitch_eg_target[1]) {
                    voice.pitch_eg_state = 3;
                } else if (voice.pitch_eg_level != voice.pitch_eg_target[2]) {
                    voice.pitch_eg_state = 5;
                } else {
                    voice.pitch_eg_state = 7;
                }
                break;
            case 3:
            case 4:
                if (voice.pitch_eg_level != voice.pitch_eg_target[2]) {
                    voice.pitch_eg_state = 5;
                } else {
                    voice.pitch_eg_state = 7;
                }
                break;
            case 5:
            case 6:
                voice.pitch_eg_state = 7;
                break;
            default:
                break;
        }
    };
    auto advance = [&](int target, int step) -> bool {
        if (voice.pitch_eg_level == target) {
            return true;
        }
        if (step <= 0) {
            return false;
        }
        if (voice.pitch_eg_level < target) {
            const int64_t next =
                static_cast<int64_t>(voice.pitch_eg_level) + step;
            voice.pitch_eg_level = static_cast<int>(
                next >= target ? target : next);
        } else {
            const int64_t next =
                static_cast<int64_t>(voice.pitch_eg_level) - step;
            voice.pitch_eg_level = static_cast<int>(
                next <= target ? target : next);
        }
        return voice.pitch_eg_level == target;
    };

    switch (voice.pitch_eg_state) {
        case 0:
            if (voice.pitch_eg_delay_counter <
                voice.pitch_eg_delay_target) {
                voice.pitch_eg_delay_counter += 64;
                if (voice.pitch_eg_delay_counter >
                    voice.pitch_eg_delay_target) {
                    voice.pitch_eg_delay_counter =
                        voice.pitch_eg_delay_target;
                }
            }
            if (voice.pitch_eg_delay_counter >=
                    voice.pitch_eg_delay_target &&
                !voice.filter_gate) {
                transition();
            }
            break;
        case 1:
        case 2:
            if (advance(voice.pitch_eg_target[0],
                        voice.pitch_eg_step[0]) &&
                !voice.filter_gate) {
                transition();
            }
            break;
        case 3:
        case 4:
            if (advance(voice.pitch_eg_target[1],
                        voice.pitch_eg_step[1]) &&
                !voice.filter_gate) {
                transition();
            }
            break;
        case 5:
        case 6:
            if (advance(voice.pitch_eg_target[2],
                        voice.pitch_eg_step[2]) &&
                !voice.filter_gate) {
                transition();
            }
            break;
        case 7:
            // Reference sub_100349b0 case 7 calls the interpolator with a
            // zero step; the held pitch level stays at target 2.
            break;
        case 8:
        case 9:
            advance(voice.pitch_eg_target[3], voice.pitch_eg_step[3]);
            break;
        default:
            break;
    }
}

void Sgp2Engine::update_filter_tick(Voice& voice) {
    if (!voice.filter_active) {
        return;
    }

    auto transition = [&]() {
        // sub_10032D60 fallthrough state machine.
        switch (voice.filter_eg_state) {
            case 0:
                if (voice.filter_eg_level != voice.filter_eg_target[0]) {
                    voice.filter_eg_state = 1;
                    break;
                }
                [[fallthrough]];
            case 1:
                if (voice.filter_eg_level != voice.filter_eg_target[1]) {
                    voice.filter_eg_state = 3;
                    break;
                }
                [[fallthrough]];
            case 3:
                if (voice.filter_eg_level != voice.filter_eg_target[2]) {
                    voice.filter_eg_state = 5;
                    break;
                }
                [[fallthrough]];
            case 5:
                voice.filter_eg_state = 7;
                break;
            default:
                break;
        }
    };

    auto delay_step = [&](int rate) {
        int target = rate > 0 ? (0x4000000 / rate) : 0x4000000;
        if (voice.filter_delay_counter < target) {
            voice.filter_delay_counter += 64;
            if (voice.filter_delay_counter > target) {
                voice.filter_delay_counter = target;
            }
        }
        return voice.filter_delay_counter >= target;
    };

    switch (voice.filter_eg_state) {
        case 0: {
            bool done = true;
            if (voice.filter_delay_counter < voice.filter_delay_target) {
                voice.filter_delay_counter += 64;
                if (voice.filter_delay_counter > voice.filter_delay_target) {
                    voice.filter_delay_counter = voice.filter_delay_target;
                }
                done = voice.filter_delay_counter >= voice.filter_delay_target;
            }
            if (done && !voice.filter_gate) {
                transition();
            }
            break;
        }
        case 1: {
            const bool done = ramp_level(
                voice.filter_eg_level, voice.filter_eg_target[0],
                voice.filter_eg_rate[0]);
            if (done && !voice.filter_gate) {
                transition();
            }
            break;
        }
        case 2: {
            if (voice.filter_eg_level != voice.filter_eg_target[0]) {
                voice.filter_eg_state = 1;
            } else {
                const bool done = delay_step(voice.filter_eg_rate[0]);
                if (done && !voice.filter_gate) {
                    transition();
                }
            }
            break;
        }
        case 3: {
            const bool done = ramp_level(
                voice.filter_eg_level, voice.filter_eg_target[1],
                voice.filter_eg_rate[1]);
            if (done && !voice.filter_gate) {
                transition();
            }
            break;
        }
        case 4: {
            if (voice.filter_eg_level != voice.filter_eg_target[1]) {
                voice.filter_eg_state = 3;
            } else {
                const bool done = delay_step(voice.filter_eg_rate[1]);
                if (done && !voice.filter_gate) {
                    transition();
                }
            }
            break;
        }
        case 5: {
            const bool done = ramp_level(
                voice.filter_eg_level, voice.filter_eg_target[2],
                voice.filter_eg_rate[2]);
            if (done && !voice.filter_gate) {
                transition();
            }
            break;
        }
        case 6: {
            if (voice.filter_eg_level != voice.filter_eg_target[2]) {
                voice.filter_eg_state = 5;
            } else {
                const bool done = delay_step(voice.filter_eg_rate[2]);
                if (done && !voice.filter_gate) {
                    transition();
                }
            }
            break;
        }
        case 7:
            // sub_10032A80 case 7: voice+520 is constant 12288 in the
            // reference voice object.
            ramp_level(voice.filter_eg_level, voice.filter_eg_target[2],
                       12288);
            break;
        case 8:
        case 9: {
            if (voice.filter_eg_state == 9 &&
                voice.filter_eg_level != voice.filter_eg_target[3]) {
                voice.filter_eg_state = 8;
            }
            if (voice.filter_eg_state == 8) {
                ramp_level(voice.filter_eg_level, voice.filter_eg_target[3],
                           voice.filter_eg_rate[3]);
            } else {
                delay_step(voice.filter_eg_rate[3]);
            }
            break;
        }
        default:
            break;
    }

    // sub_100331a0: ramp the filter+36 cutoff toward filter+44, then compute
    // the next 64-sample interpolated coefficient target.
    ramp_level(voice.filter_current_cutoff, voice.filter_target_cutoff,
               voice.filter_smooth_rate);
    recompute_filter_coefficient(voice);
}

void Sgp2Engine::release_voice(Voice& voice) {
    if (!voice.active || voice.ignore_note_off) {
        return;
    }
    voice.low_priority = true;
    if (!voice.releasing) {
        if (voice.element_id >= 0 && voice.element_id < kMaxVoices) {
            element_flags_[static_cast<size_t>(voice.element_id)] |= 0x80u;
        }
        voice.releasing = true;
        voice.sustained = false;
        voice.sostenuto_captured = false;
        voice.sostenuto_held = false;
        voice.release_level = voice.env;
        if (voice.eg_available) {
            // sub_100308e0: when releasing from attack, resynchronize the Q12
            // level to the previous linear gain; release indexes >= 96 use
            // state 9 with the gain-slope correction.
            if (voice.eg_state == 1) {
                voice.eg_level = gain_to_level(voice.eg_gain_prev);
            }
            voice.eg_releasing = true;
            voice.eg_state = voice.eg_release_high ? 9 : 8;
        }
        if (voice.filter_active) {
            // sub_10032A50: load release rate/target and enter state 8.
            voice.filter_eg_state = 8;
        }
        if (voice.pitch_eg_available) {
            // sub_10034980: pitch EG release uses element+280/+290.
            voice.pitch_eg_state = 8;
        }
    }
}

void Sgp2Engine::reset_voice_allocator() {
    for (auto& voice : voices_) {
        voice = Voice{};
    }
    layer_capacity_ = std::clamp(polyphony_, 1, kMaxElementSlots);
    layer_free_queue_.clear();
    layer_free_queue_.reserve(static_cast<size_t>(layer_capacity_));
    for (int i = 0; i < layer_capacity_; ++i) {
        layer_free_queue_.push_back(i);
    }
    element_voice_slot_.fill(-1);
    for (int i = 0; i < layer_capacity_ && i < kMaxVoices; ++i) {
        element_voice_slot_[static_cast<size_t>(i)] = i;
    }
    voice_object_state_.fill(0);
    element_rank_.fill(1);
    element_flags_.fill(0);
    voice_bind_cursor_ = 32;
    next_priority_update_frame_ = std::max<uint64_t>(
        1, static_cast<uint64_t>(sample_rate_) * 120 / 1000);
}

int Sgp2Engine::allocate_voice_slot_for_element(int element_id) {
    for (int n = 0; n < kMaxVoices; ++n) {
        const int v = (voice_bind_cursor_ + n) % kMaxVoices;
        if (voice_object_state_[static_cast<size_t>(v)] == 0) {
            voice_bind_cursor_ = (v + 1) % kMaxVoices;
            return v;
        }
    }
    // Degrade to a free bound slot if every voice object is marked busy.
    for (int v = 0; v < kMaxVoices; ++v) {
        if (voice_object_state_[static_cast<size_t>(v)] == 0) {
            voice_bind_cursor_ = (v + 1) % kMaxVoices;
            return v;
        }
    }
    (void)element_id;
    return -1;
}

int Sgp2Engine::take_element_from_pool() {
    if (!layer_free_queue_.empty()) {
        const int element = layer_free_queue_.front();
        layer_free_queue_.erase(layer_free_queue_.begin());
        if (element >= 0 && element < kMaxVoices) {
            element_rank_[static_cast<size_t>(element)] = 1;
            element_flags_[static_cast<size_t>(element)] = 0;
        }
        return element;
    }
    // sub_1000A0F0 (selector 0): pick the active element with the highest
    // stored rank; equal ranks pick the highest element slot index.
    int victim_element = -1;
    int victim_voice = -1;
    int victim_rank = -1;
    // Selector 8 (sub_1000A1E0): prefer active elements whose payload
    // flags have bit 7 set and bit 3 clear (released voices). Ties keep the
    // first (lowest) element slot and rank 0 is not selectable.
    for (int e = 0; e < layer_capacity_ && e < kMaxVoices; ++e) {
        if ((element_flags_[static_cast<size_t>(e)] & 0x88u) != 0x80u) {
            continue;
        }
        const int v = element_voice_slot_[static_cast<size_t>(e)];
        if (v < 0 || v >= static_cast<int>(voices_.size())) {
            continue;
        }
        const Voice& voice = voices_[static_cast<size_t>(v)];
        if (!voice.active || voice.element_id != e) {
            continue;
        }
        const int rank = element_rank_[static_cast<size_t>(e)];
        if (rank <= 0) {
            continue;
        }
        if (victim_element < 0 || rank > victim_rank) {
            victim_rank = rank;
            victim_element = e;
            victim_voice = v;
        }
    }
    // Selector 0 (sub_1000A0F0) fallback: highest rank among all active
    // elements; equal ranks pick the highest element slot index.
    if (victim_element < 0) {
        victim_rank = -1;
        for (int e = 0; e < layer_capacity_ && e < kMaxVoices; ++e) {
            const int v = element_voice_slot_[static_cast<size_t>(e)];
            if (v < 0 || v >= static_cast<int>(voices_.size())) {
                continue;
            }
            const Voice& voice = voices_[static_cast<size_t>(v)];
            if (!voice.active || voice.element_id != e) {
                continue;
            }
            const int rank = element_rank_[static_cast<size_t>(e)];
            if (victim_element < 0 || rank >= victim_rank) {
                victim_rank = rank;
                victim_element = e;
                victim_voice = v;
            }
        }
    }
    if (victim_element < 0) {
        return -1;
    }
    Voice& victim = voices_[static_cast<size_t>(victim_voice)];
    victim = Voice{};
    voice_object_state_[static_cast<size_t>(victim_voice)] = 2;
    const int new_voice =
        allocate_voice_slot_for_element(victim_element);
    if (new_voice >= 0) {
        element_voice_slot_[static_cast<size_t>(victim_element)] =
            new_voice;
    } else {
        element_voice_slot_[static_cast<size_t>(victim_element)] =
            victim_voice;
        voice_object_state_[static_cast<size_t>(victim_voice)] = 0;
    }
    element_rank_[static_cast<size_t>(victim_element)] = 1;
    element_flags_[static_cast<size_t>(victim_element)] = 0;
    return victim_element;
}

void Sgp2Engine::stop_voice_and_release(Voice& voice,
                                        bool kill_immediately) {
    if (!voice.active) {
        return;
    }
    const int voice_slot =
        static_cast<int>(&voice - voices_.data());
    const int element = voice.element_id;
    voice = Voice{};
    if (voice_slot >= 0 && voice_slot < kMaxVoices) {
        voice_object_state_[static_cast<size_t>(voice_slot)] =
            kill_immediately ? 2 : 0;
    }
    if (element >= 0 && element < layer_capacity_ && element < kMaxVoices) {
        layer_free_queue_.push_back(element);
        const int new_voice = allocate_voice_slot_for_element(element);
        if (new_voice >= 0) {
            element_voice_slot_[static_cast<size_t>(element)] = new_voice;
        } else {
            element_voice_slot_[static_cast<size_t>(element)] = voice_slot;
            if (voice_slot >= 0 && voice_slot < kMaxVoices) {
                voice_object_state_[static_cast<size_t>(voice_slot)] = 0;
            }
        }
    }
}

void Sgp2Engine::finish_voice_and_release(Voice& voice) {
    stop_voice_and_release(voice, false);
}

void Sgp2Engine::update_voice_priorities() {
    for (Voice& voice : voices_) {
        if (!voice.active) {
            continue;
        }
        const int element = voice.element_id;
        if (element < 0 || element >= kMaxVoices) {
            continue;
        }
        int level = 0;
        if (!voice.start_gated) {
            const double gain = voice.eg_available
                ? voice.eg_gain_curr : voice.env;
            level = gain_to_level_byte(gain);
        }
        const int rank = velocity_priority_for(voice.velocity) + level;
        element_rank_[static_cast<size_t>(element)] =
            static_cast<uint16_t>(std::clamp(rank, 0, 0xFFFF));
    }
}

int Sgp2Engine::velocity_priority_for(int velocity) {
    static constexpr uint8_t kVelocityPriority[128] = {
        0, 224, 192, 174, 160, 150, 142, 134, 128, 122, 118, 114, 110, 106,
        102, 98, 96, 94, 90, 88, 86, 84, 82, 80, 78, 76, 74, 72, 70, 68,
        66, 66, 64, 62, 62, 60, 58, 58, 56, 54, 54, 52, 52, 50, 50, 48,
        48, 46, 46, 44, 44, 42, 42, 40, 40, 38, 38, 38, 36, 36, 34, 34,
        34, 32, 32, 32, 30, 30, 28, 28, 28, 26, 26, 26, 26, 24, 24, 24,
        22, 22, 22, 20, 20, 20, 20, 18, 18, 18, 16, 16, 16, 16, 14, 14,
        14, 14, 12, 12, 12, 12, 12, 10, 10, 10, 10, 8, 8, 8, 8, 8, 6,
        6, 6, 6, 6, 4, 4, 4, 4, 4, 2, 2, 2, 2, 2, 0, 0, 0};
    const int v = std::clamp(velocity, 0, 127);
    return kVelocityPriority[v];
}

int Sgp2Engine::gain_to_level_byte(double gain) {
    if (!(gain > 0.0)) {
        return 255;
    }
    const double product =
        static_cast<double>(static_cast<float>(gain)) * 131071.0;
    int64_t value = static_cast<int64_t>(product);
    if (value <= 0) {
        return 255;
    }
    uint32_t v = static_cast<uint32_t>(value);
    int shift = 0;
    while ((v & 0x10000u) == 0 && shift < 31) {
        v <<= 1;
        ++shift;
    }
    const uint32_t result =
        (static_cast<uint32_t>(shift) << 16) | ((~v) & 0xFFFFu);
    return static_cast<int>((result >> 12) & 0xFFu);
}

bool Sgp2Engine::start_zone_voice(int channel, int note, int velocity,
                                  const sgp2::EntryMatch& match,
                                  int element_id, int* out_slot,
                                  int portamento_source_override,
                                  uint32_t note_instance) {
    if (match.voice_index >= metadata_.voices.size()) {
        return false;
    }
    const sgp2::Voice& voice_meta = metadata_.voices[match.voice_index];
    const bool drum_voice = voice_meta.field1 != 0;
    if (match.group_index >= voice_meta.groups.size()) {
        return false;
    }
    const sgp2::ZoneGroup& group_meta = voice_meta.groups[match.group_index];
    if (match.entry_index >= group_meta.entries.size()) {
        return false;
    }
    const sgp2::ZoneEntry& entry_meta = group_meta.entries[match.entry_index];
    const uint32_t param_index = entry_meta.param_index;
    const uint8_t key = match.key;
    const sgp2::DrumSetupEntry* drum_factory =
        drum_voice ? drum_factory_entry(voice_meta, note) : nullptr;
    if (drum_voice) {
        // Section-8 byte +10 is the drum Note On receive flag; entries with
        // it clear are unused/disabled kit keys.
        const GsDrumOverride* initial_override =
            gs_drum_override(channel, note);
        const bool rcv_note_on =
            (initial_override != nullptr && initial_override->rcv_note_on_set)
                ? initial_override->rcv_note_on
                : (drum_factory == nullptr || drum_factory->raw[10] != 0);
        if (!rcv_note_on) {
            return false;
        }
    }
    if (param_index >= metadata_.params.size()) {
        return false;
    }
    const sgp2::ParamRecord& param = metadata_.params[param_index];
    if (param.sample_index >= wave_bank_.samples.size()) {
        return false;
    }
    const bank::SampleRegion& rec = wave_bank_.samples[param.sample_index];
    if (rec.end_frame <= rec.start_frame) {
        return false;
    }
    const double start_frame = static_cast<double>(rec.start_frame);
    const double end_frame = std::min<double>(
        static_cast<double>(rec.end_frame),
        static_cast<double>(wave_bytes_ / 2));
    if (end_frame <= start_frame) {
        return false;
    }
    if (element_id < 0 || element_id >= layer_capacity_ ||
        element_id >= kMaxVoices) {
        return false;
    }
    int voice_slot =
        element_voice_slot_[static_cast<size_t>(element_id)];
    if (voice_slot < 0 ||
        voice_slot >= static_cast<int>(voices_.size()) ||
        voices_[static_cast<size_t>(voice_slot)].active ||
        voice_object_state_[static_cast<size_t>(voice_slot)] != 0) {
        voice_slot = allocate_voice_slot_for_element(element_id);
        if (voice_slot < 0) {
            return false;
        }
        element_voice_slot_[static_cast<size_t>(element_id)] = voice_slot;
    }
    Voice* voice = &voices_[static_cast<size_t>(voice_slot)];
    *voice = Voice{};
    voice->active = true;
    voice->element_id = element_id;
    voice->channel = clamp_channel(channel);
    voice->note = clamp_note(note);
    voice->velocity = velocity < 1 ? 1 : (velocity > 127 ? 127 : velocity);
    voice->age = note_instance != 0 ? note_instance : next_age_++;
    voice->sample_index = param.sample_index;
    voice->key = key;
    voice->start_frame = start_frame;
    voice->end_frame = end_frame;
    const bool one_shot = rec.one_shot;
    voice_object_state_[static_cast<size_t>(voice_slot)] = 1;
    element_rank_[static_cast<size_t>(element_id)] = 1;
    element_flags_[static_cast<size_t>(element_id)] = 0;
    if (out_slot != nullptr) {
        *out_slot = element_id;
    }
    voice->loop = false;
    if (!one_shot && rec.loop_frames > 0) {
        // The reference engine loops the stored post-anchor region directly
        // (element+256 frames) for non-one-shot samples. byte6 bit 7 selects
        // the one-shot stop-at-end buffer generator.
        const double anchor_frame = static_cast<double>(rec.anchor_frame);
        const double loop_len = static_cast<double>(rec.loop_frames);
        voice->loop = true;
        voice->loop_start = std::clamp(anchor_frame, start_frame, end_frame);
        voice->loop_end = std::min(end_frame, voice->loop_start + loop_len);
        voice->loop_length = voice->loop_end - voice->loop_start;
        if (voice->loop_length < 1.0) {
            voice->loop = false;
        }
    }
    voice->position = start_frame;
    voice->env = 0.0;
    // Reference sub_10031810: voice+20 state 1 for a nonzero element+228
    // (parameter record header bytes +2/+3, 10 ms units). Voices without a
    // delay start in state 2 and bypass the 30 ms start gate.
    const int16_t start_delay_units = static_cast<int16_t>(
        static_cast<uint16_t>(param.header[2]) |
        (static_cast<uint16_t>(param.header[3]) << 8));
    voice->start_delayed = start_delay_units != 0;
    voice->start_gated = voice->start_delayed;
    voice->start_delay_counter = 0;
    voice->start_delay_target = static_cast<int>(
        static_cast<double>(start_delay_units) *
        static_cast<float>(sample_rate_) * 0.01f);
    voice->filter_start_counter = 0;
    voice->filter_start_target = static_cast<int>(
        static_cast<float>(sample_rate_) * 0.030000001f);
    voice->filter_gate = true;

    // Exact SGP2 pitch model (sub_10014D20/sub_10014F80/sub_10034310):
    // element+268 is a cents offset combining the played key, sample root
    // key (+0 & 0x7F), sample coarse/fine bytes (+1/+2, signed 7-bit), the
    // parameter base-block coarse/fine bytes (+26/+27), and the sample byte3
    // term. Playback ratio is 2^(cents/1200), not equal-tempered
    // normalization to the note pitch.
    double cents = 0.0;
    const int coarse = static_cast<int>(rec.pitch_coarse);
    const int fine = static_cast<int>(rec.pitch_fine);
    const int sample_pitch = 100 * coarse + (25 * fine) / 32;
    const uint32_t base_off = metadata_.param_base_block(param_index);
    int base_pitch = 0;
    if (!rec.root_special && base_off != 0 &&
        base_off + 28 <= metadata_.bytes.size()) {
        const uint8_t* base = metadata_.bytes.data() + base_off;
        base_pitch = 100 * signed7(base[26] & 0x7Fu) +
                     (25 * signed7(base[27] & 0x7Fu)) / 32;
    }
    if (rec.root_special) {
        cents = static_cast<double>(sample_pitch);
    } else {
        // sub_100196A0 forces a percussion voice's key to 60, so
        // sub_10014D20 computes 100 * (60 - sample_root) for drums; melodic
        // voices use the played/transposed key directly.
        const int pitch_key = drum_voice ? 60 : static_cast<int>(key);
        cents = 100.0 * static_cast<double>(
                             pitch_key - static_cast<int>(rec.root_key)) +
                static_cast<double>(sample_pitch + base_pitch);
    }
    // sub_10014D20: group byte 5 is a signed-7-bit fine pitch offset in
    // 25/32-cent units (stereo pairs typically carry opposite +/- values).
    const int group_fine_cents =
        (25 * signed7(group_meta.raw[5] & 0x7Fu)) / 32;
    cents += static_cast<double>(group_fine_cents);
    // element+260/voice+316: sample byte3 contributes a small pitch term.
    cents += static_cast<double>(signed7(rec.pitch_byte3)) * 1.171875;
    // Drum Note Off follows the section-8 receive flag, not the sample's
    // loop flag: one-shot kits carry their release envelope in metadata and
    // ignore Note Off, while sustaining roll/whistle voices release on it.
    const GsDrumOverride* gs_override =
        drum_voice ? gs_drum_override(channel, note) : nullptr;
    bool receives_note_off = drum_receives_note_off(voice_meta, note);
    int choke_group = drum_alt_group(voice_meta, note);
    if (gs_override != nullptr) {
        if (gs_override->rcv_note_off_set) {
            receives_note_off = gs_override->rcv_note_off;
        }
        if (gs_override->alt_group_set) {
            choke_group = gs_override->alt_group;
        }
        if (gs_override->attack_set) {
            voice->drum_attack_offset = gs_override->attack - 64;
        }
        if (gs_override->decay_set) {
            voice->drum_decay1_offset = gs_override->decay - 64;
        }
        if (gs_override->decay2_set) {
            voice->drum_decay2_offset = gs_override->decay2 - 64;
        }
    }
    if (drum_voice) {
        const int coarse = (gs_override != nullptr && gs_override->pitch_set)
            ? gs_override->pitch_coarse
            : (drum_factory != nullptr ? static_cast<int>(drum_factory->raw[0]) : 64);
        const int fine = (gs_override != nullptr && gs_override->pitch_fine_set)
            ? gs_override->pitch_fine
            : (drum_factory != nullptr ? static_cast<int>(drum_factory->raw[1]) : 64);
        cents += static_cast<double>((coarse - 64) * 100 + (fine - 64));
    }
    voice->base_cents = cents;
    voice->base_ratio = quantize_sgp2_pitch_ratio(cents);
    voice->pitch_ratio = voice->base_ratio;
    voice->portamento_active = false;
    voice->portamento_remaining_cents = 0.0;
    if (!drum_voice) {
        // SGP2 portamento starts a new voice at the previous real Note On
        // key and glides linearly in cents to the played key. CC65 >= 64
        // enables it (sub_100267E0); CC5 selects the speed (sub_10016740).
        const Part& part = parts_[static_cast<size_t>(voice->channel)];
        const int source_note = portamento_source_override >= 0
            ? portamento_source_override
            : part.portamento_source_note;
        if (part.portamento && source_note >= 0 &&
            source_note != static_cast<int>(key)) {
            voice->portamento_active = true;
            voice->portamento_remaining_cents =
                static_cast<double>(source_note - static_cast<int>(key)) * 100.0;
        }
    }
    voice->ignore_note_off = drum_voice && !receives_note_off;
    voice->choke_group = drum_voice ? choke_group : 0;

    // Pitch EG setup (sub_10015290 / sub_100161c0): parameters live in the
    // parameter-tree base block. Targets are in cents with a key/velocity
    // scaled level factor; rates index the shared release-rate table and
    // interpolate in fixed pitch units (cents = fixed * 75 / 4096).
    voice->pitch_eg_available = false;
    voice->pitch_eg_state = 0;
    voice->pitch_eg_level = 0;
    voice->pitch_eg_delay_counter = 0;
    voice->pitch_eg_delay_target = 0;
    for (int i = 0; i < 4; ++i) {
        voice->pitch_eg_target[i] = 0;
        voice->pitch_eg_step[i] = 0;
    }
    if (base_off != 0 && base_off + 25 <= metadata_.bytes.size()) {
        const uint8_t* base = metadata_.bytes.data() + base_off;
        const int base_word[4] = {
            static_cast<int>(base[8] | (base[9] << 8)),
            static_cast<int>(base[10] | (base[11] << 8)),
            static_cast<int>(base[12] | (base[13] << 8)),
            static_cast<int>(base[14] | (base[15] << 8))};
        if (base_word[0] != 0 || base_word[1] != 0 ||
            base_word[2] != 0 || base_word[3] != 0) {
            const int vel = clamp_int(velocity, 0, 127);
            const int center_key = base[0] & 0x7F;
            const int key_curve = base[23] & 0x3F;
            const int vel_curve = base[24] & 0x3F;
            int key_scale = 0;
            if (key_curve != 0 && key_curve < 64) {
                key_scale =
                    (sgp2::kSgp2PitchCurveOffset[key_curve] *
                     (static_cast<int>(key) - center_key) * 128) / 2032;
            }
            int vel_scale = 0;
            if (vel_curve != 0 && vel_curve < 64) {
                const int offs = sgp2::kSgp2PitchCurveOffset[vel_curve];
                if (offs < 1) {
                    vel_scale = (-offs * (129 - vel)) / 16;
                } else {
                    vel_scale = (offs * vel) / 16;
                }
            }
            const uint16_t w18 =
                static_cast<uint16_t>(base[18] | (base[19] << 8));
            int level_scale = 128;
            if (w18 != 0xFFFFu) {
                const int pos = clamp_int(vel - 1, 0, 127);
                const uint8_t cv = metadata_.curve_byte(w18,
                    static_cast<uint8_t>(pos));
                const int lvl = sgp2::kSgp2PitchLevelCurve[cv & 0x7F];
                const int mult = (base[22] & 0x0F) + 1;
                level_scale = (lvl * mult) / 16;
            }
            const int half = level_curve_value(base[1]);
            auto to_fixed = [&](int word) -> int {
                if (word == 0 || half == 0 || level_scale == 0) {
                    return 0;
                }
                int cents = 0;
                if (half == 64) {
                    cents = (2 * level_scale * word) / 256;
                } else {
                    cents = (level_scale * word * half) / 8192;
                }
                cents = clamp_int(cents, -2400, 2400);
                return (cents * 4096) / 75;
            };
            auto step_for = [&](int rate_index) -> int {
                const int idx = clamp_int(rate_index, 0, 127);
                const double scale =
                    sample_rate_ > 1.0 ? 44100.0 / sample_rate_ : 1.0;
                return static_cast<int>(
                    sgp2::kSgp2FilterRate[idx] * scale);
            };
            voice->pitch_eg_available = true;
            voice->pitch_eg_level =
                to_fixed(static_cast<int16_t>(base_word[0]));
            voice->pitch_eg_target[0] =
                to_fixed(static_cast<int16_t>(base_word[1]));
            voice->pitch_eg_target[1] =
                to_fixed(static_cast<int16_t>(base_word[2]));
            voice->pitch_eg_target[2] =
                to_fixed(static_cast<int16_t>(base_word[3]));
            // sub_10015c40: release target from base word +16 and release
            // rate index (+7 + key/velocity scales), stored in element+290
            // and element+280.  Standard setup (sub_10015290) never fills
            // these fields, so port the helper's computations here.
            const int16_t release_word = static_cast<int16_t>(
                static_cast<uint16_t>(base[16]) |
                (static_cast<uint16_t>(base[17]) << 8));
            voice->pitch_eg_target[3] = to_fixed(release_word);
            voice->pitch_eg_step[0] =
                step_for(key_scale + vel_scale + base[4]);
            voice->pitch_eg_step[1] =
                step_for(key_scale + vel_scale + base[5]);
            voice->pitch_eg_step[2] =
                step_for(key_scale + vel_scale + base[6]);
            voice->pitch_eg_step[3] = step_for(
                key_scale + vel_scale + static_cast<int>(base[7] & 0x7Fu));
            const int delay_units = clamp_int(
                static_cast<int>((base[2] | (base[3] << 8)) & 0x7FF),
                0, 1000);
            voice->pitch_eg_delay_target =
                static_cast<int>(delay_units * sample_rate_ * 0.01);
            voice->pitch_eg_delay_counter = 0;
            // sub_10034590: when element+272 is zero, transition out of
            // state 0 immediately (the note-start gate only gates later
            // segment transitions).
            if (delay_units == 0) {
                if (voice->pitch_eg_level != voice->pitch_eg_target[0]) {
                    voice->pitch_eg_state = 1;
                } else if (voice->pitch_eg_level !=
                           voice->pitch_eg_target[1]) {
                    voice->pitch_eg_state = 3;
                } else if (voice->pitch_eg_level !=
                           voice->pitch_eg_target[2]) {
                    voice->pitch_eg_state = 5;
                } else {
                    voice->pitch_eg_state = 7;
                }
            }
        }
    }

    // Extract the amplitude envelope from the parameter-tree sub block. The
    // reference engine builds element+468..484 from these bytes in
    // sub_1000A910: rates are [1],[2],[3],[4],[5] and levels are
    // [7]/[8], [8], [9], [10]; a raw attack rate > 127 starts at level [8].
    const uint32_t sub_off = metadata_.param_sub_block(param_index);
    if (sub_off > 0 && sub_off + 11 <= metadata_.bytes.size()) {
        const uint8_t* sub = metadata_.bytes.data() + sub_off;
        const bool has_rate_curves =
            sub_off + 33 <= metadata_.bytes.size();
        int key_rate_offset = 0;
        int vel_attack_offset = 0;
        int vel_decay1_offset = 0;
        int vel_decay2_offset = 0;
        if (has_rate_curves) {
            // sub_1000BC30/BCA0: key and velocity rate-scaling curves.
            const uint16_t key_curve = static_cast<uint16_t>(
                sub[14] | (sub[15] << 8));
            if (key_curve != 0xFFFFu) {
                const uint8_t cv = metadata_.curve_byte(
                    key_curve,
                    static_cast<uint8_t>(clamp_int(key, 0, 127)));
                if (cv != 0) {
                    const int mult =
                        (static_cast<int>(sub[30]) & 0x0F) + 1;
                    key_rate_offset =
                        (level_curve_value(cv) * mult) / 16;
                }
            }
            auto velocity_rate_offset =
                [&](int word_off, int nibble_byte,
                    bool high_nibble) -> int {
                const uint16_t curve = static_cast<uint16_t>(
                    sub[word_off] |
                    (sub[word_off + 1] << 8));
                if (curve == 0xFFFFu) {
                    return 0;
                }
                const int pos = clamp_int(velocity - 1, 0, 127);
                const uint8_t cv = metadata_.curve_byte(
                    curve, static_cast<uint8_t>(pos));
                if (cv == 0) {
                    return 0;
                }
                const int mult =
                    (high_nibble
                         ? static_cast<int>(sub[nibble_byte]) >> 4
                         : static_cast<int>(sub[nibble_byte]) & 0x0F) +
                    1;
                return (level_curve_value(cv) * mult) / 16;
            };
            // sub_1000BD10 (attack: word+18, sub+31 low nibble),
            // sub_1000BD80 (decay1: word+20, sub+32 high nibble),
            // sub_1000BCA0 (decay2: word+22, sub+32 low nibble).
            vel_attack_offset =
                velocity_rate_offset(18, 31, false);
            vel_decay1_offset =
                velocity_rate_offset(20, 32, true);
            vel_decay2_offset =
                velocity_rate_offset(22, 32, false);
        }
        const int attack_time =
            parts_[static_cast<size_t>(voice->channel)].attack_time;
        const int attack_base =
            static_cast<int>(sub[1]) + vel_attack_offset +
            voice->drum_attack_offset;
        const int mapped_attack =
            cc73_attack_index_unclamped(attack_base, attack_time);
        // sub_1000A910 chooses the start level from sub_1000BC10(v24,
        // mapped attack index): >127 uses [8], otherwise [7].  The same
        // CC73 mapping that produces element+468 therefore also decides
        // which initial level a patch starts from.
        const int initial_level =
            mapped_attack > 127 ? sub[8] : sub[7];
        const double rate_scale =
            static_cast<double>(sample_rate_) / 44100.0;
        auto scaled_rate = [&](uint32_t rate) {
            return std::max(1, static_cast<int>(std::lround(rate * rate_scale)));
        };
        voice->eg_available = true;
        voice->eg_state = (initial_level == sub[8]) ? 0 : 1;
        voice->drum_voice = drum_voice;
        voice->base_attack_index = attack_base;
        voice->base_decay1_index =
            static_cast<int>(sub[2]) + key_rate_offset +
            vel_decay1_offset + voice->drum_decay1_offset;
        voice->base_decay2_index =
            static_cast<int>(sub[3]) + key_rate_offset +
            vel_decay2_offset + voice->drum_decay2_offset;
        const int release_base = (sub[4] != 0)
            ? static_cast<int>(sub[4]) + key_rate_offset +
                  vel_decay2_offset
            : 0;
        voice->base_release_index = clamp_int(sub[5], 1, 127);
        voice->base_release2_index = clamp_int(release_base, 0, 127);
        voice->eg_level = initial_level << 12;
        voice->eg_delay = 0x80000;
        voice->eg_attack_target = static_cast<int>(sub[8]) << 12;
        voice->eg_decay_target = static_cast<int>(sub[9]) << 12;
        voice->eg_sustain_target = static_cast<int>(sub[10]) << 12;
        voice->eg_special_rate = scaled_rate(12288u);
        voice->eg_special_state = sub[4] == 0 ? 7 : 6;
        voice->eg_attack_slope_flag = true;
        voice->eg_attack_slope = 0.0;
        voice->eg_attack_intercept = 1.0;
        refresh_voice_amp_rates(*voice);
        voice->eg_gain_prev = level_to_gain(voice->eg_level);
        voice->eg_gain_curr = voice->eg_gain_prev;
    }
    // Setup level/pan port (sub_1000C7C0 / sub_1000C110 / sub_10014580).
    // Defaults keep synthetic/partial banks audible even without section 5.
    int level = 64;
    const uint8_t* setup_sub = nullptr;
    if (sub_off > 0 && sub_off + 32 <= metadata_.bytes.size()) {
        setup_sub = metadata_.bytes.data() + sub_off;
    }
    const uint8_t* param_raw = param.header.data();
    const int base_level = static_cast<int>(rec.source_byte4) +
                           static_cast<int>(entry_meta.byte4) +
                           static_cast<int>(param_raw[0]);
    int level_add = 0;
    // Reference LFO descriptor lives in the parameter leaf block
    // (setup+68 -> sub_1002B650). The first 40 bytes become element+380.
    const uint32_t leaf_off = metadata_.param_leaf_block(param_index);
    if (leaf_off != 0 && leaf_off + 40 <= metadata_.bytes.size()) {
        const uint8_t* lf = metadata_.bytes.data() + leaf_off;
        int wave = sgp2::kSgp2LfoWaveMap[lf[0] & 0x0Fu];
        if (wave < 0 || wave > 12) {
            wave = 6;
        }
        voice->lfo_available = true;
        voice->lfo_wave_type = (wave == 5 || wave == 8) ? wave : 6;
        const int period_index = clamp_int(lf[1], 0, 95);
        const int period = sgp2::kSgp2LfoPeriod[period_index];
        voice->lfo_base_period = period;
        voice->lfo_phase_inc = sgp2_lfo_phase_increment(period, sample_rate_);
        const size_t lfo_slot =
            static_cast<size_t>(voice - voices_.data());
        uint32_t phase0 = 0;
        if ((lf[0] & 0x40u) != 0) {
            const int angle = sgp2::kSgp2LfoPhaseTable[lf[2] & 0x0Fu];
            phase0 = static_cast<uint32_t>(
                (static_cast<int64_t>(angle) << 20) / 360) & 0xFFFFFu;
        } else {
            const uint32_t previous =
                lfo_slot < slot_lfo_phase_state_.size()
                    ? slot_lfo_phase_state_[lfo_slot]
                    : 0u;
            phase0 = (previous + sgp2_lfo_slot_phase_seed(lfo_slot)) &
                     0xFFFFFu;
        }
        voice->lfo_phase = phase0;
        const bool sign[3] = {
            (lf[15] & 0x80u) != 0,
            (lf[15] & 0x40u) != 0,
            (lf[15] & 0x20u) != 0};
        if (voice->lfo_wave_type == 5) {
            voice->lfo_phase_off[0] = 0x80000u;
            voice->lfo_phase_off[1] = 0;
            voice->lfo_phase_off[2] = 0;
            const double slope = 9.5367431640625e-7;
            for (int i = 0; i < 3; ++i) {
                voice->lfo_slope[i] = sign[i] ? -slope : slope;
            }
            voice->lfo_bias[0] = 0.0;
            voice->lfo_bias[1] = 0.5;
            voice->lfo_bias[2] = 0.5;
        } else if (voice->lfo_wave_type == 8) {
            // sub_10036660: waveform 8 (shared sampled source) uses +-0.5
            // slopes; channel 1/2 signs are inverted relative to the raw
            // descriptor bits and channel 2 is centered at 0.5.
            voice->lfo_phase_off[0] = 0;
            voice->lfo_phase_off[1] = 0;
            voice->lfo_phase_off[2] = 0;
            voice->lfo_slope[0] = sign[0] ? -0.5 : 0.5;
            voice->lfo_slope[1] = sign[1] ? 0.5 : -0.5;
            voice->lfo_slope[2] = sign[2] ? 0.5 : -0.5;
            voice->lfo_bias[0] = 0.0;
            voice->lfo_bias[1] = 0.5;
            voice->lfo_bias[2] = 0.5;
            voice->lfo_wave8_latch = true;
            voice->lfo_wave8_sample = lfo_shared_value_;
        } else {
            voice->lfo_phase_off[0] = 0x40000u;
            voice->lfo_phase_off[1] = 0;
            voice->lfo_phase_off[2] = 0;
            const double slope = 1.9073486328125e-6;
            for (int i = 0; i < 3; ++i) {
                voice->lfo_slope[i] = sign[i] ? -slope : slope;
            }
            voice->lfo_bias[0] = 0.0;
            voice->lfo_bias[1] = 0.5;
            voice->lfo_bias[2] = 0.5;
        }
        const int leaf_pitch_depth = static_cast<int>(
            static_cast<int16_t>(static_cast<uint16_t>(lf[4]) |
                                 (static_cast<uint16_t>(lf[5]) << 8)));
        voice->lfo_depth_fixed[0] = (leaf_pitch_depth << 12) / 75;
        voice->lfo_depth_fixed[1] =
            clamp_int(static_cast<int>(lf[3]), 0, 128) << 12;
        const int leaf6 = static_cast<int>(static_cast<int16_t>(
            static_cast<uint16_t>(lf[6]) |
            (static_cast<uint16_t>(lf[7]) << 8)));
        voice->lfo_depth_fixed[2] = static_cast<int>(
            (static_cast<int64_t>(clamp_int(leaf6, 0, 4800)) * 4096) / 75);
        voice->lfo_max_fixed[0] = (400 * 4096) / 75;
        voice->lfo_max_fixed[1] = 128 << 12;
        voice->lfo_max_fixed[2] = (4800 * 4096) / 75;
        const int word8 =
            static_cast<int>(lf[8]) | (static_cast<int>(lf[9]) << 8);
        voice->lfo_depth_fade[0] = (word8 & 0x8000) != 0;
        voice->lfo_depth_fade[1] = (word8 & 0x4000) != 0;
        voice->lfo_depth_fade[2] = (word8 & 0x2000) != 0;
        voice->lfo_output3_enabled = (wave != 5 && wave != 6 &&
                                      wave != 7 && wave != 8 &&
                                      wave != 12);
        // Element+376 delay (10 ms units) and element+378 fade target.
        // sub_10013910: CC78 > 64 selects the mapped delay length; values
        // below 64 clamp it toward the descriptor delay.
        const uint32_t word10 = static_cast<uint32_t>(
            lf[10]) | (static_cast<uint32_t>(lf[11]) << 8);
        const int leaf_delay = static_cast<int>(word8 & 0x7FFu);
        const int fade_units =
            clamp_int(static_cast<int>(word10 & 0x7FFu), 0, 500);
        int delay_units = leaf_delay;
        const Part& lfo_part =
            parts_[static_cast<size_t>(voice->channel)];
        const int delay_cc = clamp_int(lfo_part.vibrato_delay, 0, 127);
        if (delay_cc > 64) {
            delay_units = std::max(
                delay_units, sgp2::kSgp2VibratoDelay[delay_cc]);
        } else if (delay_cc < 64) {
            delay_units = std::min(
                delay_units, sgp2::kSgp2VibratoDelay[delay_cc]);
        }
        delay_units = clamp_int(delay_units, 0, 500);
        voice->lfo_delay_target =
            static_cast<int>(delay_units * sample_rate_ * 0.01);
        voice->lfo_fade_target =
            static_cast<int>(fade_units * sample_rate_ * 0.01);
        voice->lfo_delay_counter = 0;
        voice->lfo_delay_state = voice->lfo_delay_target > 0
            ? 0
            : (voice->lfo_fade_target > 0 ? 1 : 2);
        // sub_10035910 calls the LFO update once during voice init.
        update_lfo_tick(*voice, lfo_slot);
    }
    if (setup_sub != nullptr) {
        const uint16_t curve_key =
            static_cast<uint16_t>(setup_sub[12] | (setup_sub[13] << 8));
        const uint8_t v_key = metadata_.curve_byte(curve_key, key);
        if (v_key != 0) {
            const int n = (static_cast<int>(setup_sub[30]) >> 4) + 1;
            level_add += (n * level_curve_value(v_key)) / -8;
        }
        const uint16_t curve_vel =
            static_cast<uint16_t>(setup_sub[16] | (setup_sub[17] << 8));
        const int vel_index =
            velocity < 0 ? 0 : (velocity > 127 ? 127 : velocity);
        const uint8_t v_vel =
            metadata_.curve_byte(curve_vel, static_cast<uint8_t>(vel_index));
        if (v_vel != 0) {
            const int n = (static_cast<int>(setup_sub[31]) >> 4) + 1;
            level_add += (n * level_curve_value(v_vel)) / -8;
        }
    }
    const int c290 = base_level + level_add;
    int c310 = c290 + static_cast<int>(voice_meta.header[14]) +
               static_cast<int>(group_meta.raw[6]);
    if (drum_voice) {
        // Reference drum entry field 2 adds
        // word_1005D150[byte_10063460[level]] to the setup level
        // (sub_1000C6E0); the factory default is 127 (zero attenuation).
        int drum_level = 127;
        bool has_level = false;
        if (gs_override != nullptr && gs_override->level_set) {
            drum_level = gs_override->level;
            has_level = true;
        } else if (drum_factory != nullptr) {
            drum_level = drum_factory->raw[2];
            has_level = true;
        }
        if (has_level) {
            drum_level = clamp_int(drum_level, 0, 127);
            const int atten_index = std::min(2 * drum_level, 255);
            c310 += static_cast<int>(sgp2::kSgp2PartGainAttenuation[atten_index]);
        }
    }
    if (c310 < 0) c310 = 0;
    if (c310 > 255) c310 = 255;
    // Level before the part curve (sub_10019CB0 curve 0/255).  The reference
    // adds the curve at part level; apply_part_gains recomputes it from the
    // current CC7/CC11 state so volume/expression changes stay exact.
    voice->setup_level_base = c310;
    level = c310;

    int pan_position = (static_cast<int>(entry_meta.raw[5] & 0x7Fu) - 64) +
                       static_cast<int>(group_meta.raw[7] & 0x7Fu);
    if (param.secondary_sample_index != 0xFFFFu) {
        const uint8_t sec =
            metadata_.curve_byte(param.secondary_sample_index, key);
        if (sec != 0) {
            const int n = (static_cast<int>(param_raw[10]) >> 4) + 1;
            pan_position += floor_div_pow2(n * level_curve_value(sec), 4);
        }
    }
    if (pan_position < 1) pan_position = 1;
    if (pan_position > 127) pan_position = 127;
    // Preserve the tone/range-curve pan position; part CC10 offsets it.
    voice->base_pan_position = pan_position;
    if (drum_voice) {
        int pan_override = -1;
        if (gs_override != nullptr && gs_override->pan_set) {
            pan_override = gs_override->pan;
        } else if (drum_factory != nullptr) {
            pan_override = drum_factory->raw[4];
        }
        voice->gs_pan_override = pan_override;
        int reverb_base = -1;
        if (gs_override != nullptr && gs_override->reverb_set) {
            reverb_base = gs_override->reverb_send;
        } else if (drum_factory != nullptr) {
            reverb_base = drum_factory->raw[5];
        }
        voice->gs_reverb_override = reverb_base;
        int chorus_base = -1;
        if (gs_override != nullptr && gs_override->chorus_set) {
            chorus_base = gs_override->chorus_send;
        } else if (drum_factory != nullptr) {
            chorus_base = drum_factory->raw[6];
        }
        voice->gs_chorus_override = chorus_base;
    }
    voice->dry_base_level = clamp_int(
        level + part_level_curve(voice->channel), 0, 255);
    // Layer 0 offset is element+532 (= 8 for the shipped setup). The actual
    // pan attenuation and part gain are filled by apply_part_gains below.

    // Filter setup (sub_10011530 + sub_1000CF20/sub_100328E0:
    //   deep block +44..+63 = 20-byte filter stage descriptor
    //   deep block +0..+43  = filter EG common header
    // All shipped descriptors use filter type 0 (low-pass). The cutoff stage
    // sets element+316/+318/+320/+328/+329; the common header supplies the
    // filter EG targets and rates and the descriptor byte 1 selects the
    // reference damping/resonance value.
    const uint32_t deep_off = metadata_.param_deep_block(param_index);
    if (deep_off > 0 && deep_off + 64 <= metadata_.bytes.size()) {
        const uint8_t* deep = metadata_.bytes.data() + deep_off;
        const uint8_t* fd = deep + 44;
        if ((fd[0] & 0xC0u) == 0xC0u) {
            int base_cut = static_cast<int>(fd[2] | (fd[3] << 8));
            if (base_cut <= 0x4B00) {
                if (base_cut < 0x2580) {
                    base_cut = 9600;
                }
            } else {
                base_cut = 19200;
            }
            int filter_mod = 0;
            const uint16_t key_curve =
                static_cast<uint16_t>(fd[10] | (fd[11] << 8));
            if (key_curve != 0xFFFFu) {
                const uint8_t v = metadata_.curve_byte(key_curve, key);
                if (v != 0) {
                    const int n = (static_cast<int>(fd[18]) >> 4) + 1;
                    filter_mod += (75 * n * level_curve_value(v)) / 16;
                }
            }
            const Part& filter_part_soft =
                parts_[static_cast<size_t>(voice->channel)];
            const uint16_t vel_curve =
                static_cast<uint16_t>(fd[12] | (fd[13] << 8));
            if (vel_curve != 0xFFFFu) {
                int curve_velocity = voice->velocity;
                if (filter_part_soft.soft_pedal) {
                    // Original driver sub_35F74 shifts the filter-velocity
                    // curve index down by 32 for soft-pedal voices (minimum
                    // 1); apply the same preset-specific velocity-curve
                    // shift for SGP2's filter velocity modulation.
                    curve_velocity = std::max(1, curve_velocity - 32);
                }
                const uint8_t v = metadata_.curve_byte(
                    vel_curve, static_cast<uint8_t>(curve_velocity));
                if (v != 0) {
                    const int n = (static_cast<int>(fd[18]) & 0xF) + 1;
                    filter_mod += (75 * n * level_curve_value(v)) / 16;
                }
            }
            // Part CC74 adds a linear +-4800 cutoff offset centered at 64;
            // value 127 maps to the full +4800 endpoint.
            const Part& filter_part = filter_part_soft;
            const int cc74_base =
                (gs_override != nullptr && gs_override->cutoff_set)
                    ? gs_override->cutoff
                    : filter_part.filter_cutoff;
            const int cc74 = clamp_int(cc74_base, 0, 127);
            const int cc74_eff = cc74 == 127 ? 128 : cc74;
            auto matrix_filter = [](uint8_t control, uint8_t value) -> int {
                if (value == 0) return 0;
                const int ctrl = static_cast<int>(control) - 64;
                return ctrl != 0
                           ? (ctrl * static_cast<int>(value)) >> 2
                           : 0;
            };
            int matrix_filter_offset =
                matrix_filter(filter_part.xg_raw[0x1E],
                              static_cast<uint8_t>(filter_part.modulation)) +
                matrix_filter(filter_part.xg_raw[0x5B],
                              filter_part.ac_value[0]) +
                matrix_filter(filter_part.xg_raw[0x62],
                              filter_part.ac_value[1]);
            if (filter_part.channel_pressure != 0) {
                matrix_filter_offset +=
                    matrix_filter(filter_part.xg_raw[0x4E],
                                  static_cast<uint8_t>(
                                      filter_part.channel_pressure));
            }
            if (note >= 36 && note <= 97) {
                matrix_filter_offset +=
                    matrix_filter(filter_part.xg_raw[0x54],
                                  filter_part.poly_pressure[
                                      static_cast<size_t>(note)]);
            }
            const int cutoff_offset = clamp_int(
                (cc74_eff - 64) * 75 + matrix_filter_offset,
                -4800, 4800);
            const int cutoff_hz =
                std::clamp(base_cut + filter_mod + cutoff_offset, 4800, 19200);
            voice->filter_cutoff_hz = static_cast<double>(cutoff_hz);
            voice->filter_base_hz = base_cut + filter_mod;
            voice->filter_matrix_offset = matrix_filter_offset;
            voice->filter_override_cutoff =
                (gs_override != nullptr && gs_override->cutoff_set)
                    ? gs_override->cutoff : -1;
            voice->filter_active = (fd[0] & 0x0Fu) == 0;
            if (voice->filter_active) {
                // element+320: descriptor byte 1 -> resonance/damping.
                // sub_10011BD0 clamps the byte to 16..140, sub_100120A0
                // adds the velocity curve (bytes 16/17), and loc_10012180
                // applies an optional part curve. Shipped melodic/drum
                // presets have no part override; the descriptor curve is
                // handled here for completeness.
                int res = std::clamp(static_cast<int>(fd[1]), 16, 140);
                const uint16_t rc =
                    static_cast<uint16_t>(fd[16] | (fd[17] << 8));
                if (rc != 0xFFFFu) {
                    const uint8_t v = metadata_.curve_byte(
                        rc, static_cast<uint8_t>(voice->velocity));
                    if (v != 0) {
                        const int n = (static_cast<int>(fd[19]) & 0xF) + 1;
                        res += (124 * n * level_curve_value(v)) / 2048;
                    }
                }
                res = std::clamp(res, 16, 140);
                // Part CC71 (part byte 27) applies sub_10012180: negative
                // curve offsets subtract from the resonance value; positive
                // offsets impose a floor of 16 + offset rather than adding.
                const int cc71 =
                    clamp_int(filter_part.filter_resonance, 0, 127);
                if (cc71 != 64) {
                    const int curve = cc71 == 127 ? 64 : (cc71 - 64);
                    int delta = curve * 124;
                    if (delta < 0) {
                        delta += 63;
                    }
                    delta = floor_div_pow2(delta, 6);
                    if (delta < 0) {
                        res += delta;
                    } else {
                        res = std::max(res, 16 + delta);
                    }
                }
                if (gs_override != nullptr && gs_override->resonance_set) {
                    // Reference drum entry field 12 (sub_10012120): add
                    // (124 * signed(field - 64)) / 128 with C truncation.
                    res = clamp_int(
                        res + (124 * (gs_override->resonance - 64)) / 128,
                        16, 140);
                }
                const int v16 = (res <= 140)
                    ? ((res >= 16) ? (res == 32 ? 0 : 32 - res) : 16)
                    : -108;
                double q = 0.0;
                if (v16 > -223) {
                    const int x = 32 - v16;
                    const int shift = (x >> 5) + 5;
                    q = static_cast<double>(64 - (x & 0x1F)) /
                        static_cast<double>(1 << shift);
                }
                voice->filter_q = q;
                voice->filter_key_follow = (fd[0] & 0x40u) != 0;
                voice->filter_vel_follow = (fd[0] & 0x80u) != 0;
                const int cap_index = clamp_int(32 - v16, 0, 159);
                voice->filter_cap =
                    sgp2::kSgp2FilterCapLow[cap_index] << 8;

                // Filter EG common header (sub_1000CF20 / sub_100163D0).
                // deep+24 is a velocity curve selecting the scale factor;
                // deep+10,+12,+14,+16 are the four level targets.
                int eg_scale = 128;
                const uint16_t eg_curve =
                    static_cast<uint16_t>(deep[24] | (deep[25] << 8));
                if (eg_curve != 0xFFFFu) {
                    const uint8_t cv = metadata_.curve_byte(
                        eg_curve, static_cast<uint8_t>(voice->velocity));
                    const int n = (static_cast<int>(deep[33]) >> 4) + 1;
                    eg_scale = (static_cast<int>(cv) * n) / 16;
                }
                const int eg_type = static_cast<int>(deep[1]);
                auto eg_target = [&](int off) -> int {
                    int value = static_cast<int>(static_cast<int16_t>(
                        static_cast<uint16_t>(deep[off]) |
                        (static_cast<uint16_t>(deep[off + 1]) << 8)));
                    if (value == 0 || eg_type == 0 || eg_scale == 0) {
                        return 0;
                    }
                    if (eg_type == 64) {
                        return static_cast<int>(
                            (2LL * eg_scale * value) / 256);
                    }
                    return static_cast<int>(
                        (static_cast<int64_t>(eg_type) * value * eg_scale) /
                        8192);
                };
                // element+364 is the initial level; element+366/+368/+370
                // are the three hold targets; element+372 is the release
                // target (deep+18 for the normal part mode).
                const int initial_level = eg_target(10);
                const int eg_levels[4] = {
                    eg_target(12), eg_target(14), eg_target(16), 0};
                const int eg_rate_idx[4] = {
                    clamp_int(static_cast<int>(deep[4]), 0, 127),
                    clamp_int(static_cast<int>(deep[5]), 0, 127),
                    clamp_int(static_cast<int>(deep[6]), 0, 127),
                    0};
                for (int i = 0; i < 4; ++i) {
                    voice->filter_eg_target[i] = static_cast<int>(
                        (static_cast<int64_t>(eg_levels[i]) * 4096) / 75);
                    voice->filter_eg_rate[i] =
                        sgp2::kSgp2FilterRate[eg_rate_idx[i]];
                }
                // Standard setup leaves element+362/+372 zero; release uses
                // rate-table entry 0 and a zero fixed cutoff target.
                voice->filter_eg_state = (deep[10] | (deep[11] << 8) ||
                                          deep[12] | (deep[13] << 8) ||
                                          deep[14] | (deep[15] << 8) ||
                                          deep[16] | (deep[17] << 8))
                    ? 0
                    : 7;
                voice->filter_eg_level = static_cast<int>(
                    (static_cast<int64_t>(initial_level) * 4096) / 75);
                const int base_fixed =
                    static_cast<int>((static_cast<int64_t>(cutoff_hz) * 4096) /
                                     75);
                voice->filter_current_cutoff = base_fixed;
                voice->filter_target_cutoff = base_fixed;
                voice->filter_smooth_rate = sgp2::kSgp2FilterRate[68];
                voice->filter_start_counter = 0;
                voice->filter_start_target = static_cast<int>(
                    static_cast<float>(sample_rate_) * 0.030000001f);
                voice->filter_gate = true;
                voice->filter_delay_counter = 0;
                voice->filter_delay_target = 0;
                // loc_10032D60 initial transition (element+354 == 0).
                auto initial_transition = [&]() {
                    if (voice->filter_eg_level != voice->filter_eg_target[0]) {
                        voice->filter_eg_state = 1;
                    } else if (voice->filter_eg_level !=
                               voice->filter_eg_target[1]) {
                        voice->filter_eg_state = 3;
                    } else if (voice->filter_eg_level !=
                               voice->filter_eg_target[2]) {
                        voice->filter_eg_state = 5;
                    } else {
                        voice->filter_eg_state = 7;
                    }
                };
                initial_transition();
                // Initial filter coefficient (sub_10033040): clamp base plus
                // the filter EG value and apply the reference cap/conversion.
                int fixed = voice->filter_current_cutoff;
                if (voice->filter_key_follow) {
                    fixed += voice->filter_eg_level;
                }
                fixed = clamp_int(fixed, 0x80000, 0x100000);
                if (fixed > voice->filter_cap) {
                    fixed = voice->filter_cap;
                }
                voice->svf_f_target = sgp2_filter_coefficient(fixed);
                voice->svf_f_start = voice->svf_f_target;
                voice->svf_f_cur = voice->svf_f_target;
                voice->svf_damping = q;
                voice->svf_state1 = 0.0;
                voice->svf_state2 = 0.0;
            }
        }
    }
    apply_part_gains(voice->channel);
    return true;
}

void Sgp2Engine::reset_mono_state(Part& part) {
    part.mono_note_count = 0;
    part.mono_current_note = -1;
    part.mono_last_velocity = 0;
    part.mono_voice_slots.fill(-1);
}

void Sgp2Engine::clear_mono_voices(int channel) {
    const int ch = clamp_channel(channel);
    for (auto& voice : voices_) {
        if (voice.active && voice.channel == ch && !voice.drum_voice) {
            stop_voice_and_release(voice, true);
        }
    }
}

bool Sgp2Engine::start_mono_note(int channel, int note, int velocity,
                                 int portamento_source, bool from_note_off) {
    const int ch = clamp_channel(channel);
    const int n = clamp_note(note);
    const int vel = std::clamp(velocity, 1, 127);
    Part& p = parts_[static_cast<size_t>(ch)];
    if (!p.active_voice_valid || p.active_voice >= metadata_.voices.size()) {
        return false;
    }
    const uint16_t voice_index = p.active_voice;
    auto matches = metadata_.find_entries(voice_index, static_cast<uint8_t>(n),
                                          static_cast<uint8_t>(vel), 0);
    if (matches.empty()) {
        matches = metadata_.find_entries(voice_index, static_cast<uint8_t>(n),
                                         static_cast<uint8_t>(vel), 0xFF);
    }
    if (matches.empty()) {
        return false;
    }
    std::array<sgp2::EntryMatch, 4> layers{};
    size_t layer_count = 0;
    for (const auto& match : matches) {
        const sgp2::ZoneEntry& entry =
            metadata_.voices[match.voice_index].groups[match.group_index]
                .entries[match.entry_index];
        bool duplicate = false;
        for (size_t i = 0; i < layer_count; ++i) {
            const sgp2::ZoneEntry& prev =
                metadata_.voices[layers[i].voice_index]
                    .groups[layers[i].group_index]
                    .entries[layers[i].entry_index];
            if (prev.param_index == entry.param_index) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) {
            continue;
        }
        if (layer_count < layers.size()) {
            layers[layer_count++] = match;
        }
        if (layer_count >= layers.size()) {
            break;
        }
    }
    if (layer_count == 0) {
        return false;
    }
    // Fixed legato portamento reuses the held mono voice(s) by retuning
    // their pitch in place only while portamento is active; without
    // portamento the reference stops the old voice and reinitializes the
    // target note's zone in the saved mono slot with a fresh envelope.
    // Voices already in their release tail (or held only by the sustain
    // pedal) are not logical held notes and must not be retuned into the
    // new note.
    auto is_held_mono_voice = [](const Voice& voice) {
        return voice.active && !voice.drum_voice && voice.note >= 0 &&
               !voice.releasing && !voice.eg_releasing && !voice.sustained &&
               !voice.sostenuto_held;
    };
    const bool mono_retune_fix = fix_broken_legato_porta_ && p.portamento;
    if (mono_retune_fix) {
        int active_mono = 0;
        for (const auto& voice : voices_) {
            if (voice.channel == ch && is_held_mono_voice(voice)) {
                ++active_mono;
            }
        }
        if (active_mono > 0 &&
            (from_note_off || active_mono == static_cast<int>(layer_count))) {
            bool retuned = false;
            const bool portamento = p.portamento;
            for (auto& voice : voices_) {
                if (voice.channel != ch || !is_held_mono_voice(voice)) {
                    continue;
                }
                // Note Off held-key restores retune the currently sounding
                // shared voice(s) back to the restored key in place. Do not
                // filter by voice.note here: the voice is still on the
                // released staccato key, not the target held key.
                const int old_note = voice.note;
                voice.note = n;
                voice.velocity = vel;
                voice.base_cents += static_cast<double>(n - old_note) * 100.0;
                voice.base_ratio =
                    quantize_sgp2_pitch_ratio(voice.base_cents);
                if (portamento && old_note != n) {
                    voice.portamento_active = true;
                    voice.portamento_remaining_cents =
                        static_cast<double>(old_note - n) * 100.0;
                } else {
                    voice.portamento_active = false;
                    voice.portamento_remaining_cents = 0.0;
                }
                retuned = true;
            }
            if (retuned) {
                return true;
            }
        }
    }
    // SGP2 mono note changes stop the previous voice(s) immediately and
    // start the new zone layers in the part's saved voice slots. The new
    // layer takes its own sample/parameters/velocity and starts a fresh
    // envelope.
    clear_mono_voices(ch);
    const uint32_t note_instance = next_age_++;
    bool started = false;
    for (size_t i = 0; i < layer_count; ++i) {
        const int preferred = p.mono_voice_slots[i];
        int element = -1;
        if (preferred >= 0 && preferred < layer_capacity_) {
            for (auto it = layer_free_queue_.begin();
                 it != layer_free_queue_.end(); ++it) {
                if (*it == preferred) {
                    element = preferred;
                    layer_free_queue_.erase(it);
                    break;
                }
            }
        }
        if (element < 0) {
            element = take_element_from_pool();
        }
        if (element < 0) {
            continue;
        }
        int used_slot = -1;
        if (start_zone_voice(ch, n, vel, layers[i], element,
                             &used_slot, portamento_source, note_instance)) {
            if (i < p.mono_voice_slots.size()) {
                p.mono_voice_slots[i] = used_slot;
            }
            started = true;
        } else {
            layer_free_queue_.push_back(element);
        }
    }
    return started;
}

bool Sgp2Engine::note_on(int channel, int note, int velocity,
                         int bank_msb, int bank_lsb, int program) {
    if (!ready_ || velocity <= 0) {
        return false;
    }
    if (channel < 0 || channel >= kPartCount) {
        return false;
    }
    const int ch = resolve_midi_part(channel);
    if (ch < 0) {
        return false;
    }
    const int n = clamp_note(note);
    Part& p = parts_[static_cast<size_t>(ch)];
    if (p.xg_raw[0x35] == 0) return false;
    // Bank-select changes are pending until a program change commits the
    // patch. Reference SGP2 keeps the previously resolved voice when only
    // CC0/CC32 changes; note_on arguments mirror that raw bank state.
    if (!p.sysex_program_locked && !p.bank_from_sysex) {
        if (bank_msb >= 0) {
            p.bank_msb = bank_msb & 0x7F;
        }
        if (bank_lsb >= 0) {
            p.bank_lsb = bank_lsb & 0x7F;
        }
    }
    (void)program;
    // A silent patch committed by program_change stays silent; bank select
    // by itself never re-resolves the sounding voice.
    if (!p.active_voice_valid) {
        return false;
    }
    if (n < p.note_limit_low || n > p.note_limit_high ||
        velocity < p.velocity_limit_low ||
        velocity > p.velocity_limit_high) {
        return false;
    }
    if (p.velocity_sense_depth != 64 ||
        p.velocity_sense_offset != 64) {
        // SGP2 sub_1001CD20: velocity*depth>>6 + 2*offset - 127,
        // clamped to 2..128.
        int adjusted =
            ((velocity * p.velocity_sense_depth) >> 6) +
            2 * p.velocity_sense_offset - 127;
        if (adjusted <= 1) adjusted = 2;
        if (adjusted > 128) adjusted = 128;
        velocity = adjusted;
    }
    const uint16_t voice_index = p.active_voice;
    const bool drum_patch = metadata_.voices[voice_index].field1 != 0;
    if (drum_patch) {
        const GsDrumOverride* ov = gs_drum_override(ch, n);
        if (ov != nullptr && ov->rcv_note_on_set && !ov->rcv_note_on) {
            return false;
        }
    }
    auto matches = metadata_.find_entries(voice_index, static_cast<uint8_t>(n),
                                          static_cast<uint8_t>(std::clamp(velocity, 1, 127)),
                                          0);
    if (matches.empty()) {
        matches = metadata_.find_entries(voice_index, static_cast<uint8_t>(n),
                                         static_cast<uint8_t>(std::clamp(velocity, 1, 127)),
                                         0xFF);
    }
    if (matches.empty()) {
        return false;
    }
    // Original driver/VST: mono voice allocation is bypassed while
    // portamento is enabled, so every gliding note allocates a new voice
    // like polyphonic portamento. Keep the fixed mono shared-voice path
    // behind fix_broken_legato_porta=true.
    const bool broken_mono_porta =
        p.mono_mode && !drum_patch && p.portamento &&
        !fix_broken_legato_porta_;
    const bool mono_effective =
        p.mono_mode && !drum_patch && !broken_mono_porta;
    if (mono_effective) {
        // SGP2 mono mode: the fixed path retunes the active mono voice(s) in
        // place (legato shared voice); the original/VST path stops the
        // previous layer voices and starts the new note's zone layers in the
        // part's saved mono slots.
        const bool mono_retune_fix = fix_broken_legato_porta_ && p.portamento;
        const int source = mono_retune_fix
            ? p.portamento_source_note
            : (p.mono_current_note >= 0 ? p.mono_current_note
                                        : p.portamento_source_note);
        if (!start_mono_note(ch, n, velocity, source)) {
            return false;
        }
        auto& notes = p.mono_notes;
        auto& vels = p.mono_notes_vel;
        int found = -1;
        for (int k = 0; k < p.mono_note_count; ++k) {
            if (notes[static_cast<size_t>(k)] == static_cast<uint8_t>(n)) {
                found = k;
                break;
            }
        }
        if (found >= 0) {
            vels[static_cast<size_t>(found)] = static_cast<uint8_t>(velocity);
        } else if (p.mono_note_count < 8) {
            notes[static_cast<size_t>(p.mono_note_count)] =
                static_cast<uint8_t>(n);
            vels[static_cast<size_t>(p.mono_note_count)] =
                static_cast<uint8_t>(velocity);
            ++p.mono_note_count;
        } else {
            for (int k = 1; k < 8; ++k) {
                notes[static_cast<size_t>(k - 1)] = notes[static_cast<size_t>(k)];
                vels[static_cast<size_t>(k - 1)] = vels[static_cast<size_t>(k)];
            }
            notes[7] = static_cast<uint8_t>(n);
            vels[7] = static_cast<uint8_t>(velocity);
        }
        p.mono_last_velocity = velocity;
        p.mono_current_note = n;
        p.portamento_source_note = n;
        return true;
    }
    // XG Drum Setup Alt Group exclusivity: triggering a drum note with a
    // nonzero alt group immediately stops active voices in the same group
    // on this MIDI channel (hi-hat open/closed/pedal choke).
    int choke_group = drum_alt_group(
        metadata_.voices[voice_index], n);
    if (metadata_.voices[voice_index].field1 != 0) {
        const GsDrumOverride* ov = gs_drum_override(ch, n);
        if (ov != nullptr && ov->alt_group_set) {
            choke_group = ov->alt_group;
        }
    }
    bool single_assign = !drum_patch && p.assign_mode == 0;
    if (drum_patch) {
        const GsDrumOverride* ov = gs_drum_override(ch, n);
        if (ov != nullptr && ov->key_assign_set) {
            single_assign = ov->key_assign == 0;
        }
    }
    if (single_assign) {
        for (auto& voice : voices_) {
            if (voice.active && voice.channel == ch && voice.note == n) {
                if (voice.ignore_note_off) {
                    voice.low_priority = true;
                } else {
                    stop_voice_and_release(voice, true);
                }
            }
        }
    }
    if (choke_group > 0) {
        for (auto& voice : voices_) {
            if (voice.active && voice.channel == ch &&
                voice.choke_group == choke_group) {
                stop_voice_and_release(voice, true);
            }
        }
    }
    struct PendingLayer {
        const sgp2::EntryMatch* match = nullptr;
        uint32_t param_index = 0;
    };
    std::array<PendingLayer, 4> layers{};
    size_t layer_count = 0;
    for (const auto& match : matches) {
        // Zone entries are layer alternatives; avoid double-triggering an
        // identical parameter record when several layers resolve together.
        const sgp2::ZoneEntry& entry =
            metadata_.voices[match.voice_index].groups[match.group_index].entries[match.entry_index];
        bool duplicate = false;
        for (size_t i = 0; i < layer_count; ++i) {
            if (layers[i].param_index == entry.param_index) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) {
            continue;
        }
        if (layer_count < layers.size()) {
            layers[layer_count++] = PendingLayer{&match, entry.param_index};
        }
        if (layer_count >= layers.size()) {
            break;
        }
    }

    // Reference sub_10024830 allocates every layer slot before any voice is
    // started: free-list head first, then rank-based victim stealing.
    std::array<int, 4> layer_elements{{-1, -1, -1, -1}};
    for (size_t i = 0; i < layer_count; ++i) {
        layer_elements[i] = take_element_from_pool();
    }
    const uint32_t note_instance = next_age_++;
    bool started = false;
    for (size_t i = 0; i < layer_count; ++i) {
        const int element = layer_elements[i];
        if (element < 0) {
            continue;
        }
        if (start_zone_voice(ch, n, velocity, *layers[i].match, element,
                             nullptr, -1, note_instance)) {
            started = true;
        } else {
            layer_free_queue_.push_back(element);
        }
    }
    // SGP2 tracks the last real Note On as the portamento source even when
    // that note has already been released.
    p.portamento_source_note = n;
    return started;
}

void Sgp2Engine::note_off(int channel, int note) {
    if (!ready_ || channel < 0 || channel >= kPartCount) {
        return;
    }
    const int ch = resolve_midi_part(channel);
    if (ch < 0) {
        return;
    }
    const int n = clamp_note(note);
    Part& part = parts_[static_cast<size_t>(ch)];
    if (part.xg_raw[0x35] == 0) return;
    const bool drum_patch =
        part.active_voice_valid && part.active_voice < metadata_.voices.size() &&
        metadata_.voices[part.active_voice].field1 != 0;
    const bool broken_mono_porta =
        part.mono_mode && !drum_patch && part.portamento &&
        !fix_broken_legato_porta_;
    const bool mono_effective =
        part.mono_mode && !drum_patch && !broken_mono_porta;
    if (mono_effective) {
        auto& notes = part.mono_notes;
        auto& vels = part.mono_notes_vel;
        for (int k = 0; k < part.mono_note_count; ++k) {
            if (notes[static_cast<size_t>(k)] == static_cast<uint8_t>(n)) {
                for (int j = k; j + 1 < part.mono_note_count; ++j) {
                    notes[static_cast<size_t>(j)] = notes[static_cast<size_t>(j + 1)];
                    vels[static_cast<size_t>(j)] = vels[static_cast<size_t>(j + 1)];
                }
                --part.mono_note_count;
                break;
            }
        }
        if (part.mono_current_note != n) {
            return;
        }
        if (part.mono_note_count > 0) {
            int target = -1;
            for (int k = 0; k < part.mono_note_count; ++k) {
                target = std::max(
                    target, static_cast<int>(notes[static_cast<size_t>(k)]));
            }
            if (target >= 0) {
                // Fixed mode retunes the active mono voice(s) back to the
                // last held key in place without restarting envelopes or
                // spawning voices. The original/VST bug stops the released
                // key's voice(s) and starts the restored key's zone layers
                // in the saved slots.
                const bool mono_retune_fix =
                    fix_broken_legato_porta_ && part.portamento;
                const int restore_source = mono_retune_fix
                    ? part.portamento_source_note
                    : n;
                if (start_mono_note(ch, target, part.mono_last_velocity,
                                    restore_source, true)) {
                    part.mono_current_note = target;
                    if (!(fix_broken_legato_porta_ && part.portamento)) {
                        // Original/VST returns subsequent mono notes to the
                        // last remaining Note On for the channel (the
                        // restored key) instead of the last real Note On.
                        part.portamento_source_note = target;
                    }
                } else {
                    clear_mono_voices(ch);
                    part.mono_current_note = -1;
                }
                return;
            }
        }
        // Releasing the current note with no held keys starts the mono
        // voice's normal amplitude-envelope release phase (Hold1/Sostenuto
        // still defer the release until the corresponding pedal clears).
        const bool sustain = part.sustain;
        for (auto& voice : voices_) {
            if (!voice.active || voice.channel != ch || voice.drum_voice) {
                continue;
            }
            if (voice.ignore_note_off) {
                voice.low_priority = true;
                continue;
            }
            const bool sostenuto =
                part.sostenuto && voice.sostenuto_captured;
            if (sostenuto) voice.sostenuto_held = true;
            if (sustain) voice.sustained = true;
            if (!sustain && !sostenuto) release_voice(voice);
        }
        part.mono_current_note = -1;
        return;
    }
    const bool sustain = part.sustain;
    // A Note Off releases only the oldest unreleased note instance for this
    // key; newer same-key retriggers keep sounding. All layers of that note
    // On share one age/instance value so they release together. This matches
    // the NativeEngine/SGP2.OLD repeated-note behavior and avoids a CC121-like
    // polyphonic bug where each Note Off killed every stacked same-key voice.
    uint32_t oldest_instance = 0;
    bool have_instance = false;
    for (const auto& voice : voices_) {
        if (!voice.active || voice.channel != ch || voice.note != n ||
            voice.note_off_received) {
            continue;
        }
        if (!have_instance || voice.age < oldest_instance) {
            have_instance = true;
            oldest_instance = voice.age;
        }
    }
    if (!have_instance) {
        return;
    }
    for (auto& voice : voices_) {
        if (!voice.active || voice.channel != ch || voice.note != n ||
            voice.note_off_received || voice.age != oldest_instance) {
            continue;
        }
        voice.note_off_received = true;
        if (voice.ignore_note_off) {
            // One-shot percussion keeps ringing, but its slot is reusable
            // before held voices when the pool fills.
            voice.low_priority = true;
            continue;
        }
        const bool sostenuto =
            part.sostenuto && voice.sostenuto_captured;
        if (sostenuto) voice.sostenuto_held = true;
        if (sustain) voice.sustained = true;
        if (!sustain && !sostenuto) release_voice(voice);
    }
}

void Sgp2Engine::all_notes_off_part(int part) {
    if (!ready_) {
        return;
    }
    const int ch = clamp_channel(part);
    const Part& p = parts_[static_cast<size_t>(ch)];
    reset_mono_state(parts_[static_cast<size_t>(ch)]);
    for (auto& voice : voices_) {
        if (voice.active && voice.channel == ch) {
            // SGP2.OLD drops voices whose Note On and All Notes Off arrive in
            // the same render block before any samples were produced (the
            // sequencer-STOP edge). Releasing them here emitted an audible
            // release blip that the reference never makes.
            if (!voice.rendered) {
                stop_voice_and_release(voice, true);
                continue;
            }
            if (voice.ignore_note_off) {
                voice.low_priority = true;
                continue;
            }
            const bool sostenuto = p.sostenuto && voice.sostenuto_captured;
            if (sostenuto) voice.sostenuto_held = true;
            if (p.sustain) voice.sustained = true;
            if (!p.sustain && !sostenuto) release_voice(voice);
        }
    }
}

void Sgp2Engine::all_notes_off() {
    for (int ch = 0; ch < kPartCount; ++ch) {
        all_notes_off_part(ch);
    }
}

void Sgp2Engine::all_notes_off(int channel) {
    if (!ready_ || channel < 0 || channel >= kPartCount) {
        return;
    }
    const int ch = resolve_midi_part(channel);
    if (ch >= 0) {
        all_notes_off_part(ch);
    }
}

void Sgp2Engine::all_sound_off_part(int part) {
    if (!ready_) {
        return;
    }
    const int ch = clamp_channel(part);
    reset_mono_state(parts_[static_cast<size_t>(ch)]);
    for (auto& voice : voices_) {
        if (voice.active && voice.channel == ch) {
            stop_voice_and_release(voice, true);
        }
    }
}

void Sgp2Engine::all_sound_off() {
    for (auto& part : parts_) {
        reset_mono_state(part);
    }
    reset_voice_allocator();
}

void Sgp2Engine::all_sound_off(int channel) {
    if (!ready_ || channel < 0 || channel >= kPartCount) {
        return;
    }
    const int ch = resolve_midi_part(channel);
    if (ch >= 0) {
        all_sound_off_part(ch);
    }
}

void Sgp2Engine::program_change(int channel, int program) {
    if (!ready_ || channel < 0 || channel >= kPartCount) {
        return;
    }
    const int ch = resolve_midi_part(channel);
    if (ch < 0) {
        return;
    }
    Part& p = parts_[static_cast<size_t>(ch)];
    if (p.xg_raw[0x32] == 0) return;
    p.sysex_program_locked = false;
    if (p.xg_raw[0x40] == 0 && !p.bank_from_sysex) {
        p.bank_msb = 0;
        p.bank_lsb = 0;
    }
    // Bank select is pending until the program change commits the active
    // patch. Invalid drum/configuration combinations use the reference
    // capital-tone fallback slots (see resolve_part_patch). Channel 10
    // stays on the drum bank by default even when CC0/32 selected a melodic
    // bank; channel10_melodic_bank_select=true opts out. resolve_part_patch
    // applies the GS bank-119/120 mapping when GS mode is active, and the
    // commit resets the active drum-setup table like sub_10026AA0.
    commit_part_patch(p, p.bank_msb, p.bank_lsb, program & 0x7F);
}

void Sgp2Engine::apply_nrpn_parameter(int channel) {
    const int ch = clamp_channel(channel);
    Part& p = parts_[static_cast<size_t>(ch)];
    if (p.nrpn_msb < 0 || p.nrpn_lsb < 0) {
        return;
    }
    const int msb = p.nrpn_msb;
    const int lsb = p.nrpn_lsb;
    const int value = clamp_int(p.data_entry_msb, 0, 127);
    // NRPN MSB 1 (XG part parameters, reference sub_10027C40/type 2 map).
    if (msb == 1) {
        switch (lsb) {
            case 0x08: p.vibrato_rate = value; break;
            case 0x09: p.vibrato_depth = value; break;
            case 0x0A: p.vibrato_delay = value; break;
            case 0x20:
                p.filter_cutoff = value;
                refresh_active_filter_cutoff(ch);
                break;
            case 0x21: p.filter_resonance = value; break;
            case 0x63:
                p.attack_time = value;
                refresh_part_amp_rates(ch);
                break;
            case 0x64:
                p.decay_time = value;
                refresh_part_amp_rates(ch);
                break;
            case 0x66:
                p.release_time = value;
                refresh_part_amp_rates(ch);
                break;
            // Optional XG part HPF/EQ blocks (NRPN 01 24/25/30..3F):
            // SGP2.OLD leaves the optional Note EQ/HPF parameter fields
            // audio-inert, and Sgp2Engine has no part HPF/EQ DSP; keep the
            // handlers explicit as no-ops.
            case 0x24:
            case 0x25:
            case 0x30: case 0x31: case 0x32: case 0x33:
            case 0x34: case 0x35: case 0x36: case 0x37:
            case 0x38: case 0x39: case 0x3A: case 0x3B:
            case 0x3C: case 0x3D: case 0x3E: case 0x3F:
                break;
            default:
                break;
        }
        return;
    }
    // XG/GM drum setup NRPNs: MSB 0x14..0x1F/0x24/0x30/0x31/0x34/0x35
    // with LSB = drum note (13..91).  Reference sub_10027C40 ignores them
    // unless the part is in a drum-setup part mode (2..9).
    const bool drum_parameter =
        (msb >= 0x14 && msb <= 0x1F) ||
        msb == 0x24 || msb == 0x25 ||
        (msb >= 0x30 && msb <= 0x3F) ||
        msb == 0x40 || msb == 0x41;
    if (!drum_parameter || lsb < 13 || lsb > 91 || p.gs_part_mode < 2) {
        return;
    }
    const int table = clamp_int(p.gs_part_mode - 2, 0, 7);
    GsDrumOverride& d =
        gs_drum_setup_[static_cast<size_t>(table)][static_cast<size_t>(lsb)];
    switch (msb) {
        case 0x14: d.cutoff_set = true; d.cutoff = value; break;
        case 0x15: d.resonance_set = true; d.resonance = value; break;
        case 0x16: d.attack_set = true; d.attack = value; break;
        case 0x17:
            d.decay_set = true;
            d.decay = value;
            d.decay2_set = true;
            d.decay2 = value;
            break;
        case 0x18: d.pitch_set = true; d.pitch_coarse = value; break;
        case 0x19: d.pitch_fine_set = true; d.pitch_fine = value; break;
        case 0x1A: d.level_set = true; d.level = value; break;
        case 0x1C: d.pan_set = true; d.pan = value; break;
        case 0x1D: d.reverb_set = true; d.reverb_send = value; break;
        case 0x1E: d.chorus_set = true; d.chorus_send = value; break;
        case 0x1F:
            // NRPN msb 1F drum variation send: SGP2 has no Effect3/variation
            // chain, so the override is stored but audio-inert.
            d.variation_set = true;
            d.variation_send = value;
            break;
        // Optional XG drum HPF/EQ blocks (0x24/0x25/0x30..0x3F) and
        // velocity pitch/LPF cutoff sensitivity (0x40/0x41): no
        // implementation in Sgp2Engine (SGP2.OLD leaves these audio-inert);
        // keep the handlers explicit as no-ops.
        case 0x24: case 0x25:
        case 0x30: case 0x31: case 0x32: case 0x33:
        case 0x34: case 0x35: case 0x36: case 0x37:
        case 0x38: case 0x39: case 0x3A: case 0x3B:
        case 0x3C: case 0x3D: case 0x3E: case 0x3F:
        case 0x40: case 0x41:
            break;
        default: break;
    }
}

void Sgp2Engine::apply_registered_parameter(int channel) {
    const int ch = clamp_channel(channel);
    Part& p = parts_[static_cast<size_t>(ch)];
    const int msb = p.data_entry_msb;
    const int lsb = p.data_entry_lsb;
    if (p.rpn_msb >= 0 && p.rpn_lsb >= 0) {
        if (p.rpn_msb == 0 && p.rpn_lsb == 0) {
            // RPN 0/0 pitch-bend sensitivity uses Data Entry MSB as semitones.
            const int max_range = allow_extended_pitch_bend_ ? 127 : 24;
            p.bend_range_cents = clamp_int(msb, 0, max_range) * 100;
        } else if (p.rpn_msb == 0 && p.rpn_lsb == 1) {
            // RPN 0/1 fine tuning: 14-bit centered at 8192 = -100..+100 cents.
            const int raw = (msb << 7) | lsb;
            int cents = ((raw - 8192) * 100) / 8192;
            cents = clamp_int(cents, -100, 100);
            p.fine_tune_cents = cents;
        } else if (p.rpn_msb == 0 && p.rpn_lsb == 2) {
            // RPN 0/2 coarse tuning: MSB centered at 64; the extended config flag
            // raises the driver-compatible +/-24 semitone clamp to -64..+63.
            int coarse = msb - 64;
            if (allow_extended_pitch_bend_) {
                coarse = clamp_int(coarse, -64, 63);
            } else {
                coarse = clamp_int(coarse, -24, 24);
            }
            p.coarse_tune_semitones = coarse;
        } else if (p.rpn_msb == 0 && p.rpn_lsb == 3) {
            // RPN 00 03 Tuning Program Select: no tuning-program table exists
            // in Sgp2Engine; keep the handler explicit as a no-op.
        } else if (p.rpn_msb == 0 && p.rpn_lsb == 4) {
            // RPN 00 04 Tuning Bank Select: no tuning-bank implementation
            // exists in Sgp2Engine; keep the handler explicit as a no-op.
        } else if (p.rpn_msb == 0 && p.rpn_lsb == 5) {
            // RPN 00 05 Modulation Sensitivity: Sgp2Engine has no GM2
            // modulation-sensitivity parameter path; keep the handler
            // explicit as a no-op.
        }
    }
}

void Sgp2Engine::control_change(int channel, int cc, int value) {
    if (!ready_ || channel < 0 || channel >= kPartCount) {
        return;
    }
    const int ch = resolve_midi_part(channel);
    if (ch < 0) {
        return;
    }
    const int v = std::clamp(value, 0, 127);
    Part& p = parts_[static_cast<size_t>(ch)];
    if (p.xg_raw[0x33] == 0) return;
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
        (gm_mode_ || p.xg_raw[0x37] == 0)) {
        return;
    }
    if (cc >= 0 && cc < 96) {
        if (static_cast<uint8_t>(cc) == p.xg_raw[0x59]) {
            p.ac_value[0] = static_cast<uint8_t>(v);
        }
        if (static_cast<uint8_t>(cc) == p.xg_raw[0x60]) {
            p.ac_value[1] = static_cast<uint8_t>(v);
        }
    }
    switch (cc) {
        case 0:
            p.bank_msb = v;
            p.sysex_program_locked = false;
            p.bank_from_sysex = false;
            break;
        case 1:
            p.modulation = v;
            break;
        case 6:
            p.data_entry_msb = v;
            apply_registered_parameter(ch);
            apply_nrpn_parameter(ch);
            break;
        case 38:
            p.data_entry_lsb = v;
            // Reference CC38 LSB applies only to RPN fine/coarse tuning;
            // NRPN data entry is MSB-only (sub_10027A30).
            apply_registered_parameter(ch);
            break;
        case 96:
        case 97: {
            int data = (p.data_entry_msb << 7) | p.data_entry_lsb;
            data += (cc == 96) ? 1 : -1;
            data = clamp_int(data, 0, 0x3FFF);
            p.data_entry_msb = (data >> 7) & 0x7F;
            p.data_entry_lsb = data & 0x7F;
            apply_registered_parameter(ch);
            apply_nrpn_parameter(ch);
            break;
        }
        case 98:
            if (p.rpn_msb >= 0 || p.rpn_lsb >= 0) {
                p.rpn_msb = p.rpn_lsb = -1;
                p.nrpn_msb = p.nrpn_lsb = -1;
            }
            p.nrpn_lsb = v;
            break;
        case 99:
            if (p.rpn_msb >= 0 || p.rpn_lsb >= 0) {
                p.rpn_msb = p.rpn_lsb = -1;
                p.nrpn_msb = p.nrpn_lsb = -1;
            }
            p.nrpn_msb = v;
            break;
        case 100:
            if (p.nrpn_msb >= 0 || p.nrpn_lsb >= 0) {
                p.nrpn_msb = p.nrpn_lsb = -1;
                p.rpn_msb = p.rpn_lsb = -1;
            }
            p.rpn_lsb = v;
            break;
        case 101:
            if (p.nrpn_msb >= 0 || p.nrpn_lsb >= 0) {
                p.nrpn_msb = p.nrpn_lsb = -1;
                p.rpn_msb = p.rpn_lsb = -1;
            }
            p.rpn_msb = v;
            break;
        case 5:
            // SGP2 part+99 is the CC5 portamento time; sub_10016740 reads
            // speed = 127 - part[99].
            p.portamento_time = v;
            break;
        case 7:
            p.volume = v;
            apply_part_gains(ch);
            break;
        case 10:
            p.pan = v;
            apply_part_gains(ch);
            break;
        case 11:
            p.expression = v;
            apply_part_gains(ch);
            break;
        case 32:
            p.bank_lsb = v;
            p.sysex_program_locked = false;
            p.bank_from_sysex = false;
            break;
        case 65:
            // SGP2 sub_100267E0 stores a boolean threshold (>= 64).
            p.portamento = v >= 64;
            break;
        case 84:
            // SGP2 CC84 resets the portamento source; the next Note On jumps
            // to its target pitch instead of gliding (probe-verified).
            p.portamento_source_note = -1;
            break;
        case 64:
            p.sustain = v >= 64;
            if (!p.sustain) {
                for (auto& voice : voices_) {
                    if (voice.active && voice.channel == ch && voice.sustained) {
                        voice.sustained = false;
                        if (!voice.sostenuto_held) {
                            release_voice(voice);
                        }
                    }
                }
            }
            break;
        case 66:
            p.sostenuto = v >= 64;
            if (p.sostenuto) {
                for (auto& voice : voices_) {
                    if (voice.active && voice.channel == ch &&
                        !voice.releasing && !voice.eg_releasing &&
                        !voice.sustained && !voice.sostenuto_held) {
                        voice.sostenuto_captured = true;
                    }
                }
            } else {
                for (auto& voice : voices_) {
                    if (!voice.active || voice.channel != ch) {
                        continue;
                    }
                    voice.sostenuto_captured = false;
                    if (voice.sostenuto_held) {
                        voice.sostenuto_held = false;
                        if (!voice.sustained) {
                            release_voice(voice);
                        }
                    }
                }
            }
            break;
        case 67:
            // SGP2 soft pedal mirrors the original driver's filter-velocity
            // shift (sub_35F74): notes started with the pedal down use the
            // shifted velocity curve; held notes are not retroactively
            // retimbred (probe-verified original/VST behavior).
            p.soft_pedal = v >= 64;
            break;
        case 71:
            p.filter_resonance = v;
            break;
        case 76:
            p.vibrato_rate = v;
            break;
        case 77:
            p.vibrato_depth = v;
            break;
        case 78:
            p.vibrato_delay = v;
            break;
        case 74:
            p.filter_cutoff = v;
            refresh_active_filter_cutoff(ch);
            break;
        case 72:
            p.release_time = v;
            refresh_part_amp_rates(ch);
            break;
        case 73:
            p.attack_time = v;
            refresh_part_amp_rates(ch);
            break;
        case 75:
            p.decay_time = v;
            refresh_part_amp_rates(ch);
            break;
        case 91:
            p.reverb_send = v;
            break;
        case 93:
            p.chorus_send = v;
            break;
        case 94:
            // S-YXG2006LE has no variation chain; CC94 (celeste / GS SC-88
            // delay) is an explicit no-op in SGP2.OLD and Sgp2Engine.
            break;
        case 120:
            all_sound_off_part(ch);
            break;
        case 121:
            reset_controllers_part(ch);
            apply_part_gains(ch);
            break;
        case 123:
        case 124:
        case 125:
            all_notes_off_part(ch);
            break;
        case 126:
            // Mono Mode: the presence of CC126 enables mono mode for any
            // value 0..127 (the synth ignores the controller value).
            // SGP2 sub_10026160 invokes the part's hard-stop method (+12,
            // the CC120 All Sound Off path), not the CC123 release path.
            p.mono_mode = true;
            all_sound_off_part(ch);
            break;
        case 127:
            // Poly Mode: the presence of CC127 restores poly mode for any
            // value 0..127 (the synth ignores the controller value).
            p.mono_mode = false;
            all_sound_off_part(ch);
            break;
        default:
            break;
    }
}

void Sgp2Engine::pitch_bend(int channel, int lsb, int msb) {
    if (!ready_ || channel < 0 || channel >= kPartCount) {
        return;
    }
    const int ch = resolve_midi_part(channel);
    if (ch < 0) {
        return;
    }
    Part& p = parts_[static_cast<size_t>(ch)];
    if (p.xg_raw[0x30] == 0) return;
    p.bend = ((msb & 0x7F) << 7) | (lsb & 0x7F);
}

void Sgp2Engine::channel_pressure(int channel, int value) {
    if (!ready_ || channel < 0 || channel >= kPartCount) {
        return;
    }
    const int ch = resolve_midi_part(channel);
    if (ch < 0) return;
    Part& p = parts_[static_cast<size_t>(ch)];
    if (p.xg_raw[0x31] == 0) return;
    p.channel_pressure = std::clamp(value, 0, 127);
}

void Sgp2Engine::poly_aftertouch(int channel, int note, int value) {
    if (!ready_ || channel < 0 || channel >= kPartCount ||
        note < 0 || note >= 128) {
        return;
    }
    const int ch = resolve_midi_part(channel);
    if (ch < 0) return;
    Part& p = parts_[static_cast<size_t>(ch)];
    if (p.xg_raw[0x34] == 0) return;
    p.poly_pressure[static_cast<size_t>(note)] =
        static_cast<uint8_t>(std::clamp(value, 0, 127));
}

void Sgp2Engine::apply_xg_parameter(uint32_t address, const uint8_t* data,
                                    size_t len) {
    if (data == nullptr || len == 0) return;
    const uint8_t hi = static_cast<uint8_t>((address >> 16) & 0x7Fu);
    const uint8_t mid = static_cast<uint8_t>((address >> 8) & 0x7Fu);
    const uint8_t lo = static_cast<uint8_t>(address & 0x7Fu);

    if (hi == 0x00 && mid == 0x00) {
        switch (lo) {
            case 0x00:
                if (len >= 4) {
                    const int d1 = clamp_int(static_cast<int>(data[1] & 0x7Fu), 0, 7);
                    const int d2 = clamp_int(static_cast<int>(data[2] & 0x7Fu), 0, 15);
                    const int d3 = clamp_int(static_cast<int>(data[3] & 0x7Fu), 0, 15);
                    const int raw = ((d1 << 8) | (d2 << 4) | d3) - 0x400;
                    master_tune_cents_ = clamp_int(raw / 10, -102, 102);
                }
                break;
            case 0x04:
                master_volume_ = clamp_int(static_cast<int>(data[0] & 0x7Fu), 0, 127);
                break;
            case 0x05:
                master_attenuation_ =
                    static_cast<uint8_t>(clamp_int(static_cast<int>(data[0] & 0x7Fu), 0, 127));
                master_attenuation_level_ =
                    sysex_tables::kMasterAttenuation[127 - master_attenuation_];
                break;
            case 0x06:
                transpose_semitones_ = clamp_int(
                    static_cast<int>(data[0] & 0x7Fu) - 64, -24, 24);
                break;
            case 0x7D: {
                const int table = static_cast<int>(data[0] & 0x7Fu);
                if (table < 8) {
                    gs_drum_setup_[static_cast<size_t>(table)].fill(
                        GsDrumOverride{});
                }
                break;
            }
            case 0x7E:
            case 0x7F:
                reset_voice_allocator();
                gs_mode_ = false;
                gm_mode_ = false;
                reset_master_state();
                for (auto& table : gs_drum_setup_) {
                    table.fill(GsDrumOverride{});
                }
                reset_all_parts();
                reset_effect1_parameters();
                effect_.reset_audio_state();
                effect_sample_pos_ = 0;
                break;
            default: break;
        }
        return;
    }

    if (hi == 0x02 && mid == 0x01) {
        for (size_t i = 0, off = static_cast<size_t>(lo);
             i < len && off < effect1_params_.size(); ++i, ++off) {
            effect_.write_xg_byte(static_cast<int>(off), data[i] & 0x7Fu,
                                  effect1_params_.data());
        }
        return;
    }

    if (hi == 0x08) {
        const int channel = static_cast<int>(mid & 0x0Fu);
        Part& p = parts_[static_cast<size_t>(channel)];
        size_t pos = 0;
        while (pos < len) {
            const int low = static_cast<int>(lo) + static_cast<int>(pos);
            const int value = static_cast<int>(data[pos] & 0x7Fu);
            if (low >= 0 && low < static_cast<int>(p.xg_raw.size())) {
                p.xg_raw[static_cast<size_t>(low)] = static_cast<uint8_t>(value);
            }
            if (low >= 0x30 && low <= 0x40) {
                p.xg_raw[static_cast<size_t>(low)] =
                    static_cast<uint8_t>(value ? 1 : 0);
            }
            switch (low) {
                case 0x00: {
                    // XG spec Table 3-7 lists 08 nn 00 as 00H-20H (0-32),
                    // but the observed original driver parser clamps to 0-64
                    // (33 and 64 stored unchanged, 65+ -> 64). Mirror driver.
                    const int requested = clamp_int(value, 0, 64);
                    int total = requested;
                    for (size_t other = 0; other < parts_.size(); ++other) {
                        if (static_cast<int>(other) != channel) {
                            total += parts_[other].element_reserve;
                        }
                    }
                    if (total <= 512) p.element_reserve = requested;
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
                    p.program = value;
                    p.sysex_program_locked = true;
                    p.bank_from_sysex = true;
                    commit_part_patch(p, p.bank_msb, p.bank_lsb, value);
                    break;
                case 0x04: p.rcv_channel = static_cast<uint8_t>(value >= 0x40 ? 127 : value); break;
                case 0x05:
                    p.mono_mode = (value == 0);
                    reset_mono_state(p);
                    break;
                case 0x06: {
                    int assign = clamp_int(value, 0, 2);
                    if (assign == 2 && p.gs_part_mode == 0) assign = 1;
                    p.assign_mode = assign;
                    break;
                }
                case 0x07: {
                    int mode = value;
                    if (!gs_mode_) {
                        if (mode >= 10) mode = 1;
                    } else if (mode == 1) {
                        mode = 2;
                    }
                    p.gs_part_mode = clamp_int(mode, 0, 9);
                    break;
                }
                case 0x08:
                    p.note_shift = clamp_int(value, 40, 88) - 64;
                    break;
                case 0x09:
                    if (pos + 1 < len) {
                        const int b1 = clamp_int(value, 0, 15);
                        const int b2 = clamp_int(
                            static_cast<int>(data[pos + 1] & 0x7Fu), 0, 15);
                        p.xg_raw[0x09] = static_cast<uint8_t>(b1);
                        p.xg_raw[0x0A] = static_cast<uint8_t>(b2);
                        const int raw = (b1 << 4) | b2;
                        const double ratio =
                            1.0 + (static_cast<double>(raw - 0x80) / 10.0) / 220.0;
                        p.detune_cents = static_cast<int>(
                            std::llround(1200.0 * std::log2(ratio)));
                        ++pos;
                    }
                    break;
                case 0x0B: p.volume = value; apply_part_gains(channel); break;
                case 0x0C: p.velocity_sense_depth = value; break;
                case 0x0D: p.velocity_sense_offset = value; break;
                case 0x0E: p.pan = value; apply_part_gains(channel); break;
                case 0x0F: p.note_limit_low = value; break;
                case 0x10: p.note_limit_high = value; break;
                case 0x11: p.dry_level = value; break;
                case 0x12: p.chorus_send = value; break;
                case 0x13: p.reverb_send = value; break;
                case 0x14: p.variation_send = value; break;
                case 0x15: p.vibrato_rate = value; break;
                case 0x16:
                    p.vibrato_depth = clamp_int((value - 64) * 2, 0, 127);
                    break;
                case 0x17: p.vibrato_delay = value; break;
                case 0x18:
                    p.filter_cutoff = value;
                    refresh_active_filter_cutoff(channel);
                    break;
                case 0x19: p.filter_resonance = value; break;
                case 0x1A:
                    p.attack_time = value;
                    refresh_part_amp_rates(channel);
                    break;
                case 0x1B:
                    p.decay_time = value;
                    refresh_part_amp_rates(channel);
                    break;
                case 0x1C:
                    p.release_time = value;
                    refresh_part_amp_rates(channel);
                    break;
                case 0x23:
                    p.bend_range_cents =
                        clamp_int(value - 64, 0,
                                  allow_extended_pitch_bend_ ? 127 : 24) * 100;
                    break;
                case 0x30: case 0x31: case 0x32: case 0x33:
                case 0x34: case 0x35: case 0x36: case 0x37:
                case 0x38: case 0x39: case 0x3A: case 0x3B:
                case 0x3C: case 0x3D: case 0x3E: case 0x3F:
                case 0x40:
                    break;
                case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46:
                case 0x47: case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C:
                    p.scale_tuning[static_cast<size_t>(low - 0x41)] =
                        clamp_int(value - 64, -64, 63);
                    break;
                case 0x59:
                    p.xg_raw[0x59] = static_cast<uint8_t>(clamp_int(value, 0, 0x5F));
                    break;
                case 0x60:
                    p.xg_raw[0x60] = static_cast<uint8_t>(clamp_int(value, 0, 0x5F));
                    break;
                case 0x67: p.portamento = (value != 0); break;
                case 0x68: p.portamento_time = value; break;
                case 0x6D: p.velocity_limit_low = clamp_int(value, 1, 127); break;
                case 0x6E: p.velocity_limit_high = value; break;
                default: break;
            }
            ++pos;
        }
        return;
    }

    if (hi >= 0x30 && hi <= 0x37) {
        const int table = static_cast<int>(hi & 0x07u);
        const int note = static_cast<int>(mid & 0x7Fu);
        if (note < 13 || note > 91) return;
        GsDrumOverride& d =
            gs_drum_setup_[static_cast<size_t>(table)][static_cast<size_t>(note)];
        const int value = static_cast<int>(data[0] & 0x7Fu);
        switch (lo) {
            case 0x00:
                d.pitch_set = true;
                d.pitch_coarse = value;
                break;
            case 0x01:
                d.pitch_fine_set = true;
                d.pitch_fine = value;
                break;
            case 0x02: d.level_set = true; d.level = value; break;
            case 0x03: d.alt_group_set = true; d.alt_group = value; break;
            case 0x04: d.pan_set = true; d.pan = value; break;
            case 0x05: d.reverb_set = true; d.reverb_send = value; break;
            case 0x06: d.chorus_set = true; d.chorus_send = value; break;
            case 0x07: d.variation_set = true; d.variation_send = value; break;
            case 0x08: d.key_assign_set = true; d.key_assign = value ? 1 : 0; break;
            case 0x09: d.rcv_note_off_set = true; d.rcv_note_off = value != 0; break;
            case 0x0A: d.rcv_note_on_set = true; d.rcv_note_on = value != 0; break;
            case 0x0B: d.cutoff_set = true; d.cutoff = value; break;
            case 0x0C: d.resonance_set = true; d.resonance = value; break;
            case 0x0D: d.attack_set = true; d.attack = value; break;
            case 0x0E: d.decay_set = true; d.decay = value; break;
            case 0x0F: d.decay2_set = true; d.decay2 = value; break;
            default: break;
        }
        return;
    }
}

void Sgp2Engine::apply_gs_parameter(uint32_t address, const uint8_t* data,
                                    size_t len) {
    if (data == nullptr || len == 0) return;
    const uint8_t hi = static_cast<uint8_t>((address >> 16) & 0x7Fu);
    const uint8_t mid = static_cast<uint8_t>((address >> 8) & 0x7Fu);
    const uint8_t lo = static_cast<uint8_t>(address & 0x7Fu);
    static constexpr uint8_t kGsPartToChannel[16] = {
        9, 0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 12, 13, 14, 15};

    if (hi == 0x00 && mid == 0x00 && lo == 0x7F) {
        // 88 Single Module Mode (payload 0) is classified as legacy GS Reset;
        // 88 Double Module Mode (payload 1) is ignored by SGP2.OLD's parser
        // (it requires length 11 and has no 16-part x2 module split).
        return;
    }
    if (hi == 0x40 && mid == 0x00) {
        switch (lo) {
            case 0x00:
                if (len >= 4) {
                    const int d1 = clamp_int(static_cast<int>(data[1] & 0x7Fu), 0, 7);
                    const int d2 = clamp_int(static_cast<int>(data[2] & 0x7Fu), 0, 15);
                    const int d3 = clamp_int(static_cast<int>(data[3] & 0x7Fu), 0, 15);
                    const int raw = ((d1 << 8) | (d2 << 4) | d3) - 0x400;
                    master_tune_cents_ = clamp_int(raw / 10, -102, 102);
                }
                return;
            case 0x04:
                master_volume_ = clamp_int(static_cast<int>(data[0] & 0x7Fu), 0, 127);
                return;
            case 0x05:
                transpose_semitones_ = clamp_int(
                    clamp_int(static_cast<int>(data[0] & 0x7Fu), 40, 88) - 64,
                    -24, 24);
                return;
            case 0x06: return;
            case 0x7F:
                // Exit GS Mode (40 00 7F 7F) is not handled by SGP2.OLD
                // (its GS-reset branch requires data byte 0); explicit no-op.
                return;
            default: return;
        }
    }

    if (hi == 0x40 && mid == 0x01) {
        if (lo >= 0x10 && lo <= 0x1F) {
            int values[16];
            for (int i = 0; i < 16; ++i) {
                values[i] = parts_[kGsPartToChannel[i]].element_reserve;
            }
            int sum = 0;
            for (int i = 0; i < 16; ++i) {
                const size_t input = static_cast<size_t>((lo - 0x10) + i);
                if (input < len) {
                    values[i] = clamp_int(static_cast<int>(data[input] & 0x7Fu), 0, 64);
                }
                sum += values[i];
            }
            if (sum <= 512) {
                for (int i = 0; i < 16; ++i) {
                    parts_[kGsPartToChannel[i]].element_reserve = values[i];
                }
            }
            return;
        }
        const int value = static_cast<int>(data[0] & 0x7Fu);
        auto write_eff = [&](int offset, uint8_t v) {
            effect_.write_xg_byte(offset, v, effect1_params_.data());
        };
        auto gs_reverb_type = [](int idx) -> uint8_t {
            static constexpr uint8_t kMsb[8] = {2, 2, 2, 1, 1, 4, 0, 0};
            return kMsb[idx < 8 ? idx : 7];
        };
        auto gs_reverb_lsb = [](int idx) -> uint8_t {
            static constexpr uint8_t kLsb[8] = {0, 1, 2, 0, 1, 0, 0, 0};
            return kLsb[idx < 8 ? idx : 7];
        };
        switch (lo) {
            case 0x30: {
                const int idx = value < 8 ? value : 7;
                write_eff(0, gs_reverb_type(idx));
                write_eff(1, gs_reverb_lsb(idx));
                for (int i = 0; i < 10; ++i) {
                    write_eff(2 + i, sysex_tables::kGsReverbMacroParams[idx][i]);
                }
                for (int i = 0; i < 6; ++i) {
                    write_eff(16 + i, sysex_tables::kGsReverbMacroParams[idx][10 + i]);
                }
                break;
            }
            case 0x31: {
                const int idx = value < 8 ? value : 7;
                write_eff(0, gs_reverb_type(idx));
                write_eff(1, gs_reverb_lsb(idx));
                for (int i = 0; i < 10; ++i) {
                    write_eff(2 + i, sysex_tables::kGsReverbCharacterParams[idx][i]);
                }
                for (int i = 0; i < 6; ++i) {
                    write_eff(16 + i, sysex_tables::kGsReverbCharacterParams[idx][10 + i]);
                }
                break;
            }
            case 0x32:
                write_eff(6, sysex_tables::kGsReverbPreLpfMap[value < 8 ? value : 7]);
                break;
            case 0x33: write_eff(12, static_cast<uint8_t>(value)); break;
            case 0x34:
                write_eff(2, sysex_tables::kGsReverbTimeMap[value & 0x7F]);
                break;
            case 0x35: break;
            case 0x36: case 0x37: break;
            case 0x38: {
                const int idx = value < 8 ? value : 7;
                write_eff(32, 0x41);
                write_eff(33, 0);
                for (int i = 0; i < 4; ++i) {
                    write_eff(34 + i, sysex_tables::kGsChorusMacroParams[idx][i]);
                }
                break;
            }
            case 0x39: break;
            case 0x3A: write_eff(44, static_cast<uint8_t>(value)); break;
            case 0x3B:
                write_eff(36, static_cast<uint8_t>(64 + (value >> 1)));
                break;
            case 0x3C: write_eff(37, static_cast<uint8_t>(value)); break;
            case 0x3D:
                write_eff(34, static_cast<uint8_t>(
                                  std::min(127, value * 8 / 3)));
                break;
            case 0x3E:
                write_eff(35, static_cast<uint8_t>(
                                  std::min(127, value * 4 / 3)));
                break;
            case 0x3F: write_eff(46, static_cast<uint8_t>(value)); break;
            default: break;
        }
        return;
    }

    if (hi == 0x41) {
        const int map = (mid >> 4) & 0x01;
        const int param = mid & 0x0F;
        const int note = lo;
        if (param >= 1 && param <= 8 && note >= 25 && note <= 88) {
            GsDrumOverride& d =
                gs_drum_setup_[static_cast<size_t>(map)][static_cast<size_t>(note)];
            const int value = static_cast<int>(data[0] & 0x7Fu);
            switch (param) {
                case 1:
                    d.pitch_set = true;
                    // GS 0x41 pitch is centered at 60; the internal drum
                    // entry field is centered at 64 (sub_10015000).
                    d.pitch_coarse = value + 4;
                    break;
                case 2: d.level_set = true; d.level = value; break;
                case 3: d.alt_group_set = true; d.alt_group = value; break;
                case 4: d.pan_set = true; d.pan = value; break;
                case 5: d.reverb_set = true; d.reverb_send = value; break;
                case 6: d.chorus_set = true; d.chorus_send = value; break;
                case 7: d.rcv_note_off_set = true; d.rcv_note_off = value != 0; break;
                case 8: d.rcv_note_on_set = true; d.rcv_note_on = value != 0; break;
                default: break;
            }
        }
        return;
    }

    if (hi == 0x40 && (mid & 0xF0u) == 0x10u) {
        const int channel = kGsPartToChannel[mid & 0x0Fu];
        Part& p = parts_[static_cast<size_t>(channel)];
        if (lo == 0x00) {
            if (len >= 2) {
                const int bank = static_cast<int>(data[0] & 0x7Fu);
                const int program = static_cast<int>(data[1] & 0x7Fu);
                p.bank_msb = bank;
                p.bank_lsb = 0;
                p.program = program;
                p.sysex_program_locked = true;
                p.bank_from_sysex = true;
                commit_part_patch(p, bank, 0, program);
            }
            return;
        }
        if (lo == 0x01) return;
        if (lo == 0x17) {
            if (len >= 2) {
                const int b1 = clamp_int(static_cast<int>(data[0] & 0x7Fu), 0, 15);
                const int b2 = clamp_int(static_cast<int>(data[1] & 0x7Fu), 0, 15);
                p.xg_raw[0x09] = static_cast<uint8_t>(b1);
                p.xg_raw[0x0A] = static_cast<uint8_t>(b2);
                const int raw = (b1 << 4) | b2;
                const double ratio =
                    1.0 + (static_cast<double>(raw - 0x80) / 10.0) / 220.0;
                p.detune_cents = static_cast<int>(
                    std::llround(1200.0 * std::log2(ratio)));
            }
            return;
        }
        if (lo == 0x18) return;
        const int value = static_cast<int>(data[0] & 0x7Fu);
        switch (lo) {
            case 0x02: p.rcv_channel = static_cast<uint8_t>(value >= 0x40 ? 127 : value); break;
            case 0x03: case 0x04: case 0x05: case 0x06: case 0x07:
            case 0x08: case 0x09: case 0x0A: case 0x0B: case 0x0C:
            case 0x0D: case 0x0E: case 0x0F: case 0x10: case 0x11:
            case 0x12:
                p.xg_raw[static_cast<size_t>(0x30 + (lo - 0x03))] =
                    static_cast<uint8_t>(value ? 1 : 0);
                break;
            case 0x13: p.mono_mode = (value == 0); reset_mono_state(p); break;
            case 0x14: {
                int assign = clamp_int(value, 0, 2);
                if (assign == 2) assign = 1;
                p.assign_mode = assign;
                break;
            }
            case 0x15: {
                int mode = 0;
                if (value == 1) mode = 2;
                else if (value == 2) mode = 3;
                else if (value >= 3) mode = 2;
                p.gs_part_mode = mode;
                break;
            }
            case 0x16: p.note_shift = clamp_int(value, 40, 88) - 64; break;
            case 0x19: p.volume = value; apply_part_gains(channel); break;
            case 0x1A: p.velocity_sense_depth = value; break;
            case 0x1B: p.velocity_sense_offset = value; break;
            case 0x1C: p.pan = value; apply_part_gains(channel); break;
            case 0x1D: p.note_limit_low = value; break;
            case 0x1E: p.note_limit_high = value; break;
            case 0x1F:
                p.xg_raw[0x59] = static_cast<uint8_t>(clamp_int(value, 0, 0x5F));
                break;
            case 0x20:
                p.xg_raw[0x60] = static_cast<uint8_t>(clamp_int(value, 0, 0x5F));
                break;
            case 0x21: p.chorus_send = value; break;
            case 0x22: p.reverb_send = value; break;
            case 0x23: p.xg_raw[0x40] = static_cast<uint8_t>(value ? 1 : 0); break;
            case 0x30: p.vibrato_rate = value; break;
            case 0x31:
                p.vibrato_depth = clamp_int((value - 64) * 2, 0, 127);
                break;
            case 0x32:
                p.filter_cutoff = value;
                refresh_active_filter_cutoff(channel);
                break;
            case 0x33: p.filter_resonance = value; break;
            case 0x34:
                p.attack_time = value;
                refresh_part_amp_rates(channel);
                break;
            case 0x35:
                p.decay_time = value;
                refresh_part_amp_rates(channel);
                break;
            case 0x36:
                p.release_time = value;
                refresh_part_amp_rates(channel);
                break;
            case 0x37: p.vibrato_delay = value; break;
            case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45:
            case 0x46: case 0x47: case 0x48: case 0x49: case 0x4A: case 0x4B:
                if (gs_mode_) {
                    p.scale_tuning[static_cast<size_t>(lo - 0x40)] =
                        clamp_int(value - 64, -64, 63);
                }
                break;
            default: break;
        }
        return;
    }

    if (hi == 0x40 && (mid & 0xF0u) == 0x20u) {
        const int channel = kGsPartToChannel[mid & 0x0Fu];
        Part& p = parts_[static_cast<size_t>(channel)];
        const int value = static_cast<int>(data[0] & 0x7Fu);
        switch (lo) {
            case 0x00:
                p.xg_raw[0x1D] = static_cast<uint8_t>(
                    clamp_int(value, 40, 88));
                break;
            case 0x01: p.xg_raw[0x1E] = static_cast<uint8_t>(value); break;
            case 0x02: p.xg_raw[0x1F] = static_cast<uint8_t>(value); break;
            case 0x04: p.xg_raw[0x20] = static_cast<uint8_t>(value); break;
            case 0x05: p.xg_raw[0x21] = static_cast<uint8_t>(value); break;
            case 0x06: p.xg_raw[0x22] = static_cast<uint8_t>(value); break;
            case 0x10:
                p.bend_range_cents =
                    clamp_int(value - 64, 0,
                              allow_extended_pitch_bend_ ? 127 : 24) * 100;
                p.xg_raw[0x23] = static_cast<uint8_t>(value);
                break;
            case 0x11: p.xg_raw[0x24] = static_cast<uint8_t>(value); break;
            case 0x12: p.xg_raw[0x25] = static_cast<uint8_t>(value); break;
            case 0x14: p.xg_raw[0x26] = static_cast<uint8_t>(value); break;
            case 0x15: p.xg_raw[0x27] = static_cast<uint8_t>(value); break;
            case 0x16: p.xg_raw[0x28] = static_cast<uint8_t>(value); break;
            case 0x20: p.xg_raw[0x4D] = static_cast<uint8_t>(value); break;
            case 0x21: p.xg_raw[0x4E] = static_cast<uint8_t>(value); break;
            case 0x22: p.xg_raw[0x4F] = static_cast<uint8_t>(value); break;
            case 0x24: p.xg_raw[0x50] = static_cast<uint8_t>(value); break;
            case 0x25: p.xg_raw[0x51] = static_cast<uint8_t>(value); break;
            case 0x26: p.xg_raw[0x52] = static_cast<uint8_t>(value); break;
            case 0x30: p.xg_raw[0x53] = static_cast<uint8_t>(value); break;
            case 0x31: p.xg_raw[0x54] = static_cast<uint8_t>(value); break;
            case 0x32: p.xg_raw[0x55] = static_cast<uint8_t>(value); break;
            case 0x34: p.xg_raw[0x56] = static_cast<uint8_t>(value); break;
            case 0x35: p.xg_raw[0x57] = static_cast<uint8_t>(value); break;
            case 0x36: p.xg_raw[0x58] = static_cast<uint8_t>(value); break;
            case 0x40: p.xg_raw[0x5A] = static_cast<uint8_t>(value); break;
            case 0x41: p.xg_raw[0x5B] = static_cast<uint8_t>(value); break;
            case 0x42: p.xg_raw[0x5C] = static_cast<uint8_t>(value); break;
            case 0x44: p.xg_raw[0x5D] = static_cast<uint8_t>(value); break;
            case 0x45: p.xg_raw[0x5E] = static_cast<uint8_t>(value); break;
            case 0x46: p.xg_raw[0x5F] = static_cast<uint8_t>(value); break;
            case 0x50: p.xg_raw[0x61] = static_cast<uint8_t>(value); break;
            case 0x51: p.xg_raw[0x62] = static_cast<uint8_t>(value); break;
            case 0x52: p.xg_raw[0x63] = static_cast<uint8_t>(value); break;
            case 0x54: p.xg_raw[0x64] = static_cast<uint8_t>(value); break;
            case 0x55: p.xg_raw[0x65] = static_cast<uint8_t>(value); break;
            case 0x56: p.xg_raw[0x66] = static_cast<uint8_t>(value); break;
            default: break;
        }
    }
}

void Sgp2Engine::apply_universal_realtime09(uint8_t sub_id,
                                            const uint8_t* data,
                                            size_t len) {
    if (data == nullptr) return;
    if (sub_id == 0x02) {
        // SGP2.OLD's real-time 0x7F dispatch table (0x10057B20) only has
        // 09/01 and 09/03; the poly-pressure destination form 09/02 is not
        // handled and remains an explicit no-op.
        return;
    }
    if (sub_id == 0x01) {
        if (len < 1) return;
        const int channel = static_cast<int>(data[0] & 0x0F);
        Part& p = parts_[static_cast<size_t>(channel)];
        // Reference sub_10007240 resets all six destination depths to
        // defaults, then scans pp/rr pairs per destination (first match wins;
        // trailing pairs and unknown pp are ignored).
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
                        clamp_int(value, 40, 88));
                    break;
                case 1: p.xg_raw[0x4E] = static_cast<uint8_t>(value); break;
                case 2: p.xg_raw[0x4F] = static_cast<uint8_t>(value); break;
                case 3: p.xg_raw[0x50] = static_cast<uint8_t>(value); break;
                case 4:
                    p.xg_raw[0x51] =
                        static_cast<uint8_t>(value >> 1);
                    break;
                case 5:
                    p.xg_raw[0x52] = static_cast<uint8_t>(
                        2 * kSgp2ControllerScale[value]);
                    break;
                default: break;
            }
        }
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
        Part& p = parts_[static_cast<size_t>(channel)];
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
                        clamp_int(value, 40, 88));
                    break;
                case 1: p.xg_raw[0x62] = static_cast<uint8_t>(value); break;
                case 2: p.xg_raw[0x63] = static_cast<uint8_t>(value); break;
                case 3: p.xg_raw[0x64] = static_cast<uint8_t>(value); break;
                case 4:
                    p.xg_raw[0x65] =
                        static_cast<uint8_t>(value >> 1);
                    break;
                case 5:
                    p.xg_raw[0x66] = static_cast<uint8_t>(
                        2 * kSgp2ControllerScale[value]);
                    break;
                default: break;
            }
        }
    }
}

void Sgp2Engine::apply_universal_realtime0a(const uint8_t* data, size_t len) {
    if (data == nullptr || len < 2) return;
    const int channel = static_cast<int>(data[0] & 0x0F);
    const int note = static_cast<int>(data[1] & 0x7F);
    if (note < 13 || note > 91) return;
    Part& p = parts_[static_cast<size_t>(channel)];
    if (p.gs_part_mode <= 1) return;
    const int table = clamp_int(p.gs_part_mode - 2, 0, 7);
    GsDrumOverride& d =
        gs_drum_setup_[static_cast<size_t>(table)][static_cast<size_t>(note)];
    // Reference sub_10007430 processes every cc/vv pair after the
    // channel+note header; SGP2.OLD supports only selectors 7/10/91/93 and
    // ignores the remaining selectors as explicit no-ops.
    for (size_t off = 2; off + 1 < len; off += 2) {
        const int selector = static_cast<int>(data[off] & 0x7F);
        const int value = static_cast<int>(data[off + 1] & 0x7F);
        switch (selector) {
            case 7: d.level_set = true; d.level = value; break;
            case 10: d.pan_set = true; d.pan = value == 0 ? 1 : value; break;
            case 91: d.reverb_set = true; d.reverb_send = value; break;
            case 93: d.chorus_set = true; d.chorus_send = value; break;
            default:
                // No SGP2.OLD handler for other Key-Based Instrument
                // Controller selectors; leave as explicit no-op.
                break;
        }
    }
}

void Sgp2Engine::apply_global_parameter_control(const uint8_t* data,
                                                size_t len) {
    if (data == nullptr || len < 7) return;
    if (data[0] != 0x01 || data[1] != 0x01 || data[2] != 0x01) return;
    const int mode = (static_cast<int>(data[3] & 0x7F) << 8) |
                     static_cast<int>(data[4] & 0x7F);
    const int selector = static_cast<int>(data[5] & 0x7F);
    const int value = static_cast<int>(data[6] & 0x7F);
    auto write_eff = [&](int offset, uint8_t v) {
        effect_.write_xg_byte(offset, v, effect1_params_.data());
    };
    if (mode == 0x0101) {
        if (selector == 0) {
            int idx = value;
            if (idx >= 9 || (idx >= 5 && idx <= 7)) idx = 4;
            write_eff(0, sysex_tables::kGpcReverbTypePairs[2 * idx]);
            write_eff(1, sysex_tables::kGpcReverbTypePairs[2 * idx + 1]);
        } else if (selector == 1) {
            write_eff(2, sysex_tables::kGpcReverbTimeTable[value]);
        }
    } else if (mode == 0x0102) {
        switch (selector) {
            case 0: {
                int idx = value >= 6 ? 2 : value;
                write_eff(32, sysex_tables::kGpcChorusTypePairs[2 * idx]);
                write_eff(33, sysex_tables::kGpcChorusTypePairs[2 * idx + 1]);
                write_eff(46, 0);
                break;
            }
            case 1: write_eff(34, sysex_tables::kGpcChorusParam0Table[value]); break;
            case 2:
                write_eff(35, effect1_params_[32] == 0x41
                                  ? sysex_tables::kGpcChorusParam1A[value]
                                  : sysex_tables::kGpcChorusParam1B[value]);
                break;
            case 3:
                write_eff(36, effect1_params_[32] == 0x41
                                  ? sysex_tables::kGpcChorusParam2A[value]
                                  : sysex_tables::kGpcChorusParam2B[value]);
                break;
            case 4: write_eff(46, static_cast<uint8_t>(value)); break;
            default: break;
        }
    }
}

void Sgp2Engine::apply_midi_tuning_scale(const uint8_t* data, size_t len) {
    if (data == nullptr || len < 15) return;
    const uint32_t mask =
        (static_cast<uint32_t>(data[0] & 0x03) << 14) |
        (static_cast<uint32_t>(data[1] & 0x7F) << 7) |
        static_cast<uint32_t>(data[2] & 0x7F);
    for (int channel = 0; channel < kPartCount; ++channel) {
        if ((mask & (1u << channel)) == 0) continue;
        Part& p = parts_[static_cast<size_t>(channel)];
        for (int i = 0; i < 12; ++i) {
            p.scale_tuning[static_cast<size_t>(i)] =
                clamp_int(static_cast<int>(data[3 + i] & 0x7F) - 64,
                          -64, 63);
        }
    }
}

void Sgp2Engine::sysex(const std::vector<uint8_t>& bytes) {
    if (!ready_ || bytes.size() < 3 || bytes[0] != 0xF0) return;
    const SysExInfo info = classify_sysex(bytes);
    auto reset_common = [&]() {
        reset_voice_allocator();
        reset_master_state();
        for (auto& table : gs_drum_setup_) {
            table.fill(GsDrumOverride{});
        }
        reset_all_parts();
        reset_effect1_parameters();
        effect_.reset_audio_state();
        effect_sample_pos_ = 0;
    };
    switch (info.kind) {
        case SysExKind::GmReset:
            gs_mode_ = false;
            gm_mode_ = true;
            reset_common();
            for (auto& p : parts_) {
                p.xg_raw[0x40] = 0;
                p.xg_raw[0x37] = 0;
            }
            break;
        case SysExKind::GmOff:
            gs_mode_ = false;
            gm_mode_ = false;
            reset_common();
            break;
        case SysExKind::Gm2Reset:
            // SGP2.OLD reset type 2 (sub_10018970/sub_10026910) selects bank
            // 121 melodic / 120 drum and does not retain a persistent GM2
            // mode flag; bank select and NRPN receive remain enabled.
            gs_mode_ = false;
            gm_mode_ = false;
            reset_common();
            for (int ch = 0; ch < kPartCount; ++ch) {
                Part& p = parts_[static_cast<size_t>(ch)];
                p.bank_msb = p.bank_lsb = 0;
                p.program = 0;
                if (p.channel == 9) {
                    commit_part_patch(p, 120, 0, 0);
                } else {
                    commit_part_patch(p, 121, 0, 0);
                }
            }
            break;
        case SysExKind::Tg300bOn:
        case SysExKind::GsReset:
            gs_mode_ = true;
            gm_mode_ = false;
            reset_common();
            if (parts_.size() > 9) {
                parts_[9].gs_part_mode = 2;
                parts_[9].assign_mode = 0;
                commit_part_patch(parts_[9], 120, 0, 0);
            }
            break;
        case SysExKind::XgReset:
            gs_mode_ = false;
            gm_mode_ = false;
            reset_common();
            commit_part_patch(parts_[9], 0x7F, 0, 0);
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
            if (!info.has_address || info.payload.empty()) break;
            if (info.model_id == 0x4B) break;
            const uint32_t base = info.address;
            const uint8_t hi = static_cast<uint8_t>((base >> 16) & 0x7Fu);
            const uint8_t mid = static_cast<uint8_t>((base >> 8) & 0x7Fu);
            const uint8_t lo = static_cast<uint8_t>(base & 0x7Fu);
            const uint8_t* data = info.payload.data();
            const size_t len = info.payload.size();
            if (hi == 0x08) {
                size_t off = 0;
                int part = mid & 0x0F;
                while (off < len && part < kPartCount) {
                    size_t chunk = 0x70;
                    if (off == 0 && lo != 0) chunk = 0x70 - lo;
                    if (chunk > len - off) chunk = len - off;
                    const uint32_t addr =
                        (0x08u << 16) |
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
            for (size_t off = 0; off < len; ++off) {
                const uint32_t addr = base + static_cast<uint32_t>(off);
                const uint8_t b = data[off];
                apply_xg_parameter(addr, &b, 1);
            }
            break;
        }
        case SysExKind::MasterVolume:
            if (info.payload.size() >= 2) {
                master_volume_ = clamp_int(
                    static_cast<int>(info.payload[1] & 0x7Fu), 0, 127);
            }
            break;
        case SysExKind::MasterFineTuning:
            if (info.payload.size() >= 2) {
                const int ll = static_cast<int>(info.payload[0] & 0x7Fu);
                const int mm = static_cast<int>(info.payload[1] & 0x7Fu);
                master_fine_tune_cents_ = clamp_int(
                    (100 * (ll + ((mm - 64) << 7))) / 8192, -100, 100);
            }
            break;
        case SysExKind::MasterCoarseTuning:
            if (info.payload.size() >= 2) {
                master_coarse_tune_semitones_ = clamp_int(
                    static_cast<int>(info.payload[1] & 0x7Fu) - 64, -12, 12);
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
                const int d0 = clamp_int(
                    static_cast<int>(info.payload[0] & 0x7Fu), 0, 15);
                const int d1 = clamp_int(
                    static_cast<int>(info.payload[1] & 0x7Fu), 0, 15);
                const int v = clamp_int(16 * d0 + d1, 28, 228);
                master_tune_cents_ = clamp_int((5 * v - 640) / 5, -100, 100);
            }
            break;
        default: break;
    }
}

double Sgp2Engine::sample_at(double frame) const {
    if (wave_ == nullptr || frame < 0.0) {
        return 0.0;
    }
    const size_t max_frames = wave_bytes_ / 2;
    if (max_frames == 0) {
        return 0.0;
    }
    const double max_frame = static_cast<double>(max_frames - 1);
    if (frame >= max_frame) {
        return 0.0;
    }
    const size_t i0 = static_cast<size_t>(frame);
    const double frac = frame - static_cast<double>(i0);
    auto read = [&](ptrdiff_t index) -> double {
        if (index < 0) index = 0;
        if (index >= static_cast<ptrdiff_t>(max_frames)) {
            index = static_cast<ptrdiff_t>(max_frames) - 1;
        }
        const size_t off = static_cast<size_t>(index) * 2;
        const int16_t value = static_cast<int16_t>(
            static_cast<uint16_t>(wave_[off]) |
            (static_cast<uint16_t>(wave_[off + 1]) << 8));
        return static_cast<double>(value) / 32768.0;
    };
    const double x0 = read(static_cast<ptrdiff_t>(i0));
    const double x1 = read(static_cast<ptrdiff_t>(i0) + 1);
    return x0 + (x1 - x0) * frac;
}

void Sgp2Engine::active_sensing() {
    active_sensing_seen_ = true;
    active_sensing_frame_ = render_frame_;
}

bool Sgp2Engine::render_block(int frames, int16_t* stereo_pcm, int ratio,
                              const PluginBus* plugin_bus) {
    (void)ratio;
    if (frames <= 0 || stereo_pcm == nullptr) {
        return false;
    }
    if (!ready_) {
        std::fill(stereo_pcm, stereo_pcm + static_cast<size_t>(frames) * 2, int16_t{0});
        return false;
    }
    if (active_sensing_seen_ && sample_rate_ > 0) {
        const uint64_t timeout =
            static_cast<uint64_t>(sample_rate_) * 3 / 10;
        if (render_frame_ > active_sensing_frame_ + timeout) {
            all_notes_off();
            active_sensing_seen_ = false;
        }
    }
    // Reference scheduler callback sub_10009490 refreshes element ranks at
    // 120 ms intervals (6 calls x 10 scheduler periods x 2 ms tick).
    const uint64_t priority_period = std::max<uint64_t>(
        1, static_cast<uint64_t>(sample_rate_) * 120 / 1000);
    const uint64_t block_end_frame =
        render_frame_ + static_cast<uint64_t>(frames);
    if (next_priority_update_frame_ < block_end_frame) {
        update_voice_priorities();
        while (next_priority_update_frame_ < block_end_frame) {
            next_priority_update_frame_ += priority_period;
        }
    }
    render_frame_ += static_cast<uint64_t>(frames);

    // Update per-block pitch, filter, and gain state before rendering.
    for (auto& voice : voices_) {
        if (!voice.active) {
            continue;
        }
        // rendered is set when samples are actually produced so gated
        // voices still count as unrendered for All Notes Off.
        const Part& p = parts_[static_cast<size_t>(voice.channel)];
        voice.amp_matrix_offset = matrix_amp_offset(p, voice.note);
        // sub_1001ABD0 adds the amp matrix offset to the part level curve
        // and clamps that curve to 0..257 before the setup-level sum.
        const int part_effective = clamp_int(
            voice.part_curve_level + voice.amp_matrix_offset, 0, 257);
        const int base_effective = clamp_int(
            voice.setup_level_base + part_effective, 0, 255);
        voice.dry_base_level = base_effective;
        voice.dry_level_l = base_effective + voice.pan_sum_l;
        voice.dry_level_r = base_effective + voice.pan_sum_r;
        voice.setup_gain_l = level_to_gain(voice.dry_level_l << 12);
        voice.setup_gain_r = level_to_gain(voice.dry_level_r << 12);
        voice.pan_l = voice.setup_gain_l;
        voice.pan_r = voice.setup_gain_r;
        const double bend_semitones =
            (static_cast<double>(p.bend) - 8192.0) / 8192.0 *
            (static_cast<double>(p.bend_range_cents) / 100.0);
        update_voice_pitch(voice, bend_semitones);
    }

    const double attack_step = 1.0 / std::max(1.0, 0.003 * sample_rate_);
    const double release_step = 1.0 / std::max(1.0, 0.060 * sample_rate_);

    auto transition_eg = [](Voice& v) {
        // sub_100310A0 state transitions.
        if (v.eg_state == 0 || v.eg_state == 1) {
            if (v.eg_attack_target != v.eg_decay_target) {
                v.eg_state = 3;
                return;
            }
            if (v.eg_decay1_index != 127) {
                v.eg_state = 2;
                return;
            }
        }
        if (v.eg_state == 0 || v.eg_state == 1 ||
            v.eg_state == 2 || v.eg_state == 3) {
            if (v.eg_decay_target != v.eg_sustain_target) {
                v.eg_state = 5;
                return;
            }
            if (v.eg_decay2_index != 127) {
                v.eg_state = 4;
                return;
            }
        }
        if (v.eg_state <= 5 || v.eg_state == 7) {
            v.eg_state = v.eg_special_state;
        }
    };

    auto transition_attack_mode = [](Voice& v) {
        // sub_10031160 transitions used by states 10..12.
        switch (v.eg_state) {
            case 0:
            case 2:
            case 3:
            case 11:
                break;
            case 1:
            case 10: {
                int reached = v.eg_state == 1
                    ? gain_to_level(static_cast<float>(
                          v.eg_attack_intercept -
                          static_cast<double>(v.eg_level) *
                              v.eg_attack_slope))
                    : v.eg_level;
                if (reached < v.eg_attack_target) {
                    v.eg_state = 10;
                    return;
                }
                break;
            }
            case 4:
            case 5:
            case 12:
                v.eg_state =
                    4 * (v.eg_level < v.eg_sustain_target) + 8;
                return;
            case 6:
            case 7:
                v.eg_state = 8;
                return;
            default:
                return;
        }
        if (v.eg_level >= v.eg_decay_target) {
            v.eg_state = 4 * (v.eg_level < v.eg_sustain_target) + 8;
        } else {
            v.eg_state = 11;
        }
    };

    auto update_eg_tick = [&](Voice& v) {
        if (!v.eg_available) {
            return;
        }
        v.eg_gain_prev = v.eg_gain_curr;
        const double target_full = level_to_gain(0x100000);
        const double attack_scale =
            (1.0 - target_full) * 0.0000009536743;
        switch (v.eg_state) {
            case 0: {
                if (v.eg_attack_slope_flag) {
                    const double delay_scale =
                        (1.0 - level_to_gain(0x80000)) * 0.0000019073486;
                    if (delay_scale != 0.0) {
                        v.eg_attack_rate = static_cast<int>(
                            attack_scale / delay_scale *
                            static_cast<double>(v.eg_attack_rate));
                    }
                    v.eg_attack_slope_flag = false;
                }
                if (ramp_level(v.eg_delay, 0, v.eg_attack_rate)) {
                    transition_eg(v);
                    v.eg_delay = 0x80000;
                }
                v.eg_gain_curr = level_to_gain(v.eg_level);
                break;
            }
            case 1: {
                if (v.eg_attack_slope_flag) {
                    const double target_gain =
                        level_to_gain(v.eg_attack_target);
                    const double previous_gain = v.eg_gain_prev;
                    const int exact_level = gain_to_level(previous_gain);
                    v.eg_level = exact_level;
                    const int denominator =
                        exact_level - v.eg_attack_target;
                    if (denominator != 0) {
                        const double slope =
                            (target_gain - previous_gain) /
                            static_cast<double>(denominator);
                        if (slope != 0.0) {
                            v.eg_attack_slope = slope;
                            v.eg_attack_intercept =
                                static_cast<double>(exact_level) * slope +
                                previous_gain;
                            v.eg_attack_rate = static_cast<int>(
                                attack_scale *
                                (static_cast<double>(v.eg_attack_rate) /
                                 slope));
                        } else {
                            v.eg_attack_slope = 0.0;
                            v.eg_attack_intercept = target_gain;
                        }
                    } else {
                        v.eg_attack_slope = 0.0;
                        v.eg_attack_intercept = target_gain;
                    }
                    v.eg_attack_slope_flag = false;
                }
                const bool done = ramp_level(
                    v.eg_level, v.eg_attack_target, v.eg_attack_rate);
                v.eg_gain_curr =
                    v.eg_attack_intercept -
                    static_cast<double>(v.eg_level) * v.eg_attack_slope;
                v.eg_gain_curr = clamp01(v.eg_gain_curr);
                if (done) {
                    transition_eg(v);
                    v.eg_delay = 0x80000;
                }
                break;
            }
            case 2: {
                const bool done = v.eg_decay1_index == 127 ||
                    ramp_level(v.eg_delay, 0, v.eg_decay1_rate);
                if (done) {
                    transition_eg(v);
                    v.eg_delay = 0x80000;
                }
                v.eg_gain_curr = level_to_gain(v.eg_level);
                break;
            }
            case 3: {
                const bool done = ramp_level(
                    v.eg_level, v.eg_decay_target, v.eg_decay1_rate);
                v.eg_gain_curr = level_to_gain(v.eg_level);
                if (done) {
                    transition_eg(v);
                    v.eg_delay = 0x80000;
                }
                break;
            }
            case 4: {
                const bool done = v.eg_decay2_index == 127 ||
                    ramp_level(v.eg_delay, 0, v.eg_decay2_rate);
                if (done) {
                    transition_eg(v);
                    v.eg_delay = 0x80000;
                }
                v.eg_gain_curr = level_to_gain(v.eg_level);
                break;
            }
            case 5: {
                const bool done = ramp_level(
                    v.eg_level, v.eg_sustain_target, v.eg_decay2_rate);
                v.eg_gain_curr = level_to_gain(v.eg_level);
                if (done) {
                    transition_eg(v);
                    v.eg_delay = 0x80000;
                }
                break;
            }
            case 6:
                ramp_level(v.eg_level, 0x100000, v.eg_release2_rate);
                v.eg_gain_curr = level_to_gain(v.eg_level);
                break;
            case 7:
                ramp_level(v.eg_level, v.eg_sustain_target,
                           v.eg_special_rate);
                v.eg_gain_curr = level_to_gain(v.eg_level);
                break;
            case 8:
            case 9: {
                if (v.eg_state == 8 && v.eg_release_high) {
                    v.eg_state = 9;
                }
                if (v.eg_state == 9) {
                    if (v.eg_release_slope_flag) {
                        const double previous_gain = v.eg_gain_prev;
                        const int exact_level =
                            gain_to_level(previous_gain);
                        v.eg_level = exact_level;
                        const int denominator =
                            exact_level - 0x100000;
                        if (denominator != 0) {
                            const double slope =
                                (target_full - previous_gain) /
                                static_cast<double>(denominator);
                            if (slope != 0.0) {
                                v.eg_attack_slope = slope;
                                v.eg_attack_intercept =
                                    static_cast<double>(exact_level) *
                                        slope +
                                    previous_gain;
                                v.eg_release_rate = static_cast<int>(
                                    attack_scale *
                                    (static_cast<double>(
                                         v.eg_release_rate) /
                                     slope));
                            }
                        }
                        v.eg_release_slope_flag = false;
                    }
                    ramp_level(v.eg_level, 0x100000,
                               v.eg_release_rate);
                    v.eg_gain_curr = clamp01(
                        v.eg_attack_intercept -
                        static_cast<double>(v.eg_level) *
                            v.eg_attack_slope);
                } else {
                    ramp_level(v.eg_level, 0x100000,
                               v.eg_release_rate);
                    v.eg_gain_curr = level_to_gain(v.eg_level);
                }
                break;
            }
            case 10:
            case 11:
            case 12: {
                if (v.eg_state == 10 &&
                    v.eg_attack_slope_flag) {
                    const double target_gain =
                        level_to_gain(v.eg_attack_target);
                    const double previous_gain = v.eg_gain_prev;
                    const int exact_level =
                        gain_to_level(previous_gain);
                    v.eg_level = exact_level;
                    const int denominator =
                        exact_level - v.eg_attack_target;
                    if (denominator != 0) {
                        const double slope =
                            (target_gain - previous_gain) /
                            static_cast<double>(denominator);
                        if (slope != 0.0) {
                            v.eg_attack_slope = slope;
                            v.eg_attack_intercept =
                                static_cast<double>(exact_level) *
                                    slope +
                                previous_gain;
                            v.eg_attack_rate = static_cast<int>(
                                attack_scale *
                                (static_cast<double>(
                                     v.eg_attack_rate) /
                                 slope));
                        }
                    }
                    v.eg_attack_slope_flag = false;
                }
                bool done = false;
                if (v.eg_state == 10) {
                    done = ramp_level(
                        v.eg_level, v.eg_attack_target,
                        v.eg_attack_rate);
                    v.eg_gain_curr = clamp01(
                        v.eg_attack_intercept -
                        static_cast<double>(v.eg_level) *
                            v.eg_attack_slope);
                } else if (v.eg_state == 11) {
                    done = ramp_level(
                        v.eg_level, v.eg_decay_target,
                        v.eg_decay1_rate);
                    v.eg_gain_curr = level_to_gain(v.eg_level);
                } else {
                    done = ramp_level(
                        v.eg_level, v.eg_sustain_target,
                        v.eg_decay2_rate);
                    v.eg_gain_curr = level_to_gain(v.eg_level);
                }
                if (done) {
                    transition_attack_mode(v);
                }
                break;
            }
            default:
                v.eg_gain_curr = level_to_gain(v.eg_level);
                break;
        }
    };

    int rendered = 0;
    while (rendered < frames) {
        const int chunk_len = std::min(64, frames - rendered);
        double chunk_dry_l[64] = {};
        double chunk_dry_r[64] = {};
        double chorus_in_l[64] = {};
        double chorus_in_r[64] = {};
        double reverb_in[64] = {};
        for (int f = 0; f < chunk_len; ++f) {
        if (tick_phase_ == 0) {
            for (uint8_t& state : voice_object_state_) {
                if (state == 2) {
                    state = 0;
                }
            }
            for (size_t slot = 0; slot < voices_.size(); ++slot) {
                // sub_10036B00 advances the shared LFO source once per one
                // of the 64 voice slots, then ticks the active slot.
                step_lfo_shared_source();
                auto& voice = voices_[slot];
                if (!voice.active) {
                    continue;
                }
                const bool start_gate_done =
                    advance_counter_64(voice.filter_start_counter,
                                       voice.filter_start_target);
                voice.filter_gate = !start_gate_done;
                if (voice.start_delayed) {
                    const bool delay_done = advance_counter_64(
                        voice.start_delay_counter,
                        voice.start_delay_target);
                    if (voice.filter_gate || !delay_done) {
                        voice.start_gated = true;
                        continue;
                    }
                    voice.start_delayed = false;
                    voice.start_gated = false;
                }
                if (voice.portamento_active) {
                    const Part& vp =
                        parts_[static_cast<size_t>(voice.channel)];
                    const int speed = 127 - std::clamp(
                        vp.portamento_time, 0, 127);
                    const double step =
                        static_cast<double>(
                            kSgp2PortamentoRateTable[static_cast<size_t>(speed)]) *
                        75.0 / 4096.0;
                    if (std::abs(voice.portamento_remaining_cents) <= step) {
                        voice.portamento_remaining_cents = 0.0;
                        voice.portamento_active = false;
                    } else {
                        voice.portamento_remaining_cents +=
                            voice.portamento_remaining_cents < 0.0
                                ? step : -step;
                    }
                }
                update_lfo_tick(voice, slot);
                update_pitch_eg_tick(voice);
                const Part& vp =
                    parts_[static_cast<size_t>(voice.channel)];
                const double bend_semitones =
                    (static_cast<double>(vp.bend) - 8192.0) / 8192.0 *
                    (static_cast<double>(vp.bend_range_cents) / 100.0);
                update_voice_pitch(voice, bend_semitones);
                if (voice.filter_active) {
                    update_filter_tick(voice);
                    const double start_f = voice.svf_f_start;
                    const double bound = std::min(
                        3.0 - 2.0 * start_f, 2.0 - start_f);
                    voice.svf_damping = std::min(voice.filter_q, bound);
                    voice.svf_f_cur = start_f;
                    voice.svf_f_step =
                        (voice.svf_f_target - start_f) / 64.0;
                }
                if (voice.eg_available) {
                    update_eg_tick(voice);
                }
                // Reference sub_100372B0 applies amplitude LFO as a separate
                // multiplicative attenuation (`level_to_gain(static_base +
                // lfo_amp)`), not by overwriting the envelope gain.  The
                // envelope state machine uses linearized gain slopes during
                // attack and high release; overriding eg_gain_curr with an
                // attenuation-level conversion made those ramps exponential.
                if (voice.lfo_amp_output != 0) {
                    const int base_l = clamp_int(
                        voice.dry_level_l, 0, 255) << 12;
                    const int base_r = clamp_int(
                        voice.dry_level_r, 0, 255) << 12;
                    const double unmod_l = level_to_gain(base_l);
                    const double unmod_r = level_to_gain(base_r);
                    const int mod_l = clamp_int(
                        base_l + voice.lfo_amp_output, 0, 0xFFFFF);
                    const int mod_r = clamp_int(
                        base_r + voice.lfo_amp_output, 0, 0xFFFFF);
                    voice.lfo_gain_l = unmod_l > 0.0
                        ? level_to_gain(mod_l) / unmod_l : 1.0;
                    voice.lfo_gain_r = unmod_r > 0.0
                        ? level_to_gain(mod_r) / unmod_r : 1.0;
                } else {
                    voice.lfo_gain_l = 1.0;
                    voice.lfo_gain_r = 1.0;
                }
            }
        }
        const double tick_frac =
            static_cast<double>(tick_phase_) * (1.0 / 64.0);

        double left = 0.0;
        double right = 0.0;
        for (auto& voice : voices_) {
            if (!voice.active) {
                continue;
            }
            if (voice.start_gated) {
                continue;
            }
            voice.rendered = true;
            if (!voice.loop && voice.position >= voice.end_frame) {
                finish_voice_and_release(voice);
                continue;
            }
            if (voice.eg_available && voice.eg_releasing &&
                voice.eg_level >= 0x100000) {
                finish_voice_and_release(voice);
                continue;
            }
            if (voice.loop && voice.loop_length > 0.0 &&
                voice.position >= voice.loop_end) {
                voice.position = voice.loop_start +
                    std::fmod(voice.position - voice.loop_start,
                              voice.loop_length);
                if (voice.position < voice.loop_start) {
                    voice.position += voice.loop_length;
                }
            }
            if (voice.position < 0.0 || voice.position >=
                static_cast<double>(wave_bytes_ / 2)) {
                finish_voice_and_release(voice);
                continue;
            }
            double sample = sample_at(voice.position);
            if (voice.filter_active) {
                // Reference Chamberlin SVF (sub_10033200/sub_10037cc0):
                // output is the old state2, then update state1/state2 with
                // the interpolated coefficient. Damping is clamped once per
                // 64-sample block using the start coefficient.
                const double x = sample;
                const double y = voice.svf_state2;
                const double v =
                    x - voice.svf_damping * voice.svf_state1 -
                    voice.svf_state2;
                voice.svf_state1 += v * voice.svf_f_cur;
                voice.svf_state2 += voice.svf_state1 * voice.svf_f_cur;
                voice.svf_f_cur += voice.svf_f_step;
                sample = y;
            }
            double amp = 1.0;
            if (voice.eg_available) {
                amp = voice.eg_gain_prev +
                    (voice.eg_gain_curr - voice.eg_gain_prev) * tick_frac;
            } else {
                if (voice.releasing) {
                    voice.env -= release_step;
                    if (voice.env <= 0.0) {
                        finish_voice_and_release(voice);
                        continue;
                    }
                } else if (voice.env < 1.0) {
                    voice.env += attack_step;
                    if (voice.env > 1.0) {
                        voice.env = 1.0;
                    }
                }
                amp = voice.env;
            }
            const double contribution = sample * amp * voice.gain;
            const Part& vp = parts_[static_cast<size_t>(voice.channel)];
            const double ll =
                contribution * voice.pan_l * voice.lfo_gain_l;
            const double rr =
                contribution * voice.pan_r * voice.lfo_gain_r;
            left += ll;
            right += rr;
            // Reference CC91 mono reverb send (bus 1 average of the stereo
            // bus gains): replace the dry bus offset 8 with the send
            // attenuation table value.
            int reverb_atten = sgp2::kSgp2SendAttenuation[
                static_cast<size_t>(std::clamp(vp.reverb_send, 0, 127))];
            if (voice.drum_voice && voice.gs_reverb_override >= 0) {
                reverb_atten += sgp2::kSgp2SendAttenuation[
                    static_cast<size_t>(std::clamp(voice.gs_reverb_override, 0, 127))];
                reverb_atten = std::min(reverb_atten, 255);
            }
            const double reverb_l =
                voice.setup_gain_l > 0.0
                    ? ll * (level_to_gain(
                                (voice.dry_level_l - 8 + reverb_atten) << 12) /
                            voice.setup_gain_l)
                    : 0.0;
            const double reverb_r =
                voice.setup_gain_r > 0.0
                    ? rr * (level_to_gain(
                                (voice.dry_level_r - 8 + reverb_atten) << 12) /
                            voice.setup_gain_r)
                    : 0.0;
            reverb_in[f] += 0.5 * (reverb_l + reverb_r);
            // Reference CC93 send: the part attenuation table replaces the
            // dry bus offset (element+532 = 8) with the send attenuation.
            int send_atten = sgp2::kSgp2SendAttenuation[
                static_cast<size_t>(std::clamp(vp.chorus_send, 0, 127))];
            if (voice.drum_voice && voice.gs_chorus_override >= 0) {
                send_atten += sgp2::kSgp2SendAttenuation[
                    static_cast<size_t>(std::clamp(voice.gs_chorus_override, 0, 127))];
                send_atten = std::min(send_atten, 255);
            }
            if (voice.setup_gain_l > 0.0) {
                const int send_level_l =
                    voice.dry_level_l - 8 + send_atten;
                const double send_gain_l =
                    level_to_gain(send_level_l << 12);
                chorus_in_l[f] += ll * (send_gain_l / voice.setup_gain_l);
            }
            if (voice.setup_gain_r > 0.0) {
                const int send_level_r =
                    voice.dry_level_r - 8 + send_atten;
                const double send_gain_r =
                    level_to_gain(send_level_r << 12);
                chorus_in_r[f] += rr * (send_gain_r / voice.setup_gain_r);
            }
            voice.position += voice.pitch_ratio;
        }
        chunk_dry_l[f] = left;
        chunk_dry_r[f] = right;
        tick_phase_ = (tick_phase_ + 1) & 63;
        }
        // SGP2's dry/effect output is noticeably hotter than the portable
        // XG engine for the same MIDI material. Attenuate only the SGP2
        // voices/effect sends here so external PVL/SG buses retain their
        // calibrated level relative to NativeEngine.
        constexpr double kSgp2BaseOutputGain = 0.824;
        for (int f = 0; f < chunk_len; ++f) {
            chunk_dry_l[f] *= kSgp2BaseOutputGain;
            chunk_dry_r[f] *= kSgp2BaseOutputGain;
            reverb_in[f] *= kSgp2BaseOutputGain;
            chorus_in_l[f] *= kSgp2BaseOutputGain;
            chorus_in_r[f] *= kSgp2BaseOutputGain;
        }
        if (plugin_bus != nullptr &&
            rendered + chunk_len <= plugin_bus->frames) {
            // Plane roles match the XG NativeEngine ring slices and the original
            // command-20 bus: plane 0 dry, planes 1/2 into the Effect1 reverb
            // and chorus inputs (never folded into dry - on a PVL-only render the
            // original's --no-reverb/--no-chorus output differs from its default
            // by 0.60 RMS, so the sends carry most of that material), plane 3
            // into dry because SGP2 has no variation chain. The bus is S16 while
            // engine voice samples are S16/4 (see kPluginBusToRingScale), hence
            // the 4x; plane 3 is then back off to the level the XG variation
            // return delivers for the same plane (3.4x lower, measured against
            // NativeEngine/original on Dinojung, whose PVL output is all plane 3).
            // Nothing here touches base-voice CC91/CC93 sends.
            constexpr double kPluginToNormalized = 4.0 / 32768.0;
            const double kPluginVariationToDryGain =
                variation_enabled_ ? 1.0 / 3.4 : 0.0;
            for (int f = 0; f < chunk_len; ++f) {
                const size_t idx = static_cast<size_t>(rendered + f) * 2;
                const double p0l =
                    static_cast<double>(plugin_bus->plane[0][idx]) *
                    kPluginToNormalized;
                const double p0r =
                    static_cast<double>(plugin_bus->plane[0][idx + 1]) *
                    kPluginToNormalized;
                const double p1l =
                    static_cast<double>(plugin_bus->plane[1][idx]) *
                    kPluginToNormalized;
                const double p1r =
                    static_cast<double>(plugin_bus->plane[1][idx + 1]) *
                    kPluginToNormalized;
                const double p2l =
                    static_cast<double>(plugin_bus->plane[2][idx]) *
                    kPluginToNormalized;
                const double p2r =
                    static_cast<double>(plugin_bus->plane[2][idx + 1]) *
                    kPluginToNormalized;
                const double p3l =
                    static_cast<double>(plugin_bus->plane[3][idx]) *
                    kPluginToNormalized;
                const double p3r =
                    static_cast<double>(plugin_bus->plane[3][idx + 1]) *
                    kPluginToNormalized;
                chunk_dry_l[f] += p0l + p3l * kPluginVariationToDryGain;
                chunk_dry_r[f] += p0r + p3r * kPluginVariationToDryGain;
                reverb_in[f] += 0.5 * (p1l + p1r);
                chorus_in_l[f] += p2l;
                chorus_in_r[f] += p2r;
            }
        }
        effect_.process_chunk(chunk_dry_l, chunk_dry_r, reverb_in,
                              chorus_in_l, chorus_in_r, effect_sample_pos_);
        const double mv = std::clamp(master_volume_, 0, 127) / 127.0;
        const double master_gain = mv * mv;
        for (int f = 0; f < chunk_len; ++f) {
            const double left = std::clamp(
                chunk_dry_l[f] * master_gain, -1.0, 1.0);
            const double right = std::clamp(
                chunk_dry_r[f] * master_gain, -1.0, 1.0);
            const size_t out = static_cast<size_t>(rendered + f) * 2;
            stereo_pcm[out] =
                static_cast<int16_t>(std::lround(left * 32767.0));
            stereo_pcm[out + 1] =
                static_cast<int16_t>(std::lround(right * 32767.0));
        }
        rendered += chunk_len;
        effect_sample_pos_ += 64;
    }
    return true;
}

}  // namespace sxg
