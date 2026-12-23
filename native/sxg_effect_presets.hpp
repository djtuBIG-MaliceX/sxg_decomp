#pragma once

namespace sxg {

struct ReverbState;
struct Effect21e4cState;
struct Effect21af4State;

// Coefficient presets captured from the original driver's sub_19723 /
// sub_19A39 (reverb) and sub_1A2FD / sub_1A59A (chorus) builders at the
// normal 44.1 kHz startup configuration.  Dynamic filter/delay state is
// intentionally left untouched.
void apply_reverb_type_preset(ReverbState& state, int type);
void apply_reverb_gs_character_preset(ReverbState& state, int character);
void apply_chorus_type_preset(Effect21e4cState& chorus, Effect21af4State& chorus4,
                              int type);

}  // namespace sxg
