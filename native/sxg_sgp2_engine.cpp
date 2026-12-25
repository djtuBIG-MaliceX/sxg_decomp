#include "sxg_sgp2_engine.hpp"
#include "sxg_sgp2_effect_tables.hpp"
#include "sxg_sgp2_eg_tables.hpp"
#include "sxg_sgp2_filter_tables.hpp"
#include "sxg_sgp2_lfo_tables.hpp"
#include "sxg_sgp2_pitch_tables.hpp"
#include "sxg_sgp2_setup_tables.hpp"

#include <algorithm>
#include <cmath>

namespace sxg {
namespace {

int clamp_int(int v, int lo, int hi);

constexpr double kPi = 3.14159265358979323846;
// Global scaling for the reference level-to-gain lookup, calibrated against
// the SGP2 reference renderer.
constexpr double kSgp2SetupGainScale = 4.85;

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
    metadata_ = metadata;
    wave_bank_ = std::move(wave_bank);
    wave_ = wave_bank_.data();
    wave_bytes_ = wave_bank_.bytes();
    sample_rate_ = sample_rate > 0 ? sample_rate : 44100;
    polyphony_ = std::clamp(polyphony, 1, kMaxVoices);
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
    if (rate_hz > 0) {
        sample_rate_ = rate_hz;
        reset_reverb();
        reset_chorus();
    }
}

void Sgp2Engine::set_polyphony(int voices) {
    polyphony_ = std::clamp(voices, 1, kMaxVoices);
}

int Sgp2Engine::clamp_channel(int channel) const {
    return channel < 0 ? 0 : (channel >= kPartCount ? kPartCount - 1 : channel);
}

int Sgp2Engine::clamp_note(int note) const {
    return note < 0 ? 0 : (note > 127 ? 127 : note);
}

Sgp2Engine::Part Sgp2Engine::make_default_part(int channel) const {
    Part p;
    // GM/XG default channel-10 drum bank; other parts default to bank 0.
    const bool drum_channel = clamp_channel(channel) == 9;
    p.bank_msb = p.active_bank_msb = drum_channel ? 0x7F : 0;
    p.bank_lsb = p.active_bank_lsb = 0;
    p.program = 0;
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
    resolve_part_patch(part, part.bank_msb, part.bank_lsb, program & 0x7F);
}

void Sgp2Engine::reset_all_parts() {
    for (int ch = 0; ch < kPartCount; ++ch) {
        Part part = make_default_part(ch);
        commit_part_patch(part, part.bank_msb, part.bank_lsb, part.program);
        parts_[static_cast<size_t>(ch)] = part;
    }
}

void Sgp2Engine::reset_controllers(int channel) {
    const int ch = clamp_channel(channel);
    Part& p = parts_[static_cast<size_t>(ch)];
    p.volume = 100;
    p.expression = 127;
    p.pan = 64;
    p.bend = 8192;
    p.modulation = 0;
    p.mod_curve3 = 0;
    p.mod_curve4 = 0;
    p.mod_curve5 = 0;
    p.vibrato_rate = 64;
    p.vibrato_depth = 0;
    p.vibrato_delay = 0;
    p.filter_cutoff = 64;
    p.filter_resonance = 64;
    p.reverb_send = 40;
    p.chorus_send = 0;
    p.sustain = false;
}

void Sgp2Engine::reset_controllers() {
    for (int ch = 0; ch < kPartCount; ++ch) {
        reset_controllers(ch);
    }
}

void Sgp2Engine::reset() {
    voices_ = {};
    reset_all_parts();
    next_age_ = 1;
    tick_phase_ = 0;
    reset_effect1_parameters();
    reset_reverb();
    reset_chorus();
}

void Sgp2Engine::reset_effect1_parameters() {
    for (size_t i = 0; i < effect1_params_.size(); ++i) {
        effect1_params_[i] = sgp2::kSgp2Effect1Defaults[i];
    }
    apply_effect1_parameters();
}

void Sgp2Engine::apply_effect1_parameters() {
    // sub_1002CF20: Effect1 (reverb) type MSB/LSB -> algorithm ID.
    const int rev_msb = effect1_params_[0];
    const int rev_lsb = effect1_params_[1];
    int rev_algo = 0;
    if (rev_lsb < 10) {
        if (rev_msb == 18) {
            rev_algo = 0;
        } else if (rev_msb < 16) {
            if (rev_msb <= 4) {
                rev_algo = sgp2::kSgp2Effect1TypeMap[10 * rev_msb + rev_lsb];
            }
        } else if (rev_msb < 20) {
            rev_algo = sgp2::kSgp2Effect1TypeMapHigh[
                10 * (rev_msb - 16) + rev_lsb];
        }
    }
    reverb_algorithm_ = rev_algo;
    reverb_enabled_ = rev_algo != 0;
    // sub_1002CF90: Effect2 (chorus) type MSB/LSB -> algorithm ID.
    const int cho_msb = effect1_params_[32];
    const int cho_lsb = effect1_params_[33];
    int cho_algo = 0;
    if (cho_msb >= 65 && cho_msb <= 67 && cho_lsb < 10) {
        cho_algo = sgp2::kSgp2Effect2TypeMap[
            10 * (cho_msb - 65) + cho_lsb];
    }
    chorus_algorithm_ = cho_algo;
    chorus_enabled_ = cho_algo != 0;
}

void Sgp2Engine::reset_reverb() {
    reverb_ring_.assign(131072, 0.0f);
    reverb_pos_ = 0;
    reverb_pf_x_ = 0.0;
    reverb_pf_y1_ = 0.0;
    reverb_pf_y2_ = 0.0;
    for (double& h : reverb_hist_) {
        h = 0.0;
    }
    reverb_return_gain_ = 0.0;
    reverb_gate_latched_ = false;
    reverb_mix_latched_ = false;
    reverb_quiet_counter_ = 0;
}

void Sgp2Engine::reset_chorus() {
    chorus_ring_.assign(32768, 0.0f);
    for (int ch = 0; ch < 2; ++ch) {
        chorus_pf_x_[ch] = 0.0;
        chorus_pf_y1_[ch] = 0.0;
        chorus_pf_y2_[ch] = 0.0;
    }
    chorus_phase_ = 0;
    chorus_write_ = 0;
    chorus_return_gain_ = 0.0;
    chorus_gate_latched_ = false;
    chorus_mix_latched_ = false;
    chorus_quiet_counter_ = 0;
    effect_sample_pos_ = 0;
}

void Sgp2Engine::process_reverb_chunk(double* dry_l, double* dry_r,
                                      const double* send_mono) {
    if (!reverb_enabled_) {
        return;
    }
    // SGP2.OLD reverb type 1, SIMD renderer (vtable 0x10094CB0).
    // Send trim ramps linearly every 512 frames from 0 to p58 0x110 (-2.0).
    const int block_index = static_cast<int>(effect_sample_pos_ / 512u);
    double send_coeff = 0.0;
    if (block_index >= 26) {
        send_coeff = -2.0;
    } else if (block_index > 0) {
        send_coeff = -(5.0 / 64.0) * static_cast<double>(block_index);
    }
    double sl[64];
    for (int i = 0; i < 64; ++i) {
        sl[i] = send_mono[i] * send_coeff;
    }

    constexpr double kHotThreshold = 1.0 / 8192.0;
    auto hot = [](const double* a, const double* b, double threshold) {
        for (int i = 0; i < 64; ++i) {
            if (std::fabs(a[i]) >= threshold ||
                (b != nullptr && std::fabs(b[i]) >= threshold)) {
                return true;
            }
        }
        return false;
    };
    if (!reverb_mix_latched_ && hot(sl, nullptr, kHotThreshold)) {
        reverb_gate_latched_ = true;
        reverb_quiet_counter_ = 0;
    }
    if (!reverb_gate_latched_) {
        return;
    }

    // sub_10046F40 / scalar 1003A560 pre-filter on the mono send block.
    constexpr double kPfA = 0.986328125;  // p58 0x2f0
    constexpr double kPfB = 1.25;         // p58 0x2e0
    constexpr double kPfC = -1.25;        // p58 0x2d0
    constexpr double kPfD = 0.296875;     // p58 0x310
    constexpr double kPfE = 0.40625;      // p58 0x320
    constexpr double kPfF = 0.296875;     // p58 0x300
    for (int i = 0; i < 64; ++i) {
        const double x = sl[i];
        const double v5 = kPfA * reverb_pf_y1_ + kPfB * x;
        const double v6 = kPfC * reverb_pf_x_;
        reverb_pf_x_ = x;
        const double v7 = v5 + v6;
        const double y2 =
            v7 * kPfD + kPfE * reverb_pf_y2_ + kPfF * reverb_pf_y1_;
        reverb_pf_y2_ = y2;
        reverb_pf_y1_ = v7;
        sl[i] = y2;
    }

    // SIMD renderer 10046F40 processes four time samples per vector lane
    // and rounds every ring delay to a four-sample boundary. This is the
    // same math expressed with portable 4-lane arrays (no intrinsics).
    const double rate_scale =
        static_cast<double>(sample_rate_) / 44100.0;
    auto field_delay = [](uint32_t field) -> uint32_t {
        switch (field) {
            case 100: return 7387;
            case 104: return 11744;
            case 108: return 14605;
            case 112: return 17080;
            case 116: return 7744;
            case 120: return 11303;
            case 124: return 14722;
            case 128: return 16920;
            case 132: return 18991;
            case 144: return 1255;
            case 148: return 8314;
            case 152: return 2232;
            case 164: return 0;
            case 168: return 18427;
            case 172: return 2913;
            case 184: return 1256;
            case 192: return 3608;
            case 196: return 2233;
            case 212: return 12235;
            case 216: return 2914;
            case 220: return 15531;
            case 224: return 3744;
            case 228: return 18426;
            case 232: return 8315;
            case 236: return 12236;
            case 240: return 15532;
            case 352: return 18987;
            default: return 0;
        }
    };
    auto delay_bytes = [&](uint32_t field) -> uint32_t {
        uint32_t d = field_delay(field);
        if (sample_rate_ != 44100) {
            d = static_cast<uint32_t>(std::max(
                0, static_cast<int>(std::lround(
                    static_cast<double>(d) * rate_scale))));
        }
        return 4u * (d & ~3u);
    };
    constexpr double kC656 = 0.658203125;
    constexpr double kC672 = 0.341796875;
    constexpr double kC688 = 1.6640625;
    constexpr double kC704 = -0.6640625;
    constexpr double kC896 = 0.69921875;
    constexpr double kC912 = 0.30078125;
    constexpr double kC928 = 1.703125;
    constexpr double kC944 = -0.703125;
    constexpr double kC1424 = 0.3359375;
    constexpr double kC1440 = 0.3359375;
    constexpr double kC1456 = 0.150390625;
    constexpr double kC1472 = 0.357421875;
    constexpr double kC1488 = 0.357421875;
    constexpr double kC1504 = 0.142578125;
    constexpr double kC1568 = 0.375;
    constexpr double kC1584 = 0.375;
    constexpr double kC1600 = 0.134765625;
    constexpr double kC1616 = 0.388671875;
    constexpr double kC1632 = 0.388671875;
    constexpr double kC1648 = 0.12890625;
    constexpr double kC432 = 0.296875;
    constexpr double kC448 = 0.65625;
    constexpr double kC1104 = 0.708984375;
    constexpr double kC1120 = 0.291015625;
    constexpr double kC1136 = 1.2109375;
    constexpr double kC1152 = -0.5;
    constexpr double kC512 = 0.296875;
    constexpr double kC528 = 0.65625;
    constexpr double kC1296 = 0.703125;
    constexpr double kC1312 = 0.296875;
    constexpr double kC1328 = 1.2109375;
    constexpr double kC1344 = -0.5;

    using Lane = std::array<double, 4>;
    double out_l[64];
    double out_r[64];
    uint32_t pos = reverb_pos_;
    const uint32_t mask = 0x7fffc;
    for (int g = 0; g < 16; ++g) {
        auto ring_addr = [&](uint32_t base) -> uint32_t {
            return ((pos + delay_bytes(base)) & mask) >> 2;
        };
        auto load = [&](uint32_t base) -> Lane {
            const uint32_t i = ring_addr(base);
            return {static_cast<double>(reverb_ring_[i]),
                    static_cast<double>(reverb_ring_[i + 1]),
                    static_cast<double>(reverb_ring_[i + 2]),
                    static_cast<double>(reverb_ring_[i + 3])};
        };
        auto store = [&](uint32_t base, const Lane& v) {
            const uint32_t i = ring_addr(base);
            for (int k = 0; k < 4; ++k) {
                reverb_ring_[i + static_cast<uint32_t>(k)] =
                    static_cast<float>(v[static_cast<size_t>(k)]);
            }
        };
        auto mul = [](const Lane& a, double c) -> Lane {
            return {a[0] * c, a[1] * c, a[2] * c, a[3] * c};
        };
        auto add = [](const Lane& a, const Lane& b) -> Lane {
            return {a[0] + b[0], a[1] + b[1], a[2] + b[2], a[3] + b[3]};
        };
        auto add4 = [](const Lane& a, const Lane& b, const Lane& c,
                       const Lane& d) -> Lane {
            return {a[0] + b[0] + c[0] + d[0],
                    a[1] + b[1] + c[1] + d[1],
                    a[2] + b[2] + c[2] + d[2],
                    a[3] + b[3] + c[3] + d[3]};
        };
        auto prev_lane = [](const Lane& cur, double* hist) -> Lane {
            const Lane r{*hist, cur[0], cur[1], cur[2]};
            *hist = cur[3];
            return r;
        };

        Lane in;
        for (int k = 0; k < 4; ++k) {
            in[static_cast<size_t>(k)] = sl[g * 4 + k];
        }
        const Lane r352 = load(352);
        const Lane r132 = load(132);
        const Lane v30 = add(mul(r352, kC432),
            mul(add4(load(100), load(104), load(108), load(112)), kC448));
        const Lane v33 = add(mul(r352, kC512),
            mul(add4(load(116), load(120), load(124), load(128)), kC528));
        const Lane r144 = load(144);
        const Lane r152 = load(152);
        const Lane r172 = load(172);
        const Lane r192 = load(192);
        const Lane v40 = add(mul(r132, kC704), mul(r144, kC688));
        const Lane v41 = add(mul(v40, kC944), mul(r152, kC928));
        const Lane out_l_vec = add(mul(v30, kC1152), mul(r172, kC1136));
        const Lane out_r_vec = add(mul(v33, kC1344), mul(r192, kC1328));
        const Lane r148 = load(148);
        const Lane r212 = load(212);
        const Lane r220 = load(220);
        const Lane r228 = load(228);
        const Lane p148 = prev_lane(r148, &reverb_hist_[0]);
        const Lane p212 = prev_lane(r212, &reverb_hist_[1]);
        const Lane p220 = prev_lane(r220, &reverb_hist_[2]);
        const Lane p228 = prev_lane(r228, &reverb_hist_[3]);
        store(224, add(add(mul(v41, kC1456), mul(r148, kC1440)),
                       mul(p148, kC1424)));
        store(232, add(add(mul(v41, kC1504), mul(r212, kC1488)),
                       mul(p212, kC1472)));
        store(236, add(add(mul(v41, kC1600), mul(r220, kC1584)),
                       mul(p220, kC1568)));
        store(240, add(add(mul(v41, kC1648), mul(r228, kC1632)),
                       mul(p228, kC1616)));
        store(164, add(mul(r144, kC656), mul(r132, kC672)));
        store(184, add(mul(r152, kC896), mul(v40, kC912)));
        store(196, add(mul(r172, kC1104), mul(v30, kC1120)));
        store(216, add(mul(r192, kC1296), mul(v33, kC1312)));
        store(168, in);
        for (int k = 0; k < 4; ++k) {
            out_l[g * 4 + k] = out_l_vec[static_cast<size_t>(k)];
            out_r[g * 4 + k] = out_r_vec[static_cast<size_t>(k)];
        }
        pos = (pos - 16u) & mask;
    }
    reverb_pos_ = pos;

    const bool output_hot = hot(out_l, out_r, kHotThreshold);
    bool do_mix = false;
    if (output_hot) {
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
        const double next_gain = std::min(
            1.0, 0.3649865388870239 * old_gain + 0.6350134611129761);
        reverb_return_gain_ = next_gain;
        const double step = (next_gain - old_gain) * 0.015625;
        for (int i = 0; i < 64; ++i) {
            const double gain = old_gain + step * static_cast<double>(i);
            dry_l[i] += gain * out_l[i];
            dry_r[i] += gain * out_r[i];
        }
    }
}

void Sgp2Engine::process_chorus_chunk(double* dry_l, double* dry_r,
                                      const double* send_l,
                                      const double* send_r) {
    if (!chorus_enabled_) {
        return;
    }
    // SGP2.OLD chorus type 1, SIMD renderer (vtable 0x10094CB0).
    // The send trim starts at zero and ramps linearly every 512 frames to
    // the steady-state p58 coefficient (-206/64) in the reference effect
    // parameter smoothing path.
    const int block_index = static_cast<int>(effect_sample_pos_ / 512u);
    double send_coeff = 0.0;
    if (block_index >= 42) {
        send_coeff = -3.21875;
    } else if (block_index > 0) {
        send_coeff = -(5.0 / 64.0) * static_cast<double>(block_index);
    }

    // Pre-scale: dry polarity inversion and chorus send trim.
    for (int i = 0; i < 64; ++i) {
        dry_l[i] = -dry_l[i];
        dry_r[i] = -dry_r[i];
    }
    double sl[64];
    double sr[64];
    for (int i = 0; i < 64; ++i) {
        sl[i] = send_l[i] * send_coeff;
        sr[i] = send_r[i] * send_coeff;
    }

    // Reference renderer gates on raw mix-buffer magnitude >= 1.0; one
    // native unit corresponds to 1/8192 of a reference mix-buffer unit.
    constexpr double kHotThreshold = 1.0 / 8192.0;
    auto hot = [](const double* a, const double* b, double threshold) {
        for (int i = 0; i < 64; ++i) {
            if (std::fabs(a[i]) >= threshold ||
                std::fabs(b[i]) >= threshold) {
                return true;
            }
        }
        return false;
    };

    if (!chorus_mix_latched_ && hot(sl, sr, kHotThreshold)) {
        chorus_gate_latched_ = true;
        chorus_quiet_counter_ = 0;
    }
    if (!chorus_gate_latched_) {
        return;
    }

    // sub_100467B0: stereo second-order pre-filter applied in place to the
    // chorus send blocks before the delay ring. Coefficients are p58
    // offsets 0x490..0x4e0 for the default type-1 preset.
    constexpr double kPfC490 = -1.3203125;
    constexpr double kPfC4A0 = 1.4140625;
    constexpr double kPfC4B0 = 0.931640625;
    constexpr double kPfC4C0 = -0.546875;
    constexpr double kPfC4D0 = 1.0;
    constexpr double kPfC4E0 = 0.546875;
    for (int i = 0; i < 64; ++i) {
        double* channels[2] = {&sl[i], &sr[i]};
        for (int ch = 0; ch < 2; ++ch) {
            const double x = *channels[ch];
            const double y1 =
                x * kPfC4A0 + chorus_pf_x_[ch] * kPfC490 +
                chorus_pf_y1_[ch] * kPfC4B0;
            const double y2 =
                y1 * kPfC4D0 + chorus_pf_y1_[ch] * kPfC4C0 +
                chorus_pf_y2_[ch] * kPfC4E0;
            chorus_pf_x_[ch] = x;
            chorus_pf_y1_[ch] = y1;
            chorus_pf_y2_[ch] = y2;
            *channels[ch] = y2;
        }
    }

    // sub_100468C0: modulated single-ring chorus. Reads use the previous
    // ring sample with SIMD interpolation; both writes target the same
    // ring slot for the default write offsets, so the combined L+R write
    // overwrites the right-channel write.
    constexpr uint32_t kPhaseInc = 0xc0;       // 0xc0 once per 4 samples
    constexpr uint32_t kPhaseOffsetR = 0x400000;
    constexpr uint32_t kLfoDepth = 432;        // renderer field 118/119
    constexpr uint32_t kTapL = 32013;          // 32768 + 1 - 756
    constexpr uint32_t kTapR = 32012;          // 32768 + 0 - 756
    constexpr double kRingFb = 0.1484375;      // p58 0x4f0 / 0x420
    constexpr double kRingInR = 1.0;           // p58 0x500
    constexpr double kOutGain = 0.984375;      // p58 0x600 / 0x690
    double out_l[64];
    double out_r[64];
    const uint32_t write0 = chorus_write_;

    auto lfo = [=](uint32_t phase, uint32_t* offset, double* frac) {
        const uint32_t top = phase >> 22;
        const uint32_t tri = phase ^ (top == 0 ? 0u : 0x7fffffu);
        const uint32_t product = tri * kLfoDepth;
        *offset = product >> 22;
        *frac = static_cast<double>(product & 0x3fffffu) *
                (1.0 / 4194304.0);
    };

    for (int g = 0; g < 16; ++g) {
        chorus_phase_ = (chorus_phase_ + kPhaseInc) & 0x7fffffu;
        uint32_t off_l = 0;
        uint32_t off_r = 0;
        double frac_l = 0.0;
        double frac_r = 0.0;
        lfo(chorus_phase_, &off_l, &frac_l);
        lfo((chorus_phase_ - kPhaseOffsetR) & 0x7fffffu,
            &off_r, &frac_r);
        const uint32_t w = (write0 + static_cast<uint32_t>(g * 4)) & 0x7fffu;
        const uint32_t read_l = (kTapL - off_l + w) & 0x7fffu;
        const uint32_t read_r = (kTapR - off_r + w) & 0x7fffu;
        for (int k = 0; k < 4; ++k) {
            const uint32_t il = (read_l + static_cast<uint32_t>(k)) & 0x7fffu;
            const uint32_t ir = (read_r + static_cast<uint32_t>(k)) & 0x7fffu;
            const double r0_l = chorus_ring_[il];
            const double rp_l = chorus_ring_[(il - 1u) & 0x7fffu];
            const double r0_r = chorus_ring_[ir];
            const double rp_r = chorus_ring_[(ir - 1u) & 0x7fffu];
            const double vl = r0_l + frac_l * (rp_l - r0_l);
            const double vr = r0_r + frac_r * (rp_r - r0_r);
            const int n = g * 4 + k;
            chorus_ring_[(w + static_cast<uint32_t>(k)) & 0x7fffu] =
                static_cast<float>(sl[n] + kRingInR * sr[n] + vl * kRingFb);
            out_l[n] = vl * kOutGain;
            out_r[n] = vr * kOutGain;
        }
    }
    chorus_write_ = (write0 + 64u) & 0x7fffu;

    const bool output_hot = hot(out_l, out_r, kHotThreshold);
    bool do_mix = false;
    if (output_hot) {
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

    // sub_100478A0: smoothed return mix into the dry blocks.
    if (do_mix) {
        constexpr double kRetL = 0.177734375;  // p58 0x170
        constexpr double kRetR = 0.177734375;  // p58 0x0e0
        const double old_gain = chorus_return_gain_;
        const double next_gain = std::min(
            1.0, 0.3649865388870239 * old_gain + 0.6350134611129761);
        chorus_return_gain_ = next_gain;
        const double step = (next_gain - old_gain) * 0.015625;
        for (int i = 0; i < 64; ++i) {
            const double gain = old_gain + step * static_cast<double>(i);
            dry_l[i] += gain * kRetL * out_l[i];
            dry_r[i] += gain * kRetR * out_r[i];
        }
    }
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
    const int part_curve = part_level_curve(ch);
    for (auto& voice : voices_) {
        if (!voice.active || voice.channel != ch) {
            continue;
        }
        const int base_level = clamp_int(
            voice.setup_level_base + part_curve, 0, 255);
        voice.dry_base_level = base_level;
        // CC10 shifts the setup pan position by (value - 64), saturating at
        // the outer endpoints; the pan attenuation table then replaces the
        // equal-power mix used by the old approximation.
        const int pan_position = clamp_int(
            voice.base_pan_position + (p.pan - 64), 1, 127);
        int pan_left = 8 +
            static_cast<int>(sgp2::kSgp2PanAttenuation[pan_position]) +
            static_cast<int>(sgp2::kSgp2PanAttenuation[64]);
        int pan_right = 8 +
            static_cast<int>(sgp2::kSgp2PanAttenuation[128 - pan_position]) +
            static_cast<int>(sgp2::kSgp2PanAttenuation[64]);
        pan_left = clamp_int(pan_left, 0, 255);
        pan_right = clamp_int(pan_right, 0, 255);
        voice.dry_level_l = voice.dry_base_level + 8 + pan_left;
        voice.dry_level_r = voice.dry_base_level + 8 + pan_right;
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
    double semitones = bend_semitones;
    if (voice.channel >= 0 && voice.channel < kPartCount) {
        const Part& p = parts_[static_cast<size_t>(voice.channel)];
        semitones += static_cast<double>(p.coarse_tune_semitones) +
                     static_cast<double>(p.fine_tune_cents) / 100.0;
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
    voice.pitch_ratio = voice.base_ratio *
        std::pow(2.0, semitones / 12.0) *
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

void Sgp2Engine::update_lfo_tick(Voice& voice) {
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
    const int leaf0 = voice.lfo_leaf0;
    const int sensitivity = leaf0 >= 64 ? 96 : (leaf0 * 96 + 35) / 70;
    const int curve3 =
        clamp_int((p.mod_curve3 * sensitivity) / 127, 0, 1280);
    const int offset0 = static_cast<int>(
        (static_cast<int64_t>(curve3) * 4096) / 75);
    const int curve5 = clamp_int((p.mod_curve5 * 64) / 127, 0, 64);
    const int offset1 = curve5 << 12;
    const int curve4 = clamp_int((p.mod_curve4 * 4800) / 127, 0, 4800);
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
    const double depth_b = voice.lfo_depth_fade[1]
        ? fade * voice.lfo_depth_fixed[1]
        : voice.lfo_depth_fixed[1];
    const double depth_c = voice.lfo_depth_fade[2]
        ? fade * voice.lfo_depth_fixed[2]
        : voice.lfo_depth_fixed[2];
    int v13 = static_cast<int>(depth_a) + offset0;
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
    if (!voice.releasing) {
        voice.releasing = true;
        voice.sustained = false;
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

Sgp2Engine::Voice* Sgp2Engine::allocate_voice() {
    for (auto& voice : voices_) {
        if (!voice.active) {
            return &voice;
        }
    }
    int active_count = 0;
    for (const auto& voice : voices_) {
        if (voice.active) {
            ++active_count;
        }
    }
    if (active_count < polyphony_) {
        return nullptr;
    }
    Voice* oldest = nullptr;
    for (auto& voice : voices_) {
        if (!voice.active) {
            continue;
        }
        if (oldest == nullptr || voice.age < oldest->age) {
            oldest = &voice;
        }
    }
    if (oldest != nullptr) {
        *oldest = Voice{};
    }
    return oldest;
}

bool Sgp2Engine::start_zone_voice(int channel, int note, int velocity,
                                  const sgp2::EntryMatch& match) {
    if (match.voice_index >= metadata_.voices.size()) {
        return false;
    }
    const sgp2::Voice& voice_meta = metadata_.voices[match.voice_index];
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
    Voice* voice = allocate_voice();
    if (voice == nullptr) {
        return false;
    }
    *voice = Voice{};
    voice->active = true;
    voice->channel = clamp_channel(channel);
    voice->note = clamp_note(note);
    voice->velocity = velocity < 1 ? 1 : (velocity > 127 ? 127 : velocity);
    voice->age = next_age_++;
    voice->sample_index = param.sample_index;
    voice->key = key;
    voice->start_frame = start_frame;
    voice->end_frame = end_frame;
    // Voice header +1 selects the percussion/drum playback path. It is a
    // property of the resolved voice (bank 127/120 kits, SFX kits), not of
    // the MIDI channel: reference SGP2 plays bank 127 kits identically on
    // every channel, and bank 0 on channel 10 as a melodic voice.
    const bool drum_voice = voice_meta.field1 != 0;
    const bool one_shot = rec.one_shot;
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
    // element+260/voice+316: sample byte3 contributes a small pitch term.
    cents += static_cast<double>(signed7(rec.pitch_byte3)) * 1.171875;
    voice->base_ratio = std::pow(2.0, cents / 1200.0);
    voice->pitch_ratio = voice->base_ratio;
    voice->ignore_note_off = drum_voice;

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
        const int raw_attack = sub[1];
        const int attack_index = clamp_int(raw_attack, 0, 126);
        const int decay1_index = clamp_int(sub[2], 1, 127);
        const int decay2_index = clamp_int(sub[3], 1, 127);
        const int release_index = clamp_int(sub[5], 1, 127);
        const int initial_level =
            raw_attack > 127 ? sub[8] : sub[7];
        const double rate_scale =
            static_cast<double>(sample_rate_) / 44100.0;
        auto scaled_rate = [&](uint32_t rate) {
            return std::max(1, static_cast<int>(std::lround(rate * rate_scale)));
        };
        voice->eg_available = true;
        voice->eg_state = (initial_level == sub[8]) ? 0 : 1;
        voice->eg_level = initial_level << 12;
        voice->eg_delay = 0x80000;
        voice->eg_attack_target = static_cast<int>(sub[8]) << 12;
        voice->eg_decay_target = static_cast<int>(sub[9]) << 12;
        voice->eg_sustain_target = static_cast<int>(sub[10]) << 12;
        voice->eg_attack_rate =
            scaled_rate(sgp2::kSgp2AttackRate[attack_index]);
        voice->eg_decay1_rate =
            scaled_rate(sgp2::kSgp2DecayRate[decay1_index]);
        voice->eg_decay2_rate =
            scaled_rate(sgp2::kSgp2DecayRate[decay2_index]);
        voice->eg_release_rate =
            scaled_rate(sgp2::kSgp2ReleaseRate[release_index]);
        voice->eg_release2_rate = scaled_rate(
            sgp2::kSgp2DecayRate[clamp_int(sub[4], 0, 127)]);
        voice->eg_special_rate = scaled_rate(12288u);
        voice->eg_special_state = sub[4] == 0 ? 7 : 6;
        voice->eg_decay1_index = decay1_index;
        voice->eg_decay2_index = decay2_index;
        // sub_10030600/sub_10030740 flags: attack-rate setup always arms the
        // linear gain slope correction; release indexes >= 96 use state 9.
        voice->eg_attack_slope_flag = true;
        voice->eg_release_high = release_index >= 96;
        voice->eg_release_slope_flag = release_index >= 96;
        voice->eg_attack_slope = 0.0;
        voice->eg_attack_intercept = 1.0;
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
        voice->lfo_leaf0 = static_cast<int>(lf[0]);
        const int period_index = clamp_int(lf[1], 0, 95);
        const int period = sgp2::kSgp2LfoPeriod[period_index];
        voice->lfo_base_period = period;
        voice->lfo_phase_inc = sgp2_lfo_phase_increment(period, sample_rate_);
        uint32_t phase0 = 0;
        if ((lf[0] & 0x40u) != 0) {
            const int angle = sgp2::kSgp2LfoPhaseTable[lf[2] & 0x0Fu];
            phase0 = static_cast<uint32_t>(
                (static_cast<int64_t>(angle) << 20) / 360) & 0xFFFFFu;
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
        voice->lfo_depth_fixed[0] = 0;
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
        update_lfo_tick(*voice);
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
            const uint16_t vel_curve =
                static_cast<uint16_t>(fd[12] | (fd[13] << 8));
            if (vel_curve != 0xFFFFu) {
                const uint8_t v = metadata_.curve_byte(
                    vel_curve, static_cast<uint8_t>(voice->velocity));
                if (v != 0) {
                    const int n = (static_cast<int>(fd[18]) & 0xF) + 1;
                    filter_mod += (75 * n * level_curve_value(v)) / 16;
                }
            }
            // Part CC74 adds a linear +-4800 cutoff offset centered at 64;
            // value 127 maps to the full +4800 endpoint.
            const Part& filter_part =
                parts_[static_cast<size_t>(voice->channel)];
            const int cc74 = clamp_int(filter_part.filter_cutoff, 0, 127);
            const int cc74_eff = cc74 == 127 ? 128 : cc74;
            const int cutoff_offset =
                clamp_int((cc74_eff - 64) * 75, -4800, 4800);
            const int cutoff_hz =
                std::clamp(base_cut + filter_mod + cutoff_offset, 4800, 19200);
            voice->filter_cutoff_hz = static_cast<double>(cutoff_hz);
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
                const int cc71 = clamp_int(filter_part.filter_resonance, 0, 127);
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
                voice->filter_start_target =
                    static_cast<int>(sample_rate_ * 0.03);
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

bool Sgp2Engine::note_on(int channel, int note, int velocity,
                         int bank_msb, int bank_lsb, int program) {
    if (!ready_ || velocity <= 0) {
        return false;
    }
    const int ch = clamp_channel(channel);
    const int n = clamp_note(note);
    Part& p = parts_[static_cast<size_t>(ch)];
    // Bank-select changes are pending until a program change commits the
    // patch. Reference SGP2 keeps the previously resolved voice when only
    // CC0/CC32 changes; note_on arguments mirror that raw bank state.
    if (bank_msb >= 0) {
        p.bank_msb = bank_msb & 0x7F;
    }
    if (bank_lsb >= 0) {
        p.bank_lsb = bank_lsb & 0x7F;
    }
    (void)program;
    // A silent patch committed by program_change stays silent; bank select
    // by itself never re-resolves the sounding voice.
    if (!p.active_voice_valid) {
        return false;
    }
    const uint16_t voice_index = p.active_voice;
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
    bool started = false;
    std::array<uint32_t, 4> seen{};
    size_t seen_count = 0;
    for (const auto& match : matches) {
        // Zone entries are layer alternatives; avoid double-triggering an
        // identical parameter record when several layers resolve together.
        const sgp2::ZoneEntry& entry =
            metadata_.voices[match.voice_index].groups[match.group_index].entries[match.entry_index];
        bool duplicate = false;
        for (size_t i = 0; i < seen_count; ++i) {
            if (seen[i] == entry.param_index) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) {
            continue;
        }
        if (seen_count < seen.size()) {
            seen[seen_count++] = entry.param_index;
        }
        if (start_zone_voice(ch, n, velocity, match)) {
            started = true;
        }
        if (seen_count >= 4) {
            break;
        }
    }
    return started;
}

void Sgp2Engine::note_off(int channel, int note) {
    if (!ready_) {
        return;
    }
    const int ch = clamp_channel(channel);
    const int n = clamp_note(note);
    const bool sustain = parts_[static_cast<size_t>(ch)].sustain;
    for (auto& voice : voices_) {
        if (!voice.active || voice.channel != ch || voice.note != n) {
            continue;
        }
        if (voice.ignore_note_off) {
            continue;
        }
        if (sustain) {
            voice.sustained = true;
        } else {
            release_voice(voice);
        }
    }
}

void Sgp2Engine::all_notes_off() {
    for (int ch = 0; ch < kPartCount; ++ch) {
        all_notes_off(ch);
    }
}

void Sgp2Engine::all_notes_off(int channel) {
    if (!ready_) {
        return;
    }
    const int ch = clamp_channel(channel);
    for (auto& voice : voices_) {
        if (voice.active && voice.channel == ch) {
            release_voice(voice);
        }
    }
}

void Sgp2Engine::all_sound_off() {
    voices_ = {};
}

void Sgp2Engine::all_sound_off(int channel) {
    if (!ready_) {
        return;
    }
    const int ch = clamp_channel(channel);
    for (auto& voice : voices_) {
        if (voice.active && voice.channel == ch) {
            voice = Voice{};
        }
    }
}

void Sgp2Engine::program_change(int channel, int program) {
    if (!ready_) {
        return;
    }
    const int ch = clamp_channel(channel);
    Part& p = parts_[static_cast<size_t>(ch)];
    // Bank select is pending until the program change commits the active
    // patch. Invalid drum/configuration combinations use the reference
    // capital-tone fallback slots (see resolve_part_patch).
    resolve_part_patch(p, p.bank_msb, p.bank_lsb, program & 0x7F);
}

void Sgp2Engine::apply_registered_parameter(int channel) {
    const int ch = clamp_channel(channel);
    Part& p = parts_[static_cast<size_t>(ch)];
    const int msb = p.data_entry_msb;
    const int lsb = p.data_entry_lsb;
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
    }
}

void Sgp2Engine::control_change(int channel, int cc, int value) {
    if (!ready_) {
        return;
    }
    const int ch = clamp_channel(channel);
    const int v = std::clamp(value, 0, 127);
    Part& p = parts_[static_cast<size_t>(ch)];
    switch (cc) {
        case 0:
            p.bank_msb = v;
            break;
        case 1:
            p.modulation = v;
            // Default XG MW receive switch maps CC1 to part modulation
            // curve 3 (pitch LFO depth).
            p.mod_curve3 = v;
            break;
        case 6:
            p.data_entry_msb = v;
            apply_registered_parameter(ch);
            break;
        case 38:
            p.data_entry_lsb = v;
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
            break;
        }
        case 100:
            p.rpn_lsb = v;
            break;
        case 101:
            p.rpn_msb = v;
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
            break;
        case 64:
            p.sustain = v >= 64;
            if (!p.sustain) {
                for (auto& voice : voices_) {
                    if (voice.active && voice.channel == ch && voice.sustained) {
                        release_voice(voice);
                    }
                }
            }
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
            break;
        case 91:
            p.reverb_send = v;
            break;
        case 93:
            p.chorus_send = v;
            break;
        case 94:
            // S-YXG2006LE has no variation effect; CC94 is ignored.
            break;
        case 120:
            all_sound_off(ch);
            break;
        case 121:
            reset_controllers(ch);
            apply_part_gains(ch);
            break;
        case 123:
        case 124:
        case 125:
        case 126:
        case 127:
            all_notes_off(ch);
            break;
        default:
            break;
    }
}

void Sgp2Engine::pitch_bend(int channel, int lsb, int msb) {
    if (!ready_) {
        return;
    }
    const int ch = clamp_channel(channel);
    parts_[static_cast<size_t>(ch)].bend =
        ((msb & 0x7F) << 7) | (lsb & 0x7F);
}

void Sgp2Engine::channel_pressure(int channel, int value) {
    (void)channel;
    (void)value;
}

void Sgp2Engine::poly_aftertouch(int channel, int note, int value) {
    (void)channel;
    (void)note;
    (void)value;
}

void Sgp2Engine::sysex(const std::vector<uint8_t>& bytes) {
    if (!ready_ || bytes.size() < 5 || bytes[0] != 0xF0) {
        return;
    }
    bool reset_parts = false;
    bool gm_reset = false;
    bool gm2_reset = false;
    bool xg_reset = false;
    bool gs_reset = false;
    if (bytes.size() >= 5 && bytes[1] == 0x7E && bytes[3] == 0x09 &&
        (bytes[4] == 0x01 || bytes[4] == 0x03)) {
        reset_parts = true;  // GM / GM2 reset
        if (bytes[4] == 0x03) {
            gm2_reset = true;
        } else {
            gm_reset = true;
        }
    } else if (bytes.size() >= 8 && bytes[1] == 0x43 && bytes[2] == 0x10 &&
               bytes[3] == 0x4C && bytes[4] == 0x00 && bytes[5] == 0x00 &&
               bytes[6] == 0x7E && bytes[7] == 0x00) {
        reset_parts = true;  // XG System On reset
        xg_reset = true;
    } else if (bytes.size() >= 10 && bytes[1] == 0x41) {
        reset_parts = true;  // GS reset
        gs_reset = true;
    } else if (bytes.size() >= 4 && bytes[1] == 0x41 && bytes[2] == 0x10 &&
               bytes[3] == 0x42) {
        reset_parts = true;
        gs_reset = true;
    }
    if (!reset_parts) {
        // XG parameter change: F0 43 1n 4C hh mm ll dd... F7.  Address
        // 02 01 00..7F is the Effect1 block; apply type and parameter edits.
        if (bytes.size() >= 9 && bytes[1] == 0x43 && bytes[3] == 0x4C) {
            const int hh = bytes[4];
            const int mm = bytes[5];
            const int ll = bytes[6];
            const size_t data_end = bytes.back() == 0xF7
                ? bytes.size() - 1 : bytes.size();
            if (hh == 0x02 && mm == 0x01 && ll < 0x80) {
                for (size_t i = 7, off = static_cast<size_t>(ll);
                     i < data_end && off < effect1_params_.size();
                     ++i, ++off) {
                    effect1_params_[off] = bytes[i] & 0x7Fu;
                }
                apply_effect1_parameters();
            }
        }
        return;
    }
    voices_ = {};
    reset_all_parts();
    reset_effect1_parameters();
    reset_reverb();
    reset_chorus();
    // SGP2 uses bank MSB 127 for GM/XG channel-10 drums, but selects the
    // GM2/GS drum bank (bank MSB 120) after GM2 and GS resets.
    if (gm2_reset || gs_reset) {
        commit_part_patch(parts_[9], 120, 0, 0);
    } else if (gm_reset || xg_reset) {
        commit_part_patch(parts_[9], 0x7F, 0, 0);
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
    // 4-point Catmull-Rom interpolation (reference SGP2 uses a windowed
    // interpolation table; cubic avoids linear interpolation's HF loss).
    const double xm1 = read(static_cast<ptrdiff_t>(i0) - 1);
    const double x0 = read(static_cast<ptrdiff_t>(i0));
    const double x1 = read(static_cast<ptrdiff_t>(i0) + 1);
    const double x2 = read(static_cast<ptrdiff_t>(i0) + 2);
    const double a0 = -0.5 * xm1 + 1.5 * x0 - 1.5 * x1 + 0.5 * x2;
    const double a1 = xm1 - 2.5 * x0 + 2.0 * x1 - 0.5 * x2;
    const double a2 = -0.5 * xm1 + 0.5 * x1;
    const double a3 = x0;
    return ((a0 * frac + a1) * frac + a2) * frac + a3;
}

bool Sgp2Engine::render_block(int frames, int16_t* stereo_pcm, int ratio) {
    (void)ratio;
    if (frames <= 0 || stereo_pcm == nullptr) {
        return false;
    }
    if (!ready_) {
        std::fill(stereo_pcm, stereo_pcm + static_cast<size_t>(frames) * 2, int16_t{0});
        return false;
    }

    // Update per-block pitch, filter, and gain state before rendering.
    for (auto& voice : voices_) {
        if (!voice.active) {
            continue;
        }
        const Part& p = parts_[static_cast<size_t>(voice.channel)];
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
            for (size_t slot = 0; slot < voices_.size(); ++slot) {
                // sub_10036B00 advances the shared LFO source once per one
                // of the 64 voice slots, then ticks the active slot.
                step_lfo_shared_source();
                auto& voice = voices_[slot];
                if (!voice.active) {
                    continue;
                }
                if (voice.filter_start_counter <
                    voice.filter_start_target) {
                    voice.filter_start_counter += 64;
                    if (voice.filter_start_counter >
                        voice.filter_start_target) {
                        voice.filter_start_counter =
                            voice.filter_start_target;
                    }
                }
                voice.filter_gate =
                    voice.filter_start_counter <
                    voice.filter_start_target;
                update_lfo_tick(voice);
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
                    if (voice.lfo_amp_output != 0) {
                        const int mod_level = clamp_int(
                            voice.eg_level + voice.lfo_amp_output,
                            0, 0xFFFFF);
                        voice.eg_gain_curr = level_to_gain(mod_level);
                    }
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
            if (!voice.loop && voice.position >= voice.end_frame) {
                voice = Voice{};
                continue;
            }
            if (voice.eg_available && voice.eg_releasing &&
                voice.eg_level >= 0x100000) {
                voice = Voice{};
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
                voice = Voice{};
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
                        voice = Voice{};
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
            const double ll = contribution * voice.pan_l;
            const double rr = contribution * voice.pan_r;
            left += ll;
            right += rr;
            // Reference CC91 mono reverb send (bus 1 average of the stereo
            // bus gains): replace the dry bus offset 8 with the send
            // attenuation table value.
            const int reverb_atten = sgp2::kSgp2SendAttenuation[
                static_cast<size_t>(std::clamp(vp.reverb_send, 0, 127))];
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
            const int send_atten = sgp2::kSgp2SendAttenuation[
                static_cast<size_t>(std::clamp(vp.chorus_send, 0, 127))];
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
        process_chorus_chunk(chunk_dry_l, chunk_dry_r,
                             chorus_in_l, chorus_in_r);
        process_reverb_chunk(chunk_dry_l, chunk_dry_r, reverb_in);
        for (int f = 0; f < chunk_len; ++f) {
            const double left = std::clamp(chunk_dry_l[f], -1.0, 1.0);
            const double right = std::clamp(chunk_dry_r[f], -1.0, 1.0);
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
