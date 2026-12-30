// Native S-YXG50 MIDI playback CLI.
//
// Plays a Standard MIDI File through NativeEngine to a realtime audio output.
// Press W to toggle WAV logging; press Q or Esc to stop early.

#include "sxg_audio.hpp"
#include "sxg_config.hpp"
#include "sxg_console_key.hpp"
#include "sxg_embedded_tables.hpp"
#include "sxg_engine.hpp"
#include "sxg_midi_in.hpp"
#include "sxg_plugin_router.hpp"
#include "sxg_rom.hpp"
#include "sxg_sgp2_engine.hpp"
#include "sxg_smf.hpp"
#include "sxg_sysex.hpp"
#include "sxg_tables.hpp"
#include "sxg_wav.hpp"

#include <algorithm>
#include <chrono>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <vector>

namespace {

struct Options {
    std::string midi_path;
    std::string meta_path;
    std::string wave_path;
    std::string wav_path;
    std::string config_path;
    std::string backend = "auto";
    int rate = 44100;
    int block_frames = 512;
    int polyphony = 512;
    bool polyphony_set = false;
    double tail_seconds = 2.0;
    double duration_seconds = -1.0;
    bool start_logging = false;
    bool offline = false;
    bool fast_midi_argument = false;
    bool pvl_option = false;
    bool pvl_option_set = false;
    bool sg_option = false;
    bool sg_option_set = false;
    bool extended_pitch_bend_option = false;
    bool extended_pitch_bend_option_set = false;
    bool lag_free_option = false;
    bool lag_free_option_set = false;
    bool channel10_melodic_option = false;
    bool channel10_melodic_option_set = false;
    bool mu_basic_option = false;
    bool mu_basic_option_set = false;
    bool reverb_option = true;
    bool reverb_option_set = false;
    bool chorus_option = true;
    bool chorus_option_set = false;
    bool variation_option = true;
    bool variation_option_set = false;
    bool alt_plugreset_option = false;
    bool alt_plugreset_option_set = false;
    bool quiet = false;
    bool list_midi = false;
    bool list_devices = false;
    std::string audio_device;
    int midi_device = -1;
    sxg::NativeConfig native_config;
};

int usage() {
    std::cerr
        << "usage: sxg_native_play [options] [song.mid]\n"
        << "       sxg_native_play --list-midi\n"
        << "       sxg_native_play --list-devices\n"
        << "\n"
        << "With no MIDI file, sxg_native_play opens a live MIDI input device.\n"
        << "  --list-midi        list available MIDI input devices and exit\n"
        << "  --list-devices     list audio outputs and MIDI inputs and exit\n"
        << "  --audio-device N|NAME\n"
        << "                     audio output device index (from --list-devices)\n"
        << "                     or name/id substring (default: backend default)\n"
        << "  --midi-device N    live MIDI input device index (default: first)\n"
        << "  --fast-midi        force fine-grained SMF event dispatch for this run\n"
        << "                     (offline playback only; overrides config.ini)\n"
        << "  --pvl / --no-pvl   enable/disable portable PVL (PolyVL) playback\n"
        << "  --sg / --no-sg     enable/disable portable SG (Speech Generation) playback\n"
        << "  --allow-extended-pitch-bend / --no-allow-extended-pitch-bend\n"
        << "                     allow RPN pitch-bend sensitivity/coarse tuning\n"
        << "                     beyond +/-24 semitones (overrides config.ini)\n"
        << "  --lag-free-controllers / --no-lag-free-controllers\n"
        << "                     apply controller changes immediately instead of\n"
        << "                     the driver drain rotation (overrides config.ini)\n"
        << "  --channel10-melodic-bank-select / --no-channel10-melodic-bank-select\n"
        << "                     allow melodic bank selection on channel 10\n"
        << "                     (overrides config.ini)\n"
        << "  --mu-basic / --mu-native\n"
        << "                     select MU Basic or MU Native voice map for\n"
        << "                     SXG-Create-NF MAP2 appendix tables\n"
        << "                     (overrides config.ini MUBasic)\n"
        << "  --reverb / --no-reverb\n"
        << "                     enable/disable the reverb stage (default: on)\n"
        << "  --chorus / --no-chorus\n"
        << "                     enable/disable the chorus stage (default: on)\n"
        << "  --variation / --no-variation\n"
        << "                     enable/disable the variation stage (default: on)\n"
        << "  --alt-plugreset / --no-alt-plugreset\n"
        << "                     alternate plugin-synth reset: dispose/recreate\n"
        << "                     PVL voice engines on MIDI system reset\n"
        << "                     (overrides config.ini alternate_plugin_synth_reset)\n"
        << "  --offline          render as fast as possible to WAV (no realtime audio)\n"
        << "  --config PATH      config.ini path (default: search near executable,\n"
        << "                     ancestors, then working directory; SYXG50_CONFIG\n"
        << "                     overrides the search)\n"
        << "  --meta PATH        metadata table (default: config.ini meta_bank or\n"
        << "                     sxgbin41.tbl)\n"
        << "  --wave PATH        wave table (default: config.ini wave_bank or\n"
        << "                     sxgwave4.tbl)\n"
        << "  --rate HZ          11025, 22050 or 44100 (default: 44100)\n"
        << "  --poly N           polyphony, 32..512 (default: 512)\n"
        << "  --block FRAMES     render block size, 64..4096 (default: 512)\n"
        << "  --tail SEC         seconds after last MIDI event (default: 2)\n"
        << "  --duration SEC     stop after SEC seconds (default: full song + tail;\n"
        << "                     live mode runs until Q/Esc unless set)\n"
        << "  --backend NAME     auto, waveout, audioqueue, alsa, pulse, jack or null\n"
        << "                     (default: auto; pulse/jack use Linux ALSA PCM plugins)\n"
        << "  --wav PATH         WAV target for the W toggle\n"
        << "                     (default: <song>.native.wav or sxg_live.native.wav)\n"
        << "  --start-logging    begin WAV logging immediately; W still toggles it\n"
        << "  --quiet            suppress progress output\n"
        << "  --help             show this help\n"
        << "\n"
        << "During playback: W toggles WAV logging, Q/Esc stops.\n";
    return 2;
}

bool file_exists(const std::filesystem::path& p) {
    std::error_code ec;
    return std::filesystem::is_regular_file(p, ec);
}

std::string resolve_data_file(const std::string& explicit_path,
                              const std::string& filename) {
    if (!explicit_path.empty()) {
        return explicit_path;
    }
    if (const char* env = std::getenv("SYXG50_DATA_DIR"); env != nullptr && *env) {
        const auto candidate = std::filesystem::path(env) / filename;
        if (file_exists(candidate)) {
            return candidate.string();
        }
    }
    return filename;
}

std::string default_wav_path(const std::string& midi_path) {
    std::filesystem::path p(midi_path);
    const std::string stem = p.stem().string();
    p.replace_filename(stem + ".native.wav");
    return p.string();
}

bool parse_args(int argc, char** argv, Options& opt) {
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        auto need_value = [&](const char* name) -> const char* {
            if (i + 1 >= argc) {
                std::cerr << "error: " << name << " requires a value\n";
                return nullptr;
            }
            return argv[++i];
        };
        if (arg == "--help" || arg == "-h") {
            usage();
            std::exit(0);
        } else if (arg == "--fast-midi") {
            opt.fast_midi_argument = true;
        } else if (arg == "--pvl") {
            opt.pvl_option = true;
            opt.pvl_option_set = true;
        } else if (arg == "--no-pvl") {
            opt.pvl_option = false;
            opt.pvl_option_set = true;
        } else if (arg == "--sg") {
            opt.sg_option = true;
            opt.sg_option_set = true;
        } else if (arg == "--no-sg") {
            opt.sg_option = false;
            opt.sg_option_set = true;
        } else if (arg == "--allow-extended-pitch-bend") {
            opt.extended_pitch_bend_option = true;
            opt.extended_pitch_bend_option_set = true;
        } else if (arg == "--no-allow-extended-pitch-bend") {
            opt.extended_pitch_bend_option = false;
            opt.extended_pitch_bend_option_set = true;
        } else if (arg == "--lag-free-controllers") {
            opt.lag_free_option = true;
            opt.lag_free_option_set = true;
        } else if (arg == "--no-lag-free-controllers") {
            opt.lag_free_option = false;
            opt.lag_free_option_set = true;
        } else if (arg == "--channel10-melodic-bank-select") {
            opt.channel10_melodic_option = true;
            opt.channel10_melodic_option_set = true;
        } else if (arg == "--no-channel10-melodic-bank-select") {
            opt.channel10_melodic_option = false;
            opt.channel10_melodic_option_set = true;
        } else if (arg == "--mu-basic") {
            opt.mu_basic_option = true;
            opt.mu_basic_option_set = true;
        } else if (arg == "--mu-native") {
            opt.mu_basic_option = false;
            opt.mu_basic_option_set = true;
        } else if (arg == "--reverb") {
            opt.reverb_option = true;
            opt.reverb_option_set = true;
        } else if (arg == "--no-reverb") {
            opt.reverb_option = false;
            opt.reverb_option_set = true;
        } else if (arg == "--chorus") {
            opt.chorus_option = true;
            opt.chorus_option_set = true;
        } else if (arg == "--no-chorus") {
            opt.chorus_option = false;
            opt.chorus_option_set = true;
        } else if (arg == "--variation") {
            opt.variation_option = true;
            opt.variation_option_set = true;
        } else if (arg == "--no-variation") {
            opt.variation_option = false;
            opt.variation_option_set = true;
        } else if (arg == "--alt-plugreset") {
            opt.alt_plugreset_option = true;
            opt.alt_plugreset_option_set = true;
        } else if (arg == "--no-alt-plugreset") {
            opt.alt_plugreset_option = false;
            opt.alt_plugreset_option_set = true;
        } else if (arg == "--offline") {
            opt.offline = true;
        } else if (arg == "--config") {
            const char* v = need_value("--config");
            if (!v) return false;
            opt.config_path = v;
        } else if (arg == "--meta") {
            const char* v = need_value("--meta");
            if (!v) return false;
            opt.meta_path = v;
        } else if (arg == "--wave") {
            const char* v = need_value("--wave");
            if (!v) return false;
            opt.wave_path = v;
        } else if (arg == "--wav") {
            const char* v = need_value("--wav");
            if (!v) return false;
            opt.wav_path = v;
        } else if (arg == "--backend") {
            const char* v = need_value("--backend");
            if (!v) return false;
            opt.backend = v;
        } else if (arg == "--rate") {
            const char* v = need_value("--rate");
            if (!v) return false;
            opt.rate = std::stoi(v);
        } else if (arg == "--poly") {
            const char* v = need_value("--poly");
            if (!v) return false;
            opt.polyphony = std::stoi(v);
            opt.polyphony_set = true;
        } else if (arg == "--block") {
            const char* v = need_value("--block");
            if (!v) return false;
            opt.block_frames = std::stoi(v);
        } else if (arg == "--tail") {
            const char* v = need_value("--tail");
            if (!v) return false;
            opt.tail_seconds = std::stod(v);
        } else if (arg == "--duration") {
            const char* v = need_value("--duration");
            if (!v) return false;
            opt.duration_seconds = std::stod(v);
        } else if (arg == "--start-logging") {
            opt.start_logging = true;
        } else if (arg == "--quiet") {
            opt.quiet = true;
        } else if (arg == "--list-midi") {
            opt.list_midi = true;
        } else if (arg == "--list-devices") {
            opt.list_devices = true;
        } else if (arg == "--audio-device") {
            const char* v = need_value("--audio-device");
            if (!v) return false;
            opt.audio_device = v;
        } else if (arg == "--midi-device") {
            const char* v = need_value("--midi-device");
            if (!v) return false;
            opt.midi_device = std::stoi(v);
        } else if (!arg.empty() && arg[0] == '-') {
            std::cerr << "error: unknown option " << arg << "\n";
            return false;
        } else if (opt.midi_path.empty()) {
            opt.midi_path = arg;
        } else {
            std::cerr << "error: unexpected argument " << arg << "\n";
            return false;
        }
    }
    if (opt.offline && opt.midi_path.empty()) {
        std::cerr << "error: --offline requires a MIDI file\n";
        return false;
    }
    if (opt.midi_path.empty() && !opt.list_midi && !opt.list_devices && opt.midi_device < -1) {
        std::cerr << "error: invalid MIDI device index\n";
        return false;
    }
    if (opt.rate != 11025 && opt.rate != 22050 && opt.rate != 44100) {
        std::cerr << "error: unsupported sample rate " << opt.rate << "\n";
        return false;
    }
    opt.polyphony = std::max(32, std::min(512, opt.polyphony));
    opt.block_frames = std::max(64, std::min(4096, opt.block_frames));
    return true;
}

std::string lowercase(std::string text) {
    for (char& ch : text) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return text;
}

bool resolve_audio_device_spec(const std::string& spec, int& index,
                               std::string& error) {
    index = -1;
    const auto first = spec.find_first_not_of(" \t\r\n");
    const auto last = spec.find_last_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return true;
    }
    const std::string text = spec.substr(first, last - first + 1);
    bool digits = !text.empty();
    for (char ch : text) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            digits = false;
            break;
        }
    }
    const auto devices = sxg::list_audio_outputs(&error);
    if (devices.empty()) {
        error = error.empty() ? "no audio output devices found" : error;
        return false;
    }
    if (digits) {
        const int wanted = std::stoi(text);
        for (const auto& device : devices) {
            if (device.index == wanted) {
                index = wanted;
                return true;
            }
        }
        error = "audio output index " + std::to_string(wanted) +
                " out of range; use --list-devices";
        return false;
    }
    const std::string needle = lowercase(text);
    for (const auto& device : devices) {
        if (lowercase(device.name).find(needle) != std::string::npos ||
            lowercase(device.id).find(needle) != std::string::npos) {
            index = device.index;
            return true;
        }
    }
    error = "no audio output matches '" + text + "'; use --list-devices";
    return false;
}

bool load_native_playback_config(Options& opt) {
    std::optional<std::filesystem::path> config_path;
    if (!opt.config_path.empty()) {
        config_path = std::filesystem::path(opt.config_path);
        if (!file_exists(*config_path)) {
            std::cerr << "error: config file not found: " << opt.config_path
                      << "\n";
            return false;
        }
    } else {
        config_path = sxg::find_native_config_file(
            sxg::native_executable_directory());
    }

    if (config_path) {
        std::string error;
        if (!sxg::load_native_config(*config_path, opt.native_config, &error)) {
            std::cerr << "warning: config " << config_path->string()
                      << ": " << error << "\n";
            opt.native_config = sxg::NativeConfig{};
        }
    }

    if (opt.fast_midi_argument) {
        opt.native_config.fast_midi = true;
    }
    if (opt.extended_pitch_bend_option_set) {
        opt.native_config.allow_extended_pitch_bend =
            opt.extended_pitch_bend_option;
    }
    if (opt.lag_free_option_set) {
        opt.native_config.lag_free_controllers = opt.lag_free_option;
    }
    if (opt.channel10_melodic_option_set) {
        opt.native_config.channel10_melodic_bank_select =
            opt.channel10_melodic_option;
    }
    if (opt.mu_basic_option_set) {
        opt.native_config.mu_basic_voice_map = opt.mu_basic_option;
    }
    if (opt.reverb_option_set) {
        opt.native_config.reverb = opt.reverb_option;
    }
    if (opt.chorus_option_set) {
        opt.native_config.chorus = opt.chorus_option;
    }
    if (opt.variation_option_set) {
        opt.native_config.variation = opt.variation_option;
    }
    if (opt.alt_plugreset_option_set) {
        opt.native_config.alternate_plugin_synth_reset =
            opt.alt_plugreset_option;
    }
    if (!opt.pvl_option_set) {
        opt.pvl_option = opt.native_config.native_pvl;
    }
    if (!opt.sg_option_set) {
        opt.sg_option = opt.native_config.native_sg;
    }
    if (!opt.polyphony_set && opt.native_config.polyphony) {
        opt.polyphony = *opt.native_config.polyphony;
    }
    opt.polyphony = std::max(32, std::min(512, opt.polyphony));

    auto resolve_bank = [&](std::string& target,
                            const std::optional<std::string>& configured) {
        if (!target.empty() || !configured || configured->empty()) {
            return;
        }
        auto path = sxg::resolve_native_config_path(opt.native_config, *configured);
        if (!file_exists(path)) {
            if (const char* env = std::getenv("SYXG50_DATA_DIR");
                env != nullptr && *env) {
                const auto data_candidate =
                    std::filesystem::path(env) / path.filename();
                if (file_exists(data_candidate)) {
                    path = data_candidate;
                }
            }
        }
        target = path.string();
    };
    resolve_bank(opt.meta_path, opt.native_config.meta_bank);
    resolve_bank(opt.wave_path, opt.native_config.wave_bank);
    return true;
}

struct PlaybackState {
    int bank_msb[16]{};
    int bank_lsb[16]{};
    int program[16]{};

    PlaybackState() {
        // XG default: part 10 (MIDI channel 10) starts on bank MSB 127 (drums).
        bank_msb[9] = 0x7F;
    }
};

void reset_state(PlaybackState& st) {
    for (auto& x : st.bank_msb) x = 0;
    for (auto& x : st.bank_lsb) x = 0;
    for (auto& x : st.program) x = 0;
    st.bank_msb[9] = 0x7F;
}

class PlaybackEngine {
public:
    bool is_sgp2 = false;
    sxg::NativeEngine native;
    sxg::Sgp2Engine sgp2;
    std::unique_ptr<sxg::PluginRouter> plugins;

    void active_sensing() {
        if (is_sgp2) sgp2.active_sensing(); else native.active_sensing();
    }
    void sysex(const std::vector<uint8_t>& bytes) {
        if (is_sgp2) sgp2.sysex(bytes); else native.sysex(bytes);
    }
    bool note_on(int ch, int note, int vel, int msb, int lsb, int program) {
        return is_sgp2 ? sgp2.note_on(ch, note, vel, msb, lsb, program)
                       : native.note_on(ch, note, vel, msb, lsb, program);
    }
    void note_off(int ch, int note) {
        if (is_sgp2) sgp2.note_off(ch, note); else native.note_off(ch, note);
    }
    void program_change(int ch, int program) {
        if (is_sgp2) sgp2.program_change(ch, program);
        else native.program_change(ch, program);
    }
    void control_change(int ch, int cc, int value) {
        if (is_sgp2) sgp2.control_change(ch, cc, value);
        else native.control_change(ch, cc, value);
    }
    void pitch_bend(int ch, int lsb, int msb) {
        if (is_sgp2) sgp2.pitch_bend(ch, lsb, msb);
        else native.pitch_bend(ch, lsb, msb);
    }
    void poly_aftertouch(int ch, int note, int value) {
        if (is_sgp2) sgp2.poly_aftertouch(ch, note, value);
        else native.poly_aftertouch(ch, note, value);
    }
    void channel_pressure(int ch, int value) {
        if (is_sgp2) sgp2.channel_pressure(ch, value);
        else native.channel_pressure(ch, value);
    }
    bool render_block(int frames, int16_t* pcm, int ratio,
                      const sxg::PluginBus* bus = nullptr) {
        if (is_sgp2) {
            return sgp2.render_block(frames, pcm, ratio, bus);
        }
        return native.render_block(frames, pcm, ratio, 4080, 4080, nullptr,
                                   nullptr, bus);
    }
    bool render_block(int frames, int16_t* pcm, int ratio,
                      int master_l, int master_r,
                      sxg::RenderEventCallback callback, void* context,
                      const sxg::PluginBus* bus = nullptr) {
        if (is_sgp2) {
            return sgp2.render_block(frames, pcm, ratio, bus);
        }
        return native.render_block(frames, pcm, ratio, master_l, master_r,
                                   callback, context, bus);
    }
};

void dispatch_base_short(PlaybackEngine& engine, PlaybackState& st,
                         uint8_t status, uint8_t d1, uint8_t d2) {
    if (status < 0x80 || status >= 0xF0) {
        return;
    }
    const int ch = status & 0x0F;
    const uint8_t op = status & 0xF0u;
    if (op == 0x90) {
        if (d2 == 0) {
            engine.note_off(ch, d1);
        } else {
            engine.note_on(ch, d1, d2, st.bank_msb[ch], st.bank_lsb[ch],
                           st.program[ch]);
        }
    } else if (op == 0x80) {
        engine.note_off(ch, d1);
    } else if (op == 0xC0) {
        st.program[ch] = d1 & 0x7F;
        engine.program_change(ch, d1);
    } else if (op == 0xB0) {
        engine.control_change(ch, d1, d2);
        if (d1 == 0) {
            st.bank_msb[ch] = d2 & 0x7F;
        } else if (d1 == 32) {
            st.bank_lsb[ch] = d2 & 0x7F;
        }
    } else if (op == 0xA0) {
        engine.poly_aftertouch(ch, d1, d2);
    } else if (op == 0xD0) {
        engine.channel_pressure(ch, d1);
    } else if (op == 0xE0) {
        engine.pitch_bend(ch, d1, d2);
    }
}

void dispatch_midi_message(PlaybackEngine& engine, PlaybackState& st,
                           const std::vector<uint8_t>& data) {
    if (data.empty()) {
        return;
    }
    if (data[0] == 0xFE) {
        engine.active_sensing();
        return;
    }
    if (data[0] == 0xF0 || data[0] == 0xF7) {
        const auto info = sxg::classify_sysex(data);
        auto base_long = [&]() {
            engine.sysex(data);
            if (sxg::is_reset_sysex(info)) {
                reset_state(st);
                if (info.kind == sxg::SysExKind::Gm2Reset) {
                    for (auto& x : st.bank_msb) x = 121;
                    st.bank_msb[9] = 120;
                } else if (info.kind == sxg::SysExKind::GsReset ||
                           info.kind == sxg::SysExKind::Tg300bOn) {
                    st.bank_msb[9] = engine.is_sgp2 ? 120 : 0x7F;
                }
            }
        };
        if (engine.plugins) {
            engine.plugins->process_long(
                data, [&](const std::vector<uint8_t>&) { base_long(); });
        } else {
            base_long();
        }
        return;
    }
    const uint8_t d1 = data.size() >= 2 ? data[1] : 0;
    const uint8_t d2 = data.size() >= 3 ? data[2] : 0;
    if (engine.plugins) {
        engine.plugins->process_short(
            data[0], d1, d2,
            [&](uint8_t s, uint8_t a, uint8_t b) {
                dispatch_base_short(engine, st, s, a, b);
            });
    } else {
        dispatch_base_short(engine, st, data[0], d1, d2);
    }
}
void dispatch_event(PlaybackEngine& engine, PlaybackState& st,
                    const sxg::SmfEvent& ev) {
    if (ev.kind == sxg::SmfEventKind::Midi ||
        ev.kind == sxg::SmfEventKind::SysEx) {
        dispatch_midi_message(engine, st, ev.data);
    }
}

int run_playback(const Options& opt) {
    const bool live = opt.midi_path.empty();
    const bool two_meg = opt.native_config.waveset &&
                         *opt.native_config.waveset == 2;
    const std::string meta_path = resolve_data_file(
        opt.meta_path, two_meg ? "sxgbin21.tbl" : "sxgbin41.tbl");
    const std::string wave_path = resolve_data_file(
        opt.wave_path, two_meg ? "sxgwave2.tbl" : "sxgwave4.tbl");
    const std::string wav_path =
        opt.wav_path.empty()
            ? (live ? std::string("sxg_live.native.wav") : default_wav_path(opt.midi_path))
            : opt.wav_path;

    const auto meta_bytes = sxg::read_file(meta_path);

    PlaybackEngine engine;
    engine.is_sgp2 = sxg::sgp2::is_metadata(meta_bytes);
    bool fast_midi_offline = false;
    bool plugin_mode = false;
    // Both backends keep non-owning pointers/references into their loaded
    // metadata/tables/stage-1 storage; keep those buffers alive for playback.
    std::unique_ptr<sxg::Metadata> native_meta;
    std::unique_ptr<sxg::bank::WaveBank> native_bank;
    std::unique_ptr<sxg::ParamTables> param_tables;
    std::unique_ptr<sxg::StaticTables> static_tables;
    if (engine.is_sgp2) {
        const auto wave_bytes = sxg::read_file(wave_path);
        const auto sgp2_meta = sxg::sgp2::Metadata::parse(meta_bytes);
        const int poly = opt.polyphony_set
            ? std::max(32, std::min(opt.polyphony, 64))
            : 32;
        engine.sgp2.configure(
            sgp2_meta, sxg::bank::WaveBank::from_sgp2(sgp2_meta, wave_bytes),
            opt.rate, poly);
        engine.sgp2.set_allow_extended_pitch_bend(
            opt.native_config.allow_extended_pitch_bend);
        engine.sgp2.set_xg_channel10_melodic_bank_select(
            opt.native_config.channel10_melodic_bank_select);
        engine.sgp2.set_fix_broken_legato_porta(
            opt.native_config.fix_broken_legato_porta);
        engine.sgp2.set_reverb_enabled(opt.native_config.reverb);
        engine.sgp2.set_chorus_enabled(opt.native_config.chorus);
        engine.sgp2.set_variation_enabled(opt.native_config.variation);
    } else {
        native_meta = std::make_unique<sxg::Metadata>(
            sxg::Metadata::parse(meta_bytes));
        native_bank = std::make_unique<sxg::bank::WaveBank>(
            sxg::bank::WaveBank::from_sygx50_file(*native_meta, wave_path));
        param_tables = std::make_unique<sxg::ParamTables>(
            sxg::parse_param_tables(sxg::embedded::param_tables,
                                    sxg::embedded::param_tables_size));
        static_tables = std::make_unique<sxg::StaticTables>(
            sxg::parse_static_tables(sxg::embedded::static_tables,
                                     sxg::embedded::static_tables_size));
        engine.native.configure(*param_tables, *static_tables, *native_bank,
                                native_meta.get());
        engine.native.set_sample_rate(opt.rate);
        engine.native.set_polyphony(opt.polyphony);
        engine.native.set_xg_channel10_melodic_bank_select(
            opt.native_config.channel10_melodic_bank_select);
        engine.native.set_allow_extended_pitch_bend(
            opt.native_config.allow_extended_pitch_bend);
        engine.native.set_fix_broken_legato_porta(
            opt.native_config.fix_broken_legato_porta);
        engine.native.set_lag_free_controllers(
            opt.native_config.lag_free_controllers);
        engine.native.set_reverb_enabled(opt.native_config.reverb);
        engine.native.set_chorus_enabled(opt.native_config.chorus);
        engine.native.set_variation_enabled(opt.native_config.variation);
        if (opt.native_config.mu_basic_voice_map) {
            engine.native.set_mu_basic_voice_map(
                *opt.native_config.mu_basic_voice_map);
        }
        fast_midi_offline = !live && opt.native_config.fast_midi;
        engine.native.set_fast_midi(fast_midi_offline);
    }
    if (opt.pvl_option || opt.sg_option) {
        sxg::PluginRouter::Options plugin_options;
        plugin_options.pvl_enabled = opt.pvl_option;
        plugin_options.sg_enabled = opt.sg_option;
        // The reconstructed VxD cores only clock at 44.1 kHz; the router then
        // resamples their planes to whatever rate we render at.
        plugin_options.rate_hz = 44100;
        plugin_options.output_rate_hz = opt.rate;
        plugin_options.verbose = !opt.quiet;
        plugin_options.pvl_polyphony = 8;
        plugin_options.alternate_plugin_synth_reset =
            opt.native_config.alternate_plugin_synth_reset;
        engine.plugins = std::make_unique<sxg::PluginRouter>(plugin_options);
        engine.plugins->initialize();
        plugin_mode = engine.plugins && engine.plugins->any_active();
        if (plugin_mode) {
            fast_midi_offline = false;
            engine.native.set_fast_midi(false);
        }
    }

    sxg::SmfFile smf;
    std::vector<int64_t> event_frames;
    int64_t total_frames = 0;
    int64_t live_limit_frames = -1;
    if (live) {
        if (opt.duration_seconds >= 0.0) {
            live_limit_frames = std::max<int64_t>(
                1, static_cast<int64_t>(std::llround(opt.duration_seconds * opt.rate)));
        }
    } else {
        smf = sxg::parse_smf(sxg::read_file(opt.midi_path));
        const auto times = sxg::timing_map(smf);
        event_frames.reserve(times.size());
        double last_seconds = 0.0;
        for (const auto& t : times) {
            last_seconds = std::max(last_seconds, t.seconds);
            event_frames.push_back(static_cast<int64_t>(
                std::llround(t.seconds * static_cast<double>(opt.rate))));
        }
        double total_seconds = last_seconds + std::max(0.0, opt.tail_seconds);
        if (opt.duration_seconds >= 0.0) {
            total_seconds = std::min(total_seconds, opt.duration_seconds);
        }
        total_frames = std::max<int64_t>(
            1, static_cast<int64_t>(std::llround(total_seconds * opt.rate)));
    }

    int render_block_frames = opt.block_frames;
    if (plugin_mode) {
        render_block_frames = std::min(opt.block_frames, 1024) & ~15;
        if (render_block_frames < 16) {
            render_block_frames = 16;
        }
        if (!live) {
            total_frames = (total_frames + 15) & ~int64_t(15);
        } else if (live_limit_frames >= 0) {
            live_limit_frames = (live_limit_frames + 15) & ~int64_t(15);
        }
    }

    std::string audio_error;
    int audio_device_index = -1;
    if (!opt.audio_device.empty() &&
        !resolve_audio_device_spec(opt.audio_device, audio_device_index, audio_error)) {
        std::cerr << "error: " << audio_error << "\n";
        return 1;
    }
    std::unique_ptr<sxg::AudioOutput> audio;
    if (!opt.offline) {
        audio = sxg::create_audio_output(opt.backend, opt.rate, audio_error,
                                         audio_device_index);
        if (!audio) {
            std::cerr << "error: " << audio_error << "\n";
            return 1;
        }
    }

    std::unique_ptr<sxg::MidiInput> midi_input;
    if (live) {
        std::string midi_error;
        midi_input = sxg::open_midi_input(opt.midi_device, midi_error);
        if (!midi_input) {
            std::cerr << "error: " << midi_error << "\n";
            return 1;
        }
    }

    sxg::ConsoleKeyToggle keys;
    sxg::WavLogger logger;
    sxg::PluginBus plugin_bus;
    bool logging = false;
    bool logged_any = false;
    auto start_logging = [&]() -> bool {
        if (!logger.is_open()) {
            if (!logger.open(wav_path, opt.rate)) {
                std::cerr << "error: cannot open WAV " << wav_path << "\n";
                return false;
            }
        }
        logging = true;
        logged_any = true;
        if (!opt.quiet) {
            std::cout << "[W] logging on: " << wav_path << "\n";
        }
        return true;
    };
    auto stop_logging = [&]() {
        logging = false;
        if (logger.is_open()) {
            logger.update_header();
        }
        if (!opt.quiet) {
            std::cout << "[W] logging off: " << wav_path << "\n";
        }
    };

    if ((opt.start_logging || opt.offline) && !start_logging()) {
        return 1;
    }

    if (!opt.quiet) {
        if (live) {
            std::cout << "native live playback: MIDI in " << midi_input->backend_name()
                      << ", audio out " << audio->name() << ", " << opt.rate
                      << " Hz";
            if (live_limit_frames >= 0) {
                std::cout << ", limit " << live_limit_frames / static_cast<double>(opt.rate)
                          << "s";
            }
            std::cout << "\n";
        } else {
            std::cout << "native playback: " << opt.midi_path
                      << " (" << smf.events.size() << " events, "
                      << total_frames / static_cast<double>(opt.rate)
                      << "s, " << opt.rate << " Hz, "
                      << (audio ? audio->name() : "offline") << ")\n";
        }
        std::cout << "Press W to toggle WAV logging, Q/Esc to stop.\n";
    }

    PlaybackState state;
    std::vector<int16_t> block(
        static_cast<size_t>(opt.block_frames + (fast_midi_offline ? 16 : 0)) * 2);
    std::vector<sxg::MidiInMessage> live_messages;
    size_t event_index = 0;
    int64_t rendered = 0;
    bool quit_requested = false;
    sxg::SysExAssembler fast_sysex;
    auto dispatch_fast_event = [&](const sxg::SmfEvent& ev) {
        if (ev.kind == sxg::SmfEventKind::SysEx && !ev.data.empty()) {
            fast_sysex.feed(ev.data, [&](const std::vector<uint8_t>& bytes) {
                dispatch_midi_message(engine, state, bytes);
            });
        } else {
            dispatch_event(engine, state, ev);
        }
    };

    auto continue_playing = [&]() {
        if (live) {
            return live_limit_frames < 0 || rendered < live_limit_frames;
        }
        return rendered < total_frames;
    };

    while (continue_playing()) {
        const int key = keys.poll();
        if (key == 1) {
            if (logging) {
                stop_logging();
            } else {
                start_logging();
            }
        } else if (key == 2) {
            quit_requested = true;
            break;
        }

        if (live) {
            live_messages.clear();
            midi_input->poll(live_messages);
            for (const auto& msg : live_messages) {
                dispatch_midi_message(engine, state, msg.bytes);
            }
        }

        if (audio && !audio->ready()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
            continue;
        }

        int n = render_block_frames;
        if (fast_midi_offline) {
            const int64_t remaining = total_frames - rendered;
            const int64_t step = std::max<int64_t>(
                16, static_cast<int64_t>(opt.block_frames & ~15));
            n = static_cast<int>(std::min<int64_t>(step, remaining));
            const int n_render = ((n + 15) / 16) * 16;
            struct FastPlaybackContext {
                const std::vector<sxg::SmfEvent>& events;
                const std::vector<int64_t>& event_frames;
                size_t& event_index;
                int64_t block_base;
                decltype(dispatch_fast_event)& dispatch_event;
            };
            FastPlaybackContext ctx{smf.events, event_frames, event_index,
                                    rendered, dispatch_fast_event};
            auto callback = [](void* context, int64_t local_offset) {
                FastPlaybackContext& c =
                    *static_cast<FastPlaybackContext*>(context);
                const int64_t frame = c.block_base + local_offset;
                while (c.event_index < c.events.size() &&
                       c.event_index < c.event_frames.size() &&
                       c.event_frames[c.event_index] <= frame) {
                    c.dispatch_event(c.events[c.event_index]);
                    ++c.event_index;
                }
            };
            engine.render_block(n_render, block.data(), 4, 4080, 4080,
                                callback, &ctx, nullptr);
        } else {
            if (!live) {
                if (plugin_mode) {
                    const int64_t remaining = total_frames - rendered;
                    const int64_t n64 = std::min<int64_t>(
                        static_cast<int64_t>(render_block_frames), remaining);
                    n = static_cast<int>(std::max<int64_t>(16, n64));
                    // Match the original plugin player: dispatch events whose
                    // block-end time has been reached at the block start.
                    while (event_index < smf.events.size() &&
                           event_index < event_frames.size() &&
                           event_frames[event_index] < rendered + n) {
                        dispatch_event(engine, state, smf.events[event_index]);
                        ++event_index;
                    }
                } else {
                    while (event_index < smf.events.size() &&
                           event_index < event_frames.size() &&
                           event_frames[event_index] <= rendered) {
                        dispatch_event(engine, state, smf.events[event_index]);
                        ++event_index;
                    }
                    int64_t next_event_frame = total_frames;
                    if (event_index < event_frames.size()) {
                        next_event_frame = std::min(next_event_frame,
                                                    event_frames[event_index]);
                    }
                    const int64_t until_event = next_event_frame - rendered;
                    const int64_t remaining = total_frames - rendered;
                    const int64_t n64 = std::min<int64_t>(
                        {static_cast<int64_t>(render_block_frames), remaining,
                         until_event > 0 ? until_event
                                         : static_cast<int64_t>(render_block_frames)});
                    n = static_cast<int>(std::max<int64_t>(1, n64));
                }
            } else if (live_limit_frames >= 0 &&
                       rendered + n > live_limit_frames) {
                const int64_t remaining = live_limit_frames - rendered;
                if (plugin_mode) {
                    n = static_cast<int>(std::max<int64_t>(
                        16, std::min<int64_t>(render_block_frames, remaining)));
                } else {
                    n = static_cast<int>(std::max<int64_t>(1, remaining));
                }
            }

            if (engine.plugins && engine.plugins->any_active()) {
                engine.plugins->render_bus(plugin_bus, n);
                engine.render_block(n, block.data(), 4, &plugin_bus);
            } else {
                engine.render_block(n, block.data(), 4);
            }
        }
        if (audio) {
            while (!audio->submit(block.data(), n)) {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        }
        if (logging) {
            logger.write(block.data(), n);
        }
        rendered += n;
    }

    if (fast_midi_offline) {
        while (event_index < smf.events.size() &&
               event_index < event_frames.size() &&
               event_frames[event_index] <= rendered) {
            dispatch_fast_event(smf.events[event_index]);
            ++event_index;
        }
        fast_sysex.flush([&](const std::vector<uint8_t>& bytes) {
            dispatch_midi_message(engine, state, bytes);
        });
    }
    if (audio) {
        audio->drain();
    }
    if (logger.is_open()) {
        logger.close();
    }
    if (!opt.quiet) {
        std::cout << (quit_requested ? "\nstopped" : "\ndone")
                  << " at " << rendered / static_cast<double>(opt.rate)
                  << "s\n";
        if (logged_any) {
            std::cout << "WAV: " << wav_path << "\n";
        }
    }
    return 0;
}

}  // namespace

int main(int argc, char** argv) {
    try {
        Options opt;
        if (!parse_args(argc, argv, opt)) {
            return usage();
        }
        if (opt.list_devices) {
            std::string midi_error;
            const auto midis = sxg::list_midi_inputs(&midi_error);
            std::cout << "MIDI inputs (0-based index):\n";
            if (midis.empty()) {
                std::cout << "  (none)\n";
            }
            for (const auto& dev : midis) {
                std::cout << "  " << dev.index << ": " << dev.name << "\n";
            }
            std::cout << "\nAudio outputs (stereo, 0-based index):\n";
            std::string audio_error;
            const auto outputs = sxg::list_audio_outputs(&audio_error);
            if (outputs.empty()) {
                std::cout << "  (none)\n";
            }
            for (const auto& dev : outputs) {
                std::cout << "  " << dev.index << ": " << dev.name;
                if (dev.is_default) std::cout << " *default*";
                std::cout << "\n";
            }
            return 0;
        }
        if (opt.list_midi) {
            std::string error;
            const auto devices = sxg::list_midi_inputs(&error);
            if (devices.empty()) {
                if (!error.empty()) {
                    std::cerr << "error: " << error << "\n";
                } else {
                    std::cout << "no MIDI input devices found\n";
                }
                return 1;
            }
            for (const auto& dev : devices) {
                std::cout << dev.index << ": " << dev.name << "\n";
            }
            return 0;
        }
        if (!load_native_playback_config(opt)) {
            return 1;
        }
        return run_playback(opt);
    } catch (const std::exception& exc) {
        std::cerr << "error: " << exc.what() << "\n";
        return 1;
    }
}
