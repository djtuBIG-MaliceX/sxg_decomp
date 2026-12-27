/* Scalar-equivalent PVL core used as a runtime fallback on CPUs without
 * SSE2. The generated core is compiled a second time with all entry points
 * prefixed by sxg_pvl_scalar_prefix.h so both ISA variants can coexist. */
#include "sxg_pvl_scalar_prefix.h"
#if defined(_MSC_VER) && defined(_M_IX86)
// Avoid native MMX/x87 register mixing on 32-bit MSVC CPU fallback builds.
#define SIMDE_NO_NATIVE 1
#endif
#define PVL_FORCE_SCALAR 1
#include "sxg_pvl_core.c"
