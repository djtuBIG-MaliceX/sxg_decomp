// Portable native playback engine for Yamaha SGP2 / S-YXG2006LE wave data.
//
// This backend is independent of the S-YXG50 NativeEngine: SGP2 uses a
// different metadata format, bank/program layout, root-key/coarse-fine pitch
// convention, setup level/pan curves, and a 32-voice engine with no variation
// effect. Wave PCM is loaded through the shared canonical bank::WaveBank form.
#pragma once

#include "sxg_plugin_bus.hpp"
#include "sxg_sgp2.hpp"
#include "sxg_sgp2_effect.hpp"
#include "sxg_wave_bank.hpp"

#include <array>
#include <cstdint>
#include <vector>

namespace sxg {

class Sgp2Engine {
public:
    Sgp2Engine();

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
    // XG/GM default keeps the default drum part (MIDI channel 10) on the
    // drum bank when CC0/32 Bank Select requests a melodic bank. Set true
    // to opt in to melodic bank selection on channel 10.
    void set_xg_channel10_melodic_bank_select(bool allow) {
        xg_channel10_melodic_bank_select_ = allow;
    }
    bool xg_channel10_melodic_bank_select() const {
        return xg_channel10_melodic_bank_select_;
    }
    // Mono legato portamento fix: when true (default), mono mode with
    // portamento retunes the active shared voice in place on Note On and
    // Note Off held-key restores. When false, reproduce the original/VST
    // behavior where mono voice allocation is bypassed while portamento is
    // active, so gliding notes allocate new voices like polyphonic
    // portamento. Poly mode is unaffected.
    void set_fix_broken_legato_porta(bool fix) {
        fix_broken_legato_porta_ = fix;
    }
    bool fix_broken_legato_porta() const {
        return fix_broken_legato_porta_;
    }
    // Original driver/VST effect enables (all default enabled). SGP2 has no
    // variation audio chain; variation_enabled_ gates the external variation
    // bus plane and is retained for interface parity.
    void set_reverb_enabled(bool enabled) {
        reverb_enabled_ = enabled;
        effect_.set_reverb_enabled(enabled);
    }
    bool reverb_enabled() const { return reverb_enabled_; }
    void set_chorus_enabled(bool enabled) {
        chorus_enabled_ = enabled;
        effect_.set_chorus_enabled(enabled);
    }
    bool chorus_enabled() const { return chorus_enabled_; }
    void set_variation_enabled(bool enabled) {
        variation_enabled_ = enabled;
    }
    bool variation_enabled() const { return variation_enabled_; }
    int active_voice_count() const {
        int count = 0;
        for (const auto& voice : voices_) {
            if (voice.active) ++count;
        }
        return count;
    }
    int active_voice_count(int channel, int note) const {
        const int ch = clamp_channel(channel);
        const int n = clamp_note(note);
        int count = 0;
        for (const auto& voice : voices_) {
            if (voice.active && voice.channel == ch && voice.note == n) {
                ++count;
            }
        }
        return count;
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
    void active_sensing();
    void sysex(const std::vector<uint8_t>& bytes);

    // Renders stereo signed 16-bit PCM. `ratio` is accepted for source
    // compatibility with NativeEngine::render_block and ignored.
    // `plugin_bus`, when supplied, adds PVL/SG dry/reverb/chorus sends to
    // the SGP2 Effect1 chain. SGP2 has no variation effect, so plane 3 is
    // folded into the dry path to keep PVL/SG audible.
    bool render_block(int frames, int16_t* stereo_pcm, int ratio = 4,
                      const PluginBus* plugin_bus = nullptr);

private:
    struct Part {
        int channel = 0;
        // Pending bank select state (CC0/CC32). Reference SGP2 resolves the
        // active patch only on program change/reset; bank select alone does
        // not switch the sounding voice.
        int bank_msb = 0;
        int bank_lsb = 0;
        int program = 0;
        bool sysex_program_locked = false;
        bool bank_from_sysex = false;
        int active_bank_msb = 0;
        int active_bank_lsb = 0;
        uint16_t active_voice = 0;
        bool active_voice_valid = false;
        // Reference capital-tone fallback slots. Bank-0/119 variation rows
        // keep the last resolved LSB, and drum banks remember their last
        // valid program independently (127, 120, 118).
        int saved_bank0_lsb = 0;
        int saved_bank119_lsb = 0;
        int saved_drum_127 = 0;
        int saved_drum_120 = 0;
        int saved_drum_118 = 0;
        int volume = 100;
        int expression = 127;
        int pan = 64;
        int bend = 8192;
        int element_reserve = 2;
        uint8_t rcv_channel = 0;
        int note_shift = 0;
        int detune_cents = 0;
        std::array<int, 12> scale_tuning{};
        int velocity_sense_depth = 64;
        int velocity_sense_offset = 64;
        int velocity_limit_low = 0;  // XG spec Table 3-7 default 00
        int velocity_limit_high = 127;
        int note_limit_low = 0;
        int note_limit_high = 127;
        int dry_level = 127;
        int variation_send = 0;
        std::array<uint8_t, 0x70> xg_raw{};
        std::array<uint8_t, 2> ac_value{};
        int channel_pressure = 0;
        std::array<uint8_t, 128> poly_pressure{};
        int attack_time = 64;       // CC73
        int decay_time = 64;        // CC75
        int release_time = 64;      // CC72
        int bend_range_cents = 200;  // RPN 0x00/0x00, default +/-2 semitones
        int coarse_tune_semitones = 0;  // RPN 0x00/0x02 (MSB - 64)
        int fine_tune_cents = 0;        // RPN 0x00/0x01 (14-bit centered)
        // -1 means the selector nibble is cleared. Receiving an RPN or NRPN
        // selector byte clears the other selector so CC6/38 cannot apply a
        // stale RPN/NRPN; both nibbles must be populated again.
        int rpn_msb = -1;
        int rpn_lsb = -1;
        int nrpn_msb = -1;
        int nrpn_lsb = -1;
        int data_entry_msb = 0;      // CC6 latch for active RPN/NRPN
        int data_entry_lsb = 0;      // CC38 latch for active RPN/NRPN
        int modulation = 0;
        int vibrato_rate = 64;      // CC76, default 64
        int vibrato_depth = 64;     // CC77, default 64 (XG center)
        int vibrato_delay = 64;     // CC78, default 64 (XG center)
        int filter_cutoff = 64;     // CC74, center 64
        int filter_resonance = 64;  // CC71, center 64
        int reverb_send = 40;
        int chorus_send = 0;
        bool sustain = false;
        bool sostenuto = false;
        bool soft_pedal = false;
        int gs_part_mode = 0;  // internal part mode: 0 melodic, 2 Map1, 3 Map2
        int assign_mode = 1;   // XG/GS key assign mode (0 single, 1 poly)
        bool portamento = false;        // CC65 (>= 64), SGP2 part+98
        int portamento_time = 0;        // CC5, SGP2 part+99
        int portamento_source_note = -1;  // last real Note On key
        // SGP2 part+7: 0 = mono, 1 = poly (mirrored as mono_mode).
        bool mono_mode = false;
        std::array<uint8_t, 8> mono_notes{};
        std::array<uint8_t, 8> mono_notes_vel{};
        int mono_note_count = 0;
        int mono_current_note = -1;
        int mono_last_velocity = 0;
        // Last voice-slot indices used by this part's mono layers (up to 4).
        // Mono note changes reinitialize these slots in place rather than
        // consuming new slots from the global pool.
        std::array<int, 4> mono_voice_slots{{-1, -1, -1, -1}};
    };

    struct Voice {
        bool active = false;
        bool releasing = false;
        // False until the voice has produced samples in a render block.
        // SGP2.OLD drops such voices on All Notes Off (same-block STOP).
        bool rendered = false;
        // Reference per-element start delay (parameter record header+2,
        // 10 ms units). Voices with a nonzero delay enter the gated state
        // and are neither updated nor rendered until both the 30 ms start
        // gate and the delay counter complete.
        bool start_delayed = false;
        bool start_gated = false;
        int start_delay_counter = 0;
        int start_delay_target = 0;
        bool sustained = false;
        bool sostenuto_captured = false;
        bool sostenuto_held = false;
        bool note_off_received = false;
        bool ignore_note_off = false;
        bool low_priority = false;
        bool loop = false;
        int choke_group = 0;
        int channel = 0;
        int note = 0;
        int velocity = 0;
        uint32_t age = 0;
        // Element/layer pool slot currently bound to this voice object.
        int element_id = -1;
        int sample_index = -1;
        int gs_pan_override = -1;
        int gs_reverb_override = -1;
        int gs_chorus_override = -1;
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
        bool drum_voice = false;
        int eg_state = 0;
        int base_attack_index = 0;
        int base_decay1_index = 1;
        int base_decay2_index = 1;
        int base_release_index = 1;
        int base_release2_index = 0;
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
        bool eg_attack_slope_flag = true;
        // Drum setup EG rate offsets (reference drum entry fields 13..15,
        // centered at 64) added to the mapped attack/decay rate indices.
        int drum_attack_offset = 0;
        int drum_decay1_offset = 0;
        int drum_decay2_offset = 0;
        bool eg_release_high = false;
        bool eg_release_slope_flag = false;
        double eg_attack_slope = 0.0;
        double eg_attack_intercept = 1.0;
        double eg_gain_prev = 1.0;
        double eg_gain_curr = 1.0;
        // Reference filter (sub_10033040 / sub_100331a0 / sub_10033200).
        bool filter_active = false;
        bool filter_key_follow = false;   // element+328
        bool filter_vel_follow = false;   // element+329
        double filter_cutoff_hz = 0.0;    // setup element+316
        int filter_base_hz = 0;           // descriptor base + key/vel follows
        int filter_matrix_offset = 0;     // MW/AT/AC filter matrix term
        int filter_override_cutoff = -1;  // GS/XG drum cutoff override
        int filter_eg_state = 7;          // voice+500
        int filter_eg_level = 0;          // voice+504 (fixed cutoff modulation)
        int filter_eg_target[4] = {};     // voice+528/+532/+536/+540
        int filter_eg_rate[4] = {};       // voice+508/+512/+516/+524
        int filter_start_counter = 0;     // voice+96
        int filter_start_target = 0;      // voice+100
        bool filter_gate = true;          // voice+104
        int filter_delay_counter = 0;     // voice+544
        int filter_delay_target = 0;      // voice+548
        int filter_current_cutoff = 0;    // filter+36 fixed
        int filter_target_cutoff = 0;     // filter+44 fixed
        int filter_smooth_rate = 0;       // filter+40 (rtable[element+318])
        int filter_cap = 0;               // filter+60
        double filter_q = 1.0;            // filter+88 damping
        double svf_state1 = 0.0;          // filter+0x6c
        double svf_state2 = 0.0;          // filter+0x70
        double svf_f_cur = 0.0;           // filter+0x5c/+0x60
        double svf_f_start = 0.0;         // old target (filter+0x5c)
        double svf_f_target = 0.0;        // new target (filter+0x64)
        double svf_f_step = 0.0;          // (target-start)/64
        double svf_damping = 1.0;         // clamped damping for block
        // Reference SGP2 LFO object (voice+116) and pitch modulation output.
        bool lfo_available = false;
        int lfo_wave_type = 6;
        uint32_t lfo_phase = 0;
        uint32_t lfo_phase_inc = 0;
        int lfo_base_period = 509;
        uint32_t lfo_phase_off[3] = {0, 0, 0};
        bool lfo_depth_fade[3] = {false, false, false};
        int lfo_depth_fixed[3] = {0, 0, 0};
        int lfo_max_fixed[3] = {0, 0, 0};
        double lfo_slope[3] = {0.0, 0.0, 0.0};
        double lfo_bias[3] = {0.0, 0.0, 0.0};
        int lfo_pitch_output = 0;
        int lfo_amp_output = 0;
        double lfo_gain_l = 1.0;
        double lfo_gain_r = 1.0;
        int lfo_filter_sub = 0;
        int lfo_filter_add = 0;
        bool lfo_output3_enabled = false;
        int lfo_delay_state = 2;
        int lfo_delay_counter = 0;
        int lfo_delay_target = 0;
        int lfo_fade_target = 0;
        bool lfo_wave8_latch = false;
        double lfo_wave8_sample = 0.0;
        bool portamento_active = false;
        double portamento_remaining_cents = 0.0;
        bool pitch_eg_available = false;
        int pitch_eg_state = 0;
        int pitch_eg_level = 0;
        int pitch_eg_target[4] = {0, 0, 0, 0};
        int pitch_eg_step[4] = {0, 0, 0, 0};
        int pitch_eg_delay_counter = 0;
        int pitch_eg_delay_target = 0;
        double base_ratio = 1.0;
        double base_cents = 0.0;
        double bend_range_cents = 200.0;
        double setup_gain_l = 0.0;
        double setup_gain_r = 0.0;
        // Setup level before the part curve (sub_10019CB0), refilled by
        // apply_part_gains from the current part volume/expression state.
        int setup_level_base = 0;
        // Reference dry-bus Q12 attenuation levels (element+532 + pan).
        // Chorus sends use the same level with the CC93 attenuation table.
        int dry_base_level = 0;
        int part_curve_level = 0;
        int pan_sum_l = 0;
        int pan_sum_r = 0;
        int base_pan_position = 64;
        int dry_level_l = 0;
        int dry_level_r = 0;
        // Immediate controller-matrix amplitude offset (word_1006A5E0);
        // added to part_curve_level before the setup-level clamp.
        int amp_matrix_offset = 0;
        double pitch_ratio = 1.0;
        double filter_alpha = 1.0;
        double gain = 0.0;
        double pan_l = 0.70710678;
        double pan_r = 0.70710678;
    };

    static constexpr int kPartCount = 16;
    // SGP2.OLD keeps 32 element/layer slots and 64 voice objects regardless
    // of the host's requested polyphony value.
    static constexpr int kMaxElementSlots = 32;
    static constexpr int kMaxVoices = 64;

    int clamp_channel(int channel) const;
    int clamp_note(int note) const;
    bool normalize_channel10_bank(int channel, int* bank_msb,
                                   int* bank_lsb) const;
    const sgp2::DrumSetupEntry* drum_factory_entry(
        const sgp2::Voice& voice_meta, int note) const;
    int drum_alt_group(const sgp2::Voice& voice_meta, int note) const;
    bool drum_receives_note_off(const sgp2::Voice& voice_meta,
                                int note) const;
    struct GsDrumOverride {
        // Reference drum-setup entry fields (0..24).  Pitch/level/pan and
        // the EG/filter/send parameters use the reference centered-at-64
        // values; level uses the XG attenuation curve (factory default 127).
        bool pitch_set = false;
        int pitch_coarse = 64;
        bool pitch_fine_set = false;
        int pitch_fine = 64;
        bool level_set = false;
        int level = 127;
        bool alt_group_set = false;
        int alt_group = 0;
        bool pan_set = false;
        int pan = 64;
        bool reverb_set = false;
        int reverb_send = 40;
        bool chorus_set = false;
        int chorus_send = 0;
        bool rcv_note_off_set = false;
        bool rcv_note_off = true;
        bool rcv_note_on_set = false;
        bool rcv_note_on = true;
        bool variation_set = false;
        int variation_send = 0;
        bool key_assign_set = false;
        int key_assign = 0;
        bool cutoff_set = false;
        int cutoff = 64;
        bool resonance_set = false;
        int resonance = 64;
        bool attack_set = false;
        int attack = 64;
        bool decay_set = false;
        int decay = 64;
        bool decay2_set = false;
        int decay2 = 64;
    };
    const GsDrumOverride* gs_drum_override(int channel, int note) const;
    GsDrumOverride* gs_drum_override_mut(int channel, int note);
    int resolve_midi_part(int channel) const;
    void apply_xg_parameter(uint32_t address, const uint8_t* data, size_t len);
    void apply_gs_parameter(uint32_t address, const uint8_t* data, size_t len);
    void apply_universal_realtime09(uint8_t sub_id, const uint8_t* data,
                                    size_t len);
    void apply_universal_realtime0a(const uint8_t* data, size_t len);
    void apply_global_parameter_control(const uint8_t* data, size_t len);
    void apply_midi_tuning_scale(const uint8_t* data, size_t len);
    void reset_master_state();
    static int cc73_attack_index_unclamped(int base, int cc);
    static int apply_cc73_attack_index(int base, int cc);
    static int apply_cc73_decay1_index(int base, int cc, bool drum);
    static int apply_cc75_index(int base, int cc, bool allow_zero);
    static int apply_cc72_release_index(int base, int cc, bool drum);
    void refresh_voice_amp_rates(Voice& voice) const;
    void refresh_part_amp_rates(int channel);
    void refresh_active_filter_cutoff(int channel);
    void apply_nrpn_parameter(int channel);
    Part make_default_part(int channel) const;
    bool try_resolve_voice(int bank_msb, int bank_lsb, int program,
                           uint16_t* voice_index) const;
    void resolve_part_patch(Part& part, int bank_msb, int bank_lsb,
                            int program);
    void commit_part_patch(Part& part, int bank_msb, int bank_lsb,
                           int program);
    void apply_part_gains(int channel);
    void apply_registered_parameter(int channel);
    struct MatrixLfoDepths {
        int pitch = 0;
        int filter = 0;
        int amp = 0;
    };
    MatrixLfoDepths matrix_lfo_depths(const Part& part, int note) const;
    int matrix_amp_offset(const Part& part, int note) const;
    void update_voice_pitch(Voice& voice, double bend_semitones);
    void update_lfo_tick(Voice& voice, size_t slot);
    void update_pitch_eg_tick(Voice& voice);
    void update_filter_tick(Voice& voice);
    void recompute_filter_coefficient(Voice& voice);
    void release_voice(Voice& voice);
    void reset_mono_state(Part& part);
    void reset_controllers_part(int part);
    void all_notes_off_part(int part);
    void all_sound_off_part(int part);
    void clear_mono_voices(int channel);
    bool start_mono_note(int channel, int note, int velocity,
                         int portamento_source, bool from_note_off = false);
    void reset_voice_allocator();
    int take_element_from_pool();
    int allocate_voice_slot_for_element(int element_id);
    bool start_zone_voice(int channel, int note, int velocity,
                          const sgp2::EntryMatch& match, int element_id,
                          int* out_slot = nullptr,
                          int portamento_source_override = -1,
                          uint32_t note_instance = 0);
    void stop_voice_and_release(Voice& voice, bool kill_immediately);
    void finish_voice_and_release(Voice& voice);
    void update_voice_priorities();
    static int velocity_priority_for(int velocity);
    static int gain_to_level_byte(double gain);
    double sample_at(double frame) const;
    void apply_effect_enables();
    void reset_effect1_parameters();

    sgp2::Metadata metadata_{};
    bank::WaveBank wave_bank_;
    const uint8_t* wave_ = nullptr;
    size_t wave_bytes_ = 0;
    int sample_rate_ = 44100;
    int polyphony_ = 32;
    bool ready_ = false;
    bool allow_extended_pitch_bend_ = false;
    bool xg_channel10_melodic_bank_select_ = false;
    bool fix_broken_legato_porta_ = true;
    bool reverb_enabled_ = true;
    bool chorus_enabled_ = true;
    bool variation_enabled_ = true;
    bool gs_mode_ = false;
    bool gm_mode_ = false;
    bool active_sensing_seen_ = false;
    uint64_t active_sensing_frame_ = 0;
    uint64_t render_frame_ = 0;
    int master_volume_ = 127;
    int master_tune_cents_ = 0;
    int master_fine_tune_cents_ = 0;
    int master_coarse_tune_semitones_ = 0;
    uint8_t master_attenuation_ = 0;
    int master_attenuation_level_ = 0;
    int transpose_semitones_ = 0;
    std::vector<std::array<GsDrumOverride, 128>> gs_drum_setup_;
    uint32_t next_age_ = 1;
    int tick_phase_ = 0;
    // Shared LFO sampled source (sub_100323F0): a 32-bit LFSR pair whose
    // value is exposed to waveform 3/8/12 voices through manager+108.
    uint32_t lfo_rand_x_ = 1;
    uint32_t lfo_rand_y_ = 0;
    double lfo_shared_value_ = 0.0;
    void init_lfo_shared_source();
    void step_lfo_shared_source();
    int part_level_curve(int channel) const;
    std::array<Part, kPartCount> parts_{};
    // Indexed by reference voice-object slot (0..63), not by element slot.
    std::vector<Voice> voices_;
    // Reference element/layer pool: free-slot FIFO capped at the SGP2.OLD
    // 32 element slots, per-element rank/state, and element->voice-object
    // binding. Voice objects persist across element reuse and rotate through
    // the free pool.
    int layer_capacity_ = 32;
    std::vector<int> layer_free_queue_;
    std::array<int, kMaxVoices> element_voice_slot_{};
    std::array<uint8_t, kMaxVoices> voice_object_state_{};
    std::array<uint16_t, kMaxVoices> element_rank_{};
    std::array<uint8_t, kMaxVoices> element_flags_{};
    int voice_bind_cursor_ = 32;
    uint64_t next_priority_update_frame_ = 5120;
    // Reference voice objects keep their LFO phase across note reuse; the
    // initial phase offset is a fixed per-slot seed (sub_10035F00).
    std::array<uint32_t, kMaxVoices> slot_lfo_phase_state_{};

    uint64_t effect_sample_pos_ = 0;
    // XG Effect1 parameter block (02 01 00..7F) and decoded effect state.
    std::array<uint8_t, 128> effect1_params_{};
    sgp2::Sgp2Effect effect_;
};

}  // namespace sxg
