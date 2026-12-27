#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace sxg {

// Portable reconstruction of the Win9x S-YXG100 PVL plugin (xg9x/Sxgpvknl.vxd).
// Renders four stereo S16 planes at 44.1 kHz (dry, reverb, chorus, variation)
// and matches the API of the 32-bit VxD wrapper.
class PvlEngine {
public:
    PvlEngine();
    ~PvlEngine();
    PvlEngine(const PvlEngine&) = delete;
    PvlEngine& operator=(const PvlEngine&) = delete;

    // Embedded image data is used; the historical driver path is accepted for
    // API compatibility and ignored.
    void load(const std::string& vxd_path);
    void initialize(int polyphony, int rate_hz);
    void send_short(uint8_t status, uint8_t d1, uint8_t d2);
    void send_long(const std::vector<uint8_t>& data);

    // Renders up to 2048 stereo frames into four separate S16 stereo planes.
    // Each plane must contain at least frames*2 samples.
    void render(int16_t* dry, int16_t* reverb, int16_t* chorus,
                int16_t* variation, int frames);
    void dispose();

    bool loaded() const;
    const std::string& version() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}  // namespace sxg
