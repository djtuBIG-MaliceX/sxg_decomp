#include "sxg_midi_state.hpp"

#include <cstring>

namespace sxg {

namespace {
constexpr uint8_t kDefaultVolume = 100;
constexpr uint8_t kDefaultReverb = 40;
}  // namespace

void PartState::reset_midi() {
    bank_msb = 0;
    bank_lsb = 0;
    program = 0;
    sysex_program_locked = false;
    bank_from_sysex = false;
    active_bank_msb = 0;
    active_bank_lsb = 0;
    active_program = 0;
    active_patch_valid = true;
    saved_bank0_lsb = 0;
    saved_bank121_lsb = 0;
    saved_drum_program_127 = 0;
    saved_drum_program_120 = 0;
    element_reserve = 2;
    rcv_channel = 0;
    mono_poly = 1;
    key_assign = 1;
    part_mode = 0;
    assign_mode = 1;
    note_shift = 0;
    detune = 0;
    velocity_sense_depth = 64;
    velocity_sense_offset = 64;
    note_limit_low = 0;
    note_limit_high = 127;
    velocity_limit_low = 0;
    velocity_limit_high = 127;
    dry_level = 127;
    scale_tuning.fill(0);
    xg_raw.fill(0);
    // XG Multi Part defaults (XG spec Table 3-7, v1 pp.32-34).
    xg_raw[0x00] = 2;      // Element Reserve (part 10 = 0)
    xg_raw[0x01] = 0;      // Bank Select MSB (part 10 = 0x7F)
    xg_raw[0x02] = 0;      // Bank Select LSB
    xg_raw[0x03] = 0;      // Program Number
    xg_raw[0x04] = 0;      // Rcv Channel (part number; overridden per part)
    xg_raw[0x05] = 1;      // Mono/Poly Mode: Poly
    xg_raw[0x06] = 1;      // Same Note Number Key On Assign: Multi
    xg_raw[0x07] = 0;      // Part Mode: Normal (part 10 = 2)
    xg_raw[0x08] = 0x40;   // Note Shift center
    xg_raw[0x09] = 0x08;   // Detune nibble pack high (0x80 center)
    xg_raw[0x0A] = 0x00;   // Detune nibble pack low
    xg_raw[0x0B] = 0x64;   // Volume 100
    xg_raw[0x0C] = 0x40;   // Velocity Sense Depth
    xg_raw[0x0D] = 0x40;   // Velocity Sense Offset
    xg_raw[0x0E] = 0x40;   // Pan center
    xg_raw[0x0F] = 0x00;   // Note Limit Low
    xg_raw[0x10] = 0x7F;   // Note Limit High
    xg_raw[0x11] = 0x7F;   // Dry Level
    xg_raw[0x12] = 0x00;   // Chorus Send
    xg_raw[0x13] = 0x28;   // Reverb Send 40
    xg_raw[0x14] = 0x00;   // Variation Send
    // XG Multi Part defaults used by receive switches and controller matrices.
    for (int i = 0x15; i <= 0x1C; ++i) xg_raw[static_cast<size_t>(i)] = 64;
    xg_raw[0x1D] = 64; xg_raw[0x1E] = 64; xg_raw[0x1F] = 64;
    xg_raw[0x20] = 0x0A; xg_raw[0x21] = 0; xg_raw[0x22] = 0;
    xg_raw[0x23] = 0x42; xg_raw[0x24] = 64; xg_raw[0x25] = 64;
    xg_raw[0x26] = 0; xg_raw[0x27] = 0; xg_raw[0x28] = 0;
    for (int i = 0x30; i <= 0x40; ++i) xg_raw[static_cast<size_t>(i)] = 1;
    for (int i = 0x41; i <= 0x4C; ++i) xg_raw[static_cast<size_t>(i)] = 64;
    xg_raw[0x4D] = 64; xg_raw[0x4E] = 64; xg_raw[0x4F] = 64;
    xg_raw[0x50] = 0; xg_raw[0x51] = 0; xg_raw[0x52] = 0;
    xg_raw[0x53] = 64; xg_raw[0x54] = 64; xg_raw[0x55] = 64;
    xg_raw[0x56] = 0; xg_raw[0x57] = 0; xg_raw[0x58] = 0;
    xg_raw[0x59] = 0x10; xg_raw[0x5A] = 64; xg_raw[0x5B] = 64;
    xg_raw[0x5C] = 64; xg_raw[0x5D] = 0; xg_raw[0x5E] = 0; xg_raw[0x5F] = 0;
    xg_raw[0x60] = 0x11; xg_raw[0x61] = 64; xg_raw[0x62] = 64;
    xg_raw[0x63] = 64; xg_raw[0x64] = 0; xg_raw[0x65] = 0; xg_raw[0x66] = 0;
    xg_raw[0x67] = 0; xg_raw[0x68] = 0;
    xg_raw[0x69] = 64; xg_raw[0x6A] = 64; xg_raw[0x6B] = 64; xg_raw[0x6C] = 64;
    xg_raw[0x6D] = 0; xg_raw[0x6E] = 127;
    volume = kDefaultVolume;
    expression = 127;
    pan = 64;
    modulation = 0;
    ac_value.fill(0);
    resonance = 64;
    release_time = 64;
    attack_time = 64;
    brightness = 64;
    decay_time = 64;
    vibrato_rate = 64;
    vibrato_depth = 64;
    vibrato_delay = 64;
    reverb_send = kDefaultReverb;
    chorus_send = 0;
    variation_send = 0;
    sustain = 0;
    portamento = 0;
    sostenuto = 0;
    soft_pedal = 0;
    portamento_time = 0;
    portamento_control = 0xFF;
    channel_pressure = 0;
    pitch_bend = 8192;
    pitch_bend_range = 2;
    pitch_bend_cents = 0;
    fine_tune_cents = 0;
    coarse_tune_semitones = 0;
    rpn_msb = -1;
    rpn_lsb = -1;
    nrpn_msb = -1;
    nrpn_lsb = -1;
    data_entry = 0;
    poly_pressure.fill(0);
}

void PartState::reset_xg() {
    reset_midi();
}

void PartState::reset_gm() {
    reset_midi();
}

void PartState::reset_gs() {
    reset_midi();
}

void PartState::reset_xg_channel(uint8_t channel) {
    reset_xg();
    const uint8_t part = static_cast<uint8_t>(channel & 0x0F);
    const bool drum_part = part == 9;
    if (drum_part) {
        bank_msb = 0x7F;
        part_mode = 2;
    }
    rcv_channel = part;
    element_reserve = drum_part ? 0 : 2;
    xg_raw[0x00] = element_reserve;
    xg_raw[0x01] = bank_msb;
    xg_raw[0x02] = bank_lsb;
    xg_raw[0x03] = program;
    xg_raw[0x04] = rcv_channel;
    xg_raw[0x05] = mono_poly;
    xg_raw[0x06] = key_assign;
    xg_raw[0x07] = part_mode;
    active_bank_msb = bank_msb;
    active_bank_lsb = bank_lsb;
    active_program = program;
}

void PartState::apply_cc(uint8_t cc, uint8_t value) {
    switch (cc) {
        case 0:
            bank_msb = value;
            sysex_program_locked = false;
            bank_from_sysex = false;
            break;
        case 1: modulation = value; break;
        case 5: portamento_time = value; break;
        case 6:
            // RPN 00 05 (driver sub_39D8F) clears the data-entry LSB when
            // the MSB is written; other RPNs retain it for fine tuning.
            if (rpn_msb == 0 && rpn_lsb == 5) {
                data_entry = static_cast<uint16_t>(value << 7);
            } else {
                data_entry = static_cast<uint16_t>((data_entry & 0x7Fu) | (value << 7));
            }
            break;
        case 7: volume = value; break;
        case 10: pan = value; break;
        case 11: expression = value; break;
        case 32:
            bank_lsb = value;
            sysex_program_locked = false;
            bank_from_sysex = false;
            break;
        case 38: data_entry = static_cast<uint16_t>((data_entry & 0x3F80u) | (value & 0x7Fu)); break;
        case 64: sustain = value >= 64; break;
        case 65: portamento = value >= 64; break;
        case 66: sostenuto = value >= 64; break;
        case 67: soft_pedal = value >= 64; break;
        case 71: resonance = value; break;
        case 72: release_time = value; break;
        case 73: attack_time = value; break;
        case 74: brightness = value; break;
        case 75: decay_time = value; break;
        case 76: vibrato_rate = value; break;
        case 77: vibrato_depth = value; break;
        case 78: vibrato_delay = value; break;
        case 84: portamento_control = value; break;
        case 91: reverb_send = value; break;
        case 93: chorus_send = value; break;
        case 94: variation_send = value; break;
        case 96: if (data_entry < 0x3FFF) ++data_entry; break;
        case 97: if (data_entry > 0) --data_entry; break;
        case 98:
            if (rpn_msb >= 0 || rpn_lsb >= 0) {
                rpn_msb = rpn_lsb = -1;
                nrpn_msb = nrpn_lsb = -1;
            }
            nrpn_lsb = value;
            break;
        case 99:
            if (rpn_msb >= 0 || rpn_lsb >= 0) {
                rpn_msb = rpn_lsb = -1;
                nrpn_msb = nrpn_lsb = -1;
            }
            nrpn_msb = value;
            break;
        case 100:
            if (nrpn_msb >= 0 || nrpn_lsb >= 0) {
                nrpn_msb = nrpn_lsb = -1;
                rpn_msb = rpn_lsb = -1;
            }
            rpn_lsb = value;
            break;
        case 101:
            if (nrpn_msb >= 0 || nrpn_lsb >= 0) {
                nrpn_msb = nrpn_lsb = -1;
                rpn_msb = rpn_lsb = -1;
            }
            rpn_msb = value;
            break;
        case 120: // All Sound Off
            break;
        case 121: // Reset All Controllers
            // DB50XG manual: reset modulation, expression, pedals,
            // pitch bend, aftertouch, and portamento control; RPN/NRPN
            // numbers and data are not reset.
            modulation = 0;
            expression = 127;
            sustain = 0;
            portamento = 0;
            sostenuto = 0;
            soft_pedal = 0;
            portamento_control = 0xFF;
            pitch_bend = 8192;
            pitch_bend_cents = 0;
            channel_pressure = 0;
            poly_pressure.fill(0);
            break;
        case 122: break;  // Local Control
        case 123: break;  // All Notes Off
        case 124:
        case 125:
        case 126:
        case 127:
            break;
        default:
            break;
    }
    if (cc == 6 || cc == 38 || cc == 96 || cc == 97) {
        apply_registered_parameter();
    }
}

void PartState::apply_registered_parameter() {
    const int msb = static_cast<int>((data_entry >> 7) & 0x7Fu);
    if (rpn_msb >= 0 && rpn_lsb >= 0) {
        if (rpn_lsb == 0) {
            int range = msb < 0 ? 0 : msb;
            const int max_range = allow_extended_pitch_bend ? 127 : 24;
            if (range > max_range) range = max_range;
            pitch_bend_range = static_cast<uint8_t>(range);
            const int raw_range = 64 + range;
            xg_raw[0x23] = static_cast<uint8_t>(raw_range > 127 ? 127 : raw_range);
        } else if (rpn_lsb == 1) {
            const int v = static_cast<int>(data_entry & 0x3FFFu);
            fine_tune_cents = static_cast<int16_t>(
                ((v - 8192) * 100) / 8192);
            if (fine_tune_cents < -100) fine_tune_cents = -100;
            if (fine_tune_cents > 100) fine_tune_cents = 100;
        } else if (rpn_lsb == 2) {
            int coarse = msb - 64;
            if (allow_extended_pitch_bend) {
                if (coarse < -64) coarse = -64;
                if (coarse > 63) coarse = 63;
            } else {
                if (coarse < -24) coarse = -24;
                if (coarse > 24) coarse = 24;
            }
            coarse_tune_semitones = static_cast<int8_t>(coarse);
        } else if (rpn_msb == 0 && rpn_lsb == 3) {
            // RPN 00 03 Tuning Program Select: no tuning-program table exists
            // in NativeEngine; keep the handler explicit as a no-op.
        } else if (rpn_msb == 0 && rpn_lsb == 4) {
            // RPN 00 04 Tuning Bank Select: no tuning-bank implementation
            // exists in NativeEngine; keep the handler explicit as a no-op.
        } else if (rpn_msb == 0 && rpn_lsb == 5) {
            // RPN 00 05 Modulation Sensitivity (GM2 required). Driver
            // sub_39D8F/sub_39DDD store clamp((5 * data_entry) >> 5, 0, 127)
            // in the part's MW LFO pitch modulation depth (XG Multi Part
            // 0x20, default 10). `data_entry` is cleared to the new MSB on
            // CC6 above, matching the driver's LSB clear for this RPN.
            int sensitivity = (5 * static_cast<int>(data_entry)) >> 5;
            if (sensitivity > 127) sensitivity = 127;
            xg_raw[0x20] = static_cast<uint8_t>(sensitivity);
        }
    } else if (nrpn_msb >= 0 && nrpn_lsb >= 0 && nrpn_msb == 1) {
        switch (nrpn_lsb) {
            case 0x08: vibrato_rate = static_cast<uint8_t>(msb); break;
            case 0x09: vibrato_depth = static_cast<uint8_t>(msb); break;
            case 0x0A: vibrato_delay = static_cast<uint8_t>(msb); break;
            case 0x20: brightness = static_cast<uint8_t>(msb); break;
            case 0x21: resonance = static_cast<uint8_t>(msb); break;
            case 0x63: attack_time = static_cast<uint8_t>(msb); break;
            case 0x64: decay_time = static_cast<uint8_t>(msb); break;
            case 0x66: release_time = static_cast<uint8_t>(msb); break;
            // Optional XG part HPF/EQ blocks (NRPN 01 24/25/30..3F):
            // NativeEngine has no part-level HPF/EQ DSP, so these handlers
            // are intentionally no-ops (matching the original S-YXG50
            // driver, which ignores the optional blocks).
            case 0x24:
            case 0x25:
            case 0x30: case 0x31: case 0x32: case 0x33:
            case 0x34: case 0x35: case 0x36: case 0x37:
            case 0x38: case 0x39: case 0x3A: case 0x3B:
            case 0x3C: case 0x3D: case 0x3E: case 0x3F:
                break;
            default: break;
        }
    }
}

void PartState::apply_program(uint8_t value) {
    program = value & 0x7F;
    sysex_program_locked = false;
}

void PartState::apply_pitch_bend(uint8_t lsb, uint8_t msb) {
    pitch_bend = static_cast<uint16_t>(((msb & 0x7F) << 7) | (lsb & 0x7F));
    // Driver sub_3459E: clamp positive full-scale to 0x2000, scale by
    // 800 * pitch-bend-range cents (part+35 - 64), then arithmetic shift
    // right 16 bits (floor division by 65536).
    int delta = static_cast<int>(pitch_bend) - 0x2000;
    if (delta >= 8190) delta = 0x2000;
    const long long product =
        static_cast<long long>(delta) *
        static_cast<long long>(800 * static_cast<int>(pitch_bend_range));
    const long long shifted = product >= 0
        ? (product >> 16)
        : -(((-product) + 65535) >> 16);
    pitch_bend_cents = static_cast<int16_t>(shifted);
}

MidiState::MidiState() {
    reset_xg();
}

void MidiState::reset_xg() {
    for (size_t ch = 0; ch < parts.size(); ++ch) {
        parts[ch].reset_xg_channel(static_cast<uint8_t>(ch));
    }
}

void MidiState::reset_gm() {
    for (size_t ch = 0; ch < parts.size(); ++ch) {
        parts[ch].reset_xg_channel(static_cast<uint8_t>(ch));
    }
}

void MidiState::reset_gs() {
    for (size_t ch = 0; ch < parts.size(); ++ch) {
        parts[ch].reset_xg_channel(static_cast<uint8_t>(ch));
    }
}

void MidiState::handle_sysex(const std::vector<uint8_t>& bytes) {
    ++sysex_events;
    const auto info = classify_sysex(bytes);
    switch (info.kind) {
        case SysExKind::XgParameter:
            if (is_reset_sysex(info)) {
                reset_xg();
                xg_resets++;
            } else {
                ++xg_parameter_events;
            }
            break;
        case SysExKind::GmReset:
        case SysExKind::GmOff:
        case SysExKind::Gm2Reset:
            reset_gm();
            gm_resets++;
            break;
        case SysExKind::XgReset:
            reset_xg();
            xg_resets++;
            break;
        case SysExKind::GsReset:
        case SysExKind::Tg300bOn:
            reset_gs();
            gs_resets++;
            break;
        case SysExKind::XgBulkDump:
            ++xg_parameter_events;
            break;
        default:
            break;
    }
}

void MidiState::handle_midi(const std::vector<uint8_t>& bytes) {
    if (bytes.empty()) {
        return;
    }
    const uint8_t status = bytes[0];
    if (status == 0xFE) {
        ++active_sensing_events;
        return;
    }
    if (status >= 0xF0) {
        return;
    }
    const uint8_t hi = status & 0xF0u;
    const uint8_t channel = status & 0x0Fu;
    const uint8_t d1 = bytes.size() > 1 ? bytes[1] : 0;
    const uint8_t d2 = bytes.size() > 2 ? bytes[2] : 0;
    auto& part = parts[channel];
    switch (hi) {
        case 0x80:
            if (d1 < 128) active_notes[channel][d1] = 0;
            ++note_off;
            break;
        case 0x90:
            if (d2 == 0) {
                if (d1 < 128) active_notes[channel][d1] = 0;
                ++note_off;
            } else {
                if (d1 < 128) active_notes[channel][d1] = 1;
                ++note_on;
            }
            break;
        case 0xA0:
            break;
        case 0xB0:
            ++cc_events;
            part.apply_cc(d1, d2);
            break;
        case 0xC0:
            part.apply_program(d1);
            break;
        case 0xD0:
            part.channel_pressure = d1;
            break;
        case 0xE0:
            part.apply_pitch_bend(d1, d2);
            break;
        default:
            break;
    }
}

void MidiState::handle_smf_event(const SmfEvent& ev) {
    if (ev.kind == SmfEventKind::SysEx) {
        handle_sysex(ev.data);
    } else if (ev.kind == SmfEventKind::Midi) {
        handle_midi(ev.data);
    }
}

}  // namespace sxg
