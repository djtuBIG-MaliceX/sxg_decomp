#pragma once

#include <cstdint>

namespace sxg {

// Interleaved stereo S16 <-> F32 conversion used by the sub_23A94/sub_23AC8/
// sub_23AFC effect wrappers.
void effect_i16_to_f32(const int16_t* src, float* dst, int frames);
void effect_f32_to_i16(const float* src, int16_t* dst, int frames);

using EffectCoreFn = void (*)(float* data, int frames, void* context);

// Runs an effect core over a chunk converted from an interleaved S16 buffer
// and writes the result back in place.
void effect_process_i16(int16_t* buffer, float* chunk, int frames,
                        EffectCoreFn core, void* context);

}  // namespace sxg
