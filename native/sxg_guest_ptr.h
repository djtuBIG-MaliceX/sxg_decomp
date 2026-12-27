// Pointer token bridge for the 32-bit-order reconstructed PVL/SG cores.
//
// Those cores retain 32-bit pointer fields from the original VxD images.
// Low-memory hosts map the arenas below 4 GiB so those fields remain native
// addresses.  macOS arm64 reserves the whole low 4 GiB in every process
// (XNU's hard __PAGEZERO), so it uses the high-address guest-base mode
// instead.  On that platform function pointers and non-arena pointers travel
// through this shared token registry.
#pragma once

#include <stdint.h>

#if defined(SXG_FORCE_HIGH_ARENA) || \
    (defined(__APPLE__) && (defined(__aarch64__) || defined(__arm64__)))
#define SXG_HIGH_ARENA 1
#else
#define SXG_HIGH_ARENA 0
#endif

// High-arena builds place each mapping's guest address in the positive
// 32-bit range [0x10000000, 0x80000000 - size). Function and non-arena
// pointers use tokens starting at 0x80000000 so the two ranges never overlap.
#define SXG_POINTER_TOKEN_BASE 0x80000000u
#define SXG_POINTER_TOKEN_LIMIT 0xC0000000u

#ifdef __cplusplus
extern "C" {
#endif

uint32_t sxg_pointer_token_encode(const void* pointer);
void* sxg_pointer_token_decode(uint32_t token);

#ifdef __cplusplus
}
#endif
