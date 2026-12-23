#include "sxg_effect_sync.hpp"

namespace sxg {
namespace {
#define COPYF(s, src, name) ((s).name = (src).read_f32(0x##name))
#define COPYI(s, src, name) ((s).name = (src).read_i32(0x##name))
}  // namespace

void sync_effect_23308(const EffectDriver& src, Effect23308State& s) {
    COPYF(s, src, cbdb0); COPYF(s, src, cbdb4); COPYF(s, src, cbdb8);
    COPYF(s, src, cbe18); COPYF(s, src, cbe1c); COPYF(s, src, cbe20);
    COPYF(s, src, cbe24); COPYF(s, src, cbe28); COPYF(s, src, cbe2c);
    COPYF(s, src, cbe54); COPYF(s, src, cbe58); COPYF(s, src, cbe5c);
    COPYF(s, src, cbe60); COPYF(s, src, cbe64); COPYF(s, src, cbe74);
    COPYF(s, src, cbe80); COPYF(s, src, cbe88);
    COPYF(s, src, cbe8c); COPYF(s, src, cbe98); COPYF(s, src, cbe9c);
    COPYF(s, src, cbea4); COPYF(s, src, cbea8); COPYF(s, src, cbeac);
    COPYF(s, src, cbd8c); COPYF(s, src, cbd94); COPYF(s, src, cbd9c);
    COPYF(s, src, cbdd8); COPYF(s, src, cbdcc); COPYF(s, src, cbe0c);
    COPYI(s, src, cbf58); COPYI(s, src, cbf5c); COPYI(s, src, cbf6c);
    COPYI(s, src, cbf70); COPYI(s, src, cbf84); COPYI(s, src, cbf88);
    COPYI(s, src, cbf98); COPYI(s, src, cbf9c); COPYI(s, src, cbfa0);
    COPYI(s, src, cbfa4);
}

void sync_effect_2367c(const EffectDriver& src, Effect2367cState& s) {
    COPYF(s, src, cbdb0); COPYF(s, src, cbdb4); COPYF(s, src, cbdb8);
    COPYF(s, src, cbe18); COPYF(s, src, cbe1c); COPYF(s, src, cbe20);
    COPYF(s, src, cbe24); COPYF(s, src, cbe28); COPYF(s, src, cbe2c);
    COPYF(s, src, cbe54); COPYF(s, src, cbe58); COPYF(s, src, cbe5c);
    COPYF(s, src, cbe60); COPYF(s, src, cbe64); COPYF(s, src, cbe74);
    COPYF(s, src, cbe80); COPYF(s, src, cbe88);
    COPYF(s, src, cbe98); COPYF(s, src, cbe9c); COPYF(s, src, cbea8);
    COPYF(s, src, cbeac);
    COPYF(s, src, cbd8c); COPYF(s, src, cbd94); COPYF(s, src, cbd9c);
    COPYF(s, src, cbdcc);
    COPYI(s, src, cbf58); COPYI(s, src, cbf5c); COPYI(s, src, cbf6c);
    COPYI(s, src, cbf70); COPYI(s, src, cbfa0); COPYI(s, src, cbfa4);
}

void sync_effect_23b30(const EffectDriver& src, Effect23b30State& s) {
    COPYF(s, src, cbd6c); COPYF(s, src, cbd70); COPYF(s, src, cbd74);
    COPYF(s, src, cbd78); COPYF(s, src, cbd7c); COPYF(s, src, cbd80);
    COPYF(s, src, cbd84); COPYF(s, src, cbd88); COPYF(s, src, cbd8c);
    COPYF(s, src, cbd90); COPYF(s, src, cbd94); COPYF(s, src, cbd98);
    COPYF(s, src, cbd9c); COPYF(s, src, cbda4); COPYF(s, src, cbda8);
    COPYF(s, src, cbdac); COPYF(s, src, cbdb0); COPYF(s, src, cbdb4);
    COPYF(s, src, cbdb8); COPYF(s, src, cbdc0); COPYF(s, src, cbdc4);
    COPYF(s, src, cbdc8); COPYF(s, src, cbdcc); COPYF(s, src, cbdd0);
    COPYF(s, src, cbdd4); COPYF(s, src, cbe28); COPYF(s, src, cbe2c);
    COPYF(s, src, cbe30); COPYF(s, src, cbe34); COPYF(s, src, cbe38);
    COPYF(s, src, cbe3c); COPYF(s, src, cbe40); COPYF(s, src, cbe44);
    COPYF(s, src, cbe48); COPYF(s, src, cbe4c); COPYF(s, src, cbe50);
    COPYF(s, src, cbe54); COPYF(s, src, cbea8); COPYF(s, src, cbeac);
}

void sync_effect_23fa6(const EffectDriver& src, Effect23fa6State& s) {
    COPYF(s, src, cbd6c); COPYF(s, src, cbd70); COPYF(s, src, cbd74);
    COPYF(s, src, cbd78); COPYF(s, src, cbd7c); COPYF(s, src, cbd80);
    COPYF(s, src, cbd84); COPYF(s, src, cbd88); COPYF(s, src, cbd94);
    COPYF(s, src, cbd98); COPYF(s, src, cbd9c);
    COPYF(s, src, cbda4); COPYF(s, src, cbda8);
    COPYF(s, src, cbdb0); COPYF(s, src, cbdb4); COPYF(s, src, cbdbc);
    COPYF(s, src, cbdc0); COPYF(s, src, cbdc8); COPYF(s, src, cbdcc);
    COPYF(s, src, cbdd0); COPYF(s, src, cbdd8); COPYF(s, src, cbddc);
    COPYF(s, src, cbde4); COPYF(s, src, cbde8); COPYF(s, src, cbdf0);
    COPYF(s, src, cbdf4);
    COPYF(s, src, cbe14); COPYF(s, src, cbe18); COPYF(s, src, cbe1c);
    COPYF(s, src, cbe20); COPYF(s, src, cbe24); COPYF(s, src, cbe28);
    COPYF(s, src, cbe2c); COPYF(s, src, cbe30); COPYF(s, src, cbe34);
    COPYF(s, src, cbe38); COPYF(s, src, cbe3c);
    COPYF(s, src, cbe6c); COPYF(s, src, cbe74); COPYF(s, src, cbe7c);
    COPYF(s, src, cbe80);
    COPYF(s, src, cbe88); COPYF(s, src, cbe8c); COPYF(s, src, cbe90);
    COPYF(s, src, cbe94); COPYF(s, src, cbe98); COPYF(s, src, cbe9c);
    COPYF(s, src, cbea0); COPYF(s, src, cbea4); COPYF(s, src, cbea8);
    COPYF(s, src, cbeac);
    COPYI(s, src, cbf48); COPYI(s, src, cbf4c); COPYI(s, src, cbf50);
    COPYI(s, src, cbf54); COPYI(s, src, cbf58); COPYI(s, src, cbf5c);
    COPYI(s, src, cbf60); COPYI(s, src, cbf64); COPYI(s, src, cbf68);
    COPYI(s, src, cbf6c); COPYI(s, src, cbf70); COPYI(s, src, cbf74);
    COPYI(s, src, cbf78); COPYI(s, src, cbf7c); COPYI(s, src, cbf80);
    COPYI(s, src, cbf84); COPYI(s, src, cbf88); COPYI(s, src, cbf8c);
    COPYI(s, src, cbf90); COPYI(s, src, cbf94); COPYI(s, src, cbf98);
    COPYI(s, src, cbf9c); COPYI(s, src, cbfa0); COPYI(s, src, cbfa4);
    COPYI(s, src, cbfa8); COPYI(s, src, cbfac); COPYI(s, src, cbfb0);
}

void sync_effect_2442c(const EffectDriver& src, Effect2442cState& s) {
    COPYF(s, src, cbd6c); COPYF(s, src, cbd70); COPYF(s, src, cbd74);
    COPYF(s, src, cbd78); COPYF(s, src, cbd7c); COPYF(s, src, cbd80);
    COPYF(s, src, cbd84); COPYF(s, src, cbd88); COPYF(s, src, cbd90);
    COPYF(s, src, cbdc4); COPYF(s, src, cbdd4); COPYF(s, src, cbde0);
    COPYF(s, src, cbdec); COPYF(s, src, cbdf8); COPYF(s, src, cbdfc);
    COPYF(s, src, cbe00); COPYF(s, src, cbe04); COPYF(s, src, cbe08);
    COPYF(s, src, cbe0c); COPYF(s, src, cbe10);
    COPYF(s, src, cbe3c); COPYF(s, src, cbe40); COPYF(s, src, cbe44);
    COPYF(s, src, cbe48); COPYF(s, src, cbe4c); COPYF(s, src, cbe50);
    COPYF(s, src, cbe54); COPYF(s, src, cbe58); COPYF(s, src, cbe5c);
    COPYF(s, src, cbe60); COPYF(s, src, cbe64); COPYF(s, src, cbe68);
    COPYF(s, src, cbe6c); COPYF(s, src, cbe78); COPYF(s, src, cbe7c);
    COPYF(s, src, cbe84); COPYF(s, src, cbea8); COPYF(s, src, cbeac);
}

void sync_effect_22994(const EffectDriver& src, Effect22994State& s) {
    COPYF(s, src, cbdb0); COPYF(s, src, cbdb4); COPYF(s, src, cbdb8);
    COPYF(s, src, cbe18); COPYF(s, src, cbe1c); COPYF(s, src, cbe20);
    COPYF(s, src, cbe24); COPYF(s, src, cbe28); COPYF(s, src, cbe2c);
    COPYF(s, src, cbe54); COPYF(s, src, cbe58); COPYF(s, src, cbe5c);
    COPYF(s, src, cbe60); COPYF(s, src, cbe6c);
    COPYF(s, src, cbd70); COPYF(s, src, cbd74); COPYF(s, src, cbd7c);
    COPYF(s, src, cbd80); COPYF(s, src, cbd84);
    COPYF(s, src, cbd8c); COPYF(s, src, cbd94); COPYF(s, src, cbd9c);
    COPYF(s, src, cbda0); COPYF(s, src, cbda4); COPYF(s, src, cbda8);
    COPYF(s, src, cbdac);
    COPYF(s, src, cbdc4); COPYF(s, src, cbdcc); COPYF(s, src, cbdd8);
    COPYF(s, src, cbddc); COPYF(s, src, cbde0); COPYF(s, src, cbde4);
    COPYF(s, src, cbde8); COPYF(s, src, cbdec); COPYF(s, src, cbdf0);
    COPYF(s, src, cbdf4); COPYF(s, src, cbdf8); COPYF(s, src, cbdfc);
    COPYF(s, src, cbe08); COPYF(s, src, cbe0c); COPYF(s, src, cbe48);
    COPYF(s, src, cbe4c);
    COPYF(s, src, cbe80); COPYF(s, src, cbe88); COPYF(s, src, cbe8c);
    COPYF(s, src, cbe90); COPYF(s, src, cbe98); COPYF(s, src, cbe9c);
    COPYF(s, src, cbea0); COPYF(s, src, cbea4); COPYF(s, src, cbea8);
    COPYF(s, src, cbeac); COPYF(s, src, cbeb4);
    COPYI(s, src, cbf58); COPYI(s, src, cbf5c); COPYI(s, src, cbf6c);
    COPYI(s, src, cbf70); COPYI(s, src, cbf84); COPYI(s, src, cbf88);
    COPYI(s, src, cbf98); COPYI(s, src, cbf9c); COPYI(s, src, cbfa0);
    COPYI(s, src, cbfa4);
}

void sync_effect_22e80(const EffectDriver& src, Effect22e80State& s) {
    COPYF(s, src, cbdb0); COPYF(s, src, cbdb4); COPYF(s, src, cbdb8);
    COPYF(s, src, cbe18); COPYF(s, src, cbe1c); COPYF(s, src, cbe20);
    COPYF(s, src, cbe24); COPYF(s, src, cbe28); COPYF(s, src, cbe2c);
    COPYF(s, src, cbe54); COPYF(s, src, cbe58); COPYF(s, src, cbe5c);
    COPYF(s, src, cbe60); COPYF(s, src, cbe6c);
    COPYF(s, src, cbd70); COPYF(s, src, cbd74); COPYF(s, src, cbd7c);
    COPYF(s, src, cbd80); COPYF(s, src, cbd84);
    COPYF(s, src, cbd88); COPYF(s, src, cbd8c); COPYF(s, src, cbd90);
    COPYF(s, src, cbd94);
    COPYF(s, src, cbd9c); COPYF(s, src, cbda0); COPYF(s, src, cbda4);
    COPYF(s, src, cbda8); COPYF(s, src, cbdac);
    COPYF(s, src, cbdc8); COPYF(s, src, cbdcc); COPYF(s, src, cbdd0);
    COPYF(s, src, cbdd8); COPYF(s, src, cbddc); COPYF(s, src, cbde0);
    COPYF(s, src, cbde4); COPYF(s, src, cbde8); COPYF(s, src, cbdec);
    COPYF(s, src, cbe0c); COPYF(s, src, cbe10);
    COPYF(s, src, cbe80); COPYF(s, src, cbe88); COPYF(s, src, cbe8c);
    COPYF(s, src, cbe98); COPYF(s, src, cbe9c);
    COPYF(s, src, cbea0); COPYF(s, src, cbea8); COPYF(s, src, cbeac);
    COPYF(s, src, cbeb4);
    COPYI(s, src, cbf58); COPYI(s, src, cbf5c); COPYI(s, src, cbf6c);
    COPYI(s, src, cbf70); COPYI(s, src, cbf84); COPYI(s, src, cbf88);
    COPYI(s, src, cbfa0); COPYI(s, src, cbfa4);
}

void sync_effect_22518(const EffectDriver& src, Effect22518State& s) {
    COPYF(s, src, cbdb0); COPYF(s, src, cbdb4); COPYF(s, src, cbdb8);
    COPYF(s, src, cbe18); COPYF(s, src, cbe1c); COPYF(s, src, cbe20);
    COPYF(s, src, cbe24); COPYF(s, src, cbe28); COPYF(s, src, cbe2c);
    COPYF(s, src, cbe54); COPYF(s, src, cbe58); COPYF(s, src, cbe5c);
    COPYF(s, src, cbe60); COPYF(s, src, cbe6c);
    COPYF(s, src, cbe80); COPYF(s, src, cbe88); COPYF(s, src, cbe98);
    COPYF(s, src, cbe9c); COPYF(s, src, cbea8); COPYF(s, src, cbeac);
    COPYF(s, src, cbeb4);
    COPYF(s, src, cbd70); COPYF(s, src, cbd74); COPYF(s, src, cbd7c);
    COPYF(s, src, cbd80); COPYF(s, src, cbd84);
    COPYF(s, src, cbd88); COPYF(s, src, cbd8c); COPYF(s, src, cbd90);
    COPYF(s, src, cbd94);
    COPYF(s, src, cbd9c); COPYF(s, src, cbda0); COPYF(s, src, cbda4);
    COPYF(s, src, cbda8); COPYF(s, src, cbdac);
    COPYF(s, src, cbdc4); COPYF(s, src, cbdc8); COPYF(s, src, cbdcc);
    COPYF(s, src, cbdd0);
    COPYF(s, src, cbe08);
    COPYI(s, src, cbf58); COPYI(s, src, cbf5c); COPYI(s, src, cbf6c);
    COPYI(s, src, cbf70); COPYI(s, src, cbfa0); COPYI(s, src, cbfa4);
}

void sync_chorus_21e4c(const EffectDriver& src, Effect21e4cState& s) {
    COPYF(s, src, cbce0); COPYF(s, src, cbcdc); COPYF(s, src, cbce4);
    COPYF(s, src, cbce8); COPYF(s, src, cbcec); COPYF(s, src, cbcf0);
    COPYF(s, src, cbcac); COPYF(s, src, cbca8); COPYF(s, src, cbcb0);
    COPYF(s, src, cbcb4); COPYF(s, src, cbcb8); COPYF(s, src, cbcbc);
    COPYF(s, src, cbc20); COPYF(s, src, cbc4c); COPYF(s, src, cbc58);
    COPYF(s, src, cbd38); COPYF(s, src, cbcf4); COPYF(s, src, cbd5c);
    COPYF(s, src, cbcc0); COPYF(s, src, cbcf8); COPYF(s, src, cbd18);
    COPYF(s, src, cbd14); COPYF(s, src, cbbdc);
    COPYI(s, src, cbedc); COPYI(s, src, cbee0); COPYI(s, src, cbef0);
    COPYI(s, src, cbef4); COPYI(s, src, cbf24); COPYI(s, src, cbf10);
}

void sync_chorus_21af4(const EffectDriver& src, Effect21af4State& s) {
    COPYF(s, src, cbce0); COPYF(s, src, cbcdc); COPYF(s, src, cbce4);
    COPYF(s, src, cbce8); COPYF(s, src, cbcec); COPYF(s, src, cbcf0);
    COPYF(s, src, cbcac); COPYF(s, src, cbca8); COPYF(s, src, cbcb0);
    COPYF(s, src, cbcb4); COPYF(s, src, cbcb8); COPYF(s, src, cbcbc);
    COPYF(s, src, cbc20); COPYF(s, src, cbc4c); COPYF(s, src, cbc58);
    COPYF(s, src, cbc88); COPYF(s, src, cbc94);
    COPYF(s, src, cbd38); COPYF(s, src, cbcf4); COPYF(s, src, cbd5c);
    COPYF(s, src, cbcc0); COPYF(s, src, cbcf8);
    COPYF(s, src, cbd3c); COPYF(s, src, cbd60); COPYF(s, src, cbd18);
    COPYF(s, src, cbd14); COPYF(s, src, cbbdc);
    COPYI(s, src, cbedc); COPYI(s, src, cbee0); COPYI(s, src, cbef0);
    COPYI(s, src, cbef4); COPYI(s, src, cbf24); COPYI(s, src, cbf10);
    COPYI(s, src, cbf04); COPYI(s, src, cbf08); COPYI(s, src, cbf1c);
    COPYI(s, src, cbf20);
}

void sync_reverb_216f4(const EffectDriver& src, ReverbState& s) {
    COPYF(s, src, cbbe4); COPYF(s, src, cbbe8);
    COPYF(s, src, cbc6c); COPYF(s, src, cbc70); COPYF(s, src, cbc74);
    COPYF(s, src, cbc78); COPYF(s, src, cbc7c); COPYF(s, src, cbc80);
    COPYF(s, src, cbc84);
    COPYF(s, src, cbc5c); COPYF(s, src, cbc60); COPYF(s, src, cbc64);
    COPYF(s, src, cbc68);
    COPYF(s, src, cbc98); COPYF(s, src, cbc9c); COPYF(s, src, cbca0);
    COPYF(s, src, cbca4);
    COPYF(s, src, cbd1c); COPYF(s, src, cbd20); COPYF(s, src, cbd24);
    COPYF(s, src, cbd28); COPYF(s, src, cbd2c); COPYF(s, src, cbd30);
    COPYF(s, src, cbd40); COPYF(s, src, cbd44); COPYF(s, src, cbd48);
    COPYF(s, src, cbd4c); COPYF(s, src, cbd50); COPYF(s, src, cbd54);
    COPYF(s, src, cbc24); COPYF(s, src, cbc28); COPYF(s, src, cbc38);
    COPYF(s, src, cbc3c);
    COPYF(s, src, cbccc); COPYF(s, src, cbcd0); COPYF(s, src, cbcd4);
    COPYF(s, src, cbcd8); COPYF(s, src, cbcfc); COPYF(s, src, cbd00);
    COPYF(s, src, cbd04); COPYF(s, src, cbd08);
    COPYI(s, src, cbed8); COPYI(s, src, cbefc); COPYI(s, src, cbee4);
    COPYI(s, src, cbeec); COPYI(s, src, cbef8); COPYI(s, src, cbf0c);
    COPYI(s, src, cbee8); COPYI(s, src, cbf28); COPYI(s, src, cbf3c);
    COPYI(s, src, cbf34); COPYI(s, src, cbf30); COPYI(s, src, cbf38);
    COPYI(s, src, cbf44); COPYI(s, src, cbf40); COPYI(s, src, cbfb4);
    COPYI(s, src, cbeb8); COPYI(s, src, cbebc); COPYI(s, src, cbec0);
    COPYI(s, src, cbec4); COPYI(s, src, cbf00); COPYI(s, src, cbf18);
    COPYI(s, src, cbec8); COPYI(s, src, cbecc); COPYI(s, src, cbed0);
    COPYI(s, src, cbed4); COPYI(s, src, cbf14); COPYI(s, src, cbf2c);
}

void sync_variation_23944(const EffectDriver& src, VariationState& s) {
    COPYF(s, src, cbeac); COPYF(s, src, cbea8);
}

void sync_variation_220f8(const EffectDriver& src, Variation220f8State& s) {
    COPYF(s, src, cbdb0); COPYF(s, src, cbdb4); COPYF(s, src, cbdb8);
    COPYF(s, src, cbe54); COPYF(s, src, cbe58); COPYF(s, src, cbe5c);
    COPYF(s, src, cbe18); COPYF(s, src, cbe1c); COPYF(s, src, cbe20);
    COPYF(s, src, cbe24); COPYF(s, src, cbe28); COPYF(s, src, cbe2c);
    COPYF(s, src, cbea8); COPYF(s, src, cbeac);
}

void sync_variation_2225c(const EffectDriver& src, Variation2225cState& s) {
    COPYF(s, src, cbdb0); COPYF(s, src, cbdb4); COPYF(s, src, cbdb8);
    COPYF(s, src, cbe54); COPYF(s, src, cbe58); COPYF(s, src, cbe5c);
    COPYF(s, src, cbe18); COPYF(s, src, cbe1c); COPYF(s, src, cbe20);
    COPYF(s, src, cbe24); COPYF(s, src, cbe28); COPYF(s, src, cbe2c);
    COPYF(s, src, cbe30); COPYF(s, src, cbe34); COPYF(s, src, cbe3c);
    COPYF(s, src, cbe38);
    COPYF(s, src, cbe64); COPYF(s, src, cbe68); COPYF(s, src, cbe60);
    COPYF(s, src, cbe6c); COPYF(s, src, cbe70); COPYF(s, src, cbe74);
    COPYF(s, src, cbe80); COPYF(s, src, cbe84); COPYF(s, src, cbe88);
    COPYF(s, src, cbe8c); COPYF(s, src, cbe90); COPYF(s, src, cbe98);
    COPYF(s, src, cbe94); COPYF(s, src, cbe9c); COPYF(s, src, cbea4);
    COPYF(s, src, cbea0); COPYF(s, src, cbeac); COPYF(s, src, cbea8);
    COPYI(s, src, cbf58); COPYI(s, src, cbf6c); COPYI(s, src, cbfa4);
    COPYI(s, src, cbfa0); COPYI(s, src, cbf84); COPYI(s, src, cbf98);
}

void sync_variation_24798(const EffectDriver& src, Variation24798State& s) {
    COPYF(s, src, cbd6c); COPYF(s, src, cbd70); COPYF(s, src, cbd74);
    COPYF(s, src, cbd78); COPYF(s, src, cbd7c); COPYF(s, src, cbd80);
    COPYF(s, src, cbd84); COPYF(s, src, cbd88);
    COPYF(s, src, cbe40); COPYF(s, src, cbe44); COPYF(s, src, cbe48);
    COPYF(s, src, cbe4c);
    COPYF(s, src, cbe50); COPYF(s, src, cbe54); COPYF(s, src, cbe58);
    COPYF(s, src, cbe5c);
    COPYF(s, src, cbe60); COPYF(s, src, cbe64); COPYF(s, src, cbe68);
    COPYF(s, src, cbe6c); COPYF(s, src, cbe78); COPYF(s, src, cbe7c);
    COPYF(s, src, cbe84); COPYF(s, src, cbea8); COPYF(s, src, cbeac);
}

void sync_variation_2499c(const EffectDriver& src, Variation2499cState& s) {
    COPYF(s, src, cbd6c); COPYF(s, src, cbd70); COPYF(s, src, cbd74);
    COPYF(s, src, cbd78); COPYF(s, src, cbd7c); COPYF(s, src, cbd80);
    COPYF(s, src, cbd84); COPYF(s, src, cbd88); COPYF(s, src, cbd8c);
    COPYF(s, src, cbd90); COPYF(s, src, cbd94); COPYF(s, src, cbd98);
    COPYF(s, src, cbd9c); COPYF(s, src, cbda0); COPYF(s, src, cbda4);
    COPYF(s, src, cbda8); COPYF(s, src, cbdac);
    COPYF(s, src, cbdf4); COPYF(s, src, cbe04); COPYF(s, src, cbe28);
    COPYF(s, src, cbe38); COPYF(s, src, cbe3c); COPYF(s, src, cbe40);
    COPYF(s, src, cbe44); COPYF(s, src, cbe48); COPYF(s, src, cbe4c);
    COPYF(s, src, cbe50); COPYF(s, src, cbe54); COPYF(s, src, cbe58);
    COPYF(s, src, cbe5c); COPYF(s, src, cbe60); COPYF(s, src, cbe68);
    COPYF(s, src, cbe70); COPYF(s, src, cbe74); COPYF(s, src, cbe78);
    COPYF(s, src, cbe7c); COPYF(s, src, cbe80); COPYF(s, src, cbe84);
    COPYF(s, src, cbe88); COPYF(s, src, cbe8c); COPYF(s, src, cbe90);
    COPYF(s, src, cbe94); COPYF(s, src, cbe98); COPYF(s, src, cbe9c);
    COPYF(s, src, cbea4); COPYF(s, src, cbea8); COPYF(s, src, cbeac);
    COPYI(s, src, cbf48); COPYI(s, src, cbf4c); COPYI(s, src, cbf50);
    COPYI(s, src, cbf54); COPYI(s, src, cbf58); COPYI(s, src, cbf5c);
    COPYI(s, src, cbf60); COPYI(s, src, cbf64); COPYI(s, src, cbf68);
    COPYI(s, src, cbf6c); COPYI(s, src, cbf70); COPYI(s, src, cbf74);
    COPYI(s, src, cbf78); COPYI(s, src, cbf7c); COPYI(s, src, cbf80);
    COPYI(s, src, cbf84); COPYI(s, src, cbf88); COPYI(s, src, cbf8c);
    COPYI(s, src, cbf90); COPYI(s, src, cbf94); COPYI(s, src, cbf98);
    COPYI(s, src, cbf9c); COPYI(s, src, cbfa0); COPYI(s, src, cbfa4);
    COPYI(s, src, cbfa8); COPYI(s, src, cbfac); COPYI(s, src, cbfb0);
}

void sync_variation_24de3(const EffectDriver& src, Variation24de3State& s) {
    COPYF(s, src, cbd74); COPYF(s, src, cbd78); COPYF(s, src, cbd7c);
    COPYF(s, src, cbd80); COPYF(s, src, cbd84); COPYF(s, src, cbd88);
    COPYF(s, src, cbdb0); COPYF(s, src, cbdb8); COPYF(s, src, cbdbc);
    COPYF(s, src, cbdc0); COPYF(s, src, cbdc4); COPYF(s, src, cbdc8);
    COPYF(s, src, cbdcc); COPYF(s, src, cbdd0); COPYF(s, src, cbdd4);
    COPYF(s, src, cbdd8); COPYF(s, src, cbddc); COPYF(s, src, cbde0);
    COPYF(s, src, cbde4); COPYF(s, src, cbdec);
    COPYF(s, src, cbe08); COPYF(s, src, cbe0c); COPYF(s, src, cbe10);
    COPYF(s, src, cbe14); COPYF(s, src, cbe18); COPYF(s, src, cbe20);
    COPYF(s, src, cbe64); COPYF(s, src, cbe6c); COPYF(s, src, cbe9c);
    COPYF(s, src, cbea0); COPYF(s, src, cbea8); COPYF(s, src, cbeac);
    COPYF(s, src, cbeb4);
}

#undef COPYF
#undef COPYI

}  // namespace sxg
