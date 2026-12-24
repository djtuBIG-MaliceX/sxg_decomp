#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace sxg {

// Minimal realtime stereo output abstraction. Implementations are isolated
// behind this interface so the playback logic itself stays portable.
class AudioOutput {
public:
    virtual ~AudioOutput() = default;

    // True when at least one chunk can be submitted without blocking.
    virtual bool ready() = 0;
    // Queue one interleaved stereo S16 chunk. Must be <= the backend chunk size.
    virtual bool submit(const int16_t* pcm, int frames) = 0;
    // Wait until all queued audio has finished playing.
    virtual void drain() = 0;
    virtual const char* name() const = 0;
};

struct AudioDeviceInfo {
    int index = 0;
    std::string id;
    std::string name;
    bool is_default = false;
};

// Enumerate non-null stereo audio output devices (0-based display indices).
// Pass a listed index to create_audio_output() to select that output.
std::vector<AudioDeviceInfo> list_audio_outputs(std::string* error = nullptr);

// backend: "auto", "waveout"/"winmm" (Windows), "audioqueue"/"coreaudio"
// (macOS), "alsa" (Linux), or "null". device_index is a 0-based index from
// list_audio_outputs(); -1 selects the backend's default output.
std::unique_ptr<AudioOutput> create_audio_output(const std::string& backend,
                                                 int sample_rate,
                                                 std::string& error,
                                                 int device_index = -1);

}  // namespace sxg
