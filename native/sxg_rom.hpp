// Portable S-YXG50 metadata and wave-ROM decoder.
// Mirrors tools/sxg_rom.py and the driver's sub_15E2A/sub_16733 behavior.
#pragma once

#include <array>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

namespace sxg {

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
    bool big_layout = false;
    size_t voice_map2_offset = 0;
    bool has_voice_map2 = false;
    bool has_msb48_row = false;
    size_t msb48_row_offset = 0;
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
std::vector<uint8_t> decode_encrypted_wave(const Metadata& meta,
                                           const std::vector<uint8_t>& encrypted);
// Accepted wave inputs: original encrypted S-YXG50 ROM, stage-1 buffer,
// decrypted signed PCM (rom/decrypted/*.plain.bin), and SXG-Create-NF
// unsigned U8/U16 .UPCM files. decode_wave returns signed plain PCM;
// wave_to_stage1 returns the engine-internal stage-1 representation.
DecodedWave decode_wave(const Metadata& meta, const std::vector<uint8_t>& input,
                        const std::string& format);
std::vector<uint8_t> wave_to_stage1(const Metadata& meta,
                                    const std::vector<uint8_t>& input,
                                    std::string* effective_format = nullptr);
std::vector<uint8_t> decode_sxgmasys(const std::vector<uint8_t>& data);

std::vector<uint8_t> read_file(const std::string& path);
void write_file(const std::string& path, const std::vector<uint8_t>& data);
std::string hex_u32(uint32_t value);

}  // namespace sxg
