#pragma once

#include <cstdint>

namespace sxg {
namespace mode2 {

// Fixed-point mode-2 variation kernels operating on slice 3 in place.
// ctx is a Mode2ChainState*.
void render_mode2_var_2e72c(std::int16_t* slices, int frames, void* ctx);
void render_mode2_var_2ea1c(std::int16_t* slices, int frames, void* ctx);
void render_mode2_var_2ec20(std::int16_t* slices, int frames, void* ctx);

// Int16 <-> float bridge wrappers for the shared x87 variation kernels.
// Each converts slice 3 through chain->runtime.convert (sub_239E4), invokes
// chain->float_variation_kernel (sub_23B30 / sub_23FA6 / sub_24DE3), and
// converts back through sub_23A17.  ctx is a Mode2ChainState*.
void render_mode2_var_23a94(std::int16_t* slices, int frames, void* ctx);
void render_mode2_var_23ac8(std::int16_t* slices, int frames, void* ctx);
void render_mode2_var_23afc(std::int16_t* slices, int frames, void* ctx);

}  // namespace mode2
}  // namespace sxg
