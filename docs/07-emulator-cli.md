# Emulator harness and reference CLI

This is the working reference path while the portable reimplementation is being
built. It runs the **original 32-bit synth engine code** from `sxgxgwdm.sys`
under Unicorn x86 emulation, feeds it MIDI/SMF events, and writes the engine's
stereo 16-bit PCM to WAV. It is not yet a recompiled/universal engine; it is an
oracle and a usable MIDI-to-WAV/desktop CLI.

## Files

| File | Purpose |
|---|---|
| `tools/sxg_emu.py` | PE mapper, kernel API stubs, command-call wrapper, engine data/MIDI/render helpers |
| `tools/sxg_render.py` | Offline MIDI→WAV renderer and desktop playback CLI |
| `tools/sxg_midi_cli.py` | WinMM MIDI-out bridge for a real XP S-YXG50 driver install |

## How the emulator runs the engine

- `sxgxgwdm.sys` is mapped at its preferred base `0x10000` (`SizeOfImage` =
  `0xEC080`), with a stack, 64 MB pool heap, and a stub page for kernel imports.
- The engine state pointer produced by command 2 is **`0x57480`**
  (`unk_57490` aligned down to 0x20). It contains the two 512-entry / 364-byte
  voice arrays, pointer tables, ring buffers, and CPU/DSP fields found in
  `docs/06-dsp-engine.md`.
- `sub_1618F` is overridden to select **mode 1 (x87)** and disable the
  timing/RDTSC helper path (`dword_57394 = 0`). The x87 mix/output kernels are
  then executed by Unicorn.
- Kernel imports are emulated: pool allocate/free, performance/system time,
  64-bit integer helpers, `memmove`, spinlocks/interlocked ops, and FPU-state
  save/restore stubs.
- Engine commands are invoked through the real dispatcher `sub_15EE8`
  (`command, arg1, arg2`) rather than reimplementing them:
  - `2` — engine init.
  - `30` — first-stage wave ROM transform (`arg1=encrypted wave ptr`,
    `arg2=length`).
  - `17/0x14` — parse the 100-byte metadata header and 17 section pointers.
  - `17/0x20, 0x40, 0x50, 0x05` — reset synth/part state, clear counters.
  - `5` — sample rate (`11025`, `22050`, `44100`).
  - `14/0x1A, 0x1B, 0x1C` — reverb / chorus / variation enables, after
    `4/0x398` selects the effect configuration path.
  - `4/5` — CPU-load limit; `17/0x30` — polyphony.
  - `17/0x60` / `17/0x61` — enqueue short MIDI / long SysEx messages.
  - `17/0x00` — drain the MIDI ring and dispatch to part/voice handlers.
  - `7` — render `arg2` stereo frames into `arg1` (`frames * 4` bytes).
- Each render includes up to **2048 frames** before the engine's 0x8000-byte
  four-channel ring buffer (4 × 2048 float frames) would overflow. The CLI
  defaults to 256-frame blocks.

## CLI

Offline WAV:

```bash
python tools/sxg_render.py render \
  --midi "D:/MY SHIT/My Music/Sequences/Complete/Grounseed_Ending_XG.mid" \
  --out Grounseed.wav \
  --rate 44100 --set 4 --poly 32 --cpuload 90
```

Short/fast validation render:

```bash
python tools/sxg_render.py render --midi song.mid --out test.wav \
  --rate 22050 --set 2 --duration 5 --quiet
```

Desktop playback (renders to a temporary WAV, then plays it with Windows
`winsound`; pass `--out FILE.wav` to also keep the WAV):

```bash
python tools/sxg_render.py play --midi song.mid \
  --rate 22050 --set 2 --out playback.wav
```

Flags map to the control-panel settings:

| Flag | Default | Engine effect |
|---|---:|---|
| `--rate` | `44100` | `11025` / `22050` / `44100` (command 5) |
| `--set` | `4` | `4` = `sxgbin41`/`sxgwave4`; `2` = `sxgbin21`/`sxgwave2` |
| `--poly` | `512` | command `17/0x30`, clamped 24–512 |
| `--cpuload` | `90` | command `4/5`, clamped 40–90 |
| `--reverb/--no-reverb` | on | command `14/0x1A` |
| `--chorus/--no-chorus` | on | command `14/0x1B` |
| `--variation/--no-variation` | on | command `14/0x1C` |
| `--tail` | `2.0` | seconds rendered after the last event |
| `--duration` | none | cap total rendered seconds |
| `--block` | `256` | render/dispatch block size (max 2048) |
| `--reset` | `none` | optional XG/GM reset SysEx before playback |

The defaults are 4 MB, 44.1 kHz, maximum polyphony 512, CPU load 90, and all
three effects enabled. The taskbar setting is UI-only.

`--config FILE.ini` loads settings before CLI overrides. If no `--config` is
given, `./config.ini` and then the repository `config.ini` are checked. The
checked-in `config.ini` contains the screenshot defaults and uses `[syxg50]`
with keys `sample_rate` (or `fs` 0/1/2), `waveset` (`2MB`/`4MB`, or 0/1),
`polyphony`, `cpu_limit`, `reverb`, `chorus`, `variation`, `tail`,
`block_frames`, and `reset`. Explicit CLI flags always win.

## Verified behavior

- Engine init returns `0`; engine pointer is `0x57480`.
- Loading the 2 MB set sets engine wave pointer/length to the allocated
  stage-1 buffer and `2092994` bytes; command 30 and metadata load both return
  `0`.
- A single note-on (`0x90 60 100`) rendered at 11025/22050/44100 Hz produces a
  spectral peak at **~261.67 Hz** (`C4`) at 11025/22050 and **~260.97 Hz** at
  44100 (resampler), i.e. the emulated engine is tracking note pitch.
- SysEx dispatch accepts XG reset/parameter streams and GM reset without
  errors.
- Full offline renders at 22050 Hz / 2 MB / block 256 with the CLI defaults for
  other settings:
  - `Grounseed_Ending_XG.mid`: 13,884 events, 128.075 s output, 2,824,061
    frames, peak 32,768, RMS 10,704.7 (79,635 clipped samples; loud sequence),
    render time ~89 s.
  - `AB_Legacy.MID`: 18,042 events, 145.287 s output, 3,203,581 frames,
    peak 32,768, RMS 6,257.3 (303 clipped samples), render time ~186 s.
- Both full renders exited 0 and produced nonzero audio throughout the body.
- `play` was smoke-tested on a generated 0.4 s single-note SMF; the Windows
  `winsound` playback call returned successfully.
- A short 22050 Hz/2 MB render repeated twice produced identical WAV SHA-256
  (`112c049f...`), confirming deterministic offline output. A 44100 Hz/4 MB
  render with `--poly 512 --cpuload 40` also completed (exit 0, nonzero audio).
- The checked-in `config.ini` defaults (44100 Hz/4 MB) and an alternate INI
  (`fs=1`, `waveset=2MB`, etc.) were both exercised; CLI `--rate`/`--set`
  overrides took precedence.

## Limitations

- This executes the original x86 image via Unicorn; it needs
  `unicorn`/`pefile` and `sxgxgwdm.sys`. It is **not** the final portable
  source reimplementation.
- Desktop playback uses `winsound` and the default Windows audio device; it
  renders the complete file before playback starts. There is no live MIDI
  input or real-time device selection yet.
- Events are dispatched at render-block boundaries (default 256 frames;
  ~11.6 ms at 22050 Hz or ~5.8 ms at 44100 Hz), not sample-accurate event
  splitting.
- The emulator path was not tested against an installed XP S-YXG50 driver in
  this environment. The separate `tools/sxg_midi_cli.py` bridge was tested for
  device enumeration, SMF/SysEx parsing, and actual WinMM send on `loopMIDI`.
- Large/loud sequences can hit the engine's own 16-bit output clipping; this is
  the engine's output kernel behavior, not an emulator overflow (individual
  render blocks are kept below the ring-buffer capacity).

## Related public work

- **VEG.BY S-YXG50 Portable VSTi** — https://veg.by/en/projects/syxg50/ (patched
  VSTi distribution and 4 MB wave-table resources; useful reference for
  install-free behavior).
- **Madaha** — https://github.com/madaha-dev/madaha — an independent Rust
  reimplementation of S-YXG50/S-YXG2006LE (GPLv3), including `.tbl` parsing and
  XG effects. Not imported here; reviewed only as an external cross-check and
  possible future portability reference.
- **"Yamaha S-YXG 50 逆向记录"** — https://tat.midishow.com/t/topic/44439 —
  community notes on `SXGBIN41.TBL` segments and the wave transform.

These are secondary references; the addresses, field offsets, and behavior in
this repository are checked against the supplied `sxgxgwdm.sys` and emulator.

## S-YXG2006LE / SGP2 reference playback

The 32-bit `sxg_vst_play` host loads the S-YXG2006LE VSTi (`SGP2.OLD` or the
patched `S-YXG2006LE.dll`). Its host callback supplies the `YAMAHA` vendor
string requested by SGP2's original host lock, so the unpatched DLL works
without binary patching:

```bash
build-win32/original/Release/sxg_vst_play.exe \
  --vst "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/SGP2.OLD" \
  --offline --rate 44100 --block 512 --duration 5 \
  --wav out.sgp2.wav --start-logging song.mid
```

`SGP2.OLD` and the patched `S-YXG2006LE.dll` produce identical 44.1 kHz
renders. The SGP2 engine has 32 voices per instance and no variation effect
(CC94 ignored); filter EG is not velocity-following and filter cutoff is not
key-following. The DLL contains anti-debug checks (`IsDebuggerPresent`, SoftICE
registry probing) which are left intact in the reference host and are not
ported to native code.

Native tooling parses the SGP2 metadata sections, decodes the two-stage wave
ROM (`sxg_sgp2.*`, `sxg_native_tool rom-info/rom-decode/sgp2-*`,
`tools/sxg_rom.py`), and renders SGP2 SMFs through the portable
`Sgp2Engine` (`sxg_sgp2_engine.*`):

```bash
sxg_native_tool sgp2-render "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgbnw6l.tbl" \
  "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgdat6l.tbl" song.mid out.sgp2.native.wav 44100 32
# native-render auto-detects the SGP2 metadata as well
```

`PluginInstance` (CLAP/VST2) also auto-detects SGP2 metadata and uses
`Sgp2Engine`; `sxg_native_play` accepts the SGP2 pair explicitly:

```bash
sxg_native_play --offline --meta "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgbnw6l.tbl" \
  --wave "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgdat6l.tbl" \
  --wav out.sgp2.native.wav song.mid
```

This backend covers sample/zone selection, the reference pitch model (sample
coarse/fine + parameter base-block coarse/fine + played key, with percussion
voices using key 60 as in `sub_100196A0`), stored-region looping with byte-6
one-shot selection, section-8 byte `+9` Note Off receive for percussion
(one-shot drums ignore Note Off; roll/whistle entries release), voice-slot
retirement for completed one-shots, metadata section-8 Alt Group choke groups
(hi-hat notes 42/44/46 in the standard kit), cubic interpolation, the
SGP2 amplitude EG and its reference rate tables, setup level/pan curves and
per-layer stereo attenuation, drum-bank playback, 32-voice allocation with
low-priority stealing of released/keyed-off-one-shot slots, sustain, pitch
bend, RPN 0/0 pitch-bend range, RPN 0/1 fine tuning, RPN 0/2
coarse tuning (with `allow_extended_pitch_bend` support; RPN/NRPN selectors
mutually cancel and CC6/38 apply only to a complete active selector),
bank/program changes,
CC5/CC65 portamento (CC84 resets the source), CC126/CC127 mono/poly mode
for any controller value 0..127 (presence toggles the mode) with an 8-key
held-note stack, saved mono voice-slot reuse, and held-note
portamento restore, CC73 attack / CC72 release envelope timing with
multiplicative amplitude LFO,
CC7/CC10/CC11/CC74/CC75,
the SGP2 Effect1 reverb/chorus chain, and GM/GS/XG reset SysEx
(GM2/GS select channel-10 drum bank MSB 120; GM/XG select 127); CC94 is
ignored. GS Reset maps the GS Bank Select MSB to metadata bank 119 LSB
(GS variation rows) and GS rhythm channel 10 to bank 120/0. GS Bend Pitch
Control `40 2n 10` and XG multipart Bend Pitch Control `08 nn 23` set the
part bend range to `value - 64` semitones (default clamp 0..24;
`allow_extended_pitch_bend = true` in `config.ini` raises the clamp to 127
for RPN, XG SysEx, and GS SysEx in both engines). MIRROR.MID uses value 76
= 12 semitones. Normal XG mapping returns on GM/GM2/XG reset. Channel 10
keeps the drum bank when MIDI Bank Select requests a melodic bank unless
`channel10_melodic_bank_select = true` in `config.ini` (default true on
Emscripten/WASM builds; `sxg_native_play` also accepts
`--channel10-melodic-bank-select` / `--no-channel10-melodic-bank-select`).
Both S-YXG50/SXG-Create-NF and SGP2 wave inputs are loaded through
the canonical `bank::WaveBank` representation (`native/sxg_wave_bank.*`). The
SGP2 filter cutoff is ported (deep descriptor + key/velocity curves) with a
fixed-Q low-pass; exact filter resonance/filter EG, exact part key-scaling at
extreme keys, LFOs, and exact chorus/effect modules are not yet ported, so use
`sxg_vst_play --vst ...` as the behavioral reference oracle for detailed parity
checks.

## Native C++ port progress

`native/` is the portable source tree; it currently builds under C++17 (MSVC
verified locally; CMakeLists provided):

- `sxg_rom`: metadata/section parsing, stage-1 decrypt/inverse, stage-2 union
  XOR, input-format detection/auto-smoothing, `sxgmasys` decode. Both supplied
  encrypted wave ROMs decode byte-identically to `rom/decrypted/*.plain.bin`.
- `sxg_smf`: format 0/1 parser, running status, SysEx normalization, tempo map.
  Event counts/durations match the Python parser on both supplied MIDI files.
- `sxg_dsp`: mode-1 (x87) ratio-1/2/3 resampling kernels, ratio-4 bypass,
  `sub_18D6E` four-slice ring mixer, `sub_18DBA`/`sub_18C7D` float-to-int16
  output stage, and `sub_17BD9` count scaling. The original's `sub_27F76(1)`
  loads x87 control word `0x0C7F` (24-bit precision, round-toward-zero); the
  port reproduces that behavior with the host FPU rounding mode. Random-vector
  differential tests against the emulator are bit-exact for all ratios and
  output/clip cases.
- `sxg_voice`: pre-voice lookup (`sub_3F468`), 78-byte element selection
  (`sub_3AFF8`/`sub_3AFDB`), sample-record lookup (`sub_3F56F`), and
  `sub_16B05` start/loop-start/anchor/end bounds. Differential tests matched the
  emulator on 4,224 pre-voice queries across modes/banks/programs and 38,016
  sample-record queries; for XG bank 0 / program 0 / note 60, the emulator voice
  fields are `start=0x15e604`, `loop_start=0x15e605`, `anchor=0x163874`,
  `end=0x167817`, exactly matching the native bounds for sample record 184.

The large mode-1 voice renderers are now ported in
`native/sxg_voice_render.{hpp,cpp}`:
- `render_voice_8bit` is `sub_28484`; `render_voice_16bit` is `sub_28F14`.
- The port preserves the stage-1 sample XOR conversions, pitch/LFO phase
  stepping, AEG/PEG/filter coefficient ramps, the four filter stages, and the
  x87 24-bit/truncate floating-point behavior.
- Differential tests against the emulator are bit-exact for output buffers and
  voice-state fields across 12 cases: 8-bit and 16-bit instruments, notes
  48/60/72/84, frames 128/256/512, and 22050/44100 Hz configurations. The
  16-bit path confirms the `word ^ 0x5CDC` / `- 0x8000` conversion.
- Static tables `dword_41BB0` (2048 u32), `dword_43BB0` (2050 u32), and
  `dword_45BB8` (2048 float) are supplied through `VoiceRenderTables`; the
  `voice+304/308` 4-entry tables are supplied in `VoiceRenderEnv`.

The native render-block pipeline is in `native/sxg_render_pipeline.{hpp,cpp}`.
It models the per-voice `unk_6C034` pending-frame offset used by `sub_17A14`,
renders each active voice into the four-slice float ring, runs the ported
four-slice mix and stereo output kernels, and supports ratio-4 bypass.
`NativeVoiceSlot` now points at the shared `VoiceParamState` used by the
parameter/lifecycle layer, and `render_engine_block` gathers active primary
voices and synchronizes `pending_frames` across a block. `NativeEngine` wraps
the voice pools, tables, reverb buffer, effect state, and block renderer. It
now has a MIDI note path (`note_on`/`note_off`/`all_notes_off`) using the
pre-voice/element selector and sample-record bounds, and
`sxg_native_tool native-render` renders SMF files through it. A
256-frame single-voice block compared against the emulator's command 7 path
(with the optional effects kernel bypassed) matched byte-for-byte in PCM;
post-block voice state matched after normalizing wave offsets (aside from the
emulator output pointer at voice+8). The test
also confirmed the scheduler's 128-frame initial pending offset for the
program-0/note-60 voice. `EffectConfig` now models the effects-off
configuration (`CBBA4 = 0x3e7`, `sub_25679` dry gains `-1.0`) and applies the
`sub_2561D`/`sub_255C1`/`sub_25565` slice scalers when their mask bits are
clear. `compute_effect_disable_mask` ports the `sub_20587` mask logic and
matched the emulator on 250 random/edge-case configurations. The
`sub_250E0`/`sub_251F5`/`sub_25374` wrapper state/mix logic is ported with
`EffectKernel` callbacks, and `process_effect_ring` runs the complete
`sub_20927` chain. The chain matched 180 emulator mask/state/source/frame cases
using null kernel hooks. The default `sub_216F4` reverb kernel
(`off_57318`) is ported in `native/sxg_reverb.{hpp,cpp}` and matched the
emulator on ring, delay-buffer, and state data; the complete chain with that
kernel matched 24 additional emulator cases. All alternate
reverb/chorus/variation kernels selected by `sub_1632B` are now ported in
`sxg_variation.cpp` and `sxg_effect_kernels.cpp` and differential-tested
against the emulator. The native engine also builds a CLAP synthesizer plugin
(`native/clap/sxg_clap_plugin.cpp`) with MIDI input and stereo audio output;
the `extern/clap` submodule supplies the CLAP headers. On Windows it builds a
VST 2.4 instrument (`native/vst2/sxg_vst2_plugin.cpp`, unique ID `GXYS`, no
editor) from an independent ABI declaration (`native/vst2/sxg_vst2_abi.h`); no
Steinberg VST2 SDK is used or bundled. Both wrappers share the engine loading,
MIDI, and render path in `native/sxg_plugin_core.cpp`; the shared core clocks
the engine in native render quanta (512 output frames for S-YXG50, 64 for
SGP2), buffers carry audio across host blocks for arbitrary buffer sizes, and
schedules MIDI/SysEx events by frame offset so sub-block DAW buffers stay
continuous.

`config.ini` `[native]` flags also affect `sxg_native_tool native-render`:
`fast_midi` (also `--fast-midi` on `sxg_native_tool native-render` and offline
`sxg_native_play`) keeps the 512-frame event-drain path unchanged
and, when true, dispatches MIDI/SysEx events between 4-internal-frame voice
segments inside 512-frame engine blocks while preserving the 128-frame voice
control cadence and 512-frame effects/output block. Partial `F0...F7` SysEx
segments are queued and only processed when the terminating `F7` arrives or on
an explicit flush. `allow_extended_pitch_bend` (default false on desktop,
true on Emscripten/WASM) permits RPN 0/0
pitch-bend sensitivity up to 127 semitones and RPN 0/2 coarse tuning in
`-64..+63`; when false the existing 24-semitone clamps remain. The
`lag_free_controllers` and `channel10_melodic_bank_select` defaults likewise
become true on Emscripten/WASM builds, while `fast_midi` stays false.
`fix_broken_legato_porta` (default true) retunes the active shared mono voice
in place on mono Note On and Note Off held-key restores. When false, mono
voice allocation is bypassed while portamento is active, so gliding notes
allocate new voices like polyphonic portamento, matching the original S-YXG50
VST / S-YXG2006LE VST. Poly mode is unaffected. Both the native and SGP2
backends honor the flag.
`reverb`, `chorus`, and `variation` (each default true) enable or bypass the
three effect stages, matching the original driver's command 14
`0x1A`/`0x1B`/`0x1C` enables. Both backends honor reverb and chorus; SGP2 has
no variation audio chain, so its variation flag gates the external variation
bus plane.
`alternate_plugin_synth_reset` (default false) selects alternate PVL
 plugin-synth reset behavior: on a MIDI system reset (`is_reset_sysex`:
 GM/XG/All Parameter Reset SysEx), `PluginRouter` disposes the existing PVL
 voice engines and recreates them on the next VL note instead of retaining
 their initialized VxD arenas, clearing latched VL physical-model and pitch
 envelope state across a stop/restart. `sxg_native_play` exposes this as
 `--alt-plugreset` / `--no-alt-plugreset`; the browser UI exposes an
 `Alternate plugin synth reset` checkbox (wasm config bit 2048). Default
 false preserves the reference retained-engine behavior.

 `MUBasic` (or `mu_basic_voice_map`) is an optional boolean for
SXG-Create-NF tables with a `MAP2` appendix: `1` selects the MU Basic drum/bank
rows, `0` selects MU Native; absent keeps the appendix default byte. It is
overridden for a single run by `--mu-basic` / `--mu-native` on
`sxg_native_play`, `sxg_native_tool native-render`, and by `--basic` on
`sxg_native_tool prevoice`.

## Native realtime playback CLI

`sxg_native_play` is the multiplatform C++ realtime MIDI playback tool for the
portable engine. It renders a Standard MIDI File or a live MIDI input device
into a stereo output device without the Python/Unicorn stack:

```bash
sxg_native_play --meta sxgbin41.tbl --wave sxgwave4.tbl song.mid
```

Options:

- `--meta` / `--wave` select the metadata and wave table. They default to
  `sxgbin41.tbl` and `sxgwave4.tbl`; `SYXG50_DATA_DIR` is also checked.
  Accepted pairs include classic SXG metadata with encrypted or
  `rom/decrypted/*.plain.bin` wave data, SXG-Create-NF big-layout tables
  with unsigned U8/U16 `.UPCM` wave data (e.g. `SXGMU1KX.TBL` +
  `SXGMU1KX.UPCM`), and the hacked S-YXG50 VST banks (`S-YXG2018RU`,
  TyRUS, Vampire, YmF-724m `.bin` + `.smp`/`.bsm` plain PCM pairs);
  `config.ini` `meta_bank`/`wave_bank` use the same loader. `sxg_native_tool
  rom-info` reports the detected layout (`classic`, `sxg-big`,
  `s-yxg2018ru`, `tyrus`, `vampire`, `ymf-724`) and MAP2 default.
  Large variant banks stream into chunked stage-1 storage: when
  `WaveBank::from_sygx50_file` detects one of the hacked VST variant layouts
  (`S-YXG2018RU`, TyRUS, Vampire, YmF-724m) it reads the wave file in
  fixed-size chunks (4 MiB default) and converts each chunk in place to the
  engine's stage-1 view, avoiding a single wave-sized contiguous allocation.
  This lets the 32-bit `sxg_native_play`, `sxg_native_tool native-render`,
  CLAP, and VST2 load the ~1.44 GB VampireXG `Vampire.bsm` in fragmented
  2 GB host address spaces where a flat 1.44 GB allocation would throw
  `bad_alloc`. The engine reads chunked banks through the chunk table while
  classic, SGP2, and wasm-adopted banks keep the direct-pointer path.
  `sxg_original_play` still maps the classic WDM driver and cannot load
  variant banks.
- `--mu-basic` / `--mu-native` select the MU100-Native or MU Basic voice map
  for SXG-Create-NF `MAP2` appendix tables (overrides `config.ini`
  `MUBasic`).
- If no MIDI file is supplied, `sxg_native_play` opens a live MIDI input
  device. `--list-midi` lists available inputs, `--list-devices` lists
  non-null stereo audio outputs and MIDI inputs, `--midi-device N` selects an
  input (default: first device), and `--audio-device N|NAME` selects an audio
  output by 0-based `--list-devices` index or name/id substring (default:
  backend default). Selection uses the same filtered list order as
  `--list-devices` for WinMM, CoreAudio/AudioQueue, and ALSA (PulseAudio/JACK
  ALSA PCM endpoints remain selectable).
  The worker/helper layout and native Linux PE execution path are documented
  in [`10-platform-workers.md`](10-platform-workers.md).
- `--fast-midi` forces fine-grained SMF event dispatch for offline playback
  (overrides `config.ini`; live MIDI input remains block-rate). This stays
  experimental and is not enabled by the Emscripten defaults.
- `--allow-extended-pitch-bend` / `--no-allow-extended-pitch-bend`,
  `--lag-free-controllers` / `--no-lag-free-controllers`, and
  `--channel10-melodic-bank-select` / `--no-channel10-melodic-bank-select`
  override the corresponding `config.ini` booleans for this run (useful for
  reproducing desktop defaults on the Node/Emscripten CLI and vice versa).
- `--reverb` / `--no-reverb`, `--chorus` / `--no-chorus`, and
  `--variation` / `--no-variation` enable or bypass the three effect stages
  (matching `sxg_original_play`'s `--no-*` flags; overrides `config.ini`).
- `--alt-plugreset` / `--no-alt-plugreset` enable/disable alternate
  plugin-synth reset (dispose/recreate PVL voice engines on MIDI system
  reset; overrides `config.ini` `alternate_plugin_synth_reset`).
- `--pvl` / `--no-pvl` and `--sg` / `--no-sg` enable/disable the portable
  PolyVL and Speech Generation plugin reconstructions (44.1 kHz only).
  `[native] pvl` / `sg` default to `true` both in code and in the checked-in
  `config.ini`, so `sxg_native_play`, CLAP, and VST2 enable both unless a key
  is set to `false`. Explicit CLI flags override the config for
  `sxg_native_play`. Matching VL-bank (`33`/`81`/`97`) channels, VL SysEx
  voice assignments (`F0 43 10 4C 70 00 vv cc F7`), and SG model `0x5D` setup
  are routed by the portable plugin router and summed into the base engine's
  four-plane effect bus; non-44.1 kHz rates fall back to the base engine.
- `--offline` renders a MIDI file to WAV as fast as possible without opening
  an audio backend or realtime pacing (the WAV target is written immediately;
  requires a MIDI file).
- `--rate` selects 11025, 22050, or 44100 Hz (default 44100).
- `--poly N` sets the native engine voice limit (24–512, default 512).
- `--block FRAMES` sets the render block size (default 512).
- `--backend auto|waveout|audioqueue|alsa|pulse|jack|null` selects the output.
  `auto` uses WinMM `waveOut` on Windows, AudioQueue/CoreAudio on macOS, and
  ALSA on Linux when available, falling back to the silent realtime null
  backend. On Linux, `pulse` and `jack` open the corresponding ALSA PCM
  plugins while `alsa` uses the normal ALSA device list.
- `--tail SEC` sets the post-MIDI tail (default 2 seconds).
- `--duration SEC` stops playback early. In live mode playback runs until
  Q/Esc unless a duration is given.
- `--wav PATH` sets the recording target; default is `<song>.native.wav`
  (or `sxg_live.native.wav` in live mode).
- `--start-logging` begins recording immediately.

During playback, press **W** to toggle WAV logging on/off. The logger keeps a
single streaming WAV file and updates its header when toggled off or when the
process exits. Press **Q** or **Esc** to stop early. On Windows, a normal
console (`conhost`/Windows Terminal) is required for key polling; pipe input
does not provide interactive key events.

### Original-driver C++ player (32-bit, no Unicorn)

`sxg_original_play` is the C++ player that executes the original
`sxgxgwdm.sys` natively, or the Win9x `Sxgxgknl.vxd` when selected with
`--driver` or `[original] driver` in `config.ini`. It is a 32-bit executable:
it maps the driver PE into the process (at `0x10000`, or relocates it to
`0x30000000` when that address is unavailable), patches the kernel imports to
small Win32 shims, patches the privileged interrupt-flag guards, and calls
the original command dispatcher directly. It uses the driver's normal MMX DSP
path (mode 2) by default because that path matches the VST/XP chorus and
variation effect chains; the x87
path's legacy effect chain (`sub_20927`) renders chorus/variation significantly
weaker. Set `SXG_CPU_MODE=1` to force the old x87 path for A/B comparison. No
Python or Unicorn process is involved.

```bash
# build as 32-bit
cmake -S original -B build-win32 -A Win32
cmake --build build-win32 --config Release
# or, from a 32-bit toolchain:
cmake -S original -B build-win32 -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build-win32

# realtime MIDI file playback through the original driver
build-win32/sxg_original_play.exe --meta sxgbin41.tbl --wave sxgwave4.tbl song.mid

# live MIDI input
build-win32/sxg_original_play.exe --list-midi
build-win32/sxg_original_play.exe --list-devices
build-win32/sxg_original_play.exe --midi-device 0

# fast offline WAV render (same timing/quantization as sxg_render.py)
build-win32/sxg_original_play.exe --offline --wav out.wav song.mid
```

It supports the same `--backend`, `--rate`, `--duration`, `--tail`, `--wav`,
`--start-logging`, and W/Q/Esc controls as the native player. `--offline`
renders as fast as possible and starts WAV logging automatically.

On 32-bit Windows, `--driver` also accepts the Win9x LE VxD `Sxgxgknl.vxd`.
The player selects the WDM PE or Win9x LE path from the image signature;
non-32-bit-Windows builds report `VxD playback requires 32-bit Windows`. See
[`SXG_ORIGINAL_VXD_MAP.md`](../xg9x/SXG_ORIGINAL_VXD_MAP.md) for the
entrypoint and command map.

To use `Sxgxgknl.vxd` as the default playback engine through `config.ini`,
add:

```ini
[original]
driver = Sxgxgknl.vxd
```

Use the VxD's path when it is not in the config file's directory or the
working directory. `--driver` overrides this config value; leaving `driver`
unset or commented keeps the default WDM `sxgxgwdm.sys`. The player also reads
the shared `meta_bank`/`wave_bank` keys from `config.ini` when `--meta`/
`--wave` are not given. The default remains the 4 MB pair
`sxgbin41.tbl`/`sxgwave4.tbl`, which is compatible with both engines; the
2 MB package tables (`sxgbin21.tbl`/`sxgwave2.tbl`) are optional overrides.

On 32-bit Windows the original player can compose the PolyVL (`Sxgpvknl.vxd`)
and Speech Generation (`sxgsgknl.vxd`) VxD engines into the base four-plane
bus through command 20. Defaults come from the `[original]` section of
`config.ini` (`pvl`, `sg`, `pvl_driver`, `sg_driver`) discovered via
`SYXG50_CONFIG`, the executable directory and its ancestors, then cwd.
Default driver filenames are `Sxgpvknl.vxd` and `sxgsgknl.vxd`; paths in
`config.ini` resolve relative to the config file (falling back to cwd).
Override them with `--config PATH`, `--pvl`/`--no-pvl`, `--sg`/`--no-sg`,
`--pvl-driver PATH`, and `--sg-driver PATH`; CLI flags win over config. The
64-bit Windows launcher passes the resolved plugin settings to
`sxg_original_worker`.

Both plugin VxDs are 44.1 kHz only. PVL runs one `PvlEngine` per assigned
voice (polyphony 1, 256-frame warm-up before the first note). Eight one-voice
instances are preinitialized at configure and simultaneous voices render in
parallel on a bounded worker pool; channel reassignment or MIDI reset reuses
the existing instance, replays setup, and repeats the silent warm-up before
the next note. PVL routes VL
bank MSB `33`/`81`/`97` parts, bank LSB `112..119` with valid programs, plus
explicit `F0 43 10 4C 70 00 <voice> <channel> F7` assignments; unassigned
mono VL songs use voice 0 on the source channel. SG starts on
`F0 43 10 5D ...` configuration, accepts bank MSB `0x52`/`0x62` with bank LSB
`0` on its configured route (channel 0 in the demo songs), and suppresses
base notes only on channels accepted by the SG route table. Plugin four-plane
output is 44.1 kHz and is resampled 4:3 into the base command-20 internal
(3/4-rate) bus so pitch matches the base engine. When a plugin is disabled, at
a non-44100 Hz rate, or fails to load/initialize, its routing is dropped and
the base XG engine plays the normal AWM/capital-tone fallback; `--no-pvl
--no-sg` uses the plain command-7 path. PVL/SG composition is unavailable
on non-Windows builds (they keep the base path).

The Python/Unicorn reference and the native original-driver player both use
CPU mode 1 (x87) for filter/CC75 parity with VST/XP. Use `SXG_CPU_MODE=2` only
when comparing the driver's legacy MMX kernel path.

### VST playback/render tool (`sxg_vst_play`, 32-bit)

`build-win32/sxg_vst_play.exe` loads the 32-bit S-YXG50 VST DLL
(`D:/Apps/Audio/Vstplugins/ROMpler/S-YXG50/S-YXG50.dll`, SHA-256
`0a34eea43c56d2776c212a2378046437b14c1a710cd72efd7b02d0d1cf7cea5d`).
It supports realtime playback just like `sxg_original_play` and
`sxg_native_play`, plus an offline WAV-render mode:

```bash
# realtime playback with WAV logging on start (W toggles, Q/Esc stops)
build-win32/sxg_vst_play.exe --vst "D:/Apps/.../S-YXG50.dll" \
  --poly 512 --start-logging --wav out.vst.wav song.mid

# offline reference render for byte comparisons
build-win32/sxg_vst_play.exe --offline --vst "D:/Apps/.../S-YXG50.dll" \
  --block 512 --poly 512 --quantize --wav out.vst.wav song.mid
```

Realtime options mirror the other players: `--backend auto|waveout|audioqueue|alsa|null`,
`--offline`, `--start-logging`, `--quiet`, `--list-midi`, `--list-devices`, `--midi-device N`, and
running without a MIDI file opens a live MIDI input. `--quantize` delivers
each file block's events at delta 0, matching `sxg_original_play`'s
block-start dispatch for direct comparisons.

The DLL has one PE export, `main` (RVA `0x3610`, VA `0x10003610`), with the
standard VST 2 signature `AEffect* __cdecl main(audioMasterCallback)`. It calls
`audioMaster(1, ...)` (version), constructs the 0x104-byte `CPlugin`
(`sub_10003280`), runs `sub_100032D0` -> `sub_10002920` -> wrapper object
`sub_10030280` (`0x58` bytes, vtable `0x1004E110`), and returns the embedded
`AEffect` at `CPlugin+0x20`.

The returned `AEffect` has `magic='VstP'`, zero inputs, two outputs, flags
`0x131`, `dispatcher=0x10001000`, `process=0x100010A0`, and
`processReplacing=0x100010C0`.

Initialization (`sub_100032D0` / `sub_10002920` / `sub_10030330`):

- Constructs the 0x6A9C-byte engine object (`vtable 0x1004E138`).
- `sub_10017DE0(engine+4, mode)` selects the process/quality mode; default
  `syxgvst.ini` mode is `2` (XGlite debug overrides use 3, 7, or 11).
- Loads `SXGBIN41.TBL` (raw) and the wave file named at metadata+0x10
  (`SXGWAVE4.TBL`), decrypting the wave in place with the same byte-wise XOR
  `0x5C` transform as driver command 30 (`sub_10032B80`). The VST directory
  files have the same SHA-256 hashes as the project ROM files.
- Sets the wave pointer through engine vtable+0x28 (`sub_10003940`), parses
  the 17 metadata sections through vtable+0x04 (`sub_10003870` ->
  `sub_100043D0`, equivalent to driver command 17/0x14), sets the default
  wrapper settings (reverb/chorus/variation enabled, polyphony byte `32`,
  master gain index `101` where table `0x1004DF10` maps `101` to `1.0`), and
  runs engine vtable+0x0C (`sub_100038A0`, engine+24=32) and vtable+0x08
  (`sub_10003880` -> `sub_10005360`).
- `sxg_vst_play` overrides that startup polyphony to `--poly` (default 128)
  by reaching `CPlugin` (`AEffect-0x20`), its wrapper (`CPlugin+0xB0`), and
  the synth engine (`wrapper+8`), then calling engine vtable+0x0C and
  updating wrapper byte `+0xD` when the value fits in 8 bits. Values remain
  configurable in 32..512.

MIDI/event queue path:

- VST `effProcessEvents` (dispatcher opcode 25) is handled by
  `sub_10001A90` -> `sub_10003260`, which stores the `VstEvents*` pointer at
  `CPlugin+0xE0`. `processReplacing` consumes events in array order in its
  internal block loop: `VstMidiEvent` -> wrapper+0x08 (`sub_100305F0`) ->
  engine vtable+0x10 (`sub_10003700`); `VstSysexEvent` -> wrapper+0x0C
  (`sub_10030630`) -> engine vtable+0x14 (`sub_10003790`).
- The VST host therefore must preserve the chronological interleaving of
  short MIDI and SysEx events and keep the `VstEvents`/event backing buffers
  alive through `processReplacing` (the plugin stores the pointer and consumes
  it later in the render call).
- The original driver queue is confirmed in `sxgapi32.dll` `recMessage`:
  message 2 -> `sub_10001540` -> command 17/0x60 (`sub_30374` appends short
  events), message 3 -> `sub_10001560` -> command 17/0x61 (`sub_303BB` appends
  SysEx pointers), and message 4 -> `sub_10001510` -> command 17/0x00
  (`sub_30504` drains/ticks) then command 7 rendering. `sxg_original_play`
  uses those exact commands (`push_short`, `push_long`, `drain`, `cmd(7)`),
  preserving interleaved event order. If the driver's 0x2800-byte ring is
  full (return 67), the player drains the queued prefix and retries the event
  so ordering is never broken by overflow.

Initial comparison notes: a single note rendered by the VST and original
player matches at a fixed ~170-sample latency and ~5% level difference
(per-channel correlation 0.96; 0.996 after lag alignment). F-Zero quantized
to block-start dispatch still shows spectral differences, which is expected
while the VST's gain index (101) and effect defaults differ from
`sxg_original_play` defaults (polyphony 512, cpuload 90); use `--poly 512` on
both VST and original to remove the polyphony difference.

### Original-player polyphony initialization (verified)

The original player now issues the normal API open sequence commands `24`
(active stream) and `22` (`dword_573A0 = 1`, disable timing-based CPU
limiting) during `OriginalEngine::configure`. Without command 22, `sub_1731C`
recalculates `engine+0x6E0B8` from timing statistics and can clamp playback to
the constructor's 32-voice value; this was the cause of notes cutting off at
32 even though `--poly 512` had been sent through command 17/0x30.

The XG per-part element reserves are initialized by the existing command
17/0x20 reset path (`sub_3366B -> sub_39B5E -> sub_399BD(3) -> sub_398B0(3)`),
using table `byte_516F0`: drum parts (`0, 16, 32, 48`) reserve `0`, melodic
parts reserve `2`. A runtime dump after initialization confirmed those values.
Command 17/0x30's `word_E8CAC` remains the configurable voice-pool target
(`sub_3342B`), so `--poly` still changes allocation behavior.

Verification after the change (44.1 kHz, block 512):

- Dense 40-note same-channel test: original `--poly 32` RMS `1062.9`;
  original `--poly 512` RMS `1130.4`; VST `--poly 512` RMS `1154.8`.
- `LegendofHeroes4_Intro_XG.mid`, original vs VST at `--poly 512`: aligned
  correlation `0.8776` at lag 172 samples; RMS `9947.4` vs `10461.1`.

### Default effect type initialization (verified)

The VST engine starts with all three XG effect type bytes set to `1`
(`core+0x10..0x12 = 01 01 01`). The driver constructor `sub_2069C` only sets
the reverb type to `1`; chorus and variation type bytes remain `0`. Therefore
sending command 14/`0x1B` or `0x1C` enable flags alone leaves
`sub_1632B(1/2)` returning `0` and `sub_20587` marking chorus/variation as
bypassed (`dword_CBBA4` bit 1/2 set).

`OriginalEngine::configure` now sends command 14 subcommand `9` with packed
`0x01010001` when effects are enabled, matching the VST default types before
sending the individual `0x1A/0x1B/0x1C` enables. Verified state after
configure: `dword_CB909=0x00010101`, `byte_CBBAC=1`, `byte_CBBAD=1`,
`dword_CBBAE=0x01010101`, `dword_CBBA4=0x380` (chorus/variation bypass bits
cleared).

`JazzJackrabbit_XMAS94_Level1XGv100a.mid`, original vs VST at 44.1 kHz /
block 512 / poly 512:

- before: original RMS `11366.3`, spectral correlation `0.8912`
- after: original RMS `12689.1`, spectral correlation `0.9628`
- VST reference RMS `14333.5`

### Original-player CPU mode (verified)

The driver's CPU probe selects mode 2 (MMX) on modern hosts, but that path
diverges from VST/XP for the filter envelope. Isolated CC75 tests on the Rhodes
(`p6`) patch showed the MMX path staying much brighter at CC75=64/127 and
collapsing at CC75=0, while mode 1 matched VST:

| CC75 | VST high-band | mode 1 (`SXG_CPU_MODE=1`) | mode 2 (default) |
|---:|---:|---:|---:|
| 0 | -80.5 dB | silent tail | silent tail |
| 64 | -64.7 dB | -64.9 dB | ~-41 dB |
| 127 | -59.7 dB | -61.0 dB | ~-40 dB |

The original player now keeps the driver's native mode 2 (MMX) by default:
the MMX effect chain (`sub_21153`) matches VST/XP chorus and variation levels,
while the x87 effect chain (`sub_20927`) produces much weaker chorus (for
example the isolated chorus probe: x87 RMS 0.0242, MMX 0.0419, VST 0.0440).
The mode-2 filter-envelope divergence above is still present and remains a
tracked gap; `SXG_CPU_MODE=1` restores x87 for filter A/B testing. Preset
filter EG times/levels remain driver patch data plus user CC/NRPN offsets.
`AB_Obstacle.MID` now matches VST much more closely (mono RMS 0.1443 vs
0.1504, ratio 0.959; mid-band ratios 0.94-1.02).

CC75 is stored at `part+27`; the reset table sets it to `0x40` (64), verified
by the diagnostic dump (`part01 cc75=40`).

### Original-player render tick

The driver's command-17(0) drain tick updates voice and effect-processing
state. The player
originally drained once per 512-frame render block, giving isolated chorus
probe (CC91=0, CC93=127, CC94=0) side/mid `0.4066` and L/R correlation
`0.716`. An XP PC Stereo Mix capture of the same probe
(`F:/WinFast WorkArea/c127-xp.wav`) measured side/mid `0.601` and L/R
correlation `0.4685`.

`OriginalEngine::render` now follows the driver's 432/448-frame buffer
schedule at `unk_56F18` (starting at index 1, as `sub_157AD` does), buffering
leftover frames across caller blocks, and relies on the per-tick command-17(0)
drain instead of extra player-side drains. The historical 256-frame probe
matched the XP capture closely:

| Metric | XP capture | Old 512 tick | New 256 tick |
|---|---:|---:|---:|
| Side/mid ratio | 0.6010 | 0.4066 | 0.6017 |
| L/R correlation | 0.4685 | 0.7160 | 0.4683 |
| Best aligned correlation | 1.0 | 0.9343 | 0.9848 |

Best alignment is at a 222-sample offset; the XP capture is a stereo-mix
loopback with slightly different record gain, so compare ratios/waveforms
rather than absolute RMS. `cmd(29, 0, 0)` (default drum kit table selection)
is also now sent during initialization, matching `sub_15488`.

Examples:

```bash
# list MIDI input devices
sxg_native_play --list-midi
# list stereo audio outputs and MIDI inputs
sxg_native_play --list-devices

# play a MIDI file
sxg_native_play --meta sxgbin41.tbl --wave sxgwave4.tbl song.mid

# live hardware MIDI input to desktop audio
sxg_native_play --meta sxgbin41.tbl --wave sxgwave4.tbl --midi-device 0
```

Native SysEx/CC classification is in `native/sxg_sysex.{hpp,cpp}`:
`classify_sysex()` identifies GM/GM2/XG/GS resets, XG parameter writes, and XG
bulk dumps; `cc_role()` maps all 128 controller numbers using the recovered
handler table. `sxg_native_tool sysex-info` reports:
- `AB_Legacy.MID`: 25 SysEx (1 XG reset, 1 XG bulk dump, 23 XG parameter),
  1,198 CC events including 698 expression, 132 modulation, 52 NRPN MSB/LSB,
  26 reverb/chorus sends, and 19 variation sends.
- `Grounseed_Ending_XG.mid`: 0 SysEx, 2,477 CC events including 1,614
  modulation, 671 expression, and 14 bank-select MSB/LSB pairs.

The native MIDI control-state layer is in `native/sxg_midi_state.{hpp,cpp}`.
It tracks 16 part states (bank/program, volume/expression/pan/modulation,
envelopes, sends, pedals, pressure, bend, RPN/NRPN) and processes SMF/CC/SysEx
events. `sxg_native_tool midi-state` reports:
- `AB_Legacy.MID`: 4,282 note-on/off pairs, 1,198 CC, 25 SysEx, 1 XG reset,
  0 GM/GS resets, 24 XG parameter/bulk events.
- `Grounseed_Ending_XG.mid`: 3,438 note-on/off pairs, 2,477 CC, 0 SysEx,
  0 resets, 0 XG parameter events.
Both files end with active note count 0.

The native `sub_16DE4` parameter writer is in `native/sxg_voice_param.{hpp,cpp}`
with `sxg_param_tables.bin`. It covers single-parameter writes, the bulk-list
API, `sub_16CDE` pitch recomputation, filter enable/update helpers, and
`sub_16858` diagnostics; 59 emulator differential cases matched voice bytes,
diagnostic bytes, and engine side arrays across multiple groups/voices and
zero/nonzero baselines. The same module now ports the voice lifecycle:
`sub_16B05` start/restart, `sub_16D60` stealing, `sub_16A20` deactivation,
`sub_16A5C` spare-pool removal, `sub_16C15` steal selection, `sub_16AA2`
release, and `sub_169C2` pool reset. Lifecycle state matched the emulator for
start/restart, stealing, removal, release, and parameter-1280 stealing; 40
randomized `sub_16C15` cases also matched. Mode-1 render callback addresses
are stored in voice+360 for later renderer integration.

Still to port before the native engine is complete: the remaining alternate
reverb/chorus/variation effect kernels selected by `sub_1632B` (`sub_23944`,
`sub_220F8`, `sub_2225C`, `sub_24798`, and `sub_2499C` are ported in
`native/sxg_variation.{hpp,cpp}`), the voice callback renderer binding, and
the final CLI integration/differential audio harness.

## Next portable-engine work

Use this CLI as the differential oracle:

1. Native ROM/SMF layers are already in `native/` and are byte/event compatible
   with the Python tools. Wire the ported `sub_16B05`/`sub_16D60` voice
   lifecycle and `sub_16DE4` writer to the native voice renderer and
   envelope/filter/LFO state.
2. Port the four-channel mix and resampling kernels (`sub_18D6E`, `sub_18D3F`,
   `sub_18DBA`, `sub_18C7D`) with deterministic fixed-point/float semantics.
3. Port the effects and SysEx/CC front end, validating every parameter against
   emulator captures.
4. Replace the Unicorn host with the native engine and keep `sxg_render.py`'s
   CLI contract (MIDI file in, WAV or desktop audio out).
