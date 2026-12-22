#pragma once

#include <cstdint>
#include <fstream>
#include <string>

namespace sxg {

// Streaming stereo S16 WAV writer. The header is updated in place when paused
// or closed, so a W-toggled recording remains a valid WAV file.
class WavLogger {
public:
    bool open(const std::string& path, int sample_rate);
    void write(const int16_t* pcm, int frames);
    void update_header();
    void close();

    bool is_open() const { return out_.is_open(); }
    const std::string& path() const { return path_; }

private:
    std::ofstream out_;
    std::string path_;
    uint32_t rate_ = 0;
    uint64_t data_bytes_ = 0;
};

}  // namespace sxg
