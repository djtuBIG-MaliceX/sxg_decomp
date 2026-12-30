// Native XG/GM control-state model driven by SMF, CC, and SysEx events.
#pragma once

#include "sxg_smf.hpp"
#include "sxg_sysex.hpp"

#include <array>
#include <cstdint>

namespace sxg {

struct PartState {
    // Pending bank/program state from MIDI CC/PC messages.
    uint8_t bank_msb = 0;
    uint8_t bank_lsb = 0;
    uint8_t program = 0;
    bool sysex_program_locked = false;
    // Pending bank was written by an XG/GS Multi Part SysEx message, not by
    // MIDI Bank Select CC. Bank Select receive-disabled rules must not
    // override it; an accepted CC0/32 clears it.
    bool bank_from_sysex = false;
    // Resolved patch committed by program change/reset (original driver
    // pending-vs-active split and capital-tone fallback state).
    uint8_t active_bank_msb = 0;
    uint8_t active_bank_lsb = 0;
    uint8_t active_program = 0;
    bool active_patch_valid = true;
    uint8_t saved_bank0_lsb = 0;
    uint8_t saved_bank121_lsb = 0;
    uint8_t saved_drum_program_127 = 0;
    uint8_t saved_drum_program_120 = 0;
    uint8_t element_reserve = 2;
    uint8_t rcv_channel = 0;
    uint8_t mono_poly = 1;
    uint8_t key_assign = 1;
    uint8_t part_mode = 0;
    uint8_t assign_mode = 1;
    int8_t note_shift = 0;
    int16_t detune = 0;
    uint8_t velocity_sense_depth = 64;
    uint8_t velocity_sense_offset = 64;
    uint8_t note_limit_low = 0;
    uint8_t note_limit_high = 127;
    uint8_t velocity_limit_low = 0;
    uint8_t velocity_limit_high = 127;
    uint8_t dry_level = 127;
    std::array<int8_t, 12> scale_tuning{};
    std::array<uint8_t, 0x70> xg_raw{};
    uint8_t volume = 100;
    uint8_t expression = 127;
    uint8_t pan = 64;
    uint8_t modulation = 0;
    std::array<uint8_t, 2> ac_value{};
    uint8_t resonance = 64;
    uint8_t release_time = 64;
    uint8_t attack_time = 64;
    uint8_t brightness = 64;
    uint8_t decay_time = 64;
    uint8_t vibrato_rate = 64;
    uint8_t vibrato_depth = 64;
    uint8_t vibrato_delay = 64;
    uint8_t reverb_send = 40;
    uint8_t chorus_send = 0;
    uint8_t variation_send = 0;
    uint8_t sustain = 0;
    uint8_t portamento = 0;
    uint8_t sostenuto = 0;
    uint8_t soft_pedal = 0;
    uint8_t portamento_time = 0;
    uint8_t portamento_control = 0xFF;
    uint8_t channel_pressure = 0;
    uint16_t pitch_bend = 8192;
    uint8_t pitch_bend_range = 2;
    // Driver sub_3459E caches the scaled bend amount in part+280 when a
    // Pitch Bend message arrives. Later range changes (RPN 0/0 or XG/GS
    // bend-pitch-control edits) apply to the next Pitch Bend message only.
    int16_t pitch_bend_cents = 0;
    int16_t fine_tune_cents = 0;
    int8_t coarse_tune_semitones = 0;
    // Configuration flag, preserved across MIDI/XG/GM/GS resets.
    bool allow_extended_pitch_bend = false;
    // -1 means the selector nibble is cleared.  Receiving an RPN or NRPN
    // selector byte clears the other selector so CC6/CC38 cannot keep
    // applying a stale RPN/NRPN; both nibbles must be populated again.
    int16_t rpn_msb = -1;
    int16_t rpn_lsb = -1;
    int16_t nrpn_msb = -1;
    int16_t nrpn_lsb = -1;
    uint16_t data_entry = 0;
    std::array<uint8_t, 128> poly_pressure{};

    void reset_midi();
    void reset_xg();
    void reset_gm();
    void reset_gs();
    // XG Table 3-7 per-part defaults (channel-specific reserve, bank,
    // receive channel, and part 10 drum-mode state).
    void reset_xg_channel(uint8_t channel);
    void apply_cc(uint8_t cc, uint8_t value);
    void apply_registered_parameter();
    void apply_program(uint8_t value);
    void apply_pitch_bend(uint8_t lsb, uint8_t msb);
};

struct MidiState {
    std::array<PartState, 16> parts;
    uint64_t note_on = 0;
    uint64_t note_off = 0;
    uint64_t cc_events = 0;
    uint64_t sysex_events = 0;
    uint64_t xg_parameter_events = 0;
    uint64_t xg_resets = 0;
    uint64_t gm_resets = 0;
    uint64_t gs_resets = 0;
    uint64_t active_sensing_events = 0;
    uint8_t active_notes[16][128]{};

    MidiState();
    void reset_xg();
    void reset_gm();
    void reset_gs();
    void handle_smf_event(const SmfEvent& ev);
    void handle_sysex(const std::vector<uint8_t>& bytes);
    void handle_midi(const std::vector<uint8_t>& bytes);
};

}  // namespace sxg
