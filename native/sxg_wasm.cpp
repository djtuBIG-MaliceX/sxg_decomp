// Memory-only browser/WASM frontend for the portable native engines.
//
// The module exports a C ABI that accepts metadata, wave-bank and SMF bytes
// from JavaScript linear memory and renders interleaved stereo int16 PCM
// without using a filesystem, audio device, or MIDI backend.  Both the
// S-YXG50 AWM2 engine and the SGP2 (S-YXG2006LE) engine are supported.

#include "sxg_embedded_tables.hpp"
#include "sxg_engine.hpp"
#include "sxg_rom.hpp"
#include "sxg_sgp2_engine.hpp"
#include "sxg_smf.hpp"
#include "sxg_sysex.hpp"
#include "sxg_tables.hpp"
#include "sxg_wave_bank.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

namespace {

struct WasmHandle {
    int rate = 44100;
    int polyphony = 512;
    bool is_sgp2 = false;
    std::unique_ptr<sxg::Metadata> native_meta;
    std::unique_ptr<sxg::bank::WaveBank> native_bank;
    std::unique_ptr<sxg::ParamTables> params;
    std::unique_ptr<sxg::StaticTables> statics;
    std::unique_ptr<sxg::Sgp2Engine> sgp2;
};

std::string g_last_error;

struct PlaybackState {
    int bank_msb[16]{};
    int bank_lsb[16]{};
    int program[16]{};

    PlaybackState() { bank_msb[9] = 0x7F; }
};

void reset_playback_state(PlaybackState& st) {
    for (int i = 0; i < 16; ++i) {
        st.bank_msb[i] = 0;
        st.bank_lsb[i] = 0;
        st.program[i] = 0;
    }
    st.bank_msb[9] = 0x7F;
}

struct EngineRouter {
    bool is_sgp2 = false;
    sxg::NativeEngine* native = nullptr;
    sxg::Sgp2Engine* sgp2 = nullptr;

    void active_sensing() {
        if (is_sgp2) sgp2->active_sensing();
        else native->active_sensing();
    }
    void sysex(const std::vector<uint8_t>& bytes) {
        if (is_sgp2) sgp2->sysex(bytes);
        else native->sysex(bytes);
    }
    bool note_on(int ch, int note, int vel, int msb, int lsb, int prog) {
        return is_sgp2 ? sgp2->note_on(ch, note, vel, msb, lsb, prog)
                       : native->note_on(ch, note, vel, msb, lsb, prog);
    }
    void note_off(int ch, int note) {
        if (is_sgp2) sgp2->note_off(ch, note);
        else native->note_off(ch, note);
    }
    void program_change(int ch, int program) {
        if (is_sgp2) sgp2->program_change(ch, program);
        else native->program_change(ch, program);
    }
    void control_change(int ch, int cc, int value) {
        if (is_sgp2) sgp2->control_change(ch, cc, value);
        else native->control_change(ch, cc, value);
    }
    void pitch_bend(int ch, int lsb, int msb) {
        if (is_sgp2) sgp2->pitch_bend(ch, lsb, msb);
        else native->pitch_bend(ch, lsb, msb);
    }
    void poly_aftertouch(int ch, int note, int value) {
        if (is_sgp2) sgp2->poly_aftertouch(ch, note, value);
        else native->poly_aftertouch(ch, note, value);
    }
    void channel_pressure(int ch, int value) {
        if (is_sgp2) sgp2->channel_pressure(ch, value);
        else native->channel_pressure(ch, value);
    }
    bool render_block(int frames, int16_t* pcm) {
        if (is_sgp2) return sgp2->render_block(frames, pcm, 4);
        return native->render_block(frames, pcm, 4);
    }
};

void dispatch_base_short(EngineRouter& engine, PlaybackState& st,
                         uint8_t status, uint8_t d1, uint8_t d2) {
    if (status < 0x80 || status >= 0xF0) return;
    const int ch = status & 0x0F;
    const uint8_t op = status & 0xF0u;
    if (op == 0x90) {
        if (d2 == 0) engine.note_off(ch, d1);
        else engine.note_on(ch, d1, d2, st.bank_msb[ch], st.bank_lsb[ch],
                            st.program[ch]);
    } else if (op == 0x80) {
        engine.note_off(ch, d1);
    } else if (op == 0xC0) {
        st.program[ch] = d1 & 0x7F;
        engine.program_change(ch, d1);
    } else if (op == 0xB0) {
        engine.control_change(ch, d1, d2);
        if (d1 == 0) st.bank_msb[ch] = d2 & 0x7F;
        else if (d1 == 32) st.bank_lsb[ch] = d2 & 0x7F;
    } else if (op == 0xA0) {
        engine.poly_aftertouch(ch, d1, d2);
    } else if (op == 0xD0) {
        engine.channel_pressure(ch, d1);
    } else if (op == 0xE0) {
        engine.pitch_bend(ch, d1, d2);
    }
}

void dispatch_midi_message(EngineRouter& engine, PlaybackState& st,
                           const std::vector<uint8_t>& data) {
    if (data.empty()) return;
    if (data[0] == 0xFE) {
        engine.active_sensing();
        return;
    }
    if (data[0] == 0xF0 || data[0] == 0xF7) {
        const auto info = sxg::classify_sysex(data);
        engine.sysex(data);
        if (sxg::is_reset_sysex(info)) {
            reset_playback_state(st);
            if (info.kind == sxg::SysExKind::Gm2Reset) {
                for (auto& x : st.bank_msb) x = 121;
                st.bank_msb[9] = 120;
            } else if (info.kind == sxg::SysExKind::GsReset ||
                       info.kind == sxg::SysExKind::Tg300bOn) {
                st.bank_msb[9] = engine.is_sgp2 ? 120 : 0x7F;
            }
        }
        return;
    }
    const uint8_t d1 = data.size() >= 2 ? data[1] : 0;
    const uint8_t d2 = data.size() >= 3 ? data[2] : 0;
    dispatch_base_short(engine, st, data[0], d1, d2);
}

bool valid_rate(int rate) {
    return rate == 11025 || rate == 22050 || rate == 44100 ||
           rate == 48000 || rate == 88200 || rate == 96000;
}

}  // namespace

extern "C" {

const char* sxg_wasm_last_error() {
    return g_last_error.c_str();
}

int sxg_wasm_is_sgp2(void* handle) {
    return handle != nullptr && static_cast<WasmHandle*>(handle)->is_sgp2 ? 1 : 0;
}

void* sxg_wasm_create(const uint8_t* meta, int meta_len,
                      const uint8_t* wave, int wave_len,
                      int rate, int polyphony) {
    g_last_error.clear();
    if (meta == nullptr || wave == nullptr || meta_len <= 0 ||
        wave_len <= 0 || !valid_rate(rate) || polyphony <= 0) {
        g_last_error = "invalid metadata, wave bank, sample rate, or polyphony";
        return nullptr;
    }
    try {
        auto h = std::make_unique<WasmHandle>();
        h->rate = rate;
        h->polyphony = std::clamp(polyphony, 1, 512);
        std::vector<uint8_t> meta_bytes(meta, meta + meta_len);
        std::vector<uint8_t> wave_bytes(wave, wave + wave_len);
        if (sxg::sgp2::is_metadata(meta_bytes)) {
            h->is_sgp2 = true;
            const auto sgp2_meta = sxg::sgp2::Metadata::parse(meta_bytes);
            auto bank = sxg::bank::WaveBank::from_sgp2(sgp2_meta, wave_bytes);
            h->sgp2 = std::make_unique<sxg::Sgp2Engine>();
            h->sgp2->configure(sgp2_meta, std::move(bank), rate,
                               std::clamp(polyphony, 32, 64));
            if (!h->sgp2->ready()) {
                g_last_error = "SGP2 wave bank does not cover metadata samples";
                return nullptr;
            }
        } else {
            h->native_meta = std::make_unique<sxg::Metadata>(
                sxg::Metadata::parse(meta_bytes));
            h->native_bank = std::make_unique<sxg::bank::WaveBank>(
                sxg::bank::WaveBank::from_sygx50(*h->native_meta, wave_bytes));
            h->params = std::make_unique<sxg::ParamTables>(
                sxg::parse_param_tables(sxg::embedded::param_tables,
                                        sxg::embedded::param_tables_size));
            h->statics = std::make_unique<sxg::StaticTables>(
                sxg::parse_static_tables(sxg::embedded::static_tables,
                                         sxg::embedded::static_tables_size));
        }
        return h.release();
    } catch (const std::exception& e) {
        g_last_error = e.what();
        return nullptr;
    } catch (...) {
        g_last_error = "unknown error while loading instruments";
        return nullptr;
    }
}

void sxg_wasm_dispose(void* handle) {
    delete static_cast<WasmHandle*>(handle);
}

// Returns the approximate score duration in seconds (last event time), or a
// negative value when the SMF cannot be parsed.
double sxg_wasm_midi_duration(const uint8_t* midi, int midi_len) {
    if (midi == nullptr || midi_len <= 0) return -1.0;
    try {
        std::vector<uint8_t> midi_bytes(midi, midi + midi_len);
        const auto smf = sxg::parse_smf(midi_bytes);
        const auto times = sxg::timing_map(smf);
        double duration = 0.0;
        for (const auto& t : times) duration = std::max(duration, t.seconds);
        return duration;
    } catch (...) {
        return -1.0;
    }
}

int sxg_wasm_render(void* handle, const uint8_t* midi, int midi_len,
                    int max_frames, int16_t* out, int out_capacity_frames) {
    g_last_error.clear();
    if (handle == nullptr || midi == nullptr || midi_len <= 0 ||
        max_frames <= 0 || out == nullptr ||
        out_capacity_frames < max_frames) {
        g_last_error = "invalid render arguments";
        return -1;
    }
    WasmHandle* h = static_cast<WasmHandle*>(handle);
    try {
        std::vector<uint8_t> midi_bytes(midi, midi + midi_len);
        const auto smf = sxg::parse_smf(midi_bytes);
        const auto times = sxg::timing_map(smf);
        std::vector<int64_t> event_frames;
        event_frames.reserve(times.size());
        for (const auto& t : times) {
            event_frames.push_back(static_cast<int64_t>(
                std::llround(t.seconds * static_cast<double>(h->rate))));
        }

        std::unique_ptr<sxg::NativeEngine> native;
        EngineRouter engine;
        engine.is_sgp2 = h->is_sgp2;
        if (h->is_sgp2) {
            h->sgp2->reset();
            engine.sgp2 = h->sgp2.get();
        } else {
            native = std::make_unique<sxg::NativeEngine>();
            native->configure(*h->params, *h->statics, *h->native_bank,
                              h->native_meta.get());
            native->set_sample_rate(h->rate);
            native->set_polyphony(h->polyphony);
            engine.native = native.get();
        }

        PlaybackState st;
        size_t event_index = 0;
        const int64_t total_frames = max_frames;
        int64_t rendered = 0;
        std::vector<int16_t> block(512 * 2);
        std::vector<int16_t> padded(512 * 2);
        while (rendered < total_frames) {
            const int n = static_cast<int>(
                std::min<int64_t>(512, total_frames - rendered));
            // Block-end dispatch matches the plugin/VST quantized cadence used
            // by sxg_native_play's default plugin mode.
            while (event_index < smf.events.size() &&
                   event_index < event_frames.size() &&
                   event_frames[event_index] < rendered + n) {
                const auto& ev = smf.events[event_index++];
                if (ev.kind == sxg::SmfEventKind::Midi ||
                    ev.kind == sxg::SmfEventKind::SysEx) {
                    dispatch_midi_message(engine, st, ev.data);
                }
            }
            const int n_render = (n + 15) & ~15;
            int16_t* dst = block.data();
            if (n_render != n) dst = padded.data();
            engine.render_block(n_render, dst);
            std::memcpy(out + rendered * 2, dst,
                        static_cast<size_t>(n) * 2 * sizeof(int16_t));
            rendered += n;
        }
        return static_cast<int>(rendered);
    } catch (const std::exception& e) {
        g_last_error = e.what();
        return -2;
    } catch (...) {
        g_last_error = "unknown render error";
        return -2;
    }
}

}  // extern "C"
