#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace sxg {

// Runs the Win9x S-YXG100 PVL VxD (Sxgpvknl.vxd) in-process on 32-bit Windows.
// The PVL VxD produces four stereo S16 planes per render: dry, reverb send,
// chorus send, and variation send.  This wrapper owns the mapped image and
// exposes the VxD's short-MIDI, SysEx, and render command entrypoints.
class PvlEngine {
public:
    PvlEngine();
    ~PvlEngine();
    PvlEngine(const PvlEngine&) = delete;
    PvlEngine& operator=(const PvlEngine&) = delete;

    void load(const std::string& vxd_path);
    void initialize(int polyphony, int rate_hz);
    void send_short(uint8_t status, uint8_t d1, uint8_t d2);
    void send_long(const std::vector<uint8_t>& data);

    // Renders up to maxFrames stereo frames into four separate S16 stereo
    // planes.  Input planes must each contain at least frames*2 samples; they
    // are overwritten by the engine.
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
