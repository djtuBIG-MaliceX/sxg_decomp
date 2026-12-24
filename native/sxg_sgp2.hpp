// Yamaha S-YXG2006LE (SGP2.DLL) metadata and two-stage wave-ROM support.
//
// The SGP2 metadata file ("UTG VPRM") is a different format from the
// S-YXG50 SXGBIN*.TBL tables: bank/program maps, voice descriptors and
// parameter records are stored in offset-indexed sections, while sample
// records point into the separate SXGDAT6L.TBL wave ROM.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

namespace sxg::sgp2 {

// True when data begins with the SGP2 metadata signature ("UTG VPRM").
bool is_metadata(const std::vector<uint8_t>& data);

// Sample record from metadata section 6 (20 bytes per record).
//
// Field meanings verified from SGP2.DLL:
//   10017050 copies the record into the runtime sample descriptor:
//     +8  -> loop anchor in 4-byte units (pointer = wave_base + 4 * anchor_words)
//     +12 -> attack/negative offset in 16-bit sample frames
//     +16 -> forward/loop length in 16-bit sample frames
//     +3  -> low 7 bits are a signed-7-bit pitch offset
//     +5  -> low 3 bits select the sample mode (3 = 16-bit PCM in this ROM)
//     +6  -> bit 6 loop flag, bit 7 flag, low 6 bits runtime field
//     +7  -> low 5 bits runtime field
//     +1 bit 7 -> runtime flag
// The sample region is [anchor - 2*attack_samples, anchor + 2*loop_samples)
// in bytes; this covers the complete wave ROM for the shipped table.
struct SampleRecord {
    static constexpr size_t kSize = 20;
    std::array<uint8_t, kSize> raw{};

    uint32_t field0 = 0;  // bytes +0..+2, preserved raw (unused by this path)
    uint8_t byte3 = 0;
    uint8_t byte4 = 0;
    uint8_t byte5 = 0;
    uint8_t byte6 = 0;
    uint8_t byte7 = 0;
    uint32_t anchor_words = 0;    // +8, byte anchor = 4 * anchor_words
    uint32_t attack_samples = 0;  // +12, 16-bit frames before anchor
    uint32_t loop_samples = 0;    // +16, 16-bit frames from anchor forward

    uint32_t anchor_byte() const { return anchor_words * 4u; }
    int64_t start_byte() const {
        return static_cast<int64_t>(anchor_byte()) -
               2LL * static_cast<int64_t>(attack_samples);
    }
    uint64_t end_byte() const {
        return static_cast<uint64_t>(anchor_byte()) +
               2ULL * static_cast<uint64_t>(loop_samples);
    }
    uint64_t frame_count() const {
        return static_cast<uint64_t>(attack_samples) + loop_samples;
    }
    int pitch_offset() const;  // signed 7-bit value from byte3
    uint8_t sample_mode() const { return static_cast<uint8_t>(byte5 & 7u); }
    bool loop_flag() const { return (byte6 & 0x40u) != 0; }
    bool flag_byte1_hi() const { return (raw[1] & 0x80u) != 0; }
    bool flag_byte6_hi() const { return (byte6 & 0x80u) != 0; }
    uint8_t byte6_low() const { return static_cast<uint8_t>(byte6 & 0x3Fu); }
    uint8_t byte7_low() const { return static_cast<uint8_t>(byte7 & 0x1Fu); }
};

struct ZoneEntry {
    static constexpr size_t kSize = 16;
    std::array<uint8_t, kSize> raw{};
    uint8_t key_high = 0;   // +0
    uint8_t key_low = 0;    // +1
    uint8_t vel_high = 0;   // +2
    uint8_t vel_low = 0;    // +3
    uint8_t byte4 = 0;
    uint8_t byte5 = 0;
    uint8_t layer_mask = 0; // +6
    uint8_t byte7 = 0;
    uint32_t field8 = 0;
    uint32_t param_index = 0;  // +12, index into section 3 parameter table
};

struct ZoneGroup {
    static constexpr size_t kSize = 12;
    std::array<uint8_t, kSize> raw{};
    uint8_t index = 0;        // +0
    uint8_t entry_count = 0;  // +1
    uint8_t transpose_raw = 0;  // +2, signed-7-bit value
    uint8_t key_center = 0;   // +3
    uint8_t scale_mode = 0;   // +4 & 7
    uint8_t scale_raw = 0;    // +4
    std::vector<ZoneEntry> entries;
};

struct Voice {
    uint32_t offset = 0;
    uint32_t size = 0;
    std::array<uint8_t, 16> header{};
    uint8_t type = 0;         // header +0
    uint8_t field1 = 0;       // header +1
    uint8_t group_count = 0;  // header +2
    std::vector<ZoneGroup> groups;
};

struct ParamRecord {
    static constexpr size_t kHeaderSize = 16;
    uint32_t offset = 0;
    uint32_t size = 0;
    std::array<uint8_t, kHeaderSize> header{};
    uint16_t field4 = 0;                 // +4 (0xFFFF in shipped table)
    uint16_t sample_index = 0;           // +6
    uint16_t secondary_sample_index = 0; // +8 (0xFFFF when absent)
    uint16_t field10 = 0;                // +10
};

struct DrumSetupEntry {
    static constexpr size_t kSize = 24;
    std::array<uint8_t, kSize> raw{};
    uint8_t& operator[](size_t i) { return raw[i]; }
    uint8_t operator[](size_t i) const { return raw[i]; }
};

struct EntryMatch {
    size_t voice_index = 0;
    size_t group_index = 0;
    size_t entry_index = 0;
    uint8_t key = 0;  // transposed key after group transpose/key-scaling
};

struct Metadata {
    std::vector<uint8_t> bytes;
    std::array<uint32_t, 10> offsets{};
    std::array<uint32_t, 10> section_sizes{};
    std::array<bool, 10> present{};

    // Section 0: bank map [msb][lsb] -> row (0..86, 0xFF = empty).
    const uint8_t* bank_map = nullptr;
    size_t bank_map_size = 0;
    // Section 1: program map [row][program] -> voice index, 87 x 128 u16.
    std::vector<uint16_t> program_map;
    size_t program_rows = 0;

    std::vector<Voice> voices;
    std::vector<ParamRecord> params;
    // Section 4: 4 x 128-byte key-zone modulation tables.
    std::vector<uint8_t> section4;
    // Section 5: 1064 x 128-byte velocity-zone modulation tables.
    std::vector<uint8_t> section5;
    std::vector<SampleRecord> samples;
    std::vector<DrumSetupEntry> drum_setup;

    static Metadata parse(const std::vector<uint8_t>& data);

    const uint8_t* section_data(size_t index) const;
    uint32_t section_size(size_t index) const;

    const SampleRecord* sample(uint16_t index) const;

    // True when section 0 maps (bank MSB, bank LSB) to an allocated program
    // row. The row itself may still contain no valid program entries.
    bool has_bank_row(uint8_t bank_msb, uint8_t bank_lsb) const;

    // Resolve (bank MSB, bank LSB, program) through sections 0 and 1.
    bool lookup_voice(uint8_t bank_msb, uint8_t bank_lsb, uint8_t program,
                      uint16_t* voice_index) const;

    // Parameter-record tree navigation helpers, matching SGP2.DLL:
    //   sub_1002C2C0 (leaf), sub_1002C320 (base block),
    //   sub_1002C380 (sub block), sub_1002C3F0 (deep block).
    // Offsets are absolute file offsets into `bytes`; 0 on failure.
    uint32_t param_record_offset(uint32_t param_index) const;
    uint32_t param_leaf_block(uint32_t param_index) const;
    uint32_t param_base_block(uint32_t param_index) const;
    uint32_t param_sub_block(uint32_t param_index) const;
    uint32_t param_deep_block(uint32_t param_index) const;

    // Curve byte from section 5 (1064 x 128 curves). Returns 0 when the
    // curve index/position is outside the section.
    uint8_t curve_byte(uint16_t curve_index, uint8_t position) const;

    // Find zones in a voice matching note/velocity after applying the group
    // transpose/key-scaling rules from sub_1002BFA0/sub_1002C950.
    std::vector<EntryMatch> find_entries(uint16_t voice_index, uint8_t note,
                                         uint8_t velocity,
                                         uint8_t layer_mask = 0) const;
};

// SGP2 wave ROM decryption. The DLL (sub_1004C900/sub_10002EF0) performs a
// flip/rotate stage followed by a pair swap and XOR 0x5A; the sample reader
// then XORs 0x5A again while reading, so plain PCM is the pair-swapped
// stage-1 output (this matches the supplied sxgdat6l.dec).
std::vector<uint8_t> decrypt_wave_plain(const std::vector<uint8_t>& encrypted);
std::vector<uint8_t> decrypt_wave_runtime(const std::vector<uint8_t>& encrypted);
std::vector<uint8_t> stage1_decrypt(const std::vector<uint8_t>& encrypted);
std::vector<uint8_t> stage1_encrypt(const std::vector<uint8_t>& stage1);
std::vector<uint8_t> encrypt_wave_plain(const std::vector<uint8_t>& plain);

// Auto-detect whether a wave file is the shipped two-stage encrypted ROM,
// the plain decoded PCM (sxgdat6l.dec), or the runtime XOR buffer and return
// plain 16-bit PCM suitable for playback.
std::vector<uint8_t> decode_wave_auto(const Metadata& metadata,
                                      const std::vector<uint8_t>& wave);

// Extract one sample region from plain (decoded) wave data as signed 16-bit
// little-endian PCM bytes, clipped to the wave bounds.
std::vector<uint8_t> sample_pcm_bytes(const SampleRecord& record,
                                      const std::vector<uint8_t>& wave_plain);

}  // namespace sxg::sgp2
