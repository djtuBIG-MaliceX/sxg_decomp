#include "sxg_plugin_core.hpp"

#include "sxg_config.hpp"
#include "sxg_embedded_tables.hpp"
#include "sxg_rom.hpp"
#include "sxg_sgp2.hpp"
#include "sxg_sysex.hpp"
#include "sxg_tables.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <string>

namespace sxg {
namespace {

bool file_exists(const std::filesystem::path& p) {
    std::error_code ec;
    return std::filesystem::is_regular_file(p, ec);
}

std::filesystem::path find_asset_file(const std::string& name,
                                      const NativeConfig& config,
                                      const std::filesystem::path& plugin_dir) {
    const std::filesystem::path configured(name);
    std::error_code ec;
    if (configured.is_absolute()) {
        return file_exists(configured) ? configured : std::filesystem::path{};
    }
    if (const char* env = std::getenv("SYXG50_DATA_DIR"); env != nullptr && *env) {
        const auto candidate = std::filesystem::path(env) / configured;
        if (file_exists(candidate)) {
            return candidate;
        }
    }
    if (!config.base_directory.empty()) {
        const auto candidate = config.base_directory / configured;
        if (file_exists(candidate)) {
            return candidate;
        }
    }
    const auto cwd_candidate = std::filesystem::current_path(ec) / configured;
    if (!ec && file_exists(cwd_candidate)) {
        return cwd_candidate;
    }
    if (!plugin_dir.empty()) {
        auto dir = plugin_dir;
        for (int i = 0; i < 5 && !dir.empty(); ++i) {
            const auto candidate = dir / configured;
            if (file_exists(candidate)) {
                return candidate;
            }
            const auto parent = dir.parent_path();
            if (parent == dir) {
                break;
            }
            dir = parent;
        }
    }
    return {};
}

}  // namespace

bool PluginInstance::load(const std::filesystem::path& plugin_dir,
                          const char* log_prefix) {
    NativeConfig config;
    if (const auto config_path = find_native_config_file(plugin_dir)) {
        std::string error;
        if (!load_native_config(*config_path, config, &error)) {
            std::fprintf(stderr, "%s: config error in %s: %s\n",
                         log_prefix != nullptr ? log_prefix : "sxg_plugin",
                         config_path->string().c_str(), error.c_str());
            config = NativeConfig{};
        }
    }

    const bool two_meg = config.waveset && *config.waveset == 2;
    const std::string meta_name =
        (config.meta_bank && !config.meta_bank->empty())
            ? *config.meta_bank
            : (two_meg ? "sxgbin21.tbl" : "sxgbin41.tbl");
    const std::string wave_name =
        (config.wave_bank && !config.wave_bank->empty())
            ? *config.wave_bank
            : (two_meg ? "sxgwave2.tbl" : "sxgwave4.tbl");
    const auto meta_path = find_asset_file(meta_name, config, plugin_dir);
    const auto wave_path = find_asset_file(wave_name, config, plugin_dir);
    if (meta_path.empty() || wave_path.empty()) {
        return false;
    }

    try {
        const auto meta_bytes = read_file(meta_path.string());
        const auto wave_bytes = read_file(wave_path.string());
        if (sgp2::is_metadata(meta_bytes)) {
            const auto sgp2_meta = sgp2::Metadata::parse(meta_bytes);
            sgp2_engine_.configure(
                sgp2_meta, bank::WaveBank::from_sgp2(sgp2_meta, wave_bytes),
                static_cast<int>(sample_rate_),
                config.polyphony ? *config.polyphony : 32);
            sgp2_engine_.set_allow_extended_pitch_bend(
                config.allow_extended_pitch_bend);
            sgp2_mode_ = true;
            loaded_ = true;
            reset();
            return true;
        }
        sgp2_mode_ = false;
        metadata_ = Metadata::parse(meta_bytes);
        wave_bank_ = bank::WaveBank::from_sygx50(metadata_, wave_bytes);
        param_tables_ = parse_param_tables(embedded::param_tables,
                                           embedded::param_tables_size);
        static_tables_ = parse_static_tables(embedded::static_tables,
                                             embedded::static_tables_size);
        engine_.configure(param_tables_, static_tables_, wave_bank_,
                          &metadata_);
        engine_.set_sample_rate(static_cast<int>(sample_rate_));
        if (config.polyphony) {
            engine_.set_polyphony(*config.polyphony);
        }
        engine_.set_xg_channel10_melodic_bank_select(
            config.channel10_melodic_bank_select);
        engine_.set_allow_extended_pitch_bend(
            config.allow_extended_pitch_bend);
        loaded_ = true;
        reset();
        return true;
    } catch (...) {
        loaded_ = false;
        return false;
    }
}

void PluginInstance::set_sample_rate(double rate) {
    sample_rate_ = rate > 0.0 ? rate : 44100.0;
    if (loaded_) {
        if (sgp2_mode_) {
            sgp2_engine_.set_sample_rate(static_cast<int>(sample_rate_));
        } else {
            engine_.set_sample_rate(static_cast<int>(sample_rate_));
        }
    }
}

void PluginInstance::reset() {
    bank_msb_.fill(0);
    bank_lsb_.fill(0);
    bank_msb_[9] = 0x7F;
    program_.fill(0);
    if (sgp2_mode_) {
        sgp2_engine_.reset();
    } else {
        engine_.reset_all_parts();
        engine_.reset_voices();
    }
}

void PluginInstance::handle_sysex(const uint8_t* data, uint32_t size) {
    if (!loaded_ || data == nullptr || size < 3 || data[0] != 0xF0) {
        return;
    }
    std::vector<uint8_t> bytes(data, data + size);
    const auto info = classify_sysex(bytes);
    if (sgp2_mode_) {
        sgp2_engine_.sysex(bytes);
    } else {
        engine_.sysex(bytes);
    }
    if (info.kind == SysExKind::XgReset ||
        info.kind == SysExKind::GmReset ||
        info.kind == SysExKind::Gm2Reset ||
        info.kind == SysExKind::GsReset) {
        // The engine has already performed the reset in sysex(); only reset
        // the frontend's cached bank/program state here. SGP2 uses bank MSB
        // 120 for GM2/GS drum parts and 127 for GM/XG.
        bank_msb_.fill(0);
        bank_lsb_.fill(0);
        program_.fill(0);
        const bool sgp2_low_drum_bank = sgp2_mode_ &&
            (info.kind == SysExKind::Gm2Reset ||
             info.kind == SysExKind::GsReset);
        bank_msb_[9] = sgp2_low_drum_bank ? 120 : 0x7F;
    }
}

void PluginInstance::handle_midi(const MidiMessage& msg) {
    if (!loaded_) {
        return;
    }
    if (sgp2_mode_) {
        switch (msg.kind) {
            case MidiKind::NoteOn:
                if (msg.b > 0) {
                    sgp2_engine_.note_on(msg.channel, msg.a, msg.b,
                                         bank_msb_[msg.channel],
                                         bank_lsb_[msg.channel],
                                         program_[msg.channel]);
                } else {
                    sgp2_engine_.note_off(msg.channel, msg.a);
                }
                break;
            case MidiKind::NoteOff:
                sgp2_engine_.note_off(msg.channel, msg.a);
                break;
            case MidiKind::Program:
                program_[msg.channel] = msg.a & 0x7F;
                sgp2_engine_.program_change(msg.channel, msg.a);
                break;
            case MidiKind::Control:
                sgp2_engine_.control_change(msg.channel, msg.a, msg.b);
                if (msg.a == 0) {
                    bank_msb_[msg.channel] = msg.b & 0x7F;
                } else if (msg.a == 32) {
                    bank_lsb_[msg.channel] = msg.b & 0x7F;
                }
                break;
            case MidiKind::PolyAftertouch:
                sgp2_engine_.poly_aftertouch(msg.channel, msg.a, msg.b);
                break;
            case MidiKind::ChannelPressure:
                sgp2_engine_.channel_pressure(msg.channel, msg.a);
                break;
            case MidiKind::PitchBend:
                sgp2_engine_.pitch_bend(msg.channel, msg.a, msg.b);
                break;
        }
        return;
    }
    switch (msg.kind) {
        case MidiKind::NoteOn:
            if (msg.b > 0) {
                engine_.note_on(msg.channel, msg.a, msg.b,
                                bank_msb_[msg.channel], bank_lsb_[msg.channel],
                                program_[msg.channel]);
            } else {
                engine_.note_off(msg.channel, msg.a);
            }
            break;
        case MidiKind::NoteOff:
            engine_.note_off(msg.channel, msg.a);
            break;
        case MidiKind::Program:
            program_[msg.channel] = msg.a & 0x7F;
            engine_.program_change(msg.channel, msg.a);
            break;
        case MidiKind::Control:
            engine_.control_change(msg.channel, msg.a, msg.b);
            if (msg.a == 0) {
                bank_msb_[msg.channel] = msg.b & 0x7F;
            } else if (msg.a == 32) {
                bank_lsb_[msg.channel] = msg.b & 0x7F;
            }
            break;
        case MidiKind::PolyAftertouch:
            engine_.poly_aftertouch(msg.channel, msg.a, msg.b);
            break;
        case MidiKind::ChannelPressure:
            engine_.channel_pressure(msg.channel, msg.a);
            break;
        case MidiKind::PitchBend:
            engine_.pitch_bend(msg.channel, msg.a, msg.b);
            break;
    }
}

void PluginInstance::note_on(int channel, int note, int velocity) {
    handle_midi({MidiKind::NoteOn, channel, note, velocity});
}

void PluginInstance::note_off(int channel, int note) {
    handle_midi({MidiKind::NoteOff, channel, note, 0});
}

void PluginInstance::handle_midi_bytes(const uint8_t* data, uint32_t size) {
    if (size < 1 || data == nullptr) {
        return;
    }
    const uint8_t status = data[0];
    const uint8_t type = status & 0xF0u;
    const int ch = status & 0x0Fu;
    if (type == 0x90 && size >= 3) {
        if (data[2] == 0) {
            handle_midi({MidiKind::NoteOff, ch, data[1], 0});
        } else {
            handle_midi({MidiKind::NoteOn, ch, data[1], data[2]});
        }
    } else if (type == 0x80 && size >= 2) {
        handle_midi({MidiKind::NoteOff, ch, data[1], 0});
    } else if (type == 0xC0 && size >= 2) {
        handle_midi({MidiKind::Program, ch, data[1], 0});
    } else if (type == 0xB0 && size >= 3) {
        handle_midi({MidiKind::Control, ch, data[1], data[2]});
    } else if (type == 0xA0 && size >= 3) {
        handle_midi({MidiKind::PolyAftertouch, ch, data[1], data[2]});
    } else if (type == 0xD0 && size >= 2) {
        handle_midi({MidiKind::ChannelPressure, ch, data[1], 0});
    } else if (type == 0xE0 && size >= 3) {
        handle_midi({MidiKind::PitchBend, ch, data[1], data[2]});
    } else if (status == 0xF0) {
        handle_sysex(data, size);
    } else if (status == 0xFE) {
        if (loaded_) {
            if (sgp2_mode_) {
                sgp2_engine_.active_sensing();
            } else {
                engine_.active_sensing();
            }
        }
    }
}

void PluginInstance::render_pcm(int frames, int16_t* pcm) {
    if (frames <= 0 || pcm == nullptr) {
        return;
    }
    std::fill(pcm, pcm + static_cast<size_t>(frames) * 2, int16_t{0});
    if (!loaded_) {
        return;
    }
    int remaining = frames;
    int done = 0;
    while (remaining > 0) {
        const int chunk = std::min(remaining, 512);
        if (sgp2_mode_) {
            sgp2_engine_.render_block(chunk, pcm + static_cast<size_t>(done) * 2);
        } else {
            engine_.render_block(chunk, pcm + static_cast<size_t>(done) * 2, 4);
        }
        remaining -= chunk;
        done += chunk;
    }
}

}  // namespace sxg
