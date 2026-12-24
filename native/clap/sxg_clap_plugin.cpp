#include <clap/clap.h>

#include "sxg_config.hpp"
#include "sxg_embedded_tables.hpp"
#include "sxg_engine.hpp"
#include "sxg_rom.hpp"
#include "sxg_sysex.hpp"
#include "sxg_tables.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

namespace {

constexpr const char* kPluginId = "com.codingchords.GSYX";
constexpr const char* kPluginName = "sxg_decomp";

std::string g_plugin_path;

bool file_exists(const std::filesystem::path& p) {
    std::error_code ec;
    return std::filesystem::is_regular_file(p, ec);
}

std::filesystem::path find_asset_file(const std::string& name,
                                      const sxg::NativeConfig& config,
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

enum class MidiKind { NoteOn, NoteOff, Control, Program, PolyAftertouch, ChannelPressure, PitchBend, SysEx };

struct MidiMessage {
    MidiKind kind = MidiKind::Control;
    int channel = 0;
    int a = 0;
    int b = 0;
};

struct PluginState {
    clap_plugin_t plugin{};
    const clap_host_t* host = nullptr;
    sxg::Metadata metadata;
    std::vector<uint8_t> wave;
    sxg::ParamTables param_tables;
    sxg::StaticTables static_tables;
    sxg::NativeEngine engine;
    bool loaded = false;
    double sample_rate = 44100.0;
    uint32_t max_frames = 2048;
    std::vector<int16_t> pcm;
    std::array<int, 16> bank_msb{};
    std::array<int, 16> bank_lsb{};
    std::array<int, 16> program{};
};

void reset_plugin_state(PluginState& p) {
    p.bank_msb.fill(0);
    p.bank_lsb.fill(0);
    p.bank_msb[9] = 0x7F;
    p.program.fill(0);
    p.engine.reset_all_parts();
    p.engine.reset_voices();
}

bool load_engine(PluginState& p) {
    std::filesystem::path plugin_dir;
    if (!g_plugin_path.empty()) {
        std::error_code ec;
        const auto absolute = std::filesystem::absolute(g_plugin_path, ec);
        plugin_dir = (ec ? std::filesystem::path(g_plugin_path) : absolute)
                         .parent_path();
    }

    sxg::NativeConfig config;
    if (const auto config_path = sxg::find_native_config_file(plugin_dir)) {
        std::string error;
        if (!sxg::load_native_config(*config_path, config, &error)) {
            std::fprintf(stderr, "syxg50_clap: config error in %s: %s\n",
                         config_path->string().c_str(), error.c_str());
            config = sxg::NativeConfig{};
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
        p.metadata = sxg::Metadata::parse(sxg::read_file(meta_path.string()));
        p.wave = sxg::wave_to_stage1(p.metadata,
                                     sxg::read_file(wave_path.string()));
        p.param_tables = sxg::parse_param_tables(sxg::embedded::param_tables,
                                                  sxg::embedded::param_tables_size);
        p.static_tables = sxg::parse_static_tables(sxg::embedded::static_tables,
                                                    sxg::embedded::static_tables_size);
        p.engine.configure(p.param_tables, p.static_tables, p.wave, &p.metadata);
        p.engine.set_sample_rate(static_cast<int>(p.sample_rate));
        if (config.polyphony) {
            p.engine.set_polyphony(*config.polyphony);
        }
        p.engine.set_xg_channel10_melodic_bank_select(
            config.channel10_melodic_bank_select);
        p.engine.set_allow_extended_pitch_bend(
            config.allow_extended_pitch_bend);
        p.loaded = true;
        reset_plugin_state(p);
        return true;
    } catch (...) {
        p.loaded = false;
        return false;
    }
}

void handle_sysex_bytes(PluginState& p, const uint8_t* data, uint32_t size) {
    if (!p.loaded || data == nullptr || size < 3 || data[0] != 0xF0) {
        return;
    }
    std::vector<uint8_t> bytes(data, data + size);
    const auto info = sxg::classify_sysex(bytes);
    p.engine.sysex(bytes);
    if (info.kind == sxg::SysExKind::XgReset ||
        info.kind == sxg::SysExKind::GmReset ||
        info.kind == sxg::SysExKind::Gm2Reset ||
        info.kind == sxg::SysExKind::GsReset) {
        reset_plugin_state(p);
    }
}

void handle_midi(PluginState& p, const MidiMessage& msg) {
    if (!p.loaded) {
        return;
    }
    switch (msg.kind) {
        case MidiKind::NoteOn:
            if (msg.b > 0) {
                p.engine.note_on(msg.channel, msg.a, msg.b,
                                 p.bank_msb[msg.channel], p.bank_lsb[msg.channel],
                                 p.program[msg.channel]);
            } else {
                p.engine.note_off(msg.channel, msg.a);
            }
            break;
        case MidiKind::NoteOff:
            p.engine.note_off(msg.channel, msg.a);
            break;
        case MidiKind::Program:
            p.program[msg.channel] = msg.a & 0x7F;
            p.engine.program_change(msg.channel, msg.a);
            break;
        case MidiKind::Control:
            p.engine.control_change(msg.channel, msg.a, msg.b);
            if (msg.a == 0) {
                p.bank_msb[msg.channel] = msg.b & 0x7F;
            } else if (msg.a == 32) {
                p.bank_lsb[msg.channel] = msg.b & 0x7F;
            }
            break;
        case MidiKind::PolyAftertouch:
            p.engine.poly_aftertouch(msg.channel, msg.a, msg.b);
            break;
        case MidiKind::ChannelPressure:
            p.engine.channel_pressure(msg.channel, msg.a);
            break;
        case MidiKind::PitchBend:
            p.engine.pitch_bend(msg.channel, msg.a, msg.b);
            break;
        case MidiKind::SysEx:
            break;
    }
}

void handle_midi_bytes(PluginState& p, const uint8_t* data, uint32_t size) {
    if (size < 1) {
        return;
    }
    const uint8_t status = data[0];
    const uint8_t type = status & 0xF0u;
    const int ch = status & 0x0Fu;
    if (type == 0x90 && size >= 3) {
        if (data[2] == 0) {
            handle_midi(p, {MidiKind::NoteOff, ch, data[1], 0});
        } else {
            handle_midi(p, {MidiKind::NoteOn, ch, data[1], data[2]});
        }
    } else if (type == 0x80 && size >= 2) {
        handle_midi(p, {MidiKind::NoteOff, ch, data[1], 0});
    } else if (type == 0xC0 && size >= 2) {
        handle_midi(p, {MidiKind::Program, ch, data[1], 0});
    } else if (type == 0xB0 && size >= 3) {
        handle_midi(p, {MidiKind::Control, ch, data[1], data[2]});
    } else if (type == 0xA0 && size >= 3) {
        handle_midi(p, {MidiKind::PolyAftertouch, ch, data[1], data[2]});
    } else if (type == 0xD0 && size >= 2) {
        handle_midi(p, {MidiKind::ChannelPressure, ch, data[1], 0});
    } else if (type == 0xE0 && size >= 3) {
        handle_midi(p, {MidiKind::PitchBend, ch, data[1], data[2]});
    } else if (status == 0xF0) {
        handle_sysex_bytes(p, data, size);
    } else if (status == 0xFE) {
        p.engine.active_sensing();
    }
}

void handle_event(PluginState& p, const clap_event_header_t* ev) {
    if (ev == nullptr) {
        return;
    }
    switch (ev->type) {
        case CLAP_EVENT_NOTE_ON: {
            const auto* e = reinterpret_cast<const clap_event_note_t*>(ev);
            int vel = static_cast<int>(e->velocity * 127.0 + 0.5);
            if (vel <= 0) {
                handle_midi(p, {MidiKind::NoteOff, e->channel, e->key, 0});
            } else {
                handle_midi(p, {MidiKind::NoteOn, e->channel, e->key,
                               std::min(vel, 127)});
            }
            break;
        }
        case CLAP_EVENT_NOTE_OFF: {
            const auto* e = reinterpret_cast<const clap_event_note_t*>(ev);
            handle_midi(p, {MidiKind::NoteOff, e->channel, e->key, 0});
            break;
        }
        case CLAP_EVENT_MIDI: {
            const auto* e = reinterpret_cast<const clap_event_midi_t*>(ev);
            handle_midi_bytes(p, e->data, 3);
            break;
        }
        case CLAP_EVENT_MIDI_SYSEX: {
            const auto* e = reinterpret_cast<const clap_event_midi_sysex_t*>(ev);
            if (e->buffer != nullptr && e->size >= 3 && e->buffer[0] == 0xF0) {
                handle_sysex_bytes(p, e->buffer, e->size);
            }
            break;
        }
        default:
            break;
    }
}

void render_segment(PluginState& p, clap_process_t const* process,
                    uint32_t offset, uint32_t frames) {
    if (frames == 0) {
        return;
    }
    auto* output = process->audio_outputs_count > 0 ? &process->audio_outputs[0] : nullptr;
    if (output == nullptr || output->data32 == nullptr) {
        return;
    }
    std::fill(p.pcm.begin(), p.pcm.begin() + static_cast<size_t>(frames) * 2, 0);
    if (p.loaded) {
        int remaining = static_cast<int>(frames);
        int done = 0;
        while (remaining > 0) {
            const int chunk = std::min(remaining, 512);
            p.engine.render_block(chunk, p.pcm.data() + static_cast<size_t>(done) * 2, 4);
            remaining -= chunk;
            done += chunk;
        }
    }
    const uint32_t channels = std::min<uint32_t>(output->channel_count, 2);
    for (uint32_t ch = 0; ch < channels; ++ch) {
        float* dst = output->data32[ch];
        if (dst == nullptr) {
            continue;
        }
        for (uint32_t i = 0; i < frames; ++i) {
            dst[offset + i] = static_cast<float>(
                p.pcm[static_cast<size_t>(i) * 2 + (ch == 0 ? 0 : 1)]) /
                32768.0f;
        }
    }
}

// ---- CLAP plugin callbacks -------------------------------------------------

bool CLAP_ABI plugin_init(const clap_plugin_t* plugin) {
    auto* p = static_cast<PluginState*>(plugin->plugin_data);
    if (!p->loaded) {
        load_engine(*p);
    }
    return true;
}

void CLAP_ABI plugin_destroy(const clap_plugin_t* plugin) {
    delete static_cast<PluginState*>(plugin->plugin_data);
}

bool CLAP_ABI plugin_activate(const clap_plugin_t* plugin, double sample_rate,
                              uint32_t, uint32_t max_frames_count) {
    auto* p = static_cast<PluginState*>(plugin->plugin_data);
    p->sample_rate = sample_rate > 0.0 ? sample_rate : 44100.0;
    p->max_frames = std::max<uint32_t>(max_frames_count, 1);
    p->pcm.resize(static_cast<size_t>(p->max_frames) * 2);
    if (p->loaded) {
        p->engine.set_sample_rate(static_cast<int>(p->sample_rate));
    }
    return true;
}

void CLAP_ABI plugin_deactivate(const clap_plugin_t* plugin) {
    auto* p = static_cast<PluginState*>(plugin->plugin_data);
    p->pcm.clear();
}

bool CLAP_ABI plugin_start_processing(const clap_plugin_t*) { return true; }
void CLAP_ABI plugin_stop_processing(const clap_plugin_t*) {}

void CLAP_ABI plugin_reset(const clap_plugin_t* plugin) {
    auto* p = static_cast<PluginState*>(plugin->plugin_data);
    reset_plugin_state(*p);
}

clap_process_status CLAP_ABI plugin_process(const clap_plugin_t* plugin,
                                            const clap_process_t* process) {
    auto* p = static_cast<PluginState*>(plugin->plugin_data);
    if (process == nullptr) {
        return CLAP_PROCESS_ERROR;
    }
    if (!p->pcm.empty() && process->frames_count > p->max_frames) {
        return CLAP_PROCESS_ERROR;
    }
    if (p->pcm.empty()) {
        p->max_frames = std::max<uint32_t>(process->frames_count, 1);
        p->pcm.resize(static_cast<size_t>(p->max_frames) * 2);
    }
    uint32_t pos = 0;
    const clap_input_events_t* events = process->in_events;
    const uint32_t count = events != nullptr ? events->size(events) : 0;
    for (uint32_t i = 0; i < count; ++i) {
        const clap_event_header_t* ev = events->get(events, i);
        if (ev == nullptr) {
            continue;
        }
        uint32_t t = ev->time;
        if (t < pos) {
            t = pos;
        }
        if (t > process->frames_count) {
            t = process->frames_count;
        }
        if (t > pos) {
            render_segment(*p, process, pos, t - pos);
            pos = t;
        }
        handle_event(*p, ev);
    }
    if (pos < process->frames_count) {
        render_segment(*p, process, pos, process->frames_count - pos);
    }
    return CLAP_PROCESS_CONTINUE;
}

const void* CLAP_ABI plugin_get_extension(const clap_plugin_t*, const char* id);

// Audio ports extension.
uint32_t CLAP_ABI audio_ports_count(const clap_plugin_t*, bool is_input) {
    return is_input ? 0u : 1u;
}

bool CLAP_ABI audio_ports_get(const clap_plugin_t*, uint32_t index, bool is_input,
                              clap_audio_port_info_t* info) {
    if (is_input || index != 0 || info == nullptr) {
        return false;
    }
    std::memset(info, 0, sizeof(*info));
    info->id = 0;
    std::strncpy(info->name, "Main Out", sizeof(info->name) - 1);
    info->flags = CLAP_AUDIO_PORT_IS_MAIN;
    info->channel_count = 2;
    info->port_type = CLAP_PORT_STEREO;
    info->in_place_pair = CLAP_INVALID_ID;
    return true;
}

const clap_plugin_audio_ports_t kAudioPorts = {audio_ports_count, audio_ports_get};

uint32_t CLAP_ABI note_ports_count(const clap_plugin_t*, bool is_input) {
    return is_input ? 1u : 0u;
}

bool CLAP_ABI note_ports_get(const clap_plugin_t*, uint32_t index, bool is_input,
                             clap_note_port_info_t* info) {
    if (!is_input || index != 0 || info == nullptr) {
        return false;
    }
    std::memset(info, 0, sizeof(*info));
    info->id = 0;
    info->supported_dialects = CLAP_NOTE_DIALECT_MIDI | CLAP_NOTE_DIALECT_CLAP;
    info->preferred_dialect = CLAP_NOTE_DIALECT_MIDI;
    std::strncpy(info->name, "MIDI In", sizeof(info->name) - 1);
    return true;
}

const clap_plugin_note_ports_t kNotePorts = {note_ports_count, note_ports_get};

const void* CLAP_ABI plugin_get_extension(const clap_plugin_t*, const char* id) {
    if (id == nullptr) {
        return nullptr;
    }
    if (std::strcmp(id, CLAP_EXT_AUDIO_PORTS) == 0) {
        return &kAudioPorts;
    }
    if (std::strcmp(id, CLAP_EXT_NOTE_PORTS) == 0) {
        return &kNotePorts;
    }
    return nullptr;
}

const char* const kFeatures[] = {
    CLAP_PLUGIN_FEATURE_INSTRUMENT,
    CLAP_PLUGIN_FEATURE_SYNTHESIZER,
    CLAP_PLUGIN_FEATURE_STEREO,
    nullptr,
};

const clap_plugin_descriptor_t kDescriptor = {
    CLAP_VERSION_INIT,
    kPluginId,
    kPluginName,
    "syxg50-xp",
    "",
    "",
    "",
    "0.1.0",
    "Yamaha S-YXG50 XG software synthesizer",
    kFeatures,
};

const clap_plugin_t* CLAP_ABI factory_create(const clap_plugin_factory_t*,
                                              const clap_host_t* host,
                                              const char* plugin_id) {
    if (plugin_id == nullptr || std::strcmp(plugin_id, kPluginId) != 0) {
        return nullptr;
    }
    auto* state = new PluginState();
    state->host = host;
    state->plugin.desc = &kDescriptor;
    state->plugin.plugin_data = state;
    state->plugin.init = plugin_init;
    state->plugin.destroy = plugin_destroy;
    state->plugin.activate = plugin_activate;
    state->plugin.deactivate = plugin_deactivate;
    state->plugin.start_processing = plugin_start_processing;
    state->plugin.stop_processing = plugin_stop_processing;
    state->plugin.reset = plugin_reset;
    state->plugin.process = plugin_process;
    state->plugin.get_extension = plugin_get_extension;
    return &state->plugin;
}

uint32_t CLAP_ABI factory_count(const clap_plugin_factory_t*) { return 1; }

const clap_plugin_descriptor_t* CLAP_ABI factory_descriptor(
    const clap_plugin_factory_t*, uint32_t index) {
    return index == 0 ? &kDescriptor : nullptr;
}

const clap_plugin_factory_t kFactory = {
    factory_count,
    factory_descriptor,
    factory_create,
};

bool CLAP_ABI entry_init(const char* plugin_path) {
    g_plugin_path = plugin_path != nullptr ? plugin_path : "";
    return true;
}

void CLAP_ABI entry_deinit() {
    g_plugin_path.clear();
}

const void* CLAP_ABI entry_get_factory(const char* factory_id) {
    if (factory_id != nullptr &&
        std::strcmp(factory_id, CLAP_PLUGIN_FACTORY_ID) == 0) {
        return &kFactory;
    }
    return nullptr;
}

}  // namespace

extern "C" CLAP_EXPORT const clap_plugin_entry_t clap_entry = {
    CLAP_VERSION_INIT,
    entry_init,
    entry_deinit,
    entry_get_factory,
};
