#include "sxg_audio.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstring>
#include <thread>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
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
        return true;
    }

    void drain() override {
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
    std::array<Buffer, 4> buffers_{};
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
#else
    if (backend == "auto") {
        return std::make_unique<NullAudio>(sample_rate);
    }
#endif
    error = "unsupported audio backend: " + backend;
    return nullptr;
}

}  // namespace sxg
