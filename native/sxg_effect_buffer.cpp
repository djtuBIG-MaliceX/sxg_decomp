#include "sxg_effect_buffer.hpp"

#include <cmath>
#include <limits>

namespace sxg {
namespace {

int32_t round_to_i32(float value) {
    // sub_23A17 uses x87 fistp, which rounds according to the active
    // rounding mode and produces the integer indefinite value on overflow
    // or NaN.
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) {
        return std::numeric_limits<int32_t>::min();
    }
    const double rounded = std::nearbyint(static_cast<double>(value));
    if (rounded < -2147483648.0 || rounded > 2147483647.0) {
        return std::numeric_limits<int32_t>::min();
    }
    return static_cast<int32_t>(rounded);
}

int16_t clamp_i16(int32_t value) {
    if (value > 32767) {
        return 32767;
    }
    if (value < -32768) {
        return -32768;
    }
    return static_cast<int16_t>(value);
}

}  // namespace

void effect_i16_to_f32(const int16_t* src, float* dst, int frames) {
    if (frames <= 0) {
        return;
    }
    const int samples = frames * 2;
    for (int i = 0; i < samples; ++i) {
        dst[i] = static_cast<float>(src[i]);
    }
}

void effect_f32_to_i16(const float* src, int16_t* dst, int frames) {
    if (frames <= 0) {
        return;
    }
    const int samples = frames * 2;
    for (int i = 0; i < samples; ++i) {
        dst[i] = clamp_i16(round_to_i32(src[i]));
    }
}

void effect_process_i16(int16_t* buffer, float* chunk, int frames,
                        EffectCoreFn core, void* context) {
    if (frames <= 0) {
        return;
    }
    effect_i16_to_f32(buffer, chunk, frames);
    if (core != nullptr) {
        core(chunk, frames, context);
    }
    effect_f32_to_i16(chunk, buffer, frames);
}

}  // namespace sxg
