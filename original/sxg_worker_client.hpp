#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace sxg {

struct WorkerArg {
    std::string value;
    bool is_path = false;
};

// Launches and talks to a 32-bit S-YXG50 worker helper process. The helper
// owns the original WDM driver image or the 32-bit VST DLL; this client is
// compiled into 64-bit (and POSIX) launcher players.
class WorkerClient {
public:
    struct Impl;
    explicit WorkerClient(const std::string& worker_name,
                          const std::vector<WorkerArg>& args);
    ~WorkerClient();

    WorkerClient(const WorkerClient&) = delete;
    WorkerClient& operator=(const WorkerClient&) = delete;

    // Queue one MIDI/SysEx message for the next render block. delta_frames is
    // used by the VST backend; the original WDM backend delivers at block start.
    void send_event(const std::vector<uint8_t>& data, int32_t delta_frames = 0);
    // Render frames stereo S16 samples into pcm (2 * frames int16_t values).
    void render(int frames, int16_t* pcm);

    void close();
    const std::string& description() const;

private:
    std::unique_ptr<Impl> impl_;
};

// Locate sxg_worker.exe via SYXG50_WORKER, PATH-like local candidates, or
// alongside the executable and its ancestors.
std::string find_worker(const std::string& preferred_name);

}  // namespace sxg
