// Native port of variation kernel sub_23944 (off_57320 alternate target).
#pragma once

#include <array>
#include <cstdint>

namespace sxg {

struct VariationState {
    float cc04c = 0.0f;
    float cc050 = 0.0f;
    float cc058 = 0.0f;
    float cbeac = 0.0f;
    float cbea8 = 0.0f;
    int32_t cc870 = 0;
};

void render_variation_23944(float* ring, int frames, VariationState& state);
void render_variation_kernel(float* ring, int frames, void* context);

struct Variation220f8State {
    float cc04c = 0.0f, cc050 = 0.0f, cc058 = 0.0f;
    float cc00c = 0.0f, cc010 = 0.0f, cc014 = 0.0f;
    float cc000 = 0.0f, cc004 = 0.0f, cc008 = 0.0f;
    float cbdb0 = 0.0f, cbdb4 = 0.0f, cbdb8 = 0.0f;
    float cbe54 = 0.0f, cbe58 = 0.0f, cbe5c = 0.0f;
    float cbe18 = 0.0f, cbe1c = 0.0f, cbe20 = 0.0f;
    float cbe24 = 0.0f, cbe28 = 0.0f, cbe2c = 0.0f;
    float cbea8 = 0.0f, cbeac = 0.0f;
    int32_t cc854 = 0;
};

void render_variation_220f8(float* ring, int frames, Variation220f8State& state);
void render_variation_220f8_kernel(float* ring, int frames, void* context);

struct Variation2225cState {
    float* buffer = nullptr;  // dword_CBBA0, at least 0x8000 floats
    int32_t cc858 = 0;
    float cc04c = 0.0f, cc050 = 0.0f, cc058 = 0.0f;
    float cc00c = 0.0f, cc010 = 0.0f, cc014 = 0.0f;
    float cc000 = 0.0f, cc004 = 0.0f, cc008 = 0.0f;
    float cc020 = 0.0f, cc02c = 0.0f;
    float cbdb0 = 0.0f, cbdb4 = 0.0f, cbdb8 = 0.0f;
    float cbe54 = 0.0f, cbe58 = 0.0f, cbe5c = 0.0f;
    float cbe18 = 0.0f, cbe1c = 0.0f, cbe20 = 0.0f;
    float cbe24 = 0.0f, cbe28 = 0.0f, cbe2c = 0.0f;
    float cbe30 = 0.0f, cbe34 = 0.0f, cbe3c = 0.0f, cbe38 = 0.0f;
    float cbe64 = 0.0f, cbe68 = 0.0f, cbe60 = 0.0f;
    float cbe6c = 0.0f, cbe70 = 0.0f, cbe74 = 0.0f;
    float cbe80 = 0.0f, cbe84 = 0.0f, cbe88 = 0.0f;
    float cbe8c = 0.0f, cbe90 = 0.0f, cbe98 = 0.0f;
    float cbe94 = 0.0f, cbe9c = 0.0f, cbea4 = 0.0f;
    float cbea0 = 0.0f, cbeac = 0.0f, cbea8 = 0.0f;
    int32_t cbf58 = 0, cbf6c = 0, cbfa4 = 0, cbfa0 = 0;
    int32_t cbf84 = 0, cbf98 = 0;
};

void render_variation_2225c(float* ring, int frames, Variation2225cState& state);
void render_variation_2225c_kernel(float* ring, int frames, void* context);

struct Variation24798State {
    int32_t ce880 = 0;
    float cc04c = 0.0f, cc050 = 0.0f, cc058 = 0.0f;
    float cc010 = 0.0f, cc014 = 0.0f, cc018 = 0.0f, cc01c = 0.0f;
    float cc020 = 0.0f, cc024 = 0.0f, cc028 = 0.0f, cc02c = 0.0f, cc030 = 0.0f;
    float cbd6c = 0.0f, cbd70 = 0.0f, cbd74 = 0.0f, cbd78 = 0.0f;
    float cbd7c = 0.0f, cbd80 = 0.0f, cbd84 = 0.0f, cbd88 = 0.0f;
    float cbe40 = 0.0f, cbe44 = 0.0f, cbe48 = 0.0f, cbe4c = 0.0f;
    float cbe50 = 0.0f, cbe54 = 0.0f, cbe58 = 0.0f, cbe5c = 0.0f;
    float cbe60 = 0.0f, cbe64 = 0.0f, cbe68 = 0.0f;
    float cbe6c = 0.0f, cbe78 = 0.0f, cbe7c = 0.0f, cbe84 = 0.0f;
    float cbea8 = 0.0f, cbeac = 0.0f;
};

void render_variation_24798(float* ring, int frames, Variation24798State& state);
void render_variation_24798_kernel(float* ring, int frames, void* context);

struct Variation2499cState {
    float* buffer = nullptr;
    int32_t ce884 = 0;
    float cc04c = 0.0f, cc050 = 0.0f, cc058 = 0.0f;
    float cc01c = 0.0f, cc020 = 0.0f, cc024 = 0.0f;
    float cc038 = 0.0f, cc03c = 0.0f, cc040 = 0.0f, cc044 = 0.0f;
    float cbd6c = 0.0f, cbd70 = 0.0f, cbd74 = 0.0f, cbd78 = 0.0f;
    float cbd7c = 0.0f, cbd80 = 0.0f, cbd84 = 0.0f, cbd88 = 0.0f;
    float cbd8c = 0.0f, cbd90 = 0.0f, cbd94 = 0.0f, cbd98 = 0.0f;
    float cbd9c = 0.0f, cbda0 = 0.0f, cbda4 = 0.0f, cbda8 = 0.0f, cbdac = 0.0f;
    float cbdf4 = 0.0f, cbe04 = 0.0f, cbe28 = 0.0f, cbe38 = 0.0f, cbe3c = 0.0f;
    float cbe40 = 0.0f, cbe44 = 0.0f, cbe48 = 0.0f, cbe4c = 0.0f;
    float cbe50 = 0.0f, cbe54 = 0.0f, cbe58 = 0.0f, cbe5c = 0.0f;
    float cbe60 = 0.0f, cbe68 = 0.0f, cbe70 = 0.0f, cbe74 = 0.0f;
    float cbe78 = 0.0f, cbe7c = 0.0f, cbe80 = 0.0f, cbe84 = 0.0f;
    float cbe88 = 0.0f, cbe8c = 0.0f, cbe90 = 0.0f, cbe94 = 0.0f;
    float cbe98 = 0.0f, cbe9c = 0.0f, cbea4 = 0.0f, cbea8 = 0.0f, cbeac = 0.0f;
    int32_t cbf48 = 0, cbf4c = 0, cbf50 = 0, cbf54 = 0, cbf58 = 0;
    int32_t cbf5c = 0, cbf60 = 0, cbf64 = 0, cbf68 = 0, cbf6c = 0;
    int32_t cbf70 = 0, cbf74 = 0, cbf78 = 0, cbf7c = 0, cbf80 = 0;
    int32_t cbf84 = 0, cbf88 = 0, cbf8c = 0, cbf90 = 0, cbf94 = 0;
    int32_t cbf98 = 0, cbf9c = 0, cbfa0 = 0, cbfa4 = 0, cbfa8 = 0;
    int32_t cbfac = 0, cbfb0 = 0;
};

void render_variation_2499c(float* ring, int frames, Variation2499cState& state);
void render_variation_2499c_kernel(float* ring, int frames, void* context);

struct Variation24de3State {
    float cc04c = 0, cc050 = 0, cc058 = 0;
    float cc00c = 0, cc010 = 0, cc014 = 0;
    float cc01c = 0, cc020 = 0, cc024 = 0;
    float cc028 = 0, cc02c = 0, cc030 = 0, cc034 = 0, cc048 = 0;
    float cbd74 = 0, cbd78 = 0, cbd7c = 0, cbd80 = 0, cbd84 = 0, cbd88 = 0;
    float cbdb0 = 0, cbdb8 = 0, cbdbc = 0, cbdc0 = 0, cbdc4 = 0, cbdc8 = 0;
    float cbdcc = 0, cbdd0 = 0, cbdd4 = 0, cbdd8 = 0, cbddc = 0, cbde0 = 0;
    float cbde4 = 0, cbdec = 0, cbe08 = 0, cbe0c = 0, cbe10 = 0, cbe14 = 0;
    float cbe18 = 0, cbe20 = 0, cbe64 = 0, cbe6c = 0, cbe9c = 0, cbea0 = 0;
    float cbea8 = 0, cbeac = 0, cbeb4 = 0;
};

void render_variation_24de3(float* ring, int frames, Variation24de3State& state);
void render_variation_24de3_data(float* data, int frames, Variation24de3State& state);
void render_variation_24de3_kernel(float* ring, int frames, void* context);





struct VariationSimpleState {
    uint8_t type_msb = 0;
    uint8_t type_lsb = 0;
    std::array<uint8_t, 16> params{};
    std::array<float, 5> control{};
    int sample_rate = 44100;

    static constexpr int kDelaySize = 16384;
    std::array<float, kDelaySize> delay_l{};
    std::array<float, kDelaySize> delay_r{};
    int delay_pos = 0;

    float lfo_phase = 0.0f;
    float lfo_phase2 = 0.0f;
    float lp_l = 0.0f;
    float lp_r = 0.0f;
    float hp_l = 0.0f;
    float hp_r = 0.0f;
    float mid_l = 0.0f;
    float mid_r = 0.0f;
    float svf_lp_l = 0.0f;
    float svf_bp_l = 0.0f;
    float svf_lp_r = 0.0f;
    float svf_bp_r = 0.0f;
    float ph_l0 = 0.0f, ph_l1 = 0.0f, ph_l2 = 0.0f, ph_l3 = 0.0f;
    float ph_r0 = 0.0f, ph_r1 = 0.0f, ph_r2 = 0.0f, ph_r3 = 0.0f;
};

void render_variation_simple(float* ring, int frames,
                             VariationSimpleState& state);
void render_variation_simple_kernel(float* ring, int frames, void* context);

}  // namespace sxg
