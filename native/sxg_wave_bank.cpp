#include "sxg_wave_bank.hpp"

#include "sxg_rom.hpp"
#include "sxg_sgp2.hpp"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <limits>
#include <stdexcept>

namespace sxg::bank {
namespace {

int signed7(uint8_t value) {
    return value < 64 ? static_cast<int>(value)
                      : static_cast<int>(value) - 128;
}

uint64_t clamp_u64(int64_t value) {
    return value < 0 ? 0 : static_cast<uint64_t>(value);
}

}  // namespace

int16_t WaveBank::read_s16(size_t frame, int channel) const {
    const size_t offset = (frame * 2u) + (channel > 0 ? 2u : 0u);
    if (offset + 1 >= pcm.size()) {
        return 0;
    }
    return static_cast<int16_t>(
        static_cast<uint16_t>(pcm[offset]) |
        (static_cast<uint16_t>(pcm[offset + 1]) << 8));
}

int8_t WaveBank::read_s8(size_t frame) const {
    if (frame >= pcm.size()) {
        return 0;
    }
    return static_cast<int8_t>(pcm[frame]);
}

namespace {

void apply_chunk_xor(uint8_t* chunk, size_t base, size_t chunk_size,
                     const std::vector<std::pair<size_t, size_t>>& ranges,
                     size_t& cursor, uint8_t mask) {
    const size_t limit = base + chunk_size;
    while (cursor < ranges.size() && ranges[cursor].second <= base) {
        ++cursor;
    }
    for (size_t i = cursor; i < ranges.size() && ranges[i].first < limit; ++i) {
        const size_t start = std::max(ranges[i].first, base);
        const size_t end = std::min(ranges[i].second, limit);
        for (size_t j = start - base; j < end - base; ++j) {
            chunk[j] ^= mask;
        }
    }
}

void populate_sygx50_samples(WaveBank& result, const Metadata& meta) {
    result.samples.reserve(meta.records.size());
    for (const SampleRecord& rec : meta.records) {
        SampleRegion region;
        region.bit_depth = rec.is_8bit() ? 8 : 16;
        region.channels = 1;
        const int64_t start_byte = rec.start_signed();
        region.start_frame = clamp_u64(start_byte);
        region.anchor_frame = static_cast<uint64_t>(rec.anchor);
        region.end_frame = static_cast<uint64_t>(rec.end());
        region.attack_frames = rec.a_before;
        region.loop_frames = rec.b_after;
        region.root_key = rec.base_key_candidate;
        region.loop = rec.b_after > 0;
        region.one_shot = false;
        region.source_flags = rec.flags12;
        result.samples.push_back(region);
    }
}

}  // namespace

WaveBank WaveBank::from_sygx50(const Metadata& meta,
                               const std::vector<uint8_t>& raw_wave,
                               std::string* effective_format) {
    std::vector<uint8_t> copy = raw_wave;
    return from_sygx50(meta, std::move(copy), effective_format);
}

WaveBank WaveBank::from_sygx50(const Metadata& meta,
                               std::vector<uint8_t>&& raw_wave,
                               std::string* effective_format) {
    if (has_variant_pcm(meta.layout)) {
        WaveBank result;
        result.stage1 = std::move(raw_wave);
        decode_variant_wave_to_stage1_in_place(
            meta, result.stage1.data(), result.stage1.size());
        result.source_format = "variant-pcm";
        if (effective_format != nullptr) {
            *effective_format = result.source_format;
        }
        populate_sygx50_samples(result, meta);
        return result;
    }
    DecodedWave decoded = decode_wave(meta, raw_wave, "auto");
    if (effective_format != nullptr) {
        *effective_format = decoded.effective_format;
    }
    WaveBank result;
    result.stage1 = std::move(decoded.bytes);
    decode_plain_wave_to_stage1_in_place(
        meta, result.stage1.data(), result.stage1.size());
    result.source_format = decoded.effective_format;
    populate_sygx50_samples(result, meta);
    return result;
}

WaveBank WaveBank::from_sygx50_file(const Metadata& meta,
                                    const std::string& wave_path,
                                    std::string* effective_format) {
    if (has_variant_pcm(meta.layout)) {
        return from_sygx50_variant_file(meta, wave_path, effective_format);
    }
    return from_sygx50(meta, read_file(wave_path), effective_format);
}

WaveBank WaveBank::from_sygx50_variant_file(
    const Metadata& meta, const std::string& wave_path,
    std::string* effective_format, size_t chunk_size) {
    if (!has_variant_pcm(meta.layout)) {
        throw std::runtime_error(
            "chunked wave loading requires a hacked variant layout");
    }
    if (chunk_size == 0 || (chunk_size & (chunk_size - 1)) != 0) {
        throw std::runtime_error(
            "chunked wave loading requires a power-of-two chunk size");
    }
    std::ifstream in(wave_path, std::ios::binary);
    if (!in) {
        throw std::runtime_error("cannot open input file: " + wave_path);
    }
    in.seekg(0, std::ios::end);
    const auto end_pos = in.tellg();
    if (end_pos < 0) {
        throw std::runtime_error("cannot determine file size: " + wave_path);
    }
    const uint64_t total64 = static_cast<uint64_t>(end_pos);
    if (total64 > std::numeric_limits<size_t>::max()) {
        throw std::runtime_error("wave file too large for this build: " +
                                 wave_path);
    }
    const size_t total = static_cast<size_t>(total64);
    in.seekg(0, std::ios::beg);

    // Precompute the same interval sets decode_variant_wave_to_stage1_in_place
    // uses, then apply them to each streamed chunk.
    const auto ranges_all = sample_ranges(meta, 0, total);
    const auto ranges_8 = sample_ranges(meta, 8, total);
    const auto ranges_16 =
        meta.layout == RomLayout::TyRus ? sample_ranges(meta, 16, total)
                                        : std::vector<std::pair<size_t, size_t>>{};

    WaveBank result;
    const size_t chunk_count = (total + chunk_size - 1) / chunk_size;
    result.stage1_chunks.resize(chunk_count);
    result.stage1_chunk_size = chunk_size;
    result.stage1_chunked_size = total;

    size_t cursor_all = 0;
    size_t cursor_8 = 0;
    size_t cursor_16 = 0;
    for (size_t index = 0; index < chunk_count; ++index) {
        const size_t base = index * chunk_size;
        const size_t len = std::min(chunk_size, total - base);
        auto& chunk = result.stage1_chunks[index];
        chunk.resize(chunk_size + 1, 0);  // extra pad byte for 16-bit reads
        if (len != 0) {
            in.read(reinterpret_cast<char*>(chunk.data()),
                    static_cast<std::streamsize>(len));
            if (!in) {
                throw std::runtime_error("failed to read file: " + wave_path);
            }
        }
        // Variant order: 8-bit unsigned shift, TyRUS 16-bit polarity, then
        // the shared stage-1 XOR over every sample region.
        apply_chunk_xor(chunk.data(), base, chunk_size, ranges_8, cursor_8,
                        0x80u);
        if (!ranges_16.empty()) {
            apply_chunk_xor(chunk.data(), base, chunk_size, ranges_16,
                            cursor_16, 0xFFu);
        }
        apply_chunk_xor(chunk.data(), base, chunk_size, ranges_all,
                        cursor_all, 0xDCu);
    }
    for (size_t index = 0; index < chunk_count; ++index) {
        auto& chunk = result.stage1_chunks[index];
        chunk[chunk_size] =
            index + 1 < chunk_count ? result.stage1_chunks[index + 1][0] : 0;
    }
    result.source_format = "variant-pcm";
    if (effective_format != nullptr) {
        *effective_format = result.source_format;
    }
    populate_sygx50_samples(result, meta);
    return result;
}

WaveBank WaveBank::from_sygx50_variant_in_place(
    const Metadata& meta, uint8_t* raw_wave, size_t raw_size,
    std::string* effective_format) {
    if (!has_variant_pcm(meta.layout)) {
        throw std::runtime_error(
            "in-place wave loading requires a hacked variant layout");
    }
    if (raw_wave == nullptr || raw_size == 0) {
        throw std::runtime_error("empty in-place wave buffer");
    }
    decode_variant_wave_to_stage1_in_place(meta, raw_wave, raw_size);
    WaveBank result;
    result.stage1_external = raw_wave;
    result.stage1_external_size = raw_size;
    result.source_format = "variant-pcm";
    if (effective_format != nullptr) {
        *effective_format = result.source_format;
    }
    populate_sygx50_samples(result, meta);
    return result;
}

WaveBank WaveBank::from_sygx50_decoded(const Metadata& meta,
                                       const std::vector<uint8_t>& plain) {
    WaveBank result;
    result.stage1 = plain;
    decode_plain_wave_to_stage1_in_place(
        meta, result.stage1.data(), result.stage1.size());
    result.source_format = "sygx50";
    populate_sygx50_samples(result, meta);
    return result;
}

WaveBank WaveBank::from_sgp2(const sgp2::Metadata& meta,
                             const std::vector<uint8_t>& raw_wave) {
    WaveBank result = from_sgp2_decoded(
        meta, sgp2::decode_wave_auto(meta, raw_wave));
    result.source_format = "sgp2";
    return result;
}

WaveBank WaveBank::from_sgp2_decoded(const sgp2::Metadata& meta,
                                     const std::vector<uint8_t>& plain) {
    WaveBank result;
    result.pcm = plain;
    result.samples.reserve(meta.samples.size());
    for (const sgp2::SampleRecord& rec : meta.samples) {
        SampleRegion region;
        region.bit_depth = 16;
        region.channels = 1;
        region.start_frame = clamp_u64(rec.start_byte() / 2);
        region.anchor_frame = rec.anchor_byte() / 2u;
        region.end_frame = rec.end_byte() / 2u;
        region.attack_frames = rec.attack_samples;
        region.loop_frames = rec.loop_samples;
        region.root_key = static_cast<uint8_t>(rec.raw[0] & 0x7Fu);
        region.root_special = (rec.raw[0] & 0x80u) != 0;
        region.pitch_coarse = static_cast<int8_t>(signed7(rec.raw[1]));
        region.pitch_fine = static_cast<int8_t>(signed7(rec.raw[2]));
        region.pitch_byte3 = rec.byte3;
        region.source_flags = rec.byte6;
        region.source_byte4 = rec.byte4;
        region.one_shot = rec.flag_byte6_hi();
        region.loop = !region.one_shot && rec.loop_samples > 0;
        result.samples.push_back(region);
    }
    result.source_format = "sgp2";
    return result;
}

}  // namespace sxg::bank
