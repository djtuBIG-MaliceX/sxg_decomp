// Native 32-bit C++ player for the ORIGINAL S-YXG50 WDM driver image.
//
// Unlike the native-engine player, this executable maps the original
// sxgxgwdm.sys PE image into the current 32-bit process and calls its
// command dispatcher directly. It does not use Unicorn or a Python process.

#if defined(SXG_DIRECT_ORIGINAL)
#include "sxg_engine.hpp"
#include "sxg_plugin_engine.hpp"
#else
#include "sxg_worker_client.hpp"
#endif
#include "sxg_config.hpp"
#include "sxg_worker_protocol.hpp"

#include "sxg_audio.hpp"
#include "sxg_console_key.hpp"
#include "sxg_midi_in.hpp"
#include "sxg_smf.hpp"
#include "sxg_sysex.hpp"
#include "sxg_wav.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <thread>
#include <utility>
#include <vector>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

namespace worker = sxg::worker;

namespace {

struct Options {
    std::string midi_path;
    std::string driver_path;
    std::string meta_path;
    std::string wave_path;
    std::string wav_path;
    std::string config_path;
    std::string pvl_driver_path;
    std::string sg_driver_path;
    std::string backend = "auto";
    int rate = 44100;
    int block_frames = 512;
    int polyphony = 512;
    int cpu_limit = 90;
    bool reverb = true;
    bool chorus = true;
    bool variation = true;
    double tail_seconds = 2.0;
    double duration_seconds = -1.0;
    bool start_logging = false;
    bool quiet = false;
    bool pvl_enabled = false;
    bool sg_enabled = false;
    bool pvl_cli_set = false;
    bool sg_cli_set = false;
    bool pvl_driver_cli_set = false;
    bool sg_driver_cli_set = false;
    bool list_midi = false;
    bool list_devices = false;
    bool offline = false;
    int midi_device = -1;
};

int usage() {
    std::cerr
        << "usage: sxg_original_play [options] [song.mid]\n"
        << "       sxg_original_play --list-midi\n"
        << "       sxg_original_play --list-devices\n"
        << "\n"
        << "32-bit C++ player that maps and executes the original WDM or Win9x VxD.\n"
        << "With no MIDI file it opens a live MIDI input device.\n"
        << "  --driver PATH      WDM sxgxgwdm.sys or Win9x Sxgxgknl.vxd\n"
        << "                     (a .vxd selects direct VxD playback; default:\n"
        << "                     [original] driver from config.ini, else sxgxgwdm.sys)\n"
        << "  --meta PATH        metadata table (default: sxgbin41.tbl)\n"
        << "  --wave PATH        wave table (default: sxgwave4.tbl)\n"
        << "  --rate HZ          11025, 22050 or 44100 (default: 44100)\n"
        << "  --poly N           polyphony, 32..512 (default: 512)\n"
        << "  --cpuload N        CPU limit, 40..90 (default: 90)\n"
        << "  --no-reverb / --no-chorus / --no-variation\n"
        << "  --block FRAMES     render block size, 64..4096 (default: 512)\n"
        << "  --tail SEC         seconds after last MIDI event (default: 2)\n"
        << "  --duration SEC     stop after SEC seconds\n"
        << "  --backend NAME     auto, waveout, audioqueue, alsa or null\n"
        << "  --config PATH      config.ini path (default: discover config.ini)\n"
        << "                     [original] driver = Sxgxgknl.vxd selects the Win9x VxD;\n"
        << "                     shared meta_bank/wave_bank default to the 4 MB tables.\n"
        << "  --pvl / --no-pvl   enable/disable PVL Sxgpvknl.vxd plugin playback\n"
        << "  --sg / --no-sg     enable/disable SG sxgsgknl.vxd plugin playback\n"
        << "  --pvl-driver PATH  Sxgpvknl.vxd path\n"
        << "  --sg-driver PATH   sxgsgknl.vxd path\n"
        << "  --wav PATH         WAV target for the W toggle\n"
        << "  --start-logging    begin WAV logging immediately\n"
        << "  --offline          render as fast as possible to WAV (no realtime audio)\n"
        << "  --list-midi        list available MIDI inputs and exit\n"
        << "  --list-devices     list audio outputs and MIDI inputs and exit\n"
        << "  --midi-device N    live MIDI input device index\n"
        << "  --quiet            suppress progress output\n"
        << "  --help             show this help\n"
        << "\nDuring playback: W toggles WAV logging, Q/Esc stops.\n";
    return 2;
}

bool file_exists(const std::filesystem::path& p) {
    std::error_code ec;
    return std::filesystem::is_regular_file(p, ec);
}

std::vector<uint8_t> read_bytes(const std::string& path) {
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in) {
        throw std::runtime_error("cannot open " + path);
    }
    const auto end = in.tellg();
    if (end <= 0) {
        throw std::runtime_error("empty file " + path);
    }
    std::vector<uint8_t> data(static_cast<size_t>(end));
    in.seekg(0);
    in.read(reinterpret_cast<char*>(data.data()), end);
    if (!in) {
        throw std::runtime_error("cannot read " + path);
    }
    return data;
}

std::string resolve_file(const std::string& explicit_path,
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

std::string default_wav_path(const std::string& midi_path, bool live) {
    if (live) {
        return "sxg_original_live.wav";
    }
    std::filesystem::path p(midi_path);
    const std::string stem = p.stem().string();
    p.replace_filename(stem + ".original.wav");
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
        } else if (arg == "--driver") {
            const char* v = need_value("--driver");
            if (!v) return false;
            opt.driver_path = v;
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
        } else if (arg == "--config") {
            const char* v = need_value("--config");
            if (!v) return false;
            opt.config_path = v;
        } else if (arg == "--pvl") {
            opt.pvl_enabled = true;
            opt.pvl_cli_set = true;
        } else if (arg == "--no-pvl") {
            opt.pvl_enabled = false;
            opt.pvl_cli_set = true;
        } else if (arg == "--sg") {
            opt.sg_enabled = true;
            opt.sg_cli_set = true;
        } else if (arg == "--no-sg") {
            opt.sg_enabled = false;
            opt.sg_cli_set = true;
        } else if (arg == "--pvl-driver") {
            const char* v = need_value("--pvl-driver");
            if (!v) return false;
            opt.pvl_driver_path = v;
            opt.pvl_driver_cli_set = true;
        } else if (arg == "--sg-driver") {
            const char* v = need_value("--sg-driver");
            if (!v) return false;
            opt.sg_driver_path = v;
            opt.sg_driver_cli_set = true;
        } else if (arg == "--rate") {
            const char* v = need_value("--rate");
            if (!v) return false;
            opt.rate = std::stoi(v);
        } else if (arg == "--poly") {
            const char* v = need_value("--poly");
            if (!v) return false;
            opt.polyphony = std::stoi(v);
        } else if (arg == "--cpuload") {
            const char* v = need_value("--cpuload");
            if (!v) return false;
            opt.cpu_limit = std::stoi(v);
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
        } else if (arg == "--no-reverb") {
            opt.reverb = false;
        } else if (arg == "--no-chorus") {
            opt.chorus = false;
        } else if (arg == "--no-variation") {
            opt.variation = false;
        } else if (arg == "--start-logging") {
            opt.start_logging = true;
        } else if (arg == "--offline") {
            opt.offline = true;
        } else if (arg == "--quiet") {
            opt.quiet = true;
        } else if (arg == "--list-midi") {
            opt.list_midi = true;
        } else if (arg == "--list-devices") {
            opt.list_devices = true;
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
    if (opt.rate != 11025 && opt.rate != 22050 && opt.rate != 44100) {
        std::cerr << "error: unsupported sample rate " << opt.rate << "\n";
        return false;
    }
    opt.polyphony = std::max(32, std::min(512, opt.polyphony));
    opt.cpu_limit = std::max(40, std::min(90, opt.cpu_limit));
    opt.block_frames = std::max(64, std::min(4096, opt.block_frames));
    return true;
}

std::string resolve_plugin_driver(const sxg::NativeConfig& config,
                                  const std::optional<std::string>& config_value,
                                  const char* default_filename) {
    if (config_value) {
        return sxg::resolve_native_config_path(config, *config_value).string();
    }
    return resolve_file("", default_filename);
}

void apply_configuration(Options& opt) {
    std::optional<std::filesystem::path> config_file;
    if (!opt.config_path.empty()) {
        const std::filesystem::path path(opt.config_path);
        if (!file_exists(path)) {
            throw std::runtime_error("config file not found: " +
                                     opt.config_path);
        }
        config_file = path;
    } else {
        config_file = sxg::find_native_config_file(
            sxg::native_executable_directory());
    }
    sxg::NativeConfig config;
    if (config_file) {
        std::string error;
        if (!sxg::load_native_config(*config_file, config, &error)) {
            throw std::runtime_error("cannot load config " +
                                     config_file->string() + ": " + error);
        }
    }
    if (opt.driver_path.empty() && config.original_driver &&
        !config.original_driver->empty()) {
        opt.driver_path = sxg::resolve_native_config_path(
                              config, *config.original_driver)
                              .string();
    }
    if (opt.meta_path.empty() && config.meta_bank &&
        !config.meta_bank->empty()) {
        opt.meta_path =
            sxg::resolve_native_config_path(config, *config.meta_bank).string();
    }
    if (opt.wave_path.empty() && config.wave_bank &&
        !config.wave_bank->empty()) {
        opt.wave_path =
            sxg::resolve_native_config_path(config, *config.wave_bank).string();
    }
    if (!opt.pvl_cli_set) {
        opt.pvl_enabled = config.pvl;
    }
    if (!opt.sg_cli_set) {
        opt.sg_enabled = config.sg;
    }
    if (!opt.pvl_driver_cli_set) {
        opt.pvl_driver_path = resolve_plugin_driver(
            config, config.pvl_driver, "Sxgpvknl.vxd");
    }
    if (!opt.sg_driver_cli_set) {
        opt.sg_driver_path = resolve_plugin_driver(
            config, config.sg_driver, "sxgsgknl.vxd");
    }
}

int run_playback(const Options& opt_in) {
    Options opt = opt_in;
    apply_configuration(opt);
    const bool live = opt.midi_path.empty();
    const std::string driver_path = resolve_file(opt.driver_path, "sxgxgwdm.sys");
    const std::string meta_path = resolve_file(opt.meta_path, "sxgbin41.tbl");
    const std::string wave_path = resolve_file(opt.wave_path, "sxgwave4.tbl");
    const std::string wav_path = opt.wav_path.empty()
        ? default_wav_path(opt.midi_path, live)
        : opt.wav_path;

#if defined(SXG_DIRECT_ORIGINAL)
    auto base = sxg::open_original_synth(driver_path);
    sxg::PluginOptions plugin_options;
    plugin_options.pvl_enabled = opt.pvl_enabled;
    plugin_options.sg_enabled = opt.sg_enabled;
    plugin_options.pvl_driver = opt.pvl_driver_path;
    plugin_options.sg_driver = opt.sg_driver_path;
    plugin_options.rate_hz = opt.rate;
    plugin_options.verbose = !opt.quiet;
    std::unique_ptr<sxg::OriginalSynth> engine;
#ifdef _WIN32
    if (plugin_options.pvl_enabled || plugin_options.sg_enabled) {
        engine = std::make_unique<sxg::CompositeEngine>(
            std::move(base), std::move(plugin_options));
    } else {
        engine = std::move(base);
    }
#else
    (void)plugin_options;
    engine = std::move(base);
#endif
    engine->configure(meta_path, wave_path, opt.rate, opt.polyphony,
                      opt.cpu_limit, opt.reverb, opt.chorus, opt.variation);
    auto send_message = [&](const std::vector<uint8_t>& data) {
        if (data.empty()) return;
        const uint8_t status = data[0];
        if (status == 0xF0 || status == 0xF7) {
            engine->push_long(data);
        } else if (status >= 0x80 && status < 0xF0) {
            engine->push_short(status,
                               data.size() > 1 ? data[1] : 0,
                               data.size() > 2 ? data[2] : 0);
        }
    };
    auto render_block = [&](int16_t* pcm, int frames) {
        engine->render(pcm, frames);
    };
#else
    std::vector<sxg::WorkerArg> worker_args = {
        {driver_path, true},
        {meta_path, true},
        {wave_path, true},
        {std::to_string(opt.rate), false},
        {std::to_string(opt.polyphony), false},
        {std::to_string(opt.cpu_limit), false},
        {opt.reverb ? "1" : "0", false},
        {opt.chorus ? "1" : "0", false},
        {opt.variation ? "1" : "0", false},
        {opt.pvl_enabled ? "1" : "0", false},
        {opt.sg_enabled ? "1" : "0", false},
        {opt.pvl_driver_path, true},
        {opt.sg_driver_path, true},
    };
    sxg::WorkerClient worker("sxg_original_worker", worker_args);
    auto send_message = [&](const std::vector<uint8_t>& data) {
        worker.send_event(data, 0);
    };
    auto render_block = [&](int16_t* pcm, int frames) {
        worker.render(frames, pcm);
    };
#endif

    sxg::SmfFile smf;
    std::vector<double> event_seconds;
    int64_t total_frames = 0;
    int64_t live_limit_frames = -1;
    if (live) {
        if (opt.duration_seconds >= 0.0) {
            live_limit_frames = std::max<int64_t>(
                1, static_cast<int64_t>(std::llround(opt.duration_seconds * opt.rate)));
        }
    } else {
        const auto bytes = read_bytes(opt.midi_path);
        smf = sxg::parse_smf(bytes);
        const auto times = sxg::timing_map(smf);
        event_seconds.reserve(times.size());
        double last_seconds = 0.0;
        for (const auto& t : times) {
            last_seconds = std::max(last_seconds, t.seconds);
            event_seconds.push_back(t.seconds);
        }
        double total_seconds = last_seconds + std::max(0.0, opt.tail_seconds);
        if (opt.duration_seconds >= 0.0) {
            total_seconds = std::min(total_seconds, opt.duration_seconds);
        }
        total_frames = std::max<int64_t>(
            1, static_cast<int64_t>(std::llround(total_seconds * opt.rate)));
    }

    std::unique_ptr<sxg::AudioOutput> audio;
    if (!opt.offline) {
        std::string audio_error;
        audio = sxg::create_audio_output(opt.backend, opt.rate, audio_error);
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
            std::cout << "original driver playback: MIDI in "
                      << midi_input->backend_name() << ", audio out "
                      << (audio ? audio->name() : "offline") << ", "
                      << opt.rate << " Hz";
            if (live_limit_frames >= 0) {
                std::cout << ", limit "
                          << live_limit_frames / static_cast<double>(opt.rate) << "s";
            }
            std::cout << "\n";
        } else {
            std::cout << "original driver playback: " << opt.midi_path
                      << " (" << smf.events.size() << " events, "
                      << total_frames / static_cast<double>(opt.rate)
                      << "s, " << opt.rate << " Hz, "
                      << (audio ? audio->name() : "offline") << ")\n";
        }
        std::cout << "Press W to toggle WAV logging, Q/Esc to stop.\n";
    }

    std::vector<int16_t> block(static_cast<size_t>(opt.block_frames) * 2);
    std::vector<sxg::MidiInMessage> live_messages;
    size_t event_index = 0;
    int64_t rendered = 0;
    bool quit_requested = false;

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
            if (!live_messages.empty()) {
                for (const auto& msg : live_messages) {
                    send_message(msg.bytes);
                }
            }
        }

        if (audio && !audio->ready()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
            continue;
        }

        int n = opt.block_frames;
        if (!live) {
            const int64_t remaining = total_frames - rendered;
            n = static_cast<int>(std::max<int64_t>(
                1, std::min<int64_t>(opt.block_frames, remaining)));
            const double block_end_seconds =
                static_cast<double>(rendered + n) / static_cast<double>(opt.rate);
            while (event_index < smf.events.size() &&
                   event_index < event_seconds.size() &&
                   event_seconds[event_index] < block_end_seconds) {
                const auto& ev = smf.events[event_index];
                if (ev.kind == sxg::SmfEventKind::Midi ||
                    ev.kind == sxg::SmfEventKind::SysEx) {
                    send_message(ev.data);
                }
                ++event_index;
            }
        } else if (live_limit_frames >= 0 &&
                   rendered + n > live_limit_frames) {
            n = static_cast<int>(std::max<int64_t>(1, live_limit_frames - rendered));
        }

        render_block(block.data(), n);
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

    if (audio) {
        audio->drain();
    }
    if (logger.is_open()) {
        logger.close();
    }
    if (!opt.quiet) {
        std::cout << (quit_requested ? "\nstopped" : "\ndone")
                  << " at " << rendered / static_cast<double>(opt.rate) << "s\n";
        if (logged_any) {
            std::cout << "WAV: " << wav_path << "\n";
        }
    }
    return 0;
}

}  // namespace

#if defined(SXG_DIRECT_ORIGINAL)
static int run_original_worker(int argc, char** argv) {
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#endif
    if (argc < 10) {
        worker::write_status_error(stdout, "missing original worker arguments");
        return 2;
    }
    try {
        auto base = sxg::open_original_synth(argv[1]);
        const bool pvl_enabled =
            argc > 10 && std::string(argv[10]) == "1";
        const bool sg_enabled =
            argc > 11 && std::string(argv[11]) == "1";
        sxg::PluginOptions plugin_options;
        plugin_options.pvl_enabled = pvl_enabled;
        plugin_options.sg_enabled = sg_enabled;
        plugin_options.pvl_driver = argc > 12 ? argv[12] : "";
        plugin_options.sg_driver = argc > 13 ? argv[13] : "";
        plugin_options.rate_hz = std::stoi(argv[4]);
        std::unique_ptr<sxg::OriginalSynth> engine;
#ifdef _WIN32
        if (pvl_enabled || sg_enabled) {
            engine = std::make_unique<sxg::CompositeEngine>(
                std::move(base), std::move(plugin_options));
        } else {
            engine = std::move(base);
        }
#else
        (void)plugin_options;
        engine = std::move(base);
#endif
        engine->configure(argv[2], argv[3], std::stoi(argv[4]),
                          std::stoi(argv[5]), std::stoi(argv[6]),
                          std::string(argv[7]) != "0",
                          std::string(argv[8]) != "0",
                          std::string(argv[9]) != "0");
        if (!worker::write_status_ok(stdout)) return 1;
        for (;;) {
            uint8_t command = 0;
            if (!worker::read_u8(stdin, command)) break;
            if (command == worker::kCommandEvent) {
                int32_t delta = 0;
                uint32_t length = 0;
                if (!worker::read_i32(stdin, delta) ||
                    !worker::read_u32(stdin, length) || length > (1u << 24)) {
                    worker::write_status_error(stdout, "bad event command");
                    return 1;
                }
                std::vector<uint8_t> data(length);
                if (length > 0 && !worker::read_exact(stdin, data.data(), length)) {
                    worker::write_status_error(stdout, "truncated event command");
                    return 1;
                }
                if (!data.empty()) {
                    const uint8_t status = data[0];
                    if (status == 0xF0 || status == 0xF7) {
                        engine->push_long(data);
                    } else if (status >= 0x80 && status < 0xF0) {
                        engine->push_short(status,
                                           data.size() > 1 ? data[1] : 0,
                                           data.size() > 2 ? data[2] : 0);
                    }
                }
                if (!worker::write_status_ok(stdout)) return 1;
            } else if (command == worker::kCommandRender) {
                uint32_t frames = 0;
                if (!worker::read_u32(stdin, frames) ||
                    frames == 0 || frames > (1u << 20)) {
                    worker::write_status_error(stdout, "bad render command");
                    return 1;
                }
                std::vector<int16_t> pcm(static_cast<size_t>(frames) * 2);
                engine->render(pcm.data(), static_cast<int>(frames));
                if (!worker::write_status_ok(stdout) ||
                    !worker::write_exact(stdout, pcm.data(), pcm.size() * sizeof(int16_t))) {
                    return 1;
                }
            } else if (command == worker::kCommandClose) {
                worker::write_status_ok(stdout);
                return 0;
            } else {
                worker::write_status_error(stdout, "unknown worker command");
                return 1;
            }
        }
        return 0;
    } catch (const std::exception& exc) {
        worker::write_status_error(stdout, exc.what());
        return 1;
    }
}
#endif

int main(int argc, char** argv) {
#if defined(SXG_WORKER_ONLY) && defined(SXG_DIRECT_ORIGINAL)
    return run_original_worker(argc, argv);
#elif defined(SXG_DIRECT_ORIGINAL)
    if (argc >= 2 && std::string(argv[1]) == "--worker") {
        return run_original_worker(argc - 1, argv + 1);
    }
#endif
    try {
        Options opt;
        if (!parse_args(argc, argv, opt)) {
            return usage();
        }
        if (opt.list_devices) {
            std::string midi_error;
            const auto midis = sxg::list_midi_inputs(&midi_error);
            std::cout << "MIDI inputs (0-based index):\n";
            if (midis.empty()) std::cout << "  (none)\n";
            for (const auto& dev : midis) {
                std::cout << "  " << dev.index << ": " << dev.name << "\n";
            }
            std::cout << "\nAudio outputs (stereo, 0-based index):\n";
            std::string audio_error;
            const auto outputs = sxg::list_audio_outputs(&audio_error);
            if (outputs.empty()) std::cout << "  (none)\n";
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
        return run_playback(opt);
    } catch (const std::exception& exc) {
        std::cerr << "error: " << exc.what() << "\n";
        return 1;
    }
}
