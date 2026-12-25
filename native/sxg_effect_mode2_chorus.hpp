// Portable C++17 port of the S-YXG50 driver's mode-2 (MMX) chorus kernels.
//
// sub_2BC98 is selected for internal chorus types 1/2/3/7/8/12/14..20 and
// sub_2B824 for types 4/5/6/13.  Both operate in place on slice 2 of the
// four-slice mode-2 staging buffer, use the chorus delay ring at CBB9C and
// the runtime state globals CC788..CC79C / CC820 / CC824.
#pragma once

#include "sxg_effect_mode2.hpp"

namespace sxg {
namespace mode2 {

// sub_2BC98: MMX chorus kernel (chorus types 1/2/3/7/8/12/14..20).
void render_mode2_chorus_2bc98(std::int16_t* slices, int frames, void* ctx);

// sub_2B824: MMX chorus kernel (chorus types 4/5/6/13).
void render_mode2_chorus_2b824(std::int16_t* slices, int frames, void* ctx);

}  // namespace mode2
}  // namespace sxg
