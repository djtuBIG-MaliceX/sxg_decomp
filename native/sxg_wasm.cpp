// Memory-only browser/WASM frontend for the portable native engines.
//
// The module exports a C ABI that accepts metadata, wave-bank and SMF bytes
// from JavaScript linear memory and renders interleaved stereo int16 PCM
// without using a filesystem, audio device, or MIDI backend.  Both the
// S-YXG50 AWM2 engine and the SGP2 (S-YXG2006LE) engine are supported, along
// with the portable PVL (PolyVL) and SG (Speech Generation) plugin engines.
// Offline SMF rendering and incremental live MIDI/WebMIDI sessions share the
// same engine/session plumbing.

#include "sxg_config.hpp"
#include "sxg_embedded_tables.hpp"
#include "sxg_engine.hpp"
#include "sxg_plugin_bus.hpp"
#include "sxg_plugin_router.hpp"
#include "sxg_rom.hpp"
#include "sxg_sgp2_engine.hpp"
#include "sxg_smf.hpp"
#include "sxg_sysex.hpp"
#include "sxg_tables.hpp"
#include "sxg_wave_bank.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

namespace {

struct Session;

// Bit mask accepted by sxg_wasm_create_with_config().
enum WasmConfigFlags : int {
    kWasmConfigPvl = 1 << 0,
    kWasmConfigSg = 1 << 1,
    kWasmConfigExtendedPitchBend = 1 << 2,
    kWasmConfigLagFreeControllers = 1 << 3,
    kWasmConfigChannel10MelodicBankSelect = 1 << 4,
    kWasmConfigFixBrokenLegatoPorta = 1 << 5,
    kWasmConfigReverb = 1 << 6,
    kWasmConfigChorus = 1 << 7,
    kWasmConfigVariation = 1 << 8,
    kWasmConfigMuBasic = 1 << 9,
    kWasmConfigMu100Native = 1 << 10,
    kWasmConfigAlternatePluginSynthReset = 1 << 11,
};

constexpr int kWasmDefaultConfigFlags =
    kWasmConfigPvl | kWasmConfigSg |
    (sxg::kAllowExtendedPitchBend ? kWasmConfigExtendedPitchBend : 0) |
    (sxg::kLagFreeControllers ? kWasmConfigLagFreeControllers : 0) |
    (sxg::kChannel10MelodicBankSelect
         ? kWasmConfigChannel10MelodicBankSelect
         : 0) |
    kWasmConfigFixBrokenLegatoPorta |
    kWasmConfigReverb | kWasmConfigChorus | kWasmConfigVariation;

struct FreeDeleter {
    void operator()(uint8_t* ptr) const { std::free(ptr); }
};

struct WasmHandle {
    int rate = 44100;
    int polyphony = 512;
    bool is_sgp2 = false;
    bool pvl_enabled = true;
    bool sg_enabled = true;
    bool allow_extended_pitch_bend = sxg::kAllowExtendedPitchBend;
    bool lag_free_controllers = sxg::kLagFreeControllers;
    bool channel10_melodic_bank_select =
        sxg::kChannel10MelodicBankSelect;
    bool fix_broken_legato_porta = true;
    bool alternate_plugin_synth_reset = false;
    bool reverb_enabled = true;
    bool chorus_enabled = true;
    bool variation_enabled = true;
    // -1 keeps the MAP2 appendix default, 0 forces MU100 Native, 1 forces
    // MU Basic for SXG-Create-NF big-layout ROMs.
    int mu_basic_voice_map = -1;
    int plugin_status = 0;
    // Owned wave storage for sxg_wasm_create_adopt_with_config(); declared
    // before native_bank so the bank's non-owning view is destroyed first.
    std::unique_ptr<uint8_t, FreeDeleter> owned_wave;
    std::unique_ptr<sxg::Metadata> native_meta;
    std::unique_ptr<sxg::bank::WaveBank> native_bank;
    std::unique_ptr<sxg::ParamTables> params;
    std::unique_ptr<sxg::StaticTables> statics;
    std::unique_ptr<sxg::Sgp2Engine> sgp2;
    std::unique_ptr<Session> live;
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
    sxg::PluginRouter* plugins = nullptr;

    void active_sensing() {
        if (is_sgp2) sgp2->active_sensing();
        else native->active_sensing();
    }
    void base_sysex(const std::vector<uint8_t>& bytes) {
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
    bool render_block(int frames, int16_t* pcm,
                      const sxg::PluginBus* bus = nullptr) {
        if (is_sgp2) return sgp2->render_block(frames, pcm, 4, bus);
        return native->render_block(frames, pcm, 4, 4080, 4080, nullptr,
                                    nullptr, bus);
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
                           const uint8_t* data, size_t len) {
    if (data == nullptr || len == 0) return;
    if (data[0] == 0xFE) {
        engine.active_sensing();
        return;
    }
    if (data[0] == 0xF0 || data[0] == 0xF7) {
        std::vector<uint8_t> bytes(data, data + len);
        const auto info = sxg::classify_sysex(bytes);
        auto base_long = [&](const std::vector<uint8_t>& message) {
            engine.base_sysex(message);
            if (sxg::is_reset_sysex(info)) {
                // The base engine has already performed the reset in sysex();
                // reset the frontend's cached bank/program state here.
                reset_playback_state(st);
                if (info.kind == sxg::SysExKind::Gm2Reset) {
                    for (auto& x : st.bank_msb) x = 121;
                    st.bank_msb[9] = 120;
                } else if (info.kind == sxg::SysExKind::GsReset ||
                           info.kind == sxg::SysExKind::Tg300bOn) {
                    st.bank_msb[9] = engine.is_sgp2 ? 120 : 0x7F;
                }
            }
        };
        if (engine.plugins != nullptr) {
            engine.plugins->process_long(bytes, base_long);
        } else {
            base_long(bytes);
        }
        return;
    }
    const uint8_t d1 = len >= 2 ? data[1] : 0;
    const uint8_t d2 = len >= 3 ? data[2] : 0;
    if (engine.plugins != nullptr) {
        engine.plugins->process_short(
            data[0], d1, d2,
            [&](uint8_t s, uint8_t a, uint8_t b) {
                dispatch_base_short(engine, st, s, a, b);
            });
    } else {
        dispatch_base_short(engine, st, data[0], d1, d2);
    }
}

struct Session {
    std::unique_ptr<sxg::NativeEngine> native;
    sxg::Sgp2Engine* sgp2 = nullptr;
    std::unique_ptr<sxg::PluginRouter> plugins;
    sxg::PluginBus plugin_bus;
    EngineRouter router;
    PlaybackState state;
    bool plugin_mode = false;
    // Pre-rendered remainder from 16-frame-aligned live render blocks.
    std::vector<int16_t> carry;
    size_t carry_pos = 0;
    size_t carry_frames = 0;

    void build(WasmHandle& h) {
        router.is_sgp2 = h.is_sgp2;
        if (h.is_sgp2) {
            h.sgp2->reset();
            h.sgp2->set_allow_extended_pitch_bend(
                h.allow_extended_pitch_bend);
            h.sgp2->set_xg_channel10_melodic_bank_select(
                h.channel10_melodic_bank_select);
            h.sgp2->set_fix_broken_legato_porta(
                h.fix_broken_legato_porta);
            h.sgp2->set_reverb_enabled(h.reverb_enabled);
            h.sgp2->set_chorus_enabled(h.chorus_enabled);
            h.sgp2->set_variation_enabled(h.variation_enabled);
            sgp2 = h.sgp2.get();
            router.sgp2 = sgp2;
        } else {
            native = std::make_unique<sxg::NativeEngine>();
            native->configure(*h.params, *h.statics, *h.native_bank,
                              h.native_meta.get());
            native->set_sample_rate(h.rate);
            native->set_polyphony(h.polyphony);
            native->set_allow_extended_pitch_bend(
                h.allow_extended_pitch_bend);
            native->set_lag_free_controllers(h.lag_free_controllers);
            native->set_xg_channel10_melodic_bank_select(
                h.channel10_melodic_bank_select);
            native->set_fix_broken_legato_porta(
                h.fix_broken_legato_porta);
            native->set_reverb_enabled(h.reverb_enabled);
            native->set_chorus_enabled(h.chorus_enabled);
            native->set_variation_enabled(h.variation_enabled);
            if (h.mu_basic_voice_map >= 0) {
                native->set_mu_basic_voice_map(h.mu_basic_voice_map != 0);
            }
            router.native = native.get();
        }
        if (h.pvl_enabled || h.sg_enabled) {
            sxg::PluginRouter::Options options;
            options.pvl_enabled = h.pvl_enabled;
            options.sg_enabled = h.sg_enabled;
            // The reconstructed VxD cores are 44.1 kHz-only; the router
            // resamples their four-plane bus to h.rate.
            options.rate_hz = 44100;
            options.output_rate_hz = h.rate;
            options.verbose = false;
            options.pvl_polyphony = 8;
            options.alternate_plugin_synth_reset =
                h.alternate_plugin_synth_reset;
            plugins = std::make_unique<sxg::PluginRouter>(options);
            plugins->initialize();
            router.plugins = plugins.get();
        }
        plugin_mode = plugins && plugins->any_active();
    }

    void update_status(WasmHandle& h) {
        int status = 0;
        if (plugins) {
            if (plugins->pvl_active()) status |= 1;
            if (plugins->sg_active()) status |= 2;
            if (plugins->sg_route_mask() != 0) status |= 4;
        }
        h.plugin_status = status;
    }
};

bool valid_rate(int rate) {
    return rate == 11025 || rate == 22050 || rate == 44100 ||
           rate == 48000 || rate == 88200 || rate == 96000;
}

void* wasm_create_impl(const uint8_t* meta, int meta_len,
                       const uint8_t* wave, int wave_len,
                       int rate, int polyphony, int config_flags,
                       bool adopt_wave = false) {
    g_last_error.clear();
    std::unique_ptr<uint8_t, FreeDeleter> adopted_wave;
    if (adopt_wave && wave != nullptr) {
        adopted_wave.reset(const_cast<uint8_t*>(wave));
    }
    if (meta == nullptr || wave == nullptr || meta_len <= 0 ||
        wave_len <= 0 || !valid_rate(rate) || polyphony <= 0) {
        g_last_error = "invalid metadata, wave bank, sample rate, or polyphony";
        return nullptr;
    }
    try {
        auto h = std::make_unique<WasmHandle>();
        h->rate = rate;
        h->polyphony = std::clamp(polyphony, 1, 512);
        h->pvl_enabled = (config_flags & kWasmConfigPvl) != 0;
        h->sg_enabled = (config_flags & kWasmConfigSg) != 0;
        h->allow_extended_pitch_bend =
            (config_flags & kWasmConfigExtendedPitchBend) != 0;
        h->lag_free_controllers =
            (config_flags & kWasmConfigLagFreeControllers) != 0;
        h->channel10_melodic_bank_select =
            (config_flags & kWasmConfigChannel10MelodicBankSelect) != 0;
        h->fix_broken_legato_porta =
            (config_flags & kWasmConfigFixBrokenLegatoPorta) != 0;
        h->alternate_plugin_synth_reset =
            (config_flags & kWasmConfigAlternatePluginSynthReset) != 0;
        h->reverb_enabled = (config_flags & kWasmConfigReverb) != 0;
        h->chorus_enabled = (config_flags & kWasmConfigChorus) != 0;
        h->variation_enabled = (config_flags & kWasmConfigVariation) != 0;
        const bool mu_basic = (config_flags & kWasmConfigMuBasic) != 0;
        const bool mu_native = (config_flags & kWasmConfigMu100Native) != 0;
        if (mu_basic && mu_native) {
            g_last_error = "conflicting MU voice-map flags";
            return nullptr;
        }
        h->mu_basic_voice_map =
            mu_basic ? 1 : (mu_native ? 0 : -1);
        std::vector<uint8_t> meta_bytes(meta, meta + meta_len);
        if (sxg::sgp2::is_metadata(meta_bytes)) {
            h->is_sgp2 = true;
            const auto sgp2_meta = sxg::sgp2::Metadata::parse(meta_bytes);
            std::vector<uint8_t> wave_bytes(wave, wave + wave_len);
            adopted_wave.reset();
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
            if (adopt_wave &&
                sxg::has_variant_pcm(h->native_meta->layout)) {
                // Large variant banks cannot coexist with a second wave-sized
                // copy in wasm32 memory: transform the caller's buffer in
                // place and keep it alive in the handle.
                h->native_bank = std::make_unique<sxg::bank::WaveBank>(
                    sxg::bank::WaveBank::from_sygx50_variant_in_place(
                        *h->native_meta, adopted_wave.get(),
                        static_cast<size_t>(wave_len)));
                h->owned_wave = std::move(adopted_wave);
            } else {
                std::vector<uint8_t> wave_bytes(wave, wave + wave_len);
                adopted_wave.reset();
                h->native_bank = std::make_unique<sxg::bank::WaveBank>(
                    sxg::bank::WaveBank::from_sygx50(
                        *h->native_meta, std::move(wave_bytes)));
            }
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

}  // namespace

extern "C" {

const char* sxg_wasm_last_error() {
    return g_last_error.c_str();
}

int sxg_wasm_is_sgp2(void* handle) {
    return handle != nullptr && static_cast<WasmHandle*>(handle)->is_sgp2 ? 1 : 0;
}

// Bit mask of the last engine session: bit 0 = PVL active, bit 1 = SG
// enabled/active, bit 2 = SG model configured (route mask non-zero).
int sxg_wasm_plugin_status(void* handle) {
    return handle != nullptr ? static_cast<WasmHandle*>(handle)->plugin_status
                             : 0;
}

// config_flags bits: 1 = PVL, 2 = SG, 4 = extended pitch bend,
// 8 = lag-free controllers, 16 = channel-10 melodic bank select,
// 32 = fix broken legato/porta, 64 = reverb, 128 = chorus,
// 256 = variation (all effect enables default on), 512 = MU Basic
// voice map, 1024 = MU100 Native voice map (neither keeps the MAP2
// appendix default; the MU flags apply to SXG-Create-NF big WaveROMs),
// 2048 = alternate plugin-synth reset (dispose/recreate PVL voice engines
// on MIDI system reset; default false).
void* sxg_wasm_create_with_config(const uint8_t* meta, int meta_len,
                                  const uint8_t* wave, int wave_len,
                                  int rate, int polyphony, int config_flags) {
    return wasm_create_impl(meta, meta_len, wave, wave_len, rate, polyphony,
                            config_flags);
}

// Ownership-transferring variant for large wave banks: `wave` must point to a
// wasm-heap allocation that this call adopts. The pointer is freed by the
// module on failure and by sxg_wasm_dispose() on success; the caller must not
// free it after this call returns. Used by the web UI so a 1.44 GiB variant
// bank does not need a second wave-sized copy in wasm32 linear memory.
void* sxg_wasm_create_adopt_with_config(const uint8_t* meta, int meta_len,
                                        uint8_t* wave, int wave_len,
                                        int rate, int polyphony,
                                        int config_flags) {
    return wasm_create_impl(meta, meta_len, wave, wave_len, rate, polyphony,
                            config_flags, true);
}

void* sxg_wasm_create_with_options(const uint8_t* meta, int meta_len,
                                   const uint8_t* wave, int wave_len,
                                   int rate, int polyphony,
                                   int pvl_enabled, int sg_enabled) {
    const int config_flags =
        (kWasmDefaultConfigFlags &
         ~(kWasmConfigPvl | kWasmConfigSg)) |
        (pvl_enabled != 0 ? kWasmConfigPvl : 0) |
        (sg_enabled != 0 ? kWasmConfigSg : 0);
    return wasm_create_impl(meta, meta_len, wave, wave_len, rate, polyphony,
                            config_flags);
}

void* sxg_wasm_create(const uint8_t* meta, int meta_len,
                      const uint8_t* wave, int wave_len,
                      int rate, int polyphony) {
    // PVL/SG and the Emscripten config defaults are enabled.
    return wasm_create_impl(meta, meta_len, wave, wave_len, rate, polyphony,
                            kWasmDefaultConfigFlags);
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
        // Offline rendering and live streaming share the SGP2 engine and the
        // plugin arenas; a live session cannot stay active across a render.
        if (h->live) {
            h->live.reset();
        }
        std::vector<uint8_t> midi_bytes(midi, midi + midi_len);
        const auto smf = sxg::parse_smf(midi_bytes);
        const auto times = sxg::timing_map(smf);
        std::vector<int64_t> event_frames;
        event_frames.reserve(times.size());
        for (const auto& t : times) {
            event_frames.push_back(static_cast<int64_t>(
                std::llround(t.seconds * static_cast<double>(h->rate))));
        }

        Session session;
        session.build(*h);
        session.update_status(*h);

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
                    dispatch_midi_message(session.router, session.state,
                                          ev.data.data(), ev.data.size());
                }
            }
            const int n_render = (n + 15) & ~15;
            int16_t* dst = block.data();
            if (n_render != n) dst = padded.data();
            if (session.plugin_mode) {
                session.plugins->render_bus(session.plugin_bus, n_render);
                session.router.render_block(n_render, dst,
                                            &session.plugin_bus);
            } else {
                session.router.render_block(n_render, dst, nullptr);
            }
            std::memcpy(out + rendered * 2, dst,
                        static_cast<size_t>(n) * 2 * sizeof(int16_t));
            rendered += n;
        }
        session.update_status(*h);
        return static_cast<int>(rendered);
    } catch (const std::exception& e) {
        g_last_error = e.what();
        return -2;
    } catch (...) {
        g_last_error = "unknown render error";
        return -2;
    }
}

int sxg_wasm_live_start(void* handle) {
    g_last_error.clear();
    if (handle == nullptr) {
        g_last_error = "invalid handle";
        return -1;
    }
    WasmHandle* h = static_cast<WasmHandle*>(handle);
    try {
        h->live.reset();
        auto session = std::make_unique<Session>();
        session->build(*h);
        session->update_status(*h);
        h->live = std::move(session);
        return 0;
    } catch (const std::exception& e) {
        g_last_error = e.what();
        return -2;
    } catch (...) {
        g_last_error = "unknown error while starting live playback";
        return -2;
    }
}

int sxg_wasm_live_midi(void* handle, const uint8_t* data, int len) {
    g_last_error.clear();
    if (handle == nullptr || data == nullptr || len <= 0 || len > (1 << 20)) {
        g_last_error = "invalid live MIDI message";
        return -1;
    }
    WasmHandle* h = static_cast<WasmHandle*>(handle);
    Session* session = h->live.get();
    if (session == nullptr) {
        g_last_error = "live session is not active";
        return -1;
    }
    try {
        dispatch_midi_message(session->router, session->state, data,
                              static_cast<size_t>(len));
        session->update_status(*h);
        return 0;
    } catch (const std::exception& e) {
        g_last_error = e.what();
        return -2;
    } catch (...) {
        g_last_error = "unknown live MIDI error";
        return -2;
    }
}

int sxg_wasm_live_render(void* handle, int frames, int16_t* out) {
    g_last_error.clear();
    if (handle == nullptr || frames <= 0 || out == nullptr) {
        g_last_error = "invalid live render arguments";
        return -1;
    }
    WasmHandle* h = static_cast<WasmHandle*>(handle);
    Session* session = h->live.get();
    if (session == nullptr) {
        g_last_error = "live session is not active";
        return -1;
    }
    try {
        int written = 0;
        if (session->carry_frames > session->carry_pos) {
            const size_t avail = session->carry_frames - session->carry_pos;
            const int take = static_cast<int>(
                std::min<size_t>(avail, static_cast<size_t>(frames)));
            std::memcpy(out, session->carry.data() + session->carry_pos * 2,
                        static_cast<size_t>(take) * 2 * sizeof(int16_t));
            session->carry_pos += static_cast<size_t>(take);
            if (session->carry_pos >= session->carry_frames) {
                session->carry_pos = 0;
                session->carry_frames = 0;
            }
            written = take;
        }
        std::array<int16_t, 512 * 2> tmp{};
        while (written < frames) {
            const int need = frames - written;
            // Base engines and the PVL bus require 16-frame aligned render
            // blocks; pre-render up to 15 extra frames into carry when the
            // caller's block size is not aligned.
            const int block = need > 512 ? 512 : ((need + 15) & ~15);
            if (session->plugin_mode) {
                session->plugins->render_bus(session->plugin_bus, block);
                session->router.render_block(block, tmp.data(),
                                             &session->plugin_bus);
            } else {
                session->router.render_block(block, tmp.data(), nullptr);
            }
            const int take = std::min(block, need);
            std::memcpy(out + written * 2, tmp.data(),
                        static_cast<size_t>(take) * 2 * sizeof(int16_t));
            written += take;
            if (block > take) {
                const int extra = block - take;
                session->carry.resize(static_cast<size_t>(extra) * 2);
                std::memcpy(session->carry.data(), tmp.data() + take * 2,
                            static_cast<size_t>(extra) * 2 * sizeof(int16_t));
                session->carry_pos = 0;
                session->carry_frames = static_cast<size_t>(extra);
            }
        }
        session->update_status(*h);
        return written;
    } catch (const std::exception& e) {
        g_last_error = e.what();
        return -2;
    } catch (...) {
        g_last_error = "unknown live render error";
        return -2;
    }
}

int sxg_wasm_live_stop(void* handle) {
    if (handle == nullptr) {
        g_last_error = "invalid handle";
        return -1;
    }
    static_cast<WasmHandle*>(handle)->live.reset();
    return 0;
}

}  // extern "C"
