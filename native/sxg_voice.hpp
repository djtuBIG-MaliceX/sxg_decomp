// Portable pre-voice/element and sample-record lookup (sub_3F468/sub_3F56F).
#pragma once

#include "sxg_rom.hpp"

#include <cstddef>
#include <cstdint>

namespace sxg {

struct PreVoiceInfo {
    const uint8_t* base = nullptr;
    size_t available = 0;
    uint8_t id = 0;
    uint8_t flags = 0;
    int element_count = 0;
    int element_stride = 78;
    // Vampire header byte 1 is an element count rather than a flag bitmask.
    bool count_is_elements = false;
};

// Fill PreVoiceInfo from a pre-voice header using the metadata layout's
// element stride and count/flag semantics.
void init_prevoice_info(const Metadata& meta, const uint8_t* base,
                        size_t available, PreVoiceInfo* info);

// Read one voice-map byte for a layout section. SXG-Create-NF MAP2 appendix
// tables can swap sections 0..3 (drum programs) and 7..10 (voice bank maps)
// to the MU Basic rows when `basic_voice_map` is set.
bool metadata_map_byte(const Metadata& meta, size_t section, size_t index,
                       bool basic_voice_map, uint8_t* out);

// mode is byte_CF1E0: 0 = GS path, 1 = XG path, other = XG index table.
// Returns nullptr for custom voices (the program's dynamic E8A0C list), which
// are not part of the static ROM tables.
const uint8_t* find_prevoice(const Metadata& meta, uint8_t mode,
                             uint8_t bank_msb, uint8_t bank_lsb,
                             uint8_t program, PreVoiceInfo* info = nullptr,
                             bool basic_voice_map = false);

// VampireXG variation rows fill unsupported programs with explicit placeholder
// voices named "NNN = Grand Pno " or "NNN = Empty     " (16-byte voice name
// immediately before the pre-voice header). Treat them as missing so capital
// tone fallback resolves bank 0 LSB 0 with the requested program number.
bool prevoice_is_placeholder(const Metadata& meta,
                             const uint8_t* prevoice, int program);

// Resolve an ext drum voice from a section-5 drum descriptor. Classic/RU/YmF
// tables use 16-bit bank-A offsets; SXG-Create-NF/TyRUS/Vampire use 32-bit
// offsets and may address the section-13+14 voice area; internal drum samples
// return nullptr.
const uint8_t* find_drum_ext_voice(const Metadata& meta,
                                   const uint8_t* descriptor,
                                   size_t* available = nullptr);

// Element i is at base + 2 + stride*i. Classic/RU/YmF/YmF724 require header[1]
// bit i; Vampire treats header[1] as an element count. TyRUS/Vampire use a
// 79-byte stride.
const uint8_t* prevoice_element(const PreVoiceInfo& pv, int index);

// sub_3F56F normal path: section 15 index -> section 16 record, scanning until
// the record's key high byte covers note. Classic/RU/YmF use an 8-bit wave
// index in element[0]; TyRUS/Vampire use a 16-bit index in
// element[0] | element[0x4E] << 8. A 0xFF/0xFFFF selector (dynamic SFX/drum
// list) is not handled here and returns nullptr.
const SampleRecord* find_sample_record(const Metadata& meta,
                                       const uint8_t* element,
                                       uint8_t note);

// sub_16B05 sample bounds (all offsets in the stage-1 wave buffer):
// start = loop_start - scale*start_offset,
// end   = loop_start + scale*loop_length,
// loop_start = start + scale (clamped to the anchor/start when it reaches end).
struct VoiceSampleBounds {
    int64_t start = 0;
    int64_t loop_start = 0;
    int64_t anchor = 0;
    int64_t end = 0;
};
VoiceSampleBounds voice_sample_bounds(const SampleRecord& rec);

}  // namespace sxg
