#include "sxg_wave_bank.hpp"

#include "sxg_rom.hpp"
#include "sxg_sgp2.hpp"

#include <algorithm>
#include <cstring>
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

WaveBank WaveBank::from_sygx50(const Metadata& meta,
                               const std::vector<uint8_t>& raw_wave,
                               std::string* effective_format) {
    const DecodedWave decoded = decode_wave(meta, raw_wave, "auto");
    if (effective_format != nullptr) {
        *effective_format = decoded.effective_format;
    }
    WaveBank result = from_sygx50_decoded(meta, decoded.bytes);
    result.source_format = decoded.effective_format;
    return result;
}

WaveBank WaveBank::from_sygx50_decoded(const Metadata& meta,
                                       const std::vector<uint8_t>& plain) {
    WaveBank result;
    result.pcm = plain;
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
    // Plain signed PCM -> S-YXG50 engine stage-1 representation. The helper
    // is its own inverse: it XORs 0xDC over all sample ranges.
    result.stage1 = decode_plain_from_stage1(meta, result.pcm);
    result.source_format = "sygx50";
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
