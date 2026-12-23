# AGENTS.md — S-YXG50 reverse engineering and reimplementation

## Project goals and reference hierarchy

This repository reverse-engineers the Yamaha S-YXG50 Windows XP WDM driver and
reimplements its XG soft-synthesizer engine as portable C++.

Use this precedence when behavior is questioned:

1. **VST S-YXG50 (`S-YXG50.dll`) is the behavioral gold standard.** The VST
   build is easy to load deterministically and is the primary oracle for
   expected sound, MIDI/CC/SysEx handling, voice allocation, and effects.
   `sxg_vst_play` is the reference player used in A/B tests.
2. **The original WDM driver (`sxgxgwdm.sys` + `sxgapi32.dll`) is the primary
   reverse-engineering and reconstruction target.** It is assumed to implement
   the same synth engine as the VST, but it is the artifact we decompile and
   recompile into the portable native engine. Fix original-driver playback
   initialization until it matches VST before blaming the engine or native
   port.
3. **The portable native engine (`native/`) is the final deliverable.** Port
   algorithms from the original driver, verify each against the original
   driver/emulator and VST, and keep the native engine multiplatform.

When VST and original-driver players differ, first verify both are using the
same settings and that the original player has performed the driver's normal
API/control-panel initialization. Many apparent engine differences have been
missing driver setup steps (polyphony open sequence, effect type defaults,
filter enable, etc.).

## Repository layout

- `sxgxgwdm.sys`, `sxgapi32.dll`, `sxgmacpl.cpl`, `sxgtkbar.exe`: original XP
  package (local only; never commit these).
- `sxgbin21.tbl`, `sxgbin41.tbl`, `sxgwave2.tbl`, `sxgwave4.tbl`,
  `sxgmasys.tbl`: original metadata/wave ROM banks (local only; never commit).
- `docs/`: reverse-engineering notes, entrypoint/IOCTL/ROM/DSP analysis,
  function maps, decompiled pseudocode, and the feature/completion ledger.
  Start with `docs/README.md`; keep `docs/08-progress-ledger.md` current.
- `original/`:
  - `sxg_original_play`: 32-bit C++ player that maps and executes the original
    `sxgxgwdm.sys` image directly (no Unicorn/Python). This is the fast original
    driver playback path.
  - `sxg_vst_play`: 32-bit C++ host for `S-YXG50.dll`; the VST reference player.
  - `sxg_driver.*`: original driver image mapping, kernel-import shims, and
    command/MIDI/effect configuration.
- `native/`: portable C++17 reimplementation:
  - core synthesis, ROM/metadata, SMF, SysEx/MIDI state, voices, DSP,
    effects, and render pipeline
  - `sxg_native_play`: multiplatform realtime CLI with live MIDI input and
    `W` WAV logging
  - `sxg_native_tool`: offline native render/inspection tool
  - `clap/syxg50_clap_plugin.cpp`: CLAP instrument using `extern/clap`
- `tools/`: Python reference tooling, including the Unicorn-based
  `sxg_emu.py` / `sxg_render.py` and ROM decryption helpers. Keep these as a
  reference/oracle, not the final engine.
- `extern/clap/`: CLAP headers submodule. Do not add OS-specific dependencies
  to the native engine unnecessarily.
- `.work/`: local build directories, temporary renders, and analysis scratch.
  Prefer building and writing temporary artifacts here; build output is
  ignored. Do not commit generated WAVs, `.obj`, `.exe`, or build trees.

## Build and run

Use Release builds for parity comparisons.

```bash
# 64-bit portable native tools and CLAP plugin
cmake -S . -B .work/build -A x64
cmake --build .work/build --config Release

# 32-bit original-driver and VST players
cmake -S original -B .work/build-win32 -A Win32
cmake --build .work/build-win32 --config Release

# Optional 32-bit native build (root CMake includes native + original on Win32)
cmake -S . -B .work/build-win32-root -A Win32
cmake --build .work/build-win32-root --config Release
```

Non-Windows builds should build the native targets; `sxg_original_play` and
`sxg_vst_play` are Windows/32-bit harnesses and are intentionally excluded or
unavailable there.

Default local data is the 4 MB waveset, 44.1 kHz, maximum polyphony 512, CPU
limit 90, with reverb, chorus, and variation enabled:

```bash
.work/build-win32/Release/sxg_original_play.exe --offline --rate 44100 --block 512 --poly 512 \
  --wav out.original.wav --start-logging song.mid

.work/build-win32/Release/sxg_vst_play.exe --offline --rate 44100 --block 512 --poly 512 \
  --quantize --wav out.vst.wav song.mid
```

For live playback, omit the MIDI path; `sxg_native_play` and
`sxg_original_play` support MIDI input devices, and `W` toggles WAV logging.
The VST player's own default polyphony is 128; pass `--poly 512` for direct
comparisons with the original/native defaults.

## Known original-player initialization requirements

These are already implemented in `original/sxg_driver.cpp`; preserve them when
refactoring, and check them whenever original playback diverges from VST:

- Normal API open sequence: command `24` (active stream) then command `22`
  (`dword_573A0 = 1`, disable timing-based CPU limiting). Without command 22,
  `sub_1731C` can recalculate the render voice limit back to 32.
- Voice pool/polyphony: command `17/0x30` sets `word_E8CAC`; `sub_3342B`
  applies it to the voice-slot pool. Per-part XG element reserves are
  initialized by command `17/0x20` (`sub_3366B -> sub_39B5E -> sub_399BD(3) ->
  sub_398B0(3)`), using table `byte_516F0` (drum parts reserve 0, melodic parts
  reserve 2).
- Effect mode/types: command `4/0x398` sets `dword_CBBA8`. Command 14
  subcommand `9` with packed `0x01010001` arms reverb/chorus/variation types
  (VST starts with all three type bytes `1`); then command 14 `0x1A/0x1B/0x1C`
  set the individual enables. Enabling chorus alone leaves `byte_CBBAD = 0`
  and chorus bypassed.
- Per-voice filter stage: command `4/3` with value 1 sets the filter enable
  bit needed for CC74/CC71 and patch hardwired filter behavior.
- Sample-rate setup: command `5`; configure it before applying effects.
- CPU/DSP mode: leave the driver's `sub_1618F` CPU probe intact in
  `sxg_original_play`; the engine selects mode 1 (x87) or mode 2 (MMX) based
  on the host. Do not force mode 1 from the Unicorn harness—it changes the
  mix/effect kernels and produces chorus differences. The Python/Unicorn
  reference intentionally forces mode 1 and is not the authority for MMX-host
  WDM playback.
- Render/drain cadence: keep the original player's internal 256-frame
  command-17(0)/command-7 tick (even with a 512-frame audio block). The drain
  tick changes voice/effect state; XP stereo-mix capture of the c127 chorus
  probe matches the 256-frame cadence (side/mid and L/R correlation), while a
  single 512-frame tick produces weaker/narrower chorus.
- Normal one-time init includes `cmd(29, 0, 0)` after metadata/wave loading
  (default drum kit table, from `sub_15488`).
- Do not assume VST wrapper fields map directly to native engine state. Follow
  the driver's command/dispatcher semantics recorded in `docs/03-ioctl-config.md`.

## Parity testing workflow

1. Reproduce the issue with a minimal MIDI or a supplied test file.
2. Render the same input with `sxg_vst_play` and `sxg_original_play` using
   identical `--rate`, `--block`, `--poly`, and event timing (`--quantize` for
   VST when comparing to original block-start dispatch).
3. If the original player differs, diagnose its initialization/command path
   first. Verify driver state/commands against `docs/03-ioctl-config.md` and
   the decompiled functions in `docs/decompiled/`.
4. Once original and VST agree, port/fix the equivalent behavior in `native/`
   and differential-test against the original/emulator. Do not narrow tests or
   claim parity from a single short render.
5. For effects, compare spectral similarity or aligned correlation as well as
   RMS; exact-waveform comparison is only appropriate for deterministic engine
   primitives after accounting for latency/level differences.
6. Record unresolved gaps and verification evidence in
   `docs/08-progress-ledger.md` and update the relevant `docs/*.md` when a
   driver behavior or limitation is learned.

Useful test MIDI files supplied for this project (when present on the machine):

- `D:/MY SHIT/My Music/Sequences/Complete/Grounseed_Ending_XG.mid`
- `D:/Downloads/AB_Legacy.MID`
- `D:/Music/MIDIs/[Group1]Song Files_100 50 AWM/` (Yamaha demo set)
- `D:/My Documents/My Music/misc midis/COMPLETED SEQUENCES/MarioParty3_RulesGMXG.mid`
- `D:/Dropbox/Public/Yaponskaya/Yasutaka Nakata - Xgroove (XG).mid`
- `D:/My Documents/My Music/TCMiDiS-qualitymids/area_y_technotrance-xg.mid`
- `D:/MY SHIT/My Music/Original songs/djtBMX_HakaiShiriNoDensetsu.mid`
- `D:/Music/MIDIs/F-Zero_GX_Intro.mid`
- `D:/MY SHIT/nrpndecay.mid`
- `D:/My Documents/My Music/misc midis/COMPLETED SEQUENCES/GunstarHeroes_SubterraneanCaves.mid`
- `D:/My Documents/My Music/misc midis/COMPLETED SEQUENCES/LegendofHeroes4_Intro_XG.mid`
- `D:/My Documents/My Music/misc midis/COMPLETED SEQUENCES/JAZZJACKRABBIT/JazzJackrabbit_XMAS94_Level1XGv100a.mid`

The Yamaha demo corpus is the broad regression target; use 30-second renders
when checking it. Prefer targeted MIDI/unit-level checks for fast iteration and
run the wider corpus only for a final parity sweep.

## Reverse-engineering rules

- Use REA MCP/IDA analysis for binary claims; preserve evidence and update
  `docs/function-map.*`, `docs/decompiled/`, and the relevant design note when
  adding findings. Do not guess function behavior from an address alone.
- Patch out and never reproduce anti-debug logic in reconstructed code. No
  anti-debug checks have been found so far; if one is discovered, document it
  and omit it from native code.
- Wave/ROM encryption: keep permanent decrypted tooling/output for fast tests,
  but the loader/engine must still accept encrypted source ROMs. Do not commit
  decrypted ROMs or original binaries.
- Preserve MIDI/SysEx event ordering, including long messages. Do not discard
  pending events under audio backpressure.
- Keep the native engine and CLAP multiplatform; platform-specific audio/MIDI
  I/O belongs in the player frontends only.
- Keep original binaries, wave tables, decrypted wave buffers, and local build
  artifacts out of git. Document input file hashes in `README.md` when the
  reference set changes.
- When changing a default or a documented driver behavior, update the
  corresponding `docs/*.md` and the progress ledger in the same change.
