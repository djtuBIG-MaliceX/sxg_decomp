// VST 2.4 instrument wrapper for the native S-YXG50 engine.
//
// The synthesis engine, ROM loading, MIDI handling, and state live in the
// shared plugin core (sxg_plugin_core.cpp). This file only adapts the VST2
// ABI declared in sxg_vst2_abi.h; no Steinberg VST2 SDK is used.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "sxg_plugin_core.hpp"
#include "sxg_vst2_abi.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <vector>

namespace sxg::vst2 {
namespace {

constexpr const char* kEffectName = "S-YXG50 Native";
constexpr const char* kVendorName = "syxg50-xp";

void copy_text(void *dst, const char *text, std::size_t capacity) {
    if (dst == nullptr || capacity == 0) {
        return;
    }
    std::snprintf(static_cast<char *>(dst), capacity, "%s", text != nullptr ? text : "");
}

std::filesystem::path module_directory() {
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&module_directory), &module)) {
        return {};
    }
    wchar_t buffer[MAX_PATH];
    const DWORD length = GetModuleFileNameW(module, buffer, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) {
        return {};
    }
    return std::filesystem::path(buffer).parent_path();
}

int midi_message_length(std::uint8_t status) {
    switch (status & 0xF0u) {
        case 0x80:
        case 0x90:
        case 0xA0:
        case 0xB0:
        case 0xE0:
            return 3;
        case 0xC0:
        case 0xD0:
            return 2;
        default:
            break;
    }
    switch (status) {
        case 0xF1:
        case 0xF3:
            return 2;
        case 0xF2:
            return 3;
        case 0xF6:
        case 0xF8:
        case 0xFA:
        case 0xFB:
        case 0xFC:
        case 0xFE:
        case 0xFF:
            return 1;
        default:
            return 0;
    }
}

class Vst2Plugin {
public:
    explicit Vst2Plugin(host_callback host) : m_host(host) {
        std::memset(&m_effect, 0, sizeof(m_effect));
        m_effect.magic = effect_magic;
        m_effect.dispatcher = dispatch_thunk;
        m_effect.process = process_add_thunk;
        m_effect.set_parameter = set_parameter_thunk;
        m_effect.get_parameter = get_parameter_thunk;
        m_effect.num_programs = 1;
        m_effect.num_params = 0;
        m_effect.num_inputs = 0;
        m_effect.num_outputs = 2;
        m_effect.flags = can_replacing | is_synth;
        m_effect.object = this;
        m_effect.unique_id = plugin_id;
        m_effect.version = 1000;
        m_effect.process_replacing = process_replace_thunk;
        m_events.reserve(1024);
    }

    effect *interface() { return &m_effect; }

private:
    struct queued_event {
        vint32 offset = 0;
        std::vector<std::uint8_t> bytes;
    };

    static Vst2Plugin *self(effect *e) {
        return e != nullptr ? static_cast<Vst2Plugin *>(e->object) : nullptr;
    }

    static vintptr SXG_VST2_CALL dispatch_thunk(effect *e, vint32 opcode,
                                                vint32 index, vintptr value,
                                                void *ptr, float opt) {
        try {
            Vst2Plugin *p = self(e);
            return p != nullptr ? p->dispatch(opcode, index, value, ptr, opt) : 0;
        } catch (...) {
            return 0;
        }
    }

    static void SXG_VST2_CALL process_replace_thunk(effect *e, float **inputs,
                                                    float **outputs, vint32 frames) {
        Vst2Plugin *p = self(e);
        if (p == nullptr) {
            return;
        }
        try {
            p->process(inputs, outputs, frames, true);
        } catch (...) {
            zero_outputs(outputs, frames);
        }
    }

    static void SXG_VST2_CALL process_add_thunk(effect *e, float **inputs,
                                                float **outputs, vint32 frames) {
        Vst2Plugin *p = self(e);
        if (p == nullptr) {
            return;
        }
        try {
            p->process(inputs, outputs, frames, false);
        } catch (...) {
        }
    }

    static void SXG_VST2_CALL set_parameter_thunk(effect *, vint32, float) {}
    static float SXG_VST2_CALL get_parameter_thunk(effect *, vint32) { return 0.0f; }

    static void zero_outputs(float **outputs, vint32 frames) {
        if (outputs == nullptr || frames <= 0) {
            return;
        }
        for (int ch = 0; ch < 2; ++ch) {
            if (outputs[ch] != nullptr) {
                std::memset(outputs[ch], 0,
                            static_cast<std::size_t>(frames) * sizeof(float));
            }
        }
    }

    void open() {
        if (!m_synth.loaded()) {
            m_synth.load(module_directory(), "sxg_plugin_vst2");
        }
        if (m_host != nullptr) {
            m_host(&m_effect, host_want_midi, 0, 1, nullptr, 0.0f);
        }
    }

    vintptr dispatch(vint32 opcode, vint32 index, vintptr value, void *ptr, float opt) {
        switch (opcode) {
            case eff_open:
                open();
                return 1;
            case eff_close:
                delete this;
                return 1;
            case eff_set_program:
            case eff_set_program_name:
            case eff_set_block_size:
                return 1;
            case eff_get_program:
                return 0;
            case eff_get_program_name:
            case eff_get_program_name_indexed:
                copy_text(ptr, "Default", 24);
                return 1;
            case eff_get_param_name:
            case eff_get_param_label:
            case eff_get_param_display:
                return 0;
            case eff_set_sample_rate:
                if (opt > 0.0f) {
                    m_synth.set_sample_rate(opt);
                }
                return 1;
            case eff_mains_changed:
                return 1;
            case eff_start_process:
            case eff_stop_process:
                return 1;
            case eff_process_events:
                return queue_events(static_cast<const events *>(ptr));
            case eff_get_chunk:
            case eff_set_chunk:
                // No engine state serialization yet; do not advertise chunks.
                return 0;
            case eff_can_be_automated:
                return 0;
            case eff_string_to_parameter:
                return 0;
            case eff_edit_get_rect:
            case eff_edit_open:
            case eff_edit_close:
            case eff_edit_idle:
                return 0;
            case eff_get_plug_category:
                return category_synth;
            case eff_get_effect_name:
                copy_text(ptr, kEffectName, 64);
                return 1;
            case eff_get_vendor_string:
                copy_text(ptr, kVendorName, 64);
                return 1;
            case eff_get_product_string:
                copy_text(ptr, kEffectName, 64);
                return 1;
            case eff_get_vendor_version:
                return 1000;
            case eff_can_do:
                if (ptr == nullptr) {
                    return 0;
                }
                if (std::strcmp(static_cast<const char *>(ptr), "receiveVstEvents") == 0 ||
                    std::strcmp(static_cast<const char *>(ptr), "receiveVstMidiEvent") == 0 ||
                    std::strcmp(static_cast<const char *>(ptr), "receiveVstSysexEvent") == 0) {
                    return 1;
                }
                return -1;
            case eff_get_tail_size:
                return vintptr(m_synth.sample_rate() * 4.0);
            case eff_get_vst_version:
                return 2400;
            case eff_set_process_precision:
                return value == 0 ? 1 : 0;  // 32-bit float only
            case eff_get_midi_input_channels:
                return 16;
            case eff_get_midi_output_channels:
                return 0;
            default:
                return 0;
        }
    }

    vintptr queue_events(const events *list) {
        if (list == nullptr || list->count < 0 || list->count > 65536) {
            return 0;
        }
        const auto *base = reinterpret_cast<const std::uint8_t *>(list);
        const auto *item_array = reinterpret_cast<const event *const *>(
            base + offsetof(events, items));
        for (vint32 i = 0; i < list->count; ++i) {
            const event *ev = item_array[i];
            if (ev == nullptr) {
                continue;
            }
            queued_event queued;
            queued.offset = std::max<vint32>(0, ev->delta_frames);
            if (ev->type == midi_type && ev->byte_size >= midi_event_byte_size) {
                const auto *midi = reinterpret_cast<const midi_event *>(ev);
                const int length = midi_message_length(midi->midi_data[0]);
                if (length > 0) {
                    queued.bytes.assign(midi->midi_data, midi->midi_data + length);
                }
            } else if (ev->type == sysex_type && ev->byte_size >= sysex_event_byte_size) {
                const auto *sysex = reinterpret_cast<const sysex_event *>(ev);
                if (sysex->dump != nullptr && sysex->dump_bytes > 0 &&
                    sysex->dump_bytes <= 4 * 1024 * 1024) {
                    queued.bytes.assign(
                        reinterpret_cast<const std::uint8_t *>(sysex->dump),
                        reinterpret_cast<const std::uint8_t *>(sysex->dump) +
                            sysex->dump_bytes);
                }
            }
            if (!queued.bytes.empty()) {
                m_events.push_back(std::move(queued));
            }
        }
        return 1;
    }

    void process(float **, float **outputs, vint32 frames, bool replace) {
        if (frames <= 0 || outputs == nullptr ||
            (outputs[0] == nullptr && outputs[1] == nullptr)) {
            m_events.clear();
            return;
        }
        if (m_pcm.size() < static_cast<std::size_t>(frames) * 2) {
            m_pcm.resize(static_cast<std::size_t>(frames) * 2);
        }

        std::stable_sort(m_events.begin(), m_events.end(),
                         [](const queued_event &a, const queued_event &b) {
                             return a.offset < b.offset;
                         });
        vint32 done = 0;
        for (const queued_event &ev : m_events) {
            const vint32 at = std::clamp(ev.offset, done, frames);
            if (at > done) {
                render_to_outputs(outputs, done, at - done, replace);
            }
            m_synth.handle_midi_bytes(ev.bytes.data(),
                                      static_cast<std::uint32_t>(ev.bytes.size()));
            done = at;
        }
        m_events.clear();
        if (done < frames) {
            render_to_outputs(outputs, done, frames - done, replace);
        }
    }

    void render_to_outputs(float **outputs, vint32 offset, vint32 frames, bool replace) {
        m_synth.render_pcm(frames, m_pcm.data());
        float *left = outputs[0];
        float *right = outputs[1];
        for (vint32 i = 0; i < frames; ++i) {
            const float l = static_cast<float>(m_pcm[static_cast<std::size_t>(i) * 2]) / 32768.0f;
            const float r = static_cast<float>(m_pcm[static_cast<std::size_t>(i) * 2 + 1]) / 32768.0f;
            if (left != nullptr) {
                if (replace) {
                    left[offset + i] = l;
                } else {
                    left[offset + i] += l;
                }
            }
            if (right != nullptr) {
                if (replace) {
                    right[offset + i] = r;
                } else {
                    right[offset + i] += r;
                }
            }
        }
    }

    effect m_effect{};
    host_callback m_host = nullptr;
    PluginInstance m_synth;
    std::vector<queued_event> m_events;
    std::vector<int16_t> m_pcm;
};

}  // namespace

effect *create_plugin(host_callback host) {
    return (new Vst2Plugin(host))->interface();
}

}  // namespace sxg::vst2

extern "C" __declspec(dllexport) sxg::vst2::effect *SXG_VST2_CALL
VSTPluginMain(sxg::vst2::host_callback host) {
    try {
        return sxg::vst2::create_plugin(host);
    } catch (...) {
        return nullptr;
    }
}
