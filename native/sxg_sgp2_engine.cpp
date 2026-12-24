#include "sxg_sgp2_engine.hpp"
#include "sxg_sgp2_eg_tables.hpp"

#include <algorithm>
#include <cmath>

namespace sxg {
namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr double kMasterGain = 0.20;

double clamp01(double v) {
    return v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v);
}

int clamp_int(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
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
    metadata_ = metadata;
    wave_ = wave_plain.empty() ? nullptr : wave_plain.data();
    wave_bytes_ = wave_plain.size();
    sample_rate_ = sample_rate > 0 ? sample_rate : 44100;
    polyphony_ = std::clamp(polyphony, 1, kMaxVoices);
    sample_hz_cache_.assign(metadata_.samples.size(), 0.0);
    ready_ = wave_ != nullptr && wave_bytes_ >= 2;
    init_reverb();
    reset();
}

void Sgp2Engine::set_sample_rate(int rate_hz) {
    if (rate_hz > 0) {
        sample_rate_ = rate_hz;
        init_reverb();
        reset_reverb();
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
    p.drum = clamp_channel(channel) == 9;
    if (p.drum) {
        p.bank_msb = 0x7F;
        p.bank_lsb = 0;
    }
    return p;
}

void Sgp2Engine::reset_all_parts() {
    for (int ch = 0; ch < kPartCount; ++ch) {
        parts_[static_cast<size_t>(ch)] = make_default_part(ch);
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
    p.filter_cutoff = 127;
    p.filter_resonance = 0;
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
    reset_reverb();
}

void Sgp2Engine::init_reverb() {
    static constexpr int kCombL[4] = {1116, 1188, 1277, 1356};
    static constexpr int kCombR[4] = {1139, 1211, 1300, 1379};
    static constexpr int kApL[2] = {556, 441};
    static constexpr int kApR[2] = {579, 464};
    const double scale = static_cast<double>(sample_rate_) / 44100.0;
    auto scaled = [&](int delay) {
        return static_cast<size_t>(std::max(8, static_cast<int>(std::lround(delay * scale))));
    };
    for (size_t i = 0; i < 4; ++i) {
        reverb_comb_l_[i].assign(scaled(kCombL[i]), 0.0f);
        reverb_comb_r_[i].assign(scaled(kCombR[i]), 0.0f);
    }
    for (size_t i = 0; i < 2; ++i) {
        reverb_ap_l_[i].assign(scaled(kApL[i]), 0.0f);
        reverb_ap_r_[i].assign(scaled(kApR[i]), 0.0f);
    }
    reset_reverb();
}

void Sgp2Engine::reset_reverb() {
    for (auto& v : reverb_comb_l_) std::fill(v.begin(), v.end(), 0.0f);
    for (auto& v : reverb_comb_r_) std::fill(v.begin(), v.end(), 0.0f);
    for (auto& v : reverb_ap_l_) std::fill(v.begin(), v.end(), 0.0f);
    for (auto& v : reverb_ap_r_) std::fill(v.begin(), v.end(), 0.0f);
    reverb_comb_pos_l_.fill(0);
    reverb_comb_pos_r_.fill(0);
    reverb_comb_lp_l_.fill(0.0f);
    reverb_comb_lp_r_.fill(0.0f);
    reverb_ap_pos_l_.fill(0);
    reverb_ap_pos_r_.fill(0);
}

void Sgp2Engine::process_reverb(double in_l, double in_r,
                                double* out_l, double* out_r) {
    const float input = static_cast<float>((in_l + in_r) * 0.5);
    const float feedback = 0.90f;
    const float damping = 0.85f;
    auto process_channel = [&](std::array<std::vector<float>, 4>& combs,
                               std::array<size_t, 4>& cpos,
                               std::array<float, 4>& lp,
                               std::array<std::vector<float>, 2>& aps,
                               std::array<size_t, 2>& apos) -> double {
        float sum = 0.0f;
        for (size_t i = 0; i < 4; ++i) {
            auto& buf = combs[i];
            if (buf.empty()) continue;
            const size_t pos = cpos[i];
            const float delayed = buf[pos];
            lp[i] += damping * (delayed - lp[i]);
            buf[pos] = input + lp[i] * feedback;
            cpos[i] = (pos + 1) % buf.size();
            sum += delayed;
        }
        for (size_t i = 0; i < 2; ++i) {
            auto& buf = aps[i];
            if (buf.empty()) continue;
            const size_t pos = apos[i];
            const float delayed = buf[pos];
            const float out = -input + delayed; // Freeverb-style allpass input mixed
            buf[pos] = input + delayed * 0.5f;
            apos[i] = (pos + 1) % buf.size();
            sum += out * 0.5f;
        }
        return static_cast<double>(sum);
    };
    *out_l = process_channel(reverb_comb_l_, reverb_comb_pos_l_,
                             reverb_comb_lp_l_, reverb_ap_l_, reverb_ap_pos_l_);
    *out_r = process_channel(reverb_comb_r_, reverb_comb_pos_r_,
                             reverb_comb_lp_r_, reverb_ap_r_, reverb_ap_pos_r_);
}

void Sgp2Engine::apply_part_gains(int channel) {
    const int ch = clamp_channel(channel);
    const Part& p = parts_[static_cast<size_t>(ch)];
    const double volume = clamp01(static_cast<double>(p.volume) / 127.0);
    const double expression = clamp01(static_cast<double>(p.expression) / 127.0);
    const double pan = clamp01(static_cast<double>(p.pan) / 127.0);
    const double angle = pan * (kPi * 0.5);
    const double pan_l = std::cos(angle);
    const double pan_r = std::sin(angle);
    for (auto& voice : voices_) {
        if (!voice.active || voice.channel != ch) {
            continue;
        }
        // SGP2's velocity response is close to a linear dB law (~0.20 dB per
        // velocity step) rather than a fixed power curve.
        const double vel_db =
            static_cast<double>(voice.velocity - 100) * 0.20;
        const double vel_gain = 0.70 * std::pow(10.0, vel_db / 20.0);
        voice.gain = kMasterGain * vel_gain * volume * expression;
        voice.pan_l = pan_l;
        voice.pan_r = pan_r;
        // A simple one-pole low-pass controlled by CC74. CC74 at 127 is open.
        if (p.filter_cutoff >= 127) {
            voice.filter_alpha = 1.0;
        } else {
            const double cutoff_hz =
                120.0 * std::pow(2.0, static_cast<double>(p.filter_cutoff) * 7.0 / 127.0);
            const double clamped =
                std::min(cutoff_hz, sample_rate_ * 0.45);
            const double alpha =
                1.0 - std::exp(-2.0 * kPi * clamped / static_cast<double>(sample_rate_));
            voice.filter_alpha = clamp01(alpha);
        }
    }
}

void Sgp2Engine::update_voice_pitch(Voice& voice, double bend_semitones) {
    double note = static_cast<double>(voice.key) + bend_semitones;
    if (voice.channel >= 0 && voice.channel < kPartCount) {
        const Part& p = parts_[static_cast<size_t>(voice.channel)];
        if (p.modulation > 0) {
            const double depth = static_cast<double>(p.modulation) / 127.0 * 0.5;
            note += std::sin(voice.lfo_phase) * depth;
        }
    }
    const double target_hz = 440.0 * std::pow(2.0, (note - 69.0) / 12.0);
    if (voice.natural_hz > 1.0) {
        voice.pitch_ratio = target_hz / voice.natural_hz;
    } else {
        voice.pitch_ratio = 1.0;
    }
}

double Sgp2Engine::sample_natural_hz(size_t sample_index) {
    if (sample_index >= metadata_.samples.size() || wave_ == nullptr) {
        return 440.0;
    }
    if (sample_index < sample_hz_cache_.size() &&
        sample_hz_cache_[sample_index] > 0.0) {
        return sample_hz_cache_[sample_index];
    }
    static constexpr int kMaxFrames = 4096;
    const sgp2::SampleRecord& rec = metadata_.samples[sample_index];
    const int64_t start_frame = std::max<int64_t>(0, rec.start_byte() / 2);
    const int64_t end_frame = std::min<int64_t>(
        static_cast<int64_t>(wave_bytes_ / 2),
        static_cast<int64_t>(rec.end_byte() / 2));
    const int frames = static_cast<int>(
        std::min<int64_t>(kMaxFrames, std::max<int64_t>(0, end_frame - start_frame)));
    if (frames < 32) {
        sample_hz_cache_[sample_index] = 440.0;
        return 440.0;
    }
    std::vector<double> x(static_cast<size_t>(frames), 0.0);
    double mean = 0.0;
    for (int i = 0; i < frames; ++i) {
        const size_t off = static_cast<size_t>(start_frame + i) * 2;
        const int16_t v = static_cast<int16_t>(
            static_cast<uint16_t>(wave_[off]) |
            (static_cast<uint16_t>(wave_[off + 1]) << 8));
        x[static_cast<size_t>(i)] = static_cast<double>(v);
        mean += static_cast<double>(v);
    }
    mean /= static_cast<double>(frames);
    double energy = 0.0;
    for (double& v : x) {
        v -= mean;
        energy += v * v;
    }
    double freq = 440.0;
    if (energy > 1.0) {
        // Prefer the fundamental: search the musically relevant period range
        // (~30 Hz..2 kHz) and pick the strongest autocorrelation peak.
        const int min_lag = std::max(22, 44100 / 2000);
        const int max_lag = std::min(frames - 2, 1470);
        std::vector<double> ac;
        if (max_lag > min_lag) {
            ac.resize(static_cast<size_t>(max_lag - min_lag + 1), 0.0);
            for (int lag = min_lag; lag <= max_lag; ++lag) {
                double sum = 0.0;
                for (int i = 0; i + lag < frames; ++i) {
                    sum += x[static_cast<size_t>(i)] *
                           x[static_cast<size_t>(i + lag)];
                }
                ac[static_cast<size_t>(lag - min_lag)] = sum / energy;
            }
            int best = -1;
            double best_corr = 0.0;
            for (int i = 1; i + 1 < static_cast<int>(ac.size()); ++i) {
                if (ac[static_cast<size_t>(i)] >= ac[static_cast<size_t>(i - 1)] &&
                    ac[static_cast<size_t>(i)] >= ac[static_cast<size_t>(i + 1)] &&
                    ac[static_cast<size_t>(i)] > best_corr) {
                    best_corr = ac[static_cast<size_t>(i)];
                    best = i;
                }
            }
            if (best >= 0) {
                double delta = 0.0;
                if (best > 0 && best + 1 < static_cast<int>(ac.size())) {
                    const double a0 = ac[static_cast<size_t>(best - 1)];
                    const double a1 = ac[static_cast<size_t>(best)];
                    const double a2 = ac[static_cast<size_t>(best + 1)];
                    const double denom = a0 - 2.0 * a1 + a2;
                    if (denom != 0.0) {
                        delta = std::clamp(0.5 * (a0 - a2) / denom, -0.5, 0.5);
                    }
                }
                const double lag = static_cast<double>(min_lag + best) + delta;
                if (lag > 1.0) {
                    freq = 44100.0 / lag;
                }
            }
        }
    }
    if (freq < 25.0 || freq > 5000.0) {
        freq = 440.0;
    }
    if (sample_index < sample_hz_cache_.size()) {
        sample_hz_cache_[sample_index] = freq;
    }
    return freq;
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
            // SGP2 switches directly to the final release state and ramps the
            // attenuation level to silence using the release rate table.
            voice.eg_releasing = true;
            voice.eg_state = 8;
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
                                  uint8_t key, uint32_t param_index) {
    if (param_index >= metadata_.params.size()) {
        return false;
    }
    const sgp2::ParamRecord& param = metadata_.params[param_index];
    const sgp2::SampleRecord* rec = metadata_.sample(param.sample_index);
    if (rec == nullptr) {
        return false;
    }
    const int64_t start_byte = rec->start_byte();
    const uint64_t end_byte = rec->end_byte();
    if (start_byte < 0 || end_byte <= static_cast<uint64_t>(start_byte)) {
        return false;
    }
    const double start_frame = static_cast<double>(start_byte / 2);
    const double end_frame = std::min<double>(
        static_cast<double>(end_byte) * 0.5,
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
    voice->natural_hz = sample_natural_hz(param.sample_index);
    voice->start_frame = start_frame;
    voice->end_frame = end_frame;
    const bool drum_part = parts_[static_cast<size_t>(voice->channel)].drum;
    voice->loop = false;
    if (!drum_part && rec->loop_samples >= 16 && voice->natural_hz > 1.0) {
        const double anchor_frame =
            static_cast<double>(rec->anchor_byte() / 2);
        const double raw_period = 44100.0 / voice->natural_hz;
        const double available = static_cast<double>(rec->loop_samples);
        const double cycles = std::floor(available / raw_period);
        // Prefer an integer number of cycles when the stored loop region spans
        // one or more periods; short loops (< one period) still loop the full
        // stored post-anchor region, as the reference engine does.
        const double loop_len = cycles >= 1.0
            ? cycles * raw_period : available;
        if (loop_len >= 1.0) {
            voice->loop = true;
            voice->loop_start = std::clamp(anchor_frame, start_frame, end_frame);
            voice->loop_end = std::min(end_frame, voice->loop_start + loop_len);
            voice->loop_length = voice->loop_end - voice->loop_start;
            if (voice->loop_length < 1.0) {
                voice->loop = false;
            }
        }
    }
    voice->position = start_frame;
    voice->env = 0.0;
    voice->filter_state = 0.0;
    voice->lfo_phase = 0.0;
    const double target_hz =
        440.0 * std::pow(2.0, (static_cast<double>(key) - 69.0) / 12.0);
    voice->base_ratio = target_hz / voice->natural_hz;
    voice->pitch_ratio = voice->base_ratio;
    voice->ignore_note_off = drum_part;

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
        voice->eg_gain_prev = level_to_gain(voice->eg_level);
        voice->eg_gain_curr = voice->eg_gain_prev;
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
    if (bank_msb >= 0) {
        p.bank_msb = bank_msb & 0x7F;
    }
    if (bank_lsb >= 0) {
        p.bank_lsb = bank_lsb & 0x7F;
    }
    if (program >= 0) {
        p.program = program & 0x7F;
    }
    uint16_t voice_index = 0;
    if (!metadata_.lookup_voice(static_cast<uint8_t>(p.bank_msb),
                                static_cast<uint8_t>(p.bank_lsb),
                                static_cast<uint8_t>(p.program),
                                &voice_index)) {
        if (!metadata_.lookup_voice(0, 0, static_cast<uint8_t>(p.program),
                                    &voice_index)) {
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
        if (start_zone_voice(ch, n, velocity, match.key, entry.param_index)) {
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
    parts_[static_cast<size_t>(ch)].program = program & 0x7F;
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
            p.filter_resonance = v;  // reserved for the full SGP2 filter port
            break;
        case 74:
            p.filter_cutoff = v;
            apply_part_gains(ch);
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
        return;
    }
    voices_ = {};
    reset_all_parts();
    reset_reverb();
    // SGP2 uses bank MSB 127 for GM/XG channel-10 drums, but selects the
    // GM2/GS drum bank (bank MSB 120) after GM2 and GS resets.
    if (gm2_reset || gs_reset) {
        parts_[9].bank_msb = 120;
        parts_[9].bank_lsb = 0;
        parts_[9].program = 0;
    } else if (gm_reset || xg_reset) {
        parts_[9].bank_msb = 0x7F;
        parts_[9].bank_lsb = 0;
        parts_[9].program = 0;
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
            (static_cast<double>(p.bend) - 8192.0) / 8192.0 * 2.0;
        update_voice_pitch(voice, bend_semitones);
    }

    const double attack_step = 1.0 / std::max(1.0, 0.003 * sample_rate_);
    const double release_step = 1.0 / std::max(1.0, 0.060 * sample_rate_);
    const double lfo_step = 2.0 * kPi * 5.5 / static_cast<double>(sample_rate_);

    auto transition_eg = [](Voice& v) {
        auto special_state = [&]() { return v.eg_special_state; };
        if (v.eg_state == 0 || v.eg_state == 1) {
            if (v.eg_attack_target == v.eg_decay_target) {
                if (v.eg_decay1_index == 127) {
                    if (v.eg_decay_target == v.eg_sustain_target) {
                        v.eg_state = v.eg_decay2_index == 127
                            ? special_state() : 4;
                    } else {
                        v.eg_state = 5;
                    }
                } else {
                    v.eg_state = 2;
                }
            } else {
                v.eg_state = 3;
            }
        } else if (v.eg_state == 2 || v.eg_state == 3) {
            if (v.eg_decay_target == v.eg_sustain_target) {
                v.eg_state = v.eg_decay2_index == 127
                    ? special_state() : 4;
            } else {
                v.eg_state = 5;
            }
        } else if (v.eg_state == 4 || v.eg_state == 5) {
            v.eg_state = special_state();
        } else if (v.eg_state == 6 || v.eg_state == 7) {
            v.eg_state = 8;
        }
    };

    auto update_eg_tick = [&](Voice& v) {
        if (!v.eg_available) {
            return;
        }
        v.eg_gain_prev = v.eg_gain_curr;
        switch (v.eg_state) {
            case 0:
                if (ramp_level(v.eg_delay, 0, v.eg_attack_rate)) {
                    transition_eg(v);
                }
                break;
            case 1:
                if (ramp_level(v.eg_level, v.eg_attack_target,
                               v.eg_attack_rate)) {
                    transition_eg(v);
                }
                break;
            case 2:
                if (ramp_level(v.eg_delay, 0, v.eg_decay1_rate)) {
                    transition_eg(v);
                }
                break;
            case 3:
                if (ramp_level(v.eg_level, v.eg_decay_target,
                               v.eg_decay1_rate)) {
                    transition_eg(v);
                }
                break;
            case 4:
                if (ramp_level(v.eg_delay, 0, v.eg_decay2_rate)) {
                    transition_eg(v);
                }
                break;
            case 5:
                if (ramp_level(v.eg_level, v.eg_sustain_target,
                               v.eg_decay2_rate)) {
                    transition_eg(v);
                }
                break;
            case 6:
                ramp_level(v.eg_level, 0x100000, v.eg_release2_rate);
                break;
            case 7:
                ramp_level(v.eg_level, v.eg_sustain_target,
                           v.eg_special_rate);
                break;
            case 8:
            case 9:
                if (ramp_level(v.eg_level, 0x100000,
                               v.eg_release_rate)) {
                    v.eg_level = 0x100000;
                }
                break;
            case 10:
                if (ramp_level(v.eg_level, v.eg_attack_target,
                               v.eg_attack_rate)) {
                    transition_eg(v);
                }
                break;
            case 11:
                if (ramp_level(v.eg_level, v.eg_decay_target,
                               v.eg_decay1_rate)) {
                    transition_eg(v);
                }
                break;
            case 12:
                if (ramp_level(v.eg_level, v.eg_sustain_target,
                               v.eg_decay2_rate)) {
                    transition_eg(v);
                }
                break;
            default:
                break;
        }
        v.eg_gain_curr = level_to_gain(v.eg_level);
    };

    for (int f = 0; f < frames; ++f) {
        double reverb_in_l = 0.0;
        double reverb_in_r = 0.0;
        if (tick_phase_ == 0) {
            for (auto& voice : voices_) {
                if (voice.active && voice.eg_available) {
                    update_eg_tick(voice);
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
            if (voice.filter_alpha < 1.0) {
                voice.filter_state +=
                    voice.filter_alpha * (sample - voice.filter_state);
                sample = voice.filter_state;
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
            if (voice.lfo_phase >= 2.0 * kPi) {
                voice.lfo_phase -= 2.0 * kPi;
            }
            const double contribution = sample * amp * voice.gain;
            const Part& vp = parts_[static_cast<size_t>(voice.channel)];
            const double send =
                static_cast<double>(std::clamp(vp.reverb_send, 0, 127)) / 127.0;
            const double ll = contribution * voice.pan_l;
            const double rr = contribution * voice.pan_r;
            left += ll;
            right += rr;
            // SGP2 default reverb send is 40; keep wet gain subtle so dry
            // level stays close to the reference while releasing tails exist.
            reverb_in_l += ll * send;
            reverb_in_r += rr * send;
            voice.position += voice.pitch_ratio;
            voice.lfo_phase += lfo_step;
        }
        double wet_l = 0.0;
        double wet_r = 0.0;
        process_reverb(reverb_in_l, reverb_in_r, &wet_l, &wet_r);
        left += wet_l * 0.10;
        right += wet_r * 0.10;
        tick_phase_ = (tick_phase_ + 1) & 63;
        left = std::clamp(left, -1.0, 1.0);
        right = std::clamp(right, -1.0, 1.0);
        stereo_pcm[f * 2] = static_cast<int16_t>(std::lround(left * 32767.0));
        stereo_pcm[f * 2 + 1] = static_cast<int16_t>(std::lround(right * 32767.0));
    }
    return true;
}

}  // namespace sxg
