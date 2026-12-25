# Reconstruction, CLI, and universal audio plan

## Objective

Produce a portable implementation of the S-YXG50 synth engine that can:

- accept MIDI from a file, a live MIDI input, or a simple event stream;
- use the original 2 MB or 4 MB wave set;
- reproduce the Control Panel settings (polyphony, CPU/quality limiting,
  reverb/chorus/variation, sample rate, 2 MB/4 MB waveset);
- render to a WAV file or a desktop audio device;
- build on non-XP/non-Windows hosts without a kernel driver.

The XP driver is the reference implementation. A separate optional bridge can
exercise the real WDM driver on a 32-bit XP-compatible machine.

## CLI surface (proposed; aligned to recovered behavior)

The original control-panel values map directly to driver/engine state, so expose
them as first-class flags and as `config.ini` keys. Prefer explicit human units
in the CLI while keeping the original numeric encoding internal.

```text
syxg50 [render] --midi FILE.mid --out FILE.wav [options]
syxg50 render   --midi FILE.mid --out FILE.wav --rate 44100 --poly 32
syxg50 render   --midi FILE.mid --audio "default"  --rate 44100
syxg50 play     --midi-in "device name" --audio "default"
syxg50 rom      --decrypt sxgwave4.tbl --out sxgwave4.pcm
```

Suggested flags (exact spelling can be finalized before implementation):

| CLI flag | `config.ini` key | Values | Driver meaning |
|---|---|---|---|
| `--rate` | `sample_rate` | `11025`, `22050`, `44100` | `fs` 0/1/2 |
| `--poly` | `polyphony` | `32..512` (panel presets 32/48/64/96/128/256/512) | `poly` |
| `--cpu-limit` | `cpu_limit` | `40..90` percent | `cpuload` |
| `--reverb` / `--no-reverb` | `reverb` | 0/1 | `reverb` |
| `--chorus` / `--no-chorus` | `chorus` | 0/1 | `chorus` |
| `--variation` / `--no-variation` | `variation` | 0/1 | `variation` |
| `--waveset` | `waveset` | `2MB`/`4MB` (or `0`/`1`) | `waveset` |
| `--easyset` / `--no-easyset` | `easyset` | 0/1 | `easyset` |
| `--taskbar` / `--no-taskbar` | `taskbar` | 0/1 | `taskbar` (CLI is a no-op; kept for config parity) |
| `--midi` | `midi_file` | path | SMF input for offline render |
| `--midi-in` | `midi_device` | backend-specific name | live MIDI input |
| `--out` | `wav_path` | path | WAV output |
| `--audio` | `audio_device` | backend-specific string | desktop output |
| `--config` | — | path | load/save settings |
| `--realtime` / `--offline` | `realtime` | bool | live pacing vs fast deterministic rendering |
| `--no-debugger-patches` | — | — | not needed unless an anti-debug path is found; project policy is to always strip anti-debug in the reimplementation |

Rules:

- CLI flags override `config.ini`; explicit `--config` values override defaults.
- `waveset=4MB` chooses `sxgbin41.tbl` + `sxgwave4.tbl`; `2MB` chooses
  `sxgbin21.tbl` + `sxgwave2.tbl`.
- Reverb/chorus/variation on the XGlite-capable/reduced branch must follow the
  driver's `sub_15BD3` behavior (see [`03-ioctl-config.md`](03-ioctl-config.md))
  rather than blindly applying flags when the engine feature mask disables them.
- `poly` is clamped to 32..512; `cpuload` to 40..90; `fs` to 0..2.
- The engine's internal 44.1 kHz resampling and voice-limit behavior should be
  honored exactly for the reference output; a future extended mode may
  decouple output rate from the synth rate.

 ## Implemented support tools

 - `tools/sxg_rom.py` — decodes `sxgwave2/4.tbl` (encrypted, stage-1, or
   already-plain input, with auto-detection) using `sxgbin21/41.tbl`, emits
   `rom/decrypted/*.plain.bin` and manifests, and decodes `sxgmasys.tbl`.
- `tools/sxg_emu.py` — Unicorn x86-32 host for `sxgxgwdm.sys`; maps the PE,
  stubs kernel imports, executes the original command dispatcher, loads
  metadata/wave ROMs, dispatches MIDI/SysEx, and renders PCM.
 - `tools/sxg_render.py` — working reference CLI (`render` → stereo WAV;
   `play` → Windows desktop playback) with control-panel-equivalent flags
   (`--rate`, `--set`, `--poly`, `--cpuload`, reverb/chorus/variation). Both
   supplied MIDI files were rendered end-to-end at 22050 Hz/2 MB; see
   `07-emulator-cli.md`. This is the oracle while the native portable engine is
   written, not the final reimplementation.
- `native/` — first portable C++17 components with CMake build:
  - `sxg_rom.{hpp,cpp}`: metadata parsing, stage-1 decrypt/inverse, union-based
    stage-2 decode, `auto|encrypted|stage1|plain` input detection,
    `sxgmasys` decode.
  - `sxg_smf.{hpp,cpp}`: format 0/1 SMF parser with running status, tempo map,
    SysEx normalization, and event timing.
  - `sxg_dsp.{hpp,cpp}`: bit-exact mode-1 x87 resampling/output kernels
    (`sub_18B5A`, `sub_18AC7`, `sub_18995`, `sub_18D3F`, `sub_18D6E`,
    `sub_18DBA`, `sub_18C7D`, `sub_17BD9`), including the 24-bit truncating
    FPU control-word behavior, plus `sub_25679` dry-gain slice scaling,
    the `sub_2561D`/`sub_255C1`/`sub_25565` effect-ring slice scalers, and
    the `sub_250E0`/`sub_251F5`/`sub_25374` effect wrapper state/mix logic
    with `EffectKernel` hooks for the unported effect kernels.
  - `sxg_voice.{hpp,cpp}`: pre-voice/element lookup (`sub_3F468`), sample-record
    selection (`sub_3F56F`), and `sub_16B05` sample bounds.
  - `sxg_voice_render.{hpp,cpp}`: bit-exact mode-1 voice renderers
    `sub_28484` (8-bit) and `sub_28F14` (16-bit), including pitch/LFO ramps,
    envelopes, filter stages, and the stage-1 sample XOR conversions.
  - `sxg_tables.{hpp,cpp}` + `sxg_tables.bin`: static `41BB0`/`43BB0`/`45BB8`
    lookup tables extracted from the driver `.rdata`; `sxg_param_tables.bin`
    holds the `47CC0`/`47D40`/`47EC0`/`47BC0` parameter tables.
  - `sxg_voice_param.{hpp,cpp}`: native `sub_16DE4` per-voice parameter writer,
    `sub_16CDE` pitch recomputation, `sub_167E8`/`sub_16824` filter updates,
    and `sub_16858` voice diagnostic fields. Includes the `0x80000000` bulk
    list entry point and the voice lifecycle: `sub_16B05` start (`start_voice`),
    `sub_16D60` stealing (`steal_voice`), `sub_16A20` deactivation,
    `sub_16A5C` spare-pool removal, `sub_16C15` steal selection, `sub_16AA2`
    release, and `sub_169C2` full pool reset. Callback addresses
    (`0x188FE`/`0x1893D` for mode 1) are stored in voice+360 for later
    renderer integration.
  - `sxg_reverb.{hpp,cpp}`: native `sub_216F4` default reverb kernel
    (`off_57318` target), including its delay-line state, coefficient/tap
    layout, and `render_reverb_kernel` `EffectKernel` adapter.
  - `sxg_variation.{hpp,cpp}`: native `sub_23944`, `sub_220F8`, `sub_2225C`,
    `sub_24798`, `sub_2499C`, and `sub_24DE3` kernels with `EffectKernel`
    adapters.
  - `sxg_effect_buffer.{hpp,cpp}`, `sxg_effect_kernels.{hpp,cpp}`: native
    `sub_239E4`/`sub_23A17` S16<->F32 conversions and the remaining
    `sub_1632B` kernels: `sub_21AF4`, `sub_21E4C`, `sub_22518`, `sub_22994`,
    `sub_22E80`, `sub_23308`, `sub_2367C`, `sub_23B30`, `sub_23FA6`, plus
    the `sub_23A94`/`sub_23AC8`/`sub_23AFC` wrappers. All were
    differential-tested bit-exact against the emulator under the driver's
    x87 control word.
  - `sxg_engine.{hpp,cpp}`: native engine facade owning the 512 primary/spare
    voice pools, parameter/lifecycle state, voice-render tables, reverb buffer,
    and effect state, with a `render_block` entry point for future CLI/MIDI
    integration.
  - `sxg_render_pipeline.{hpp,cpp}`: native block pipeline composing active
    voice slots (`unk_6C034` pending-frame scheduling, `sub_17A14` semantics;
    `NativeVoiceSlot` shares `VoiceParamState` with the parameter/lifecycle
    layer, and `render_engine_block` syncs active voices and pending frames),
    the ported voice renderers, the four-slice ring mixer, and the stereo
    output kernel. A single-voice 256-frame block with effects bypassed
    matches `sub_17E79`/command 7 emulator output byte-for-byte. An optional
    `EffectConfig` applies the `sub_25679` dry-gain stage and the
    `sub_2561D`/`sub_255C1`/`sub_25565` slice scalers according to
    `dword_CBBA4`; the effects-off configuration is `CBBA4 = 0x3e7`.
    `compute_effect_disable_mask` ports the `sub_20587` mask logic;
    `process_effect_ring` runs the complete `sub_20927` chain
    (`sub_250E0`/`sub_251F5`/`sub_25374` wrappers included). The default
    `sub_216F4` reverb kernel and all `sub_1632B` alternate effect kernels
    are available through `render_reverb_kernel`, `sxg_variation.cpp`, and
    `sxg_effect_kernels.cpp`.
  - `sxg_sysex.{hpp,cpp}`: SysEx classification (GM/GM2/XG/GS resets, XG
    parameters/bulk dump) and the 128-entry CC role map derived from
    `docs/06-dsp-engine.md`.
  - `sxg_midi_state.{hpp,cpp}`: 16-channel control-state model driven by SMF
    events, CC messages, RPN/NRPN, bank/program changes, and GM/XG/GS resets.
  - `sxg_native_tool.cpp`: `rom-info`, `rom-decode`, `smf-info`, `sys-decode`,
    `prevoice`, `sysex-info`, `midi-state`.
  Verified against the Python/emulator outputs: both 2 MB/4 MB encrypted wave
  decodes are byte-identical to `rom/decrypted/*.plain.bin`, `sxgmasys` decode
  matches, both supplied MIDIs produce the same event counts/durations (18,042
  events/143.287 s and 13,884 events/126.075 s), DSP differential tests are
  bit-exact, and 4,224 pre-voice / 38,016 sample-record lookup queries match the
  emulator. `sysex-info` classified all 25 `AB_Legacy.MID` SysEx events
  (1 XG reset, 1 XG bulk dump, 23 XG parameter messages) and 1,198 CC events;
  `Grounseed_Ending_XG.mid` has 0 SysEx and 2,477 CC events. The native
  `sub_25679` dry-gain scaling matched the emulator for finite float bench
  inputs across multiple frame counts and gains. The
  `sub_2561D`/`sub_255C1`/`sub_25565` slice scalers matched the emulator on
  finite ring buffers across frame counts 64/200/256. The
  `process_effect_ring` (the complete `sub_20927` chain with null kernel
  hooks) matched the emulator across 180 mask/state/source/frame cases,
  including activity latches and cross-slice mixes. The default `sub_216F4`
  reverb kernel matched the emulator on ring, delay-buffer, and state data
  across frame counts `1..256` and cursor positions; the full chain with
  `off_57318 = sub_216F4` matched 24 additional emulator cases.
  `render_engine_block` also matched an emulator command-7 256-frame
  single-voice block byte-for-byte in PCM after normalizing voice wave offsets;
  post-block voice state matched except for the emulator-owned output pointer
  at voice+8. The `sub_23944`, `sub_220F8`, `sub_2225C`, `sub_24798`, and
  `sub_2499C` variation kernels matched the emulator on ring output, delay
  buffer, and filter/feedback state across frames/cursors.
  `compute_effect_disable_mask`
  matched `sub_20587` on 250 randomized/edge-case configurations. The parameter
  writer matched
  emulator voice bytes, diagnostics, and engine side arrays across 22
  zero-baseline, 24 nonzero-baseline, and 13
  group/voice-indexed differential cases (including `sub_16858` updates and
  `group_data` writes). Voice-lifecycle scenarios matched emulator state for
  start/restart, stealing, spare-pool removal, release, and parameter-1280
  stealing; 40 randomized `sub_16C15` steal-selection cases matched.
- `tools/sxg_midi_cli.py` — Windows-only WinMM bridge for validating the real
  XP driver. `list` enumerates MIDI-out devices; `play --midi FILE.mid` parses
  an SMF (format 0/1), merges tracks/tempo map, sends short messages and
  SysEx through `midiOutShortMsg` / `midiOutLongMsg`, and selects a device by
  index or name substring (default: `YAMAHA XG WDM SoftSynthesizer`). The
  original `sxgapi32.dll` explicitly enumerates WinMM MIDI-out devices with
  `midiOutGetDevCapsA` and looks for the names `YAMAHA XG WDM SoftSynthesizer`
  / `YAMAHA XGlite WDM SoftSynthesizer`; on a correctly installed XP system
  this is the intended bridge, and Windows routes the synthesized audio to the
  desktop device. WAV capture is via a loopback/Stereo Mix input or the future
  portable renderer.
  - Verified locally: SMF parsing/dry-run on both supplied MIDI files; device
    enumeration; real open/short/SysEx send on a `loopMIDI Port` test device
    with a generated SMF. It has not been exercised against an installed
    S-YXG50 XP driver in this environment.

## Audio and MIDI backends

Recommended layering:

- **Core DSP**: platform-independent C/C++ (or Rust) library with:
  - synth state, voice manager, envelopes, filters, LFOs, effects;
  - deterministic float/int rendering at 44.1 kHz;
  - sample loader supporting encrypted wave ROM, decrypted PCM, and metadata
    tables.
- **MIDI front end**:
  - SMF parser/player (tempo map, running status, SysEx, XG/GM resets);
  - live MIDI input abstraction (WinMM `midiIn`, ALSA sequencer, CoreMIDI);
  - optional CLI-only event text for tests.
- **Audio back end**:
  - WAV writer (16-bit signed PCM stereo, optional 24-bit/float for debugging);
  - Windows WASAPI or `waveOut` (for the XP-compatible bridge, WinMM `waveOut`
    matches the original era);
  - Linux PipeWire/ALSA/PulseAudio; macOS CoreAudio;
  - optional PortAudio/SDL/miniaudio portable single-file backend.
- **XP bridge (optional, 32-bit)**:
  - A 32-bit helper can use the same `KSCATEGORY_AUDIO` enumeration as
    `sxgapi32.dll` and either:
    - send MIDI through the DirectMusic/PortDMus stream (the intended path), or
    - call `DeviceIoControl(0x1DE004)` command 7 to pull PCM after setting up
      the same engine state, if the final command sequence is verified.
  - The bridge is for validation/reference comparison, not the universal build.

## Reference-vs-portable strategy

1. **Finish the static map**
   - Export Hex-Rays pseudocode for all 1419 functions to
     `docs/decompiled/` (one file per address/symbol) and maintain the current
     `function-map.md`/`function-map.csv`.
   - Normalize the semantic names for commands and COM methods.
2. **Recover the synth core**
   - Map the 512×364-byte voice/state arrays created by `sub_18188`.
   - Trace `sub_17E79` → `sub_17BEE` / `sub_17D57` / `sub_17D9B` /
     `sub_17E12` to identify event timing, voice allocation, mixing, effects,
     and output scaling.
   - Trace `sub_15E97`/`sub_30BD6`/`sub_3024C` to recover sample descriptors
     and decode the 17 metadata sections.
   - Identify the exact semantics of commands 12/13 (encoded per-voice
     parameter set/get) and 26/27/28/29 (sample/instrument/engine state).
3. **Build the reference offline renderer**
   - Start with stage-1 + stage-2 decoded wave data and a single voice;
     validate against the real driver on a 32-bit XP VM or captured PCM.
   - Add MIDI channel/program/pitch-bend/CC handling and XG SysEx reset.
   - Add reverb/chorus/variation and polyphony/CPU limiting.
4. **CLI and WAV output**
   - Drive the reference renderer from SMF and live MIDI; add deterministic
     offline WAV output for regression tests.
5. **Live desktop audio**
   - Add platform audio backends; keep WAV as the conformance format.
6. **Portable builds**
   - Keep the core free of Win32/PortCls dependencies; provide CMake and CI
     builds for Windows/Linux/macOS.

## ROM encryption policy (per request)

- Keep **support for encrypted wave ROM**: accept `sxgwave2.tbl` /
  `sxgwave4.tbl` in the original form and decrypt in memory.
- Also emit/provide **permanently decrypted** ROM artifacts for convenience, but
  do not require them:
  - raw stage-1 decrypted bytes (the form held at `engine+0x10028`), and/or
  - fully decoded sample PCM once the metadata sample boundaries are known.
- The decoder must detect an already-decrypted file rather than corrupting it:
  - validate the known metadata/wave relationship, sample plausibility, and
    decrypt idempotently only when the encrypted pattern is present.
- Command 11's in-place XOR `0x5C` path is separate from command 30's whole-file
  transform and must be handled as its own accepted input form if a file/path
  is encountered.
- Do not bake a single wave set into the binary: `waveset` remains runtime
  selectable.

## Anti-debug policy

- Static checks found no anti-debug imports or PEB/debugger checks.
- `rdtsc` in the command-17 CPU path is timing for the CPU-load limiter, not a
  debugger test. Do not mistake it for anti-debug and do not copy it as a
  requirement of the portable core.
- If a later path is found that branches on debugger state, patch it out of the
  reference/bridge and **do not** reproduce it in reconstructed code. Record it
  in this document with the exact address and patch.

## Validation inputs

User-provided MIDI files:

| File | Size | SMF summary |
|---|---:|---|
| `D:/MY SHIT/My Music/Sequences/Complete/Grounseed_Ending_XG.mid` | 43,290 | SMF format 1, 15 tracks, division 120; no `F0 43 10 4C` XG Reset sequence found in the raw bytes |
| `D:/Downloads/AB_Legacy.MID` | 66,662 | SMF format 1, 19 tracks, division 480; contains at least one `F0 43 10 4C` XG SysEx sequence |

Recommended acceptance checks:

1. Offline WAV render of both files at 44.1 kHz, default 32 voices, 4 MB
   waveset, effects on.
2. Deterministic hash comparison between repeated offline runs.
3. Channel/program/pitch-bend/CC coverage from each file; verify XG SysEx reset
   handling in `AB_Legacy.MID`.
4. CPU/polyphony stress runs at `--poly 512` and `--cpu-limit 40/90`.
5. Decode both encrypted and pre-decrypted wave sets and verify identical PCM.
6. No debugger-detection behavior in either build.

## Risks / open gaps

- The engine is a 1990s/2001 32-bit x86 DSP implementation; exact fixed-point
  rounding and sample interpolation matter for bit-identical output.
- The metadata 17-section layout and 512-voice state arrays are not fully
  decoded yet.
- DirectMusic event semantics (channel-mode messages, XG SysEx, clock/sync)
  need to be traced through `sub_12A92` / `sub_17E79`.
- The optional XP IOCTL bridge must handle 32-bit user pointers; a 64-bit host
  must use a 32-bit helper or DirectMusic.
- `sxgmasys.tbl` is a XOR+bit-rotate encoded setup/feature record whose decoded
  payload references `sxgbin41.tbl` and `sys50.ini`. Its remaining field names
  and validation/expiry path must be understood before reproducing
  install/startup behavior (and should not be treated as anti-debug unless
  evidence shows that).
