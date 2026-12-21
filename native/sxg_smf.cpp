#include "sxg_smf.hpp"

#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace sxg {

namespace {

uint32_t be16(const uint8_t* p) {
    return (static_cast<uint32_t>(p[0]) << 8) | static_cast<uint32_t>(p[1]);
}

uint32_t be32(const uint8_t* p) {
    return (static_cast<uint32_t>(p[0]) << 24) |
           (static_cast<uint32_t>(p[1]) << 16) |
           (static_cast<uint32_t>(p[2]) << 8) |
           static_cast<uint32_t>(p[3]);
}

std::pair<uint32_t, size_t> read_vlq(const std::vector<uint8_t>& buf, size_t pos) {
    uint32_t value = 0;
    for (int i = 0; i < 4; ++i) {
        if (pos >= buf.size()) {
            throw std::runtime_error("truncated variable-length quantity");
        }
        uint8_t b = buf[pos++];
        value = (value << 7) | (b & 0x7Fu);
        if ((b & 0x80u) == 0) {
            return {value, pos};
        }
    }
    throw std::runtime_error("invalid variable-length quantity");
}

void require(bool cond, const char* msg) {
    if (!cond) {
        throw std::runtime_error(msg);
    }
}

}  // namespace

SmfFile parse_smf(const std::vector<uint8_t>& data) {
    require(data.size() >= 8 && std::memcmp(data.data(), "MThd", 4) == 0,
            "not a Standard MIDI File (missing MThd)");
    const uint32_t hlen = be32(data.data() + 4);
    require(hlen >= 6 && 8 + hlen <= data.size(), "bad or truncated MThd");
    SmfFile smf;
    smf.format = static_cast<uint16_t>(be16(data.data() + 8));
    smf.tracks = static_cast<uint16_t>(be16(data.data() + 10));
    smf.division = static_cast<uint16_t>(be16(data.data() + 12));
    require((smf.division & 0x8000u) == 0, "SMPTE time division is not supported");

    size_t pos = 8 + hlen;
    uint32_t order = 0;
    for (uint32_t track = 0; track < smf.tracks; ++track) {
        require(pos + 8 <= data.size(), "truncated MTrk header");
        require(std::memcmp(data.data() + pos, "MTrk", 4) == 0,
                "missing MTrk at track boundary");
        const uint32_t length = be32(data.data() + pos + 4);
        const size_t end = pos + 8 + length;
        require(end <= data.size(), "MTrk extends past end of file");
        size_t p = pos + 8;
        uint64_t tick = 0;
        int running = -1;

        while (p < end) {
            const auto [delta, next] = read_vlq(data, p);
            p = next;
            tick += delta;
            if (p >= end) {
                break;
            }
            uint8_t status = data[p];
            if (status & 0x80u) {
                ++p;
                if (status < 0xF0) {
                    running = status;
                }
            } else {
                require(running >= 0, "running status without prior status");
                status = static_cast<uint8_t>(running);
            }

            if (status == 0xFF) {
                require(p < end, "truncated meta event");
                const uint8_t meta_type = data[p++];
                const auto [mlen, np] = read_vlq(data, p);
                p = np;
                require(p + mlen <= end, "truncated meta payload");
                std::vector<uint8_t> payload(data.begin() + p, data.begin() + p + mlen);
                p += mlen;
                if (meta_type == 0x51 && payload.size() == 3) {
                    SmfEvent ev;
                    ev.tick = tick;
                    ev.order = order++;
                    ev.track = track;
                    ev.kind = SmfEventKind::Tempo;
                    ev.tempo_us = (static_cast<uint32_t>(payload[0]) << 16) |
                                  (static_cast<uint32_t>(payload[1]) << 8) |
                                  static_cast<uint32_t>(payload[2]);
                    ev.data = std::move(payload);
                    smf.events.push_back(std::move(ev));
                } else if (meta_type != 0x2F) {
                    SmfEvent ev;
                    ev.tick = tick;
                    ev.order = order++;
                    ev.track = track;
                    ev.kind = SmfEventKind::Meta;
                    ev.data = std::move(payload);
                    smf.events.push_back(std::move(ev));
                }
            } else if (status == 0xF0 || status == 0xF7) {
                const auto [slen, np] = read_vlq(data, p);
                p = np;
                require(p + slen <= end, "truncated SysEx payload");
                std::vector<uint8_t> payload(data.begin() + p, data.begin() + p + slen);
                p += slen;
                SmfEvent ev;
                ev.tick = tick;
                ev.order = order++;
                ev.track = track;
                ev.kind = SmfEventKind::SysEx;
                if (status == 0xF0) {
                    if (payload.empty() || payload[0] != 0xF0) {
                        ev.data.push_back(0xF0);
                    }
                    ev.data.insert(ev.data.end(), payload.begin(), payload.end());
                } else {
                    ev.data.push_back(0xF7);
                    ev.data.insert(ev.data.end(), payload.begin(), payload.end());
                }
                smf.events.push_back(std::move(ev));
            } else if (status >= 0xF1) {
                throw std::runtime_error("unsupported system message");
            } else {
                const uint8_t hi = status & 0xF0u;
                const size_t ndata = (hi == 0xC0 || hi == 0xD0) ? 1 : 2;
                require(p + ndata <= end, "truncated channel message");
                SmfEvent ev;
                ev.tick = tick;
                ev.order = order++;
                ev.track = track;
                ev.kind = SmfEventKind::Midi;
                ev.data.push_back(status);
                ev.data.insert(ev.data.end(), data.begin() + p, data.begin() + p + ndata);
                p += ndata;
                smf.events.push_back(std::move(ev));
            }
        }
        pos = end;
    }

    std::sort(smf.events.begin(), smf.events.end(),
              [](const SmfEvent& a, const SmfEvent& b) {
                  if (a.tick != b.tick) return a.tick < b.tick;
                  return a.order < b.order;
              });
    return smf;
}

std::vector<TimedEvent> timing_map(const SmfFile& smf) {
    struct Tempo {
        uint64_t tick;
        uint32_t order;
        uint32_t us;
    };
    std::vector<Tempo> tempos;
    tempos.push_back({0, 0, 500000});
    for (const auto& ev : smf.events) {
        if (ev.kind == SmfEventKind::Tempo) {
            tempos.push_back({ev.tick, ev.order, ev.tempo_us});
        }
    }
    std::sort(tempos.begin(), tempos.end(), [](const Tempo& a, const Tempo& b) {
        if (a.tick != b.tick) return a.tick < b.tick;
        return a.order < b.order;
    });
    std::vector<Tempo> collapsed;
    for (const auto& t : tempos) {
        if (!collapsed.empty() && collapsed.back().tick == t.tick) {
            collapsed.back() = t;
        } else {
            collapsed.push_back(t);
        }
    }

    std::vector<TimedEvent> result;
    result.reserve(smf.events.size());
    uint64_t cur_tick = 0;
    double cur_sec = 0.0;
    size_t ti = 0;
    uint32_t tempo = collapsed.empty() ? 500000 : collapsed[0].us;
    const double denom = static_cast<double>(smf.division) * 1000000.0;
    for (const auto& ev : smf.events) {
        while (ti + 1 < collapsed.size() && collapsed[ti + 1].tick <= ev.tick) {
            const auto& next = collapsed[ti + 1];
            cur_sec += static_cast<double>(next.tick - cur_tick) *
                       static_cast<double>(tempo) / denom;
            cur_tick = next.tick;
            tempo = next.us;
            ++ti;
        }
        const double sec = cur_sec + static_cast<double>(ev.tick - cur_tick) *
                                       static_cast<double>(tempo) / denom;
        result.push_back({sec});
    }
    return result;
}

}  // namespace sxg
