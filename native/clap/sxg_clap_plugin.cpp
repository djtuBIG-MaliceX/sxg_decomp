#include <clap/clap.h>

#include "sxg_plugin_core.hpp"

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

namespace {

constexpr const char* kPluginId = "com.codingchords.GSYX";
constexpr const char* kPluginName = "sxg_decomp";

std::string g_plugin_path;

struct PluginState {
    clap_plugin_t plugin{};
    const clap_host_t* host = nullptr;
    sxg::PluginInstance synth;
    uint32_t max_frames = 2048;
    std::vector<int16_t> pcm;
};

bool load_engine(PluginState& p) {
    std::filesystem::path plugin_dir;
    if (!g_plugin_path.empty()) {
        std::error_code ec;
        const auto absolute = std::filesystem::absolute(g_plugin_path, ec);
        plugin_dir = (ec ? std::filesystem::path(g_plugin_path) : absolute)
                         .parent_path();
    }
    return p.synth.load(plugin_dir, "sxg_plugin_clap");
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
                p.synth.note_off(e->channel, e->key);
            } else {
                p.synth.note_on(e->channel, e->key, std::min(vel, 127));
            }
            break;
        }
        case CLAP_EVENT_NOTE_OFF: {
            const auto* e = reinterpret_cast<const clap_event_note_t*>(ev);
            p.synth.note_off(e->channel, e->key);
            break;
        }
        case CLAP_EVENT_MIDI: {
            const auto* e = reinterpret_cast<const clap_event_midi_t*>(ev);
            p.synth.handle_midi_bytes(e->data, 3);
            break;
        }
        case CLAP_EVENT_MIDI_SYSEX: {
            const auto* e = reinterpret_cast<const clap_event_midi_sysex_t*>(ev);
            if (e->buffer != nullptr && e->size >= 3 && e->buffer[0] == 0xF0) {
                p.synth.handle_sysex(e->buffer, e->size);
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
    p.synth.render_pcm(static_cast<int>(frames), p.pcm.data());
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
    if (!p->synth.loaded()) {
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
    p->synth.set_sample_rate(sample_rate);
    p->max_frames = std::max<uint32_t>(max_frames_count, 1);
    p->pcm.resize(static_cast<size_t>(p->max_frames) * 2);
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
    p->synth.reset();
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
