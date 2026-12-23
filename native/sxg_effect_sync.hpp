// Copies exact coefficient globals from EffectDriver memory into the native
// effect-kernel state structs.  Accumulator/runtime fields are left untouched.
#pragma once

#include "sxg_effect_driver.hpp"
#include "sxg_effect_kernels.hpp"
#include "sxg_variation.hpp"
#include "sxg_reverb.hpp"

namespace sxg {

void sync_effect_23308(const EffectDriver& src, Effect23308State& s);
void sync_effect_2367c(const EffectDriver& src, Effect2367cState& s);
void sync_effect_23b30(const EffectDriver& src, Effect23b30State& s);
void sync_effect_23fa6(const EffectDriver& src, Effect23fa6State& s);
void sync_effect_2442c(const EffectDriver& src, Effect2442cState& s);
void sync_effect_22994(const EffectDriver& src, Effect22994State& s);
void sync_effect_22e80(const EffectDriver& src, Effect22e80State& s);
void sync_effect_22518(const EffectDriver& src, Effect22518State& s);

void sync_chorus_21e4c(const EffectDriver& src, Effect21e4cState& s);
void sync_chorus_21af4(const EffectDriver& src, Effect21af4State& s);
void sync_reverb_216f4(const EffectDriver& src, ReverbState& s);

void sync_variation_23944(const EffectDriver& src, VariationState& s);
void sync_variation_220f8(const EffectDriver& src, Variation220f8State& s);
void sync_variation_2225c(const EffectDriver& src, Variation2225cState& s);
void sync_variation_24798(const EffectDriver& src, Variation24798State& s);
void sync_variation_2499c(const EffectDriver& src, Variation2499cState& s);
void sync_variation_24de3(const EffectDriver& src, Variation24de3State& s);

}  // namespace sxg
