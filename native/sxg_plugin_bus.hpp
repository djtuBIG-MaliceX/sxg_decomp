// Four-plane plugin output bus for PVL (PolyVL) and SG (Speech Generation).
//
// Portable PVL/SG engines render four stereo planes at 44.1 kHz:
//   0 = dry, 1 = reverb send, 2 = chorus send, 3 = variation send.
// Planes are accumulated in int32 so several simultaneous PVL voice engines
// plus the SG engine can be summed without clipping before the base engine
// converts and clamps them into its own effect chain.
#pragma once

#include <array>
#include <cstdint>

namespace sxg {

constexpr int kPluginBusMaxFrames = 4096;
constexpr int kPluginBusMaxSamples = kPluginBusMaxFrames * 2;
constexpr int kPluginBusPlaneCount = 4;

struct PluginBus {
    // Number of 44.1 kHz output frames present in each plane.
    int frames = 0;
    // Interleaved stereo samples per plane: [frame * 2 + channel].
    std::array<std::array<int32_t, kPluginBusMaxSamples>, kPluginBusPlaneCount>
        plane{};

    void clear() {
        frames = 0;
        for (auto& p : plane) {
            p.fill(0);
        }
    }
};

inline int16_t plugin_bus_clamp(int32_t value) {
    if (value > 32767) {
        return 32767;
    }
    if (value < -32768) {
        return -32768;
    }
    return static_cast<int16_t>(value);
}

inline int32_t plugin_divide_round_3(int32_t value) {
    if (value >= 0) {
        return (value + 1) / 3;
    }
    return -((-value + 1) / 3);
}

// Converts one plugin plane from 44.1 kHz to the base engine's internal 3/4
// rate (33.075 kHz at 44.1 kHz output). Matches CompositeEngine's 4->3
// polyphase linear downsample used by the original-driver command-20 path.
inline void downsample_plugin_plane_4_to_3(
    const std::array<int32_t, kPluginBusMaxSamples>& input, int frames,
    int16_t* output) {
    const int groups = frames / 4;
    for (int group = 0; group < groups; ++group) {
        const int32_t* x0 = input.data() + (group * 4 + 0) * 2;
        const int32_t* x1 = input.data() + (group * 4 + 1) * 2;
        const int32_t* x2 = input.data() + (group * 4 + 2) * 2;
        const int32_t* x3 = input.data() + (group * 4 + 3) * 2;
        int16_t* y0 = output + (group * 3 + 0) * 2;
        int16_t* y1 = output + (group * 3 + 1) * 2;
        int16_t* y2 = output + (group * 3 + 2) * 2;
        for (int channel = 0; channel < 2; ++channel) {
            y0[channel] = plugin_bus_clamp(x0[channel]);
            y1[channel] = plugin_bus_clamp(
                plugin_divide_round_3(2 * x1[channel] + x2[channel]));
            y2[channel] = plugin_bus_clamp(
                plugin_divide_round_3(x2[channel] + 2 * x3[channel]));
        }
    }
}

}  // namespace sxg
