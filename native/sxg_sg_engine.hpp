#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace sxg {

// Portable reconstruction of the Win9x S-YXG100 SG plugin
// (xg9x/sxgsgknl.vxd).  It renders dirty/reverb/chorus/variation stereo S16
// planes at 44.1 kHz and matches the API of the 32-bit VxD wrapper.
class SgEngine {
public:
    SgEngine();
    ~SgEngine();
    SgEngine(const SgEngine&) = delete;
    SgEngine& operator=(const SgEngine&) = delete;

    // The image data is embedded in the build; the historical driver path is
    // accepted for API compatibility and ignored.
    void load(const std::string& vxd_path);
    void initialize(int rate_hz);
    void send_short(uint8_t status, uint8_t d1, uint8_t d2);
    void send_long(const std::vector<uint8_t>& data);

    // Renders up to 2048 stereo frames into four separate S16 stereo planes.
    // Each plane must contain at least frames*2 samples.
    void render(int16_t* dry, int16_t* reverb, int16_t* chorus,
                int16_t* variation, int frames);

    // Bit N is set for each MIDI channel accepted by the configured SG model.
    uint32_t route_mask() const;
    void dispose();

    bool loaded() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}  // namespace sxg
