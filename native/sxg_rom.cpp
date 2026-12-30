#include "sxg_rom.hpp"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace sxg {
// Native extension for SXG-Create-NF-style patched-table loading: big-layout
// tables and their unencrypted unsigned U8/U16 .UPCM wave data are accepted
// alongside the original classic encrypted / decrypted S-YXG50 ROM formats.

namespace {

uint16_t be16(const uint8_t* p) {
    return static_cast<uint16_t>((static_cast<uint16_t>(p[0]) << 8) |
                                 static_cast<uint16_t>(p[1]));
}

uint32_t be24(const uint8_t* p) {
    return (static_cast<uint32_t>(p[0]) << 16) |
           (static_cast<uint32_t>(p[1]) << 8) |
           static_cast<uint32_t>(p[2]);
}

uint32_t be32(const uint8_t* p) {
    return (static_cast<uint32_t>(p[0]) << 24) |
           (static_cast<uint32_t>(p[1]) << 16) |
           (static_cast<uint32_t>(p[2]) << 8) |
           static_cast<uint32_t>(p[3]);
}

uint32_t le32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

std::string c_string(const uint8_t* p, size_t n) {
    size_t len = 0;
    while (len < n && p[len] != 0) {
        ++len;
    }
    return std::string(reinterpret_cast<const char*>(p), len);
}

std::vector<std::pair<size_t, size_t>> union_ranges(
    std::vector<std::pair<size_t, size_t>> ranges) {
    ranges.erase(
        std::remove_if(ranges.begin(), ranges.end(),
                       [](const auto& r) { return r.second <= r.first; }),
        ranges.end());
    std::sort(ranges.begin(), ranges.end());
    std::vector<std::pair<size_t, size_t>> out;
    for (const auto& r : ranges) {
        if (out.empty() || r.first > out.back().second) {
            out.push_back(r);
        } else if (r.second > out.back().second) {
            out.back().second = r.second;
        }
    }
    return out;
}

bool depth_matches(int bit_depth, bool is_8bit) {
    if (bit_depth == 8) return is_8bit;
    if (bit_depth == 16) return !is_8bit;
    return true;
}

void append_sample_range(
    std::vector<std::pair<size_t, size_t>>& ranges,
    const SampleRecord& rec, int bit_depth, size_t wave_size) {
    if (!depth_matches(bit_depth, rec.is_8bit())) {
        return;
    }
    const int64_t start_signed = rec.start_signed();
    if (start_signed < 0) {
        return;
    }
    const size_t start = static_cast<size_t>(start_signed);
    const uint64_t end_signed = static_cast<uint64_t>(rec.anchor) +
                                static_cast<uint64_t>(rec.scale()) *
                                    static_cast<uint64_t>(rec.b_after);
    if (start >= wave_size || end_signed <= start) {
        return;
    }
    const size_t end = end_signed > wave_size
                           ? wave_size
                           : static_cast<size_t>(end_signed);
    if (end > start) {
        ranges.emplace_back(start, end);
    }
}

// Variant banks embed names and headers inside section 16, so only records
// reachable from the section-15 wave index chains (plus internal drum
// descriptors referenced by kit blocks) are real sample regions. Walking all
// 16-byte chunks would treat names/text as sample bounds and corrupt valid
// samples when applying the stage-1/unsigned conversions.
std::vector<std::pair<size_t, size_t>> variant_sample_ranges(
    const Metadata& meta, int bit_depth, size_t wave_size) {
    std::vector<std::pair<size_t, size_t>> ranges;
    const size_t sec15_off = meta.section_offsets[15];
    const size_t sec15_size = meta.section_sizes[15];
    const size_t sec16_off = meta.section_offsets[16];
    const size_t sec16_size = meta.section_sizes[16];
    if (sec16_off > meta.bytes.size() ||
        sec16_size > meta.bytes.size() - sec16_off) {
        return ranges;
    }
    const bool table32 = has_32bit_sample_table(meta.layout);
    const size_t entry_size = table32 ? 4 : 2;
    if (sec15_off <= meta.bytes.size() &&
        sec15_size <= meta.bytes.size() - sec15_off) {
        for (size_t idx = 0; idx * entry_size + entry_size <= sec15_size;
             ++idx) {
            const uint8_t* p = meta.bytes.data() + sec15_off + idx * entry_size;
            const uint32_t offset =
                table32 ? le32(p)
                        : static_cast<uint32_t>(p[0] | (p[1] << 8));
            // TyRUS/Vampire use 0 for "unused"; RU/YmF store 16-bit byte
            // offsets where 0 is a valid pointer to sample record 0.
            if ((table32 && offset == 0) || offset >= sec16_size) {
                continue;
            }
            size_t off = offset;
            for (size_t steps = 0; steps < 512 && off + 16 <= sec16_size;
                 ++steps) {
                const size_t record_index = off / 16;
                if (record_index < meta.records.size()) {
                    append_sample_range(ranges, meta.records[record_index],
                                        bit_depth, wave_size);
                }
                const uint8_t raw_high = meta.bytes[sec16_off + off + 15];
                if ((raw_high & 0x80u) != 0 ||
                    (raw_high & 0x7Fu) >= 127u) {
                    break;
                }
                off += 16;
            }
        }
    }
    // Internal section-5 drum samples referenced by kit blocks.
    const size_t sec4_off = meta.section_offsets[4];
    const size_t sec4_size = meta.section_sizes[4];
    const size_t sec5_off = meta.section_offsets[5];
    const size_t sec5_size = meta.section_sizes[5];
    if (sec4_off <= meta.bytes.size() &&
        sec4_size <= meta.bytes.size() - sec4_off &&
        sec5_off <= meta.bytes.size() &&
        sec5_size <= meta.bytes.size() - sec5_off) {
        std::vector<uint8_t> seen(sec5_size, 0);
        const size_t block_count = sec4_size / 256;
        for (size_t block = 0; block < block_count; ++block) {
            const uint8_t* kit = meta.bytes.data() + sec4_off + block * 256;
            for (size_t note = 0; note < 128; ++note) {
                const uint16_t doff = static_cast<uint16_t>(
                    kit[note * 2] | (kit[note * 2 + 1] << 8));
                if (doff == 0xFFFFu || doff + 30 > sec5_size ||
                    seen[doff] != 0) {
                    continue;
                }
                seen[doff] = 1;
                const uint8_t* d =
                    meta.bytes.data() + sec5_off + doff;
                if (!is_internal_drum_descriptor(meta, d)) {
                    continue;
                }
                SampleRecord rec;
                decode_drum_sample_record(meta, d, rec);
                append_sample_range(ranges, rec, bit_depth, wave_size);
            }
        }
    }
    return union_ranges(std::move(ranges));
}

std::vector<std::pair<size_t, size_t>> compute_sample_ranges(
    const Metadata& meta, int bit_depth, size_t wave_size) {
    if (is_variant_layout(meta.layout)) {
        return variant_sample_ranges(meta, bit_depth, wave_size);
    }
    std::vector<std::pair<size_t, size_t>> ranges;
    for (const auto& rec : meta.records) {
        if (bit_depth == 8 && !rec.is_8bit()) {
            continue;
        }
        if (bit_depth == 16 && rec.is_8bit()) {
            continue;
        }
        const int64_t start_signed = rec.start_signed();
        if (start_signed < 0) {
            continue;
        }
        size_t start = static_cast<size_t>(start_signed);
        size_t end = rec.end();
        if (start > end || start >= wave_size) {
            continue;
        }
        end = std::min(end, wave_size);
        if (end > start) {
            ranges.emplace_back(start, end);
        }
    }
    // SXG-Create-NF big tables keep internal drum samples in section 5
    // rather than the wavedata table. Their regions still need the same
    // unsigned-to-signed UPCM conversion as melodic wave records.
    if (meta.big_layout && meta.section_offsets[5] <= meta.bytes.size() &&
        meta.section_sizes[5] <=
            meta.bytes.size() - meta.section_offsets[5]) {
        const size_t sec5 = meta.section_offsets[5];
        const size_t sec5_size = meta.section_sizes[5];
        for (size_t off = 0; off + 30 <= sec5_size; off += 30) {
            const uint8_t* d = meta.bytes.data() + sec5 + off;
            if (d[17] != 0xFF) {
                continue;  // external drum voice
            }
            const uint32_t a = be24(d + 18);
            const uint32_t b = be24(d + 21);
            const uint32_t address = be32(d + 24);
            const bool is_8bit = (address & 0x80000000u) != 0;
            // bit_depth 0 means "all sample regions" for stage-1 transform;
            // depth-filtered calls (8/16) select matching samples only.
            if (bit_depth != 0 && (bit_depth == 8) != is_8bit) {
                continue;
            }
            const int64_t scale = is_8bit ? 1 : 2;
            const int64_t anchor = static_cast<int64_t>(address & 0x3FFFFFFFu);
            const int64_t start_signed = anchor - scale * static_cast<int64_t>(a);
            const int64_t end_signed = anchor + scale * static_cast<int64_t>(b);
            if (start_signed < 0 || end_signed <= start_signed) {
                continue;
            }
            const size_t start = static_cast<size_t>(start_signed);
            if (start >= wave_size) {
                continue;
            }
            const size_t end =
                std::min(static_cast<size_t>(end_signed), wave_size);
            if (end > start) {
                ranges.emplace_back(start, end);
            }
        }
    }
    return union_ranges(std::move(ranges));
}

std::vector<uint8_t> xor_ranges(std::vector<uint8_t> data,
                                const std::vector<std::pair<size_t, size_t>>& ranges,
                                uint8_t value) {
    for (const auto& [start, end] : ranges) {
        for (size_t i = start; i < end; ++i) {
            data[i] ^= value;
        }
    }
    return data;
}

// SXG-Create-NF .UPCM wave data is raw unsigned U8 / U16LE PCM. Convert the
// sample regions to signed PCM so the same smoothness/auto-detection and
// stage-1 conversion paths handle classic and patched-table waves uniformly.
std::vector<uint8_t> unsigned_from_plain_pcm(const Metadata& meta,
                                             const std::vector<uint8_t>& data) {
    std::vector<uint8_t> out = data;
    for (const auto& [start, end] : compute_sample_ranges(meta, 8, out.size())) {
        for (size_t i = start; i < end; ++i) {
            out[i] ^= 0x80u;
        }
    }
    for (const auto& [start, end] : compute_sample_ranges(meta, 16, out.size())) {
        for (size_t i = start; i + 1 < end; i += 2) {
            out[i + 1] ^= 0x80u;
        }
    }
    return out;
}

// Big-layout detection for SXG-Create-NF / "Full"-DLL tables. The model
// magic covers current MU100/MU128/MU1000/MU2000 outputs; the wavedata index
// size (32-bit entries, >256 multisamples) also identifies any renamed table.
bool is_big_layout_magic(const std::string& magic) {
    return magic.rfind("SXG MU100", 0) == 0 ||
           magic.rfind("SXG MU128", 0) == 0 ||
           magic.rfind("SXG MU2000", 0) == 0;
}

double pcm_smoothness(const std::vector<uint8_t>& data, const Metadata& meta) {
    double best = 1e9;
    for (int depth : {8, 16}) {
        auto ranges = compute_sample_ranges(meta, depth, data.size());
        std::vector<int> values;
        for (const auto& [start, end] : ranges) {
            size_t take = std::min<size_t>(end - start, 4096);
            if (depth == 8) {
                for (size_t i = 0; i < take; ++i) {
                    int v = data[start + i];
                    values.push_back(v >= 128 ? v - 256 : v);
                }
            } else {
                take &= ~size_t{1};
                for (size_t i = 0; i + 1 < take; i += 2) {
                    int16_t v = static_cast<int16_t>(
                        static_cast<uint16_t>(data[start + i]) |
                        (static_cast<uint16_t>(data[start + i + 1]) << 8));
                    values.push_back(v >> 8);
                }
            }
            if (values.size() > 200000) {
                break;
            }
        }
        if (values.size() >= 2) {
            long long diff = 0;
            for (size_t i = 1; i < values.size(); ++i) {
                diff += std::abs(values[i] - values[i - 1]);
            }
            best = std::min(best, static_cast<double>(diff) /
                                      static_cast<double>(values.size() - 1));
        }
    }
    return best;
}

}  // namespace

std::vector<std::pair<size_t, size_t>> sample_ranges(const Metadata& meta,
                                                     int bit_depth,
                                                     size_t wave_size) {
    return compute_sample_ranges(meta, bit_depth, wave_size);
}

Metadata Metadata::parse(const std::vector<uint8_t>& data) {
    if (data.size() >= 8 && std::memcmp(data.data(), "UTG VPRM", 8) == 0) {
        throw std::runtime_error(
            "SGP2 UTG VPRM metadata is not supported by the S-YXG50 native "
            "engine; use sxg_native_tool rom-info/rom-decode (see sxg_sgp2) or "
            "sxg_vst_play --vst for SGP2 reference playback");
    }
    if (data.size() < 0x64) {
        throw std::runtime_error("metadata file shorter than 100-byte header");
    }
    Metadata meta;
    meta.bytes = data;
    meta.magic = c_string(data.data(), 16);
    meta.wave_name = c_string(data.data() + 0x10, 16);
    meta.header_flags = data[0x1F];

    if (meta.magic.rfind("S-YXG2018", 0) == 0) {
        meta.layout = RomLayout::Sxg2018Ru;
    } else if (meta.magic.rfind("TyRUS", 0) == 0) {
        meta.layout = RomLayout::TyRus;
    } else if (meta.magic.rfind("Vampire", 0) == 0) {
        meta.layout = RomLayout::Vampire;
    } else if (meta.magic.rfind("YmF-724", 0) == 0) {
        meta.layout = RomLayout::Ymf724;
    } else if (is_big_layout_magic(meta.magic) ||
               meta.section_sizes[15] > 256 * 2) {
        meta.layout = RomLayout::SxgBig;
    } else {
        meta.layout = RomLayout::Classic;
    }

    size_t offset = 0x64;
    for (size_t i = 0; i < 17; ++i) {
        meta.section_sizes[i] = le32(data.data() + 0x20 + i * 4);
        meta.section_offsets[i] = offset;
        offset += meta.section_sizes[i];
    }
    if (offset > data.size()) {
        throw std::runtime_error("metadata section table extends past end of file");
    }
    const size_t table_end = offset;
    meta.big_layout = meta.layout == RomLayout::SxgBig;

    // SXG-Create-NF big tables may append a MAP2 voice-map appendix:
    //   +0x04    default map (0 = MU Native, 1 = MU Basic)
    //   +0x05    nonzero when the MSB 48/LSB row exists at +0x408
    //   +0x08    4 x 128 drum program rows (GS/XG/SFX/GM2)
    //   +0x208   4 x 128 bank map rows (GS/SFX/XG/GM2)
    //   +0x408   128-byte MSB 48/LSB bank row
    if (table_end + 8 <= data.size() &&
        std::memcmp(data.data() + table_end, "MAP2", 4) == 0) {
        meta.has_voice_map2 = true;
        meta.voice_map2_offset = table_end;
        meta.voice_map_default_basic = data[table_end + 4] != 0;
        if (table_end + 0x408 <= data.size()) {
            meta.has_voice_map_appendix = true;
            meta.voice_map_drum_rows_offset = table_end + 8;
            meta.voice_map_bank_rows_offset = table_end + 0x208;
        }
        if (data[table_end + 5] != 0 &&
            table_end + 0x408 + 128 <= data.size()) {
            meta.has_msb48_row = true;
            meta.msb48_row_offset = table_end + 0x408;
        }
    }

    const size_t sec16 = meta.section_offsets[16];
    const size_t sec16_size = meta.section_sizes[16];
    if (sec16 > data.size() || sec16 + sec16_size > data.size()) {
        throw std::runtime_error("section 16 extends past end of metadata");
    }
    const size_t count = sec16_size / 16;
    meta.records.reserve(count);
    for (size_t i = 0; i < count; ++i) {
        const uint8_t* r = data.data() + sec16 + i * 16;
        SampleRecord rec;
        rec.flags0 = r[0];
        rec.base_key_candidate = r[1];
        rec.tone_candidate = r[2];
        rec.a_before = be24(r + 3);
        rec.b_after = be24(r + 6);
        if (has_big_sample_record(meta.layout)) {
            uint64_t anchor = be32(r + 9);
            if (meta.layout == RomLayout::Vampire) {
                // Vampire anchors are 16-bit sample frame offsets.
                anchor *= 2u;
            }
            rec.anchor = anchor > 0xFFFFFFFFull
                             ? 0xFFFFFFFFu
                             : static_cast<uint32_t>(anchor);
            rec.flags12 = r[13];
            rec.byte13 = 0;
        } else {
            rec.anchor = be24(r + 9);
            rec.flags12 = r[12];
            rec.byte13 = r[13];
        }
        rec.key_low = r[14];
        rec.key_high = r[15] & 0x7F;
        meta.records.push_back(rec);
    }
    return meta;
}

const char* rom_layout_name(RomLayout layout) {
    switch (layout) {
        case RomLayout::Classic: return "classic";
        case RomLayout::SxgBig: return "sxg-big";
        case RomLayout::Sxg2018Ru: return "s-yxg2018ru";
        case RomLayout::TyRus: return "tyrus";
        case RomLayout::Vampire: return "vampire";
        case RomLayout::Ymf724: return "ymf-724";
    }
    return "unknown";
}

bool is_internal_drum_descriptor(const Metadata& meta,
                                 const uint8_t* descriptor) {
    switch (meta.layout) {
        case RomLayout::SxgBig:
        case RomLayout::Vampire:
            return descriptor[17] == 0xFF;
        default:
            return descriptor[16] == 0xFF;
    }
}

void decode_drum_sample_record(const Metadata& meta, const uint8_t* d,
                               SampleRecord& record) {
    record = SampleRecord{};
    switch (meta.layout) {
        case RomLayout::Classic:
            record.a_before = be16(d + 19);
            record.b_after = be24(d + 21);
            record.anchor = be24(d + 24);
            record.flags12 = d[27];
            record.byte13 = d[28];
            break;
        case RomLayout::SxgBig: {
            record.a_before = be24(d + 18);
            record.b_after = be24(d + 21);
            const uint32_t address = be32(d + 24);
            record.anchor = address & 0x3FFFFFFFu;
            record.flags12 =
                (address & 0x80000000u) != 0 ? 0x80u : 0u;
            record.byte13 = d[28];
            break;
        }
        case RomLayout::Sxg2018Ru:
            record.a_before = be24(d + 19);
            record.b_after = be16(d + 22);
            record.anchor = be32(d + 24);
            record.flags12 = 0;
            record.byte13 = d[28];
            break;
        case RomLayout::TyRus: {
            record.a_before = be24(d + 18);
            record.b_after = be24(d + 21);
            record.anchor = be24(d + 24);
            record.flags12 = 0;
            record.byte13 = d[28];
            break;
        }
        case RomLayout::Vampire: {
            record.a_before = be24(d + 18);
            record.b_after = be24(d + 21);
            uint64_t anchor = be24(d + 24);
            anchor *= 2u;  // 16-bit sample frames -> bytes
            record.anchor = anchor > 0xFFFFFFFFull
                                ? 0xFFFFFFFFu
                                : static_cast<uint32_t>(anchor);
            record.flags12 = 0;
            record.byte13 = d[28];
            break;
        }
        case RomLayout::Ymf724:
            record.a_before = be16(d + 19);
            record.b_after = be16(d + 21);
            record.anchor = be32(d + 23);
            record.flags12 = d[27];
            record.byte13 = d[28];
            break;
    }
}

std::vector<uint8_t> stage1_decrypt(const std::vector<uint8_t>& encrypted) {
    std::vector<uint8_t> out(encrypted.size());
    uint8_t key = 0x5D;
    for (size_t i = 0; i < encrypted.size(); ++i) {
        uint8_t t = static_cast<uint8_t>(encrypted[i] ^ key ^ static_cast<uint8_t>(i));
        key = static_cast<uint8_t>(~key);
        out[i] = static_cast<uint8_t>(((t << 4) | (t >> 4)) ^ 0x5C);
    }
    return out;
}

std::vector<uint8_t> stage1_inverse(const std::vector<uint8_t>& stage1) {
    std::vector<uint8_t> out(stage1.size());
    uint8_t key = 0x5D;
    for (size_t i = 0; i < stage1.size(); ++i) {
        uint8_t v = static_cast<uint8_t>(stage1[i] ^ 0x5C);
        uint8_t t = static_cast<uint8_t>((v << 4) | (v >> 4));
        out[i] = static_cast<uint8_t>(t ^ key ^ static_cast<uint8_t>(i));
        key = static_cast<uint8_t>(~key);
    }
    return out;
}

std::vector<uint8_t> decode_plain_from_stage1(const Metadata& meta,
                                              const std::vector<uint8_t>& stage1) {
    // The engine converts both 8-bit and 16-bit stage-1 sample bytes to signed
    // PCM by XORing every byte with 0xDC (16-bit: ((word^0x5CDC)-0x8000)).
    return xor_ranges(stage1, sample_ranges(meta, 0, stage1.size()), 0xDC);
}

void decode_plain_wave_to_stage1_in_place(const Metadata& meta, uint8_t* data,
                                          size_t size) {
    if (data == nullptr) return;
    for (const auto& [start, end] : sample_ranges(meta, 0, size)) {
        for (size_t i = start; i < end; ++i) {
            data[i] ^= 0xDCu;
        }
    }
}

void decode_variant_wave_to_stage1_in_place(const Metadata& meta,
                                            uint8_t* data, size_t size) {
    if (data == nullptr) return;
    // Equivalent to decode_wave(..., "variant-pcm") followed by the stage-1
    // XOR, but without allocating intermediate copies of the wave file.
    for (const auto& [start, end] : sample_ranges(meta, 8, size)) {
        for (size_t i = start; i < end; ++i) {
            data[i] ^= 0x80u;
        }
    }
    if (meta.layout == RomLayout::TyRus) {
        for (const auto& [start, end] : sample_ranges(meta, 16, size)) {
            for (size_t i = start; i < end; ++i) {
                data[i] ^= 0xFFu;
            }
        }
    }
    decode_plain_wave_to_stage1_in_place(meta, data, size);
}

std::vector<uint8_t> decode_encrypted_wave(const Metadata& meta,
                                           const std::vector<uint8_t>& encrypted) {
    return decode_plain_from_stage1(meta, stage1_decrypt(encrypted));
}

DecodedWave decode_wave(const Metadata& meta, const std::vector<uint8_t>& input,
                        const std::string& format) {
    if (format == "plain") {
        return {input, "plain"};
    }
    if (format == "stage1") {
        return {decode_plain_from_stage1(meta, input), "stage1"};
    }
    if (format == "encrypted") {
        return {decode_encrypted_wave(meta, input), "encrypted"};
    }
    if (format == "upcm" || format == "unsigned") {
        return {unsigned_from_plain_pcm(meta, input), "upcm"};
    }
    const auto variant_pcm = [&]() {
        std::vector<uint8_t> out = input;
        for (const auto& [start, end] : sample_ranges(meta, 8, out.size())) {
            for (size_t i = start; i < end; ++i) {
                out[i] ^= 0x80u;
            }
        }
        // TyRUS's patched 16-bit sample reader returns ~word (XOR 0xFFFF)
        // instead of signed PCM; the engine's dry mix stage then restores
        // positive polarity. Canonical PCM stores the reader's inverted word
        // so the shared NativeEngine produces the same audible phase.
        if (meta.layout == RomLayout::TyRus) {
            for (const auto& [start, end] :
                 sample_ranges(meta, 16, out.size())) {
                for (size_t i = start; i < end; ++i) {
                    out[i] ^= 0xFFu;
                }
            }
        }
        return out;
    };
    if (format == "variant") {
        return {variant_pcm(), "variant-pcm"};
    }
    if (format != "auto") {
        throw std::runtime_error("unknown format: " + format);
    }
    // Hacked VST banks pair with plain PCM waves: signed 16-bit LE and
    // unsigned 8-bit (format bit 7). Only the 8-bit regions need the 0x80
    // center shift; skip the smoothness detector because their tables are
    // huge and section 16 contains non-sample strings.
    if (has_variant_pcm(meta.layout)) {
        return {variant_pcm(), "variant-pcm"};
    }

    // SXG-Create-NF unencrypted tables set header 0x1F bit 0 and pair with
    // unsigned U8/U16 .UPCM files; test signed plain vs UPCM without paying
    // for stage-1/encrypted copies of large (tens of MB) wave data.
    DecodedWave best;
    double best_score = 1e300;
    bool best_is_input = false;
    auto consider = [&](const char* name, std::vector<uint8_t>&& data) {
        const double score = pcm_smoothness(data, meta);
        if (score < best_score) {
            best_score = score;
            best.effective_format = name;
            best.bytes = std::move(data);
            best_is_input = false;
        }
    };
    const double plain_score = pcm_smoothness(input, meta);
    best_score = plain_score;
    best.effective_format = "plain";
    best_is_input = true;
    consider("upcm", unsigned_from_plain_pcm(meta, input));
    if ((meta.header_flags & 0x01u) == 0) {
        consider("stage1", decode_plain_from_stage1(meta, input));
        consider("encrypted", decode_encrypted_wave(meta, input));
    }
    if (best_is_input) {
        best.bytes = input;
    }
    return best;
}

std::vector<uint8_t> wave_to_stage1(const Metadata& meta,
                                    const std::vector<uint8_t>& input,
                                    std::string* effective_format) {
    auto decoded = decode_wave(meta, input, "auto");
    if (effective_format != nullptr) {
        *effective_format = decoded.effective_format;
    }
    // Plain signed PCM -> engine stage-1 representation (bytewise XOR 0xDC
    // over sample regions). decode_plain_from_stage1 is its own inverse.
    return decode_plain_from_stage1(meta, decoded.bytes);
}

std::vector<uint8_t> decode_sxgmasys(const std::vector<uint8_t>& data) {
    if (data.size() < 108) {
        throw std::runtime_error("sxgmasys.tbl must be 108 bytes");
    }
    std::vector<uint8_t> out = data;
    uint8_t key = (out[16 + 44] & 0x10) ? 0xEB : 0xAC;
    const int rot = key == 0xEB ? 5 : 1;
    for (size_t i = 0; i < 92; ++i) {
        out[16 + i] ^= key;
    }
    const uint8_t saved44 = out[16 + 44];
    for (size_t i = 0; i < 92; ++i) {
        uint8_t x = out[16 + i];
        out[16 + i] = static_cast<uint8_t>((x >> rot) | (x << (8 - rot)));
    }
    out[16 + 44] = saved44;
    return out;
}

std::vector<uint8_t> read_file(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        throw std::runtime_error("cannot open input file: " + path);
    }
    in.seekg(0, std::ios::end);
    const auto size = in.tellg();
    if (size < 0) {
        throw std::runtime_error("cannot determine file size: " + path);
    }
    in.seekg(0, std::ios::beg);
    std::vector<uint8_t> data(static_cast<size_t>(size));
    if (!data.empty()) {
        in.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(data.size()));
        if (!in) {
            throw std::runtime_error("failed to read file: " + path);
        }
    }
    return data;
}

void write_file(const std::string& path, const std::vector<uint8_t>& data) {
    std::ofstream out(path, std::ios::binary);
    if (!out) {
        throw std::runtime_error("cannot open output file: " + path);
    }
    if (!data.empty()) {
        out.write(reinterpret_cast<const char*>(data.data()),
                  static_cast<std::streamsize>(data.size()));
    }
    if (!out) {
        throw std::runtime_error("failed to write file: " + path);
    }
}

std::string hex_u32(uint32_t value) {
    std::ostringstream ss;
    ss << "0x" << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << value;
    return ss.str();
}

}  // namespace sxg
