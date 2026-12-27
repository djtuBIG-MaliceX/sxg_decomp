// Native SysEx and controller classification for the S-YXG50 implementation.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace sxg {

enum class SysExKind {
    Unknown,
    GmReset,
    GmOff,
    Gm2Reset,
    XgReset,
    GsReset,
    Tg300bOn,
    XgParameter,
    XgBulkDump,
    GsParameter,
    MasterVolume,
    MasterFineTuning,
    MasterCoarseTuning,
    GlobalParameterControl,
    UniversalRealtime09,
    UniversalRealtime0A,
    MidiTuningScale,
    MasterTuning,
    Other,
};

struct SysExInfo {
    SysExKind kind = SysExKind::Unknown;
    uint8_t manufacturer = 0;
    uint8_t device = 0;
    uint8_t model_id = 0;
    uint8_t sub_id = 0;
    uint32_t address = 0;
    bool has_address = false;
    std::vector<uint8_t> payload;
};

SysExInfo classify_sysex(const std::vector<uint8_t>& bytes);
const char* sysex_kind_name(SysExKind kind);
// True for messages that reset synth/player state, including XG All
// Parameter Reset (00 00 7F), which remains classified as XgParameter.
bool is_reset_sysex(const SysExInfo& info);

// Decodes an XG Multi Part parameter-change message
// F0 43 1n 4C 08 pp ll <data...> F7, returning the 0-based part number,
// low address byte, and a view of the data bytes inside `bytes` (the
// trailing F7 is excluded). Returns false for non-matching messages.
bool decode_xg_part_sysex(const std::vector<uint8_t>& bytes, uint8_t& part,
                          uint8_t& low, const uint8_t*& data, size_t& len);

// Accumulates SMF SysEx segments (F0 start followed by F7 continuation
// escapes) and emits only when a terminating F7 is present or on flush().
class SysExAssembler {
public:
    template <typename Emit>
    void feed(const std::vector<uint8_t>& bytes, Emit&& emit) {
        if (bytes.empty()) {
            return;
        }
        if (bytes.front() == 0xF0) {
            flush(emit);
            buffer_.assign(bytes.begin(), bytes.end());
        } else if (bytes.front() == 0xF7 && !buffer_.empty()) {
            if (bytes.size() == 1) {
                buffer_.push_back(0xF7);
            } else {
                buffer_.insert(buffer_.end(), bytes.begin() + 1, bytes.end());
            }
        } else {
            return;
        }
        if (!buffer_.empty() && buffer_.back() == 0xF7) {
            flush(emit);
        }
    }

    template <typename Emit>
    void flush(Emit&& emit) {
        if (!buffer_.empty()) {
            emit(buffer_);
            buffer_.clear();
        }
    }

private:
    std::vector<uint8_t> buffer_;
};

enum class CcRole {
    BankSelectMSB,
    Modulation,
    PortamentoTime,
    DataEntryMSB,
    Volume,
    Pan,
    Expression,
    BankSelectLSB,
    DataEntryLSB,
    Sustain,
    Portamento,
    Sostenuto,
    SoftPedal,
    Resonance,
    ReleaseTime,
    AttackTime,
    Brightness,
    DecayTime,
    VibratoRate,
    VibratoDepth,
    VibratoDelay,
    PortamentoControl,
    ReverbSend,
    ChorusSend,
    VariationSend,
    DataIncrement,
    DataDecrement,
    NrpnLsb,
    NrpnMsb,
    RpnLsb,
    RpnMsb,
    AllSoundOff,
    ResetAllControllers,
    LocalControl,
    AllNotesOff,
    OmniOff,
    OmniOn,
    MonoMode,
    PolyMode,
    Other,
};

CcRole cc_role(uint8_t cc);
const char* cc_role_name(CcRole role);

}  // namespace sxg
