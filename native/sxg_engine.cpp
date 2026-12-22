#include "sxg_engine.hpp"

#include "sxg_pitch_table.hpp"

#include <cmath>
#include <cstring>

namespace sxg {

namespace {
// Original CC91 send-level table (byte_4F418). The voice field at +104 is
// this byte scaled by 8.
constexpr uint8_t kSendLevel[128] = {
    255, 112, 96, 87, 80, 75, 71, 67, 64, 61, 59, 57, 55, 53, 51, 49,
    48, 47, 45, 44, 43, 42, 41, 40, 39, 38, 37, 36, 35, 34, 33, 33,
    32, 31, 31, 30, 29, 29, 28, 27, 27, 26, 26, 25, 25, 24, 24, 23,
    23, 22, 22, 21, 21, 20, 20, 19, 19, 19, 18, 18, 17, 17, 17, 16,
    16, 16, 15, 15, 14, 14, 14, 13, 13, 13, 13, 12, 12, 12, 11, 11,
    11, 10, 10, 10, 10, 9, 9, 9, 8, 8, 8, 8, 7, 7, 7, 7,
    6, 6, 6, 6, 6, 5, 5, 5, 5, 4, 4, 4, 4, 4, 3, 3,
    3, 3, 3, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 0, 0, 0,
};

// XG drum-channel program change selects a 256-byte kit block in metadata
// section 4. This is the original program-to-block mapping.
constexpr uint8_t kDrumKitBlock[128] = {
    11, 12, 12, 12, 12, 12, 12, 12, 13, 13, 13, 13, 13, 13, 13, 13,
    14, 14, 14, 14, 14, 14, 14, 14, 15, 16, 16, 16, 16, 16, 16, 16,
    17, 17, 17, 17, 17, 17, 17, 17, 18, 18, 18, 18, 18, 18, 18, 18,
    19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19,
    19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19,
    19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19,
    19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19,
    19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19,
};
// dword_47CC0 (envelope rate table from sxgxgwdm.sys .rdata).
constexpr uint32_t kEnvRateTable[128] = {
    16u, 18u, 20u, 22u, 24u, 26u, 28u, 30u,
    32u, 36u, 40u, 44u, 48u, 52u, 56u, 60u,
    64u, 72u, 80u, 88u, 96u, 104u, 112u, 120u,
    128u, 144u, 160u, 176u, 192u, 208u, 224u, 240u,
    256u, 288u, 320u, 352u, 384u, 416u, 448u, 480u,
    512u, 576u, 640u, 704u, 768u, 832u, 896u, 960u,
    1024u, 1152u, 1280u, 1408u, 1536u, 1664u, 1792u, 1920u,
    2048u, 2304u, 2560u, 2816u, 3072u, 3328u, 3584u, 3840u,
    4096u, 4608u, 5120u, 5632u, 6144u, 6656u, 7168u, 7680u,
    8192u, 9216u, 10240u, 11264u, 12288u, 13312u, 14336u, 15360u,
    16384u, 18432u, 20480u, 22528u, 24576u, 26624u, 28672u, 30720u,
    32768u, 40960u, 49152u, 57344u, 65536u, 73728u, 81920u, 90112u,
    98304u, 114688u, 131072u, 147456u, 163840u, 180224u, 196608u, 212992u,
    229376u, 262144u, 294912u, 327680u, 360448u, 393216u, 425984u, 458752u,
    491520u, 557056u, 622592u, 688128u, 753664u, 819200u, 884736u, 950272u,
    1015808u, 1015808u, 1015808u, 1015808u, 1015808u, 1015808u, 1015808u, 1015808u,
};

// byte_511E0 (CC72 release-time curve from sxgxgwdm.sys .rdata).
constexpr uint8_t kReleaseCurve[96] = {
    46, 46, 45, 44, 44, 43, 42, 41, 41, 41, 40, 39, 38, 37, 36, 35,
    34, 34, 33, 33, 33, 32, 32, 31, 31, 30, 30, 29, 29, 28, 28, 27,
    27, 26, 26, 25, 25, 25, 24, 24, 23, 23, 22, 22, 21, 21, 20, 20,
    20, 19, 18, 18, 17, 17, 17, 16, 16, 15, 14, 14, 14, 13, 13, 12,
    12, 11, 11, 10, 10, 9, 9, 9, 8, 8, 7, 7, 6, 6, 5, 5,
    4, 4, 3, 3, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
};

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
    // Native rendering runs the voice at the output rate directly (the
    // original driver used an internal 33075 Hz path plus an upsample at
    // 44.1 kHz). Use the output rate so pitch matches the original output.
    const int divisor = rate_hz > 0 ? rate_hz : 22050;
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
uint32_t envelope_rate_scale(int rate_hz);

void init_note_template(VoiceParamState& v, uint32_t rate_scale,
                        const uint8_t* elem, int note) {
    v.bytes.fill(0);
    const struct { int off; uint32_t value; } fields[] = {
        {24, 0xC00C00C2u}, {60, 0x000073B0u}, {64, 0x03FF0000u},
        {68, 0x07C00000u}, {72, 0x07C00000u}, {76, 0x00000120u},
        {80, 0x00000040u}, {84, 0x00000040u}, {104, 0x000000D8u},
        {112, 0x000007F8u}, {116, 0x000007F8u}, {120, 0x000007FFu},
        {124, 0x3FB00000u}, {244, 0x00000120u}, {248, 0x00000040u},
        {252, 0x00000040u}, {256, 32768u * rate_scale},
        {260, kEnvRateTable[121] * rate_scale},
        {268, kEnvRateTable[121] * rate_scale},
        {280, 0x00700000u}, {284, 0x07FF0000u},
        {288, kEnvRateTable[121] * rate_scale},
        {292, 448u * rate_scale}, {296, 0x1742E800u},
        {300, 15360u * rate_scale}, {304, 0x000480D0u},
        {308, 0x000480F0u}, {332, 0x03FF0000u},
        {336, 0x00000002u}, {340, 0x0000F73Bu},
    };
    for (const auto& f : fields) {
        put_u32(v, f.off, f.value);
    }
    if (elem != nullptr) {
        // sub_353F7/sub_3C239: initial release/filter envelope parameters
        // from the selected prevoice element. sound[106] is the sample
        // record's pitch-dependent offset.
        const int sound106 =
            (16 * (static_cast<int>(elem[66]) - 64) *
             (note - static_cast<int>(elem[67]))) /
            256;
        const uint8_t f45c9 =
            static_cast<uint8_t>(-2 * (static_cast<int>(elem[73]) + 1));
        put_u32(v, 280, static_cast<uint32_t>(f45c9) << 19);
        int level = sound106 + static_cast<int>(elem[70]);
        if (level <= 0) {
            level = 1;
        } else if (level > 63) {
            level = 63;
        }
        const uint32_t release_index = static_cast<uint32_t>(2 * level);
        put_u32(v, 292, kEnvRateTable[release_index & 127u] * rate_scale);
    }
}

bool in_section(const Metadata& meta, size_t section, size_t offset,
                size_t need) {
    if (section >= meta.section_offsets.size()) {
        return false;
    }
    const size_t size = meta.section_sizes[section];
    return offset <= size && need <= size - offset &&
           meta.section_offsets[section] + offset + need <= meta.bytes.size();
}

// Dynamic drum note lookup (sub_39EDF/sub_3A916/sub_3BBE6).
// Section 4 contains 256-byte kit blocks; each word selects a descriptor in
// section 5. Descriptor bytes 19..27 hold the sample bounds/flags, while
// bytes 1/18/29 feed the pitch calculation.
bool drum_lookup(const Metadata& meta, int program, int note,
                 SampleRecord& rec, int& pitch_cents, int& release_base) {
    if (program < 0 || program >= 128 || note < 13 || note > 91) {
        return false;
    }
    const size_t block_index = kDrumKitBlock[program];
    const size_t block_offset = block_index * 256;
    if (!in_section(meta, 4, block_offset, 256)) {
        return false;
    }
    const uint8_t* block =
        meta.bytes.data() + meta.section_offsets[4] + block_offset;
    const uint16_t desc_offset =
        static_cast<uint16_t>(block[2 * note]) |
        (static_cast<uint16_t>(block[2 * note + 1]) << 8);
    if (desc_offset == 0xFFFFu) {
        return false;
    }
    if (!in_section(meta, 5, desc_offset, 32)) {
        return false;
    }
    const uint8_t* d =
        meta.bytes.data() + meta.section_offsets[5] + desc_offset;

    rec = SampleRecord{};
    rec.a_before = (static_cast<uint32_t>(d[19]) << 8) | d[20];
    rec.b_after = (static_cast<uint32_t>(d[21]) << 16) |
                  (static_cast<uint32_t>(d[22]) << 8) | d[23];
    rec.anchor = (static_cast<uint32_t>(d[24]) << 16) |
                 (static_cast<uint32_t>(d[25]) << 8) | d[26];
    rec.flags12 = d[27];
    rec.byte13 = d[28];
    rec.key_low = static_cast<uint8_t>(note);
    rec.key_high = static_cast<uint8_t>(note);
    rec.base_key_candidate = d[1];
    rec.tone_candidate = d[2];
    release_base = d[14];

    const int8_t tuning = static_cast<int8_t>(d[29]);
    const int8_t pitch_byte = static_cast<int8_t>(d[1] - 64);
    // The generated per-key table always contributes p28[0] = p28[1] = 64.
    const int v6 = static_cast<int>(tuning) + 64 - static_cast<int>(d[18]);
    pitch_cents = 100 * v6 + static_cast<int>(pitch_byte);
    return true;
}

uint32_t envelope_rate_scale(int rate_hz) {
    // dword_6E0DC after command 5 configuration in the original engine.
    if (rate_hz == 44100) {
        return 170u;
    }
    if (rate_hz == 11025) {
        return 512u;
    }
    return 256u;
}

// sub_3C2CC: convert element release byte + part CC72 into the 0..126
// release parameter used by command-12 parameter 1280.
int melodic_release_index(uint8_t element72, int sound106, int release_time) {
    const int delta = release_time - 64;
    int value;
    if (delta > 0) {
        const int curve_index = 1 + delta;  // sound[109] default = 1
        value = kReleaseCurve[curve_index < 0 ? 0 : (curve_index >= 96 ? 95 : curve_index)];
        if (value >= element72) {
            value = element72;
        }
    } else {
        value = element72;
        if (element72 <= 0x37u) {
            value = element72 - (delta >> 1);
            if (value > 55) {
                value = 55;
            }
        }
    }
    int level = sound106 + value;
    if (level <= 0) {
        level = 1;
    } else if (level > 63) {
        level = 63;
    }
    return 2 * level;
}

void apply_release(VoiceParamState& voice, uint32_t step) {
    const uint32_t current = get_u32(voice, 64);
    // Command-12 parameter 1280/1281 release transition (sub_16DE4):
    // flags |= 0x20, release target 0x07f80000, sustain target 0x07ff0000,
    // and the rate from dword_47CC0 * dword_6E0DC.
    put_u32(voice, 24, get_u32(voice, 24) | 0x20u);
    put_u32(voice, 264, 0x07F80000u);
    put_u32(voice, 268, step);
    put_u32(voice, 276, current);
    put_u32(voice, 280, 0x07F80000u);
    put_u32(voice, 284, 0x07FF0000u);
    put_u32(voice, 288, 0x07FF0000u);
    put_u32(voice, 292, step);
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
    reset_controllers();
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
    init_default_reverb_state(reverb_);
    reverb_.buffer = reverb_buffer_.data();

    // Original all-effects-on configuration (CBBA4=0x386). Slice 1 is the
    // reverb send path; slices 2/3 are bypassed by the ported driver mask.
    effects_ = EffectConfig{};
    effects_.disable_mask = 0x386u;
    effects_.dry_l = -1.0f;
    effects_.dry_r = -1.0f;
    effects_.slice1_gain = -0.03125f;
    effects_.slice2_l = -0.03125f;
    effects_.slice2_r = -0.03125f;
    effects_.slice3_l = -0.03125f;
    effects_.slice3_r = -0.03125f;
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

void NativeEngine::reset_controllers() {
    release_time_.fill(64);
    reverb_send_.fill(40);
    volume_.fill(100);
    pan_.fill(64);
}

void NativeEngine::control_change(int channel, int cc, int value) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    const uint8_t v = static_cast<uint8_t>(value < 0 ? 0 : (value > 127 ? 127 : value));
    if (cc == 7) {
        volume_[static_cast<size_t>(channel)] = v;
    } else if (cc == 10) {
        pan_[static_cast<size_t>(channel)] = v;
    } else if (cc == 72) {
        release_time_[static_cast<size_t>(channel)] = v;
    } else if (cc == 91) {
        reverb_send_[static_cast<size_t>(channel)] = v;
        for (int i = 0; i < 512; ++i) {
            if (voice_channel_[static_cast<size_t>(i)] == channel) {
                VoiceParamState* voice = params_.voices[static_cast<size_t>(i)];
                if (voice != nullptr) {
                    put_u32(*voice, 104, static_cast<uint32_t>(kSendLevel[v]) * 8u);
                }
            }
        }
    }
}

int NativeEngine::release_time(int channel) const {
    if (channel < 0 || channel >= 16) {
        return 64;
    }
    return release_time_[static_cast<size_t>(channel)];
}

int NativeEngine::reverb_send(int channel) const {
    if (channel < 0 || channel >= 16) {
        return 40;
    }
    return reverb_send_[static_cast<size_t>(channel)];
}

bool NativeEngine::note_on(int channel, int note, int velocity,
                           int bank_msb, int bank_lsb, int program) {
    if (velocity <= 0) {
        note_off(channel, note);
        return false;
    }
    if (metadata_ == nullptr || params_.tables == nullptr ||
        channel < 0 || channel >= 16) {
        return false;
    }
    const bool is_drum = (channel == 9);
    const uint8_t* elem = nullptr;
    SampleRecord drum_record{};
    int drum_pitch_cents = 0;
    int drum_release_base = 0;
    const SampleRecord* rec = nullptr;
    if (is_drum) {
        if (!drum_lookup(*metadata_, program, note, drum_record,
                         drum_pitch_cents, drum_release_base)) {
            return false;
        }
        rec = &drum_record;
    } else {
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
        rec = find_sample_record(*metadata_, elem,
                                 static_cast<uint8_t>(note));
        if (rec == nullptr) {
            return false;
        }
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
    init_note_template(*voice, envelope_rate_scale(params_.rate_hz), elem, note);
    {
        uint32_t a = rec->a_before;
        if (elem != nullptr) {
            const uint32_t pitch_term =
                static_cast<uint32_t>(elem[76]) |
                (static_cast<uint32_t>(elem[75]) << 7);
            a = a > pitch_term ? a - pitch_term : 0;
        }
        put_u32(*voice, 320, a);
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
        is_drum
            ? drum_pitch_cents
            : 100 * (note - static_cast<int>(rec->base_key_candidate)) +
                  static_cast<int>(static_cast<int8_t>(rec->tone_candidate)) +
                  element_tune;
    const uint8_t send = reverb_send_[static_cast<size_t>(channel)];
    put_u32(*voice, 104, static_cast<uint32_t>(kSendLevel[send]) * 8u);
    const uint16_t pitch_word = pitch_word_from_cents(pitch_cents);
    put_u32(*voice, 340, pitch_word);
    put_u32(*voice, 60, pitch_rate_from_word(pitch_word, params_.rate_hz));
    params_.pending_frames[static_cast<size_t>(voice_index)] = params_.pending_initial;
    start_voice(params_, voice_index);
    voice_release_base_[static_cast<size_t>(voice_index)] =
        is_drum ? static_cast<uint8_t>(drum_release_base)
                : (elem != nullptr ? elem[72] : 0);
    if (is_drum) {
        voice_sound106_[static_cast<size_t>(voice_index)] = 0;
        voice_drum_[static_cast<size_t>(voice_index)] = 1;
    } else {
        int sound106 = 0;
        if (elem != nullptr) {
            sound106 = (16 * (static_cast<int>(elem[66]) - 64) *
                        (note - static_cast<int>(elem[67]))) /
                       256;
        }
        voice_sound106_[static_cast<size_t>(voice_index)] =
            static_cast<int8_t>(sound106);
        voice_drum_[static_cast<size_t>(voice_index)] = 0;
    }
    voice_note_[static_cast<size_t>(voice_index)] = static_cast<int16_t>(note);
    voice_channel_[static_cast<size_t>(voice_index)] = static_cast<int8_t>(channel);
    return true;
}

void NativeEngine::note_off(int channel, int note) {
    if (channel < 0 || channel >= 16) {
        return;
    }
    const uint8_t release = release_time_[static_cast<size_t>(channel)];
    for (int i = 0; i < 512; ++i) {
        if (voice_note_[static_cast<size_t>(i)] == note &&
            voice_channel_[static_cast<size_t>(i)] == channel) {
            if (release == 0) {
                deactivate_voice(params_, i);
            } else if (params_.voices[static_cast<size_t>(i)] != nullptr) {
                const uint32_t scale = envelope_rate_scale(params_.rate_hz);
                const int base = voice_release_base_[static_cast<size_t>(i)];
                const int index = voice_drum_[static_cast<size_t>(i)] != 0
                    ? base
                    : melodic_release_index(
                          static_cast<uint8_t>(base),
                          voice_sound106_[static_cast<size_t>(i)],
                          release);
                const uint32_t step =
                    scale * kEnvRateTable[static_cast<uint32_t>(index) & 127u];
                apply_release(*params_.voices[static_cast<size_t>(i)], step);
            }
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
