// Portable port of the mode-1 voice renderers sub_28484 (8-bit) and
// sub_28F14 (16-bit).
#pragma once

#include <cstdint>
#include <cstddef>
#include <cstring>

namespace sxg {

struct VoiceRenderTables {
    const uint32_t* phase_table = nullptr;   // dword_41BB0 (2048 entries)
    const uint32_t* decay_table = nullptr;   // dword_43BB0 (2050 entries)
    const float* gain_table = nullptr;       // dword_45BB8 (2048 floats)
    const uint32_t* table304 = nullptr;      // pointer stored at voice+304
    const uint32_t* table308 = nullptr;      // pointer stored at voice+308
};

struct VoiceRenderEnv {
    // Mode-1 stage-1 wave buffer. Voice fields +32/+36/+44/+48 are byte
    // offsets into this buffer in the native representation (the original
    // driver uses absolute pointers).
    const uint8_t* wave = nullptr;
    size_t wave_size = 0;
    // Chunked stage-1 wave storage used when `wave` is null (large variant
    // banks on 32-bit hosts). Offsets are resolved through wave_chunks with
    // wave_chunk_shift/mask; each chunk has one trailing pad byte holding the
    // next chunk's first byte so 16-bit reads can cross boundaries.
    const uint8_t* const* wave_chunks = nullptr;
    size_t wave_chunk_count = 0;
    size_t wave_chunk_shift = 0;
    size_t wave_chunk_mask = 0;
    // Interleaved stereo float output base (the original voice+8 pointer).
    float* output = nullptr;
    const VoiceRenderTables* tables = nullptr;
    // Control-rate scaling for direct-output rendering (3/4 at 44.1 kHz,
    // matching the original 33.075 kHz voice clock).
    int control_num = 1;
    int control_den = 1;
    // The original voice DSP runs at 33.075 kHz and is resampled to 44.1 kHz.
    // Convert the Chamberlin filter cutoff coefficient to direct 44.1 kHz
    // rendering; damping (voice+124) is unchanged.
    float filter_coeff_scale = 1.0f;
    // Fast MIDI mode: segment voice rendering at sub-128 frame boundaries
    // while preserving the original 128-frame envelope/LFO control cadence.
    // When non-null, *segment_remaining tracks the unconsumed frames of the
    // current 128-frame control segment for this voice.
    int32_t* segment_remaining = nullptr;
    bool fast_midi = false;
};

inline uint8_t wave_chunk_byte(const VoiceRenderEnv& env, size_t offset) {
    const size_t index = offset >> env.wave_chunk_shift;
    if (index >= env.wave_chunk_count) return 0;
    return env.wave_chunks[index][offset & env.wave_chunk_mask];
}

inline uint16_t wave_chunk_word(const VoiceRenderEnv& env, size_t offset) {
    const size_t index = offset >> env.wave_chunk_shift;
    if (index >= env.wave_chunk_count) return 0;
    const uint8_t* p =
        env.wave_chunks[index] + (offset & env.wave_chunk_mask);
    uint16_t value;
    std::memcpy(&value, p, sizeof(value));
    return value;
}

// Returns the voice+24 status word after processing voice+16 frames (the
// original decreases voice+16 by 128 per outer iteration), or 0 when the
// voice has no remaining frames.
int render_voice_8bit(uint8_t* voice_state, const VoiceRenderEnv& env);
int render_voice_16bit(uint8_t* voice_state, const VoiceRenderEnv& env);

}  // namespace sxg
