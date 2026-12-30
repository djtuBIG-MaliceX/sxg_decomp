// Native engine facade tying the voice pool, voice renderer, and effect chain together.
#pragma once

#include "sxg_dsp.hpp"
#include "sxg_render_pipeline.hpp"
#include "sxg_midi_state.hpp"
#include "sxg_reverb.hpp"
#include "sxg_variation.hpp"
#include "sxg_effect_kernels.hpp"
#include "sxg_effect_driver.hpp"
#include "sxg_effect_mode2.hpp"
#include "sxg_tables.hpp"
#include "sxg_voice.hpp"
#include "sxg_voice_param.hpp"
#include "sxg_wave_bank.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace sxg {

struct SimpleAmpState {
    float drive = 1.0f;
    float output = 0.8f;
    float lpf = 0.5f;
    float lp_l = 0.0f;
    float lp_r = 0.0f;
};

struct XgEffectState {
    uint8_t type_msb = 0;
    uint8_t type_lsb = 0;
    // Internal driver identifiers after XG type-table conversion.
    uint8_t internal_type = 0;
    uint8_t var_family = 0;
    uint8_t var_index = 0;
    std::array<uint16_t, 16> params{};
    uint8_t return_level = 64;
    uint8_t pan = 64;
    uint8_t send_to_reverb = 0;
    uint8_t send_to_chorus = 0;
    uint8_t connection = 0;
    uint8_t part = 127;
    std::array<int8_t, 5> control_depth{{0, 0, 0, 0, 0}};
    int8_t gs_reverb_macro = -1;
    uint8_t pre_lpf = 0;
    uint8_t character = 0;
    bool active = false;
};

// State of the driver's per-voice filter and pitch EG work-item machines
// (sub_361D5/sub_36194/sub_36057 and sub_3666C/sub_36825/sub_36529).
struct FilterEgState {
    const uint8_t* elem = nullptr;
    int16_t level = 0;    // work-item +70 (pre-shift)
    int16_t target = 0;   // work-item +72
    int16_t rate = 0;     // work-item +74 (signed; 0x8000 = instant)
    int16_t key_scale = 0;
    int16_t vel_scale = 0;
    int16_t vel_curve = 0;
    uint8_t stage = 0;    // work-item +9
    uint8_t note = 0;
    uint8_t velocity = 0;
    bool initialized = false;
};

struct PitchEgState {
    const uint8_t* elem = nullptr;
    int16_t level = 0;    // work-item +60
    int16_t target = 0;   // work-item +62
    int16_t rate = 0;     // work-item +64 (signed; 0x8000 = instant)
    int16_t key_scale = 0;
    int16_t vel_scale = 0;
    int16_t vel_curve = 0;
    uint8_t stage = 0;    // work-item +6
    uint8_t note = 0;
    uint8_t velocity = 0;
    bool initialized = false;
};

class NativeEngine {
public:
    struct DrumSetupOverride {
        uint32_t mask = 0;
        uint8_t cutoff = 64;
        uint8_t resonance = 64;
        uint8_t attack = 64;
        uint8_t decay = 64;
        uint8_t pitch_coarse = 64;
        uint8_t pitch_fine = 64;
        uint8_t level = 100;
        uint8_t pan = 64;
        uint8_t reverb_send = 40;
        uint8_t chorus_send = 0;
        uint8_t variation_send = 0;
        uint8_t rcv_note_off = 1;
        uint8_t rcv_note_on = 1;
        uint8_t alt_group = 0;
        uint8_t key_assign = 0;
        uint8_t decay2 = 64;
    };
    void configure(const ParamTables& param_tables,
                   const StaticTables& render_tables,
                   const std::vector<uint8_t>& wave,
                   const Metadata* metadata = nullptr);
    void configure(const ParamTables& param_tables,
                   const StaticTables& render_tables,
                   const uint8_t* wave, size_t wave_size,
                   const Metadata* metadata = nullptr);
    // Canonical wave-bank load path shared with Sgp2Engine. NativeEngine uses
    // WaveBank::stage1 (the S-YXG50 renderer view) and keeps a pointer to the
    // caller-owned bank's stage1 storage (or its chunk table for large
    // variant banks).
    void configure(const ParamTables& param_tables,
                   const StaticTables& render_tables,
                   const bank::WaveBank& wave_bank,
                   const Metadata* metadata = nullptr);
    void reset_voices();
    void set_metadata(const Metadata* metadata) { metadata_ = metadata; }
    // SXG-Create-NF MAP2 appendix voice map switch: false selects the native
    // MU100-style map, true swaps drum/bank rows to the MU Basic map.
    void set_mu_basic_voice_map(bool basic);
    bool mu_basic_voice_map() const { return mu_basic_voice_map_; }
    bool has_mu_basic_voice_map() const {
        return metadata_ != nullptr && metadata_->has_voice_map_appendix;
    }
    void set_sample_rate(int rate_hz);
    static constexpr int kMinPolyphony = 32;
    static constexpr int kMaxPolyphony = 512;
    void set_polyphony(int voices);
    int polyphony() const { return polyphony_; }
    int active_voice_count() const { return params_.active_count; }
    void set_xg_channel10_melodic_bank_select(bool allow) {
        xg_channel10_melodic_bank_select_ = allow;
    }
    bool xg_channel10_melodic_bank_select() const {
        return xg_channel10_melodic_bank_select_;
    }
    void set_allow_extended_pitch_bend(bool allow) {
        allow_extended_pitch_bend_ = allow;
        for (auto& part : parts_) {
            part.allow_extended_pitch_bend = allow;
        }
    }
    bool allow_extended_pitch_bend() const {
        return allow_extended_pitch_bend_;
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
    void set_lag_free_controllers(bool lag_free);
    bool lag_free_controllers() const { return lag_free_controllers_; }
    // Original driver/VST effect enables (command 14/0x1A..0x1C). Disabling
    // a stage bypasses it without changing its selected type or parameters.
    // The VST reference uses the x87/mode-1 effect chain. The fixed-point
    // mode-2 (MMX/WDM) effect chain remains available for driver-parity tests
    // but is off by default so reverb/chorus tails match the gold VST.
    void set_mode2_effects_enabled(bool enabled) {
        mode2_effects_enabled_ = enabled;
    }
    bool mode2_effects_enabled() const { return mode2_effects_enabled_; }
    void set_reverb_enabled(bool enabled);
    bool reverb_enabled() const { return reverb_enabled_; }
    void set_chorus_enabled(bool enabled);
    bool chorus_enabled() const { return chorus_enabled_; }
    void set_variation_enabled(bool enabled);
    bool variation_enabled() const { return variation_enabled_; }
    void set_fast_midi(bool fast) { fast_midi_mode_ = fast; }
    bool fast_midi() const { return fast_midi_mode_; }
    bool note_on(int channel, int note, int velocity,
                 int bank_msb = 0, int bank_lsb = 0, int program = 0);
    void note_off(int channel, int note);
    void all_notes_off();
    void all_notes_off(int channel);
    void all_sound_off(int channel);
    void control_change(int channel, int cc, int value);
    void program_change(int channel, int program);
    void pitch_bend(int channel, int lsb, int msb);
    void channel_pressure(int channel, int value);
    void poly_aftertouch(int channel, int note, int value);
    void reset_controllers();
    void reset_controllers(int channel);
    void reset_all_parts();
    void active_sensing();
    void sysex(const std::vector<uint8_t>& bytes);
    int release_time(int channel) const;
    int reverb_send(int channel) const;
    const PartState& part(int channel) const { return parts_[static_cast<size_t>(channel < 0 ? 0 : (channel > 15 ? 15 : channel))]; }

    VoiceParamEngine& params() { return params_; }
    dsp::EffectState& effect_state() { return effect_state_; }
    EffectConfig& effects() { return effects_; }
    ReverbState& reverb() { return reverb_; }
    const XgEffectState& xg_effect(int index) const {
        return xg_effects_[static_cast<size_t>(index < 0 ? 0 : (index > 2 ? 2 : index))];
    }
    const uint8_t master_volume() const { return master_volume_; }
    const std::vector<uint8_t>& qs300_bulk() const { return qs300_bulk_; }
    uint32_t qs300_bulk_address() const { return qs300_bulk_address_; }
    const int master_tune_cents() const { return master_tune_cents_; }
    const int master_fine_tune_cents() const { return master_fine_tune_cents_; }
    const int master_coarse_tune_semitones() const {
        return master_coarse_tune_semitones_;
    }
    const uint8_t master_attenuation() const { return master_attenuation_; }
    const int master_attenuation_level() const {
        return master_attenuation_level_;
    }
    const int transpose_semitones() const { return transpose_semitones_; }
    const uint8_t voice_mode() const { return voice_mode_; }
    const DrumSetupOverride& drum_setup(int note) const {
        return drum_setup_table(0, note);
    }
    const DrumSetupOverride& drum_setup_shared(int note) const {
        return drum_setup_shared_[static_cast<size_t>(
            note < 0 ? 0 : (note > 127 ? 127 : note))];
    }
    const DrumSetupOverride& drum_setup_table(int table, int note) const {
        const size_t n = static_cast<size_t>(note < 0 ? 0 : (note > 127 ? 127 : note));
        if (table <= 0) return drum_setup_[n];
        if (table >= 8) return drum_setup_table(7, note);
        return drum_setup_extra_[static_cast<size_t>(table - 1)][n];
    }

    // `plugin_bus`, when supplied, carries the summed PVL/SG four-plane bus
    // at 44.1 kHz for this output block. It is converted to the internal 3/4
    // rate and added to the effect ring before the effects/output chain.
    bool render_block(int frames, int16_t* pcm, int ratio = 4,
                      int master_l = 4080, int master_r = 4080,
                      RenderEventCallback callback = nullptr,
                      void* callback_context = nullptr,
                      const PluginBus* plugin_bus = nullptr);

private:
    VoiceParamEngine params_{};
    std::array<VoiceParamState, 512> primary_{};
    std::array<VoiceParamState, 512> spare_{};
    VoiceRenderTables render_tables_{};
    VoiceRenderEnv env_{};
    std::vector<const uint8_t*> wave_chunks_;
    ReverbState reverb_{};
    std::vector<float> reverb_buffer_;
    std::vector<uint8_t> qs300_bulk_;
    uint32_t qs300_bulk_address_ = 0;
    dsp::EffectState effect_state_{};
    EffectConfig effects_{};
    std::array<XgEffectState, 3> xg_effects_{};  // 0 reverb, 1 chorus, 2 variation
    int polyphony_ = 512;
    int output_rate_hz_ = 44100;
    bool variation_simple_selected_ = false;
    float variation_send_l_ = -1.0f;
    float variation_send_r_ = -1.0f;
    uint8_t master_volume_ = 127;
    int master_tune_cents_ = 0;
    int master_fine_tune_cents_ = 0;
    int master_coarse_tune_semitones_ = 0;
    uint8_t master_attenuation_ = 0;
    int master_attenuation_level_ = 0;
    int transpose_semitones_ = 0;
    uint8_t voice_mode_ = 1;  // 0 = GS/TG300B path, 1 = XG/GM path
    // 0 = XG/GM2 Off, 1 = GM1, 2 = GM2 On.
    uint8_t gm_mode_ = 0;
    bool xg_channel10_melodic_bank_select_ = false;
    bool active_sensing_seen_ = false;
    uint64_t active_sensing_frame_ = 0;
    uint64_t render_frame_ = 0;
    std::vector<float> chorus_delay_;
    std::vector<float> variation_delay_;
    Effect21e4cState chorus_21e4c_{};
    Effect21af4State chorus_21af4_{};
    VariationState var_23944_{};
    VariationSimpleState var_simple_{};
    Variation220f8State var_220f8_{};
    Variation2225cState var_2225c_{};
    Variation24798State var_24798_{};
    Variation2499cState var_2499c_{};
    Variation24de3State var_24de3_{};
    Effect22518State var_22518_{};
    Effect22994State var_22994_{};
    Effect22e80State var_22e80_{};
    Effect23308State var_23308_{};
    Effect2367cState var_2367c_{};
    Effect23b30State var_23b30_{};
    Effect23fa6State var_23fa6_{};
    Effect2442cState var_2442c_{};
    SimpleAmpState var_amp_{};
    std::vector<float> ring_;
    std::vector<float> temp_;
    float ring_states_[4][2]{};
    float out_state_[2]{};
    const Metadata* metadata_ = nullptr;
    std::array<PartState, 16> parts_{};
    std::array<DrumSetupOverride, 128> drum_setup_{};
    // MIDI channel 10 (part index 9) is the default XG drum part and has its
    // own drum setup table. Drum-bank patches on all other channels share the
    // second table (original/VST NRPN probe matrix: ch0/8/10/... share one
    // table; ch9 is isolated).
    std::array<DrumSetupOverride, 128> drum_setup_shared_{};
    // XG Drum Setup tables 1..7 (table 0 is drum_setup_). GS maps 0/1 share
    // tables 0/1, matching the original driver's per-part drum table slots.
    std::array<std::array<DrumSetupOverride, 128>, 7> drum_setup_extra_{};
    std::array<int16_t, 512> voice_note_{};
    std::array<int8_t, 512> voice_channel_{};
    std::array<uint8_t, 512> voice_release_base_{};
    std::array<int8_t, 512> voice_sound106_{};
    std::array<uint8_t, 512> voice_drum_{};
    std::array<uint8_t, 512> voice_alt_group_{};
    std::array<int16_t, 512> voice_base_pitch_cents_{};
    std::array<const uint8_t*, 512> voice_element_{};
    std::array<const uint8_t*, 512> voice_drum_desc_{};
    std::array<uint8_t, 512> voice_velocity_{};
    std::array<uint8_t, 512> voice_sound117_{};
    std::array<uint8_t, 512> voice_sound118_{};
    std::array<uint8_t, 512> voice_is_drum_{};
    std::array<uint8_t, 512> voice_ext_drum_{};
    std::array<uint8_t, 512> voice_pending_release_{};
    std::array<uint8_t, 512> voice_held_sustain_{};
    std::array<uint8_t, 512> voice_held_sostenuto_{};
    std::array<uint8_t, 512> voice_sostenuto_captured_{};
    std::array<int8_t, 16> part_last_note_{};
    std::array<int8_t, 16> part_last_pressed_note_{};
    std::array<uint8_t, 16> part_last_velocity_{};
    std::array<std::array<uint8_t, 8>, 16> mono_notes_{};
    std::array<std::array<uint8_t, 8>, 16> mono_notes_vel_{};
    std::array<uint8_t, 16> mono_note_count_{};
    bool mono_retriggering_ = false;
    std::array<uint8_t, 512> voice_attack_time_{};
    std::array<uint8_t, 512> voice_decay_time_{};
    std::array<uint32_t, 512> voice_instance_{};
    uint32_t next_note_instance_ = 1;
    // Driver sub_36866 portamento state: current offset from the target base
    // pitch in cents, signed accumulator (voice+56), and active flag.
    std::array<int16_t, 512> voice_porta_offset_cents_{};
    std::array<int16_t, 512> voice_porta_accum_{};
    std::array<uint8_t, 512> voice_porta_active_{};
    std::array<float, 512> voice_lfo_phase_{};
    // Driver work-item vibrato delay/fade state (sub_32A77 fields +12,
    // +97..+100). The current base pitch depth is derived from these and the
    // elapsed voice time so updates stay block-size independent.
    std::array<uint16_t, 512> voice_lfo_base_delay_{};
    std::array<uint8_t, 512> voice_lfo_base_target_{};
    std::array<uint8_t, 512> voice_lfo_base_step_{};
    std::array<uint8_t, 512> voice_lfo_base_immediate_{};
    std::array<FilterEgState, 512> filter_eg_{};
    std::array<PitchEgState, 512> pitch_eg_{};
    // Driver sub_35AB7/sub_35D9D per-voice cutoff smoothing state
    // (work-item +30/+32/+81/+82). The queued command-12 parameter 0x440
    // converts the selected rate index through dword_47CC0 * dword_6E0DC.
    std::array<int16_t, 512> filter_smooth_part_cutoff_{};
    std::array<int16_t, 512> filter_smooth_total_cutoff_{};
    std::array<int8_t, 512> filter_smooth_counter_{};
    std::array<uint8_t, 512> filter_smooth_rate_{};
    // AWM amplitude envelope: once the initial stage-1 target (element
    // bytes 73/70) is reached, the driver switches to the delayed decay
    // derived from bytes 71/74 and part CC75. Drum voices use descriptor
    // bytes 14/15 and the same delayed target transition.
    std::array<uint8_t, 512> voice_delayed_decay_pending_{};
    std::array<uint8_t, 512> voice_delayed_decay_target_{};
    std::array<uint8_t, 512> voice_delayed_decay_rate_{};
    // Driver block schedule at unk_56F18 (VA 0x56F18): 432/448-frame ticks.
    std::array<uint16_t, 16> eg_tick_schedule_{{
        432, 448, 432, 448, 432, 448, 432, 448,
        448, 432, 448, 432, 448, 432, 448, 448,
    }};
    uint32_t eg_tick_index_ = 0;
    int32_t eg_frames_until_tick_ = 0;
    int applied_reverb_type_ = -1;
    int applied_reverb_character_ = -1;
    int applied_chorus_type_ = -1;
    std::array<float, 4> reverb_output_base_{};
    EffectDriver effect_driver_{};
    bool effect_driver_initialized_ = false;
    int effect_driver_rate_code_ = -1;
    int applied_reverb_driver_type_ = -1;
    int applied_chorus_driver_type_ = -1;
    int applied_var_driver_family_ = -1;
    int applied_var_driver_index_ = -1;
    bool insertion_routing_immediate_ = true;
    // Driver variation-control state: byte_F4906 (smoothed signed control
    // offset), byte_F4907 (target). Updated from the selected insertion part
    // at each driver 432/448 drain tick (sub_3909A/sub_38FA0).
    int8_t var_control_smoothed_ = 0;
    int8_t var_control_target_ = 0;
    mode2::Mode2ChainState mode2_chain_;
    bool mode2_ready_ = false;
    bool mode2_effects_enabled_ = false;
    bool mode2_reset_pending_ = false;
    int mode2_smooth_frames_until_tick_ = 0;
    uint32_t mode2_smooth_schedule_index_ = 0;
    bool allow_extended_pitch_bend_ = false;
    bool fast_midi_mode_ = false;
    bool mu_basic_voice_map_ = false;
    bool mu_basic_voice_map_explicit_ = false;
    bool fix_broken_legato_porta_ = true;
    bool reverb_enabled_ = true;
    bool chorus_enabled_ = true;
    bool variation_enabled_ = true;
    // Driver-faithful controller scheduler state. When
    // lag_free_controllers_ is false, active voices are refreshed on the
    // 8-drain sub_32BF5(4) rotation (word_F4528 advances 4 residues per
    // drain, processing 16 work items per residue). The work-item index is
    // the voice pool slot index allocated by sub_390D0/sub_39138.
    bool lag_free_controllers_ = false;
    // Reference 512-slot voice pool metadata (unk_D3A80 voice records):
    // FIFO free ring word_F4908 (513 entries), inactive stack word_F4D18,
    // per-part linked lists (part+224/+228 via voice+40), note layer chains
    // (voice+128 count / voice+130 next slot), held flag (voice+8), priority
    // byte (voice+114), and temporary selector mark (voice+142).
    std::array<int16_t, 513> voice_pool_free_ring_{};
    int voice_pool_head_ = 0;
    int voice_pool_tail_ = 512;
    std::array<int16_t, 512> voice_pool_inactive_{};
    int voice_pool_inactive_top_ = -1;
    std::array<int16_t, 512> voice_part_next_{};
    std::array<int16_t, 16> voice_part_head_{};
    std::array<int16_t, 16> voice_part_tail_{};
    std::array<uint8_t, 512> voice_chain_count_{};
    std::array<int16_t, 512> voice_chain_next_{};
    std::array<uint8_t, 512> voice_priority_byte_{};
    std::array<uint8_t, 512> voice_held_{};
    std::array<uint8_t, 512> voice_mark_{};
    uint16_t work_refresh_word_ = 0;
    uint32_t controller_tick_index_ = 0;
    int32_t controller_chunk_remaining_ = 0;
    uint16_t controller_pitch_dirty_ = 0;
    uint16_t controller_filter_dirty_ = 0;
    uint16_t controller_envelope_dirty_ = 0;
    uint16_t controller_eg_rates_dirty_ = 0;

    int resolve_part(int midi_channel) const;
    // Fixed-capacity target list for MIDI events. Avoids a heap allocation on
    // every Note On/Off/CC during dense rapid-note playback.
    struct PartTargets {
        int values[16]{};
        int count = 0;
        const int* begin() const { return values; }
        const int* end() const { return values + count; }
    };
    PartTargets resolve_parts(int midi_channel) const;
    bool note_on_part(int channel, int note, int velocity,
                      int bank_msb, int bank_lsb, int program);
    void note_off_part(int channel, int note);
    void control_change_part(int channel, int cc, int value);
    void resolve_active_patch(int channel);
    void program_change_part(int channel, int program);
    void pitch_bend_part(int channel, int lsb, int msb);
    void channel_pressure_part(int channel, int value);
    void poly_aftertouch_part(int channel, int note, int value);
    void all_notes_off_part(int channel);
    void all_sound_off_part(int channel);
    void flush_mode_change_notes(int channel);
    void reset_controllers_part(int channel);
    void release_voice(int index, int channel);
    void release_voice_mono(int index, int channel);
    void retune_mono_voice(int index, int channel, int new_note, int velocity);
    void advance_portamento_tick();
    void refresh_voice_pitch(int channel);
    void apply_voice_pitch_refresh(int channel);
    void apply_voice_filter_refresh(int channel);
    void apply_voice_envelope_refresh(int channel);
    void apply_voice_eg_rates_refresh(int channel);
    void run_controller_dirty_tick();
    void apply_rpn_nrpn(int channel);
    const DrumSetupOverride* drum_setup_for(int channel, int note) const;
    DrumSetupOverride* drum_setup_table_mut(int table, int note);
    int master_pitch_offset_cents() const {
        return transpose_semitones_ * 100 + master_tune_cents_ +
               master_fine_tune_cents_ +
               master_coarse_tune_semitones_ * 100;
    }
    void clear_voice_metadata(int index);
    void deactivate_index(int index);
    void reset_voice_pool();
    void resize_voice_pool(int new_size);
    int voice_pool_free_count() const;
    int pop_voice_pool_slot();
    void push_voice_pool_slot(int slot);
    int pop_voice_inactive_slot();
    void push_voice_inactive_slot(int slot);
    void attach_voice_to_part(int slot, int channel);
    void detach_voice_from_part(int slot, int channel);
    void part_voice_counts(int channel, int* total, int* held) const;
    int voice_chain_score(int slot);
    int select_part_voice_chain(int channel, bool released_only);
    int select_global_voice_victim();
    int select_voice_steal_victim(int requesting_channel);
    int free_voice_chain(int slot);
    void retire_voice_slot(int slot, bool steal_to_spare);
    bool allocate_note_voice_slots(int channel, int needed,
                                   std::array<int, 2>* slots);
    void unlink_voice_from_chain(int slot);
    void apply_voice_gain_update(int index, int channel);
    void apply_voice_pan_update(int index, int channel);
    void apply_voice_sends_update(int index, int channel);
    void apply_voice_lfo_update(int index, int channel, float elapsed);
    void run_controller_rotation_tick();
    void advance_controller_scheduler_frames(int frames);
    void reset_xg_effects();
    void reset_effect_dsp();
    void apply_xg_parameter(uint32_t address, const uint8_t* data, size_t len);
    void apply_gs_parameter(uint32_t address, const uint8_t* data, size_t len);
    void apply_universal_realtime09(uint8_t sub_id, const uint8_t* data,
                                    size_t len);
    void apply_universal_realtime0a(const uint8_t* data, size_t len);
    void apply_global_parameter_control(const uint8_t* data, size_t len);
    void apply_midi_tuning_scale(const uint8_t* data, size_t len);
    void update_effect_config();
    void refresh_insertion_routing_for_part(int channel);
    void refresh_insertion_routing_for_master();
    void rebuild_mode2_coefficients();
    void advance_mode2_smoothing(int frames);
    void refresh_voice_filter(int channel);
    void refresh_voice_envelope(int channel);
    void refresh_voice_gain(int channel);
    void refresh_voice_pan(int channel);
    void refresh_voice_sends(int channel);
    void init_filter_eg(int index, int channel, int note, int velocity);
    void init_pitch_eg(int index, int channel, int note, int velocity);
    void release_eg(int index, int channel);
    void update_voice_filter_smoothing(int index, int channel,
                                       int part_offset, int cutoff_code,
                                       bool drum);
    void advance_eg_tick();
    void apply_voice_eg(int index, int channel, bool update_smoothing = true);
    void refresh_voice_eg_rates(int channel);
    int variation_control_param_index() const;
    uint8_t variation_f4542() const;
    int compute_variation_control_target() const;
    void advance_variation_control();
};

}  // namespace sxg
