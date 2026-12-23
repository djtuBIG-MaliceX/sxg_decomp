#pragma once

#include <cstdint>

#include "sxg_variation.hpp"

namespace sxg {

struct Effect23b30State {
    float cc000 = 0, cc004 = 0, cc008 = 0, cc00c = 0, cc010 = 0, cc014 = 0;
    float cc018 = 0, cc01c = 0, cc020 = 0, cc024 = 0, cc028 = 0, cc02c = 0;
    float cc030 = 0, cc034 = 0, cc038 = 0, cc03c = 0, cc040 = 0, cc044 = 0;
    float cc048 = 0, cc04c = 0, cc050 = 0, cc058 = 0;

    float cbd6c = 0, cbd70 = 0, cbd74 = 0, cbd78 = 0, cbd7c = 0, cbd80 = 0;
    float cbd84 = 0, cbd88 = 0, cbd8c = 0, cbd90 = 0, cbd94 = 0, cbd98 = 0;
    float cbd9c = 0, cbda4 = 0, cbda8 = 0, cbdac = 0, cbdb0 = 0, cbdb4 = 0;
    float cbdb8 = 0, cbdc0 = 0, cbdc4 = 0, cbdc8 = 0, cbdcc = 0, cbdd0 = 0;
    float cbdd4 = 0, cbe28 = 0, cbe2c = 0, cbe30 = 0, cbe34 = 0, cbe38 = 0;
    float cbe3c = 0, cbe40 = 0, cbe44 = 0, cbe48 = 0, cbe4c = 0, cbe50 = 0;
    float cbe54 = 0, cbea8 = 0, cbeac = 0;
};

void render_effect_23b30(float* data, int frames, Effect23b30State& state);

// sub_2442C: Guitar Amp Simulator (variation family 2 indices 5..7).
struct Effect2442cState {
    float cc010 = 0, cc014 = 0, cc018 = 0;
    float cc01c = 0, cc020 = 0, cc024 = 0, cc028 = 0, cc02c = 0, cc030 = 0;
    float cc04c = 0, cc050 = 0, cc058 = 0;

    float cbd6c = 0, cbd70 = 0, cbd74 = 0, cbd78 = 0, cbd7c = 0;
    float cbd80 = 0, cbd84 = 0, cbd88 = 0, cbd90 = 0;
    float cbdc4 = 0, cbdd4 = 0, cbde0 = 0, cbdec = 0, cbdf8 = 0, cbdfc = 0;
    float cbe00 = 0, cbe04 = 0, cbe08 = 0, cbe0c = 0, cbe10 = 0;
    float cbe3c = 0, cbe40 = 0, cbe44 = 0, cbe48 = 0, cbe4c = 0, cbe50 = 0;
    float cbe54 = 0, cbe58 = 0, cbe5c = 0, cbe60 = 0, cbe64 = 0, cbe68 = 0;
    float cbe6c = 0, cbe78 = 0, cbe7c = 0, cbe84 = 0, cbea8 = 0, cbeac = 0;
};
void render_effect_2442c(float* ring, int frames, Effect2442cState& state);

// sub_23A94: interleaved S16 buffer -> float effect chunk -> sub_23B30 -> S16.
void render_effect_23a94(int16_t* buffer, float* chunk, int frames,
                         Effect23b30State& state);

// sub_23AFC: interleaved S16 buffer -> float effect chunk -> sub_24DE3 -> S16.
void render_effect_23afc(int16_t* buffer, float* chunk, int frames,
                         Variation24de3State& state);

struct Effect23fa6State {
    float* delay = nullptr;
    uint16_t index = 0;
    float cc004 = 0, cc008 = 0, cc010 = 0, cc014 = 0, cc018 = 0;
    float cc034 = 0, cc038 = 0, cc04c = 0, cc050 = 0, cc058 = 0;

    float cbd6c = 0, cbd70 = 0, cbd74 = 0, cbd78 = 0, cbd7c = 0, cbd80 = 0;
    float cbd84 = 0, cbd88 = 0, cbd94 = 0, cbd98 = 0, cbd9c = 0;
    float cbda4 = 0, cbda8 = 0, cbdb0 = 0, cbdb4 = 0, cbdbc = 0, cbdc0 = 0;
    float cbdc8 = 0, cbdcc = 0, cbdd0 = 0, cbdd8 = 0, cbddc = 0;
    float cbde4 = 0, cbde8 = 0, cbdf0 = 0, cbdf4 = 0;
    float cbe14 = 0, cbe18 = 0, cbe1c = 0, cbe20 = 0, cbe24 = 0, cbe28 = 0;
    float cbe2c = 0, cbe30 = 0, cbe34 = 0, cbe38 = 0, cbe3c = 0;
    float cbe6c = 0, cbe74 = 0, cbe7c = 0, cbe80 = 0;
    float cbe88 = 0, cbe8c = 0, cbe90 = 0, cbe94 = 0, cbe98 = 0, cbe9c = 0;
    float cbea0 = 0, cbea4 = 0, cbea8 = 0, cbeac = 0;

    int32_t cbf48 = 0, cbf4c = 0, cbf50 = 0, cbf54 = 0, cbf58 = 0, cbf5c = 0;
    int32_t cbf60 = 0, cbf64 = 0, cbf68 = 0, cbf6c = 0, cbf70 = 0, cbf74 = 0;
    int32_t cbf78 = 0, cbf7c = 0, cbf80 = 0, cbf84 = 0, cbf88 = 0, cbf8c = 0;
    int32_t cbf90 = 0, cbf94 = 0, cbf98 = 0, cbf9c = 0, cbfa0 = 0, cbfa4 = 0;
    int32_t cbfa8 = 0, cbfac = 0, cbfb0 = 0;
};

void render_effect_23fa6(float* data, int frames, Effect23fa6State& state);
void render_effect_23ac8(int16_t* buffer, float* chunk, int frames,
                         Effect23fa6State& state);

struct Effect21e4cState {
    float* delay = nullptr;
    uint16_t index = 0;

    float cbfe0 = 0, cbfe4 = 0, cbfe8 = 0, cbfec = 0;
    float cbff0 = 0, cbff4 = 0, cbff8 = 0, cbffc = 0;
    float cbfdc = 0, cc068 = 0;

    float cbce0 = 0, cbcdc = 0, cbce4 = 0, cbce8 = 0, cbcec = 0, cbcf0 = 0;
    float cbcac = 0, cbca8 = 0, cbcb0 = 0, cbcb4 = 0, cbcb8 = 0, cbcbc = 0;
    float cbc20 = 0, cbc4c = 0, cbc58 = 0, cbd38 = 0, cbcf4 = 0, cbd5c = 0;
    float cbcc0 = 0, cbcf8 = 0, cbd18 = 0, cbd14 = 0, cbbdc = 0;

    int32_t cbedc = 0, cbee0 = 0, cbef0 = 0, cbef4 = 0, cbf24 = 0, cbf10 = 0;
};

void render_effect_21e4c(float* ring, int frames, Effect21e4cState& state);

struct Effect21af4State {
    float* delay = nullptr;
    uint16_t index = 0;

    float cbfe0 = 0, cbfe4 = 0, cbfe8 = 0, cbfec = 0;
    float cbff0 = 0, cbff4 = 0, cbff8 = 0, cbffc = 0;
    float cbfdc = 0, cc068 = 0;

    float cbce0 = 0, cbcdc = 0, cbce4 = 0, cbce8 = 0, cbcec = 0, cbcf0 = 0;
    float cbcac = 0, cbca8 = 0, cbcb0 = 0, cbcb4 = 0, cbcb8 = 0, cbcbc = 0;
    float cbc20 = 0, cbc4c = 0, cbc58 = 0, cbc88 = 0, cbc94 = 0;
    float cbd38 = 0, cbcf4 = 0, cbd5c = 0, cbcc0 = 0, cbcf8 = 0;
    float cbd3c = 0, cbd60 = 0, cbd18 = 0, cbd14 = 0, cbbdc = 0;

    int32_t cbedc = 0, cbee0 = 0, cbef0 = 0, cbef4 = 0;
    int32_t cbf04 = 0, cbf08 = 0, cbf1c = 0, cbf20 = 0;
    int32_t cbf24 = 0, cbf10 = 0;
};

void render_effect_21af4(float* ring, int frames, Effect21af4State& state);

struct Effect2367cState {
    float* delay = nullptr;
    uint16_t index = 0;
    float cc000 = 0, cc004 = 0, cc008 = 0, cc00c = 0, cc010 = 0, cc014 = 0;
    float cc048 = 0, cc04c = 0, cc050 = 0, cc058 = 0;

    float cbdb0 = 0, cbdb4 = 0, cbdb8 = 0;
    float cbe18 = 0, cbe1c = 0, cbe20 = 0, cbe24 = 0, cbe28 = 0, cbe2c = 0;
    float cbe54 = 0, cbe58 = 0, cbe5c = 0;
    float cbe60 = 0, cbe64 = 0, cbe74 = 0, cbe80 = 0, cbe88 = 0;
    float cbe98 = 0, cbe9c = 0, cbea8 = 0, cbeac = 0;
    float cbd8c = 0, cbd94 = 0, cbd9c = 0, cbdcc = 0;

    int32_t cbf58 = 0, cbf5c = 0, cbf6c = 0, cbf70 = 0;
    int32_t cbfa0 = 0, cbfa4 = 0;
};

void render_effect_2367c(float* ring, int frames, Effect2367cState& state);

struct Effect23308State {
    float* delay = nullptr;
    uint16_t index = 0;
    float cc000 = 0, cc004 = 0, cc008 = 0, cc00c = 0, cc010 = 0, cc014 = 0;
    float cc048 = 0, cc04c = 0, cc050 = 0, cc058 = 0;

    float cbdb0 = 0, cbdb4 = 0, cbdb8 = 0;
    float cbe18 = 0, cbe1c = 0, cbe20 = 0, cbe24 = 0, cbe28 = 0, cbe2c = 0;
    float cbe54 = 0, cbe58 = 0, cbe5c = 0;
    float cbe60 = 0, cbe64 = 0, cbe74 = 0, cbe80 = 0, cbe88 = 0;
    float cbe8c = 0, cbe98 = 0, cbe9c = 0, cbea4 = 0, cbea8 = 0, cbeac = 0;
    float cbd8c = 0, cbd94 = 0, cbd9c = 0, cbdd8 = 0, cbdcc = 0, cbe0c = 0;

    int32_t cbf58 = 0, cbf5c = 0, cbf6c = 0, cbf70 = 0;
    int32_t cbf84 = 0, cbf88 = 0, cbf98 = 0, cbf9c = 0;
    int32_t cbfa0 = 0, cbfa4 = 0;
};

void render_effect_23308(float* ring, int frames, Effect23308State& state);

struct Effect22994State {
    float* delay = nullptr;
    uint16_t index = 0;
    float cc000 = 0, cc004 = 0, cc008 = 0, cc00c = 0, cc010 = 0, cc014 = 0;
    float cc01c = 0, cc028 = 0, cc034 = 0, cc03c = 0;
    float cc048 = 0, cc054 = 0, cc04c = 0, cc050 = 0, cc058 = 0;

    float cbdb0 = 0, cbdb4 = 0, cbdb8 = 0;
    float cbe18 = 0, cbe1c = 0, cbe20 = 0, cbe24 = 0, cbe28 = 0, cbe2c = 0;
    float cbe54 = 0, cbe58 = 0, cbe5c = 0, cbe60 = 0, cbe6c = 0;
    float cbd70 = 0, cbd74 = 0, cbd7c = 0, cbd80 = 0, cbd84 = 0, cbd8c = 0;
    float cbd94 = 0, cbd9c = 0, cbda0 = 0, cbda4 = 0, cbda8 = 0, cbdac = 0;
    float cbdc4 = 0, cbdcc = 0, cbdd8 = 0, cbddc = 0, cbde0 = 0, cbde4 = 0;
    float cbde8 = 0, cbdec = 0, cbdf0 = 0, cbdf4 = 0, cbdf8 = 0, cbdfc = 0;
    float cbe08 = 0, cbe0c = 0, cbe48 = 0, cbe4c = 0;
    float cbe80 = 0, cbe88 = 0, cbe8c = 0, cbe90 = 0, cbe98 = 0, cbe9c = 0;
    float cbea0 = 0, cbea4 = 0, cbea8 = 0, cbeac = 0, cbeb4 = 0;

    int32_t cbf58 = 0, cbf5c = 0, cbf6c = 0, cbf70 = 0;
    int32_t cbf84 = 0, cbf88 = 0, cbf98 = 0, cbf9c = 0;
    int32_t cbfa0 = 0, cbfa4 = 0;
};

void render_effect_22994(float* ring, int frames, Effect22994State& state);

struct Effect22e80State {
    float* delay = nullptr;
    uint16_t index = 0;
    float cc000 = 0, cc004 = 0, cc008 = 0, cc00c = 0, cc010 = 0, cc014 = 0;
    float cc01c = 0, cc028 = 0, cc034 = 0;
    float cc048 = 0, cc054 = 0, cc04c = 0, cc050 = 0, cc058 = 0;

    float cbdb0 = 0, cbdb4 = 0, cbdb8 = 0;
    float cbe18 = 0, cbe1c = 0, cbe20 = 0, cbe24 = 0, cbe28 = 0, cbe2c = 0;
    float cbe54 = 0, cbe58 = 0, cbe5c = 0, cbe60 = 0, cbe6c = 0;
    float cbd70 = 0, cbd74 = 0, cbd7c = 0, cbd80 = 0, cbd84 = 0;
    float cbd88 = 0, cbd8c = 0, cbd90 = 0, cbd94 = 0;
    float cbd9c = 0, cbda0 = 0, cbda4 = 0, cbda8 = 0, cbdac = 0;
    float cbdc8 = 0, cbdcc = 0, cbdd0 = 0;
    float cbdd8 = 0, cbddc = 0, cbde0 = 0, cbde4 = 0, cbde8 = 0, cbdec = 0;
    float cbe0c = 0, cbe10 = 0;
    float cbe80 = 0, cbe88 = 0, cbe8c = 0, cbe98 = 0, cbe9c = 0;
    float cbea0 = 0, cbea8 = 0, cbeac = 0, cbeb4 = 0;

    int32_t cbf58 = 0, cbf5c = 0, cbf6c = 0, cbf70 = 0;
    int32_t cbf84 = 0, cbf88 = 0, cbfa0 = 0, cbfa4 = 0;
};

void render_effect_22e80(float* ring, int frames, Effect22e80State& state);

struct Effect22518State {
    float* delay = nullptr;
    uint16_t index = 0;
    float cc000 = 0, cc004 = 0, cc008 = 0, cc00c = 0, cc010 = 0, cc014 = 0;
    float cc01c = 0, cc028 = 0, cc048 = 0, cc054 = 0;
    float cc04c = 0, cc050 = 0, cc058 = 0;

    float cbdb0 = 0, cbdb4 = 0, cbdb8 = 0;
    float cbe18 = 0, cbe1c = 0, cbe20 = 0, cbe24 = 0, cbe28 = 0, cbe2c = 0;
    float cbe54 = 0, cbe58 = 0, cbe5c = 0, cbe60 = 0, cbe6c = 0;
    float cbe80 = 0, cbe88 = 0, cbe98 = 0, cbe9c = 0, cbea8 = 0, cbeac = 0;
    float cbeb4 = 0;
    float cbd70 = 0, cbd74 = 0, cbd7c = 0, cbd80 = 0, cbd84 = 0;
    float cbd88 = 0, cbd8c = 0, cbd90 = 0, cbd94 = 0;
    float cbd9c = 0, cbda0 = 0, cbda4 = 0, cbda8 = 0, cbdac = 0;
    float cbdc4 = 0, cbdc8 = 0, cbdcc = 0, cbdd0 = 0;
    float cbe08 = 0;

    int32_t cbf58 = 0, cbf5c = 0, cbf6c = 0, cbf70 = 0;
    int32_t cbfa0 = 0, cbfa4 = 0;
};

void render_effect_22518(float* ring, int frames, Effect22518State& state);

}  // namespace sxg
