// Portable Standard MIDI File parser matching tools/sxg_midi_cli.py.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace sxg {

enum class SmfEventKind { Midi, SysEx, Tempo, Meta };

struct SmfEvent {
    uint64_t tick = 0;
    uint32_t order = 0;
    uint32_t track = 0;
    SmfEventKind kind = SmfEventKind::Meta;
    std::vector<uint8_t> data;
    uint32_t tempo_us = 0;
};

struct SmfFile {
    std::vector<SmfEvent> events;
    uint16_t division = 0;
    uint16_t format = 0;
    uint16_t tracks = 0;
};

struct TimedEvent {
    double seconds = 0.0;
};

SmfFile parse_smf(const std::vector<uint8_t>& data);
std::vector<TimedEvent> timing_map(const SmfFile& smf);

}  // namespace sxg
