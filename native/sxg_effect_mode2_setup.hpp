// Secondary fixed-point coefficient setup for the mode-2 effect chain.
#pragma once

#include "sxg_effect_mode2.hpp"

namespace sxg {
namespace mode2 {

// sub_27A80 fallback branch: sub_263F6 / sub_27253 / sub_2677A / sub_26CD8.
void apply_secondary_27A80(Mode2Coefficients& dst, std::uint16_t id,
                           std::uint32_t value);

// sub_28320 -> sub_211F9 -> sub_259AC -> sub_2578E / sub_25844 / sub_258F8.
// Applies one template second-word (tap) event for the variation family's
// valid id table (byte_4CEC0).
void apply_secondary_tap(Mode2Coefficients& dst, std::uint16_t id,
                         std::uint16_t word);

// Driver table check: byte_4CEC0[64*variation_family + id] != -1.
bool secondary_tap_id_valid(const Mode2Coefficients& dst, std::uint16_t id);

}  // namespace mode2
}  // namespace sxg
