#include "sxg_sysex.hpp"

namespace sxg {

SysExInfo classify_sysex(const std::vector<uint8_t>& bytes) {
    SysExInfo info;
    if (bytes.size() < 3 || bytes.front() != 0xF0) {
        return info;
    }
    size_t end = bytes.size();
    if (bytes.back() == 0xF7) {
        --end;
    }
    if (end <= 1) {
        return info;
    }
    info.manufacturer = bytes[1];

    if (info.manufacturer == 0x7F) {
        // Universal Real-Time: F0 7F <dev> <subID1> <subID2> <data...> F7.
        info.device = bytes[2];
        info.sub_id = bytes.size() > 4 ? bytes[4] : 0;
        if (bytes.size() >= 6 && bytes[3] == 0x04) {
            info.payload.assign(bytes.begin() + 5, bytes.begin() + end);
            switch (bytes[4]) {
                case 0x01: info.kind = SysExKind::MasterVolume; break;
                case 0x03: info.kind = SysExKind::MasterFineTuning; break;
                case 0x04: info.kind = SysExKind::MasterCoarseTuning; break;
                case 0x05: info.kind = SysExKind::GlobalParameterControl; break;
                default: info.kind = SysExKind::Other; break;
            }
        } else if (bytes.size() >= 6 && bytes[3] == 0x09) {
            info.payload.assign(bytes.begin() + 5, bytes.begin() + end);
            info.kind = SysExKind::UniversalRealtime09;
        } else if (bytes.size() >= 6 && bytes[3] == 0x0A &&
                   bytes[4] == 0x01) {
            info.payload.assign(bytes.begin() + 5, bytes.begin() + end);
            info.kind = SysExKind::UniversalRealtime0A;
        } else if (bytes.size() >= 6 && bytes[3] == 0x0A) {
            // Only 0A 01 Key-Based Instrument Controllers is present in the
            // original SGP2.OLD real-time 0x7F dispatch table; other 0A
            // subIDs are intentionally ignored.
            info.kind = SysExKind::Other;
        } else {
            // Universal Real-Time 08 08 Scale/Octave Tuning Adjust is
            // intentionally ignored: original S-YXG50 WDM and VST probes
            // (F0 7F 7F 08 08 ... F7) are bit-identical to no message, and
            // SGP2.OLD's real-time 0x7F dispatch table omits 08 08 (only the
            // 7E non-real-time table carries it). Only 7E 08 08 is applied.
            info.kind = SysExKind::Other;
        }
        return info;
    }

    if (info.manufacturer == 0x7E) {
        // Universal Non-Real-Time: F0 7E <dev> 09 01/02/03 or 08 08 F7.
        info.device = bytes[2];
        info.sub_id = bytes.size() > 4 ? bytes[4] : 0;
        if (bytes.size() >= 5 && bytes[3] == 0x09) {
            if (bytes[4] == 0x01) {
                info.kind = SysExKind::GmReset;
            } else if (bytes[4] == 0x02) {
                info.kind = SysExKind::GmOff;
            } else if (bytes[4] == 0x03) {
                info.kind = SysExKind::Gm2Reset;
            } else {
                info.kind = SysExKind::Other;
            }
            return info;
        }
        if (bytes.size() >= 6 && bytes[4] == 0x08 && bytes[3] == 0x08) {
            info.kind = SysExKind::MidiTuningScale;
            info.payload.assign(bytes.begin() + 5, bytes.begin() + end);
            return info;
        }
        info.kind = SysExKind::Other;
        return info;
    }

    if (info.manufacturer == 0x43) {
        // Yamaha TG300B mode on (GS-compatible mode alias used by DB50XG):
        // F0 43 71 7E 09 01 F7.
        if (bytes.size() >= 6 && bytes[2] == 0x71 && bytes[3] == 0x7E &&
            bytes[4] == 0x09 && bytes[5] == 0x01) {
            info.device = bytes[2];
            info.kind = SysExKind::Tg300bOn;
            return info;
        }
        // XG native bulk dump: F0 43 0n 4C <countH countL>
        // <addrH addrM addrL> <data...> <checksum> F7.
        if (bytes.size() >= 10 && (bytes[2] & 0xF0) == 0x00 &&
            (bytes[3] == 0x4C || bytes[3] == 0x4B)) {
            info.device = bytes[2];
            info.model_id = bytes[3];
            const size_t count = (static_cast<size_t>(bytes[4] & 0x7F) << 7) |
                                 static_cast<size_t>(bytes[5] & 0x7F);
            info.address = (static_cast<uint32_t>(bytes[6] & 0x7F) << 16) |
                           (static_cast<uint32_t>(bytes[7] & 0x7F) << 8) |
                           static_cast<uint32_t>(bytes[8] & 0x7F);
            info.has_address = true;
            const size_t data_start = 9;
            const size_t available = end > data_start ? end - data_start : 0;
            // A trailing checksum byte follows the payload; tolerate dumps
            // that omit it only when the count is zero.
            const size_t payload_len = count == 0 ? 0
                : (available > count ? count : available);
            if (payload_len > 0) {
                info.payload.assign(bytes.begin() + data_start,
                                    bytes.begin() + data_start + payload_len);
            }
            info.kind = SysExKind::XgBulkDump;
            return info;
        }
        // Yamaha native parameter change: F0 43 1n 4C <addr> <data...> F7
        // (0x49/0x48 are legacy query/format variants).
        if (bytes.size() >= 7 && (bytes[2] & 0xF0) == 0x10) {
            info.device = bytes[2];
            if (bytes[3] == 0x4C || bytes[3] == 0x4B ||
                bytes[3] == 0x49 || bytes[3] == 0x48) {
                info.model_id = bytes[3];
                info.address = (static_cast<uint32_t>(bytes[4]) << 16) |
                               (static_cast<uint32_t>(bytes[5]) << 8) |
                               static_cast<uint32_t>(bytes[6]);
                info.has_address = true;
                const size_t data_start = 7;
                if (data_start < end) {
                    info.payload.assign(bytes.begin() + data_start, bytes.begin() + end);
                }
                if (bytes[3] == 0x4C && info.address == 0x00007E) {
                    info.kind = SysExKind::XgReset;
                } else if (bytes[3] == 0x49 || bytes[3] == 0x4B) {
                    info.kind = SysExKind::XgBulkDump;
                } else {
                    info.kind = SysExKind::XgParameter;
                }
                return info;
            }
        }
        if (bytes.size() >= 10 && (bytes[2] & 0xF0) == 0x10 &&
            bytes[3] == 0x27 && bytes[4] == 0x30 &&
            bytes[5] == 0x00 && bytes[6] == 0x00) {
            info.kind = SysExKind::MasterTuning;
            info.device = bytes[2];
            info.payload.assign(bytes.begin() + 7, bytes.begin() + end);
            return info;
        }
        info.kind = SysExKind::Other;
        return info;
    }

    if (info.manufacturer == 0x41) {
        // Roland GS: F0 41 <dev> 42 12 <addr...> <data...> <checksum> F7.
        // The original driver requires the trailing checksum byte (though it
        // ignores its value), so a message without one is not accepted.
        if (bytes.size() >= 11 && (bytes[2] & 0xF0) == 0x10 &&
            bytes[3] == 0x42 && bytes[4] == 0x12) {
            info.device = bytes[2];
            info.address = (static_cast<uint32_t>(bytes[5]) << 16) |
                           (static_cast<uint32_t>(bytes[6]) << 8) |
                           static_cast<uint32_t>(bytes[7]);
            info.has_address = true;
            // Original driver ignores the checksum value but always consumes
            // the final byte before F7 as the checksum (minimum valid frame
            // was enforced above).
            const size_t data_end = end > 8 ? end - 1 : 8;
            if (8 < data_end) {
                info.payload.assign(bytes.begin() + 8, bytes.begin() + data_end);
            }
            // Standard GS Reset is 40 00 7F 00. The original driver also
            // treats the legacy/variant address 00 00 7F 00 as GS Reset
            // (probe: ASKM1388-style reset was bit-identical to 40 00 7F).
            info.kind = ((info.address == 0x40007F ||
                          info.address == 0x00007F) &&
                         !info.payload.empty() && info.payload[0] == 0x00)
                            ? SysExKind::GsReset
                            : SysExKind::GsParameter;
            return info;
        }
        info.kind = SysExKind::Other;
        return info;
    }

    info.kind = SysExKind::Other;
    return info;
}

bool decode_xg_part_sysex(const std::vector<uint8_t>& bytes, uint8_t& part,
                          uint8_t& low, const uint8_t*& data, size_t& len) {
    if (bytes.size() < 8 || bytes[0] != 0xF0 || bytes[1] != 0x43 ||
        (bytes[2] & 0xF0) != 0x10 || bytes[3] != 0x4C ||
        bytes[4] != 0x08) {
        return false;
    }
    size_t end = bytes.size();
    if (bytes.back() == 0xF7) {
        --end;
    }
    if (end <= 7 || bytes[5] >= 16) {
        return false;
    }
    part = bytes[5];
    low = bytes[6] & 0x7F;
    data = bytes.data() + 7;
    len = end - 7;
    return true;
}

bool is_reset_sysex(const SysExInfo& info) {
    switch (info.kind) {
        case SysExKind::GmReset:
        case SysExKind::GmOff:
        case SysExKind::Gm2Reset:
        case SysExKind::XgReset:
        case SysExKind::GsReset:
        case SysExKind::Tg300bOn:
            return true;
        case SysExKind::XgParameter:
            return info.model_id == 0x4C && info.has_address &&
                   info.address == 0x00007F;
        default:
            return false;
    }
}

const char* sysex_kind_name(SysExKind kind) {
    switch (kind) {
        case SysExKind::Unknown: return "unknown";
        case SysExKind::GmReset: return "gm-reset";
        case SysExKind::GmOff: return "gm-off";
        case SysExKind::Gm2Reset: return "gm2-reset";
        case SysExKind::XgReset: return "xg-reset";
        case SysExKind::GsReset: return "gs-reset";
        case SysExKind::Tg300bOn: return "tg300b-on";
        case SysExKind::XgParameter: return "xg-parameter";
        case SysExKind::XgBulkDump: return "xg-bulk-dump";
        case SysExKind::GsParameter: return "gs-parameter";
        case SysExKind::MasterVolume: return "master-volume";
        case SysExKind::MasterFineTuning: return "master-fine-tuning";
        case SysExKind::MasterCoarseTuning: return "master-coarse-tuning";
        case SysExKind::GlobalParameterControl: return "global-parameter-control";
        case SysExKind::UniversalRealtime09: return "universal-realtime-09";
        case SysExKind::UniversalRealtime0A: return "universal-realtime-0a";
        case SysExKind::MidiTuningScale: return "midi-tuning-scale";
        case SysExKind::MasterTuning: return "master-tuning";
        case SysExKind::Other: return "other";
    }
    return "unknown";
}

CcRole cc_role(uint8_t cc) {
    switch (cc) {
        case 0: return CcRole::BankSelectMSB;
        case 1: return CcRole::Modulation;
        case 5: return CcRole::PortamentoTime;
        case 6: return CcRole::DataEntryMSB;
        case 7: return CcRole::Volume;
        case 10: return CcRole::Pan;
        case 11: return CcRole::Expression;
        case 32: return CcRole::BankSelectLSB;
        case 38: return CcRole::DataEntryLSB;
        case 64: return CcRole::Sustain;
        case 65: return CcRole::Portamento;
        case 66: return CcRole::Sostenuto;
        case 67: return CcRole::SoftPedal;
        case 71: return CcRole::Resonance;
        case 72: return CcRole::ReleaseTime;
        case 73: return CcRole::AttackTime;
        case 74: return CcRole::Brightness;
        case 75: return CcRole::DecayTime;
        case 76: return CcRole::VibratoRate;
        case 77: return CcRole::VibratoDepth;
        case 78: return CcRole::VibratoDelay;
        case 84: return CcRole::PortamentoControl;
        case 91: return CcRole::ReverbSend;
        case 93: return CcRole::ChorusSend;
        case 94: return CcRole::VariationSend;
        case 96: return CcRole::DataIncrement;
        case 97: return CcRole::DataDecrement;
        case 98: return CcRole::NrpnLsb;
        case 99: return CcRole::NrpnMsb;
        case 100: return CcRole::RpnLsb;
        case 101: return CcRole::RpnMsb;
        case 120: return CcRole::AllSoundOff;
        case 121: return CcRole::ResetAllControllers;
        case 122: return CcRole::LocalControl;
        case 123: return CcRole::AllNotesOff;
        case 124: return CcRole::OmniOff;
        case 125: return CcRole::OmniOn;
        case 126: return CcRole::MonoMode;
        case 127: return CcRole::PolyMode;
        default: return CcRole::Other;
    }
}

const char* cc_role_name(CcRole role) {
    switch (role) {
        case CcRole::BankSelectMSB: return "bank-select-msb";
        case CcRole::Modulation: return "modulation";
        case CcRole::PortamentoTime: return "portamento-time";
        case CcRole::DataEntryMSB: return "data-entry-msb";
        case CcRole::Volume: return "volume";
        case CcRole::Pan: return "pan";
        case CcRole::Expression: return "expression";
        case CcRole::BankSelectLSB: return "bank-select-lsb";
        case CcRole::DataEntryLSB: return "data-entry-lsb";
        case CcRole::Sustain: return "sustain";
        case CcRole::Portamento: return "portamento";
        case CcRole::Sostenuto: return "sostenuto";
        case CcRole::SoftPedal: return "soft-pedal";
        case CcRole::Resonance: return "resonance";
        case CcRole::ReleaseTime: return "release-time";
        case CcRole::AttackTime: return "attack-time";
        case CcRole::Brightness: return "brightness";
        case CcRole::DecayTime: return "decay-time";
        case CcRole::VibratoRate: return "vibrato-rate";
        case CcRole::VibratoDepth: return "vibrato-depth";
        case CcRole::VibratoDelay: return "vibrato-delay";
        case CcRole::PortamentoControl: return "portamento-control";
        case CcRole::ReverbSend: return "reverb-send";
        case CcRole::ChorusSend: return "chorus-send";
        case CcRole::VariationSend: return "variation-send";
        case CcRole::DataIncrement: return "data-increment";
        case CcRole::DataDecrement: return "data-decrement";
        case CcRole::NrpnLsb: return "nrpn-lsb";
        case CcRole::NrpnMsb: return "nrpn-msb";
        case CcRole::RpnLsb: return "rpn-lsb";
        case CcRole::RpnMsb: return "rpn-msb";
        case CcRole::AllSoundOff: return "all-sound-off";
        case CcRole::ResetAllControllers: return "reset-all-controllers";
        case CcRole::LocalControl: return "local-control";
        case CcRole::AllNotesOff: return "all-notes-off";
        case CcRole::OmniOff: return "omni-off";
        case CcRole::OmniOn: return "omni-on";
        case CcRole::MonoMode: return "mono-mode";
        case CcRole::PolyMode: return "poly-mode";
        case CcRole::Other: return "other";
    }
    return "other";
}

}  // namespace sxg
