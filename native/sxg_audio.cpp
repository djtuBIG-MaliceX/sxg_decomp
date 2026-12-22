#include "sxg_audio.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#elif defined(__APPLE__)
#include <AudioToolbox/AudioToolbox.h>
#elif defined(SXG_HAVE_ALSA)
#include <alsa/asoundlib.h>
#endif

namespace sxg {
namespace {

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
    explicit WaveOutAudio(int rate) : rate_(rate) {}

    ~WaveOutAudio() override { close(); }

    bool open(std::string& error) {
        WAVEFORMATEX fmt{};
        fmt.wFormatTag = WAVE_FORMAT_PCM;
        fmt.nChannels = 2;
        fmt.nSamplesPerSec = static_cast<DWORD>(rate_);
        fmt.wBitsPerSample = 16;
        fmt.nBlockAlign = static_cast<WORD>(fmt.nChannels * fmt.wBitsPerSample / 8);
        fmt.nAvgBytesPerSec = fmt.nSamplesPerSec * fmt.nBlockAlign;
        const MMRESULT rc = waveOutOpen(&handle_, WAVE_MAPPER, &fmt, 0, 0, CALLBACK_NULL);
        if (rc != MMSYSERR_NOERROR) {
            error = "waveOutOpen failed (code " + std::to_string(rc) + ")";
            handle_ = nullptr;
            return false;
        }
        timeBeginPeriod(1);
        // Keep the device paused while the queue is filled. Otherwise the
        // first buffer starts immediately and playback underruns before the
        // remaining buffers have been generated and queued.
        waveOutPause(handle_);
        started_ = false;
        for (auto& b : buffers_) {
            b.samples.assign(static_cast<size_t>(kChunkFrames) * 2, 0);
            b.hdr = WAVEHDR{};
            b.hdr.lpData = reinterpret_cast<LPSTR>(b.samples.data());
            b.hdr.dwBufferLength = 0;
            const MMRESULT prep = waveOutPrepareHeader(handle_, &b.hdr, sizeof(WAVEHDR));
            if (prep != MMSYSERR_NOERROR) {
                error = "waveOutPrepareHeader failed (code " + std::to_string(prep) + ")";
                close();
                return false;
            }
            b.prepared = true;
            b.queued = false;
        }
        return true;
    }

    bool ready() override { return free_buffer() >= 0; }

    bool submit(const int16_t* pcm, int frames) override {
        if (frames <= 0) {
            return true;
        }
        if (frames > kChunkFrames) {
            return false;
        }
        const int index = free_buffer();
        if (index < 0) {
            return false;
        }
        Buffer& b = buffers_[static_cast<size_t>(index)];
        std::memcpy(b.samples.data(), pcm,
                    static_cast<size_t>(frames) * 2 * sizeof(int16_t));
        b.hdr.lpData = reinterpret_cast<LPSTR>(b.samples.data());
        b.hdr.dwBufferLength = static_cast<DWORD>(frames * 4);
        b.hdr.dwFlags &= ~WHDR_DONE;
        const MMRESULT rc = waveOutWrite(handle_, &b.hdr, sizeof(WAVEHDR));
        if (rc != MMSYSERR_NOERROR) {
            return false;
        }
        b.queued = true;
        if (!started_) {
            bool prefilled = true;
            for (const auto& candidate : buffers_) {
                prefilled = prefilled && candidate.queued;
            }
            if (prefilled) {
                if (waveOutRestart(handle_) != MMSYSERR_NOERROR) {
                    return false;
                }
                started_ = true;
            }
        }
        return true;
    }

    void drain() override {
        if (!started_) {
            bool any = false;
            for (const auto& b : buffers_) {
                any = any || b.queued;
            }
            if (any) {
                waveOutRestart(handle_);
                started_ = true;
            }
        }
        for (;;) {
            bool any = false;
            for (auto& b : buffers_) {
                if (!b.queued) {
                    continue;
                }
                if ((b.hdr.dwFlags & WHDR_DONE) != 0) {
                    b.queued = false;
                } else {
                    any = true;
                }
            }
            if (!any) {
                break;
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

    static constexpr int kChunkFrames = 1024;

    int free_buffer() {
        for (size_t i = 0; i < buffers_.size(); ++i) {
            Buffer& b = buffers_[i];
            if (!b.queued) {
                return static_cast<int>(i);
            }
            if ((b.hdr.dwFlags & WHDR_DONE) != 0) {
                b.queued = false;
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    void close() {
        if (handle_ == nullptr) {
            return;
        }
        waveOutReset(handle_);
        for (auto& b : buffers_) {
            if (b.prepared) {
                while ((b.hdr.dwFlags & WHDR_DONE) == 0 && b.queued) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                }
                waveOutUnprepareHeader(handle_, &b.hdr, sizeof(WAVEHDR));
                b.prepared = false;
                b.queued = false;
            }
        }
        waveOutClose(handle_);
        timeEndPeriod(1);
        handle_ = nullptr;
    }

    int rate_ = 44100;
    HWAVEOUT handle_ = nullptr;
    bool started_ = false;
    std::array<Buffer, 8> buffers_{};
};
#elif defined(__APPLE__)
class AudioQueueAudio final : public AudioOutput {
public:
    explicit AudioQueueAudio(int rate) : rate_(rate) {}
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
    AudioQueueRef queue_ = nullptr;
    bool running_ = false;
    std::array<Buffer, 8> buffers_{};
    std::mutex mutex_;
};
#elif defined(SXG_HAVE_ALSA)
class AlsaAudio final : public AudioOutput {
public:
    explicit AlsaAudio(int rate) : rate_(rate) {}
    ~AlsaAudio() override { close(); }

    bool open(std::string& error) {
        int rc = snd_pcm_open(&pcm_, "default", SND_PCM_STREAM_PLAYBACK, 0);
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
    snd_pcm_t* pcm_ = nullptr;
};
#endif

}  // namespace

std::unique_ptr<AudioOutput> create_audio_output(const std::string& backend,
                                                 int sample_rate,
                                                 std::string& error) {
    if (backend == "null") {
        return std::make_unique<NullAudio>(sample_rate);
    }
#ifdef _WIN32
    if (backend == "auto" || backend == "waveout" || backend == "winmm") {
        auto out = std::make_unique<WaveOutAudio>(sample_rate);
        if (out->open(error)) {
            return out;
        }
        if (backend != "auto") {
            return nullptr;
        }
        error.clear();
        return std::make_unique<NullAudio>(sample_rate);
    }
#elif defined(__APPLE__)
    if (backend == "auto" || backend == "audioqueue" || backend == "coreaudio") {
        auto out = std::make_unique<AudioQueueAudio>(sample_rate);
        if (out->open(error)) {
            return out;
        }
        if (backend != "auto") {
            return nullptr;
        }
        error.clear();
        return std::make_unique<NullAudio>(sample_rate);
    }
#elif defined(SXG_HAVE_ALSA)
    if (backend == "auto" || backend == "alsa") {
        auto out = std::make_unique<AlsaAudio>(sample_rate);
        if (out->open(error)) {
            return out;
        }
        if (backend != "auto") {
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
