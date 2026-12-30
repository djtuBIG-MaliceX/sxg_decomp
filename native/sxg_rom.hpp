// Portable S-YXG50 metadata and wave-ROM decoder.
// Mirrors tools/sxg_rom.py and the driver's sub_15E2A/sub_16733 behavior.
#pragma once

#include <array>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace sxg {

// Metadata table layouts. Classic and SXG-Create-NF big layouts are the
// original S-YXG50 and patched MU1000 table formats. The remaining entries
// are the 2018-2021 "hacked" S-YXG50 VST banks, which share the big-layout
// 32-bit sample records but differ in pre-voice tables, element size, wave
// selectors, drum descriptors, and sample anchor scaling.
enum class RomLayout : uint8_t {
    Classic = 0,
    SxgBig,
    Sxg2018Ru,
    TyRus,
    Vampire,
    Ymf724,
};

const char* rom_layout_name(RomLayout layout);

inline bool is_variant_layout(RomLayout layout) {
    return layout == RomLayout::Sxg2018Ru || layout == RomLayout::TyRus ||
           layout == RomLayout::Vampire || layout == RomLayout::Ymf724;
}

// Big-layout sample records (+0x09 32-bit anchor, +0x0D format byte) are
// shared by SXG-Create-NF and all four hacked VST banks.
inline bool has_big_sample_record(RomLayout layout) {
    return layout != RomLayout::Classic;
}

// 32-bit LE byte-offset tables instead of classic 16-bit selectors/offsets.
inline bool has_32bit_prevoice_table(RomLayout layout) {
    return layout == RomLayout::SxgBig || layout == RomLayout::TyRus ||
           layout == RomLayout::Vampire;
}

inline bool has_32bit_sample_table(RomLayout layout) {
    return layout == RomLayout::SxgBig || layout == RomLayout::TyRus ||
           layout == RomLayout::Vampire;
}

inline int element_stride_for_layout(RomLayout layout) {
    return (layout == RomLayout::TyRus || layout == RomLayout::Vampire)
               ? 79 : 78;
}

// TyRUS / Vampire store the wave index as element[0] | element[0x4E] << 8.
inline bool has_16bit_wave_index(RomLayout layout) {
    return layout == RomLayout::TyRus || layout == RomLayout::Vampire;
}

// Vampire pre-voice header byte 1 is an element count; other layouts use the
// classic flag bitmask (bit 0/1 select element 0/1).
inline bool has_prevoice_count_byte(RomLayout layout) {
    return layout == RomLayout::Vampire;
}

// TyRUS / Vampire subtract (element[75] << 8) | element[76] from sample A;
// classic/RU/YmF subtract (element[75] << 7) + element[76].
inline bool has_wide_pitch_trim(RomLayout layout) {
    return layout == RomLayout::TyRus || layout == RomLayout::Vampire;
}

// Hacked VST wave files are unencrypted PCM: unsigned 8-bit and signed
// 16-bit little-endian, converted to canonical signed PCM at load time.
inline bool has_variant_pcm(RomLayout layout) {
    return is_variant_layout(layout);
}

struct SampleRecord {
    uint8_t flags0 = 0;
    uint8_t base_key_candidate = 0;
    uint8_t tone_candidate = 0;
    uint32_t a_before = 0;
    uint32_t b_after = 0;
    uint32_t anchor = 0;
    uint8_t flags12 = 0;
    uint8_t byte13 = 0;
    uint8_t key_low = 0;
    uint8_t key_high = 0;
    // Big-layout tables (SXG-Create-NF patched-table format) store the format
    // byte at +0x0D and a 32-bit anchor at +0x09..+0x0C; parse folds both into
    // flags12/anchor so the classic layout fields stay uniform.

    bool is_8bit() const { return (flags12 & 0x80u) != 0; }
    int scale() const { return is_8bit() ? 1 : 2; }
    int64_t start_signed() const {
        return static_cast<int64_t>(anchor) -
               static_cast<int64_t>(scale()) * static_cast<int64_t>(a_before);
    }
    uint32_t start() const {
        const int64_t value = start_signed();
        return value > 0 ? static_cast<uint32_t>(value) : 0;
    }
    uint32_t end() const {
        return anchor + static_cast<uint32_t>(scale()) * b_after;
    }
};

// Metadata loader supports both the original classic S-YXG50 layout and the
// SXG-Create-NF-style big layout used by patched tables such as
// SXGMU1KX.TBL (32-bit voice/ext/wavedata offsets, 3-page 768 multisamples,
// 32-bit sample addresses, wide drum start/loop/address fields).
struct Metadata {
    std::vector<uint8_t> bytes;
    std::string magic;
    std::string wave_name;
    uint8_t header_flags = 0;
    // Legacy SXG-Create-NF big-layout flag (kept for existing callers/tests).
    bool big_layout = false;
    RomLayout layout = RomLayout::Classic;
    size_t voice_map2_offset = 0;
    bool has_voice_map2 = false;
    bool has_msb48_row = false;
    size_t msb48_row_offset = 0;
    // MAP2 appendix voice map rows (SXG-Create-NF Full tables). When present,
    // selecting the MU Basic map swaps sections 0..3 and 7..10 to these rows.
    bool has_voice_map_appendix = false;
    bool voice_map_default_basic = false;
    size_t voice_map_drum_rows_offset = 0;
    size_t voice_map_bank_rows_offset = 0;
    std::array<uint32_t, 17> section_sizes{};
    std::array<size_t, 17> section_offsets{};
    std::vector<SampleRecord> records;

    static Metadata parse(const std::vector<uint8_t>& data);
};

struct DecodedWave {
    std::vector<uint8_t> bytes;
    std::string effective_format;
};

std::vector<uint8_t> stage1_decrypt(const std::vector<uint8_t>& encrypted);
std::vector<uint8_t> stage1_inverse(const std::vector<uint8_t>& stage1);
std::vector<uint8_t> decode_plain_from_stage1(const Metadata& meta,
                                              const std::vector<uint8_t>& stage1);
// In-place wave decoders avoid allocating a second wave-sized buffer for large
// banks (for example the 1.44 GiB VampireXG .bsm). `data` must contain the
// complete wave file and is converted to the engine's stage-1 view in place.
void decode_plain_wave_to_stage1_in_place(const Metadata& meta, uint8_t* data,
                                          size_t size);
void decode_variant_wave_to_stage1_in_place(const Metadata& meta,
                                            uint8_t* data, size_t size);
// Sorted, merged byte ranges [start, end) of sample regions. bit_depth 0
// selects every sample region (used for the stage-1 XOR), 8/16 filter by
// record depth.
std::vector<std::pair<size_t, size_t>> sample_ranges(const Metadata& meta,
                                                     int bit_depth,
                                                     size_t wave_size);
std::vector<uint8_t> decode_encrypted_wave(const Metadata& meta,
                                           const std::vector<uint8_t>& encrypted);
// Accepted wave inputs: original encrypted S-YXG50 ROM, stage-1 buffer,
// decrypted signed PCM (rom/decrypted/*.plain.bin), SXG-Create-NF unsigned
// U8/U16 .UPCM files, and hacked-VST mixed PCM (unsigned 8-bit / signed
// 16-bit LE, format "variant"). decode_wave returns signed plain PCM;
// wave_to_stage1 returns the engine-internal stage-1 representation.
DecodedWave decode_wave(const Metadata& meta, const std::vector<uint8_t>& input,
                        const std::string& format);
std::vector<uint8_t> wave_to_stage1(const Metadata& meta,
                                    const std::vector<uint8_t>& input,
                                    std::string* effective_format = nullptr);
std::vector<uint8_t> decode_sxgmasys(const std::vector<uint8_t>& data);

// Decode one section-5 drum descriptor's sample fields using the metadata
// layout's field widths/scaling. Only the geometry fields of `record` are
// written (a_before/b_after/anchor/flags12/byte13).
void decode_drum_sample_record(const Metadata& meta, const uint8_t* descriptor,
                               SampleRecord& record);

// True when a drum descriptor references an internal section-5 sample region
// rather than an external pre-voice voice (section 6).
bool is_internal_drum_descriptor(const Metadata& meta,
                                 const uint8_t* descriptor);

std::vector<uint8_t> read_file(const std::string& path);
void write_file(const std::string& path, const std::vector<uint8_t>& data);
std::string hex_u32(uint32_t value);

}  // namespace sxg
