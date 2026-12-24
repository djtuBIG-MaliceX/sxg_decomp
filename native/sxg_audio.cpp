#include "sxg_audio.hpp"

#include <algorithm>
#include <array>
#include <deque>
#include <cctype>
#include <chrono>
#include <cstring>
#include <cstdlib>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#elif defined(__APPLE__)
#include <AudioToolbox/AudioToolbox.h>
#include <CoreAudio/CoreAudio.h>
#include <CoreFoundation/CoreFoundation.h>
#elif defined(SXG_HAVE_ALSA)
#include <alsa/asoundlib.h>
#endif

namespace sxg {
namespace {

bool is_null_audio_name(const std::string& name) {
    std::string lower;
    lower.reserve(name.size());
    for (unsigned char ch : name) {
        lower.push_back(static_cast<char>(std::tolower(ch)));
    }
    return lower == "null" || lower.find("null output") != std::string::npos ||
           lower.find("(null)") != std::string::npos;
}

#ifdef __APPLE__
#if defined(__MAC_OS_X_VERSION_MAX_ALLOWED) && __MAC_OS_X_VERSION_MAX_ALLOWED >= 120000
constexpr AudioObjectPropertyElement kSxgGlobalElement = kAudioObjectPropertyElementMain;
#else
constexpr AudioObjectPropertyElement kSxgGlobalElement = kAudioObjectPropertyElementMaster;
#endif
std::string cf_string_to_utf8(CFStringRef text) {
    if (text == nullptr) return {};
    const CFIndex length = CFStringGetLength(text);
    const CFIndex maxBytes = CFStringGetMaximumSizeForEncoding(length, kCFStringEncodingUTF8) + 1;
    std::string out(static_cast<size_t>(std::max<CFIndex>(maxBytes, 1)), '\0');
    if (CFStringGetCString(text, out.data(), maxBytes, kCFStringEncodingUTF8)) {
        out.resize(std::strlen(out.c_str()));
    } else {
        out.clear();
    }
    return out;
}
CFStringRef mac_device_uid(AudioDeviceID device) {
    CFStringRef uid = nullptr;
    AudioObjectPropertyAddress address{
        kAudioDevicePropertyDeviceUID,
        kAudioObjectPropertyScopeGlobal,
        kSxgGlobalElement};
    UInt32 size = sizeof(uid);
    if (AudioObjectGetPropertyData(device, &address, 0, nullptr, &size, &uid) != noErr) {
        return nullptr;
    }
    return uid;
}
bool mac_output_channels(AudioDeviceID device, UInt32& channels) {
    AudioObjectPropertyAddress address{
        kAudioDevicePropertyStreamConfiguration,
        kAudioDevicePropertyScopeOutput,
        kSxgGlobalElement};
    UInt32 size = 0;
    if (AudioObjectGetPropertyDataSize(device, &address, 0, nullptr, &size) != noErr || size == 0) {
        return false;
    }
    std::vector<uint8_t> storage(size);
    auto* list = reinterpret_cast<AudioBufferList*>(storage.data());
    if (AudioObjectGetPropertyData(device, &address, 0, nullptr, &size, list) != noErr) {
        return false;
    }
    channels = 0;
    for (UInt32 i = 0; i < list->mNumberBuffers; ++i) {
        channels += list->mBuffers[i].mNumberChannels;
    }
    return true;
}
#endif

class NullAudio final : public AudioOutput {
public:
    explicit NullAudio(int rate) : rate_((std::max)(1, rate)), start_(Clock::now()) {}

    bool ready() override {
        const uint64_t played = played_frames();
        return submitted_ < played + static_cast<uint64_t>(rate_ / 5);
    }

    bool submit(const int16_t*, int frames) override {
        if (frames <= 0) {
            return true;
        }
        submitted_ += static_cast<uint64_t>(frames);
        return true;
    }

    void drain() override {
        while (played_frames() < submitted_) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }

    const char* name() const override { return "null"; }

private:
    using Clock = std::chrono::steady_clock;

    uint64_t played_frames() const {
        const auto elapsed = std::chrono::duration<double>(Clock::now() - start_).count();
        return static_cast<uint64_t>(elapsed * static_cast<double>(rate_));
    }

    int rate_ = 44100;
    Clock::time_point start_;
    uint64_t submitted_ = 0;
};

#ifdef _WIN32
class WaveOutAudio final : public AudioOutput {
public:
    explicit WaveOutAudio(int rate, UINT device_id = WAVE_MAPPER)
        : rate_(rate), device_id_(device_id) {}

    ~WaveOutAudio() override { close(); }

    bool open(std::string& error) {
        WAVEFORMATEX fmt{};
        fmt.wFormatTag = WAVE_FORMAT_PCM;
        fmt.nChannels = 2;
        fmt.nSamplesPerSec = static_cast<DWORD>(rate_);
        fmt.wBitsPerSample = 16;
        fmt.nBlockAlign = static_cast<WORD>(fmt.nChannels * fmt.wBitsPerSample / 8);
        fmt.nAvgBytesPerSec = fmt.nSamplesPerSec * fmt.nBlockAlign;
        event_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        const DWORD_PTR callback = event_ != nullptr
            ? reinterpret_cast<DWORD_PTR>(event_) : 0;
        const DWORD flags = event_ != nullptr ? CALLBACK_EVENT : CALLBACK_NULL;
        const MMRESULT rc = waveOutOpen(&handle_, device_id_, &fmt, callback, 0, flags);
        if (rc != MMSYSERR_NOERROR) {
            error = "waveOutOpen failed (code " + std::to_string(rc) + ")";
            handle_ = nullptr;
            if (event_ != nullptr) { CloseHandle(event_); event_ = nullptr; }
            return false;
        }
        timeBeginPeriod(1);
        waveOutPause(handle_);
        for (auto& b : buffers_) {
            b.samples.assign(static_cast<size_t>(kChunkFrames) * 2, 0);
            b.hdr = WAVEHDR{};
            b.hdr.lpData = reinterpret_cast<LPSTR>(b.samples.data());
            b.hdr.dwBufferLength =
                static_cast<DWORD>(static_cast<size_t>(kChunkFrames) * 2 *
                                   sizeof(int16_t));
            const MMRESULT prep = waveOutPrepareHeader(handle_, &b.hdr, sizeof(WAVEHDR));
            if (prep != MMSYSERR_NOERROR) {
                error = "waveOutPrepareHeader failed (code " + std::to_string(prep) + ")";
                waveOutClose(handle_);
                handle_ = nullptr;
                if (event_ != nullptr) { CloseHandle(event_); event_ = nullptr; }
                timeEndPeriod(1);
                return false;
            }
            b.prepared = true;
            b.queued = false;
        }
        {
            std::lock_guard<std::mutex> lock(mutex_);
            ring_.clear();
            started_ = false;
            draining_ = false;
            running_ = true;
        }
        worker_ = std::thread([this] { worker_loop(); });
        return true;
    }

    bool ready() override {
        std::lock_guard<std::mutex> lock(mutex_);
        return buffered_frames_locked() < target_frames();
    }

    bool submit(const int16_t* pcm, int frames) override {
        if (frames <= 0) return true;
        std::lock_guard<std::mutex> lock(mutex_);
        const size_t incoming = static_cast<size_t>(frames) * 2;
        const size_t base_limit =
            (target_frames() + static_cast<size_t>(kChunkFrames)) * 2;
        const size_t limit = base_limit > incoming ? base_limit : incoming;
        if (ring_.size() + incoming > limit) {
            return false;
        }
        ring_.insert(ring_.end(), pcm, pcm + incoming);
        return true;
    }

    void drain() override {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            draining_ = true;
        }
        for (;;) {
            {
                std::lock_guard<std::mutex> lock(mutex_);
                worker_step_locked();
                bool any = !ring_.empty();
                for (const auto& b : buffers_) {
                    if (b.queued && (b.hdr.dwFlags & WHDR_DONE) == 0) {
                        any = true;
                    }
                }
                if (!any) {
                    draining_ = false;
                    break;
                }
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }

    const char* name() const override { return "waveout"; }

private:
    struct Buffer {
        std::vector<int16_t> samples;
        WAVEHDR hdr{};
        bool prepared = false;
        bool queued = false;
    };

    static constexpr int kChunkFrames = 256;
    static constexpr int kBufferCount = 12;
    static constexpr int kPrefillBuffers = 2;

    int target_frames() const {
        const int scaled = rate_ / 16;  // about 62 ms at 44.1 kHz
        return scaled < 2048 ? 2048 : scaled;
    }

    size_t buffered_frames_locked() const {
        size_t frames = ring_.size() / 2;
        for (const auto& b : buffers_) {
            if (b.queued && (b.hdr.dwFlags & WHDR_DONE) == 0) {
                frames += kChunkFrames;
            }
        }
        return frames;
    }

    int free_buffer_locked() {
        for (int i = 0; i < kBufferCount; ++i) {
            Buffer& b = buffers_[static_cast<size_t>(i)];
            if (!b.queued) return i;
            if ((b.hdr.dwFlags & WHDR_DONE) != 0) {
                b.queued = false;
                return i;
            }
        }
        return -1;
    }

    int queued_buffers_locked() const {
        int count = 0;
        for (const auto& b : buffers_) {
            if (b.queued && (b.hdr.dwFlags & WHDR_DONE) == 0) ++count;
        }
        return count;
    }

    void worker_step_locked() {
        for (int pass = 0; pass < kBufferCount; ++pass) {
            const int index = free_buffer_locked();
            if (index < 0) break;
            if (ring_.size() < static_cast<size_t>(kChunkFrames) * 2 && !draining_) {
                break;
            }
            if (ring_.empty()) break;
            Buffer& b = buffers_[static_cast<size_t>(index)];
            const size_t available = ring_.size();
            const size_t samples = (std::min)(available,
                static_cast<size_t>(kChunkFrames) * 2);
            for (size_t i = 0; i < samples; ++i) {
                b.samples[i] = ring_[i];
            }
            if (samples < b.samples.size()) {
                std::fill(b.samples.begin() + static_cast<std::ptrdiff_t>(samples),
                          b.samples.end(), 0);
            }
            b.hdr.dwFlags &= ~(WHDR_DONE | WHDR_INQUEUE);
            const MMRESULT rc = waveOutWrite(handle_, &b.hdr, sizeof(WAVEHDR));
            if (rc != MMSYSERR_NOERROR) {
                break;
            }
            ring_.erase(ring_.begin(),
                        ring_.begin() + static_cast<std::ptrdiff_t>(samples));
            b.queued = true;
        }
        if (!started_) {
            const int queued = queued_buffers_locked();
            if (queued >= kPrefillBuffers || (draining_ && queued > 0)) {
                if (waveOutRestart(handle_) == MMSYSERR_NOERROR) {
                    started_ = true;
                }
            }
        }
    }

    void worker_loop() {
        for (;;) {
            {
                std::lock_guard<std::mutex> lock(mutex_);
                if (!running_) break;
                worker_step_locked();
            }
            if (event_ != nullptr) {
                WaitForSingleObject(event_, 1);
            } else {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        }
    }

    void close() {
        if (handle_ == nullptr) return;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            running_ = false;
        }
        if (worker_.joinable()) {
            worker_.join();
        }
        waveOutReset(handle_);
        for (auto& b : buffers_) {
            if (b.prepared) {
                for (int i = 0; i < 50 && (b.hdr.dwFlags & WHDR_DONE) == 0 && b.queued; ++i) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                }
                waveOutUnprepareHeader(handle_, &b.hdr, sizeof(WAVEHDR));
                b.prepared = false;
                b.queued = false;
            }
        }
        waveOutClose(handle_);
        handle_ = nullptr;
        if (event_ != nullptr) { CloseHandle(event_); event_ = nullptr; }
        timeEndPeriod(1);
    }

    int rate_ = 44100;
    UINT device_id_ = WAVE_MAPPER;
    HWAVEOUT handle_ = nullptr;
    HANDLE event_ = nullptr;
    std::thread worker_;
    std::mutex mutex_;
    std::deque<int16_t> ring_;
    bool started_ = false;
    bool draining_ = false;
    bool running_ = false;
    std::array<Buffer, kBufferCount> buffers_{};
};
#elif defined(__APPLE__)
class AudioQueueAudio final : public AudioOutput {
public:
    explicit AudioQueueAudio(int rate, AudioDeviceID device_id = 0)
        : rate_(rate), device_id_(device_id) {}
    ~AudioQueueAudio() override { close(); }

    bool open(std::string& error) {
        AudioStreamBasicDescription fmt{};
        fmt.mSampleRate = static_cast<Float64>(rate_);
        fmt.mFormatID = kAudioFormatLinearPCM;
        fmt.mFormatFlags = kAudioFormatFlagIsSignedInteger | kAudioFormatFlagIsPacked;
        fmt.mBitsPerChannel = 16;
        fmt.mChannelsPerFrame = 2;
        fmt.mBytesPerFrame = 4;
        fmt.mFramesPerPacket = 1;
        fmt.mBytesPerPacket = 4;
        const OSStatus st = AudioQueueNewOutput(
            &fmt, &AudioQueueAudio::callback, this, nullptr, nullptr, 0, &queue_);
        if (st != noErr) {
            error = "AudioQueueNewOutput failed (" + std::to_string(static_cast<int>(st)) + ")";
            queue_ = nullptr;
            return false;
        }
        if (device_id_ != 0) {
            CFStringRef uid = mac_device_uid(device_id_);
            if (uid == nullptr) {
                error = "AudioQueue output device has no UID";
                close();
                return false;
            }
            const OSStatus set = AudioQueueSetProperty(
                queue_, kAudioQueueProperty_CurrentDevice, &uid, sizeof(uid));
            CFRelease(uid);
            if (set != noErr) {
                error = "AudioQueueSetProperty(CurrentDevice) failed (" +
                        std::to_string(static_cast<int>(set)) + ")";
                close();
                return false;
            }
        }
        for (auto& b : buffers_) {
            if (AudioQueueAllocateBuffer(queue_, kChunkFrames * 4, &b.buffer) != noErr) {
                error = "AudioQueueAllocateBuffer failed";
                close();
                return false;
            }
            b.queued = false;
        }
        return true;
    }

    bool ready() override {
        std::lock_guard<std::mutex> lock(mutex_);
        for (const auto& b : buffers_) {
            if (!b.queued) {
                return true;
            }
        }
        return false;
    }

    bool submit(const int16_t* pcm, int frames) override {
        if (frames <= 0) {
            return true;
        }
        if (frames > kChunkFrames) {
            return false;
        }
        AudioQueueBufferRef buffer = nullptr;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            for (auto& b : buffers_) {
                if (!b.queued) {
                    b.queued = true;
                    buffer = b.buffer;
                    break;
                }
            }
        }
        if (buffer == nullptr) {
            return false;
        }
        std::memcpy(buffer->mAudioData, pcm,
                    static_cast<size_t>(frames) * 2 * sizeof(int16_t));
        buffer->mAudioDataByteSize = static_cast<UInt32>(frames * 4);
        if (AudioQueueEnqueueBuffer(queue_, buffer, 0, nullptr) != noErr) {
            std::lock_guard<std::mutex> lock(mutex_);
            for (auto& b : buffers_) {
                if (b.buffer == buffer) {
                    b.queued = false;
                    break;
                }
            }
            return false;
        }
        if (!running_) {
            if (AudioQueueStart(queue_, nullptr) == noErr) {
                running_ = true;
            }
        }
        return true;
    }

    void drain() override {
        for (;;) {
            bool any = false;
            {
                std::lock_guard<std::mutex> lock(mutex_);
                for (const auto& b : buffers_) {
                    any = any || b.queued;
                }
            }
            if (!any) {
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        if (queue_ != nullptr && running_) {
            AudioQueueStop(queue_, true);
            running_ = false;
        }
    }

    const char* name() const override { return "audioqueue"; }

private:
    struct Buffer {
        AudioQueueBufferRef buffer = nullptr;
        bool queued = false;
    };

    static constexpr int kChunkFrames = 1024;

    static void callback(void* user, AudioQueueRef, AudioQueueBufferRef buffer) {
        auto* self = static_cast<AudioQueueAudio*>(user);
        std::lock_guard<std::mutex> lock(self->mutex_);
        for (auto& b : self->buffers_) {
            if (b.buffer == buffer) {
                b.queued = false;
                break;
            }
        }
    }

    void close() {
        if (queue_ != nullptr) {
            AudioQueueStop(queue_, true);
            AudioQueueDispose(queue_, true);
            queue_ = nullptr;
        }
        running_ = false;
    }

    int rate_ = 44100;
    AudioDeviceID device_id_ = 0;
    AudioQueueRef queue_ = nullptr;
    bool running_ = false;
    std::array<Buffer, 8> buffers_{};
    std::mutex mutex_;
};
#elif defined(SXG_HAVE_ALSA)
class AlsaAudio final : public AudioOutput {
public:
    explicit AlsaAudio(int rate, std::string device_name = "default")
        : rate_(rate), device_name_(std::move(device_name)) {}
    ~AlsaAudio() override { close(); }

    bool open(std::string& error) {
        int rc = snd_pcm_open(&pcm_, device_name_.c_str(),
                              SND_PCM_STREAM_PLAYBACK, 0);
        if (rc < 0) {
            error = std::string("snd_pcm_open failed: ") + snd_strerror(rc);
            pcm_ = nullptr;
            return false;
        }
        rc = snd_pcm_set_params(pcm_, SND_PCM_FORMAT_S16_LE,
                                SND_PCM_ACCESS_RW_INTERLEAVED, 2, rate_,
                                1, 30000);
        if (rc < 0) {
            error = std::string("snd_pcm_set_params failed: ") + snd_strerror(rc);
            snd_pcm_close(pcm_);
            pcm_ = nullptr;
            return false;
        }
        return true;
    }

    bool ready() override { return true; }

    bool submit(const int16_t* pcm, int frames) override {
        const int16_t* p = pcm;
        int remaining = frames;
        while (remaining > 0) {
            const snd_pcm_sframes_t n = snd_pcm_writei(pcm_, p, remaining);
            if (n < 0) {
                const int recovered = snd_pcm_recover(pcm_, static_cast<int>(n), 1);
                if (recovered < 0) {
                    return false;
                }
                continue;
            }
            if (n == 0) {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
                continue;
            }
            p += n * 2;
            remaining -= static_cast<int>(n);
        }
        return true;
    }

    void drain() override {
        if (pcm_ != nullptr) {
            snd_pcm_drain(pcm_);
        }
    }

    const char* name() const override { return "alsa"; }

private:
    void close() {
        if (pcm_ != nullptr) {
            snd_pcm_drop(pcm_);
            snd_pcm_close(pcm_);
            pcm_ = nullptr;
        }
    }

    int rate_ = 44100;
    std::string device_name_ = "default";
    snd_pcm_t* pcm_ = nullptr;
};
#endif

#ifdef _WIN32
struct WinAudioOutput {
    UINT raw_id = 0;
    std::string name;
};

std::vector<WinAudioOutput> enumerate_winmm_outputs() {
    std::vector<WinAudioOutput> outputs;
    const UINT count = waveOutGetNumDevs();
    for (UINT i = 0; i < count; ++i) {
        WAVEOUTCAPSA caps{};
        if (waveOutGetDevCapsA(i, &caps, sizeof(caps)) != MMSYSERR_NOERROR) {
            continue;
        }
        if (caps.wChannels < 2) {
            continue;
        }
        std::string name = caps.szPname;
        if (name.empty() || is_null_audio_name(name)) {
            continue;
        }
        outputs.push_back({i, std::move(name)});
    }
    return outputs;
}
#elif defined(__APPLE__)
struct MacAudioOutput {
    AudioDeviceID id = 0;
    std::string name;
    bool is_default = false;
};

std::vector<MacAudioOutput> enumerate_mac_outputs() {
    std::vector<MacAudioOutput> outputs;
    AudioObjectPropertyAddress devicesAddress{
        kAudioHardwarePropertyDevices,
        kAudioObjectPropertyScopeGlobal,
        kSxgGlobalElement};
    UInt32 size = 0;
    if (AudioObjectGetPropertyDataSize(kAudioObjectSystemObject, &devicesAddress,
                                       0, nullptr, &size) != noErr || size == 0) {
        return outputs;
    }
    std::vector<AudioDeviceID> ids(size / sizeof(AudioDeviceID));
    if (AudioObjectGetPropertyData(kAudioObjectSystemObject, &devicesAddress,
                                   0, nullptr, &size, ids.data()) != noErr) {
        return outputs;
    }
    AudioDeviceID defaultDevice = 0;
    AudioObjectPropertyAddress defaultAddress{
        kAudioHardwarePropertyDefaultOutputDevice,
        kAudioObjectPropertyScopeGlobal,
        kSxgGlobalElement};
    UInt32 defaultSize = sizeof(defaultDevice);
    AudioObjectGetPropertyData(kAudioObjectSystemObject, &defaultAddress,
                               0, nullptr, &defaultSize, &defaultDevice);
    for (AudioDeviceID id : ids) {
        UInt32 channels = 0;
        if (!mac_output_channels(id, channels) || channels < 2) continue;
        CFStringRef nameRef = nullptr;
        AudioObjectPropertyAddress nameAddress{
            kAudioObjectPropertyName,
            kAudioObjectPropertyScopeGlobal,
            kSxgGlobalElement};
        UInt32 nameSize = sizeof(nameRef);
        std::string name = "Audio Output";
        if (AudioObjectGetPropertyData(id, &nameAddress, 0, nullptr,
                                       &nameSize, &nameRef) == noErr &&
            nameRef != nullptr) {
            name = cf_string_to_utf8(nameRef);
            CFRelease(nameRef);
        }
        if (name.empty() || is_null_audio_name(name)) continue;
        outputs.push_back({id, std::move(name), id == defaultDevice});
    }
    return outputs;
}
#elif defined(SXG_HAVE_ALSA)
bool is_skipped_alsa_device(const std::string& name) {
    if (is_null_audio_name(name)) return true;
    static const char* const routeOnly[] = {
        "lavrate", "samplerate", "speexrate", "speex",
        "upmix", "vdownmix", "oss", "usbstream",
    };
    for (const char* skip : routeOnly) {
        if (name == skip) return true;
    }
    return name.rfind("surround", 0) == 0;
}

struct AlsaAudioOutput {
    std::string id;
    std::string name;
    bool is_default = false;
};

std::vector<AlsaAudioOutput> enumerate_alsa_outputs() {
    std::vector<AlsaAudioOutput> outputs;
    std::vector<AlsaAudioOutput> systemDefault;
    void** hints = nullptr;
    if (snd_device_name_hint(-1, "pcm", &hints) != 0 || hints == nullptr) {
        return outputs;
    }
    std::vector<std::string> seenDescriptions;
    for (void** hint = hints; *hint != nullptr; ++hint) {
        char* name = snd_device_name_get_hint(*hint, "NAME");
        char* desc = snd_device_name_get_hint(*hint, "DESC");
        char* ioid = snd_device_name_get_hint(*hint, "IOID");
        const std::string nameText = name ? name : "";
        const std::string ioText = ioid ? ioid : "";
        std::free(name);
        std::free(ioid);
        if (nameText.empty() || ioText == "Input" ||
            is_skipped_alsa_device(nameText)) {
            std::free(desc);
            continue;
        }
        std::string description = (desc && *desc) ? desc : nameText;
        std::free(desc);
        const auto newline = description.find('\n');
        if (newline != std::string::npos) description.resize(newline);
        if (description.empty() || is_null_audio_name(description)) continue;
        bool duplicate = false;
        for (const auto& existing : seenDescriptions) {
            if (existing == description) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) continue;
        seenDescriptions.push_back(description);
        AlsaAudioOutput device;
        device.id = nameText;
        device.name = std::move(description);
        device.is_default = (nameText == "default");
        if (device.is_default) {
            systemDefault.push_back(std::move(device));
        } else {
            outputs.push_back(std::move(device));
        }
    }
    snd_device_name_free_hint(hints);
    // Put the ALSA "default" endpoint first so index 0 selects the system
    // default, matching the reference Linux backend.
    outputs.insert(outputs.begin(), systemDefault.begin(), systemDefault.end());
    return outputs;
}
#endif

}  // namespace

std::vector<AudioDeviceInfo> list_audio_outputs(std::string* error) {
    std::vector<AudioDeviceInfo> devices;
#ifdef _WIN32
    const auto outputs = enumerate_winmm_outputs();
    for (const auto& output : outputs) {
        AudioDeviceInfo info;
        info.index = static_cast<int>(devices.size());
        info.id = std::to_string(output.raw_id);
        info.name = output.name;
        info.is_default = devices.empty();
        devices.push_back(std::move(info));
    }
#elif defined(__APPLE__)
    const auto outputs = enumerate_mac_outputs();
    for (const auto& output : outputs) {
        AudioDeviceInfo info;
        info.index = static_cast<int>(devices.size());
        info.id = std::to_string(output.id);
        info.name = output.name;
        info.is_default = output.is_default;
        devices.push_back(std::move(info));
    }
#elif defined(SXG_HAVE_ALSA)
    const auto outputs = enumerate_alsa_outputs();
    for (const auto& output : outputs) {
        AudioDeviceInfo info;
        info.index = static_cast<int>(devices.size());
        info.id = output.id;
        info.name = output.name;
        info.is_default = output.is_default;
        devices.push_back(std::move(info));
    }
#else
    if (error != nullptr) {
        *error = "audio output enumeration is not supported on this platform";
    }
#endif
    return devices;
}

std::unique_ptr<AudioOutput> create_audio_output(const std::string& backend,
                                                 int sample_rate,
                                                 std::string& error,
                                                 int device_index) {
    if (device_index < -1) {
        error = "invalid audio output device index";
        return nullptr;
    }
    if (backend == "null") {
        if (device_index >= 0) {
            error = "null audio backend has no selectable devices";
            return nullptr;
        }
        return std::make_unique<NullAudio>(sample_rate);
    }
#ifdef _WIN32
    if (backend == "auto" || backend == "waveout" || backend == "winmm") {
        UINT device_id = WAVE_MAPPER;
        if (device_index >= 0) {
            const auto outputs = enumerate_winmm_outputs();
            if (static_cast<size_t>(device_index) >= outputs.size()) {
                error = "audio output device index out of range; use --list-devices";
                return nullptr;
            }
            device_id = outputs[static_cast<size_t>(device_index)].raw_id;
        }
        auto out = std::make_unique<WaveOutAudio>(sample_rate, device_id);
        if (out->open(error)) {
            return out;
        }
        if (backend != "auto" || device_index >= 0) {
            return nullptr;
        }
        error.clear();
        return std::make_unique<NullAudio>(sample_rate);
    }
#elif defined(__APPLE__)
    if (backend == "auto" || backend == "audioqueue" || backend == "coreaudio") {
        AudioDeviceID device_id = 0;
        if (device_index >= 0) {
            const auto outputs = enumerate_mac_outputs();
            if (static_cast<size_t>(device_index) >= outputs.size()) {
                error = "audio output device index out of range; use --list-devices";
                return nullptr;
            }
            device_id = outputs[static_cast<size_t>(device_index)].id;
        }
        auto out = std::make_unique<AudioQueueAudio>(sample_rate, device_id);
        if (out->open(error)) {
            return out;
        }
        if (backend != "auto" || device_index >= 0) {
            return nullptr;
        }
        error.clear();
        return std::make_unique<NullAudio>(sample_rate);
    }
#elif defined(SXG_HAVE_ALSA)
    if (backend == "auto" || backend == "alsa" ||
        backend == "pulse" || backend == "jack") {
        std::string device_name = "default";
        if (backend == "pulse" || backend == "jack") {
            device_name = backend;
        }
        if (device_index >= 0) {
            const auto outputs = enumerate_alsa_outputs();
            if (static_cast<size_t>(device_index) >= outputs.size()) {
                error = "audio output device index out of range; use --list-devices";
                return nullptr;
            }
            device_name = outputs[static_cast<size_t>(device_index)].id;
        }
        auto out = std::make_unique<AlsaAudio>(sample_rate, device_name);
        if (out->open(error)) {
            return out;
        }
        if (backend != "auto" || device_index >= 0) {
            return nullptr;
        }
        error.clear();
        return std::make_unique<NullAudio>(sample_rate);
    }
#else
    if (backend == "auto") {
        return std::make_unique<NullAudio>(sample_rate);
    }
#endif
    error = "unsupported audio backend: " + backend;
    return nullptr;
}

}  // namespace sxg
