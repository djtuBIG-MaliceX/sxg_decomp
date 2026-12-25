// Portable C++17 port of the S-YXG50 mode-2 variation kernels for the small
// family-0 variation indices (sub_2E650, sub_2E260, sub_2DDD4).
#pragma once

#include <cstdint>

namespace sxg {
namespace mode2 {

// sub_2E650: family-0 index 1 (simple amplitude/tremolo-ish).
void render_mode2_var_2e650(std::int16_t* slices, int frames, void* ctx);

// sub_2E260: family-0 indices 2/3/4/8/9/20/22.
void render_mode2_var_2e260(std::int16_t* slices, int frames, void* ctx);

// sub_2DDD4: family-0 indices 5/6/7/21.
void render_mode2_var_2ddd4(std::int16_t* slices, int frames, void* ctx);

}  // namespace mode2
}  // namespace sxg
