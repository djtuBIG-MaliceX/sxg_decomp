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
    volume = kDefaultVolume;
    expression = 127;
    pan = 64;
    modulation = 0;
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
    channel_pressure = 0;
    pitch_bend = 8192;
    rpn_msb = 127;
    rpn_lsb = 127;
    nrpn_msb = 127;
    nrpn_lsb = 127;
    data_entry = 0;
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

void PartState::apply_cc(uint8_t cc, uint8_t value) {
    switch (cc) {
        case 0: bank_msb = value; break;
        case 1: modulation = value; break;
        case 6: data_entry = static_cast<uint16_t>((data_entry & 0x7Fu) | (value << 7)); break;
        case 7: volume = value; break;
        case 10: pan = value; break;
        case 11: expression = value; break;
        case 32: bank_lsb = value; break;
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
        case 91: reverb_send = value; break;
        case 93: chorus_send = value; break;
        case 94: variation_send = value; break;
        case 96: if (data_entry < 0x3FFF) ++data_entry; break;
        case 97: if (data_entry > 0) --data_entry; break;
        case 98: nrpn_lsb = value; break;
        case 99: nrpn_msb = value; break;
        case 100: rpn_lsb = value; break;
        case 101: rpn_msb = value; break;
        case 120: // All Sound Off
        case 121: // Reset All Controllers
            modulation = 0;
            expression = 127;
            sustain = 0;
            portamento = 0;
            sostenuto = 0;
            soft_pedal = 0;
            pitch_bend = 8192;
            channel_pressure = 0;
            rpn_msb = 127;
            rpn_lsb = 127;
            nrpn_msb = 127;
            nrpn_lsb = 127;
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
}

void PartState::apply_program(uint8_t value) {
    program = value & 0x7F;
}

void PartState::apply_pitch_bend(uint8_t lsb, uint8_t msb) {
    pitch_bend = static_cast<uint16_t>((msb << 7) | (lsb & 0x7F));
}

MidiState::MidiState() {
    reset_xg();
}

void MidiState::reset_xg() {
    for (auto& part : parts) {
        part.reset_xg();
    }
}

void MidiState::reset_gm() {
    for (auto& part : parts) {
        part.reset_gm();
    }
}

void MidiState::reset_gs() {
    for (auto& part : parts) {
        part.reset_gs();
    }
}

void MidiState::handle_sysex(const std::vector<uint8_t>& bytes) {
    ++sysex_events;
    const auto info = classify_sysex(bytes);
    switch (info.kind) {
        case SysExKind::GmReset:
        case SysExKind::Gm2Reset:
            reset_gm();
            gm_resets++;
            break;
        case SysExKind::XgReset:
            reset_xg();
            xg_resets++;
            break;
        case SysExKind::GsReset:
            reset_gs();
            gs_resets++;
            break;
        case SysExKind::XgParameter:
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
