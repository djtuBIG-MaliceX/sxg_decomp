#pragma once

#include "sxg_engine.hpp"

#include <cstdint>
#include <memory>
#include <string>

namespace sxg {

// Loads and runs the Win9x SXGXGKNL.VXD image in a 32-bit Windows process.
// All engine calls must stay on one thread.
class VxDEngine final : public OriginalSynth {
public:
    VxDEngine();
    ~VxDEngine() override;
    VxDEngine(const VxDEngine&) = delete;
    VxDEngine& operator=(const VxDEngine&) = delete;

    void load(const std::string& vxd_path);

    void configure(const std::string& metadata_path,
                   const std::string& wave_path,
                   int rate_hz, int polyphony, int cpu_limit,
                   bool reverb, bool chorus, bool variation) override;
    void push_short(uint8_t status, uint8_t d1, uint8_t d2) override;
    void push_long(const std::vector<uint8_t>& data) override;
    void render(int16_t* pcm, int frames) override;
    void render_with_bus(int16_t* pcm, int frames,
                         int16_t* external_bus) override;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}  // namespace sxg
