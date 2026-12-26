#pragma once

#include "sxg_engine.hpp"

#include <memory>
#include <string>

namespace sxg {

struct PluginOptions {
    bool pvl_enabled = false;
    bool sg_enabled = false;
    std::string pvl_driver;
    std::string sg_driver;
    int rate_hz = 44100;
    bool verbose = false;
};

// Composes the base XG/WDM engine with optional PVL (Sxgpvknl.vxd) and SG
// (sxgsgknl.vxd) plugin engines.  Plugin four-plane output is injected through
// base command 20 so base effects process plugin dry/reverb/chorus/variation
// buses, matching the original sxgma.drv bus path.  Disabled plugins leave
// every message on the base engine, providing normal XG capital-tone fallback.
class CompositeEngine final : public OriginalSynth {
public:
    CompositeEngine(std::unique_ptr<OriginalSynth> base,
                    PluginOptions options);
    ~CompositeEngine() override;
    CompositeEngine(const CompositeEngine&) = delete;
    CompositeEngine& operator=(const CompositeEngine&) = delete;

    void configure(const std::string& metadata_path,
                   const std::string& wave_path,
                   int rate_hz, int polyphony, int cpu_limit,
                   bool reverb, bool chorus, bool variation) override;
    void push_short(uint8_t status, uint8_t d1, uint8_t d2) override;
    void push_long(const std::vector<uint8_t>& data) override;
    void render(int16_t* pcm, int frames) override;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}  // namespace sxg
