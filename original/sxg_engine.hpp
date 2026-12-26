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
    // Renders while adding the base engine's four output planes into a
    // caller-supplied four-plane bus (0x2000-byte stride per stereo plane).
    // The bus is prefilled by plugin engines and is processed by the base
    // engine's effects before final stereo output.  Platforms that do not
    // implement command 20 fall back to render().
    virtual void render_with_bus(int16_t* pcm, int frames,
                                 int16_t* external_bus) {
        (void)external_bus;
        render(pcm, frames);
    }
};

std::unique_ptr<OriginalSynth> open_original_synth(
    const std::string& driver_path);

// Maximum stereo frames addressable by the 0x2000-byte four-plane bus.
constexpr int kExternalBusFrames = 2048;

}  // namespace sxg
