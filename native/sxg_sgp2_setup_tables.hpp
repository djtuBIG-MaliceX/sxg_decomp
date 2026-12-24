// SGP2 setup level/pan tables extracted from the SGP2.DLL engine data.
#pragma once

#include <cstdint>

namespace sxg::sgp2 {

// Pan attenuation table at VA 0x100651F8 (flat table centered on index 64).
inline constexpr uint8_t kSgp2PanAttenuation[128] = {
    8u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
    0u, 0u, 1u, 1u, 1u, 1u, 1u, 1u, 1u, 1u, 1u, 1u, 1u, 1u, 2u, 2u,
    2u, 2u, 2u, 2u, 2u, 2u, 3u, 3u, 3u, 3u, 3u, 3u, 4u, 4u, 4u, 4u,
    4u, 4u, 5u, 5u, 5u, 5u, 5u, 6u, 6u, 6u, 6u, 7u, 7u, 7u, 7u, 8u,
    8u, 8u, 9u, 9u, 9u, 10u, 10u, 10u, 11u, 11u, 11u, 12u, 12u, 12u, 13u, 13u,
    14u, 14u, 15u, 15u, 16u, 16u, 17u, 17u, 18u, 18u, 19u, 19u, 20u, 21u, 21u, 22u,
    23u, 23u, 24u, 25u, 26u, 27u, 27u, 28u, 29u, 30u, 31u, 32u, 34u, 35u, 36u, 37u,
    39u, 41u, 42u, 44u, 46u, 48u, 51u, 53u, 57u, 60u, 64u, 69u, 76u, 86u, 102u, 255u,
};

}  // namespace sxg::sgp2
