#include "sxg_engine.hpp"

#include "sxg_pitch_table.hpp"

#include <cmath>
#include <cstring>

namespace sxg {

namespace {
constexpr uint32_t kTable480D0[4] = {0, 0, 0x07FFFFFFu, 0x07FFFFFFu};
constexpr uint32_t kTable480F0[4] = {0, 0x03FFFFFFu, 0xFBFFFFFFu, 0xF8000000u};

void put_u32(VoiceParamState& v, int off, uint32_t value) {
    std::memcpy(v.bytes.data() + off, &value, sizeof(value));
}
uint32_t get_u32(const VoiceParamState& v, int off) {
    uint32_t value;
    std::memcpy(&value, v.bytes.data() + off, sizeof(value));
    return value;
}

uint16_t pitch_word_from_cents(int cents) {
    int octave;
    int index;
    if (cents < 0) {
        octave = cents / 1200;
        index = (-cents) % 1200;
    } else {
        octave = cents / 1200 + 1;
        index = 1200 - (cents % 1200);
    }
    uint16_t frac = pitch_table::kPitchFraction[index];
    if (octave >= -8) {
        if (octave > 7) {
            octave = 7;
        }
        return static_cast<uint16_t>((frac & 0x0FFFu) |
                                     ((octave & 0x0F) << 12));
    }
    while (octave != -8) {
        ++octave;
        frac = static_cast<uint16_t>(static_cast<int16_t>(frac) / 2);
    }
    return static_cast<uint16_t>((frac & 0x0FFFu) | (0x8u << 12));
}

uint32_t pitch_rate_from_word(uint16_t word, int rate_hz) {
    const uint32_t low = word & 0x0FFFu;
    const int octave = (word >> 12) & 0x0Fu;
    // The original engine's internal pitch divisor is 33075 for the 44.1 kHz
    // output path (the later resampler expands back to 44.1 kHz).
    const int divisor = rate_hz == 44100 ? 33075 : rate_hz;
    int64_t rate = static_cast<int64_t>(705600) * low / divisor;
    if (octave != 0) {
        if (octave >= 8) {
            rate >>= (16 - octave);
        } else {
            rate <<= octave;
        }
    }
    return static_cast<uint32_t>(rate);
}
void init_note_template(VoiceParamState& v) {
    v.bytes.fill(0);
    const struct { int off; uint32_t value; } fields[] = {
        {24, 0xC00C00C2u}, {60, 0x000073B0u}, {64, 0x03FF0000u},
        {68, 0x07C00000u}, {72, 0x07C00000u}, {76, 0x00000120u},
        {80, 0x00000040u}, {84, 0x00000040u}, {104, 0x000000D8u},
        {112, 0x000007F8u}, {116, 0x000007F8u}, {120, 0x000007FFu},
        {124, 0x3FB00000u}, {244, 0x00000120u}, {248, 0x00000040u},
        {252, 0x00000040u}, {256, 0x00800000u}, {260, 0x0F800000u},
        {268, 0x0F800000u}, {280, 0x00700000u}, {284, 0x07FF0000u},
        {288, 0x0F800000u}, {292, 0x0001C000u}, {296, 0x1742E800u},
        {300, 0x003C0000u}, {304, 0x000480D0u}, {308, 0x000480F0u},
        {332, 0x03FF0000u}, {336, 0x00000002u}, {340, 0x0000F73Bu},
    };
    for (const auto& f : fields) {
        put_u32(v, f.off, f.value);
    }
}
}  // namespace

void NativeEngine::configure(const ParamTables& param_tables,
                             const StaticTables& render_tables,
                             const std::vector<uint8_t>& wave,
                             const Metadata* metadata) {
    metadata_ = metadata;
    params_ = VoiceParamEngine{};
    params_.tables = &param_tables;
    params_.rate_hz = 22050;
    params_.pitch_scale = 256;
    params_.pitch_bias = 256;
    params_.pending_initial = 128;
    params_.flags_6E0F0 = 0x40000000;
    params_.group_data.fill(0);
    params_.pending_frames.fill(0);
    params_.diagnostics.fill(0);
    for (int i = 0; i < 512; ++i) {
        params_.voices[static_cast<size_t>(i)] = &primary_[static_cast<size_t>(i)];
        params_.spare_voices[static_cast<size_t>(i)] = &spare_[static_cast<size_t>(i)];
    }
    voice_note_.fill(-1);
    voice_channel_.fill(-1);
    reset_all_voices(params_);

    render_tables_.phase_table = render_tables.phase_table.data();
    render_tables_.decay_table = render_tables.decay_table.data();
    render_tables_.gain_table = render_tables.gain_table.data();
    render_tables_.table304 = kTable480D0;
    render_tables_.table308 = kTable480F0;
    env_.wave = wave.empty() ? nullptr : wave.data();
    env_.wave_size = wave.size();
    env_.tables = &render_tables_;
    env_.output = nullptr;

    reverb_buffer_.assign(0x8000, 0.0f);
    reverb_ = ReverbState{};
    reverb_.buffer = reverb_buffer_.data();

    effects_ = EffectConfig{};
    effects_.kernel_slice1 = &render_reverb_kernel;
    effects_.kernel_context = &reverb_;
    effect_state_ = dsp::EffectState{};
    ring_.assign(4 * 2048, 0.0f);
    temp_.clear();
    for (auto& slice : ring_states_) {
        slice[0] = 0.0f;
        slice[1] = 0.0f;
    }
    out_state_[0] = 0.0f;
    out_state_[1] = 0.0f;
}

void NativeEngine::reset_voices() {
    reset_all_voices(params_);
    voice_note_.fill(-1);
    voice_channel_.fill(-1);
}

void NativeEngine::set_sample_rate(int rate_hz) {
    if (rate_hz > 0) {
        params_.rate_hz = rate_hz;
    }
}

void NativeEngine::all_notes_off() {
    reset_voices();
}

bool NativeEngine::note_on(int channel, int note, int velocity,
                           int bank_msb, int bank_lsb, int program) {
    if (velocity <= 0) {
        note_off(channel, note);
        return false;
    }
    if (metadata_ == nullptr || params_.tables == nullptr) {
        return false;
    }
    PreVoiceInfo info{};
    const uint8_t* pre = find_prevoice(*metadata_, 1,
                                       static_cast<uint8_t>(bank_msb),
                                       static_cast<uint8_t>(bank_lsb),
                                       static_cast<uint8_t>(program), &info);
    if (pre == nullptr) {
        pre = find_prevoice(*metadata_, 1, 0, 0,
                            static_cast<uint8_t>(program), &info);
    }
    if (pre == nullptr) {
        return false;
    }
    const uint8_t* elem = nullptr;
    for (int i = 0; i < info.element_count; ++i) {
        const uint8_t* e = prevoice_element(info, i);
        if (e == nullptr) {
            continue;
        }
        if (i == 0 || (note >= e[1] && note <= e[2] &&
                       velocity >= e[3] && velocity <= e[4])) {
            elem = e;
            if (i != 0) {
                break;
            }
        }
    }
    const SampleRecord* rec = find_sample_record(*metadata_, elem,
                                                 static_cast<uint8_t>(note));
    if (rec == nullptr) {
        return false;
    }

    int voice_index = -1;
    for (int i = 0; i < 512; ++i) {
        const uint32_t mask = params_.active_mask[static_cast<size_t>(i >> 5)];
        if ((mask & (1u << (i & 31))) == 0) {
            voice_index = i;
            break;
        }
    }
    if (voice_index < 0) {
        voice_index = select_steal_candidate(params_);
        if (voice_index < 0) {
            voice_index = 0;
        } else {
            steal_voice(params_, voice_index);
            voice_note_[static_cast<size_t>(voice_index)] = -1;
            voice_channel_[static_cast<size_t>(voice_index)] = -1;
        }
    }
    VoiceParamState* voice = params_.voices[static_cast<size_t>(voice_index)];
    if (voice == nullptr) {
        return false;
    }
    init_note_template(*voice);
    if (elem != nullptr) {
        const uint32_t pitch_term =
            static_cast<uint32_t>(elem[76]) |
            (static_cast<uint32_t>(elem[75]) << 7);
        const uint32_t a = rec->a_before;
        put_u32(*voice, 320, a > pitch_term ? a - pitch_term : 0);
        put_u32(*voice, 324, rec->b_after);
        put_u32(*voice, 328, rec->anchor);
    }
    uint32_t flags = get_u32(*voice, 24);
    voice->bytes[25] &= static_cast<uint8_t>(~2u);
    if (rec->is_8bit()) {
        flags &= ~0x200u;
    } else {
        flags |= 0x200u;
    }
    put_u32(*voice, 24, flags);
    put_u32(*voice, 52, static_cast<uint32_t>(rec->flags12 & 0x3Fu) << 9);
    const int element_tune = elem != nullptr
        ? static_cast<int>(elem[14]) - 64
        : 0;
    const int pitch_cents =
        100 * (note - static_cast<int>(rec->base_key_candidate)) +
        static_cast<int>(static_cast<int8_t>(rec->tone_candidate)) +
        element_tune;
    const uint16_t pitch_word = pitch_word_from_cents(pitch_cents);
    put_u32(*voice, 340, pitch_word);
    put_u32(*voice, 60, pitch_rate_from_word(pitch_word, params_.rate_hz));
    params_.pending_frames[static_cast<size_t>(voice_index)] = params_.pending_initial;
    start_voice(params_, voice_index);
    voice_note_[static_cast<size_t>(voice_index)] = static_cast<int16_t>(note);
    voice_channel_[static_cast<size_t>(voice_index)] = static_cast<int8_t>(channel);
    return true;
}

void NativeEngine::note_off(int channel, int note) {
    for (int i = 0; i < 512; ++i) {
        if (voice_note_[static_cast<size_t>(i)] == note &&
            voice_channel_[static_cast<size_t>(i)] == channel) {
            deactivate_voice(params_, i);
            voice_note_[static_cast<size_t>(i)] = -1;
            voice_channel_[static_cast<size_t>(i)] = -1;
        }
    }
}

bool NativeEngine::render_block(int frames, int16_t* pcm, int ratio,
                                int master_l, int master_r) {
    if (frames <= 0 || pcm == nullptr) {
        return true;
    }
    if (temp_.size() < static_cast<size_t>(frames) * 2) {
        temp_.resize(static_cast<size_t>(frames) * 2);
    }
    return render_engine_block(params_, env_, frames, ring_.data(), ring_states_,
                               out_state_, temp_.data(), pcm, ratio, master_l,
                               master_r, &effects_, &effect_state_);
}

}  // namespace sxg
