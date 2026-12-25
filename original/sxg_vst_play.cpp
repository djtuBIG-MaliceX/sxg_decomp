// 32-bit offline renderer for the S-YXG50 VST reference plugin.
//
// The DLL exports only `main(audioMasterCallback)`, the standard VST 2 entry
// point. `main` constructs the plugin, initializes its embedded synth engine
// from the same SXGBIN*.TBL/SXGWAVE*.TBL files, and returns an embedded
// AEffect at plugin+0x20. This program feeds Standard MIDI File events in
// chronological order through effProcessEvents and renders processReplacing
// into a WAV for comparison with sxg_original_play.

#if defined(SXG_DIRECT_VST)
#include "sxg_worker_protocol.hpp"
#else
#include "sxg_worker_client.hpp"
#endif

#include "sxg_audio.hpp"
#include "sxg_console_key.hpp"
#include "sxg_midi_in.hpp"
#include "sxg_smf.hpp"
#include "sxg_wav.hpp"

#if defined(SXG_DIRECT_VST)
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include "sxg_win_compat.hpp"
#endif
#endif

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <utility>
#include <vector>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

#if defined(SXG_DIRECT_VST)
namespace worker = sxg::worker;
#endif

namespace {

#if defined(SXG_DIRECT_VST)
using vint32 = int32_t;
using vintptr = intptr_t;

struct AEffect;
using HostCallback = vintptr (__cdecl *)(AEffect*, vint32, vint32, vintptr,
                                         void*, float);
using DispatcherProc = vintptr (__cdecl *)(AEffect*, vint32, vint32, vintptr,
                                           void*, float);
using ProcessProc = void (__cdecl *)(AEffect*, float**, float**, vint32);

// VST 2.4 binary ABI (32-bit): 144-byte AEffect, processReplacing at +0x50.
struct AEffect {
    vint32 magic;
    DispatcherProc dispatcher;
    ProcessProc process;
    void* setParameter;
    void* getParameter;
    vint32 numPrograms;
    vint32 numParams;
    vint32 numInputs;
    vint32 numOutputs;
    vint32 flags;
    vintptr reserved1;
    vintptr reserved2;
    vint32 initialDelay;
    vint32 realQualities;
    vint32 offQualities;
    float ioRatio;
    void* object;
    void* user;
    vint32 uniqueID;
    vint32 version;
    ProcessProc processReplacing;
    ProcessProc processDoubleReplacing;
    char future[56];
};

struct VstEvent {
    vint32 type;
    vint32 byteSize;
    vint32 deltaFrames;
    vint32 flags;
    char data[16];
};

struct VstMidiEvent {
    vint32 type;
    vint32 byteSize;
    vint32 deltaFrames;
    vint32 flags;
    vint32 noteLength;
    vint32 noteOffset;
    uint8_t midiData[4];
    int8_t detune;
    uint8_t noteOffVelocity;
    uint8_t reserved1;
    uint8_t reserved2;
};

struct VstSysexEvent {
    vint32 type;
    vint32 byteSize;
    vint32 deltaFrames;
    vint32 flags;
    vint32 dumpBytes;
    vintptr reserved1;
    char* dump;
    vintptr reserved2;
};

struct VstEvents {
    vint32 numEvents;
    vintptr reserved;
    VstEvent* events[1];
};

using VstMain = AEffect* (__cdecl *)(HostCallback);

static_assert(sizeof(AEffect) == 144, "32-bit VST AEffect ABI mismatch");
static_assert(offsetof(AEffect, processReplacing) == 80,
              "32-bit VST processReplacing ABI mismatch");
static_assert(sizeof(VstMidiEvent) == 32,
              "32-bit VST VstMidiEvent ABI mismatch");
static_assert(sizeof(VstSysexEvent) == 32,
              "32-bit VST VstSysexEvent ABI mismatch");

constexpr vint32 kEffectMagic = 0x56737450;  // 'VstP'
#endif

struct Options {
    std::string vst_path;
    std::string midi_path;
    std::string wav_path;
    std::string backend = "auto";
    int rate = 44100;
    int block_frames = 512;
    int polyphony = 128;
    double duration = -1.0;
    double tail_seconds = 2.0;
    bool quantize = false;
    bool offline = false;
    bool start_logging = false;
    bool quiet = false;
    bool list_midi = false;
    bool list_devices = false;
    int midi_device = -1;
};

int usage() {
    std::cerr
        << "usage: sxg_vst_play [options] [song.mid]\n"
        << "       sxg_vst_play --list-midi\n"
        << "       sxg_vst_play --list-devices\n"
        << "\n"
        << "32-bit S-YXG50 VST playback/render tool.\n"
        << "With no MIDI file it opens a live MIDI input device.\n"
        << "  --vst PATH         S-YXG50.dll (default: ./S-YXG50.dll)\n"
        << "  --wav PATH         WAV target for the W toggle (default: <song>.vst.wav)\n"
        << "  --rate HZ          11025, 22050 or 44100 (default: 44100)\n"
        << "  --block FRAMES     render block size, 64..4096 (default: 512)\n"
        << "  --poly N           voice polyphony, 32..512 (default: 128)\n"
        << "  --duration SEC     stop after SEC seconds\n"
        << "  --tail SEC         seconds after last MIDI event (default: 2)\n"
        << "  --quantize         deliver each block's events at delta 0\n"
        << "  --backend NAME     auto, waveout, audioqueue, alsa or null\n"
        << "  --offline          render as fast as possible to WAV (no audio out)\n"
        << "  --start-logging    begin WAV logging immediately\n"
        << "  --quiet            suppress progress output\n"
        << "  --list-midi        list available MIDI input devices and exit\n"
        << "  --list-devices     list audio outputs and MIDI inputs and exit\n"
        << "  --midi-device N    live MIDI input device index (default: first)\n"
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

bool parse_args(int argc, char** argv, Options& opt) {
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        auto need = [&](const char* name) -> const char* {
            if (i + 1 >= argc) {
                std::cerr << "error: " << name << " requires a value\n";
                return nullptr;
            }
            return argv[++i];
        };
        if (arg == "--help" || arg == "-h") {
            return false;
        } else if (arg == "--vst") {
            const char* v = need("--vst");
            if (!v) return false;
            opt.vst_path = v;
        } else if (arg == "--wav") {
            const char* v = need("--wav");
            if (!v) return false;
            opt.wav_path = v;
        } else if (arg == "--rate") {
            const char* v = need("--rate");
            if (!v) return false;
            opt.rate = std::stoi(v);
        } else if (arg == "--poly") {
            const char* v = need("--poly");
            if (!v) return false;
            opt.polyphony = std::stoi(v);
        } else if (arg == "--block") {
            const char* v = need("--block");
            if (!v) return false;
            opt.block_frames = std::stoi(v);
        } else if (arg == "--duration") {
            const char* v = need("--duration");
            if (!v) return false;
            opt.duration = std::stod(v);
        } else if (arg == "--tail") {
            const char* v = need("--tail");
            if (!v) return false;
            opt.tail_seconds = std::stod(v);
        } else if (arg == "--quantize") {
            opt.quantize = true;
        } else if (arg == "--backend") {
            const char* v = need("--backend");
            if (!v) return false;
            opt.backend = v;
        } else if (arg == "--offline") {
            opt.offline = true;
        } else if (arg == "--start-logging") {
            opt.start_logging = true;
        } else if (arg == "--quiet") {
            opt.quiet = true;
        } else if (arg == "--list-midi") {
            opt.list_midi = true;
        } else if (arg == "--list-devices") {
            opt.list_devices = true;
        } else if (arg == "--midi-device") {
            const char* v = need("--midi-device");
            if (!v) return false;
            opt.midi_device = std::stoi(v);
        } else if (!arg.empty() && arg[0] == '-') {
            std::cerr << "error: unknown option " << arg << "\n";
            return false;
        } else if (opt.midi_path.empty()) {
            opt.midi_path = arg;
        } else {
            std::cerr << "error: multiple MIDI files\n";
            return false;
        }
    }
    if (opt.midi_path.empty() && !opt.list_midi && !opt.list_devices && opt.midi_device < -1) {
        std::cerr << "error: invalid MIDI device index\n";
        return false;
    }
    if (opt.rate != 11025 && opt.rate != 22050 && opt.rate != 44100) {
        std::cerr << "error: unsupported sample rate\n";
        return false;
    }
    opt.polyphony = std::max(32, std::min(512, opt.polyphony));
    opt.block_frames = std::max(64, std::min(4096, opt.block_frames));
    return true;
}

#if defined(SXG_DIRECT_VST)
vintptr __cdecl host_callback(AEffect*, vint32 opcode, vint32, vintptr,
                              void* ptr, float) {
    if (opcode == 1) {       // audioMasterVersion
        return 2400;
    }
    if (opcode == 6) {       // audioMasterWantMidi
        return 1;
    }
    // SGP2.DLL / S-YXG2006LE.DLL queries the host vendor string with opcode
    // 32 and refuses to start unless it is "YAMAHA". The shipped patched DLL
    // has this host lock removed; supplying the string also lets the original
    // unpatched SGP2.OLD load in the reference player.
    if (opcode == 32 && ptr != nullptr) {
        std::strcpy(static_cast<char*>(ptr), "YAMAHA");
        return 1;
    }
    return 0;
}
#endif

struct PendingEvent {
    int32_t delta = 0;
    bool sysex = false;
    std::vector<uint8_t> data;
};

#if defined(SXG_DIRECT_VST)
using SetEnginePolyphony = void (__stdcall *)(void*, int);

// S-YXG50's CPlugin is the VST AEffect minus 0x20. CPlugin+0xB0 points to
// its 0x58-byte wrapper object; wrapper+8 is the synth engine and
// wrapper+0xD mirrors the configured polyphony byte. Engine vtable+0x0C
// (sub_100038A0) stores the 32-bit voice limit at engine+0x18.
bool apply_vst_polyphony(AEffect* effect, HMODULE module, int polyphony) {
    if (effect == nullptr || module == nullptr) {
        return false;
    }
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(module);
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(
        reinterpret_cast<uint8_t*>(module) + dos->e_lfanew);
    const auto begin = reinterpret_cast<uintptr_t>(module);
    const auto end = begin + nt->OptionalHeader.SizeOfImage;
    uint8_t* cplugin = reinterpret_cast<uint8_t*>(effect) - 0x20;
    auto* wrapper = *reinterpret_cast<uint8_t**>(cplugin + 0xb0);
    if (wrapper == nullptr) {
        return false;
    }
    auto* engine = *reinterpret_cast<uint8_t**>(wrapper + 8);
    if (engine == nullptr) {
        return false;
    }
    auto** vtable = *reinterpret_cast<void***>(engine);
    if (vtable == nullptr || vtable[3] == nullptr) {
        return false;
    }
    const auto fn_address = reinterpret_cast<uintptr_t>(vtable[3]);
    if (fn_address < begin || fn_address >= end) {
        return false;
    }
    reinterpret_cast<SetEnginePolyphony>(vtable[3])(engine, polyphony);
    if (polyphony <= 255) {
        wrapper[0xd] = static_cast<uint8_t>(polyphony);
    }
    return true;
}

void render_vst_block(AEffect* effect,
                      const std::vector<PendingEvent>& pending,
                      int n,
                      std::vector<float>& left,
                      std::vector<float>& right,
                      std::vector<float>& in_left,
                      std::vector<float>& in_right,
                      std::vector<int16_t>& pcm) {
    std::vector<VstMidiEvent> midi_events(pending.size());
    std::vector<VstSysexEvent> sysex_events(pending.size());
    std::vector<uint8_t> sysex_blob;
    std::vector<size_t> sysex_offsets(pending.size(), 0);
    for (size_t i = 0; i < pending.size(); ++i) {
        if (!pending[i].sysex) {
            VstMidiEvent& me = midi_events[i];
            me.type = 1;
            me.byteSize = 32;
            me.deltaFrames = pending[i].delta;
            for (size_t k = 0; k < pending[i].data.size() && k < 4; ++k) {
                me.midiData[k] = pending[i].data[k];
            }
        } else {
            VstSysexEvent& se = sysex_events[i];
            se.type = 6;
            se.byteSize = 32;
            se.deltaFrames = pending[i].delta;
            se.dumpBytes = static_cast<vint32>(pending[i].data.size());
            sysex_offsets[i] = sysex_blob.size();
            sysex_blob.insert(sysex_blob.end(),
                              pending[i].data.begin(), pending[i].data.end());
        }
    }
    for (size_t i = 0; i < pending.size(); ++i) {
        if (pending[i].sysex) {
            sysex_events[i].dump = reinterpret_cast<char*>(
                sysex_blob.data() + sysex_offsets[i]);
        }
    }
    std::vector<VstEvent*> event_ptrs;
    event_ptrs.reserve(pending.size());
    for (size_t i = 0; i < pending.size(); ++i) {
        event_ptrs.push_back(pending[i].sysex
            ? reinterpret_cast<VstEvent*>(&sysex_events[i])
            : reinterpret_cast<VstEvent*>(&midi_events[i]));
    }
    std::vector<uint8_t> event_storage;
    if (!event_ptrs.empty()) {
        event_storage.assign(8 + event_ptrs.size() * sizeof(VstEvent*), 0);
        const vint32 count = static_cast<vint32>(event_ptrs.size());
        std::memcpy(event_storage.data(), &count, sizeof(count));
        for (size_t i = 0; i < event_ptrs.size(); ++i) {
            std::memcpy(event_storage.data() + 8 + i * sizeof(VstEvent*),
                        &event_ptrs[i], sizeof(VstEvent*));
        }
        effect->dispatcher(effect, 25, 0, 0, event_storage.data(), 0.0f);
    }
    std::fill(left.begin(), left.end(), 0.0f);
    std::fill(right.begin(), right.end(), 0.0f);
#ifdef _WIN32
    if (std::getenv("SXG_VST_ENGINE_DUMP")) {
        static bool edone = false;
        if (!edone) {
            edone = true;
            uint8_t* cplugin = reinterpret_cast<uint8_t*>(effect) - 0x20;
            auto* wrapper = *reinterpret_cast<uint8_t**>(cplugin + 0xb0);
            auto* engine = wrapper ? *reinterpret_cast<uint8_t**>(wrapper + 8) : nullptr;
            MEMORY_BASIC_INFORMATION mbi{};
            if (engine && VirtualQuery(engine, &mbi, sizeof(mbi))) {
                const size_t len = std::min<size_t>(mbi.RegionSize, 16u * 1024 * 1024);
                std::vector<uint8_t> mem(len);
                SIZE_T got = 0;
                if (ReadProcessMemory(GetCurrentProcess(), mbi.BaseAddress, mem.data(), len, &got)) {
                    std::ofstream out(".work/vst_engine.bin", std::ios::binary);
                    out.write(reinterpret_cast<const char*>(mem.data()), static_cast<std::streamsize>(got));
                    std::fprintf(stderr, "engine=%p region_base=%p region_len=%zx engine_off=%zx got=%zu\n",
                                 static_cast<void*>(engine), mbi.BaseAddress, mbi.RegionSize,
                                 reinterpret_cast<uint8_t*>(engine) - reinterpret_cast<uint8_t*>(mbi.BaseAddress), static_cast<size_t>(got));
                }
            }
        }
    }
#endif
#ifdef _WIN32
    if (std::getenv("SXG_VST_PARTS")) {
        static bool done = false;
        if (!done) {
            done = true;
            SYSTEM_INFO si{};
            GetSystemInfo(&si);
            uintptr_t addr = reinterpret_cast<uintptr_t>(si.lpMinimumApplicationAddress);
            const uintptr_t max_addr = reinterpret_cast<uintptr_t>(si.lpMaximumApplicationAddress);
            while (addr < max_addr) {
                MEMORY_BASIC_INFORMATION mbi{};
                if (VirtualQuery(reinterpret_cast<void*>(addr), &mbi, sizeof(mbi)) == 0) break;
                addr = reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
                if (mbi.State != MEM_COMMIT) continue;
                if ((mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) != 0) continue;
                const size_t len = mbi.RegionSize;
                if (len < 288 * 16 || len > 64u * 1024 * 1024) continue;
                std::vector<uint8_t> buf(len);
                SIZE_T got = 0;
                if (!ReadProcessMemory(GetCurrentProcess(), mbi.BaseAddress, buf.data(), len, &got)) continue;
                for (size_t p = 0; p + 288 * 16 <= got; p += 4) {
                    bool ok = true;
                    for (int i = 1; i < 12; ++i) {
                        if (buf[p + 288 * i + 221] != static_cast<uint8_t>(i)) { ok = false; break; }
                    }
                    if (ok) {
                        const uint8_t* q = buf.data() + p + 288;
                        uint16_t v110 = 0;
                        std::memcpy(&v110, q + 110, 2);
                        if (v110 != 0x2000 || q[24] != 0x40 || q[25] != 0x40) continue;
                        std::fprintf(stderr, "VST partarray base=%p part1: p7=%02x cc71=%02x cc74=%02x f30=%02x f71=%02x f84=%02x f91=%02x m107=%02x m109=%02x m194=%02x m195=%02x p110=%04x cache272=%04x\n",
                                     reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(mbi.BaseAddress) + p),
                                     q[7], q[25], q[24], q[30], q[71], q[84], q[91],
                                     q[107], q[109], q[194], q[195], v110,
                                     *reinterpret_cast<const uint16_t*>(q + 272));
                    }
                }
            }
        }
    }
#endif
    float* inputs[2] = {in_left.data(), in_right.data()};
    float* outputs[2] = {left.data(), right.data()};
    effect->processReplacing(effect, inputs, outputs, n);
#ifdef _WIN32
    if (std::getenv("SXG_VST_ENGINE_DUMP")) {
        static bool adone = false;
        if (!adone) {
            adone = true;
            uint8_t* cplugin = reinterpret_cast<uint8_t*>(effect) - 0x20;
            auto* wrapper = *reinterpret_cast<uint8_t**>(cplugin + 0xb0);
            auto* engine = wrapper ? *reinterpret_cast<uint8_t**>(wrapper + 8) : nullptr;
            MEMORY_BASIC_INFORMATION mbi{};
            if (engine && VirtualQuery(engine, &mbi, sizeof(mbi))) {
                const size_t len = std::min<size_t>(mbi.RegionSize, 16u * 1024 * 1024);
                std::vector<uint8_t> mem(len);
                SIZE_T got = 0;
                if (ReadProcessMemory(GetCurrentProcess(), mbi.BaseAddress, mem.data(), len, &got)) {
                    std::ofstream out(".work/vst_engine_after.bin", std::ios::binary);
                    out.write(reinterpret_cast<const char*>(mem.data()), static_cast<std::streamsize>(got));
                    std::fprintf(stderr, "after engine=%p base=%p off=%zx\n", static_cast<void*>(engine), mbi.BaseAddress,
                                 reinterpret_cast<uint8_t*>(engine) - reinterpret_cast<uint8_t*>(mbi.BaseAddress));
                }
            }
        }
    }
#endif
    pcm.resize(static_cast<size_t>(n) * 2);
    for (int i = 0; i < n; ++i) {
        const float l = std::clamp(left[static_cast<size_t>(i)], -1.0f, 1.0f);
        const float r = std::clamp(right[static_cast<size_t>(i)], -1.0f, 1.0f);
        pcm[static_cast<size_t>(i) * 2] = static_cast<int16_t>(std::lround(l * 32767.0f));
        pcm[static_cast<size_t>(i) * 2 + 1] = static_cast<int16_t>(std::lround(r * 32767.0f));
    }
}
#endif

}  // namespace

#if defined(SXG_DIRECT_VST)
static int run_vst_worker(int argc, char** argv) {
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#endif
    if (argc < 5) {
        worker::write_status_error(stdout, "missing VST worker arguments");
        return 2;
    }
    HMODULE module = nullptr;
    AEffect* effect = nullptr;
    std::vector<PendingEvent> pending;
    try {
        const int rate = std::stoi(argv[2]);
        const int block_frames = std::stoi(argv[3]);
        const int polyphony = std::stoi(argv[4]);
#ifndef _WIN32
        install_alignment_compat();
#endif
        module = LoadLibraryA(argv[1]);
        if (module == nullptr) {
            throw std::runtime_error("LoadLibrary failed (" +
                std::to_string(GetLastError()) + ") for " + argv[1]);
        }
        auto entry = reinterpret_cast<VstMain>(GetProcAddress(module, "main"));
        if (entry == nullptr) {
            throw std::runtime_error("S-YXG50.dll has no exported main");
        }
        effect = entry(host_callback);
        if (effect == nullptr || effect->magic != kEffectMagic ||
            effect->dispatcher == nullptr ||
            effect->processReplacing == nullptr) {
            throw std::runtime_error("VST entry did not return a usable AEffect");
        }
        effect->dispatcher(effect, 0, 0, 0, nullptr, 0.0f);
        effect->dispatcher(effect, 10, 0, 0, nullptr,
                           static_cast<float>(rate));
        effect->dispatcher(effect, 11, 0, block_frames, nullptr, 0.0f);
        effect->dispatcher(effect, 12, 0, 1, nullptr, 0.0f);
        if (!apply_vst_polyphony(effect, module, polyphony)) {
            std::fprintf(stderr, "warning: could not apply VST polyphony override\n");
        }
        if (!worker::write_status_ok(stdout)) {
            throw std::runtime_error("cannot write worker status");
        }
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
                PendingEvent ev;
                ev.delta = delta;
                ev.sysex = !data.empty() &&
                           (data[0] == 0xF0 || data[0] == 0xF7);
                ev.data = std::move(data);
                pending.push_back(std::move(ev));
                if (!worker::write_status_ok(stdout)) return 1;
            } else if (command == worker::kCommandRender) {
                uint32_t frames = 0;
                if (!worker::read_u32(stdin, frames) ||
                    frames == 0 || frames > (1u << 20)) {
                    worker::write_status_error(stdout, "bad render command");
                    return 1;
                }
                const int n = static_cast<int>(frames);
                std::vector<float> left(frames), right(frames);
                std::vector<float> in_left(frames, 0.0f), in_right(frames, 0.0f);
                std::vector<int16_t> pcm;
                render_vst_block(effect, pending, n, left, right,
                                 in_left, in_right, pcm);
                pending.clear();
                if (!worker::write_status_ok(stdout) ||
                    !worker::write_exact(stdout, pcm.data(),
                                         pcm.size() * sizeof(int16_t))) {
                    return 1;
                }
            } else if (command == worker::kCommandClose) {
                worker::write_status_ok(stdout);
                break;
            } else {
                worker::write_status_error(stdout, "unknown worker command");
                return 1;
            }
        }
        effect->dispatcher(effect, 12, 0, 0, nullptr, 0.0f);
        effect->dispatcher(effect, 1, 0, 0, nullptr, 0.0f);
        FreeLibrary(module);
        return 0;
    } catch (const std::exception& exc) {
        if (effect != nullptr) {
            effect->dispatcher(effect, 12, 0, 0, nullptr, 0.0f);
            effect->dispatcher(effect, 1, 0, 0, nullptr, 0.0f);
        }
        if (module != nullptr) FreeLibrary(module);
        worker::write_status_error(stdout, exc.what());
        return 1;
    }
}
#endif

int main(int argc, char** argv) {
#if defined(SXG_WORKER_ONLY) && defined(SXG_DIRECT_VST)
    return run_vst_worker(argc, argv);
#elif defined(SXG_DIRECT_VST)
    if (argc >= 2 && std::string(argv[1]) == "--worker") {
        return run_vst_worker(argc - 1, argv + 1);
    }
#endif
    Options opt;
    if (!parse_args(argc, argv, opt)) {
        return usage();
    }
    try {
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

        const bool live = opt.midi_path.empty();
        if (live && opt.offline) {
            std::cerr << "error: live mode requires realtime audio (drop --offline)\n";
            return 1;
        }

        if (opt.vst_path.empty()) {
            const char* candidates[] = {
                "S-YXG50.dll",
                "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG50/S-YXG50.dll",
            };
            for (const char* candidate : candidates) {
                if (file_exists(candidate)) {
                    opt.vst_path = candidate;
                    break;
                }
            }
        }
        if (opt.vst_path.empty() || !file_exists(opt.vst_path)) {
            std::cerr << "error: cannot find S-YXG50.dll (use --vst PATH)\n";
            return 1;
        }
        if (opt.wav_path.empty()) {
            if (live) {
                opt.wav_path = "sxg_vst_live.wav";
            } else {
                std::filesystem::path p(opt.midi_path);
                p.replace_extension(".vst.wav");
                opt.wav_path = p.string();
            }
        }

        sxg::SmfFile smf;
        std::vector<sxg::TimedEvent> times;
        int64_t total_frames = 0;
        int64_t live_limit_frames = -1;
        if (live) {
            if (opt.duration >= 0.0) {
                live_limit_frames = std::max<int64_t>(
                    1, static_cast<int64_t>(std::llround(opt.duration * opt.rate)));
            }
        } else {
            const auto smf_bytes = read_bytes(opt.midi_path);
            smf = sxg::parse_smf(smf_bytes);
            times = sxg::timing_map(smf);
            double last_seconds = 0.0;
            for (const auto& t : times) {
                last_seconds = std::max(last_seconds, t.seconds);
            }
            double total_seconds = last_seconds + std::max(0.0, opt.tail_seconds);
            if (opt.duration >= 0.0) {
                total_seconds = std::min(total_seconds, opt.duration);
            }
            total_frames = std::max<int64_t>(
                1, static_cast<int64_t>(std::llround(total_seconds * opt.rate)));
        }

#if defined(SXG_DIRECT_VST)
#ifndef _WIN32
        install_alignment_compat();
#endif
        HMODULE module = LoadLibraryA(opt.vst_path.c_str());
        if (module == nullptr) {
            std::cerr << "error: LoadLibrary failed (" << GetLastError()
                      << ") for " << opt.vst_path << "\n";
            return 1;
        }
        auto entry = reinterpret_cast<VstMain>(GetProcAddress(module, "main"));
        if (entry == nullptr) {
            std::cerr << "error: S-YXG50.dll has no exported main\n";
            FreeLibrary(module);
            return 1;
        }
        AEffect* effect = entry(host_callback);
        if (effect == nullptr || effect->magic != kEffectMagic ||
            effect->dispatcher == nullptr ||
            effect->processReplacing == nullptr) {
            std::cerr << "error: VST entry did not return a usable AEffect\n";
            FreeLibrary(module);
            return 1;
        }

        effect->dispatcher(effect, 0, 0, 0, nullptr, 0.0f);  // effOpen
        effect->dispatcher(effect, 10, 0, 0, nullptr,
                           static_cast<float>(opt.rate));    // effSetSampleRate
        effect->dispatcher(effect, 11, 0, opt.block_frames, nullptr,
                           0.0f);                              // effSetBlockSize
        effect->dispatcher(effect, 12, 0, 1, nullptr, 0.0f);   // effMainsChanged
        if (!apply_vst_polyphony(effect, module, opt.polyphony)) {
            std::cerr << "warning: could not apply VST polyphony override\n";
        }
        auto cleanup_backend = [&]() {
            effect->dispatcher(effect, 12, 0, 0, nullptr, 0.0f);
            effect->dispatcher(effect, 1, 0, 0, nullptr, 0.0f);
            FreeLibrary(module);
        };
#else
        std::vector<sxg::WorkerArg> worker_args = {
            {opt.vst_path, true},
            {std::to_string(opt.rate), false},
            {std::to_string(opt.block_frames), false},
            {std::to_string(opt.polyphony), false},
        };
        auto worker = std::make_unique<sxg::WorkerClient>(
            "sxg_vst_worker", worker_args);
        auto cleanup_backend = [&]() {
            if (worker) {
                worker->close();
                worker.reset();
            }
        };
#endif

        std::unique_ptr<sxg::AudioOutput> audio;
        if (!opt.offline) {
            std::string audio_error;
            audio = sxg::create_audio_output(opt.backend, opt.rate, audio_error);
            if (!audio) {
                std::cerr << "error: " << audio_error << "\n";
                cleanup_backend();
                return 1;
            }
        }

        std::unique_ptr<sxg::MidiInput> midi_input;
        if (live) {
            std::string midi_error;
            midi_input = sxg::open_midi_input(opt.midi_device, midi_error);
            if (!midi_input) {
                std::cerr << "error: " << midi_error << "\n";
                cleanup_backend();
                return 1;
            }
        }

        sxg::ConsoleKeyToggle keys;
        sxg::WavLogger logger;
        bool logging = false;
        bool logged_any = false;
        auto start_logging = [&]() -> bool {
            if (!logger.is_open()) {
                if (!logger.open(opt.wav_path, opt.rate)) {
                    std::cerr << "error: cannot open WAV " << opt.wav_path << "\n";
                    return false;
                }
            }
            logging = true;
            logged_any = true;
            if (!opt.quiet) {
                std::cout << "[W] logging on: " << opt.wav_path << "\n";
            }
            return true;
        };
        auto stop_logging = [&]() {
            logging = false;
            if (logger.is_open()) {
                logger.update_header();
            }
            if (!opt.quiet) {
                std::cout << "[W] logging off: " << opt.wav_path << "\n";
            }
        };
        if ((opt.start_logging || opt.offline) && !start_logging()) {
            cleanup_backend();
            return 1;
        }

        if (!opt.quiet) {
            if (live) {
                std::cout << "VST playback: MIDI in " << midi_input->backend_name()
                          << ", audio out " << (audio ? audio->name() : "offline")
                          << ", " << opt.rate << " Hz";
                if (live_limit_frames >= 0) {
                    std::cout << ", limit "
                              << live_limit_frames / static_cast<double>(opt.rate) << "s";
                }
                std::cout << "\n";
            } else {
                std::cout << "VST playback: " << opt.midi_path
                          << " (" << smf.events.size() << " events, "
                          << total_frames / static_cast<double>(opt.rate)
                          << "s, " << opt.rate << " Hz, "
                          << (audio ? audio->name() : "offline") << ")\n";
            }
            std::cout << "Press W to toggle WAV logging, Q/Esc to stop.\n";
        }

        const int block = opt.block_frames;
        std::vector<float> left(static_cast<size_t>(block));
        std::vector<float> right(static_cast<size_t>(block));
        std::vector<float> in_left(static_cast<size_t>(block), 0.0f);
        std::vector<float> in_right(static_cast<size_t>(block), 0.0f);
        std::vector<int16_t> pcm;
        std::vector<sxg::MidiInMessage> live_messages;
        std::vector<PendingEvent> pending;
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
                for (const auto& msg : live_messages) {
                    if (msg.bytes.empty()) {
                        continue;
                    }
                    if (msg.bytes[0] == 0xF0 || msg.bytes[0] == 0xF7) {
                        pending.push_back({0, true, msg.bytes});
                    } else if (msg.bytes[0] < 0xF0) {
                        pending.push_back({0, false, msg.bytes});
                    }
                }
            }

            if (audio && !audio->ready()) {
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
                continue;
            }

            int n = block;
            if (!live) {
                const int64_t remaining = total_frames - rendered;
                n = static_cast<int>(std::max<int64_t>(
                    1, std::min<int64_t>(block, remaining)));
                const double block_start = static_cast<double>(rendered) / opt.rate;
                const double block_end = static_cast<double>(rendered + n) / opt.rate;
                pending.clear();
                while (event_index < smf.events.size() &&
                       event_index < times.size() &&
                       times[event_index].seconds < block_end) {
                    const auto& ev = smf.events[event_index];
                    const double t = times[event_index].seconds;
                    const int delta = opt.quantize
                        ? 0
                        : static_cast<int>(std::clamp(
                              (t - block_start) * opt.rate, 0.0,
                              static_cast<double>(n - 1)));
                    if (ev.kind == sxg::SmfEventKind::Midi && !ev.data.empty() &&
                        ev.data[0] < 0xF0) {
                        pending.push_back({delta, false, ev.data});
                    } else if (ev.kind == sxg::SmfEventKind::SysEx &&
                               !ev.data.empty()) {
                        pending.push_back({delta, true, ev.data});
                    }
                    ++event_index;
                }
            } else if (live_limit_frames >= 0 && rendered + n > live_limit_frames) {
                n = static_cast<int>(std::max<int64_t>(
                    1, live_limit_frames - rendered));
            }

#if defined(SXG_DIRECT_VST)
            render_vst_block(effect, pending, n, left, right, in_left, in_right, pcm);
#else
            for (const auto& ev : pending) {
                worker->send_event(ev.data, ev.delta);
            }
            pcm.resize(static_cast<size_t>(n) * 2);
            worker->render(n, pcm.data());
#endif
            if (audio) {
                while (!audio->submit(pcm.data(), n)) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                }
            }
            if (logging) {
                logger.write(pcm.data(), n);
            }
            if (live) {
                pending.clear();
            }
            rendered += n;
        }

        if (audio) {
            audio->drain();
        }
        if (logger.is_open()) {
            logger.close();
        }
        cleanup_backend();
        if (!opt.quiet) {
            std::cout << (quit_requested ? "\nstopped" : "\ndone")
                      << " at " << rendered / static_cast<double>(opt.rate) << "s\n";
            if (logged_any) {
                std::cout << "WAV: " << opt.wav_path << "\n";
            }
            if (!live) {
                std::cout << "VST render: " << opt.midi_path << " ("
                          << smf.events.size() << " events, "
                          << total_frames / static_cast<double>(opt.rate)
                          << "s, " << opt.rate << " Hz, block " << opt.block_frames
                          << (opt.quantize ? ", quantized" : "") << ") -> "
                          << opt.wav_path << "\n";
            }
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << "\n";
        return 1;
    }
}
