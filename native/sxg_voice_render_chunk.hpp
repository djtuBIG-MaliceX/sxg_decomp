// Internal chunk-stage helpers shared by the scalar voice renderer and the
// multi-voice SIMD renderer. These mirror the phases of the driver's mode-1
// voice renderer (sub_28484 / sub_28F14) without changing its arithmetic.
#pragma once

#include "sxg_voice_render.hpp"

#include <cstdint>

namespace sxg {

// Render up to four eligible voices (same frame count, same start offset,
// chunks of 128 frames) in lockstep so their filter passes run on SSE2 lanes.
// Each voice's control/sample/mix state progression and per-frame ring
// addition order match the scalar renderer.
void render_voice_batch4(uint8_t* const* voices, const VoiceRenderEnv& env,
                         int32_t frames, int lanes);

}  // namespace sxg
