// Native port of the per-voice parameter writer sub_16DE4.
#pragma once

#include "sxg_tables.hpp"

#include <array>
#include <cstddef>
#include <cstdint>

namespace sxg {

struct VoiceParamState {
    std::array<uint8_t, 364> bytes{};
    // Sidecar for fast_midi segmented rendering; not part of driver state.
    int32_t fast_segment_remaining = 0;
};

struct VoiceParamEngine {
    std::array<int32_t, 16> group_field{};       // dword_6E030[v5]
    std::array<int32_t, 1024> group_data{};      // dword_6C030[2*v8]
    std::array<int32_t, 512> pending_frames{};   // unk_6C034 first dword
    std::array<uint32_t, 16> active_mask{};      // dword_6E070[group]
    std::array<VoiceParamState*, 512> voices{};  // dword_6B030
    std::array<uint8_t, 16 * 256> diagnostics{}; // byte_6D030[group*256+voice]
    std::array<VoiceParamState*, 512> spare_voices{}; // dword_6B830
    int32_t rate_hz = 22050;                     // dword_6E0C8
    int32_t pitch_scale = 256;                   // dword_6E0DC
    int32_t pitch_bias = 256;                    // dword_6E0E0
    int32_t pending_initial = 128;               // dword_6E0E4
    int32_t mode = 1;                            // mode-1 x87
    int32_t flags_6E0F0 = 0x40000000;            // dword_6E0F0
    int32_t active_count = 0;                    // dword_6E0B0
    int32_t spare_count = 0;                     // dword_6E0B4
    const ParamTables* tables = nullptr;
};

// Voice lifecycle helpers corresponding to the driver's voice pool and
// note-on/off state machine.
void reset_voice(VoiceParamEngine& engine, VoiceParamState* voice);
void reset_all_voices(VoiceParamEngine& engine);
void start_voice(VoiceParamEngine& engine, int voice_index);
void deactivate_voice(VoiceParamEngine& engine, int voice_index);
void remove_spare_voice(VoiceParamEngine& engine, int pool_index);
void steal_voice(VoiceParamEngine& engine, int voice_index);
// Re-runs sub_16858's control snapshot after fields 64/264/268/272/276..296
// are edited, without moving the voice between active and spare pools.
void refresh_voice_control_state(VoiceParamEngine& engine, int voice_index);
int select_steal_candidate(const VoiceParamEngine& engine, int limit = 512);
int select_steal_candidate_reserved(
    const VoiceParamEngine& engine, int limit,
    const std::array<int8_t, 512>& voice_channel,
    const std::array<int, 16>& part_counts,
    const std::array<int, 16>& part_reserve,
    const std::array<uint8_t, 512>* low_priority = nullptr);
int release_voice(VoiceParamEngine& engine, int value);

// Applies sub_16DE4(encoded, value). `voice_start` is invoked for the
// sub_16B05 path (v6 == 8); when null, the built-in start_voice is used.
int apply_voice_param(VoiceParamEngine& engine, uint32_t encoded, uint32_t value,
                      void (*voice_start)(VoiceParamEngine&, int) = nullptr);

// Bulk list form for sub_16DE4's 0x80000000 mode: `pairs` is a flat
// [encoded0, value0, encoded1, value1, ...] list.
int apply_voice_param_bulk(VoiceParamEngine& engine, const uint32_t* pairs,
                           size_t count,
                           void (*voice_start)(VoiceParamEngine&, int) = nullptr);

// Recomputes voice field 356 (pitch-LFO rate) and the derived LFO depth
// fields (92/96/100) from the stored pitch word (340) and pitch-LFO depth
// byte (344), without touching the voice's base pitch rate.
void refresh_pitch_lfo(VoiceParamState& voice, int32_t rate_hz);

}  // namespace sxg
