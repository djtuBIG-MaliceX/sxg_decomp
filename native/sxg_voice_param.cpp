#include "sxg_voice_param.hpp"

#include <cstring>

namespace sxg {

namespace {

inline int32_t I(const VoiceParamState* v, int off) {
    int32_t value;
    std::memcpy(&value, v->bytes.data() + off, 4);
    return value;
}
inline uint32_t U(const VoiceParamState* v, int off) {
    uint32_t value;
    std::memcpy(&value, v->bytes.data() + off, 4);
    return value;
}
inline void SI(VoiceParamState* v, int off, int32_t value) {
    std::memcpy(v->bytes.data() + off, &value, 4);
}
inline void SU(VoiceParamState* v, int off, uint32_t value) {
    std::memcpy(v->bytes.data() + off, &value, 4);
}
inline void SF(VoiceParamState* v, int off, float value) {
    std::memcpy(v->bytes.data() + off, &value, 4);
}

void update_voice_diagnostics(VoiceParamEngine& engine, int voice_index) {
    VoiceParamState* v = engine.voices[static_cast<size_t>(voice_index)];
    if (v == nullptr) {
        return;
    }
    uint8_t* out = engine.diagnostics.data() +
                   static_cast<size_t>(256 * (voice_index >> 5) + (voice_index & 31));
    const int32_t v4 = I(v, 68);
    out[0] = static_cast<uint8_t>((v4 == I(v, 72) ? 0x80 : 0) | (v4 >> 20));
    const int32_t v7 = I(v, 272);
    const int32_t v8 = I(v, 4 * (v7 + 69));
    SI(v, 268, I(v, 4 * (v7 + 72)));
    const bool v9 = I(v, 64) == v8;
    SI(v, 264, v8);
    if (v7 == 2) {
        out[32] = 0xFF;
    } else {
        out[32] = static_cast<uint8_t>(v->bytes[272] | (v9 ? 0x80 : 0));
    }
    out[64] = static_cast<uint8_t>((!v9 ? 0 : 0x40) | (v7 == 0 ? 0 : 0x80) |
                                   (I(v, 120) >> 5));
    const int32_t v12 = I(v, 76);
    out[96] = static_cast<uint8_t>((v12 == I(v, 244) ? 0x80 : 0) | (v12 >> 2));
    const int32_t v14 = I(v, 80);
    out[128] = static_cast<uint8_t>((v14 == I(v, 248) ? 0x80 : 0) | (v14 >> 2));
    const int32_t v16 = I(v, 84);
    out[160] = static_cast<uint8_t>((v16 == I(v, 252) ? 0x80 : 0) | (v16 >> 2));
}

void update_filter(VoiceParamState* v) {
    const int32_t v1 = I(v, 348);
    if (static_cast<int8_t>(v->bytes[24]) >= 0) {
        SI(v, 92, v1);
        SI(v, 96, I(v, 352));
        SI(v, 100, I(v, 356));
    } else {
        SI(v, 92, 2 * v1);
        SI(v, 96, 2 * I(v, 352));
        SI(v, 100, 2 * I(v, 356));
    }
}

int32_t pitch_lfo_scaled(VoiceParamState* v, int32_t rate_hz) {
    const int32_t a = I(v, 340);
    const int32_t v4 = (a >> 9) & 7;
    const int32_t v5 = (a >> 12) & 0xF;
    int32_t v6 = (v4 * (705600 * static_cast<uint8_t>(I(v, 344)) / rate_hz)) >> 2;
    if (v5 != 0) {
        if (v5 >= 8) {
            v6 >>= (16 - v5);
        } else {
            v6 <<= v5;
        }
    }
    return v6;
}

void recalc_pitch(VoiceParamState* v, int32_t rate_hz) {
    const int32_t a = I(v, 340);
    const int32_t v5 = (a >> 12) & 0xF;
    int32_t v9 = 705600 * (a & 0xFFF) / rate_hz;
    if (v5 != 0) {
        if (v5 >= 8) {
            v9 >>= (16 - v5);
        } else {
            v9 <<= v5;
        }
    }
    SI(v, 356, pitch_lfo_scaled(v, rate_hz));
    SI(v, 60, v9);
    update_filter(v);
}

void set_filter_enable(VoiceParamState* v, int a2) {
    if (a2 != 1 && (I(v, 100) != 0 || I(v, 96) != 0 || I(v, 92) != 0)) {
        SU(v, 24, U(v, 24) & ~0x40u);
    } else {
        SU(v, 24, U(v, 24) | 0x40u);
        SI(v, 316, 0);
        SI(v, 312, 0);
        SI(v, 20, 0);
    }
}

}  // namespace

void refresh_pitch_lfo(VoiceParamState& voice, int32_t rate_hz) {
    if (rate_hz <= 0) return;
    SI(&voice, 356, pitch_lfo_scaled(&voice, rate_hz));
    update_filter(&voice);
}

void reset_voice(VoiceParamEngine& engine, VoiceParamState* voice) {
    if (voice == nullptr || engine.tables == nullptr) {
        return;
    }
    voice->bytes.fill(0);
    voice->fast_segment_remaining = 0;
    SI(voice, 284, 134152192);
    SI(voice, 64, 134152192);
    SI(voice, 272, 2);
    SI(voice, 72, 134152192);
    SI(voice, 296, 1524456 * engine.pitch_scale);
    SI(voice, 120, 2047);
    SF(voice, 124, engine.tables->table47bc0[4]);
    SI(voice, 304, 0x480C0);
    SI(voice, 308, 0x480E0);
}

void reset_all_voices(VoiceParamEngine& engine) {
    engine.active_mask.fill(0);
    for (int i = 0; i < 512; ++i) {
        reset_voice(engine, engine.voices[static_cast<size_t>(i)]);
        reset_voice(engine, engine.spare_voices[static_cast<size_t>(i)]);
    }
    engine.active_count = 0;
    engine.spare_count = 0;
}

void deactivate_voice(VoiceParamEngine& engine, int voice_index) {
    if (voice_index < 0 || voice_index >= 512) {
        return;
    }
    const int group = voice_index >> 5;
    const uint32_t bit = 1u << (voice_index & 31);
    engine.active_mask[static_cast<size_t>(group)] &= ~bit;
    reset_voice(engine, engine.voices[static_cast<size_t>(voice_index)]);
    --engine.active_count;
}

void remove_spare_voice(VoiceParamEngine& engine, int pool_index) {
    if (pool_index < 0 || pool_index >= engine.spare_count) {
        return;
    }
    --engine.spare_count;
    VoiceParamState* removed = engine.spare_voices[static_cast<size_t>(pool_index)];
    for (int i = pool_index; i < engine.spare_count; ++i) {
        engine.spare_voices[static_cast<size_t>(i)] =
            engine.spare_voices[static_cast<size_t>(i + 1)];
    }
    engine.spare_voices[static_cast<size_t>(engine.spare_count)] = removed;
    reset_voice(engine, removed);
}

void start_voice(VoiceParamEngine& engine, int voice_index) {
    if (voice_index < 0 || voice_index >= 512 || engine.tables == nullptr) {
        return;
    }
    const int group = voice_index >> 5;
    const uint32_t bit = 1u << (voice_index & 31);
    if ((engine.active_mask[static_cast<size_t>(group)] & bit) != 0) {
        deactivate_voice(engine, voice_index);
    }
    engine.active_mask[static_cast<size_t>(group)] |= bit;
    VoiceParamState* v = engine.voices[static_cast<size_t>(voice_index)];
    if (v == nullptr) {
        return;
    }
    const int32_t v5 = I(v, 24) & 0x200;
    int32_t callback = 0;
    if (engine.mode == 1) {
        callback = (v5 != 0) ? 0x1893D : 0x188FE;
    } else if (engine.mode == 2) {
        callback = (v5 != 0) ? 0x1918E : 0x19144;
    } else {
        callback = v5;
    }
    const int32_t v7 = I(v, 320);
    SI(v, 360, callback);
    const int32_t v8 = (v5 != 0) + 1;
    const int32_t v9 = I(v, 328);
    const int32_t v10 = v9 - v8 * v7;
    const int32_t v11 = v9 + v8 * I(v, 324);
    const uint32_t v12 = static_cast<uint32_t>(v10) + static_cast<uint32_t>(v8);
    SI(v, 48, v9);
    SI(v, 32, v10);
    SI(v, 44, v11);
    SI(v, 36, static_cast<int32_t>(v12));
    if (v12 >= static_cast<uint32_t>(v11)) {
        SI(v, 36, v9 == v11 ? v10 : v9);
    }
    SI(v, 76, I(v, 244));
    SI(v, 80, I(v, 248));
    SI(v, 84, I(v, 252));
    const int32_t v13 = I(v, 72);
    SI(v, 256, engine.pitch_scale << 15);
    const int32_t v14 = I(v, 336) | ((I(v, 24) | engine.flags_6E0F0) & ~0x10);
    SI(v, 68, v13);
    SI(v, 24, v14);
    const int32_t v15 = I(v, 332);
    v->bytes[26] |= 0x0Cu;
    SI(v, 64, v15);
    SI(v, 272, 0);
    SI(v, 128, 0);
    SI(v, 132, 0);
    update_voice_diagnostics(engine, voice_index);
    ++engine.active_count;
}

void refresh_voice_control_state(VoiceParamEngine& engine, int voice_index) {
    if (voice_index < 0 || voice_index >= 512 ||
        engine.voices[static_cast<size_t>(voice_index)] == nullptr) {
        return;
    }
    update_voice_diagnostics(engine, voice_index);
}

void steal_voice(VoiceParamEngine& engine, int voice_index) {
    if (voice_index < 0 || voice_index >= 512 || engine.tables == nullptr) {
        return;
    }
    VoiceParamState* old_voice = engine.voices[static_cast<size_t>(voice_index)];
    if (old_voice == nullptr) {
        return;
    }
    const int32_t v4 = I(old_voice, 64);
    SU(old_voice, 24, U(old_voice, 24) | 0x20u);
    SI(old_voice, 280, v4);
    SI(old_voice, 276, v4);
    SI(old_voice, 292, 134152192);
    SI(old_voice, 288, 134152192);
    update_voice_diagnostics(engine, voice_index);
    if (engine.spare_count == 512) {
        remove_spare_voice(engine, 0);
    }
    const int32_t pool_index = engine.spare_count;
    engine.voices[static_cast<size_t>(voice_index)] =
        engine.spare_voices[static_cast<size_t>(pool_index)];
    engine.spare_voices[static_cast<size_t>(pool_index)] = old_voice;
    ++engine.spare_count;
    deactivate_voice(engine, voice_index);
}

int select_steal_candidate(const VoiceParamEngine& engine, int limit) {
    if (limit < 1) {
        limit = 1;
    }
    if (limit > 512) {
        limit = 512;
    }
    int result = -1;
    uint32_t bit = 1;
    int group = 0;
    for (int i = 0; i < limit; ++i) {
        if (bit == 0) {
            ++group;
            bit = 1;
        }
        if ((bit & engine.active_mask[static_cast<size_t>(group)]) == 0) {
            bit <<= 1;
            continue;
        }
        bool select = true;
        if (result >= 0) {
            const int32_t cur_data = engine.group_data[static_cast<size_t>(2 * i)];
            const int32_t old_data = engine.group_data[static_cast<size_t>(2 * result)];
            if (cur_data >= old_data) {
                if (cur_data != old_data) {
                    select = false;
                } else {
                    VoiceParamState* cur = engine.voices[static_cast<size_t>(i)];
                    VoiceParamState* old = engine.voices[static_cast<size_t>(result)];
                    if (cur == nullptr || old == nullptr) {
                        select = false;
                    } else {
                        const int32_t v4 = I(cur, 272);
                        const int32_t old272 = I(old, 272);
                        if (v4 <= old272) {
                            if (v4 != old272) {
                                select = false;
                            } else {
                                const int32_t v6 = I(cur, 64);
                                const int32_t old64 = I(old, 64);
                                if (v4 != 0) {
                                    if (v6 >= old64) select = false;
                                } else if (v6 <= old64) {
                                    select = false;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (select) {
            result = i;
        }
        bit <<= 1;
    }
    return result;
}

int select_steal_candidate_reserved(
    const VoiceParamEngine& engine, int limit,
    const std::array<int8_t, 512>& voice_channel,
    const std::array<int, 16>& part_counts,
    const std::array<int, 16>& part_reserve,
    const std::array<uint8_t, 512>* low_priority) {
    if (limit < 1) limit = 1;
    if (limit > 512) limit = 512;
    auto better = [&](int candidate, int current) -> bool {
        if (current < 0) return true;
        const int32_t cur_data = engine.group_data[static_cast<size_t>(2 * candidate)];
        const int32_t old_data = engine.group_data[static_cast<size_t>(2 * current)];
        if (cur_data < old_data) return true;
        if (cur_data > old_data) return false;
        VoiceParamState* cur = engine.voices[static_cast<size_t>(candidate)];
        VoiceParamState* old = engine.voices[static_cast<size_t>(current)];
        if (cur == nullptr || old == nullptr) return false;
        const int32_t v4 = I(cur, 272);
        const int32_t old272 = I(old, 272);
        if (v4 < old272) return true;
        if (v4 > old272) return false;
        const int32_t v6 = I(cur, 64);
        const int32_t old64 = I(old, 64);
        if (v4 != 0) return v6 < old64;
        return v6 > old64;
    };
    // Released/one-shot-off/finished voices are consumable even when their
    // part is at its reservation floor; active held voices keep the floor.
    int low = -1;
    int preferred = -1;
    int fallback = -1;
    uint32_t bit = 1;
    int group = 0;
    for (int i = 0; i < limit; ++i) {
        if (bit == 0) {
            ++group;
            bit = 1;
        }
        if ((bit & engine.active_mask[static_cast<size_t>(group)]) == 0) {
            bit <<= 1;
            continue;
        }
        if (low_priority != nullptr && (*low_priority)[static_cast<size_t>(i)] != 0) {
            if (better(i, low)) low = i;
            bit <<= 1;
            continue;
        }
        const int ch = voice_channel[static_cast<size_t>(i)];
        const bool above_reserve =
            ch < 0 || ch >= 16 ||
            part_counts[static_cast<size_t>(ch)] > part_reserve[static_cast<size_t>(ch)];
        if (above_reserve) {
            if (better(i, preferred)) preferred = i;
        } else if (better(i, fallback)) {
            fallback = i;
        }
        bit <<= 1;
    }
    if (low >= 0) return low;
    return preferred >= 0 ? preferred : fallback;
}

int release_voice(VoiceParamEngine& engine, int value) {
    int result = 0;
    for (int i = 0; i < engine.spare_count; ++i) {
        VoiceParamState* v = engine.spare_voices[static_cast<size_t>(i)];
        if (v == nullptr) {
            continue;
        }
        int32_t v6;
        if ((v->bytes[25] & 2u) != 0) {
            v6 = I(v, 48) - 2 * I(v, 320);
        } else {
            v6 = I(v, 48) - I(v, 320);
        }
        if (v6 == value) {
            remove_spare_voice(engine, i);
            result = 1;
        }
    }
    return result;
}

int apply_voice_param(VoiceParamEngine& engine, uint32_t encoded, uint32_t value,
                      void (*voice_start)(VoiceParamEngine&, int)) {
    if (engine.tables == nullptr) {
        return 5;
    }
    const int32_t v5 = static_cast<uint16_t>(encoded) >> 12;
    const uint32_t v6 = encoded & 0xFFFF0FFFu;
    if (v6 == 0) {
        return 0;
    }
    if (v6 == 1) {
        if (v5 >= 0 && v5 < static_cast<int32_t>(engine.group_field.size())) {
            engine.group_field[static_cast<size_t>(v5)] = static_cast<int32_t>(value);
        }
        return 0;
    }
    if (v6 == 8) {
        const int32_t v37 = 32 * v5;
        int32_t v38 = v37;
        if (value != 0) {
            do {
                if ((value & 1u) != 0) {
                    if (v38 >= 0 && v38 < 512) {
                        engine.pending_frames[static_cast<size_t>(v38)] =
                            engine.pending_initial;
                        if (voice_start != nullptr) {
                            voice_start(engine, v38);
                        } else {
                            start_voice(engine, v38);
                        }
                    }
                }
                value >>= 1;
                ++v38;
            } while (value != 0);
        }
        return 0;
    }
    if (v6 == 0x80000000u) {
        return 0;  // Use apply_voice_param_bulk for the flat list form.
    }

    const int32_t v7 = static_cast<int32_t>((v6 >> 1) & 0x1Fu);
    const int32_t v8 = v7 + 32 * v5;
    if (v8 < 0 || v8 >= 512 || engine.voices[static_cast<size_t>(v8)] == nullptr) {
        return 0;
    }
    VoiceParamState* v9 = engine.voices[static_cast<size_t>(v8)];
    const uint32_t v10 = encoded & 0xFFFF0FC1u;

    if (v10 > 0x540u) {
        if (v10 > 0x600u) {
            const uint32_t v32 = v10 - 1600u;
            if (v32 != 0) {
                const uint32_t v33 = v32 - 64u;
                if (v33 != 0) {
                    const uint32_t v34 = v33 - 64u;
                    if (v34 != 0) {
                        if (v34 != 448u) {
                            return 0;
                        }
                        engine.group_data[static_cast<size_t>(2 * v8)] =
                            static_cast<int32_t>(value);
                    } else {
                        SI(v9, 324, static_cast<int32_t>(value));
                    }
                } else {
                    SI(v9, 340, static_cast<int32_t>(static_cast<uint16_t>(value)));
                    recalc_pitch(v9, engine.rate_hz);
                }
            } else {
                SI(v9, 328, static_cast<int32_t>(value));
            }
            return 0;
        }
        if (v10 == 1536u) {
            v9->bytes[25] &= static_cast<uint8_t>(~2u);
            if ((value & 0x80u) == 0) {
                SU(v9, 24, U(v9, 24) | 0x200u);
            }
            SI(v9, 52, static_cast<int32_t>((value & 0x3Fu) << 9));
            return 0;
        }
        const uint32_t v28 = v10 - 1345u;
        if (v28 == 0) {
            SI(v9, 108, 8 * static_cast<int32_t>(static_cast<uint8_t>(value)));
            return 0;
        }
        const uint32_t v29 = v28 - 63u;
        if (v29 == 0) {
            SI(v9, 112, 8 * static_cast<int32_t>(static_cast<uint8_t>(value)));
            return 0;
        }
        const uint32_t v30 = v29 - 1u;
        if (v30 == 0) {
            SI(v9, 116, 8 * static_cast<int32_t>(static_cast<uint8_t>(value)));
            return 0;
        }
        const uint32_t v31 = v30 - 63u;
        if (v31 != 0) {
            if (v31 != 1) return 0;
            SI(v9, 248, 8 * static_cast<int32_t>((value >> 2) & 0x3Cu));
            SI(v9, 252, 32 * static_cast<int32_t>(value & 0xFu));
        } else {
            SI(v9, 244, 8 * static_cast<int32_t>(static_cast<uint8_t>(value)));
        }
        update_voice_diagnostics(engine, v8);
        return 0;
    }

    if (v10 == 1344u) {
        SI(v9, 104, 8 * static_cast<int32_t>(static_cast<uint8_t>(value)));
        return 0;
    }
    if (v10 > 0x480u) {
        const uint32_t v19 = v10 - 1153u;
        if (v19 == 0) {
            SI(v9, 344, static_cast<int32_t>(static_cast<uint8_t>(value)));
            recalc_pitch(v9, engine.rate_hz);
            set_filter_enable(v9, 0);
            return 0;
        }
        const uint32_t v20 = v19 - 63u;
        if (v20 == 0) {
            SI(v9, 332, static_cast<int32_t>(static_cast<uint8_t>(value)));
            return 0;
        }
        const uint32_t v21 = v20 - 1u;
        if (v21 != 0) {
            const uint32_t v22 = v21 - 63u;
            if (v22 != 0) {
                if (v22 != 1) return 0;
                SI(v9, 280, static_cast<int32_t>(static_cast<uint8_t>(value)) << 19);
            } else {
                const uint32_t v40 = value & 0x7Fu;
                const uint32_t scale = engine.tables->table47cc0[v40];
                SI(v9, 292, engine.pitch_scale * static_cast<int32_t>(scale));
                if ((value & 0x80u) == 0 ||
                    ((1u << v7) & engine.active_mask[static_cast<size_t>(v5)]) == 0) {
                    return 0;
                }
                if ((value & 0x100u) != 0 || v40 >= 0x60u) {
                    steal_voice(engine, v8);
                    return 0;
                }
                const int32_t v24 = I(v9, 64);
                SU(v9, 24, U(v9, 24) | 0x20u);
                SI(v9, 276, v24);
                SI(v9, 288, 134152192);
            }
        } else {
            const int32_t v25 = I(v9, 332);
            SI(v9, 336, I(v9, 336) & ~0x3);
            const int32_t v26 = I(v9, 336);
            if ((v25 & 0x80) == 0) {
                const int32_t v27 = v25 & 0x7F;
                if (static_cast<uint8_t>(value) != 0) {
                    SI(v9, 288, engine.pitch_scale *
                                      static_cast<int32_t>(engine.tables->table47cc0[v27]));
                    SI(v9, 332, 0);
                    SI(v9, 276, static_cast<int32_t>(static_cast<uint8_t>(value)) << 19);
                } else {
                    SI(v9, 336, v26 | 2);
                    SI(v9, 288, engine.pitch_scale *
                                      static_cast<int32_t>(engine.tables->table47cc0[v27]));
                    SI(v9, 276, 0);
                    SI(v9, 332, 67043328);
                }
            } else {
                SI(v9, 336, v26 | 1);
                SI(v9, 288, engine.pitch_scale *
                                  static_cast<int32_t>(engine.tables->table47ec0[v25 & 0x7F]));
                SI(v9, 276, 0);
                SI(v9, 332, static_cast<int32_t>(static_cast<uint8_t>(value)) << 19);
            }
        }
        update_voice_diagnostics(engine, v8);
        return 0;
    }

    if (v10 == 1152u) {
        SI(v9, 300, engine.pitch_scale *
                        static_cast<int32_t>(engine.tables->table47d40[value & 0x3Fu]));
        if ((value & 0x40u) != 0) {
            SU(v9, 24, U(v9, 24) | 0x80u);
            SI(v9, 304, 0x480D0);
            SI(v9, 308, 0x480F0);
        } else {
            v9->bytes[24] &= static_cast<uint8_t>(~0x80u);
            SI(v9, 304, 0x480C0);
            SI(v9, 308, 0x480E0);
        }
        update_filter(v9);
        set_filter_enable(v9, 0);
        return 0;
    }
    const uint32_t v11 = v10 - 256u;
    if (v11 == 0) {
        SI(v9, 40, static_cast<int32_t>(value & 0x7FFFu));
        return 0;
    }
    const uint32_t v12 = v11 - 64u;
    if (v12 == 0) {
        SI(v9, 320, static_cast<int32_t>(value));
        return 0;
    }
    const uint32_t v13 = v12 - 704u;
    if (v13 == 0) {
        SI(v9, 72, static_cast<int32_t>(value & 0x7FFu));
        const int32_t v15 = static_cast<uint16_t>(value) >> 11;
        int32_t v16 = static_cast<int32_t>(value & 0x7FFu) + engine.pitch_bias;
        if (v16 > 2047) v16 = 2047;
        if (v16 >= 1920 && v15 < 4) v16 = 1920;
        SI(v9, 72, v16);
        if (v16 != 0) {
            SI(v9, 72, (v16 | 0x800) << 15);
        }
        if (engine.tables != nullptr &&
            v15 >= 0 && v15 < static_cast<int32_t>(engine.tables->table47bc0.size())) {
            SF(v9, 124, engine.tables->table47bc0[static_cast<size_t>(v15)]);
        }
        v9->bytes[25] &= static_cast<uint8_t>(~0x40u);
        if (v15 == 4) {
            SU(v9, 24, U(v9, 24) | 0x4000u);
        }
        return 0;
    }
    const uint32_t v14 = v13 - 64u;
    if (v14 == 0) {
        v9->bytes[25] &= static_cast<uint8_t>(~0x4u);
        if ((value & 0x80u) != 0) {
            SU(v9, 24, U(v9, 24) | 0x400u);
        }
        SI(v9, 260, engine.pitch_scale *
                        static_cast<int32_t>(engine.tables->table47cc0[value & 0x7Fu]));
        return 0;
    }
    if (v14 == 1) {
        SI(v9, 352, 4 * static_cast<int32_t>(value & 0xE0u));
        SI(v9, 348, 32 * static_cast<int32_t>(value & 0x1Fu));
        update_filter(v9);
        set_filter_enable(v9, 0);
    }
    return 0;
}

int apply_voice_param_bulk(VoiceParamEngine& engine, const uint32_t* pairs,
                           size_t count,
                           void (*voice_start)(VoiceParamEngine&, int)) {
    if (pairs == nullptr) {
        return 0;
    }
    for (size_t i = 0; i < count; ++i) {
        const int rc = apply_voice_param(engine, pairs[2 * i], pairs[2 * i + 1],
                                         voice_start);
        if (rc != 0) {
            return rc;
        }
    }
    return 0;
}

}  // namespace sxg
