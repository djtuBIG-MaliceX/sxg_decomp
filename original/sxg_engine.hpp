#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace sxg {

class OriginalSynth {
public:
    virtual ~OriginalSynth() = default;
    virtual void configure(const std::string& metadata_path,
                           const std::string& wave_path,
                           int rate_hz, int polyphony, int cpu_limit,
                           bool reverb, bool chorus, bool variation) = 0;
    virtual void push_short(uint8_t status, uint8_t d1, uint8_t d2) = 0;
    virtual void push_long(const std::vector<uint8_t>& data) = 0;
    virtual void render(int16_t* pcm, int frames) = 0;
};

std::unique_ptr<OriginalSynth> open_original_synth(
    const std::string& driver_path);

}  // namespace sxg
