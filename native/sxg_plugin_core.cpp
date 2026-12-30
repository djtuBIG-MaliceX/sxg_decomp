#include "sxg_plugin_core.hpp"

#include "sxg_config.hpp"
#include "sxg_embedded_tables.hpp"
#include "sxg_rom.hpp"
#include "sxg_sgp2.hpp"
#include "sxg_sysex.hpp"
#include "sxg_tables.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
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

struct NativeRenderContext {
    PluginInstance* self = nullptr;
    int64_t block_start = 0;
};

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
        std::fprintf(stderr,
                     "%s: bank not found (meta=%s -> %s, wave=%s -> %s, plugin_dir=%s)\n",
                     log_prefix != nullptr ? log_prefix : "sxg_plugin",
                     meta_name.c_str(),
                     meta_path.empty() ? "<missing>" : meta_path.string().c_str(),
                     wave_name.c_str(),
                     wave_path.empty() ? "<missing>" : wave_path.string().c_str(),
                     plugin_dir.string().c_str());
        return false;
    }
    plugin_pvl_enabled_ = config.native_pvl;
    plugin_sg_enabled_ = config.native_sg;
    plugin_alternate_synth_reset_ = config.alternate_plugin_synth_reset;

    try {
        const auto meta_bytes = read_file(meta_path.string());
        if (sgp2::is_metadata(meta_bytes)) {
            const auto wave_bytes = read_file(wave_path.string());
            const auto sgp2_meta = sgp2::Metadata::parse(meta_bytes);
            sgp2_engine_.configure(
                sgp2_meta, bank::WaveBank::from_sgp2(sgp2_meta, wave_bytes),
                static_cast<int>(sample_rate_),
                config.polyphony ? *config.polyphony : 32);
            sgp2_engine_.set_allow_extended_pitch_bend(
                config.allow_extended_pitch_bend);
            sgp2_engine_.set_xg_channel10_melodic_bank_select(
                config.channel10_melodic_bank_select);
            sgp2_engine_.set_fix_broken_legato_porta(
                config.fix_broken_legato_porta);
            sgp2_engine_.set_reverb_enabled(config.reverb);
            sgp2_engine_.set_chorus_enabled(config.chorus);
            sgp2_engine_.set_variation_enabled(config.variation);
            sgp2_mode_ = true;
            loaded_ = true;
            reset();
            return true;
        }
        sgp2_mode_ = false;
        metadata_ = Metadata::parse(meta_bytes);
        wave_bank_ =
            bank::WaveBank::from_sygx50_file(metadata_, wave_path.string());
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
        engine_.set_fix_broken_legato_porta(
            config.fix_broken_legato_porta);
        engine_.set_lag_free_controllers(config.lag_free_controllers);
        engine_.set_reverb_enabled(config.reverb);
        engine_.set_chorus_enabled(config.chorus);
        engine_.set_variation_enabled(config.variation);
        if (config.mu_basic_voice_map) {
            engine_.set_mu_basic_voice_map(*config.mu_basic_voice_map);
        }
        // The plugin stream adapter feeds arbitrary host block sizes in
        // 16-frame aligned chunks; fast-midi keeps the 128-frame voice
        // control cadence and dispatches scheduled events inside each block.
        engine_.set_fast_midi(true);
        loaded_ = true;
        reset();
        return true;
    } catch (const std::bad_alloc&) {
        std::fprintf(stderr, "%s: out of memory loading banks\n",
                     log_prefix != nullptr ? log_prefix : "sxg_plugin");
        loaded_ = false;
        return false;
    } catch (const std::exception& e) {
        std::fprintf(stderr, "%s: bank load failed: %s\n",
                     log_prefix != nullptr ? log_prefix : "sxg_plugin",
                     e.what());
        loaded_ = false;
        return false;
    } catch (...) {
        std::fprintf(stderr, "%s: bank load failed with unknown exception\n",
                     log_prefix != nullptr ? log_prefix : "sxg_plugin");
        loaded_ = false;
        return false;
    }
}

void PluginInstance::set_sample_rate(double rate) {
    sample_rate_ = rate > 0.0 ? rate : 44100.0;
    scheduled_events_.clear();
    pending_pcm_.clear();
    delivered_frames_ = 0;
    event_sequence_ = 0;
    if (loaded_) {
        if (sgp2_mode_) {
            sgp2_engine_.set_sample_rate(static_cast<int>(sample_rate_));
        } else {
            engine_.set_sample_rate(static_cast<int>(sample_rate_));
        }
        configure_plugins();
    }
}

void PluginInstance::configure_plugins() {
    plugins_.reset();
    plugin_bus_.clear();
    if (!loaded_) {
        return;
    }
    // The PVL/SG cores are 44.1 kHz engines, but a host clock of 48 kHz (or
    // anything else) must not silently drop their parts: the router keeps the
    // cores on 44.1 kHz and resamples the four planes to the host rate, which
    // is what both base engines expect from the bus.
    if (plugin_pvl_enabled_ || plugin_sg_enabled_) {
        PluginRouter::Options options;
        options.pvl_enabled = plugin_pvl_enabled_;
        options.sg_enabled = plugin_sg_enabled_;
        options.rate_hz = 44100;
        options.output_rate_hz = static_cast<int>(sample_rate_ + 0.5);
        options.verbose = true;
        options.pvl_polyphony = 8;
        options.alternate_plugin_synth_reset =
            plugin_alternate_synth_reset_;
        plugins_ = std::make_unique<PluginRouter>(options);
        plugins_->initialize();
    }
    if (!sgp2_mode_) {
        // The plugin host feeds arbitrary block sizes in 16-frame aligned
        // chunks. fast_midi preserves NativeEngine's 128-frame voice control
        // cadence while dispatching scheduled events inside each block; the
        // plugin router buffers PVL's 256-frame render cadence separately.
        engine_.set_fast_midi(true);
    }
}

void PluginInstance::reset() {
    scheduled_events_.clear();
    pending_pcm_.clear();
    delivered_frames_ = 0;
    event_sequence_ = 0;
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
    configure_plugins();
}

void PluginInstance::handle_sysex(const uint8_t* data, uint32_t size) {
    if (!loaded_ || data == nullptr || size < 3 || data[0] != 0xF0) {
        return;
    }
    std::vector<uint8_t> bytes(data, data + size);
    const auto info = classify_sysex(bytes);
    auto base_long = [&](const std::vector<uint8_t>& message) {
        if (sgp2_mode_) {
            sgp2_engine_.sysex(message);
        } else {
            engine_.sysex(message);
        }
        if (is_reset_sysex(info)) {
            // The engine has already performed the reset in sysex(); only
            // reset the frontend's cached bank/program state here.
            bank_msb_.fill(0);
            bank_lsb_.fill(0);
            program_.fill(0);
            if (info.kind == SysExKind::Gm2Reset) {
                bank_msb_.fill(121);
                bank_msb_[9] = 120;
            } else if (info.kind == SysExKind::GsReset ||
                       info.kind == SysExKind::Tg300bOn) {
                bank_msb_[9] = sgp2_mode_ ? 120 : 0x7F;
            } else {
                bank_msb_[9] = 0x7F;
            }
        }
    };
    if (plugins_) {
        plugins_->process_long(bytes, base_long);
    } else {
        base_long(bytes);
    }
}

void PluginInstance::dispatch_base_short(uint8_t status, uint8_t d1,
                                         uint8_t d2) {
    if (status < 0x80 || status >= 0xF0) {
        return;
    }
    const int ch = status & 0x0F;
    const uint8_t op = status & 0xF0u;
    if (sgp2_mode_) {
        switch (op) {
            case 0x90:
                if (d2 > 0) {
                    sgp2_engine_.note_on(ch, d1, d2, bank_msb_[ch],
                                         bank_lsb_[ch], program_[ch]);
                } else {
                    sgp2_engine_.note_off(ch, d1);
                }
                break;
            case 0x80:
                sgp2_engine_.note_off(ch, d1);
                break;
            case 0xC0:
                program_[ch] = d1 & 0x7F;
                sgp2_engine_.program_change(ch, d1);
                break;
            case 0xB0:
                sgp2_engine_.control_change(ch, d1, d2);
                if (d1 == 0) {
                    bank_msb_[ch] = d2 & 0x7F;
                } else if (d1 == 32) {
                    bank_lsb_[ch] = d2 & 0x7F;
                }
                break;
            case 0xA0:
                sgp2_engine_.poly_aftertouch(ch, d1, d2);
                break;
            case 0xD0:
                sgp2_engine_.channel_pressure(ch, d1);
                break;
            case 0xE0:
                sgp2_engine_.pitch_bend(ch, d1, d2);
                break;
            default:
                break;
        }
        return;
    }
    switch (op) {
        case 0x90:
            if (d2 > 0) {
                engine_.note_on(ch, d1, d2, bank_msb_[ch], bank_lsb_[ch],
                                program_[ch]);
            } else {
                engine_.note_off(ch, d1);
            }
            break;
        case 0x80:
            engine_.note_off(ch, d1);
            break;
        case 0xC0:
            program_[ch] = d1 & 0x7F;
            engine_.program_change(ch, d1);
            break;
        case 0xB0:
            engine_.control_change(ch, d1, d2);
            if (d1 == 0) {
                bank_msb_[ch] = d2 & 0x7F;
            } else if (d1 == 32) {
                bank_lsb_[ch] = d2 & 0x7F;
            }
            break;
        case 0xA0:
            engine_.poly_aftertouch(ch, d1, d2);
            break;
        case 0xD0:
            engine_.channel_pressure(ch, d1);
            break;
        case 0xE0:
            engine_.pitch_bend(ch, d1, d2);
            break;
        default:
            break;
    }
}

void PluginInstance::dispatch_short(uint8_t status, uint8_t d1,
                                    uint8_t d2) {
    auto base_short = [this](uint8_t s, uint8_t a, uint8_t b) {
        dispatch_base_short(s, a, b);
    };
    if (plugins_) {
        plugins_->process_short(status, d1, d2, base_short);
    } else {
        base_short(status, d1, d2);
    }
}

void PluginInstance::note_on(int channel, int note, int velocity) {
    const uint8_t msg[3] = {
        static_cast<uint8_t>(0x90u | (channel & 15)),
        static_cast<uint8_t>(note & 0x7F),
        static_cast<uint8_t>(velocity <= 0 ? 0 : std::min(velocity, 127))};
    handle_midi_bytes(msg, 3);
}

void PluginInstance::note_off(int channel, int note) {
    const uint8_t msg[3] = {
        static_cast<uint8_t>(0x80u | (channel & 15)),
        static_cast<uint8_t>(note & 0x7F), 0};
    handle_midi_bytes(msg, 3);
}

void PluginInstance::handle_midi_bytes(const uint8_t* data, uint32_t size) {
    if (!loaded_ || size < 1 || data == nullptr) {
        return;
    }
    const uint8_t status = data[0];
    const uint8_t type = status & 0xF0u;
    if (type == 0x90 && size >= 3) {
        dispatch_short(status, data[1], data[2]);
    } else if (type == 0x80 && size >= 2) {
        dispatch_short(status, data[1], 0);
    } else if (type == 0xC0 && size >= 2) {
        dispatch_short(status, data[1], 0);
    } else if (type == 0xB0 && size >= 3) {
        dispatch_short(status, data[1], data[2]);
    } else if (type == 0xA0 && size >= 3) {
        dispatch_short(status, data[1], data[2]);
    } else if (type == 0xD0 && size >= 2) {
        dispatch_short(status, data[1], 0);
    } else if (type == 0xE0 && size >= 3) {
        dispatch_short(status, data[1], data[2]);
    } else if (status == 0xF0) {
        handle_sysex(data, size);
    } else if (status == 0xFE) {
        if (sgp2_mode_) {
            sgp2_engine_.active_sensing();
        } else {
            engine_.active_sensing();
        }
    }
}

void PluginInstance::queue_midi_bytes(int frame_offset, const uint8_t* data,
                                      uint32_t size) {
    if (!loaded_ || data == nullptr || size == 0) {
        return;
    }
    ScheduledEvent ev;
    ev.frame = static_cast<int64_t>(delivered_frames_) +
               (frame_offset < 0 ? 0 : frame_offset);
    ev.order = event_sequence_++;
    ev.bytes.assign(data, data + size);
    auto it = scheduled_events_.begin();
    while (it != scheduled_events_.end() &&
           (it->frame < ev.frame ||
            (it->frame == ev.frame && it->order < ev.order))) {
        ++it;
    }
    scheduled_events_.insert(it, std::move(ev));
}

void PluginInstance::queue_note_on(int frame_offset, int channel, int note,
                                   int velocity) {
    const uint8_t status = static_cast<uint8_t>(0x90u | (channel & 15));
    if (velocity <= 0) {
        const uint8_t msg[3] = {status,
                                static_cast<uint8_t>(note & 0x7F), 0};
        queue_midi_bytes(frame_offset, msg, 3);
        return;
    }
    const uint8_t msg[3] = {
        status,
        static_cast<uint8_t>(note & 0x7F),
        static_cast<uint8_t>(velocity > 127 ? 127 : velocity)};
    queue_midi_bytes(frame_offset, msg, 3);
}

void PluginInstance::queue_note_off(int frame_offset, int channel, int note) {
    const uint8_t msg[3] = {
        static_cast<uint8_t>(0x80u | (channel & 15)),
        static_cast<uint8_t>(note & 0x7F), 0};
    queue_midi_bytes(frame_offset, msg, 3);
}

void PluginInstance::dispatch_events_through(int64_t inclusive_frame) {
    while (!scheduled_events_.empty() &&
           scheduled_events_.front().frame <= inclusive_frame) {
        const std::vector<uint8_t> bytes =
            scheduled_events_.front().bytes;
        scheduled_events_.pop_front();
        handle_midi_bytes(bytes.data(), static_cast<uint32_t>(bytes.size()));
    }
}

void PluginInstance::flush_late_events() {
    if (delivered_frames_ > 0) {
        dispatch_events_through(static_cast<int64_t>(delivered_frames_ - 1));
    }
}

void PluginInstance::native_dispatch_callback(void* context,
                                              int64_t output_offset) {
    auto* ctx = static_cast<NativeRenderContext*>(context);
    if (ctx == nullptr || ctx->self == nullptr) {
        return;
    }
    ctx->self->dispatch_events_through(ctx->block_start + output_offset);
}

void PluginInstance::render_pcm(int frames, int16_t* pcm) {
    if (frames <= 0 || pcm == nullptr) {
        return;
    }
    std::fill(pcm, pcm + static_cast<size_t>(frames) * 2, int16_t{0});
    if (!loaded_) {
        delivered_frames_ += static_cast<uint64_t>(frames);
        pending_pcm_.clear();
        scheduled_events_.clear();
        return;
    }

    const uint64_t call_start = delivered_frames_;
    int out = 0;
    while (out < frames) {
        if (!pending_pcm_.empty()) {
            const int take = std::min(
                frames - out, static_cast<int>(pending_pcm_.size() / 2));
            for (int i = 0; i < take; ++i) {
                pcm[static_cast<size_t>(out + i) * 2] =
                    pending_pcm_.front();
                pending_pcm_.pop_front();
                pcm[static_cast<size_t>(out + i) * 2 + 1] =
                    pending_pcm_.front();
                pending_pcm_.pop_front();
            }
            out += take;
            continue;
        }

        const int64_t render_start =
            static_cast<int64_t>(call_start) + out;
        // Events that fell inside a previously pre-rendered carry block are
        // applied before the next unrendered frame.
        dispatch_events_through(render_start - 1);

        if (sgp2_mode_) {
            constexpr int kSgp2Quantum = 64;
            int16_t block[kSgp2Quantum * 2] = {};
            const bool plugin_path = plugins_ != nullptr;
            if (plugin_path) {
                dispatch_events_through(render_start + kSgp2Quantum - 1);
                const bool active = plugins_->any_active();
                if (active) {
                    plugins_->render_bus(plugin_bus_, kSgp2Quantum);
                }
                sgp2_engine_.render_block(
                    kSgp2Quantum, block, 4, active ? &plugin_bus_ : nullptr);
            } else {
                dispatch_events_through(render_start + kSgp2Quantum / 2);
                sgp2_engine_.render_block(kSgp2Quantum, block);
            }
            const int take = std::min(frames - out, kSgp2Quantum);
            std::memcpy(pcm + static_cast<size_t>(out) * 2, block,
                        static_cast<size_t>(take) * 2 * sizeof(int16_t));
            for (int i = take; i < kSgp2Quantum; ++i) {
                pending_pcm_.push_back(block[i * 2]);
                pending_pcm_.push_back(block[i * 2 + 1]);
            }
            out += take;
        } else {
            const int need = frames - out;
            const int quantum =
                std::min(512, ((need + 15) / 16) * 16);
            int16_t block[512 * 2];
            std::fill(block, block + static_cast<size_t>(quantum) * 2,
                      int16_t{0});
            if (plugins_) {
                dispatch_events_through(render_start + quantum - 1);
                const bool active = plugins_->any_active();
                if (active) {
                    plugins_->render_bus(plugin_bus_, quantum);
                }
                engine_.render_block(
                    quantum, block, 4, 4080, 4080, nullptr, nullptr,
                    active ? &plugin_bus_ : nullptr);
            } else {
                NativeRenderContext context;
                context.self = this;
                context.block_start = render_start;
                engine_.render_block(quantum, block, 4, 4080, 4080,
                                     &PluginInstance::native_dispatch_callback,
                                     &context);
            }
            const int take = std::min(need, quantum);
            std::memcpy(pcm + static_cast<size_t>(out) * 2, block,
                        static_cast<size_t>(take) * 2 * sizeof(int16_t));
            for (int i = take; i < quantum; ++i) {
                pending_pcm_.push_back(block[static_cast<size_t>(i) * 2]);
                pending_pcm_.push_back(block[static_cast<size_t>(i) * 2 + 1]);
            }
            out += take;
        }
    }
    delivered_frames_ = call_start + static_cast<uint64_t>(frames);
    // Apply any queued event whose frame was covered by pre-rendered carry
    // audio, so it affects the next unrendered block instead of staying stuck.
    flush_late_events();
}

}  // namespace sxg
