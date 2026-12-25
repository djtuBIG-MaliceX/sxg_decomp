// Small VST2 host used to verify the native S-YXG50 DLL ABI without a DAW.
//
// With no argument it loads sxg_plugin_vst2.dll from the current directory.
// Pass --audio to additionally require that a MIDI note produces sound
// (needs the original ROM bank files).

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "sxg_vst2_abi.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

using namespace sxg::vst2;

namespace {

using entry_fn = effect *(SXG_VST2_CALL *)(host_callback);

vintptr SXG_VST2_CALL host(effect *, vint32 opcode, vint32, vintptr, void *, float) {
    return opcode == host_version ? 2400 : 0;
}

bool finite_audio(const std::vector<float> &samples) {
    for (float value : samples) {
        if (!std::isfinite(value)) {
            return false;
        }
    }
    return true;
}

}  // namespace

int main(int argc, char **argv) {
    const char *path = argc > 1 ? argv[1] : "sxg_plugin_vst2.dll";
    const bool require_audio = argc > 2 && std::strcmp(argv[2], "--audio") == 0;

    HMODULE module = LoadLibraryA(path);
    if (module == nullptr) {
        std::fprintf(stderr, "cannot load %s (%lu)\n", path, GetLastError());
        return 1;
    }
    auto entry = reinterpret_cast<entry_fn>(GetProcAddress(module, "VSTPluginMain"));
    if (entry == nullptr) {
        std::fprintf(stderr, "VSTPluginMain is missing\n");
        FreeLibrary(module);
        return 1;
    }
    effect *fx = entry(host);
    if (fx == nullptr || fx->magic != effect_magic || fx->dispatcher == nullptr ||
        fx->process_replacing == nullptr) {
        std::fprintf(stderr, "invalid VST2 effect\n");
        FreeLibrary(module);
        return 1;
    }
    if (fx->num_outputs != 2 || (fx->flags & is_synth) == 0 ||
        fx->unique_id != plugin_id ||
        fx->dispatcher(fx, eff_get_plug_category, 0, 0, nullptr, 0.0f) != category_synth) {
        std::fprintf(stderr, "plugin is not a stereo GXYS instrument\n");
        FreeLibrary(module);
        return 1;
    }
    if (fx->dispatcher(fx, eff_get_vst_version, 0, 0, nullptr, 0.0f) < 2400 ||
        fx->dispatcher(fx, eff_can_do, 0, 0, const_cast<char *>("receiveVstMidiEvent"), 0.0f) != 1 ||
        fx->dispatcher(fx, eff_can_do, 0, 0, const_cast<char *>("receiveVstSysexEvent"), 0.0f) != 1) {
        std::fprintf(stderr, "MIDI/VST2 capability check failed\n");
        FreeLibrary(module);
        return 1;
    }

    fx->dispatcher(fx, eff_open, 0, 0, nullptr, 0.0f);
    fx->dispatcher(fx, eff_set_sample_rate, 0, 0, nullptr, 44100.0f);
    fx->dispatcher(fx, eff_set_block_size, 0, 64, nullptr, 0.0f);
    fx->dispatcher(fx, eff_mains_changed, 0, 1, nullptr, 0.0f);

    char xg_on[] = {static_cast<char>(0xF0), 0x43, 0x10, 0x4C, 0x00,
                    0x00, 0x7E, 0x00, static_cast<char>(0xF7)};
    sysex_event reset{};
    reset.type = sysex_type;
    reset.byte_size = sysex_event_byte_size;
    reset.dump_bytes = static_cast<vint32>(sizeof(xg_on));
    reset.dump = xg_on;
    midi_event note{};
    note.type = midi_type;
    note.byte_size = midi_event_byte_size;
    note.delta_frames = 7;
    note.midi_data[0] = 0x90;
    note.midi_data[1] = 60;
    note.midi_data[2] = 100;
    events incoming{};
    incoming.count = 2;
    incoming.items[0] = reinterpret_cast<event *>(&reset);
    incoming.items[1] = reinterpret_cast<event *>(&note);
    if (!fx->dispatcher(fx, eff_process_events, 0, 0, &incoming, 0.0f)) {
        std::fprintf(stderr, "MIDI/SysEx events were rejected\n");
        FreeLibrary(module);
        return 1;
    }

    std::vector<float> left(64), right(64);
    float *outputs[2] = {left.data(), right.data()};
    fx->process_replacing(fx, nullptr, outputs, 64);
    if (!finite_audio(left) || !finite_audio(right)) {
        std::fprintf(stderr, "non-finite audio\n");
        FreeLibrary(module);
        return 1;
    }
    if (require_audio) {
        bool audible = false;
        for (int block = 0; block < 30000 && !audible; ++block) {
            fx->process_replacing(fx, nullptr, outputs, 64);
            for (int i = 0; i < 64; ++i) {
                if (std::fabs(left[i]) > 1.0e-7f || std::fabs(right[i]) > 1.0e-7f) {
                    audible = true;
                    break;
                }
            }
        }
        if (!audible) {
            std::fprintf(stderr, "MIDI produced no audio (ROM banks missing?)\n");
            FreeLibrary(module);
            return 1;
        }
    }

    char name[64] = {};
    char vendor[64] = {};
    fx->dispatcher(fx, eff_get_effect_name, 0, 0, name, 0.0f);
    fx->dispatcher(fx, eff_get_vendor_string, 0, 0, vendor, 0.0f);
    fx->dispatcher(fx, eff_mains_changed, 0, 0, nullptr, 0.0f);
    fx->dispatcher(fx, eff_close, 0, 0, nullptr, 0.0f);
    FreeLibrary(module);
    std::printf("VST2i probe passed: %s (%s), stereo, GXYS, MIDI%s\n",
                name, vendor, require_audio ? "/audio" : "");
    return 0;
}
