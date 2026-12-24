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
};

// mode is byte_CF1E0: 0 = GS path, 1 = XG path, other = XG index table.
// Returns nullptr for custom voices (the program's dynamic E8A0C list), which
// are not part of the static ROM tables.
const uint8_t* find_prevoice(const Metadata& meta, uint8_t mode,
                             uint8_t bank_msb, uint8_t bank_lsb,
                             uint8_t program, PreVoiceInfo* info = nullptr);

// Resolve an ext drum voice from a section-5 drum descriptor. Classic tables
// use 16-bit bank-A offsets and big SXG-Create-NF tables use 32-bit offsets;
// internal drum samples return nullptr.
const uint8_t* find_drum_ext_voice(const Metadata& meta,
                                   const uint8_t* descriptor,
                                   size_t* available = nullptr);

// Element i is at base + 2 + 78*i, valid only when header[1] bit i is set.
const uint8_t* prevoice_element(const PreVoiceInfo& pv, int index);

// sub_3F56F normal path: section 15 index -> section 16 record, scanning until
// the record's key high byte covers note.  element[0] == 0xFF (dynamic SFX/
// drum list) is not handled here and returns nullptr.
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
