// Canonical wave-bank representation shared by the S-YXG50 and SGP2 engines.
//
// Both ROM formats store signed/unsigned PCM plus per-sample region metadata,
// but the source layouts differ:
//   - S-YXG50 SXG*.TBL: encrypted/plain 8-bit or 16-bit PCM (classic and
//     SXG-Create-NF UPCM variants), records in section 16.
//   - SGP2 SXGDAT6L.TBL: two-stage encrypted/plain 16-bit PCM, records in
//     section 6.
//
// Loading either format through WaveBank produces one canonical form:
//   * `pcm` is plain signed PCM (8-bit bytes, or 16-bit signed LE).
//   * `samples` is a format-independent list of frame regions with root key,
//     coarse/fine pitch offsets, loop/one-shot flags, and source metadata.
//   * `stage1` is the S-YXG50 renderer's XOR-0xDC view of `pcm`; SGP2 leaves
//     it empty because its native reader consumes plain signed PCM.
//
// Engines consume the canonical descriptors and PCM instead of decoding the
// raw bank inputs independently.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace sxg {

struct Metadata;

namespace sgp2 {
struct Metadata;
}

namespace bank {

// One canonical sample region. Frame indices are 16-bit (or 8-bit) sample
// frames in `WaveBank::pcm`; for future stereo sources `channels` is 2 and
// frame offsets account for interleaved channels.
struct SampleRegion {
    uint64_t start_frame = 0;
    uint64_t anchor_frame = 0;
    uint64_t end_frame = 0;
    uint64_t attack_frames = 0;
    uint64_t loop_frames = 0;
    uint8_t bit_depth = 16;
    uint8_t channels = 1;
    uint8_t root_key = 60;
    int8_t pitch_coarse = 0;   // signed 7-bit semitone offset
    int8_t pitch_fine = 0;     // signed 7-bit fine offset
    uint8_t pitch_byte3 = 0;   // SGP2 sample+3 pitch term
    uint8_t source_flags = 0;  // SGP2 byte6 / S-YXG50 flags
    uint8_t source_byte4 = 0;  // SGP2 sample+4 setup/pan/level index
    bool root_special = false; // SGP2 sample root byte0 bit 7
    bool loop = false;
    bool one_shot = false;
};

class WaveBank {
public:
    // Canonical plain signed PCM for SGP2 banks. 8-bit banks keep one signed
    // byte per frame; 16-bit banks use signed little-endian pairs (interleaved
    // if channels>1).
    std::vector<uint8_t> pcm;
    // S-YXG50 renderer view (plain signed PCM XOR 0xDC over sample regions).
    // S-YXG50 banks keep only this representation; the native engine reads it
    // directly, so storing `pcm` as well would duplicate a large wave ROM.
    std::vector<uint8_t> stage1;
    // Large variant banks can exceed the largest contiguous allocation a
    // 32-bit process can make (VampireXG's .bsm is 1.44 GB). They keep the
    // same stage-1 bytes split into fixed power-of-two chunks; engine readers
    // index through stage1_chunks instead of a flat pointer. Each chunk has
    // one trailing pad byte equal to the next chunk's first byte so 16-bit
    // reads may cross a chunk boundary without a special case.
    std::vector<std::vector<uint8_t>> stage1_chunks;
    size_t stage1_chunk_size = 0;
    size_t stage1_chunked_size = 0;
    static constexpr size_t kDefaultStage1ChunkSize = size_t{1} << 22;  // 4 MiB
    // Optional non-owning stage-1 storage for callers that transform an
    // external buffer in place (used by the WebAssembly ownership transfer).
    // The caller must keep the buffer alive for the lifetime of this bank.
    const uint8_t* stage1_external = nullptr;
    size_t stage1_external_size = 0;
    std::vector<SampleRegion> samples;
    std::string source_format;

    bool empty() const {
        return pcm.empty() && stage1.empty() && stage1_chunks.empty() &&
               (stage1_external == nullptr || stage1_external_size == 0);
    }
    bool has_chunked_stage1() const { return !stage1_chunks.empty(); }
    const uint8_t* data() const { return pcm.empty() ? nullptr : pcm.data(); }
    size_t bytes() const { return pcm.size(); }
    const uint8_t* stage1_data() const {
        if (!stage1.empty()) return stage1.data();
        if (!stage1_chunks.empty()) return nullptr;
        return stage1_external_size != 0 ? stage1_external : nullptr;
    }
    size_t stage1_size() const {
        if (!stage1.empty()) return stage1.size();
        if (!stage1_chunks.empty()) return stage1_chunked_size;
        return stage1_external_size;
    }

    int16_t read_s16(size_t frame, int channel = 0) const;
    int8_t read_s8(size_t frame) const;

    // Load from the raw wave file contents; detects plain/encrypted/UPCM and
    // decodes into the canonical signed PCM form. The rvalue overload can
    // transform variant banks in place without an extra wave-sized copy.
    static WaveBank from_sygx50(const Metadata& meta,
                                const std::vector<uint8_t>& raw_wave,
                                std::string* effective_format = nullptr);
    static WaveBank from_sygx50(const Metadata& meta,
                                std::vector<uint8_t>&& raw_wave,
                                std::string* effective_format = nullptr);
    // Load from a wave file path. Variant PCM layouts stream directly into
    // chunked stage-1 storage so 32-bit processes never need a single
    // wave-sized allocation; other layouts use read_file + from_sygx50.
    static WaveBank from_sygx50_file(const Metadata& meta,
                                     const std::string& wave_path,
                                     std::string* effective_format = nullptr);
    // Stream a hacked-VST variant PCM wave file into chunked stage-1 storage,
    // applying the same transform as decode_variant_wave_to_stage1_in_place.
    // chunk_size must be a power of two.
    static WaveBank from_sygx50_variant_file(
        const Metadata& meta, const std::string& wave_path,
        std::string* effective_format = nullptr,
        size_t chunk_size = kDefaultStage1ChunkSize);
    // Transform a caller-owned variant PCM wave buffer in place and return a
    // non-owning stage-1 view. Only hacked VST variant layouts are supported.
    static WaveBank from_sygx50_variant_in_place(
        const Metadata& meta, uint8_t* raw_wave, size_t raw_size,
        std::string* effective_format = nullptr);
    static WaveBank from_sygx50_decoded(const Metadata& meta,
                                        const std::vector<uint8_t>& plain);
    static WaveBank from_sgp2(const sgp2::Metadata& meta,
                              const std::vector<uint8_t>& raw_wave);
    static WaveBank from_sgp2_decoded(const sgp2::Metadata& meta,
                                      const std::vector<uint8_t>& plain);
};

}  // namespace bank
}  // namespace sxg
