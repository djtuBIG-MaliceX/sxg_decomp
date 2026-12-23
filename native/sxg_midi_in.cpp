#include "sxg_midi_in.hpp"

#include <array>
#include <atomic>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#elif defined(__APPLE__)
#include <CoreFoundation/CoreFoundation.h>
#include <CoreMIDI/MIDIServices.h>
#elif defined(SXG_HAVE_ALSA)
#include <alsa/asoundlib.h>
#endif

namespace sxg {
namespace {

size_t short_message_length(uint8_t status) {
    const uint8_t hi = static_cast<uint8_t>(status & 0xF0u);
    if (hi == 0xC0 || hi == 0xD0) {
        return 2;
    }
    if (hi >= 0x80 && hi <= 0xE0) {
        return 3;
    }
    if (status == 0xF1 || status == 0xF3) return 2;
    if (status == 0xF2) return 3;
    if (status == 0xF6 || status == 0xF8 || status == 0xFA ||
        status == 0xFB || status == 0xFC || status == 0xFE || status == 0xFF) {
        return 1;
    }
    return 0;
}

void append_packet(std::vector<MidiInMessage>& out, const uint8_t* data,
                   size_t length) {
    size_t pos = 0;
    while (pos < length) {
        const uint8_t status = data[pos];
        if (status < 0x80u) {
            ++pos;
            continue;
        }
        size_t n = short_message_length(status);
        if (status == 0xF0 || status == 0xF7) {
            n = 1;
            while (pos + n < length) {
                if (data[pos + n] == 0xF7u) {
                    ++n;
                    break;
                }
                ++n;
            }
        }
        if (n == 0 || pos + n > length) {
            break;
        }
        MidiInMessage msg;
        msg.bytes.assign(data + pos, data + pos + n);
        out.push_back(std::move(msg));
        pos += n;
    }
}

#ifdef _WIN32

class WinMidiInput final : public MidiInput {
public:
    ~WinMidiInput() override {
        if (handle_ != nullptr) {
            closing_.store(true);
            midiInStop(handle_);
            midiInReset(handle_);
            for (auto& b : long_buffers_) {
                if (b.prepared) {
                    midiInUnprepareHeader(handle_, &b.hdr, sizeof(MIDIHDR));
                    b.prepared = false;
                }
            }
            midiInClose(handle_);
            handle_ = nullptr;
        }
    }

    bool open(UINT index, std::string& error) {
        const MMRESULT rc = midiInOpen(
            &handle_, index,
            reinterpret_cast<DWORD_PTR>(&WinMidiInput::callback),
            reinterpret_cast<DWORD_PTR>(this), CALLBACK_FUNCTION);
        if (rc != MMSYSERR_NOERROR) {
            error = "midiInOpen failed (code " + std::to_string(rc) + ")";
            handle_ = nullptr;
            return false;
        }
        for (auto& b : long_buffers_) {
            b.data.assign(kLongBufferBytes, 0);
            b.hdr = MIDIHDR{};
            b.hdr.lpData = reinterpret_cast<LPSTR>(b.data.data());
            b.hdr.dwBufferLength = static_cast<DWORD>(b.data.size());
            const MMRESULT prep = midiInPrepareHeader(handle_, &b.hdr, sizeof(MIDIHDR));
            if (prep != MMSYSERR_NOERROR) {
                error = "midiInPrepareHeader failed (code " + std::to_string(prep) + ")";
                close();
                return false;
            }
            b.prepared = true;
            const MMRESULT add = midiInAddBuffer(handle_, &b.hdr, sizeof(MIDIHDR));
            if (add != MMSYSERR_NOERROR) {
                error = "midiInAddBuffer failed (code " + std::to_string(add) + ")";
                close();
                return false;
            }
        }
        const MMRESULT start = midiInStart(handle_);
        if (start != MMSYSERR_NOERROR) {
            error = "midiInStart failed (code " + std::to_string(start) + ")";
            close();
            return false;
        }
        return true;
    }

    void poll(std::vector<MidiInMessage>& out) override {
        std::lock_guard<std::mutex> lock(mutex_);
        for (auto& msg : queue_) {
            out.push_back(std::move(msg));
        }
        queue_.clear();
    }

    const char* backend_name() const override { return "winmm"; }

private:
    static constexpr size_t kLongBufferCount = 4;
    static constexpr size_t kLongBufferBytes = 4096;

    struct LongBuffer {
        MIDIHDR hdr{};
        std::vector<uint8_t> data;
        bool prepared = false;
    };

    void close() {
        if (handle_ == nullptr) return;
        closing_.store(true);
        midiInStop(handle_);
        midiInReset(handle_);
        for (auto& b : long_buffers_) {
            if (b.prepared) {
                midiInUnprepareHeader(handle_, &b.hdr, sizeof(MIDIHDR));
                b.prepared = false;
            }
        }
        midiInClose(handle_);
        handle_ = nullptr;
    }

    static void CALLBACK callback(HMIDIIN, UINT msg, DWORD_PTR instance,
                                  DWORD_PTR param1, DWORD_PTR) {
        auto* self = reinterpret_cast<WinMidiInput*>(instance);
        if (self == nullptr) {
            return;
        }
        if (msg == MIM_LONGDATA || msg == MIM_LONGERROR) {
            auto* hdr = reinterpret_cast<MIDIHDR*>(param1);
            if (hdr == nullptr) {
                return;
            }
            const size_t n = static_cast<size_t>(hdr->dwBytesRecorded);
            if (msg == MIM_LONGDATA && n > 0 && hdr->lpData != nullptr) {
                MidiInMessage m;
                m.bytes.assign(reinterpret_cast<const uint8_t*>(hdr->lpData),
                               reinterpret_cast<const uint8_t*>(hdr->lpData) + n);
                std::lock_guard<std::mutex> lock(self->mutex_);
                self->queue_.push_back(std::move(m));
            }
            if (!self->closing_.load() && hdr->lpData != nullptr) {
                hdr->dwBytesRecorded = 0;
                hdr->dwFlags &= ~MHDR_DONE;
                midiInAddBuffer(self->handle_, hdr, sizeof(MIDIHDR));
            }
            return;
        }
        if (msg != MIM_DATA) {
            return;
        }
        const uint8_t status = static_cast<uint8_t>(param1 & 0xFFu);
        const size_t n = short_message_length(status);
        if (n == 0) {
            return;
        }
        MidiInMessage m;
        m.bytes.resize(n);
        for (size_t i = 0; i < n; ++i) {
            m.bytes[i] = static_cast<uint8_t>((param1 >> (8 * i)) & 0xFFu);
        }
        std::lock_guard<std::mutex> lock(self->mutex_);
        self->queue_.push_back(std::move(m));
    }

    HMIDIIN handle_ = nullptr;
    std::atomic<bool> closing_{false};
    std::mutex mutex_;
    std::vector<MidiInMessage> queue_;
    std::array<LongBuffer, kLongBufferCount> long_buffers_{};
};

#elif defined(__APPLE__)

class CoreMidiInput final : public MidiInput {
public:
    ~CoreMidiInput() override {
        if (port_ != 0 && source_ != 0) {
            MIDIPortDisconnectSource(port_, source_);
        }
        if (port_ != 0) {
            MIDIPortDispose(port_);
        }
        if (client_ != 0) {
            MIDIClientDispose(client_);
        }
    }

    bool open(int index, std::string& error) {
        const ItemCount count = MIDIGetNumberOfSources();
        if (index < 0 || static_cast<ItemCount>(index) >= count) {
            error = "MIDI input source index out of range";
            return false;
        }
        source_ = MIDIGetSource(static_cast<ItemCount>(index));
        OSStatus st = MIDIClientCreate(CFSTR("sxg_native_play"), nullptr,
                                       nullptr, &client_);
        if (st != noErr) {
            error = "MIDIClientCreate failed (" + std::to_string(static_cast<int>(st)) + ")";
            return false;
        }
        st = MIDIInputPortCreate(client_, CFSTR("sxg_native_play_in"),
                                 &CoreMidiInput::read_proc, this, &port_);
        if (st != noErr) {
            error = "MIDIInputPortCreate failed (" + std::to_string(static_cast<int>(st)) + ")";
            return false;
        }
        st = MIDIPortConnectSource(port_, source_, nullptr);
        if (st != noErr) {
            error = "MIDIPortConnectSource failed (" + std::to_string(static_cast<int>(st)) + ")";
            return false;
        }
        return true;
    }

    void poll(std::vector<MidiInMessage>& out) override {
        std::lock_guard<std::mutex> lock(mutex_);
        for (auto& msg : queue_) {
            out.push_back(std::move(msg));
        }
        queue_.clear();
    }

    const char* backend_name() const override { return "coremidi"; }

private:
    static void read_proc(const MIDIPacketList* list, void* ref,
                          void*) {
        auto* self = static_cast<CoreMidiInput*>(ref);
        if (self == nullptr || list == nullptr) {
            return;
        }
        std::vector<MidiInMessage> parsed;
        const MIDIPacket* packet = &list->packet[0];
        for (UInt32 i = 0; i < list->numPackets; ++i) {
            append_packet(parsed, packet->data, packet->length);
            packet = MIDIPacketNext(packet);
        }
        if (!parsed.empty()) {
            std::lock_guard<std::mutex> lock(self->mutex_);
            for (auto& msg : parsed) {
                self->queue_.push_back(std::move(msg));
            }
        }
    }

    MIDIClientRef client_ = 0;
    MIDIPortRef port_ = 0;
    MIDIEndpointRef source_ = 0;
    std::mutex mutex_;
    std::vector<MidiInMessage> queue_;
};

#elif defined(SXG_HAVE_ALSA)

struct AlsaPort {
    int client = 0;
    int port = 0;
    std::string name;
};

std::vector<AlsaPort> enumerate_alsa_ports() {
    std::vector<AlsaPort> result;
    snd_seq_t* seq = nullptr;
    if (snd_seq_open(&seq, "default", SND_SEQ_OPEN_DUPLEX, 0) < 0) {
        return result;
    }
    snd_seq_set_client_name(seq, "sxg_native_play");
    snd_seq_client_info_t* cinfo = nullptr;
    snd_seq_client_info_alloca(&cinfo);
    snd_seq_client_info_set_client(cinfo, -1);
    while (snd_seq_query_next_client(seq, cinfo) >= 0) {
        const int client = snd_seq_client_info_get_client(cinfo);
        const char* cname = snd_seq_client_info_get_name(cinfo);
        snd_seq_port_info_t* pinfo = nullptr;
        snd_seq_port_info_alloca(&pinfo);
        snd_seq_port_info_set_client(pinfo, client);
        snd_seq_port_info_set_port(pinfo, -1);
        while (snd_seq_query_next_port(seq, pinfo) >= 0) {
            const unsigned caps = snd_seq_port_info_get_capability(pinfo);
            if ((caps & SND_SEQ_PORT_CAP_READ) == 0 ||
                (caps & SND_SEQ_PORT_CAP_SUBS_READ) == 0) {
                continue;
            }
            const char* pname = snd_seq_port_info_get_name(pinfo);
            AlsaPort p;
            p.client = client;
            p.port = snd_seq_port_info_get_port(pinfo);
            p.name = std::string(cname != nullptr ? cname : "client") + ":" +
                     (pname != nullptr ? pname : "port");
            result.push_back(std::move(p));
        }
    }
    snd_seq_close(seq);
    return result;
}

class AlsaMidiInput final : public MidiInput {
public:
    ~AlsaMidiInput() override {
        if (seq_ != nullptr) {
            snd_seq_close(seq_);
        }
    }

    bool open(int index, std::string& error) {
        const auto ports = enumerate_alsa_ports();
        if (index < 0) {
            index = 0;
        }
        if (index >= static_cast<int>(ports.size())) {
            error = "MIDI input port index out of range";
            return false;
        }
        int rc = snd_seq_open(&seq_, "default", SND_SEQ_OPEN_INPUT, 0);
        if (rc < 0) {
            error = std::string("snd_seq_open failed: ") + snd_strerror(rc);
            seq_ = nullptr;
            return false;
        }
        snd_seq_set_client_name(seq_, "sxg_native_play");
        port_ = snd_seq_create_simple_port(
            seq_, "input",
            SND_SEQ_PORT_CAP_WRITE | SND_SEQ_PORT_CAP_SUBS_WRITE,
            SND_SEQ_PORT_TYPE_MIDI_GENERIC | SND_SEQ_PORT_TYPE_APPLICATION);
        if (port_ < 0) {
            error = "snd_seq_create_simple_port failed";
            snd_seq_close(seq_);
            seq_ = nullptr;
            return false;
        }
        snd_seq_nonblock(seq_, 1);
        rc = snd_seq_connect_from(seq_, port_, ports[index].client,
                                  ports[index].port);
        if (rc < 0) {
            error = std::string("snd_seq_connect_from failed: ") + snd_strerror(rc);
            return false;
        }
        return true;
    }

    void poll(std::vector<MidiInMessage>& out) override {
        snd_seq_event_t* ev = nullptr;
        while (snd_seq_event_input(seq_, &ev) > 0 && ev != nullptr) {
            MidiInMessage msg;
            const uint8_t ch = static_cast<uint8_t>(ev->data.control.channel & 0x0Fu);
            switch (ev->type) {
                case SND_SEQ_EVENT_NOTEON:
                    msg.bytes = {static_cast<uint8_t>(0x90u | ch),
                                 ev->data.note.note, ev->data.note.velocity};
                    break;
                case SND_SEQ_EVENT_NOTEOFF:
                    msg.bytes = {static_cast<uint8_t>(0x80u | ch),
                                 ev->data.note.note, ev->data.note.velocity};
                    break;
                case SND_SEQ_EVENT_CONTROLLER:
                    msg.bytes = {static_cast<uint8_t>(0xB0u | ch),
                                 static_cast<uint8_t>(ev->data.control.param),
                                 static_cast<uint8_t>(ev->data.control.value)};
                    break;
                case SND_SEQ_EVENT_PGMCHANGE:
                    msg.bytes = {static_cast<uint8_t>(0xC0u | ch),
                                 static_cast<uint8_t>(ev->data.control.value)};
                    break;
                case SND_SEQ_EVENT_PITCHBEND: {
                    int value = ev->data.control.value + 8192;
                    value = value < 0 ? 0 : (value > 16383 ? 16383 : value);
                    msg.bytes = {static_cast<uint8_t>(0xE0u | ch),
                                 static_cast<uint8_t>(value & 0x7F),
                                 static_cast<uint8_t>((value >> 7) & 0x7F)};
                    break;
                }
                case SND_SEQ_EVENT_SYSEX:
                    if (ev->data.ext.ptr != nullptr && ev->data.ext.len > 0) {
                        const auto* p = static_cast<const uint8_t*>(ev->data.ext.ptr);
                        msg.bytes.assign(p, p + ev->data.ext.len);
                    }
                    break;
                default:
                    continue;
            }
            if (!msg.bytes.empty()) {
                out.push_back(std::move(msg));
            }
        }
    }

    const char* backend_name() const override { return "alsa"; }

private:
    snd_seq_t* seq_ = nullptr;
    int port_ = -1;
};

#else

class NoMidiInput final : public MidiInput {
public:
    void poll(std::vector<MidiInMessage>&) override {}
    const char* backend_name() const override { return "unavailable"; }
};

#endif

}  // namespace

std::vector<MidiDeviceInfo> list_midi_inputs(std::string* error) {
    std::vector<MidiDeviceInfo> result;
#ifdef _WIN32
    const UINT count = midiInGetNumDevs();
    for (UINT i = 0; i < count; ++i) {
        MIDIINCAPSA caps{};
        std::string name = "MIDI IN " + std::to_string(i);
        if (midiInGetDevCapsA(i, &caps, sizeof(caps)) == MMSYSERR_NOERROR) {
            name = caps.szPname;
        }
        result.push_back({static_cast<int>(i), name});
    }
#elif defined(__APPLE__)
    const ItemCount count = MIDIGetNumberOfSources();
    for (ItemCount i = 0; i < count; ++i) {
        const MIDIEndpointRef src = MIDIGetSource(i);
        std::string name = "MIDI source " + std::to_string(i);
        CFStringRef cf_name = nullptr;
        if (MIDIObjectGetStringProperty(src, kMIDIPropertyDisplayName, &cf_name) == noErr &&
            cf_name != nullptr) {
            char buf[256] = {};
            if (CFStringGetCString(cf_name, buf, sizeof(buf), kCFStringEncodingUTF8)) {
                name = buf;
            }
            CFRelease(cf_name);
        }
        result.push_back({static_cast<int>(i), name});
    }
#elif defined(SXG_HAVE_ALSA)
    const auto ports = enumerate_alsa_ports();
    for (size_t i = 0; i < ports.size(); ++i) {
        result.push_back({static_cast<int>(i), ports[i].name});
    }
#else
    if (error != nullptr) {
        *error = "MIDI input is not supported on this platform";
    }
#endif
    return result;
}

std::unique_ptr<MidiInput> open_midi_input(int device_index,
                                           std::string& error) {
#ifdef _WIN32
    const UINT count = midiInGetNumDevs();
    if (count == 0) {
        error = "no MIDI input devices found";
        return nullptr;
    }
    if (device_index < 0) {
        device_index = 0;
    }
    if (static_cast<UINT>(device_index) >= count) {
        error = "MIDI input device index out of range";
        return nullptr;
    }
    auto input = std::make_unique<WinMidiInput>();
    if (!input->open(static_cast<UINT>(device_index), error)) {
        return nullptr;
    }
    return input;
#elif defined(__APPLE__)
    if (MIDIGetNumberOfSources() == 0) {
        error = "no MIDI input sources found";
        return nullptr;
    }
    auto input = std::make_unique<CoreMidiInput>();
    if (!input->open(device_index < 0 ? 0 : device_index, error)) {
        return nullptr;
    }
    return input;
#elif defined(SXG_HAVE_ALSA)
    auto input = std::make_unique<AlsaMidiInput>();
    if (!input->open(device_index, error)) {
        return nullptr;
    }
    return input;
#else
    (void)device_index;
    error = "MIDI input is not supported on this platform";
    return nullptr;
#endif
}

}  // namespace sxg
