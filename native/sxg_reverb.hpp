// Native port of the mode-1 reverb kernel sub_216F4 (off_57318 target).
#pragma once

#include <cstdint>

namespace sxg {

struct ReverbState {
    float* buffer = nullptr;  // dword_CBB98, at least 0x8000 floats
    int32_t cursor = 0;       // dword_CC848 low word
    float cbfc4 = 0.0f;
    float cbfc8 = 0.0f;
    float cbfb8 = 0.0f;
    float cbfbc = 0.0f;
    float cbfc0 = 0.0f;
    float cbfcc = 0.0f;
    float cbfd0 = 0.0f;
    float cbfd4 = 0.0f;
    float cbfd8 = 0.0f;
    float cc064 = 0.0f;
    float cbbe4 = 0.0f;
    float cbbe8 = 0.0f;

    float cbc6c = 0.0f, cbc70 = 0.0f, cbc74 = 0.0f, cbc78 = 0.0f;
    float cbc7c = 0.0f, cbc80 = 0.0f, cbc84 = 0.0f;
    float cbc5c = 0.0f, cbc60 = 0.0f, cbc64 = 0.0f, cbc68 = 0.0f;
    float cbc98 = 0.0f, cbc9c = 0.0f, cbca0 = 0.0f, cbca4 = 0.0f;
    float cbd1c = 0.0f, cbd20 = 0.0f, cbd24 = 0.0f, cbd28 = 0.0f;
    float cbd2c = 0.0f, cbd30 = 0.0f;
    float cbd40 = 0.0f, cbd44 = 0.0f, cbd48 = 0.0f, cbd4c = 0.0f;
    float cbd50 = 0.0f, cbd54 = 0.0f;
    float cbc24 = 0.0f, cbc28 = 0.0f, cbc38 = 0.0f, cbc3c = 0.0f;
    float cbccc = 0.0f, cbcd0 = 0.0f, cbcd4 = 0.0f, cbcd8 = 0.0f;
    float cbcfc = 0.0f, cbd00 = 0.0f, cbd04 = 0.0f, cbd08 = 0.0f;

    int32_t cbed8 = 0, cbefc = 0, cbee4 = 0, cbeec = 0, cbef8 = 0;
    int32_t cbf0c = 0, cbee8 = 0, cbf28 = 0, cbf3c = 0, cbf34 = 0;
    int32_t cbf30 = 0, cbf38 = 0, cbf44 = 0, cbf40 = 0, cbfb4 = 0;
    int32_t cbeb8 = 0, cbebc = 0, cbec0 = 0, cbec4 = 0;
    int32_t cbf00 = 0, cbf18 = 0, cbec8 = 0, cbecc = 0, cbed0 = 0;
    int32_t cbed4 = 0, cbf14 = 0, cbf2c = 0;
};

// Loads the original driver's default reverb tap/gain coefficients.
void init_default_reverb_state(ReverbState& state);
void render_reverb_216f4(float* ring, int frames, ReverbState& state);

// EffectKernel-compatible callback; context points to ReverbState.
void render_reverb_kernel(float* ring, int frames, void* context);

}  // namespace sxg
