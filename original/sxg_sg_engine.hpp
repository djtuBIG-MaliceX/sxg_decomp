#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace sxg {

// Runs the Win9x S-YXG100 SG VxD (sxgsgknl.vxd) in-process on 32-bit Windows.
// The SG VxD produces four stereo S16 planes per render (dry, reverb, chorus,
// variation), matching the PVL and base XG four-plane buses.
class SgEngine {
public:
    SgEngine();
    ~SgEngine();
    SgEngine(const SgEngine&) = delete;
    SgEngine& operator=(const SgEngine&) = delete;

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
