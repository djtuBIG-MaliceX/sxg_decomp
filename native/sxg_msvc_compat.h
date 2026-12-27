// Compatibility definitions for MSVC CRT/compiler helpers used by the
// mechanically translated PVL/SG cores.  The generated cores came from the
// 32-bit Win9x VxDs and use a few MSVC spellings; keep the portability
// shims here rather than scattering #ifdefs through the translated code.
#pragma once

#include <fenv.h>
#include <stdint.h>

#if !defined(_MSC_VER)

// MSVC floating-point control word masks/values.
#ifndef _MCW_PC
#define _MCW_PC 0x00030000u
#endif
#ifndef _PC_24
#define _PC_24 0x00000000u
#endif
#ifndef _PC_53
#define _PC_53 0x00010000u
#endif
#ifndef _PC_64
#define _PC_64 0x00020000u
#endif
#ifndef _MCW_RC
#define _MCW_RC 0x00000300u
#endif
#ifndef _RC_NEAR
#define _RC_NEAR 0x00000000u
#endif
#ifndef _RC_DOWN
#define _RC_DOWN 0x00000200u
#endif
#ifndef _RC_UP
#define _RC_UP 0x00000100u
#endif
#ifndef _RC_CHOP
#define _RC_CHOP 0x00000300u
#endif

#if defined(__i386__) || defined(__x86_64__)
static inline unsigned short sxg_x87_cw_read(void) {
    unsigned short cw = 0;
    __asm__ __volatile__("fnstcw %0" : "=m"(cw));
    return cw;
}
static inline void sxg_x87_cw_write(unsigned short cw) {
    __asm__ __volatile__("fldcw %0" : : "m"(cw));
}
#endif

// Approximate MSVC _controlfp using the C99 floating-point environment plus
// the x87 control word on x86.  The SG core uses this only to save/restore
// precision and rounding around its render call.
static inline unsigned int sxg_controlfp(unsigned int newval,
                                          unsigned int mask) {
    const int round = fegetround();
    unsigned int old_rc = _RC_NEAR;
    if (round == FE_DOWNWARD) old_rc = _RC_DOWN;
    else if (round == FE_UPWARD) old_rc = _RC_UP;
    else if (round == FE_TOWARDZERO) old_rc = _RC_CHOP;
    unsigned int old_pc = _PC_24;
#if defined(__i386__) || defined(__x86_64__)
    const unsigned short cw = sxg_x87_cw_read();
    const unsigned int pc = (cw >> 8) & 3u;
    if (pc == 2u) old_pc = _PC_53;
    else if (pc == 3u) old_pc = _PC_64;
#endif
    if (mask & _MCW_RC) {
        const unsigned int rc = newval & _MCW_RC;
        int target = FE_TONEAREST;
        if (rc == _RC_DOWN) target = FE_DOWNWARD;
        else if (rc == _RC_UP) target = FE_UPWARD;
        else if (rc == _RC_CHOP) target = FE_TOWARDZERO;
        (void)fesetround(target);
#if defined(__i386__) || defined(__x86_64__)
        unsigned short updated = sxg_x87_cw_read();
        unsigned int x87rc = 0u;
        if (rc == _RC_DOWN) x87rc = 1u;
        else if (rc == _RC_UP) x87rc = 2u;
        else if (rc == _RC_CHOP) x87rc = 3u;
        updated = (unsigned short)((updated & ~0x0C00u) | (x87rc << 10));
        sxg_x87_cw_write(updated);
#endif
    }
    if (mask & _MCW_PC) {
#if defined(__i386__) || defined(__x86_64__)
        const unsigned int pc = (newval & _MCW_PC) >> 16;
        unsigned short updated = sxg_x87_cw_read();
        unsigned int x87pc = 3u;
        if (pc == 0u) x87pc = 0u;
        else if (pc == 1u) x87pc = 2u;
        updated = (unsigned short)((updated & ~0x0300u) | (x87pc << 8));
        sxg_x87_cw_write(updated);
#endif
    }
    return old_pc | old_rc;
}

#define _controlfp sxg_controlfp
#endif
