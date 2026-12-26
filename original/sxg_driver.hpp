#pragma once

#include "sxg_engine.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace sxg {

// Maps the original 32-bit sxgxgwdm.sys image into this 32-bit process and
// provides the tiny kernel API shim set required by the synth engine.
class OriginalEngine : public OriginalSynth {
public:
    OriginalEngine();
    ~OriginalEngine() override;
    OriginalEngine(const OriginalEngine&) = delete;
    OriginalEngine& operator=(const OriginalEngine&) = delete;

    void load(const std::string& driver_path);
    void configure(const std::string& metadata_path,
                   const std::string& wave_path,
                   int rate_hz = 44100,
                   int polyphony = 512,
                   int cpu_limit = 90,
                   bool reverb = true,
                   bool chorus = true,
                   bool variation = true) override;

    int cmd(int command, uint32_t arg1 = 0, uint32_t arg2 = 0);
    int cmd17(int subcommand, uint32_t arg = 0);
    void drain();

    void send_short(uint8_t status, uint8_t d1 = 0, uint8_t d2 = 0);
    void push_short(uint8_t status, uint8_t d1 = 0, uint8_t d2 = 0) override;
    void send_long(const std::vector<uint8_t>& data);
    void push_long(const std::vector<uint8_t>& data) override;
    void render_with_bus(int16_t* pcm, int frames,
                         int16_t* external_bus) override;

    // Renders interleaved stereo S16 frames through the original command 7
    // path. The engine requires a zeroed destination, as did the Python
    // reference harness.
    void render(int16_t* pcm, int frames) override;

private:
    void install_runtime_overrides();
    void patch_imports();
    void ensure_long_buffers();

    uint8_t* image_ = nullptr;
    size_t image_size_ = 0;
    bool dump_once_ = false;
    uint32_t tick_index_ = 0;
    uint64_t debug_frames_ = 0;
    std::vector<int16_t> pending_pcm_;
    size_t pending_pos_ = 0;
    uint32_t image_base_ = 0;
    std::vector<uint8_t> metadata_;
    std::vector<uint8_t> wave_;
    std::vector<uint8_t> long_buf_;
    std::vector<uint8_t> long_hdr_;
};

}  // namespace sxg
