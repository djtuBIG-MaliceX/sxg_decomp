# Effect driver port and MIDI parity validation (2026-12-24)

This note records the effect-engine parity work and the 30-second parity sweep
over the five nominated MIDI files and the Yamaha `Awm_songs/` corpus. The VST
S-YXG50 render (`sxg_vst_play --quantize`) is the accuracy reference whenever
the original driver and VST disagree; original-versus-VST deltas are recorded
below before interpreting native residuals.

## Comparison method

- Rate 44.1 kHz, block 512, polyphony 512.
- Original driver: `sxg_original_play --offline --rate 44100 --block 512 --poly 512 --wav ... --start-logging song.mid`.
- VST reference: `sxg_vst_play --offline --rate 44100 --block 512 --poly 512 --quantize --wav ... song.mid`.
- Native: `sxg_native_tool native-render sxgbin41.tbl sxgwave4.tbl song.mid out.wav 44100`.
- Metrics are computed over the first 30 seconds: global RMS ratio (`A/B`),
  envelope correlation on 50 ms windows (`envc`), spectral-profile cosine
  similarity (`specC`), and L/R correlation + side/mid RMS ratio. `LRcorr=a/b`
  and `side/mid=a/b` list `A/B` for the two files in that comparison.

## 2026-12-25 page-39 audit and Yaponskaya parity recheck

- Audited `db50xge-ownersmanual.pdf` page-39 effect type lists and the
  page-40..43 parameter/base-range tables against the source driver.
- Fixed `NativeEngine` Effect1 dispatch to cover all page-39 reverb, chorus,
  and variation types: reverb `10/00`, `11/00`, `13/00` -> internal 9/10/12;
  chorus `41/42/43` LSB `03..08` plus `43/07` -> internal 12..20; variation
  `41/08` -> f0:20, `42/08` -> f0:21, `43/08` -> f0:22, `43/01` -> f0:9,
  `48/08` -> f1:2, `40/00`/unknown nonzero -> THRU f0:1. All 42 active
  page-39 variation mappings now wire driver kernels.
- `native/sxg_effect_driver.cpp`: replaced all 14 stub builders; fixed the
  family-0 index `0x13` clamp table (`0x49770`), `b_1cf3d` mode-0 EQ
  fallthrough, `b_1c8bd` phaser1 stages, and `f1ebda` sign/comparison.
  Differential check vs the Unicorn original: 43 type/parameter cases, 0
  coefficient mismatches outside startup-smoothing baseline IDs.
- Added `tests/effect_test.cpp` (`sxg_effect_tests`, 288 assertions / 5
  cases): mapping coverage, driver parameter clamps/defaults, enable/disable
  wiring.
- Re-ran 30 s parity on F-Zero and all 29 Yaponskaya XG MIDIs with the final
  build (44.1 kHz, block 512, poly 512; raw metrics in
  `.work/final_parity/metrics.json`):

| Comparison | RMS ratio median / mean | Envelope corr median / mean | Spectral corr median / mean |
|---|---:|---:|---:|
| native / VST | 0.928 / 0.952 | 0.946 / 0.920 | 0.992 / 0.980 |
| native / original | 0.988 / 0.997 | 0.953 / 0.940 | 0.984 / 0.938 |
| original / VST | 0.955 / 0.954 | 0.962 / 0.948 | 0.995 / 0.951 |

- F-Zero: native/VST `0.939 / 0.946 / 0.996`, native/original
  `0.968 / 0.962 / 0.995` (matches the prior FLANGER2 + AMP SIM result; no
  regression from the LFO/controller pass).
- Largest native/VST residuals remain `527.mid` RMS `1.560` (pre-existing
  native dry-level offset ~1.47x original with variation off, amplified by
  DISTORTION), `Arizu No Moerukami` `0.664`, `Robo No Koi` `0.798`; the remaining files
  track VST/original closely. Documented model gaps:
  startup coefficient smoothing ramp, `sub_28320`/`sub_211F9` secondary
  coefficient bookkeeping, and GS macro reverb/chorus character approximation.

## Effect driver port (native)

`native/sxg_effect_driver.{hpp,cpp}` and `native/sxg_effect_sync.{hpp,cpp}` now
port the original driver's effect coefficient memory and builders used by the
native engine:

- Effect-3 routing targets for connection mode 1 (`sub_38882`): table-derived
  returns/sends for variation return/pan/send-to-reverb/send-to-chorus and the
  chorus send-to-reverb target, including the `0x50108` pan curve, `0x4FA60`
  attenuation table and `0x50008` gain table. This replaces the previous
  immediate `e1fd` routing approximations (which under-sent reverb and
  over-sent chorus for the amp/flanger/delay presets).
- Chorus builders `sub_1A2FD`/`sub_1A59A` (internal chorus types 1–8, 15),
  including the driver `sub_1E980` template-ID correction and the long-delay
  base offsets for chorus types 7/8/14/20.
- Reverb builders `sub_19723`/`sub_19A39` (internal reverb types 1–12 and
  13–18), including the driver's `sub_1F0F9`, `sub_1F064`, `sub_1EB6C`,
  `sub_1EF4F`, and `sub_1F3C6` filter-coefficient generators.
- Existing variation builders (amp simulator `sub_1D85F`, flanger/modulation
  `sub_1AB44`, echo/gate/reverse-gate families, etc.) are now synchronised
  from the shared driver coefficient memory rather than from hand-tuned state.
- Reverb/chorus/variation coefficients and routing scalars are loaded from the
  driver engine; XG effect1/2/3 parameter edits now update the same builders
  the original driver uses.

Known remaining model limits:

- The original driver's startup coefficient smoothing ramp (about 0.6–1.0 s
  before effect sends/returns reach their steady-state targets) is now
  modelled for the mode-2 fixed-point reverb path: ids 2/4/5/7/17 start at
  `0x3FC` in `word_CEB58` and step four units toward the `word_CB910` target
  per 432/448-frame drain. The mode-1 x87/float effect path still jumps
  directly to steady state.
- Some variation types outside the target/AWM corpus still use stub builders
  (`sxg_effect_driver.cpp` marks them as unimplemented); their kernels are
  not yet parity-validated.
- Original driver `sub_28320`/`sub_211F9` secondary coefficient bookkeeping is
  not yet ported; the audio paths exercised by the test corpus only need the
  main builder outputs and `CBEB8` routing/offset table, which are ported.
- The stereo width / residual timbre deltas below remain open for specific
  effect combinations (notably the AB Legacy variation preset).

## Drum setup NRPN fix (F-Zero channel 9, 2026-12-24)

Isolated channel-9 spectral comparisons showed the F-Zero defect came from
channel-9 drum-setup NRPNs, not the Effect1 SysEx block:

- `14` cutoff and `15` resonance now use the driver's `word_50B98` index
  formulas (`sub_35B96`/`sub_35BCE`/`sub_35C0A`), including descriptor +
  override arithmetic in XG mode and direct override indexing in GS mode.
- Drum send bytes 5/6/7 now scale part sends (`sub_36F41`) rather than acting as
  direct send levels; this fixes note 54's reverb-send override in F-Zero.
- Isolated note-40 NRPN probes match VST/original for cutoff and
  cutoff+resonance; note-54 reverb-send probes match the relative wet-tail
  increase. Isolated channel-9 F-Zero `1.2–3 kHz` energy in the 26–32 s and
  54–62 s sections recovered from `0.30/0.21` to `1.07/1.10` versus VST.
- `nrpndecay.mid` improved native/original RMS `0.956 -> 0.996` and
  native/VST `0.919 -> 0.958`.

## Five nominated MIDI files (30 s metrics)

`nat` = baseline native engine before this effect-driver pass; `final` = this
build. Ratios are `native/oracle`; `orig/vst` is shown to make reference
discrepancies explicit.

| File | native | vs VST rms / envc / specC | vs original rms / envc / specC | LRcorr (native / VST) | side-mid (native / VST) | orig vs VST rms / envc / specC |
|---|---|---|---|---|---|---|
| `F-Zero_GX_Intro.mid` | nat | 1.021 / 0.952 / 0.994 | 1.053 / 0.949 / 0.995 | 0.830 / 0.894 | 0.306 / 0.237 | 0.970 / 0.967 / 0.999 |
| | final | 0.949 / 0.955 / 0.996 | 0.978 / 0.953 / 0.995 | 0.893 / 0.894 | 0.239 / 0.237 | |
| `MarioParty3_RulesGMXG.mid` | nat | 1.119 / 0.967 / 0.995 | 1.187 / 0.955 / 0.998 | 0.804 / 0.756 | 0.354 / 0.416 | 0.942 / 0.909 / 0.995 |
| | final | 0.926 / 0.979 / 0.994 | 0.982 / 0.951 / 0.998 | 0.798 / 0.756 | 0.364 / 0.416 | |
| `sd3-dreambeyondabird-midi2.mid` | nat | 0.912 / 0.939 / 0.993 | 0.950 / 0.961 / 0.993 | 0.441 / 0.449 | 0.623 / 0.617 | 0.960 / 0.946 / 0.998 |
| | final | 0.831 / 0.904 / 0.995 | 0.866 / 0.936 / 0.994 | 0.538 / 0.449 | 0.548 / 0.617 | |
| `Yasutaka Nakata - Xgroove (XG).mid` | nat | 0.772 / 0.914 / 0.928 | 0.945 / 0.938 / 0.947 | 0.803 / 0.592 | 0.341 / 0.505 | 0.818 / 0.910 / 0.990 |
| | final | 0.758 / 0.920 / 0.951 | 0.928 / 0.939 / 0.966 | 0.719 / 0.592 | 0.414 / 0.505 | |
| `AB_Legacy.MID` | nat | 0.827 / 0.836 / 0.982 | 0.878 / 0.894 / 0.983 | 0.391 / 0.619 | 0.661 / 0.487 | 0.942 / 0.894 / 0.986 |
| | final | 0.870 / 0.838 / 0.983 | 0.923 / 0.893 / 0.982 | 0.332 / 0.619 | 0.708 / 0.487 | |

Observations:

- Amplifier/variation routing now matches the original driver's steady-state
  target values for F-Zero, Mario, sd3-dreambeyondabird, Xgroove and AB Legacy;
  F-Zero, Mario and Xgroove stay within about 0.93–0.98 RMS of the original and
  show clear spectrum/stereo improvements over the baseline.
- `sd3` has a residual spectral/envelope difference versus VST and a residual
  stereo-width difference; the latter is partly a driver-vs-VST difference
  (original/VST side-mid ratios 0.621 / 0.617, native 0.548). Its RMS remains
  lower than both references despite the closer routing.
- `AB_Legacy.MID` remains the largest variation residual: variation coefficients
  match the driver collector exactly, so the remaining delta is in its
  variation kernel/routing combination; its native stereo width is wider than
  both original and VST.
- Original-vs-VST deltas are significant in places and are the first comparison
  to check for any future regression: especially Xgroove level (orig/VST RMS
  0.818), sd3 high-frequency balance (high-band energy ratio 2.73), AB Legacy
  stereo width (side/mid 0.573 vs 0.487), and Mario dynamics (envc 0.909).

## `Awm_songs/` corpus (33 unique files, 30 s windows)

The directory contains 33 unique MIDI files (case-insensitive globbing in this
repository sees 66 names). All 33 were rendered with native, original-driver,
and VST players and compared over the first 30 seconds.

Summary (median / mean across 33 files):

| Comparison | RMS ratio | Envelope corr | Spectral corr |
|---|---:|---:|---:|
| native / VST | 0.929 / 0.936 | 0.981 / 0.969 | 0.997 / 0.995 |
| native / original | 0.990 / 0.986 | 0.966 / 0.957 | 0.996 / 0.980 |
| original / VST | 0.950 / 0.951 | 0.963 / 0.950 | 0.998 / 0.982 |

- 22/33 files have native/VST RMS within 0.90–1.10; 29/33 envelope
  correlation >= 0.95; 27/33 spectral cosine >= 0.99.
- Native median RMS is about 7% below VST while original median RMS is about 5%
  below VST, so the native/original median RMS ratio is close to unity (0.99).
- Lowest native/VST envelope correlations: `ELECTRIC` 0.747 (orig/VST 0.781),
  `CAFEJUNG` 0.889 (0.873), `EPIC_6&` 0.915 (0.956), `CAROUSEL` 0.942
  (0.954), `DEGROOVE` 0.964 (0.964).
- Lowest native/VST RMS ratios: `STRAUSS` 0.848, `MOZART` 0.853, `CAFEJUNG`
  0.866, `DECKTHE` 0.868, `CL45XG` 0.874, `FAROLILO` 0.879, `CHINA` 0.879,
  `CAROUSEL` 0.881.
- Largest original-vs-VST reference deltas: `MOZART` spectral cosine 0.687
  (native/VST 0.999), `STRAUSS` 0.927 (native/VST 0.999), `BAGPIPE` 0.949
  (native/VST 0.976), `GALACTIC` 0.965 (native/VST 0.986). These are recorded
  as original-vs-VST discrepancies; the VST render remains the reference target
  for native work.
- `ELECTRIC` is the clearest remaining envelope mismatch shared by both native
  and original versus VST (native/VST 0.747, original/VST 0.781); it should be
  the first targeted file when revisiting voice/effect envelope timing.

## 2026-12-25 follow-up: MIDI routing, mode-2 reverb, and channel isolation

### Drum Setup NRPN table separation (DONE)

- The driver keeps two drum-setup override tables: MIDI channel 10 (part
  index 9) owns the default table, while every other XG channel shares one
  common table. `NativeEngine` now stores `drum_setup_shared_` and
  `drum_setup_for(channel, note)` selects it for non-9 XG channels.
- Verified matrix against original/VST: NRPN status `B0/B8/B1/B10` all share
  one table; `B9` is isolated; XG SysEx Drum Setup `30/31 rr xx` targets only
  the default channel-9 table. NRPN pitch 30/60/59 shifts F-Zero drums
  correctly. `tests/engine_alloc_tests.cpp` covers channel separation.
- `D:/Downloads/fzero-drumtest.mid` (20 s): native RMS `6045` vs original
  `6068` / VST `6510`; dry spectral cosine `0.971` vs original/VST. Wet-only
  spectrum remains `0.878` (residual drum-voice/filter timbre; see below).

### XG Part Mode drums on non-default channels (DONE)

- XG multipart `08 08 07 xx` Part Mode values `1..5` now select drum voices
  on non-9 channels as well; channel 10 still honors the existing
  `xg_channel10_melodic_bank_select_` opt-in.
- Isolated Arizu channels 7/8 improved from native/VST RMS/spec
  `0.766/0.762` and `0.543/0.676` to `1.014/0.977` and `0.923/0.999`.

### Variation insertion dry-path mute (DONE)

- With Variation Connection 0 and a selected Variation Part, the driver
  removes that part's dry signal from the direct path and routes it only
  through the variation slot (`voice +108 = 2040`). Type 0 insertion is
  silent; System/Insertion probes and VST agree.
- `527.mid` 30 s native/original/VST RMS `1292/1246/1272`; spectral cosine
  native/original `0.945`, native/VST `0.993` (was `1.56x` RMS with
  dry+variation doubled before this fix). Arizu 30 s native/original/VST RMS
  `3121/3220/3517`, spectral cosine native/original `0.987`, native/VST
  `0.998`.
- Full 30 s sweep after these fixes (`.work/final_parity/metrics.json`):
  F-Zero native/VST `0.950/0.956/0.996` and native/original
  `0.979/0.974/0.996` (RMS/env/spec). All 29 Yaponskaya MIDIs: median
  native/VST `0.923/0.950/0.991`, mean `0.929/0.926/0.978`; median
  native/original `0.975/0.958/0.988`, mean `0.974/0.948/0.953`.
  `Robo No Koi` matches original closely (`n/o 0.988/0.991/0.947`); its VST
  level residual (`n/v 0.798`) is the pre-existing original-vs-VST delta.

### Mode-2 (MMX) fixed-point reverb kernel port (DONE for reverb)

- Added `native/sxg_effect_mode2.{hpp,cpp}`: scalar MMX emulation,
  `sub_21153` chain wrappers (`2F3B1/2F40D/2F469/2F4C5/2F78A/2F60A/2F521`),
  `sub_2B104` reverb kernel, coefficient pipeline
  (`21655/21221/21279/27A80/25A0F/25BCC/26136`), and the mode-2 staging/ring
  layout. The kernel and chain scalars matched Unicorn bit-for-bit on
  synthetic staging/ring dumps.
- Integration fixes found during real-driver differential testing:
  - `sub_17D9B` invokes `sub_21153` in 12-frame chunks, and the
    `dword_57330` reverb gate stays asserted across silent chunks without
    advancing the reverb cursor. `Mode2ChainState::process_float_ring` now
    processes 12-frame chunks with the driver's gate behavior.
  - `word_CEB58` for ids 2/4/5/7/17 starts at `0x3FC` after reset and steps
    four units per 432/448-frame drain toward the `word_CB910` target
    (`0x264/0x380/0x264/0x380/0x300`). `EffectDriver` now models this fade;
    native time-window wet RMS (0.25 s windows) tracks original/VST:
    `111/390/644/668/576/470` vs original `117/402/660/684/590/480` and VST
    `121/410/651/652/558/446`.
  - The mode-2 dry slice applies the driver's sign inversion
    (`CC378 * CC3B0` -> `-1` scale). The mode-2 path is used for reverb-only
    blocks (chorus/variation slices silent); chorus/variation-bearing blocks
    remain on the mode-1 path until mode-2 chorus/variation kernels are
    ported.
- Default Hall 1 wet-only probe (`rev_piano/s59 - s0`): native/original
  spectral cosine `0.9996`, RMS `111` vs `117` (VST `121`, cosine `0.96`).
  The mode-2 reverb kernel and fade curves replace the previous static
  mode-1 approximation for default reverb.
- `tests/effect_test.cpp` covers the startup word fade and silent-chunk gate.

### Channel-isolated parity scans and remaining residuals

- F-Zero all 12 active channels and ChildrenDreamRemix all 16 channels were
  rendered isolated with native/VST/original (fresh scan in
  `.work/channel_parity/*_results.json`). Most spectral cosines are
  `0.97–0.999`. F-Zero channel 6 shows an original mode-2 vs VST mode-1 voice
  filter discrepancy (`orig/VST` RMS ~`2.1`); native tracks VST. Residual
  native/VST RMS deltas remain on F-Zero ch1/ch2/ch5/ch11 (`0.87–0.91`,
  spectral `0.975–0.986`) and ch10 (`1.05`, `0.975`). F-Zero ch2 spectral
  parity improved to `0.984` after the Part Mode/NRPN fixes.
- ChildrenDreamRemix: dry channels match VST (`0.94–0.99` RMS); full-mix
  deficits remain on Chorus/Variation channels (ch14 full `0.65x` vs dry
  `0.98x`, ch4 full `0.85x` vs dry `0.98x`, ch11 RMS `0.96`, ch12 `1.13`).
  Ch2 has a spectral residual (`0.854`), ch3 `0.945`; ch11 improved in RMS
  from `0.84` to `0.96` after variation/part fixes. These require porting the
  mode-2 chorus and variation fixed-point kernels; current native mode-2 path
  deliberately falls back to mode-1 when those sends carry signal.
- Remaining documented residuals: mode-2 chorus/variation kernels
  (`sub_2BC98`, `sub_2E650`, etc.), mode-2 voice filter divergence (F-Zero
  ch6 and low-CC74 harmonica), and secondary effect coefficient bookkeeping
  (`CC4E8+`).
