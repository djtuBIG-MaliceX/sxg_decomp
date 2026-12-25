// Portable C++17 port of the S-YXG50 mode-2 variation kernels for the large
// family-0 variation indices (sub_2C070, sub_2C2E0, sub_2C7FC, sub_2CF40,
// sub_2D684).
#pragma once

#include <cstdint>

namespace sxg {
namespace mode2 {

// sub_2C070: family-0 index 0x13.
void render_mode2_var_2c070(std::int16_t* slices, int frames, void* ctx);

// sub_2C2E0: family-0 indices 0x0E..0x11.
void render_mode2_var_2c2e0(std::int16_t* slices, int frames, void* ctx);

// sub_2C7FC: family-0 index 0x0C.
void render_mode2_var_2c7fc(std::int16_t* slices, int frames, void* ctx);

// sub_2CF40: family-0 index 0x0B.
void render_mode2_var_2cf40(std::int16_t* slices, int frames, void* ctx);

// sub_2D684: family-0 index 0x0A.
void render_mode2_var_2d684(std::int16_t* slices, int frames, void* ctx);

}  // namespace mode2
}  // namespace sxg
