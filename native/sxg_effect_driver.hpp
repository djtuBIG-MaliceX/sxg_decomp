// Port of the original S-YXG50 driver's XG effect parameter/coefficient
// engine (sub_1966D / sub_193A4 / sub_1E980 / sub_1E631 / sub_1F243 /
// sub_1F27F / sub_1F3C6 and the per-type builders).
#pragma once

#include <array>
#include <cstdint>
#include <vector>

namespace sxg {

class EffectDriver {
public:
    static constexpr uint32_t kMemBase = 0xCB000;
    static constexpr uint32_t kMemSize = 0x4000;

    EffectDriver();

    // Restore the driver's startup effect state for the given internal effect
    // rate code (0=44.1k, 1=22.05k, 2=11.025k, 3=33.075k).  The normal
    // 44.1 kHz output path drives effects at 33.075 kHz, so code 3 is the
    // default.
    void reset(int sample_rate_code = 3);
    void set_sample_rate_code(int code);
    int sample_rate_code() const;

    // Internal effect type identifiers (post XG-type conversion).
    void set_reverb_type(int internal_type);
    void set_chorus_type(int internal_type);
    void set_variation_type(int family, int index);

    void set_reverb_param(int index, int value);
    void set_chorus_param(int index, int value);
    void set_variation_param(int index, int value);
    // Effect-3 routing parameters (pan/return/send/connection); index mapping
    // is the driver's word_CBB70 array.
    void set_effect3_param(int index, int value);

    // XG SysEx parameter range tables (sub_1E6FA). Returns false when the
    // parameter has no active range entry (min=max=0), in which case the
    // driver ignores the write.
    bool clamp_param(int which, int index, int& value) const;

    uint8_t reverb_type() const;
    uint8_t chorus_type() const;
    uint8_t variation_family() const;
    uint8_t variation_index() const;
    bool variation_active() const;

    // Coefficient globals, by original driver absolute address.
    float read_f32(uint32_t addr) const;
    int32_t read_i32(uint32_t addr) const;
    uint16_t get_param(int which, int index) const;
    uint16_t get_applied_word(int id) const;
    uint16_t get_target_word(int id) const;
    // True if sub_282F6 has ever applied a template word to this id, even if
    // the applied word is zero.  Mode-2 fixed-point coefficients still get
    // converted from zero template words.
    struct EffectWordEvent {
        std::uint16_t id = 0;
        std::uint16_t word = 0;
        std::uint8_t kind = 0;   // 0 = sub_282F6 word, 1 = sub_28320 tap
        std::uint8_t family = 0;
        std::uint8_t index = 0;
    };
    const std::vector<EffectWordEvent>& effect_events() const {
        return effect_events_;
    }
    // Original engine effect reset path reloads the rate-dependent mix
    // defaults (sub_1e980(3)) and refreshes the wet/dry balance targets
    // (sub_1f2bb) at the current sample-rate code.
    void refresh_rate_mix_defaults();
    // Original engine routing mode byte_F4543: 1 when the XG chorus type
    // MSB is 0x43 (otherwise 0); switches the variation->chorus routing
    // offset from 37 to 21.
    void set_routing_43_mode(bool enabled);
    // sub_38A61: variation-insertion routing from the selected part's
    // volume/expression/pan/sends and the XG master volume.
    void apply_insertion_routing(int volume, int expression, int pan,
                                 int reverb_send, int chorus_send,
                                 int master_volume);
    // sub_3878F: runtime part/master change updates routing targets only;
    // sub_38E0F advances the smoothed routing words on each drain tick.
    void set_insertion_routing_targets(int volume, int expression, int pan,
                                       int reverb_send, int chorus_send,
                                       int master_volume);
    bool step_insertion_routing();
    // sub_1F2BB: update wet/dry mix complement for effect 0/1/2 and apply it
    // through sub_282F6 under the current effect family/index.
    void refresh_mix_balance(int which);
    void reset_mix_balance(int which);
    bool was_word_applied(int id) const;
    uint8_t applied_family(int id) const;
    uint8_t applied_index(int id) const;
    // Mode-2 fixed-point effect coefficients use the driver's startup fade:
    // word_CEB58 begins at 0x3FC for ids 2/4/5/7/17 and advances four units
    // per command-17 drain toward the template target (word_CB910).
    void start_mode2_smoothing_words();
    bool step_mode2_smoothing_words();

private:
    std::array<uint8_t, kMemSize> mem_{};
    std::array<uint8_t, 256> applied_mask_{};
    std::array<uint8_t, 256> applied_family_{};
    std::array<uint8_t, 256> applied_index_{};
    std::array<uint16_t, 6> insertion_routing_target_{};
    std::array<uint16_t, 6> insertion_routing_current_{};
    bool routing_43_mode_ = false;
    bool resetting_ = false;
    std::vector<EffectWordEvent> effect_events_{};

    // XG-level effect-3 routing shadows (CF1A0..CF1A2, CF1BF..CF1C3).
    uint8_t shadow_chorus_return_ = 64;
    uint8_t shadow_chorus_pan_ = 64;
    uint8_t shadow_chorus_send_reverb_ = 0;
    uint8_t shadow_variation_return_ = 64;
    uint8_t shadow_variation_pan_ = 64;
    uint8_t shadow_variation_send_reverb_ = 0;
    uint8_t shadow_variation_send_chorus_ = 0;
    uint8_t shadow_variation_connection_ = 0;
    void apply_connection_routing_targets();
    void apply_chorus_routing_targets();

    uint8_t* p(uint32_t addr);
    const uint8_t* p(uint32_t addr) const;
    uint8_t r8(uint32_t addr) const;
    void w8(uint32_t addr, uint8_t v);
    uint16_t r16(uint32_t addr) const;
    void w16(uint32_t addr, uint16_t v);
    int16_t ri16(uint32_t addr) const;
    uint32_t r32(uint32_t addr) const;
    void w32(uint32_t addr, uint32_t v);
    int32_t ri32(uint32_t addr) const;
    float rf(uint32_t addr) const;
    void wf(uint32_t addr, float v);

    uint16_t param_word(int which, int index) const;
    void set_param_word(int which, int index, uint16_t value);
    uint32_t param_base(int which) const;
    int type_byte(int which) const;

    // Coefficient / template helpers.
    void e980(int which);
    void e631(int which);
    void f363(int which);
    void f243(int count, const uint8_t* ids);
    void f27f(int count, const uint8_t* ids);
    void f282f6(uint16_t id, uint16_t word);
    void f28320(uint16_t id, uint16_t word);
    void f21106(uint16_t id, uint16_t word);
    void f20cf3(uint16_t id, uint16_t word);
    void f20d88(uint16_t id);
    void f1e980(int which);
    void f1e631(int which);
    void f1f363(int which);
    void f1f3c6(int a1, int a2, int a3, int a4, int a5, const uint8_t* a6);
    void f1f0f9(uint16_t a1, int16_t a2, uint16_t a3, uint8_t a4,
                const uint8_t* a5, const uint8_t* a6);
    void f1eb6c(uint16_t a1, uint16_t a2, const uint8_t* a3);
    void f1ef4f(uint16_t a1, uint16_t a2, const uint8_t* a3);
    void f1eca6(int16_t a1, uint16_t a2);
    void f1ebda(uint16_t a1, int16_t a2, uint16_t a3, const uint8_t* a4);
    void f1f064(uint16_t a1, uint8_t a2, uint16_t a3, const uint8_t* a4);
    void f20102(int a1, int a2, int a3, const uint8_t* a4);
    void f20264(uint8_t a1, const uint8_t* ids);
    void f202bf(uint8_t a1, const uint8_t* ids);
    void f2028b(uint8_t a1, const uint8_t* ids);
    int16_t f1ee5c(uint16_t a1) const;
    int16_t f1ee34(int a1) const;
    int16_t f1ee48(int a1) const;
    int16_t f1eeb4(uint16_t a1) const;
    int16_t f1ef0c(int16_t a1) const;
    int16_t f1ef28(int16_t a1) const;

    // Builders (a1 is the changed parameter index, 255 = full rebuild).
    void b_19723(int a1);
    void b_19a39(int a1);
    void b_1a2fd(int a1);
    void b_1a59a(int a1);
    void b_1a801(int a1);
    void b_1ab44(int a1);
    void b_1ae55(int a1);
    void b_1b0f9(int a1);
    void b_1b394(int a1);
    void b_1b666(int a1);
    void b_1b9a0(int a1);
    void b_1bb73(int a1);
    void b_1be48(int a1);
    void b_1c104(int a1);
    void b_1c372(int a1);
    void b_1c5f7(int a1);
    void b_1c8bd(int a1);
    void b_1cc4a(int a1);
    void b_1cf3d(int a1);
    void b_1d288(int a1);
    void b_1d689(int a1);
    void b_1d85f(int a1);
    void b_1da8b(int a1);
    void b_1ddf1(int a1);
    void b_1e07c(int a1);
    void b_1d1c3(uint16_t a1, uint16_t a2);
    void b_1d597();
    void b_1d0ae();
    void b_1bc23(const uint8_t* ids, int a2);
    void b_1bc6a(const uint8_t* ids, int a2);
    void b_1bdaf(const uint8_t* ids);
    int16_t b_1d08e(int a1) const;
    void b_1e027(int16_t a1);
    void e1fd(int a1);

    void rebuild(int which, int param);
    void reset_dsp_state(int which);
};

}  // namespace sxg
