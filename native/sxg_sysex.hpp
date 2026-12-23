// Native SysEx and controller classification for the S-YXG50 implementation.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace sxg {

enum class SysExKind {
    Unknown,
    GmReset,
    Gm2Reset,
    XgReset,
    GsReset,
    Tg300bOn,
    XgParameter,
    XgBulkDump,
    GsParameter,
    MasterVolume,
    MasterTuning,
    Other,
};

struct SysExInfo {
    SysExKind kind = SysExKind::Unknown;
    uint8_t manufacturer = 0;
    uint8_t device = 0;
    uint8_t model_id = 0;
    uint32_t address = 0;
    bool has_address = false;
    std::vector<uint8_t> payload;
};

SysExInfo classify_sysex(const std::vector<uint8_t>& bytes);
const char* sysex_kind_name(SysExKind kind);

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
