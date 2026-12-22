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

## DB50XG manual feature checklist

Based on `db50xge-ownersmanual.pdf` (DB50XG Owner's Manual), sections 1–3,
tables 1-1 through 1-5, and the effect type/parameter lists. The DB50XG is the
command specification baseline for S-YXG50; S-YXG50-specific additions are
noted where the driver/emulator accepts extra CCs.

### Channel messages, CC, and RPN/NRPN

| Manual feature | Native status | Notes |
|---|---|---|
| Key On / Key Off (velocity, note range, drum Rcv Note on/off) | PARTIAL | note on/off and velocity threshold exist; velocity response, drum receive switches, and complete per-voice template behavior incomplete |
| CC0/32 Bank Select MSB/LSB (new bank effective on next Program Change) | PARTIAL | players store bank; XG/GS bank mapping and receive switches missing |
| CC1 Modulation (vibrato depth) | MISSING | stored only in the analysis model, not applied by `NativeEngine` |
| CC5 Portamento Time | MISSING | not applied |
| CC6/38 Data Entry MSB/LSB | MISSING | RPN/NRPN data-entry dispatch not implemented |
| CC7 Main Volume | PARTIAL | value stored in `NativeEngine`; voice gain/part mix application incomplete |
| CC10 Pan | PARTIAL | value stored; pan/voice mix application incomplete |
| CC11 Expression | MISSING | not stored/applied in `NativeEngine` |
| CC64 Hold1 (sustain) | MISSING | note-off does not defer release while pedal is down |
| CC65 Portamento on/off | MISSING | not applied |
| CC66 Sostenuto | MISSING | not applied; no held-note set |
| CC67 Soft Pedal | MISSING | not applied |
| CC71 Harmonic Content / resonance | MISSING | not applied to filter |
| CC72 Release Time | PARTIAL | release-rate table ported; exact voice envelope timing still differs |
| CC73 Attack Time | MISSING | not applied |
| CC74 Brightness / filter cutoff | MISSING | not applied |
| CC75 Decay Time (S-YXG50 driver extension) | MISSING | not applied |
| CC76/77/78 Vibrato Rate/Depth/Delay (driver extension; NRPN 01 08/09/0A on DB50XG) | MISSING | not applied |
| CC84 Portamento Control | MISSING | source-key portamento not implemented |
| CC91 Reverb Send | PARTIAL | stored and applied to voice send field; XG reverb engine/routing incomplete |
| CC93 Chorus Send | MISSING | not forwarded/applied |
| CC94 Variation Send | MISSING | not forwarded/applied |
| CC96/97 RPN Increment/Decrement | MISSING | not implemented |
| CC98/99 NRPN LSB/MSB | MISSING | NRPN parameter map not implemented |
| CC100/101 RPN LSB/MSB | MISSING | pitch-bend sensitivity, fine/coarse tuning, RPN null not implemented |
| CC120 All Sounds Off | PARTIAL | treated like all-notes-off; must immediately terminate voices without changing controllers |
| CC121 Reset All Controllers | PARTIAL | native resets its own controller subset differently from manual (manual resets modulation, expression, pedals, pitch bend, aftertouch, portamento control; does not reset RPN/NRPN numbers) |
| CC123 All Notes Off | PARTIAL | immediate reset; must respect Hold1/Sostenuto |
| CC124/125 Omni Off/On | MISSING | channel-mode handling absent |
| CC126 Mono / CC127 Poly | MISSING | channel-mode handling absent |
| Program Change | PARTIAL | players track program; XG/GS bank interaction, receive switches, and SysEx-selected part programs incomplete |
| Pitch Bend (`0xEn`) | MISSING | not dispatched to `NativeEngine`; no pitch-bend range application |
| Channel Aftertouch (`0xDn`) | MISSING | not dispatched/applied |
| Polyphonic Aftertouch (`0xAn`, effective notes 36–97) | MISSING | not dispatched/applied |

### DB50XG NRPN parameter map

All listed NRPNs are **MISSING** in the native engine.

- `01 08` Vibrato Rate, `01 09` Vibrato Depth, `01 0A` Vibrato Delay
- `01 20` Filter Cutoff Frequency, `01 21` Filter Resonance
- `01 63` EG Attack Time, `01 64` EG Decay Time, `01 66` EG Release Time
- `14 rr` Drum Filter Cutoff, `15 rr` Drum Filter Resonance
- `16 rr` Drum EG Attack Rate, `17 rr` Drum EG Decay Rate
- `18 rr` Drum Pitch Coarse, `19 rr` Drum Pitch Fine
- `1A rr` Drum Instrument Level, `1C rr` Drum Pan
- `1D rr` Drum Reverb Send, `1E rr` Drum Chorus Send, `1F rr` Drum Variation Send

### RPN and mode-message semantics

| Manual feature | Native status |
|---|---|
| RPN `00 00` Pitch Bend Sensitivity (default 2, range 0–24 semitones) | MISSING |
| RPN `00 01` Fine Tuning (`40` center) | MISSING |
| RPN `00 02` Coarse Tuning (`28..58`, `40` center) | MISSING |
| RPN `7F 7F` Null/cancel RPN and NRPN | MISSING |
| All Sounds Off keeps controller/Hold state | MISSING |
| All Notes Off honors Hold1/Sostenuto | MISSING |
| Omni Off/On, Mono, Poly channel modes | MISSING |

### System Exclusive

| Manual message/address | Native status | Notes |
|---|---|---|
| Universal Real Time Master Volume `F0 7F 7F 04 01 ss tt F7` | MISSING | no master volume SysEx dispatch |
| Universal Non-Realtime GM Mode On `F0 7E 7F 09 01 F7` | PARTIAL | classified and reset-dispatched; receive-mode/GM behavior incomplete |
| GM2 reset (classification only) | MISSING | classified but not dispatched by native players |
| XG Native Parameter Change `F0 43 1n 4C addrH addrM addrL data F7` | MISSING | only classification; parameter parser not implemented |
| XG System On `00 00 7E 00` | PARTIAL | resets voices/controllers/player state; full parameter reset not implemented |
| All Parameter Reset `00 00 7F 00` | MISSING | not implemented |
| Drum Setup Reset `00 00 7D nn` | MISSING | not implemented |
| System Master Tune `00 00 00` (4-byte data) | MISSING | not implemented |
| System Master Volume `00 00 04` | MISSING | not implemented |
| System Transpose `00 00 06` (`28..58`) | MISSING | not implemented |
| Effect1 addresses `02 01 xx` (Reverb/Chorus/Variation type, parameters, returns, pan, sends, connection/part, modulation depths) | MISSING | default reverb globals initialized; no SysEx parameter model |
| Multi Part addresses `08 nn xx` (element reserve, bank/program, Rcv channel/mode, part mode, note shift, detune, volume, velocity sense, pan, note limits, sends, vibrato/filter/EG, MW/bend/CAT/PAT/AC, receive switches, scale tuning, portamento, pitch EG, velocity limits) | MISSING | not implemented |
| Drum Setup addresses `3n rr xx` (pitch, level, alt group, pan, sends, key assign, Rcv note on/off, filter/EG) | MISSING | not implemented |
| XG Native Bulk Dump `4C` with byte count/address/data/checksum | MISSING | classification only |
| TG300 System/Effect/Multi Part parameter changes | MISSING | not implemented |
| TG300B Reset `F0 41 1n 42 12 40 00 7F 00 41 F7` | MISSING | not implemented |
| Master Tuning `F0 43 1n 27 30 00 00 mm 11 cc F7` | MISSING | not implemented |
| QS300 User Normal Voice Bulk Dump `4B` | MISSING | not implemented |
| Active Sensing `FE` / no-data timeout | MISSING | not implemented |

### Effects (DB50XG): kernel vs feature status

Manual specifies **11 Reverb types, 11 Chorus types, and 42 Variation types**,
all selectable/parameterised via Effect1 SysEx and mixed as system/insertion
effects.

| Manual feature | Native status | Notes |
|---|---|---|
| Reverb type MSB/LSB and parameters 1–16 | MISSING | kernel `sub_216F4` exists; type/parameter model and SysEx dispatch absent |
| Reverb return/pan | MISSING | defaults not wired from XG Effect1 state |
| Reverb send/return routing | PARTIAL | default reverb slice enabled; per-part/return behavior incomplete |
| Chorus type MSB/LSB and parameters 1–16 | MISSING | `sub_21AF4`/`sub_21E4C` ported, not wired |
| Chorus return/pan and send-chorus-to-reverb | MISSING | not wired |
| Variation type MSB/LSB and parameters 1–16 | MISSING | alternate kernels ported, not wired |
| Variation return/pan, send-variation-to-reverb/chorus | MISSING | not wired |
| Variation Connection (system/insertion) and Variation Part | MISSING | no routing model |
| Variation MW/Bend/CAT/AC1/AC2 control depths | MISSING | no controller-to-effect-depth model |
| Effect enable/disable + dry/wet + bypass masks | PARTIAL | fixed default `disable_mask=0x386`; no dynamic part/global control |
| All 11/11/42 effect type dispatch (`sub_1632B`) | MISSING | individual kernels exist, selection not integrated |

### Voice, drum, polyphony, and controller behavior

| Manual feature | Native status | Notes |
|---|---|---|
| 16 Parts with per-part program/bank/volume/pan/sends/controllers | PARTIAL | player/engine state partially modeled; XG Multi Part SysEx missing |
| 676 Normal Voices / 21 Drum Voices | PARTIAL | static prevoice/sample lookup and dynamic drum kit lookup partial; not validated over all voices/kits |
| One/two-element voices | PARTIAL | element selection exists, but native note-on allocates only one rendered element per note |
| Element reserve / part priority / last-note stealing | PARTIAL | voice pool and steal candidate ported; element reserve and part priority not modeled |
| Velocity sensitivity (depth/offset), note limits, velocity limits | MISSING | note-on selection velocity thresholds only; full scaling not applied |
| Multi Part Part Mode (Normal/Drum/Drums1/Drums2), note shift, detune, scale tuning | MISSING | drum channel lookup partial; SysEx/part-mode model absent |
| Portamento on/off/time/control | MISSING | not implemented |
| Hold1/Sostenuto/Soft pedal | MISSING | not implemented |
| Pitch bend sensitivity, fine/coarse tune, bend response | MISSING | not implemented |
| Channel/poly aftertouch response and CAT/PAT controls | MISSING | not implemented |
| MW/bend/AC1/AC2 amplitude/filter/pitch/LFO controls | MISSING | not implemented |
| Drum setup per-note pitch/level/pan/sends/alternate group/filter/EG | MISSING | dynamic drum descriptor fields partially used; setup editor/SysEx absent |
| Release envelope parity | PARTIAL | original `dword_47CC0`/`byte_511E0`/`sub_16DE4` release path implemented; tail timing still differs |

### Native implementation order

1. MIDI/CC feature completion: complete controller/part state, RPN/NRPN,
   pitch bend, aftertouch, sustain/sostenuto/portamento, and player/CLAP
   dispatch.
2. Voice/drum/release parity: full element/sample/template and drum descriptor
   fields, velocity/part scaling, and exact envelope timing.
3. XG SysEx: implement XG parameter/bulk/universal/tuning handlers from manual
   tables 1-1 through 1-5.
4. Reverb and Chorus parity: dynamic type/parameter loading, returns, sends,
   and effect processing.
5. Variation effects: system/insertion routing, 42-type selection, parameter
   model, control depths, and full effect-chain integration.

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
