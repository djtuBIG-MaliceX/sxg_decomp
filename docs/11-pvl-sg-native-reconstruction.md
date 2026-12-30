# PVL / SG portable native reconstruction ledger

Status: **DONE** for the portable PVL/SG cores, native router, bus injection,
config/CLI switches, and reference/plugin parity tests described below.
The original 32-bit plugin path remains the reference oracle for full-corpus
differential runs.

The existing 32-bit VxD runtime wrappers in `original/sxg_pvl_engine.*`,
`original/sxg_sg_engine.*`, and `original/sxg_plugin_engine.*` remain the
reference oracle path used for differential tests. They are not the portable
reimplementation.

## Inputs and evidence

| Artifact | SHA-256 | Role |
|---|---|---|
| `xg9x/Sxgpvknl.vxd` | `308c43dbc35fc8ae06a4cbf4b76276af1a00121773c43b137c3b433b698abcfd` | PolyVL VxD (`SVL Ver.0.20d`), LE image |
| `xg9x/sxgsgknl.vxd` | `e096c887c5b0492a0a0e205890933fbf5bcd259b102a8eddcfa3ed1cfe0154fa` | Speech Generation VxD, LE image |
| `xg9x/Sxgpv.dll` | — | User-mode VL plugin table/editor DLL |
| `D:/Music/MIDIs/pvl/` | — | `vl_songs/`, `pvl_songs/`, `sg_songs/`, `awm_songs/` test corpus |

IDA 9.5 decompilation exports (local scratch, ignored):

- `.work/ida/pvl_c/` — 770/771 functions decompiled (20 MB). IDA base
  `0xc0000000`; image offset = `EA - 0xc0000000`.
- `.work/ida/sg_c/` — 546/546 functions decompiled (387 KB). The SG IDA
  database loaded LE objects with 4 KiB alignment; map to the real 1 MB
  object layout:
  - object 0 (offset `< 0x7fc`): `EA = 0xc0000000 + offset`
  - object 1 (`0x100000 <= offset < 0x1b0000`):
    `EA = 0xc0001000 + (offset - 0x100000)`
  - object 2 (`offset >= 0x200000`): `EA = 0xc0055000 + (offset - 0x200000)`

The 32-bit VxD wrapper offsets in `original/sxg_pvl_engine.cpp` and
`original/sxg_sg_engine.cpp` refer to the true 1 MB-aligned image layout.

## Port architecture (target)

- `native/sxg_pvl_engine.*`: portable PVL engine, mode/state/MIDI/SysEx,
  render to four stereo S16 planes at 44.1 kHz.
- `native/sxg_sg_engine.*`: portable SG engine, mode/state/MIDI/SysEx,
  render to four stereo S16 planes at 44.1 kHz.
- `native/sxg_plugin_composite.*`: routing/composition layer matching
  `original/sxg_plugin_engine.cpp` (VL bank MSB 33/81/97, voice assignment,
  SG model 0x5D route mask, setup history replay, retain-XG release logic).
- `native/sxg_config.*`: `[native]` enable/disable keys for PVL and SG plus
  driver/data paths, with CLI overrides in `sxg_native_play`.
- Bus injection into the selected base engine (`NativeEngine` or
  `Sgp2Engine`) to reuse its effects chain.

## Deliverable checklist

| Item | State | Notes |
|---|---|---|
| IDA decompilation export tooling | DONE (local) | Batch scripts in `.work/ida/export.py` |
| PVL layout map | DONE | `.work/analysis/pvl_layout.md` |
| SG layout map | DONE | `.work/analysis/sg_layout.md` |
| Native integration map | DONE | `.work/analysis/native_integration.md` |
| Portable PVL engine | DONE | `native/sxg_pvl_core.c`, `sxg_pvl_engine.*`, `sxg_pvl_simd.h`, `sxg_pvl_data.inc`; reference note sequence bit-exact |
| Portable SG engine | DONE | `native/sxg_sg_core.c`, `sxg_sg_engine.*`, `sxg_sg_data.inc`; previously verified bit-exact |
| NativeEngine bus injection | DONE | `PluginBus` injected before effects (internal 3/4 rate at a 44.1 kHz engine clock, one-for-one at other output rates); scale calibrated to command-20 output |
| Sgp2Engine bus injection | DONE | plane 0 dry, planes 1/2 into the Effect1 reverb/chorus inputs, plane 3 folded into dry at `kPluginVariationToDryGain` because SGP2 has no variation chain; SGP2 base voices use the reference 4.0 level-to-gain scale to match SGP2.OLD |
| Composite routing in `sxg_native_play` | DONE | `sxg_plugin_router.*`: eight one-voice PVL engines, allocator, SysEx voice assignment, setup replay/warm-up, reset, SG lazy setup/route mask, hold/sustain forwarding |
| `config.ini` native PVL/SG switches | DONE | `[native] pvl/sg` default `true` in code and checked-in `config.ini`; `sxg_native_play` `--pvl`/`--no-pvl`, `--sg`/`--no-sg`; CLAP/VST2 load the same keys through `PluginInstance`; cores clock at 44.1 kHz and are resampled to the host rate |
| Equivalence tests vs `sxg_original_play` | DONE | Catch2 tests plus reference note-sequence hash, simple/chord/multi-channel PVL and SG player comparisons below |

## Findings log

### 2026-12-27 initial mapping

- PVL code segment (`LCOD`) spans `0xc0000000`–`0xc01af000`; 770 analyzed
  functions totaling about 231 KB of code. PVL has a single LE object
  (`0x1aee3c` bytes) mapped at image offset 0.
- SG VxD contains 3 LE objects (`0x7fc`, `0x53dba`, `0x5c`) with 1 MB object
  alignment in the real loader (`0x20005c` total image). 546 analyzed
  functions totaling about 72 KB of code.
- SG strings identify a formant synthesizer API (`ssgSetFormantNumber`,
  `ssgSetFormantFrequency`, `ssgSetFormantLevel`, `ssgSetFormantBandWidth`,
  `ssgSetFormantSkirt`, `ssgSetFormantResonance`, `ssgSetWave`,
  `ssgSetEgInt`, `ssgSetPanInt`, `ssgSetMultiInt`).
- Initial entrypoint verification (SG):
  - `_ControlDispatcher` `0xc000021e` (offset `0x21e`)
  - SG dispatcher `0xc00429f8` (offset `0x1419f8`)
  - `vfmOpen` `0xc0044699` (offset `0x143699`), `vfmClose` `0xc00447d5`
  - `processEvents` `0xc0043109` (offset `0x142109`)
  - `acceptsMidiChannel` `0xc005164e` (offset `0x15064e`)
  - `sgEnable` `0xc004a11d` (offset `0x14911d`)
  - render host bridge `0xc00470f9` (offset `0x1460f9`)
- Initial entrypoint verification (PVL):
  - critical init `0xc0171860` (offset `0x171860`)
  - device init `0xc0171870` (offset `0x171870`)
  - command dispatcher `0xc0171910` (offset `0x171910`)
  - render-state init `0xc016d121` (offset `0x16d121`, `unkserv_2`)

### 2026-12-27 portable PVL/SG native reconstruction (DONE)

- PVL mechanical C core (`native/sxg_pvl_core.c`) is generated from the
  validated 32-bit try-core and cleaned of debug hooks/trace counters.
  Arena-embedded pointer fields remain 32-bit; C function pointers are routed
  through low executable thunks (`sxg_low_arena.hpp:low_function_thunk`) on
  low-address builds and through token IDs (`sxg_guest_ptr.*`) on high-address
  builds.
- 64-bit portability details:
  - On low-address x86/x64, AArch64, and other 64-bit hosts public core entry
    points execute on a 4 MiB stack allocated below 4 GiB. On Windows x64 the
    trampoline also swaps TEB `StackBase`/`StackLimit` while switched because
    MSVC `__chkstk` probes from the TEB limit; on Linux AArch64 a native
    assembly trampoline switches to the low stack; on Windows ARM64 the
    trampoline is generated as low-memory AAPCS64 code. 32-bit hosts
    (including ARMv7) pass their 32-bit pointers directly without a low-stack
    switch. High-address builds disable the low stack and call entry points
    directly with full-width native pointers.
  - Each `PvlEngine` has its own 4 MiB arena (low-address on x86/x64 and other
    low-arena hosts; high-address with a 32-bit guest base on Apple Silicon).
    Core globals are rebound on each call (`pvl_arena_enter`/`pvl_arena_leave`)
    so multiple PVL voice engines can coexist; `off_C00E4230` is kept in a
    native-width shadow and synchronized with the arena field.
  - On Intel macOS x64, 64-bit Mach-O executables default to a 4 GiB
    `__PAGEZERO`, leaving no address space below 4 GiB for the arenas. The
    root `CMakeLists.txt` passes `-Wl,-pagezero_size,0x1000` to Intel macOS
    executables so the low arena and low stack mappings succeed.
  - On Apple Silicon macOS ARM64, XNU enforces the 4 GiB `__PAGEZERO`, so
    low-address mappings are impossible. `SXG_HIGH_ARENA` (selected
    automatically for Apple arm64, or by `-DSXG_FORCE_HIGH_ARENA` for local
    testing) maps each PVL/SG arena above 4 GiB and uses the mapping's low 32
    bits as the guest base. On Apple platforms `allocate_low_arena` reserves
    the range with `mach_vm_allocate(VM_FLAGS_FIXED)` while scanning 4 GiB
    address bands and low-32 offsets, because XNU does not reliably honor
    non-fixed `mmap` hints and macOS 26 leaves much of the 64 GiB..448 GiB
    range unmappable. It validates the base to stay in
    `[0x10000000, 0x80000000 - size)`, so all guest addresses are positive
    32-bit values and never collide with the pointer-token range at
    `0x80000000..0xC0000000`. Guest pointers are translated through
    `pvl_host_ptr`/`pvl_guest_ptr` and `sg_host_ptr`; PVL function tables use
    the shared `sxg_guest_ptr.*` token registry. This runs PVL and SG natively
    on Apple Silicon without Rosetta or emulation.
  - SSE/MMX subset in `native/sxg_pvl_simd.h` uses hardware SSE/MMX/SSE2 on
    x86/x64 and keeps the scalar fallback for other architectures. The
    generated-B wrapper sets MXCSR `0xbfa0` (round-down + FTZ) around the
    kernel and restores the host MXCSR; scalar A/kernel blocks keep the
    nearest/53-bit rounding guards that match the original x87 code.
- Data-only image relocation: the packaged PVL data image intentionally zeroes
  text/code ranges, but several non-code lookup tables and table metadata live
  inside those ranges and are read by the reconstructed C. `sxg_pvl_data.inc`
  now carries `pvl_data_patches` (17 small regions, including
  `0x18638e`/`0x187698`/`0x18e5bd`, the `0x1a09xx`-`0x1a1axx` parameter
  tables, and the `0xe8544`/`0xf2088` table metadata) applied after image
  inflate. These are data constants only, not executable code.
- Reference note sequence (bank 81/LSB 112/program 21, voice assignment
  `F0 43 10 4C 70 00 00 02 F7`, note 69 velocity 100, 256-frame warm-up plus
  8 render quanta) is bit-exact in the portable engine:
  - note 0 plane0 `peak=2 nz=158 hash=859d8eaf`; plane1 `peak=1 nz=156 hash=249990a9`
  - note 7 plane0 `peak=317 nz=510 hash=5ad026db`; plane1 `peak=139 nz=510 hash=0fec7545`
  This is enforced by `tests/plugin_test.cpp`.
- PVL routing parity: a single polyphony-8 `PvlEngine` is **not** equivalent
  to the original eight one-voice engines for explicit multi-voice
  assignments (the original per-engine SysEx remapping makes engine *n* play
  voice 0 on canonical channel 2). `sxg_plugin_router.*` now ports the
  original `VlVoiceAllocator`, per-voice engine pool, setup history replay,
  channel/voice SysEx remapping (`0x08/0x09` part and `0x70/0x00` assignment),
  reset/reassignment re-arming, CC120/123 release, stale-XG note release
  forwarding, and silent 256-frame warm-up on engine creation/reassignment.
- Plugin bus calibration: original command-20 external bus planes enter the
  base ring at S16 scale, not voice `S16/4` scale. `kPluginBusToRingScale`
  was corrected from `0.25` to `1.0`; against original plugin playback on a
  single VL note this matched RMS/peak (333.6 vs 335.3, peak 2741 vs 2752,
  waveform correlation 0.9968 at -2 sample lag). Multi-voice chord and
  multi-channel plugin-only tests matched at correlation 0.9975-0.9997.
  Plugin-mode offline dispatch now applies block events at the block end like
  the original player, removing an extra 512-frame latency block.
- SG parity: `SG_koi.MID` 10 s render against `sxg_original_play --sg`
  matched at RMS 1446 vs 1498, peak 7458 vs 7856, waveform correlation 0.9910
  at -2 sample lag; SG lazy configuration, setup replay, route mask, and base
  note suppression are implemented in `sxg_plugin_router.*`.
- SGP2 composition smoke-tested with `sxg_native_play --pvl` using the
  S-YXG2006LE metadata/wave pair; PVL dry/reverb/chorus planes enter the
  SGP2 Effect1 chain and plane 3 (variation) is folded into the dry path
  because SGP2 has no variation effect. SGP2 base voices/effect sends use the
  reference 4.0 level-to-gain scale (folded into the setup voice gain; earlier
  calibrated as 0.8 before bus injection), matching the original `SGP2.OLD`
  output level (6 s RMS ratios 0.947/0.971/1.017/1.075 on
  SG_koi/SG_mura/AlienAtk/ExprWay) while preserving PVL/SG bus level.
- Catch2 coverage: `tests/plugin_test.cpp` checks the exact PVL reference
  note hash and `PluginRouter` VL voice assignment/base-note suppression/reset;
  `tests/config_test.cpp` checks `[native]` vs `[original]` `pvl`/`sg` scoping.
- SysEx routing follow-up (see `docs/12-xg-sysex-ledger.md`): `PluginRouter`
  (and the original `CompositeEngine` harness) now track XG Multi Part bank
  MSB/LSB, receive channel, and Receive Bank Select from SysEx, and reset
  routing/VL playback using the shared `is_reset_sysex` classifier. A VL bank
  selected with `08 02 01/02/03` produces output bit-identical to the
  CC0/32+PC path in both routers, and GM Reset/All Parameter Reset no longer
  leave stale VL routing behind. `tests/plugin_test.cpp` covers both paths
  plus reset/receive-switch enables.

### 2026-12-27 signedness fixes, bus calibration, and final PVL/SG verification

- PVL core signedness is now aligned with the IDA global types: all 66
  `char[]` tables are `int8_t` and all 32 `__int16[]` tables are `int16_t`
  (including `word_C00F2FB8`/`word_C00F2FBA` clamp bounds and `byte_C00EAC68`
  LFO waveform). This fixed the CC74 signed-range clamp and CC1 LFO wrap;
  `CC1=30` direct core audio is bit-exact for 24 blocks.
- The external bus enters all four planes at `kPluginBusToRingScale = 1.0`.
  A uniform 2x variation-plane multiplier was tested and removed after
  `Dinojung` (whose PVL output is legitimately all plane 3: both original and
  native `plane_peek` report `peaks 0 0 0 8951`) doubled in RMS/peak.
- Final parity evidence:
  - Pure PVL `E_Kleine.MID`: corr 0.9965@-2 (RMS 1848.2/1862.1); CC91=0
    0.9969@-2; isolated channels 0..3 0.9961-0.9991.
  - Filtered PVL/VL corpus (8 s): 0.9944-0.9998 for Dinojung, A11, Kavaller,
    T11, VLJzAcid, ExprWay, GRPlayer, GrayTide, NStrangr, Taiga, VLTechno,
    Virtual; BlkHole 0.9787, Oxygen 0.9888.
  - Residual: Tableaux 0.9292 and Wiene 0.9401 (both XG variation family 3,
    `render_mode2_var_2ec20` base chain); `CC94=0` variants match at
    0.994-0.999, and family-2 Dinojung matches at 0.9998.
  - SG full render: koi 0.9897, mura 0.9653, umi 0.9849, yuki 0.9983.
  - Config-driven enable (`[native] pvl=true sg=false`) is bit-identical to
    CLI `--pvl --no-sg`; combined `--pvl --sg` smoke is non-silent with RMS
    19.8 vs 20.0.
- Catch2 after final edits: 5/5 test binaries pass (`ctest -C Release`).
- Root `config.ini` now defaults `[native] pvl = true` and `sg = true`
  (documented in `README.md` and `docs/07-emulator-cli.md`); explicit
  `--no-pvl`/`--no-sg` continue to override the file.
- `PluginInstance` (`sxg_plugin_core.*`, shared by CLAP and VST2) now reads
  `[native] pvl`/`sg` from the discovered `config.ini`, defaults both to
  enabled when no config key is present, routes MIDI/SysEx through
  `PluginRouter`, and mixes `PluginBus` into `NativeEngine` or `Sgp2Engine`.
  Host sample rates other than 44.1 kHz fall back to the base engine path.

- Disabled-plugin fallback check (`E_Kleine.MID`, 8 s): with
  `[native] pvl=false, sg=false` the shared plugin core produced standard XG
  AWM2 output (RMS 3415.5, peak 23090), matching the non-silent fallback from
  `sxg_native_play --no-pvl --no-sg` (RMS 3235.1, peak 22852) and
  `sxg_original_play --no-pvl --no-sg` (RMS 3526.9, peak 24120). Default
  enabled plugin output used the PVL path (RMS 2051.0, peak 17363).

### 2026-12-27 plugin-host cadence and Linux portability

- `PluginRouter::render_bus` buffers PVL output in its 256-frame render
  cadence and slices it to arbitrary host block sizes; `PluginInstance` keeps
  NativeEngine in fast-MIDI host mode so arbitrary CLAP/VST2 host blocks do
  not hit NativeEngine's 512-frame legacy block alignment. Standalone
  `sxg_native_play` still defaults to `fast_midi=false` plugin-mode blocks.
- With a 512 host block, CLAP/VST2 `PluginInstance` now matches standalone
  plugin-mode output bit-identically (`E_Kleine.MID` correlation 1.0 at lag 0);
  Dinojung matches at 0.995, and AWM-only `AlienAtk.MID` plugin-on/off aligned
  correlation is 0.99955.
- Linux portability: added `native/sxg_msvc_compat.h`, scalar SIMD MXCSR
  stubs, PVL prototype/cast fixes, and CMake non-MSVC C compatibility flags;
  Debian Linux x86 Release builds and Linux x64 tests (5/5) pass in WSL.

### 2026-12-27 32-bit PVL ABI and MSVC x86 SIMD fallback

- 32-bit x86 PVL now uses direct function pointers and 32-bit calling
  arguments in the low-arena shim; `low_function_thunk` no longer returns 0
  on x86. MSVC x86 uses the scalar-equivalent SIMD fallback to avoid
  MMX/x87 register-state mixing in the generated kernels, and the x87
  control word is mirrored by `pvl_apply_cw`. Reference note hashes pass on
  Windows x86 and x64.

### 2026-12-27 runtime ISA fallback, SIMDe, and baseline FP flags

- `sxg_pvl_engine.cpp` selects a `PvlApi` table at runtime from CPUID
  (SSE2 present -> `pvl_*` hardware core; absent -> `pvl_scalar_pvl_*` core).
  `native/sxg_pvl_core_scalar.c` compiles the generated core a second time
  with `PVL_FORCE_SCALAR` and a generated prefix header; build output keeps
  both copies in `sxg_native_core`.
- The scalar/portable SIMD path uses SIMDe (`extern/simde`) for vector
  arithmetic and lane helpers, with explicit FTZ and `nearbyintf`
  round-down conversion to preserve the PVL reference hashes without native
  SSE. MSVC x86 scalar fallback also builds with `SIMDE_NO_NATIVE` to prevent
  native MMX/x87 register mixing; the hardware path retains the custom
  `pvl_m64` SSE2 hybrid.
- Non-MSVC x86_64 builds use `-march=x86-64 -ffp-contract=off`, preventing
  newer Ubuntu/GCC default tuning or FMA contraction from changing PVL
  sample hashes while keeping the runtime SSE2 check for 32-bit x86.
- SGP2 plugin send calibration (superseded by the 2026-12-27 effect-routing
  entry below): plane1/plane2 sends were folded into the dry bus with
  `kPluginSendToDryGain = 3.5` (plane0/plane3 unity), bringing
  `E_Kleine.MID` SGP2 PVL RMS to 1862.3 vs NativeEngine 1865.6 while keeping
  Dinojung/VL patches non-silent.

### 2026-12-27 plugin effect routing and host-rate output

Two defects made PVL/SG unusable in the plugin builds; both are fixed.

- SGP2 dropped the effect sends. `Sgp2Engine` folded planes 1/2 into dry at
  `kPluginSendToDryGain = 3.5`, so a PVL part in the SGP2 backend had no
  reverb/chorus while `NativeEngine` (which writes plane *k* into ring slice
  *k*) did. Ground truth from the original driver: `sxg_original_play --pvl` on
  the PVL-only `E_Kleine.MID` changes RMS by a factor of `0.604` between the
  default render and `--no-reverb --no-chorus`, so planes 1/2 drive Effect1
  there too. `native/sxg_sgp2_engine.cpp` now adds plane 1 to the Effect1
  reverb input (mono fold `0.5 * (l + r)`, matching the voice sends), plane 2 to
  both chorus inputs, and keeps only planes 0 and 3 in dry. Wet/dry tail ratio
  after a burst is `0.0091` for the SGP2 plugin bus vs `0.0089` for
  `NativeEngine`, and exactly `0.0` with Effect1 off, so the tail is the
  effect return. Base-instrument CC91/CC93 send math and the setup voice gain
  scale are untouched; only the external bus block changed.
- Bus scale: `kPluginToNormalized = 4.0 / 32768.0` (S16 bus against S16/4 voice
  samples, mirroring `kPluginBusToRingScale`) replaces the old unity/3.5 mix,
  which is what restored loudness parity once the fold was removed (`E_Kleine`
  SGP2 vs `sxg_original_play --pvl` RMS ratio `1.003`, correlation `0.861`;
  the `NativeEngine` path is `1.007` / `0.957`).
- Plane 3 is the only plane SGP2 cannot send anywhere, and folding it at full
  bus level was `3.4`x too loud for plane-3-dominant patches: a per-plane
  survey (`pvl_plane_energy` against `PluginRouter`) shows Dinojung's PVL
  output is entirely plane 3 (mean-abs `1746`, other planes `0`) while
  A11/Kavaller/T11/VLJzAcid put most energy in planes 0/1. `kPluginVariationToDryGain
  = 1.0 / 3.4` puts Dinojung at RMS ratio `1.071` and correlation `0.959`
  against the original (was `3.41` / `0.916`) and leaves the plane-0/1 songs in
  their previous `0.72`..`1.0` band; the residual spread there tracks SGP2's
  quieter Effect1 return, not the bus scale.
- Plugin parts were silently absent in any host that did not run at 44.1 kHz:
  `PluginInstance::configure_plugins` gated the router on a sample-rate check,
  so a 48 kHz CLAP/VST2 host left `plugins_ == nullptr` and VL-bank channels
  (which have no capital-tone equivalent) rendered nothing. The cores stay on
  their fixed 44.1 kHz clock and `PluginRouter::render_bus` now linearly
  resamples the four planes to `Options::output_rate_hz`, retiring consumed
  source frames from a carry-over deque; the hard gate is gone and only the
  core clock remains fixed. A 32-bit `PluginInstance` probe at 48 kHz goes from
  RMS `0.0` to `751.8` (XG banks) / `836.0` (SGP2 banks) against `811.0` /
  `807.8` at 44.1 kHz, and the standalone 44.1 kHz renders are byte-identical
  to before (`md5 f7dcef3537e532714ce5002755f2b109`).
- `tests/plugin_test.cpp` adds a host-rate case that renders two seconds at
  both 44.1 kHz and 48 kHz through `PluginRouter` and requires the resampled
  plane energy to stay within `[0.5x, 2x]` of the native-clock figure; an early
  version of the resampler kept a negative read position and produced a silent
  bus that only this level window catches.

### 2026-12-27 Linux ARM (AArch64/ARMv7) cross-build support

- Added `cmake/toolchains/linux-aarch64.cmake` and
  `cmake/toolchains/linux-armv7.cmake` plus nightly CI jobs that cross-compile
  the portable native tools and CLAP plugin with the Debian/Ubuntu cross
  toolchains and multiarch ALSA packages. The jobs run native-only
  (`-DSXG_BUILD_TESTS=OFF`) and verify the ELF architectures without an
  emulator.
- The root `CMakeLists.txt` now adds `original/` only on x86/x64 targets; ARM
  builds skip the x86-only original-driver/VST hooks and 32-bit workers.
- AArch64 uses a native assembly trampoline in `sxg_pvl_engine.cpp` to run
  reconstructed PVL entry points on the low stack; 32-bit ARM hosts use direct
  function pointers in `low_function_thunk` (no low executable trampoline).
- `native/CMakeLists.txt` compiles GCC/Clang targets with `-fsigned-char`.
  The mechanically translated PVL core assumes signed plain `char`; on ARM's
  default unsigned-char ABI the waveform/table initialization clamped samples
  differently and changed the rendered output.
- Verification: Debian GCC 14 cross builds using the committed toolchain files
  build `sxg_native_play`, `sxg_native_tool`, and `SXG-Native.clap` for
  AArch64 and ARMv7, and `original/` is absent from both ARM build graphs.
- Windows ARM64 (`-A ARM64 -DSXG_BUILD_VST2=OFF`) is built and packaged by the
  `windows-arm64` nightly job on `windows-11-arm`; local MSVC ARM64 Release
  compilation produces ARM64 PE binaries for `sxg_native_play.exe`,
  `sxg_native_tool.exe`, and `SXG-Native.clap` with no `original/` targets.
- Intel macOS x64 is built and packaged by the `macos-x64` nightly job on
  `macos-15-intel`. 64-bit Mach-O executables default to a 4 GiB
  `__PAGEZERO`, leaving no space below 4 GiB for the PVL/SG low-address
  arenas; the root `CMakeLists.txt` passes `-Wl,-pagezero_size,0x1000` to
  Intel macOS executables so the low arena and low stack mappings succeed.
- Apple Silicon macOS ARM64 uses the `SXG_HIGH_ARENA` guest-base path and is
  built/tested by the `macos-arm64` nightly job on `macos-15`, including a
  native arm64 Mach-O smoke check and `sxg_decomp-macos-arm64.tar.gz`
  packaging. No Rosetta, QEMU, or VM is used for the native target.

### 2026-12-27 PVL core CPU spikes and underruns (DONE)

`E_Kleine.MID` and `StarStrp.MID` (the designated PVL stress demos) spent most
of their realtime budget in the portable core's per-sample voice kernels and
in lazy per-voice engine initialization. gprof on the 60 s renders put ~95% of
render time in `sub_C01A769E` (`pvl_generated_a`, `sub_C01AADB8`,
`sub_C01AA874`, `sub_C01ACA88`), with each active engine costing ~3.3 us per
frame; the router rendered all started one-voice engines serially.

Root causes and fixes:

- `native/sxg_pvl_simd.h` (native x86/x64 SSE2 path) implemented the MMX-style
  64-bit helpers through zero-fill + memcpy stack temporaries, scalar
  saturation loops for `pvl_m_packssdw`, scalar lane loops for
  `pvl_m_pshufw`/`pvl_m_psllwi`/`pvl_m_psrlqi`, and stack-array gathers for
  `pvl_mm_shuffle_ps`; these run dozens of times per sample. They are now
  direct SSE2 operations (`_mm_loadl_epi64`/`_mm_storel_epi64`, `packssdw` +
  shuffle, `pshuflw`, variable-count shifts, `shufps`), lane
  extraction/insertion uses register moves, and `pvl_mm_stream_ps` uses a
  normal cached store because the smoothing/delay state it writes is read
  again on the next frame. The scalar/SIMDe branch is unchanged.
- The two per-sample `fegetround()`/`fesetround(FE_TONEAREST)` guards inside
  `pvl_generated_a` (and `pvl_scalar_sum4_mul_nearest`) now save/restore MXCSR
  directly on x86-64 (`pvl_fenv_begin_nearest`/`pvl_fenv_end`), since x64
  scalar double math is SSE and follows MXCSR; 32-bit x86 keeps the fenv path
  because its scalar code still evaluates on x87.
- `PvlEngine::initialize` inflated the embedded 1.77 MB VxD image (~6.7 ms)
  and memset the 4 MiB arena (~1.5 ms) for every engine; creation cost ~11.5 ms
  and happened on first note-on per voice slot. The inflated/patched image is
  now cached once (`pvl_image_template()`) and copied into each fresh zeroed
  arena (~2.3 ms including device init). `PluginRouter::initialize()` now
  preloads the eight one-voice engines (the original plugin engine's pooled
  design) and moves them into `voices_` on first use; setup replay and the
  256-frame warm-up are unchanged, so first-note spikes are gone.

Measurements (`PluginRouter` 60 s, 512-frame blocks, 11.61 ms realtime
budget, Linux x64 Release on Ryzen 9 3900X):

| Song | Before avg / p99 / over budget | After avg / p99 / over budget | Lazy creation spikes |
|---|---|---|---|
| `E_Kleine.MID` | 6.33 / 8.23 ms / 2 | 0.71 / 0.93 ms / 0 | 4 x 12.4-13.0 ms -> 0 |
| `StarStrp.MID` | 9.82 / 14.7 ms / 1642 (31.8%) | 1.01 / 1.54 ms / 0 | 8 x 9.2-12.4 ms -> 0 |

At 256-frame blocks (5.81 ms budget) the fixed build averages 0.37 ms
(`E_Kleine`) / 0.51 ms (`StarStrp`) with zero overruns. A direct engine
microbenchmark drops from 829 us to 75 us per 256-frame render (eight engines:
860 us to 76.9 us per engine, 0.30 us/frame). Windows x64 full offline renders
take 37 s for 320 s `E_Kleine.MID` and 33 s for 218 s `StarStrp.MID`.

Parity: the `tests/plugin_test.cpp` reference note hashes still pass; 30 s
renders of `E_Kleine.MID`/`StarStrp.MID` and 6 s renders of `Dinojung.mid`,
`A11.mid`, `BlkHole.mid`, `ForYou.MID`, and `AlienAtk.MID` are byte-identical
to the pre-change native build. `ctest -C Release` passes 5/5 on Windows x64;
the Win32 Release build compiles and renders cleanly.

### 2026-12-28 Native Apple Silicon high-address PVL/SG port (DONE)

- Added `native/sxg_guest_ptr.h` / `native/sxg_guest_ptr.cpp`: a capped
  (65536-entry) shared token registry for PVL function pointers and
  non-arena pointers in high-address mode. Guest arena addresses stay below
  `0x80000000`; tokens occupy `0x80000000..0xC0000000`.
- `native/sxg_low_arena.hpp` now selects `SXG_HIGH_ARENA` automatically on
  Apple arm64 (and with `-DSXG_FORCE_HIGH_ARENA` for testing). High mode maps
  arenas above 4 GiB, validates the mapping's low-32 guest base against the
  positive signed-int range and token range, retries alternative hints/random
  mappings when the kernel returns an unsafe fallback address, returns token
  IDs from `low_function_thunk`, and runs entry points directly rather than
  switching to a low stack.
- `native/sxg_pvl_core.c` now uses a dynamic guest base, a native-width
  context pointer shadow, guest/context queue helpers, translated PVL table
  pointers and function tokens, host/guest render-plane plumbing, and pointer
  parameter fixes for long SysEx and drum-note paths.
- Additional macOS high-arena pointer fixes (2026-12-28): several PVL helper
  entry points still took host pointers via decompiler `int` parameters
  (`sub_C0173FA0`, `sub_C0174110`, `sub_C0183AC0`, `sub_C017EDF0`,
  `sub_C017EEC0`, `sub_C0190340`). On Apple Silicon those 32-bit truncations
  produced unmapped low guest addresses, causing `BlkHole.mid` to SIGSEGV at
  ~38 s; they now take typed `uint8_t *` pointers (and callers pass pointers
  directly).
- AArch64 PVL performance fix (2026-12-28): non-x86 already uses SIMDe for
  SSE/MMX intrinsics, but the scalar compatibility layer wrapped every float
  op in a store/loop/load FTZ fixup, reimplemented `shuffle_ps` through stack
  arrays instead of `simde_mm_shuffle_ps`, and used `fegetround`/`fesetround`
  per rendered sample. Dense PVL songs could not keep up with realtime playback
  (`StarStrp.MID` 30 s realtime took ~45 s wall, so AudioQueue underran and
  cut out). Now AArch64 `pvl_generated_b` sets FPCR round-down + FZ for the
  render and restores it afterwards, rounding-mode toggles use direct FPCR
  access, and `pvl_mm_shuffle_ps` delegates to SIMDe.
- Scalar NaN comparison fix (2026-12-28): SIMDe implements
  `simde_mm_cmpnle_ps`/`simde_mm_cmpnlt_ps` as `cmpgt`/`cmpge`, which return
  false for unordered (NaN) lanes, whereas SSE `CMPNLEPS`/`CMPNLTPS` return
  true. PVL's range/idle checks use those comparisons; on the non-x86 scalar
  fallback a NaN lane was misclassified as idle and sustained notes were cut
  (`ForYou.MID` channels 1–4 VL patches decayed after ~44 ms while the x86
  SSE path matched the Windows reference). `native/sxg_pvl_simd.h` now derives
  both masks by inverting the ordered `cmple`/`cmplt` result.
- `native/sxg_sg_core.c` now sets its guest base from `sg_set_arena`, translates
  guest pointers through `sg_host_ptr` (including explicit pointer arguments
  and pointer-field conversions across the mechanical translation), and keeps
  low-arena behavior as the identity path.
- Verification on Linux x64:
  - `-DSXG_FORCE_HIGH_ARENA=1` and normal low-arena builds both pass
    `sxg_plugin_tests` (6 test cases, 7005 assertions), including PVL reference
    hashes and a new SG configured-note test.
  - 10 s `E_Kleine.MID` and `StarStrp.MID` PVL renders are byte-identical
    between high- and low-arena builds (`E_Kleine` SHA-256
    `b3a84b02...`, `StarStrp` `01a218ed...`); 60 s renders are also
    byte-identical (`40fb9bc6...`, `bbc76638...`), and 6 s renders of
    `Dinojung.mid`, `A11.mid`, `BlkHole.mid`, `ForYou.MID`, and
    `AlienAtk.MID` match low-arena output byte-for-byte.
  - All four 10 s SG demo renders (`koi`, `mura`, `umi`, `yuki`) are
    byte-identical between high- and low-arena builds (`koi` SHA-256
    `2c02f596...`, `mura` `2d1cc127...`, `umi` `5512e2e0...`, `yuki`
    `fe19d8f2...`).
  - 60 s PVL wall times on Linux x64: high-arena `E_Kleine` 4.42 s /
    `StarStrp` 6.04 s vs low-arena 3.99 s / 5.50 s, far inside realtime.
- CI: added `macos-arm64` nightly job on `macos-15` (Apple Silicon) with
  configure/build, `ctest`, arm64 Mach-O smoke checks, and archive packaging;
  `release` now waits for it and lists `sxg_decomp-macos-arm64.tar.gz`.
  Workflow path filters now include `**/*.c`.
- macOS ARM64 verification (macOS 26.6.2, Apple Silicon): all 32
  `demos/pvl_songs` and 16 `demos/vl_songs` offline renders complete to their
  full song duration + tail with exit 0 and no PVL disable/failure messages,
  and all 4 `demos/sg_songs` renders also exit 0. `ctest` passes 5/5.
  `StarStrp.MID` renders full 219.8 s offline in 17.7 s solo (batch max 19 s
  with 16 parallel songs); 30 s realtime null playback now completes in 30.0 s
  wall (was 44.9 s) and 10 s AudioQueue playback in 10.4 s wall (was 12.4 s).
  Optimized PCM is bit-identical to pre-optimization output for `E_Kleine.MID`
  10 s, `BlkHole.mid` 45 s, and full `StarStrp.MID` (SHA-256
  `0a828fbd...`). With the scalar comparison fix, the full fixed ARM64
  `ForYou.MID` render (274.927 s) has 0 differing samples from the supplied
  `demos/ForYou_Windowns.wav` reference across its entire 265.404 s span
  (30 s SHA-256 `4d3a02ed...`); the fixed x86_64 low-arena and forced-scalar
  builds produce the same 30 s hash and all 48 PVL/VL demos pass.
- Limit: initial macOS ARM64 execution was verified by the GitHub Actions job
  rather than locally; the same high-arena code path was exercised natively on
  Linux x64 with `SXG_FORCE_HIGH_ARENA` before the local macOS 26.6.2 sweep.

### 2026-12-29 wasm32 PVL/SG enablement and portability fixes

- The browser/WASM frontend now instantiates `PluginRouter` with PVL and SG
  enabled by default and exposes plugin status plus incremental live MIDI
  rendering (`sxg_wasm_*` ABI); see the progress ledger for the UI/Web MIDI
  work.
- `native/sxg_low_arena.hpp` maps PVL/SG arenas from Emscripten linear memory
  with a null-hint `mmap` (Emscripten's mmap rejects address hints).
- Five PVL packet builders (`sub_C01A4210`, `sub_C01A42C0`, `sub_C01A4340`,
  `sub_C01A43C0`, `sub_C01A4440`) relied on MSVC x86 stack adjacency: a 2-byte
  local array followed by chars was passed as a 5-byte packet. They now use
  explicit `uint8_t packet[5]` buffers matched to the original IDA stack
  offsets (byte 0 status, byte 1 constant 0/1/2/3/6, byte 2 computed data,
  bytes 3–4 14-bit value).
- `off_C00E4230` is now typed `int (*)[16384]` instead of `[4942]`; the
  translated code accesses indices up to ~10009 and part tables up to
  `9835 + 16*15`, which Clang treats as out-of-bounds GEP UB under
  optimization (crashed wasm `pvl_send_long` on E_Kleine). `dword_C0095F10`
  is a plain `uint32_t*`, and unaligned 32-bit relocation/function-table
  stores use `memcpy`.
- Scalar PVL `pvl_mm_cvt_ps2pi` uses explicit `floorf` + NaN/range handling
  instead of fenv rounding because Emscripten's musl fenv is a no-op. Native
  x86/x64/ARM builds retain their fenv/MXCSR/FPCR rounding; wasm scalar
  support-function double math remains nearest-rounded, so native remains the
  bit-exact reference.
- Verified in the Emscripten Release build (Node smoke/ABI tests) and headless
  Chromium (offline PVL/SG renders, Web MIDI live stream). Native
  `sxg_plugin_tests` (6 cases, 7005 assertions) still pass.

### 2026-12-30 Retained PVL state across stop/restart and alternate reset option

- **Reproduction:** `D:/Downloads/oxygen_badtest.mid` captures a first
  Oxygen playthrough, the sequencer stop (CC121=0 on every channel at tick
  5072), and a replay of the same stream from tick 5333 (GM Reset/XG On and
  all setup SysEx re-sent). Channel 1 uses the VL bank 33/LSB 3 voice
  "Acidity". The first-pass channel-1 notes at ~3.8 s peak around 779 Hz and
  RMS ~1.1k; the second-pass first note at capture measure 14 (~26.0 s)
  peaks around 2716 Hz and RMS ~5.8k. The original 32-bit PVL VxD reference
  through `sxg_original_play --pvl` shows the same latch when its engine is
  retained.
- **Root cause:** `PluginRouter::reset_pvl_playback()` keeps initialized
  `PvlEngine` instances alive across MIDI system resets. It sends CC120
  (`0x78B0`) and clears allocator/setup history, but CC120 only silences
  voices; it does not reset the VxD's VL physical-model/pitch-envelope state.
  Replaying setup SysEx into the reused arena leaves that state latched for
  the channel-1 timbre.
- **Gated fix now available:** `alternate_plugin_synth_reset` (default
  `false`) enables the recreate-engines-on-reset pathway. When true, `PluginRouter`'s
  `reset_pvl_playback()` disposes the existing `PvlEngine` instances instead
  of sending CC120 to retained engines; `ensure_voice_engine()` recreates
  them from a clean arena, replays setup SysEx, and warms up before the next
  VL note. It is exposed as:
  - `config.ini`: `[native] alternate_plugin_synth_reset = true`
  - CLI: `sxg_native_play --alt-plugreset` (counterpart
    `--no-alt-plugreset`)
  - wasm/browser: `Alternate plugin synth reset` checkbox, config flag bit
    `2048` in `sxg_wasm_create_with_config()`
  - plugin hosts (`CLAP`/`VST2`): the same `config.ini` key.
  On `oxygen_badtest.mid` with the option enabled, the second-pass channel-1
  note changes from ~2716 Hz/RMS ~5.8k to ~779 Hz/RMS ~1.1k, matching the
  clean first pass. Trigger scope remains system-reset SysEx (`is_reset_sysex`:
  GM/XG/All Parameter Reset); CC121 alone is not treated as a VL voice-state
  reset.
- **Other potential reset pathways (not applied):**
  1. **In-place VxD reset:** `sub_C01722C0` (`render_state_init`/service 2)
     is one-shot and returns -1 when `dword_C0095F04` is already set, so a
     plain command-2 call cannot reset a live engine. A full reset must
     either call dispose command 3 (`sub_C01724E0`) followed by
     critical/device init, render-state init, rate command 4, and polyphony
     command 13, or rebuild the arena from the shared image (the current
     `PvlEngine::Impl::initialize` path). Verify that dispose/re-init clears
     all physical-model voice state and does not leave mutated tables.
  2. **Selective core reset:** clear the reconstructed VxD's per-voice
     pitch/EG/filter/DSP state and global voice tables in
     `native/sxg_pvl_core.c` without reallocating the arena. This is the most
     invasive option and requires IDA evidence for every state field; the
     one-shot init/dispose functions above are the safer starting point.
- **Remaining reset trigger scope:** system-reset SysEx
  (`is_reset_sysex`: GM/XG/All Parameter Reset) is the natural hook because
  `oxygen_badtest.mid` re-sends it on replay. If a sequencer stop/start does
  not re-send reset SysEx, the hook must additionally cover CC121 (and
  CC120/123) or an explicit host reset entry point; note that CC121 is
  currently forwarded to PVL as a normal short message and is not treated as
  a VL voice-state reset.
- **Current behavior:** default `alternate_plugin_synth_reset = false`
  retains the original initialized-engine pool behavior and matches the
  original PVL VxD reference; set it true to clear latched VL state on the
  next system reset. Other invasive pathways remain documented above for
  future investigation.
