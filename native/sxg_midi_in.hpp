#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace sxg {

struct MidiInMessage {
    std::vector<uint8_t> bytes;
};

struct MidiDeviceInfo {
    int index = 0;
    std::string name;
};

std::vector<MidiDeviceInfo> list_midi_inputs(std::string* error = nullptr);

class MidiInput {
public:
    virtual ~MidiInput() = default;
    // Drain all currently available input messages without blocking.
    virtual void poll(std::vector<MidiInMessage>& out) = 0;
    virtual const char* backend_name() const = 0;
};

// Opens a hardware/OS MIDI input by index. Use -1 for the default device.
std::unique_ptr<MidiInput> open_midi_input(int device_index,
                                           std::string& error);

}  // namespace sxg
