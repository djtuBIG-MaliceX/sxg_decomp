#include "sxg_rom.hpp"
#include "sxg_smf.hpp"
#include "sxg_config.hpp"
#include "sxg_midi_state.hpp"
#include "sxg_sysex.hpp"
#include "sxg_voice.hpp"
#include "sxg_engine.hpp"
#include "sxg_tables.hpp"

#include <cmath>
#include <cstring>
#include <fstream>

#include <iomanip>
#include <iostream>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace {

int usage() {
    std::cerr << "usage:\n"
              << "  sxg_native_tool rom-info <sxgbinN.tbl>\n"
              << "  sxg_native_tool rom-decode <meta.tbl> <wave_or_upcm> <out.bin> "
                 "[auto|encrypted|stage1|plain|upcm]\n"
              << "  sxg_native_tool smf-info <song.mid>\n"
              << "  sxg_native_tool sys-decode <sxgmasys.tbl> <out.bin>\n"
              << "  sxg_native_tool prevoice <sxgbinN.tbl> <mode> <bank_msb> <bank_lsb> "
                 "<program> <note>\n"
              << "  sxg_native_tool sysex-info <song.mid>\n"
              << "  sxg_native_tool midi-state <song.mid>\n"
              << "  sxg_native_tool native-render <sxgbin4.tbl> <sxgwave4.tbl> "
                 "<song.mid> <out.wav> [rate] [--fast-midi]\n";
    return 2;
}

int cmd_rom_info(const std::string& meta_path) {
    const auto meta = sxg::Metadata::parse(sxg::read_file(meta_path));
    size_t eight = 0;
    size_t sixteen = 0;
    for (const auto& rec : meta.records) {
        if (rec.is_8bit()) {
            ++eight;
        } else {
            ++sixteen;
        }
    }
    std::cout << "metadata: " << meta_path << "\n";
    std::cout << "  magic: " << meta.magic << "\n";
    std::cout << "  layout: " << (meta.big_layout ? "big" : "classic") << "\n";
    std::cout << "  wave: " << meta.wave_name << "\n";
    std::cout << "  records: " << meta.records.size()
              << " (8-bit " << eight << ", 16-bit " << sixteen << ")\n";
    std::cout << "  sections:";
    for (auto s : meta.section_sizes) {
        std::cout << ' ' << s;
    }
    std::cout << "\n";
    return 0;
}

int cmd_rom_decode(const std::string& meta_path, const std::string& wave_path,
                   const std::string& out_path, const std::string& format) {
    const auto meta = sxg::Metadata::parse(sxg::read_file(meta_path));
    const auto wave = sxg::read_file(wave_path);
    const auto decoded = sxg::decode_wave(meta, wave, format);
    sxg::write_file(out_path, decoded.bytes);
    std::cout << "input format: " << decoded.effective_format << "\n";
    std::cout << "wave in: " << wave_path << " (" << wave.size() << " bytes)\n";
    std::cout << "wave out: " << out_path << " (" << decoded.bytes.size() << " bytes)\n";
    return 0;
}

int cmd_smf_info(const std::string& midi_path) {
    const auto smf = sxg::parse_smf(sxg::read_file(midi_path));
    const auto times = sxg::timing_map(smf);
    size_t midi = 0;
    size_t sysex = 0;
    size_t tempo = 0;
    size_t meta = 0;
    for (const auto& ev : smf.events) {
        switch (ev.kind) {
            case sxg::SmfEventKind::Midi: ++midi; break;
            case sxg::SmfEventKind::SysEx: ++sysex; break;
            case sxg::SmfEventKind::Tempo: ++tempo; break;
            case sxg::SmfEventKind::Meta: ++meta; break;
        }
    }
    const double duration = times.empty() ? 0.0 : times.back().seconds;
    std::cout << "SMF format " << smf.format << ", " << smf.events.size()
              << " events, " << midi << " midi, " << sysex << " sysex, "
              << tempo << " tempo, " << meta << " meta, division " << smf.division
              << ", duration " << duration << "s\n";
    return 0;
}

int cmd_midi_state(const std::string& midi_path) {
    const auto smf = sxg::parse_smf(sxg::read_file(midi_path));
    sxg::MidiState state;
    for (const auto& ev : smf.events) {
        state.handle_smf_event(ev);
    }
    size_t active = 0;
    for (int ch = 0; ch < 16; ++ch) {
        for (int note = 0; note < 128; ++note) {
            active += state.active_notes[ch][note] != 0 ? 1 : 0;
        }
    }
    std::cout << "notes: on=" << state.note_on << " off=" << state.note_off
              << " active=" << active << "\n";
    std::cout << "cc=" << state.cc_events << " sysex=" << state.sysex_events
              << " xg_params=" << state.xg_parameter_events
              << " xg_resets=" << state.xg_resets
              << " gm_resets=" << state.gm_resets
              << " gs_resets=" << state.gs_resets << "\n";
    for (size_t ch = 0; ch < 16; ++ch) {
        const auto& p = state.parts[ch];
        if (p.bank_msb || p.bank_lsb || p.program || p.volume != 100 ||
            p.expression != 127 || p.pan != 64 || p.modulation != 0) {
            std::cout << "ch" << ch << ": bank=" << unsigned(p.bank_msb) << "/"
                      << unsigned(p.bank_lsb) << " prog=" << unsigned(p.program)
                      << " vol=" << unsigned(p.volume)
                      << " expr=" << unsigned(p.expression)
                      << " pan=" << unsigned(p.pan)
                      << " mod=" << unsigned(p.modulation)
                      << " rev=" << unsigned(p.reverb_send)
                      << " cho=" << unsigned(p.chorus_send)
                      << " var=" << unsigned(p.variation_send) << "\n";
        }
    }
    return 0;
}

int cmd_sysex_info(const std::string& midi_path) {
    const auto smf = sxg::parse_smf(sxg::read_file(midi_path));
    std::map<std::string, size_t> sysex_counts;
    std::map<std::string, size_t> cc_counts;
    size_t sysex_total = 0;
    size_t cc_total = 0;
    for (const auto& ev : smf.events) {
        if (ev.kind == sxg::SmfEventKind::SysEx) {
            const auto info = sxg::classify_sysex(ev.data);
            ++sysex_total;
            ++sysex_counts[sxg::sysex_kind_name(info.kind)];
        } else if (ev.kind == sxg::SmfEventKind::Midi && !ev.data.empty() &&
                   (ev.data[0] & 0xF0u) == 0xB0u && ev.data.size() >= 2) {
            const auto role = sxg::cc_role(ev.data[1]);
            ++cc_total;
            ++cc_counts[sxg::cc_role_name(role)];
        }
    }
    std::cout << "SysEx: " << sysex_total << " total";
    for (const auto& [name, count] : sysex_counts) {
        std::cout << ", " << name << "=" << count;
    }
    std::cout << "\nCC: " << cc_total << " total";
    for (const auto& [name, count] : cc_counts) {
        std::cout << ", " << name << "=" << count;
    }
    std::cout << "\n";
    return 0;
}

int cmd_prevoice(const std::string& meta_path, const std::string& mode_s,
                  const std::string& msb_s, const std::string& lsb_s,
                  const std::string& prog_s, const std::string& note_s) {
    const auto meta = sxg::Metadata::parse(sxg::read_file(meta_path));
    const unsigned mode = std::stoul(mode_s, nullptr, 0);
    const unsigned msb = std::stoul(msb_s, nullptr, 0);
    const unsigned lsb = std::stoul(lsb_s, nullptr, 0);
    const unsigned prog = std::stoul(prog_s, nullptr, 0);
    const unsigned note = std::stoul(note_s, nullptr, 0);
    sxg::PreVoiceInfo pv;
    const uint8_t* pre = sxg::find_prevoice(meta, static_cast<uint8_t>(mode),
                                            static_cast<uint8_t>(msb),
                                            static_cast<uint8_t>(lsb),
                                            static_cast<uint8_t>(prog), &pv);
    if (pre == nullptr) {
        std::cout << "prevoice none\n";
        return 1;
    }
    const size_t off = static_cast<size_t>(pre - meta.bytes.data());
    std::cout << "prevoice offset=0x" << std::hex << off << std::dec
              << " id=" << static_cast<unsigned>(pv.id)
              << " flags=0x" << std::hex << static_cast<unsigned>(pv.flags) << std::dec
              << " elements=" << pv.element_count << "\n";
    const uint8_t* elem = sxg::prevoice_element(pv, 0);
    if (elem == nullptr) {
        std::cout << "element 0 none\n";
        return 1;
    }
    std::cout << "element0 offset=0x" << std::hex
              << static_cast<size_t>(elem - meta.bytes.data()) << std::dec
              << " sample_sel=" << static_cast<unsigned>(elem[0])
              << " key=" << static_cast<unsigned>(elem[1]) << "-"
              << static_cast<unsigned>(elem[2])
              << " vel=" << static_cast<unsigned>(elem[3]) << "-"
              << static_cast<unsigned>(elem[4]) << "\n";
    const auto* rec = sxg::find_sample_record(meta, elem, static_cast<uint8_t>(note));
    if (rec == nullptr) {
        std::cout << "sample none\n";
        return 1;
    }
    const size_t rec_index = static_cast<size_t>(rec - meta.records.data());
    std::cout << "sample record=" << rec_index
              << " depth=" << (rec->is_8bit() ? 8 : 16)
              << " start=0x" << std::hex << rec->start_signed() << std::dec
              << " end=0x" << std::hex << rec->end() << std::dec
              << " anchor=0x" << std::hex << rec->anchor << std::dec
              << " key=" << static_cast<unsigned>(rec->key_low) << "-"
              << static_cast<unsigned>(rec->key_high) << "\n";
    return 0;
}

int cmd_sys_decode(const std::string& in_path, const std::string& out_path) {
    const auto raw = sxg::read_file(in_path);
    const auto decoded = sxg::decode_sxgmasys(raw);
    sxg::write_file(out_path, decoded);
    std::cout << "wrote " << out_path << " (" << decoded.size() << " bytes)\n";
    return 0;
}

void write_wav_header(std::ofstream& out, uint32_t frames, uint32_t rate) {
    const uint32_t data_bytes = frames * 4;
    const uint32_t riff_size = 36 + data_bytes;
    out.write("RIFF", 4);
    out.write(reinterpret_cast<const char*>(&riff_size), 4);
    out.write("WAVEfmt ", 8);
    const uint32_t fmt_size = 16;
    const uint16_t audio_format = 1;
    const uint16_t channels = 2;
    const uint16_t bits = 16;
    const uint32_t byte_rate = rate * 4;
    const uint16_t block_align = 4;
    out.write(reinterpret_cast<const char*>(&fmt_size), 4);
    out.write(reinterpret_cast<const char*>(&audio_format), 2);
    out.write(reinterpret_cast<const char*>(&channels), 2);
    out.write(reinterpret_cast<const char*>(&rate), 4);
    out.write(reinterpret_cast<const char*>(&byte_rate), 4);
    out.write(reinterpret_cast<const char*>(&block_align), 2);
    out.write(reinterpret_cast<const char*>(&bits), 2);
    out.write("data", 4);
    out.write(reinterpret_cast<const char*>(&data_bytes), 4);
}

int cmd_native_render(const std::string& meta_path, const std::string& wave_path,
                      const std::string& midi_path, const std::string& out_path,
                      int rate, bool fast_midi_override = false) {
    if (rate != 11025 && rate != 22050 && rate != 44100) {
        return 2;
    }
    auto meta = sxg::Metadata::parse(sxg::read_file(meta_path));
    auto wave = sxg::wave_to_stage1(meta, sxg::read_file(wave_path));
    auto param_tables = sxg::load_param_tables("native/sxg_param_tables.bin");
    auto static_tables = sxg::load_static_tables("native/sxg_tables.bin");
    sxg::NativeConfig config;
    if (const auto config_path = sxg::find_native_config_file(
            sxg::native_executable_directory())) {
        std::string error;
        if (!sxg::load_native_config(*config_path, config, &error)) {
            std::cerr << "warning: config " << config_path->string()
                      << ": " << error << "\n";
        }
    }
    sxg::NativeEngine engine;
    engine.configure(param_tables, static_tables, wave, &meta);
    engine.set_sample_rate(rate);
    if (fast_midi_override) {
        config.fast_midi = true;
    }
    if (config.polyphony) {
        engine.set_polyphony(*config.polyphony);
    }
    engine.set_xg_channel10_melodic_bank_select(
        config.channel10_melodic_bank_select);
    engine.set_allow_extended_pitch_bend(config.allow_extended_pitch_bend);
    engine.set_fast_midi(config.fast_midi);
    const auto smf = sxg::parse_smf(sxg::read_file(midi_path));
    const auto times = sxg::timing_map(smf);
    std::vector<int16_t> pcm;
    pcm.reserve(static_cast<size_t>(rate) * 60 * 2);
    std::vector<int16_t> block(512 * 2);
    int64_t rendered = 0;
    auto render_to = [&](int64_t target) {
        // Default driver-style quantum: voice processing runs 128-sample
        // internal chunks (384 internal frames per 512 output frames at
        // 44.1 kHz), so render only complete 512-frame blocks while MIDI
        // events remain. Events are applied at block boundaries.
        while (rendered + 512 <= target) {
            engine.render_block(512, block.data(), 4);
            pcm.insert(pcm.end(), block.begin(), block.begin() + 512 * 2);
            rendered += 512;
        }
    };
    int bank_msb[16] = {};
    bank_msb[9] = 0x7F;  // XG default drum part uses bank MSB 127
    int bank_lsb[16] = {};
    int program[16] = {};
    sxg::SysExAssembler sysex_queue;
    auto process_sysex = [&](const std::vector<uint8_t>& bytes) {
        if (bytes.empty()) {
            return;
        }
        const auto info = sxg::classify_sysex(bytes);
        engine.sysex(bytes);
        if (info.kind == sxg::SysExKind::XgReset ||
            info.kind == sxg::SysExKind::GmReset ||
            info.kind == sxg::SysExKind::Gm2Reset ||
            info.kind == sxg::SysExKind::GsReset) {
            for (int i = 0; i < 16; ++i) {
                bank_msb[i] = 0;
                bank_lsb[i] = 0;
                program[i] = 0;
            }
            if (info.kind != sxg::SysExKind::GsReset) {
                bank_msb[9] = 0x7F;
            }
        }
    };
    auto dispatch_smf_event = [&](const sxg::SmfEvent& ev) {
        if (ev.kind == sxg::SmfEventKind::Midi && !ev.data.empty()) {
            if (ev.data[0] == 0xFE) {
                engine.active_sensing();
                return;
            }
            const uint8_t status = ev.data[0] & 0xF0u;
            const int ch = ev.data[0] & 0x0F;
            if (status == 0x90 && ev.data.size() >= 3) {
                if (ev.data[2] == 0) {
                    engine.note_off(ch, ev.data[1]);
                } else {
                    engine.note_on(ch, ev.data[1], ev.data[2],
                                   bank_msb[ch], bank_lsb[ch], program[ch]);
                }
            } else if (status == 0x80 && ev.data.size() >= 2) {
                engine.note_off(ch, ev.data[1]);
            } else if (status == 0xC0 && ev.data.size() >= 2) {
                program[ch] = ev.data[1] & 0x7F;
                engine.program_change(ch, ev.data[1]);
            } else if (status == 0xB0 && ev.data.size() >= 3) {
                engine.control_change(ch, ev.data[1], ev.data[2]);
                if (ev.data[1] == 0) {
                    bank_msb[ch] = ev.data[2] & 0x7F;
                } else if (ev.data[1] == 32) {
                    bank_lsb[ch] = ev.data[2] & 0x7F;
                }
            } else if (status == 0xA0 && ev.data.size() >= 3) {
                engine.poly_aftertouch(ch, ev.data[1], ev.data[2]);
            } else if (status == 0xD0 && ev.data.size() >= 2) {
                engine.channel_pressure(ch, ev.data[1]);
            } else if (status == 0xE0 && ev.data.size() >= 3) {
                engine.pitch_bend(ch, ev.data[1], ev.data[2]);
            }
        } else if (ev.kind == sxg::SmfEventKind::SysEx && !ev.data.empty()) {
            if (config.fast_midi) {
                sysex_queue.feed(ev.data, process_sysex);
            } else {
                process_sysex(ev.data);
            }
        }
    };
    if (config.fast_midi) {
        std::vector<int64_t> event_frames;
        event_frames.reserve(times.size());
        for (const auto& t : times) {
            event_frames.push_back(static_cast<int64_t>(
                std::llround(t.seconds * rate)));
        }
        const int64_t last_event_frame = times.empty()
            ? 0 : static_cast<int64_t>(std::llround(times.back().seconds * rate));
        const int64_t default_base = (last_event_frame / 512) * 512;
        const int64_t total_frames =
            default_base + static_cast<int64_t>(rate) * 2;
        size_t event_index = 0;
        struct FastDispatchContext {
            std::function<void(int64_t)> dispatch;
        };
        FastDispatchContext dispatch_ctx;
        int64_t block_base = 0;
        dispatch_ctx.dispatch = [&](int64_t local_offset) {
            const int64_t global_frame = block_base + local_offset;
            while (event_index < smf.events.size() &&
                   event_index < event_frames.size() &&
                   event_frames[event_index] <= global_frame) {
                dispatch_smf_event(smf.events[event_index]);
                ++event_index;
            }
        };
        auto callback = [](void* context, int64_t local_offset) {
            static_cast<FastDispatchContext*>(context)
                ->dispatch(local_offset);
        };
        while (rendered < total_frames) {
            block_base = rendered;
            engine.render_block(512, block.data(), 4, 4080, 4080,
                                callback, &dispatch_ctx);
            const int n = static_cast<int>(
                std::min<int64_t>(512, total_frames - rendered));
            pcm.insert(pcm.end(), block.begin(), block.begin() + n * 2);
            rendered += n;
        }
        while (event_index < smf.events.size() &&
               event_index < event_frames.size()) {
            dispatch_smf_event(smf.events[event_index]);
            ++event_index;
        }
        sysex_queue.flush(process_sysex);
    } else {
        for (size_t i = 0; i < smf.events.size() && i < times.size(); ++i) {
            const auto& ev = smf.events[i];
            const int64_t target = static_cast<int64_t>(
                std::llround(times[i].seconds * rate));
            render_to(target);
            dispatch_smf_event(ev);
        }
        const int64_t final_target = rendered + static_cast<int64_t>(rate) * 2;
        render_to(final_target);
        if (rendered < final_target) {
            const int n = static_cast<int>(final_target - rendered);
            engine.render_block(n, block.data(), 4);
            pcm.insert(pcm.end(), block.begin(), block.begin() + n * 2);
            rendered += n;
        }
    }
    std::ofstream out(out_path, std::ios::binary);
    write_wav_header(out, static_cast<uint32_t>(pcm.size() / 2),
                     static_cast<uint32_t>(rate));
    out.write(reinterpret_cast<const char*>(pcm.data()),
              static_cast<std::streamsize>(pcm.size() * sizeof(int16_t)));
    std::cout << "native wav: " << out_path << " frames=" << pcm.size() / 2
              << " rate=" << rate << "\n";
    return 0;
}
}  // namespace

int main(int argc, char** argv) {
    try {
        if (argc < 2) {
            return usage();
        }
        const std::string cmd = argv[1];
        if (cmd == "rom-info" && argc == 3) {
            return cmd_rom_info(argv[2]);
        }
        if (cmd == "rom-decode" && (argc == 5 || argc == 6)) {
            return cmd_rom_decode(argv[2], argv[3], argv[4],
                                  argc == 6 ? argv[5] : "auto");
        }
        if (cmd == "smf-info" && argc == 3) {
            return cmd_smf_info(argv[2]);
        }
        if (cmd == "sys-decode" && argc == 4) {
            return cmd_sys_decode(argv[2], argv[3]);
        }
        if (cmd == "prevoice" && argc == 8) {
            return cmd_prevoice(argv[2], argv[3], argv[4], argv[5], argv[6], argv[7]);
        }
        if (cmd == "sysex-info" && argc == 3) {
            return cmd_sysex_info(argv[2]);
        }
        if (cmd == "midi-state" && argc == 3) {
            return cmd_midi_state(argv[2]);
        }
        if (cmd == "native-render") {
            std::vector<std::string> positional;
            bool fast_midi = false;
            for (int i = 2; i < argc; ++i) {
                const std::string arg = argv[i];
                if (arg == "--fast-midi") {
                    fast_midi = true;
                } else if (arg == "--help" || arg == "-h") {
                    return usage();
                } else if (!arg.empty() && arg[0] == '-') {
                    std::cerr << "error: unknown option " << arg << "\n";
                    return usage();
                } else {
                    positional.push_back(arg);
                }
            }
            if (positional.size() < 4 || positional.size() > 5) {
                return usage();
            }
            return cmd_native_render(
                positional[0], positional[1], positional[2], positional[3],
                positional.size() == 5 ? std::stoi(positional[4]) : 22050,
                fast_midi);
        }
        return usage();
    } catch (const std::exception& exc) {
        std::cerr << "error: " << exc.what() << "\n";
        return 1;
    }
}
