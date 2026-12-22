# Native S-YXG50 progress ledger

Status key:

- **DONE** — implemented in `native/` and checked against the original driver/emulator for the stated scope.
- **PARTIAL** — useful implementation exists, but behavior or parameter coverage is incomplete.
- **PORTED, UNWIRED** — kernel math exists and was differential-tested, but `NativeEngine` does not select/invoke it in normal playback.
- **MISSING** — no portable implementation or dispatcher yet.
- **REFERENCE ONLY** — verified with the Python emulator or the 32-bit original-driver player, not the native engine.

This ledger tracks the portable native engine. The 32-bit original-driver
player and `tools/sxg_render.py` are reference oracles, not completed native
parity.

## Current verified baseline

| Area | State | Evidence |
|---|---|---|
| ROM/metadata parsing and decryption (2 MB / 4 MB) | DONE | `native/sxg_rom.{hpp,cpp}`; byte-identical decrypted wave dumps and metadata counts |
| SMF parsing and tempo map | DONE | `native/sxg_smf.{hpp,cpp}` |
| Core voice renderer kernels `sub_28484` / `sub_28F14` | DONE | `native/sxg_voice_render.{hpp,cpp}`; bit-exact scoped probes |
| Mode-1 resampling/output kernels | DONE | `native/sxg_dsp.{hpp,cpp}` |
| Effect ring wrapper/scaler/mix kernels | DONE | `native/sxg_dsp.cpp`, `native/sxg_render_pipeline.cpp`; differential-tested with null kernels |
| Reverb kernel `sub_216F4` | DONE (kernel), PARTIAL (configuration) | `native/sxg_reverb.{hpp,cpp}`; default state initialized in `NativeEngine::configure`; default reverb is wired in `sxg_engine.cpp` |
| Alternate XG effect kernels from `sub_1632B` | PORTED, UNWIRED | `native/sxg_variation.{hpp,cpp}`, `native/sxg_effect_kernels.{hpp,cpp}`; individual kernels differential-tested, but not selected or invoked by `NativeEngine` |
| Native players/CLI/CLAP plumbing | DONE | `sxg_native_play`, `sxg_native_tool`, `syxg50_clap.clap` build; live MIDI, file playback, WAV logging, waveOut prefill |
| Native pitch mapping | DONE for tested melodic path | output-rate pitch divisor fixed; program-0/note-60 peak `262 Hz` matches reference |
| Native XG drum mapping | PARTIAL | section-4 kit lookup and descriptor pitch/sample fields in `sxg_engine.cpp`; drum-36 reference correlation `0.924`; dynamic drum envelope/filter fields still need matching |
| Native release envelope | PARTIAL | derived from `sub_3C2CC`, `dword_47CC0`, `byte_511E0`, `sub_16DE4`; current tail still decays faster than reference |
| Full XG SysEx parameter frontend | MISSING | `native/sxg_sysex.cpp` classifies messages; players apply reset messages only |
| Full parity for all provided test MIDIs | REFERENCE ONLY | 54 Yamaha demo renders and extra MIDIs were validated through the reference path in `tools/sxg_render.py` |

## Outstanding work: XG DSP effects

The kernel implementations are not the remaining blocker for effects. The
missing work is effect selection, configuration, state/coefficient loading,
and routing into the native engine.

### Reverb

- **DONE:** `sub_216F4` kernel port and default coefficient/tap initialization
  (`native/sxg_reverb.cpp`).
- **DONE:** default reverb slice (slice 1) is enabled in
  `NativeEngine::configure()`.
- **PARTIAL:** CC91 send changes update the voice field for active/new notes,
  but the complete original send/return path is not verified.
- **MISSING:** XG reverb type/parameter SysEx (`0x0201xx` addresses), reverb
  return level, edit parameters, master/part effect disable semantics, and
  dynamic coefficient recalculation.
- **MISSING:** selection between default `sub_216F4` and alternate reverb
  kernels when the original `sub_1632B` path changes the effect type.

### Chorus

- **PORTED, UNWIRED:** `sub_21AF4` and `sub_21E4C` in
  `native/sxg_effect_kernels.cpp`; both passed kernel-level differential tests
  but neither is installed as `effects_.kernel_slice2` or initialized by
  `NativeEngine`.
- **MISSING:** chorus delay-line/state allocation, default coefficients,
  effect-type selection, parameter updates, CC93 send handling, and slice
  2/3 return/mix configuration.
- **MISSING:** XG chorus parameter SysEx handlers.

### Variation / alternate effects

- **PORTED, UNWIRED:** `sub_23944`, `sub_220F8`, `sub_2225C`, `sub_24798`,
  `sub_2499C`, and `sub_24DE3` in `native/sxg_variation.cpp`; `sub_22518`,
  `sub_22994`, `sub_22E80`, `sub_23308`, `sub_2367C`, `sub_23B30`, and
  `sub_23FA6` in `native/sxg_effect_kernels.cpp`; wrappers `sub_23A94`,
  `sub_23AC8`, and `sub_23AFC`.
- **MISSING:** `sub_1632B` runtime effect-type dispatch that maps XG effect
  program/type values to the correct kernel and state layout.
- **MISSING:** variation delay buffers/state allocation, parameter
  initialization, CC94 send handling, per-part disable/enable state, and
  variation effect output mixing.
- **MISSING:** XG variation effect parameter SysEx handlers, including the
  `0x30xxxx` addresses used by the test sequences.

### Effect subsystem wiring gaps

- `NativeEngine::configure()` currently hard-codes `disable_mask = 0x386`
  and only installs `kernel_slice1`; `kernel_slice2` and `kernel_slice3` are
  null.
- There is no common effect-state registry or `sub_1632B` selector in the
  native engine.
- Effect coefficients are initialized only for the default reverb state; no
  chorus/variation coefficient model exists.
- `EffectConfig` bypass masks, dry gains, and cross-slice gains are not driven
  by the original part/global effect enable and return registers.
- The original `dword_CBBA0` shared effect workspace and per-effect state
  layouts have not been instantiated in one native object.
- No per-effect A/B verification harness exists in the repository yet.

## Outstanding work: XG SysEx / MIDI frontend

`classify_sysex()` recognizes GM, GM2, XG, GS resets, XG parameter writes, and
XG bulk dumps, but `NativeEngine` does not apply parameter messages.

| Feature | State | Notes |
|---|---|---|
| XG reset (`F0 43 1n 4C 00 00 7E 00 F7`) | PARTIAL | Players reset voices/controllers and local bank/program state; CLAP SysEx path needs the same full reset coverage |
| GM reset / GM2 reset | PARTIAL / MISSING | GM reset classified; GM2 classification exists but is not dispatched by the native players |
| GS reset / GS parameters | MISSING | classification only |
| XG parameter write (`0x4C`) | MISSING | parser/dispatcher not implemented |
| XG bulk dump (`0x49`) | MISSING | parser/dispatcher not implemented |
| XG master parameters (`0x00xxxx`) | MISSING | including master volume and transpose used by test MIDIs |
| XG multipart parameters (`0x08 nn xx`) | MISSING | volume/pan/sends/program/bank/velocity/part behavior |
| XG effect parameters (`0x02xxxx`, `0x30xxxx`) | MISSING | reverb/chorus/variation type and edit parameters |
| GS drum/bank and GM2 bank behavior | MISSING | current native routing only handles a basic XG drum-channel kit map |

### MIDI / CC gaps

Implemented native CC dispatch is limited to:

- CC 0 / 32 (bank select, tracked by players)
- CC 7 / 10 (stored, but not yet applied to the voice template/part mix)
- CC 72 (release time storage and release-rate calculation)
- CC 91 (reverb send storage and active-voice send update)
- CC 120 / 123 (all notes off), CC 121 (reset controllers)

Still missing or incomplete:

- pitch bend (`0xEn`) and pitch-bend range/RPN handling
- channel pressure (`0xDn`) and polyphonic aftertouch (`0xAn`)
- modulation (CC1), volume/expression/pan application (CC7/CC10/CC11)
- sustain (CC64), sostenuto (CC66), soft pedal (CC67), portamento (CC5/CC65/CC84)
- resonance, attack/decay/release, brightness, vibrato rate/depth/delay (CC71–78)
- CC93 chorus send and CC94 variation send
- RPN/NRPN data entry, increment/decrement, and reset-to-default behavior
- all-sound-off semantics distinct from all-notes-off
- programmed SysEx/part state changes and program/bank mapping through XG/GS tables
- channel-group / multi-part logical routing parity

## Outstanding work: voice, drum, and envelope parity

- Voice templates still use a fixed baseline template plus selected fields
  derived from prevoice metadata. Remaining per-element fields (attack/decay
  parameters, filters, LFOs, part-level volume/pan/expression, pitch bend) need
  to be mapped from the original `sub_351E4`/`sub_355AF`/`sub_37AD2` path.
- Dynamic drum descriptors currently provide sample bounds, format byte,
  pitch, and release rate. The remaining descriptor fields used by the original
  dynamic drum setup (drum EG/filter/level fields) are not yet applied.
- The release formula now uses the original `dword_47CC0` and `byte_511E0`
  tables, but the native tail still differs from the reference in time-domain
  comparisons; voice-template state and render scheduling need exact matching.
- 2 MB versus 4 MB patch differences beyond the tested program-0/note-60 path
  still need systematic differential coverage.

## Test matrix for closing the gaps

The original driver path is available as the oracle:

```bash
# Python/Unicorn reference renderer
python tools/sxg_render.py render --midi song.mid --out ref.wav \
  --rate 44100 --set 4

# 32-bit original-driver renderer
sxg_original_play.exe --offline --meta sxgbin41.tbl \
  --wave sxgwave4.tbl --wav original.wav song.mid

# Native portable renderer
sxg_native_play.exe --meta sxgbin41.tbl --wave sxgwave4.tbl \
  --backend null --start-logging --wav native.wav song.mid
```

Required cases before marking each item DONE:

1. **Effect kernel wiring:** render identical short notes with effects off,
   reverb only, chorus only, and variation only; compare reference and native
   PCM/RMS/spectrum and effect state dumps.
2. **Effect parameter SysEx:** create minimal XG SysEx messages for reverb,
   chorus, and variation type/parameter/return writes; verify native parameter
   state and output against the reference.
3. **MIDI/CC parity:** exercise every mapped CC/RPN/NRPN and SysEx reset type on
   a fixed note pattern; compare note-on voice state and output.
4. **Drum parity:** render every note of the standard XG drum kit(s) for
   2 MB and 4 MB metadata, compare sample selection, pitch, envelope, and level.
5. **Release parity:** render note-off cases across CC72 values 0..127 and
   rates 11025/22050/44100; compare envelope timing and tail length.
6. **Full-song parity:** only after the focused tests above, rerun the 54
   Yamaha demo MIDIs plus the extra XG sequences through both reference and
   native paths and compare per-window RMS, spectral/envelope differences, and
   saved WAV artifacts.

## Scope correction

Prior parity runs over the 54 Yamaha demo files and extra MIDI sequences
validated the **reference emulator/original-driver renderer**. They did not
prove native-engine parity. The repository README now states this explicitly.
