// Portable native playback engine for Yamaha SGP2 / S-YXG2006LE wave data.
//
// This backend is independent of the S-YXG50 NativeEngine: SGP2 uses a
// different metadata format, bank/program layout, root-key/coarse-fine pitch
// convention, setup level/pan curves, and a 32-voice engine with no variation
// effect. Wave PCM is loaded through the shared canonical bank::WaveBank form.
#pragma once

#include "sxg_sgp2.hpp"
#include "sxg_wave_bank.hpp"

#include <array>
#include <cstdint>
#include <vector>

namespace sxg {

class Sgp2Engine {
public:
    Sgp2Engine() = default;

    void configure(const sgp2::Metadata& metadata,
                   const std::vector<uint8_t>& wave_plain,
                   int sample_rate = 44100, int polyphony = 32);
    // Canonical load path shared with NativeEngine. Sgp2Engine owns the bank
    // for the lifetime of playback.
    void configure(const sgp2::Metadata& metadata,
                   bank::WaveBank wave_bank,
                   int sample_rate = 44100, int polyphony = 32);
    const bank::WaveBank& wave_bank() const { return wave_bank_; }
    void set_sample_rate(int rate_hz);
    void set_polyphony(int voices);
    void set_allow_extended_pitch_bend(bool allow) {
        allow_extended_pitch_bend_ = allow;
    }
    bool allow_extended_pitch_bend() const {
        return allow_extended_pitch_bend_;
    }
    int polyphony() const { return polyphony_; }
    int sample_rate() const { return sample_rate_; }
    bool ready() const { return ready_; }

    void reset();
    void reset_all_parts();
    void reset_controllers();
    void reset_controllers(int channel);

    bool note_on(int channel, int note, int velocity,
                 int bank_msb = -1, int bank_lsb = -1, int program = -1);
    void note_off(int channel, int note);
    void all_notes_off();
    void all_notes_off(int channel);
    void all_sound_off();
    void all_sound_off(int channel);
    void program_change(int channel, int program);
    void control_change(int channel, int cc, int value);
    void pitch_bend(int channel, int lsb, int msb);
    void channel_pressure(int channel, int value);
    void poly_aftertouch(int channel, int note, int value);
    void active_sensing() {}
    void sysex(const std::vector<uint8_t>& bytes);

    // Renders stereo signed 16-bit PCM. `ratio` is accepted for source
    // compatibility with NativeEngine::render_block and ignored.
    bool render_block(int frames, int16_t* stereo_pcm, int ratio = 4);

private:
    struct Part {
        int bank_msb = 0;
        int bank_lsb = 0;
        int program = 0;
        int volume = 100;
        int expression = 127;
        int pan = 64;
        int bend = 8192;
        int bend_range_cents = 200;  // RPN 0x00/0x00, default +/-2 semitones
        int coarse_tune_semitones = 0;  // RPN 0x00/0x02 (MSB - 64)
        int fine_tune_cents = 0;        // RPN 0x00/0x01 (14-bit centered)
        int rpn_msb = 0x7F;          // 0x7F/0x7F = null
        int rpn_lsb = 0x7F;
        int data_entry_msb = 0;      // CC6 latch for active RPN
        int data_entry_lsb = 0;      // CC38 latch for active RPN
        int modulation = 0;
        int filter_cutoff = 127;
        int filter_resonance = 0;
        int reverb_send = 40;
        int chorus_send = 0;
        bool sustain = false;
        bool drum = false;
    };

    struct Voice {
        bool active = false;
        bool releasing = false;
        bool sustained = false;
        bool ignore_note_off = false;
        bool loop = false;
        int channel = 0;
        int note = 0;
        int velocity = 0;
        uint32_t age = 0;
        int sample_index = -1;
        uint8_t key = 60;
        double position = 0.0;
        double start_frame = 0.0;
        double end_frame = 0.0;
        double loop_start = 0.0;
        double loop_end = 0.0;
        double loop_length = 0.0;
        double env = 0.0;
        double release_level = 0.0;
        // SGP2 amplitude envelope (element+468..484 built from sub block).
        bool eg_available = false;
        bool eg_releasing = false;
        int eg_state = 0;
        int eg_level = 0;
        int eg_delay = 0x80000;
        int eg_attack_target = 0;
        int eg_decay_target = 0;
        int eg_sustain_target = 0;
        int eg_attack_rate = 0;
        int eg_decay1_rate = 0;
        int eg_decay2_rate = 0;
        int eg_release_rate = 0;
        int eg_release2_rate = 0;
        int eg_special_rate = 0;
        int eg_special_state = 7;
        int eg_decay1_index = 0;
        int eg_decay2_index = 0;
        double eg_gain_prev = 1.0;
        double eg_gain_curr = 1.0;
        double filter_state = 0.0;
        double filter_cutoff_hz = 0.0;
        bool filter_active = false;
        double bq_x1 = 0.0;
        double bq_x2 = 0.0;
        double bq_y1 = 0.0;
        double bq_y2 = 0.0;
        double bq_b0 = 1.0;
        double bq_b1 = 0.0;
        double bq_b2 = 0.0;
        double bq_a1 = 0.0;
        double bq_a2 = 0.0;
        double lfo_phase = 0.0;
        double base_ratio = 1.0;
        double bend_range_cents = 200.0;
        double setup_gain_l = 0.0;
        double setup_gain_r = 0.0;
        double pitch_ratio = 1.0;
        double filter_alpha = 1.0;
        double gain = 0.0;
        double pan_l = 0.70710678;
        double pan_r = 0.70710678;
    };

    static constexpr int kPartCount = 16;
    static constexpr int kMaxVoices = 64;

    int clamp_channel(int channel) const;
    int clamp_note(int note) const;
    Part make_default_part(int channel) const;
    void apply_part_gains(int channel);
    void apply_registered_parameter(int channel);
    void update_voice_pitch(Voice& voice, double bend_semitones);
    void release_voice(Voice& voice);
    Voice* allocate_voice();
    bool start_zone_voice(int channel, int note, int velocity,
                          const sgp2::EntryMatch& match);
    double sample_at(double frame) const;
    void init_reverb();
    void reset_reverb();
    void process_reverb(double in_l, double in_r, double* out_l, double* out_r);

    sgp2::Metadata metadata_{};
    bank::WaveBank wave_bank_;
    const uint8_t* wave_ = nullptr;
    size_t wave_bytes_ = 0;
    int sample_rate_ = 44100;
    int polyphony_ = 32;
    bool ready_ = false;
    bool allow_extended_pitch_bend_ = false;
    uint32_t next_age_ = 1;
    int tick_phase_ = 0;
    std::array<Part, kPartCount> parts_{};
    std::array<Voice, kMaxVoices> voices_{};

    // Lightweight stereo feedback-delay reverb (~Freeverb topology).
    std::array<std::vector<float>, 4> reverb_comb_l_{};
    std::array<std::vector<float>, 4> reverb_comb_r_{};
    std::array<size_t, 4> reverb_comb_pos_l_{};
    std::array<size_t, 4> reverb_comb_pos_r_{};
    std::array<float, 4> reverb_comb_lp_l_{};
    std::array<float, 4> reverb_comb_lp_r_{};
    std::array<std::vector<float>, 2> reverb_ap_l_{};
    std::array<std::vector<float>, 2> reverb_ap_r_{};
    std::array<size_t, 2> reverb_ap_pos_l_{};
    std::array<size_t, 2> reverb_ap_pos_r_{};
};

}  // namespace sxg
