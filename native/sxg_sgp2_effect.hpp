// SGP2 Effect1 (reverb / chorus) helper, renderer and DSP pipeline.
//
// Mirrors the SGP2.OLD effect manager/helper/renderer split:
//   * EffectLogic helper state (A/B parameter words, algorithm presets,
//     parameter clamps and applier functions).
//   * Renderer parameter state (P/Q arrays, inline delay fields) populated
//     by the helper through sub_10038AB0 / sub_10038B00 / sub_10038D00.
//   * Portable reverb/chorus kernels (sub_10046F40, sub_100468C0,
//     sub_10046B50) and input/return mix stages (sub_10047650/7750/78A0).
//
// Effect3 (variation) audio is intentionally absent: the shipped SGP2.OLD
// reference produces dry-identical output for every variation effect type.
#pragma once

#include <array>
#include <cstdint>
#include <vector>

namespace sxg::sgp2 {

class Sgp2Effect {
public:
    explicit Sgp2Effect(int sample_rate = 44100);

    // Reset helper/renderer configuration to the constructor default state
    // (reverb algorithm 1, chorus disabled) and then apply the XG Effect1
    // default block through the same type/parameter path as the reference.
    void reset_config(const uint8_t* default_block);

    // Apply one XG Effect1 block byte (address 02 01 <offset>) through the
    // reference manager write path: type bytes load presets, parameter bytes
    // clamp and dispatch to the helper.
    void write_xg_byte(int offset, uint8_t value, uint8_t* xg_block);

    // Clear ring buffers, filters and return gain state while preserving
    // helper/renderer parameters (called on XG/GS/GM reset).
    void reset_audio_state();

    // Render one 64-frame chunk.  The dry and send buffers are in native
    // fixed-point units; the send arrays are the pre-effect bus contributions.
    void process_chunk(double* dry_l, double* dry_r,
                       const double* reverb_send,
                       const double* chorus_send_l,
                       const double* chorus_send_r,
                       uint64_t effect_sample_pos);

    void set_reverb_enabled(bool enabled) { reverb_allowed_ = enabled; }
    void set_chorus_enabled(bool enabled) { chorus_allowed_ = enabled; }
    bool reverb_enabled() const {
        return reverb_algo_enabled_ && reverb_allowed_;
    }
    bool chorus_enabled() const {
        return chorus_algo_enabled_ && chorus_allowed_;
    }

private:
    static constexpr int kRingReverbFloats = 0x80000 / 4;
    static constexpr int kRingChorusFloats = 0x20010 / 4;

    // --- Helper state (EffectLogic, 0x298 bytes in SGP2.OLD) ---
    uint16_t A_[192]{};
    uint16_t B_[192]{};
    uint8_t algo_reverb_ = 1;
    uint8_t algo_chorus_ = 0;
    bool suppress_push_ = false;
    uint8_t ee_mode_a_ = 0;
    uint8_t ee_mode_b_ = 0;

    // Manager-side parameter words for reverb/chorus (16 words each).
    uint16_t reverb_words_[16]{};
    uint16_t chorus_words_[16]{};

    // --- Renderer state ---
    std::array<uint8_t, 0xC10> P_{};
    std::array<float, 192> Q_{};
    // Inline renderer fields at byte offsets 100..484 (4-byte slots).
    std::array<int, (0x1E4 - 100) / 4> delay_{};
    std::array<float, 24> scalar_{};  // byte offsets 0..95 not needed; named helpers below
    float r_sample_rate_v2_ = 1.0f;   // +32
    float r_rate_v3_ = 1.0f;          // +36
    float r_inv_v2_ = 1.0f;           // +40
    float r_v2_2048_ = 2048.0f;       // +44
    float r_smooth_ = 0.0f;           // +48
    float r_rev_pf_x_ = 0.0f;         // +384
    float r_rev_pf_y1_ = 0.0f;        // +388
    float r_rev_pf_y2_ = 0.0f;        // +392
    float r_rev_hist_[4]{};           // +404/408/412/416
    int r_rev_cursor_ = 0;            // +380
    int r_chor_cursor_ = 0;           // +420
    float r_chor_pf_x_[2]{};          // +424 / +444
    float r_chor_pf_y1_[2]{};         // +428 / +448
    float r_chor_pf_y2_[2]{};         // +432 / +452
    int r_chor_phase_ = 0;            // +456
    int r_chor_phase_inc_ = 0;        // +460
    int r_chor_phase_off_r_ = 0;      // +464
    int r_chor_phase_off2_ = 0;       // +468
    int r_chor_depth_l_ = 0;          // +472
    int r_chor_depth_r_ = 0;          // +476
    int r_chor_depth_c_ = 0;          // +480
    bool reverb_algo_enabled_ = false;
    bool chorus_algo_enabled_ = false;
    bool reverb_allowed_ = true;
    bool chorus_allowed_ = true;
    int sample_rate_ = 44100;
    uint8_t reverb_return_ = 64;
    uint8_t reverb_pan_ = 64;
    uint8_t chorus_return_ = 64;
    uint8_t chorus_pan_ = 64;
    uint8_t chorus_send_to_reverb_ = 0;

    std::vector<float> reverb_ring_;
    std::vector<float> chorus_ring_;
    double reverb_return_gain_ = 0.0;
    double chorus_return_gain_ = 0.0;
    bool reverb_gate_latched_ = false;
    bool reverb_mix_latched_ = false;
    int reverb_quiet_counter_ = 0;
    bool chorus_gate_latched_ = false;
    bool chorus_mix_latched_ = false;
    int chorus_quiet_counter_ = 0;

    // --- Helper primitives ---
    uint16_t& A(int id) { return A_[id]; }
    uint16_t A(int id) const { return A_[id]; }
    uint16_t& B(int id) { return B_[id]; }
    uint16_t B(int id) const { return B_[id]; }
    float pf(int byte_offset) const;
    void set_pf(int byte_offset, float value);
    int pi(int byte_offset) const;
    void set_pi(int byte_offset, int value);

    int f300(int value) const;
    int f380(int value) const;
    int f400(int value) const;
    void f450(int mode, int value, int q_index, const uint8_t* ids);
    int f140(int a1, int a2);

    void push_a(int count, const uint8_t* ids);
    void push_a(int id);
    void push_b(int count, const uint8_t* ids);
    void push_b(int id);

    void renderer_set_a(int id, uint16_t value);
    void renderer_set_b(int id, uint16_t value);
    void renderer_convert(int id, int conv, int value);
    void renderer_update_p(int id);

    // --- Helper init and appliers ---
    void init_helper(const uint8_t* default_block);
    void applier_40810(int slot);
    void applier_41ec0(int slot);
    void applier_41ab0(int slot);
    void applier_419e0(int slot, bool enable);
    void applier_40450(int slot, int index);
    void applier_40af0(int index);
    void applier_40e90(int index);
    void applier_3e680(int index);
    void applier_3e960(int index);

    void helper_ee40(int a2, int a3, const uint8_t* ids);
    void helper_eec0(int a2, int a3, int a4, const uint8_t* ids);
    void helper_ec20(int a2, int a3, const uint8_t* ids);
    void helper_ed80(int a2, int a3, int a4, const uint8_t* ids);
    void helper_efa0(int a2, int a3, int a4, const uint8_t* a6,
                     const uint8_t* a7);
    void helper_40a30(int value, const uint8_t* ids);
    void helper_40ab0(int value, const uint8_t* ids);
    void helper_40a60(int value, const uint8_t* ids);

    // --- Manager write path ---
    void manager_write_type_reverb(uint8_t* xg_block);
    void manager_write_type_chorus(uint8_t* xg_block);
    void manager_send_param(int slot, int index, int value);
    void update_reverb_routing();
    void update_chorus_routing();

    // --- DSP stages ---
    void reverb_kernel(const double* input, double* out_l, double* out_r);
    void chorus_kernel_a(const double* in_l, const double* in_r,
                         double* out_l, double* out_r);
    void chorus_kernel_b(const double* in_l, const double* in_r,
                         double* out_l, double* out_r);
    void chorus_prefilter(double* in_l, double* in_r);
};

}  // namespace sxg::sgp2
