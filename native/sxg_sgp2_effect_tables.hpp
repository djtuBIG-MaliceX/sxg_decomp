// SGP2 effect/controller tables extracted from SGP2.OLD.
#pragma once

#include <cstdint>

namespace sxg::sgp2 {

// Part effect-send attenuation for controller values 0..127:
// byte_100697D0[byte_10063460[value]] (byte_10063460[x] = min(255, 2*x)).
// The Q12 bus attenuation is this value << 12; 255 mutes the send.
inline constexpr uint8_t kSgp2SendAttenuation[128] = {
    255, 112, 96, 87, 80, 75, 71, 67, 64, 61, 59, 57, 55, 53, 51, 50,
    48, 47, 45, 44, 43, 42, 41, 40, 39, 38, 37, 36, 35, 34, 34, 33,
    32, 31, 31, 30, 29, 29, 28, 27, 27, 26, 26, 25, 25, 24, 24, 23,
    23, 22, 22, 21, 21, 20, 20, 19, 19, 19, 18, 18, 17, 17, 17, 16,
    16, 16, 15, 15, 15, 14, 14, 14, 13, 13, 13, 12, 12, 12, 11, 11,
    11, 11, 10, 10, 10, 9, 9, 9, 9, 8, 8, 8, 8, 7, 7, 7,
    7, 6, 6, 6, 6, 5, 5, 5, 5, 4, 4, 4, 4, 4, 3, 3,
    3, 3, 3, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 0, 0, 0,
};

// XG Effect1 block defaults (VA 0x1008FD68, 128 bytes) loaded by
// sub_1002C9F0 on GM/XG/GS reset.  Offsets 0/1 are the Effect1 type
// MSB/LSB, 32/33 the Effect2 (chorus) type, 64/65 the Effect3 type.
inline constexpr uint8_t kSgp2Effect1Defaults[128] = {
    1, 0, 18, 10, 8, 13, 49, 0, 0, 0, 0, 127, 64, 64, 0, 0,
    0, 4, 52, 8, 64, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    65, 0, 6, 54, 77, 106, 0, 28, 64, 46, 64, 127, 64, 64, 0, 0,
    48, 64, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    5, 0, 26, 5, 13, 3, 39, 8, 39, 8, 0, 74, 0, 127, 0, 10,
    0, 0, 0, 0, 0, 32, 64, 64, 0, 0, 0, 127, 64, 64, 64, 64,
    64, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 60, 28, 64, 46, 64, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

// byte_1008FE10: Effect1 type MSB 0..4, LSB 0..9 -> internal algorithm ID.
inline constexpr uint8_t kSgp2Effect1TypeMap[50] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 2, 1, 1, 1, 1, 16, 17, 1, 1,
    3, 4, 5, 3, 3, 13, 14, 15, 3, 3,
    6, 7, 6, 6, 6, 6, 6, 6, 6, 6,
    8, 8, 8, 8, 8, 8, 8, 18, 8, 8,
};

// byte_1008FDE8: Effect1 type MSB 16..19, LSB 0..9 -> internal algorithm ID.
inline constexpr uint8_t kSgp2Effect1TypeMapHigh[40] = {
    9, 9, 9, 9, 9, 9, 9, 9, 9, 9,
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
};

// byte_1008FE44: Effect2 (chorus) type MSB 0x41..0x43, LSB 0..9 -> ID.
inline constexpr uint8_t kSgp2Effect2TypeMap[30] = {
    1, 2, 3, 15, 16, 17, 18, 19, 12, 1,
    4, 5, 6, 4, 4, 4, 4, 4, 13, 4,
    7, 8, 7, 7, 7, 7, 7, 20, 14, 7,
};

}  // namespace sxg::sgp2
