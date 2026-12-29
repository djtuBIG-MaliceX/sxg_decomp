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

### Mode-2 (MMX) fixed-point effect chain port (DONE for full chain)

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
    (`CC378 * CC3B0` -> `-1` scale). The mode-2 path now runs the complete
    chorus, variation, and reverb fixed-point chain with the ported kernels
    and only falls back to mode-1 for an unported kernel whose slice has
    signal.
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
  mode-2 chorus and variation fixed-point kernels, which are now ported below.
- Remaining documented residuals: mode-2 voice filter divergence (F-Zero
  ch6 and low-CC74 harmonica), the `527.mid`
  level residual, and VST mode-1-vs-original-mode-2 effect divergence on a
  few tracks (e.g. `527` original/VST spectral `0.944`). Mode-2
  chorus/variation kernels and secondary coefficient bookkeeping are now
  ported and verified below.

### Mode-2 chorus/variation kernels and coefficient bookkeeping (2026-12-25)

- **Kernels ported:** `native/sxg_effect_mode2_chorus.{hpp,cpp}` contains
  exact scalar-MMX ports of `sub_2BC98` and `sub_2B824`;
  `native/sxg_effect_mode2_var0_small.{hpp,cpp}` covers `2E650/2E260/2DDD4`;
  `native/sxg_effect_mode2_var0_large.{hpp,cpp}` covers
  `2C070/2C2E0/2C7FC/2CF40/2D684`;
  `native/sxg_effect_mode2_var123.{hpp,cpp}` covers `2E72C/2EA1C/2EC20` and
  the `23A94/23AC8/23AFC` int16<->float bridges for the shared x87 variation
  states. All fixed-point kernels were differential-tested directly against
  the Unicorn driver with byte-exact staging, delay-ring, and CC750..CC877
  state dumps across multiple chunks, edge frames, and wrap-around cursors.
- **Dispatch:** `select_mode2_chorus_kernel` / `select_mode2_variation_kernel`
  implement the `sub_1632B` table exactly; `Mode2RuntimeState` holds the
  chorus (`CBB9C`) and variation (`CBBA0`) rings plus `CC750..CC877` and the
  `CC878` float scratch buffer. Rings are heap-backed so `NativeEngine`
  remains safe to allocate on the stack.
- **Coefficient pipeline fixes found during integration:**
  - Secondary setup `native/sxg_effect_mode2_setup.cpp` ports
    `256C8/256F8/2578E/25844/258F8/259AC/263F6/2677A/26CD8/27253`; verified
    over 30,205 emulator differential cases with 0 mismatches.
  - `convert_21279` now matches the original jump-table/fallthrough and
    signed arithmetic semantics; `26136` case `0x34` writes `CC51E` (not
    `CC51A`); all default Hall1 coefficients `CC4E8..CC748` match the
    emulator byte-for-byte.
  - `EffectDriver` now records the chronological `sub_282F6`/`sub_28320`
    event stream and replays it with the family/index active at each event,
    including startup smoothing updates for ids 2/4/5/7/17, XG reset
    mix-balance (sub_1F2BB) resets/complements, variation connection routing
    clears, and the `byte_F4543` chorus-MSB `0x43` routing offset
    (`21` instead of `37`). Smoothing is limited to the five startup IDs.
  - XG System On now selects the original XG default variation type
    (`family 0, index 0x0E`, Delay) and reloads the rate-dependent mix
    defaults and reverb edit parameter 12 (`52`/`0x34`), matching the
    original XG reset path.
- **Full-chain verification evidence:**
  - F-Zero effect SysEx probe coefficient globals match the emulator
    byte-for-byte (only unrelated aliases `CC370/CC372/CC376` differ in
    unused word reads); F-Zero full 30 s: native/original
    `0.980/0.974/0.995`, native/VST `0.950/0.955/0.996`.
  - 29 Yaponskaya 30 s sweep
    (`.work/mode2full/yaponskaya_final.json`, compared with
    `.work/final_parity/metrics.json`): native/original median
    `0.992/0.959/0.992`, mean `0.997/0.953/0.988` (old
    `0.975/0.958/0.988` median, `0.974/0.948/0.953` mean), with large
    spec gains on `Okisama` (`0.550 -> 0.997`), `527` (`0.945 -> 0.975`),
    `Ancient Moon` (`0.651 -> 0.998`), `KAISEKI RYOURI` (`0.893 -> 0.991`),
    and `FIRST FLIGHT` (`0.935 -> 0.987`). Native/VST median is
    `0.941/0.949/0.984`; the lower VST spec on tracks like `527`/`Okisama`
    reflects original-mode2 vs VST-mode1 divergence (original/VST `527`
    spectral `0.944`).
  - `Arizu No Moerukami` native/original `1.054/0.988/0.997`; `527.mid`
    `0.862/0.964/0.958` (original/VST `0.980/0.964/0.944`). Isolated
    default startup probes (`rev_only`, `cho_only`, `var_only`) match
    original RMS within `1.005-1.007` and spectral cosine `1.000`.
  - Isolated XG chorus type `42/08` (`internal 0x0D`) shows RMS ratio
    `~0.884` with spectral cosine `0.995`; its feedback/voice-phase
    sensitivity is shared by the original/VST divergence on the same probe
    (window RMS `0.76-1.21`), while spectral shape and coefficient globals
    match. Remaining residual tracked here rather than hidden.

## 2026-12-25 follow-up: AutoWah, insertion/system routing, and GS macros

### AutoWah and driver coefficient corrections (DONE)

- Family-3 `sub_20D88` ids `0x85..0x87` update `CBBB8[id] = CC070[id] * 8`
  (not `CBEB4`); id `0x7E` computes `CBEB4 = CC370 * 0x4CFCC`. Native
  `native/sxg_effect_driver.cpp` now matches both branches.
- `b_1c8bd` (Phaser1) parameter-11 branch reads `CBB64` (`HIWORD(CBB62)`).
- Variation control parameter index follows `sub_38FA0`: `0x45..0x47` and
  `0x49..0x4B` -> parameter 1; `0x4E` -> parameter 3; all other nonzero
  MSBs -> parameter 10. The literal pitch-bend depth formula
  `(pitch_bend - 32) / 32` is retained.

Probe results (44.1 kHz, block 512, 1.3 s; RMS native/original, spectral
cosine native/original):

| Probe | RMS native / original | spectral |
|---|---:|---:|
| Insertion AutoWah (`4E/00`, MW=100) | `632.1 / 637.2` (`0.992x`) | `1.000` |
| System AutoWah (`4E/00`) | `1244.8 / 1236.3` (`1.007x`) | `1.000` |
| Insertion chorus control (`41/00`, MW=100) | `1533.2 / 1538.9` (`0.996x`) | `1.000` |
| Distortion control (`49/00`, MW=64) | `541.2 / 546.5` (`0.990x`) | `1.000` |
| Amp Sim control (`4A/00`, MW=64) | `641.2 / 645.4` (`0.993x`) | `1.000` |

### Insertion/system routing and voice-send refresh (DONE)

- Insertion setup calls `sub_38A61` targets/currents immediately; runtime
  changes call `sub_3878F` (targets only) and `sub_38E0F` per-drain smoothing
  (step ±8). System connection 1 uses `sub_38882` target smoothing; the
  obsolete direct `f243` application of ids 4/7 on connection changes was
  removed so the startup-fade words remain coherent.
- Runtime CC7/10/11/91/93/94, XG/GS part volume/pan/sends, master volume, and
  Universal/XG/GS Master Volume refresh insertion routing and active voice
  gain/pan/sends. Inserted selected parts bypass voice master/volume/
  expression in `part_gain_index`, matching `sub_376C6`; master volume is
  folded into `part_effective_level` instead of a final output curve.

Runtime probe matrix (native/original RMS ratio, spectral cosine):

| Probe | RMS ratio | spectral |
|---|---:|---:|
| Insertion CC7 40 mid-note | `1.004` | `1.000` |
| Insertion CC10 10 mid-note | `1.004` | `1.000` |
| Insertion CC11 30 mid-note | `1.003` | `1.000` |
| Insertion master volume 40 mid-note | `1.004` | `1.000` |
| Insertion XG part volume 40 mid-note | `1.004` | `1.000` |
| System variation CC94 0/32/64/100/127 | `1.004-1.007` | `1.000` |
| System runtime CC91 / CC93 | `1.001` / `0.944` | `1.000` / `0.999` |

### GS effect block (`40 01 30..3F`) (DONE)

GS Reset now loads driver reverb type 2 with the captured reset parameter
table and driver chorus type 1. Reverb macro/character map to driver types
`{3,4,5,1,2,8,0,0}` with exact captured driver parameter tables; pre-LPF and
time map reverb parameters 4 and 0; chorus macro and feedback/delay/rate/depth
map driver chorus parameters; `0x35` and `0x39` are ignored to match the
original driver.

| Probe (GS Reset + parameter) | RMS native / original | spectral |
|---|---:|---:|
| Reverb macro 0..7 | `1.005-1.007x` | `1.000` |
| Reverb character 0..7 | `1.005-1.007x` | `1.000` |
| Pre-LPF / time / chorus macro / feedback / delay / rate / depth | `1.007x` | `1.000` |

### Phaser1 mode-2 validation note (prior residual resolved)

Late-onset Phaser1 (`48/00`) probes in mode 2 originally showed a larger
onset than the original player (`1.25x` RMS for a mid-block note, spectral
`0.983`). Follow-up inspection showed this was not a kernel or coefficient
seeding gap: the mode-2 wrapper is the driver's `sub_23A94` S16↔float bridge
(`sub_239E4` / `sub_23B30` / `sub_23A17`), the coefficient words and qwords
match the driver, and the difference is the original player's block-start
event quantization versus native exact-sample dispatch combined with the
driver's silent-chunk variation gate (`dword_57338`). With the note at block
start (`phaser_t0`), native mode 2, native mode 1, and the original player
agree: RMS `561.9 / 560.2 / 562.5`, `m2/m1 = 1.003` RMS / `0.997` spectral,
`orig/m1 = 1.004` RMS / `0.999` spectral. The remaining CLI caveat is that
non-`--fast-midi` offline rendering splits blocks at event offsets, so
partial-frame blocks can take the mode-1 fallback; use `--fast-midi` or
block-aligned events for mode-2 parity probes.

## 2026-12-26 SGP2 Effect1 reverb/chorus parity

Reference oracle: `sxg_vst_play --vst "…/SGP2.OLD" --offline --rate 44100
--block 512 --poly 32 --quantize`; native: `sxg_native_play` with
`sxgbnw6l.tbl` / `sxgdat6l.tbl`. Probes are 0.5 s renders through CC91
(reverb) or CC93 (chorus), with the other send disabled. The sweep probes
place the note at tick 48 (reference quantizes it to a block boundary); a
second block-aligned set places it at tick 0. Metrics are spectral cosine
(mean-of-channels magnitude spectrum) and native/reference RMS; the native
dry baseline is `1103/908 = 1.215x` reference from the same probe harness.
Additional state-level verification dumps `SGP2.OLD` helper A/B, renderer
P/Q, delay, cursor, and LFO phase fields and compares them against
`Sgp2Effect`; after the fixes below they agree except for unused helper
A24/B62 and kernel scratch P slots.

### Reverb algorithms 1–18

All 17 XG-reachable reverb IDs (1–10 and 12–18; the reference type maps do
not select internal ID 11, whose kernel paths are still retained) were
rendered with the type written before the note (XG address `02 01 00`
MSB/LSB pair). The final pass corrected the F450 mode-0/1 Q lookup (frequency
tables use `kFilterQ[q]` directly; only modes 3/18/19 use the below-64 curve),
renderer conversion/smoothing precision, EEC0 magic-multiply arithmetic and
exact A7/A8/A9 curves, and the chorus B94=1 delay base; reverb kernel math is
single-precision like the reference SIMD path.

| Reverb set | Spectral cosine | RMS native/reference |
|---|---:|---:|
| All reachable types | `0.988–0.993` | `1.191–1.242` |

Type 8 and 18 render identically in both reference and native (shared
reference algorithm mapping). The former level offsets on types 3/7/8/14/18
were removed by the F450 mode-0/1 fix (for example type 8 moved from
`0.983/1.336` to `0.993/1.218`).

### Chorus algorithms 1–8 and 12–20

Chorus sweeps use `02 01 20` type writes and CC93 only; all 17 supported
internal chorus IDs are covered:

| Chorus set | Spectral cosine | RMS native/reference |
|---|---:|---:|
| All reachable IDs 1–8, 12–20 | `0.988–0.995` | `1.217–1.255` |

Fixing the B94=1 branch in `3E680`/`3E960` (delay base 4096 instead of
B27) brought c13 from `0.995/1.130` to `0.995/1.230` and c8 from
`0.990/1.226` to `0.992/1.222`. Fixing the F450 mode-18/19 below-64 branch
brought c2/c5 from `0.981/1.483` and `0.971/1.550` to `0.992/1.236`.

### Live routing and parameter edits

Pre-note XG parameter/routing edits (SGP2 Effect1 addresses; all 0.5 s):

| Probe | Spectral | RMS native/reference |
|---|---:|---:|
| Reverb param1 (offset 3) = 64 | `0.988` | `1.242` |
| Reverb param3 (offset 5) = 64 | `0.992` | `1.215` |
| Chorus param6 (offset 40) = 64 | `0.990` | `1.246` |
| Chorus param8 (offset 42) = 32 | `0.991` | `1.245` |
| Reverb return (offset 12) = 0 / 127 | `0.992 / 0.988` | `1.215 / 1.272` |
| Reverb pan (offset 13) = 0 / 127 | `0.989 / 0.989` | `1.199 / 1.276` |
| Chorus return (offset 44) = 0 / 127 | `0.990 / 0.992` | `1.220 / 1.257` |
| Chorus pan (offset 45) = 0 / 127 | `0.987 / 0.990` | `1.239 / 1.253` |
| Chorus send-to-reverb (offset 46) = 0 / 127 | `0.990 / 0.981` | `1.246 / 1.259` |
| Mid-note type change reverb 1→8 | timing caveat | timing caveat |

Mid-note parameter edits at non-block-boundary ticks show lower overall
spectral agreement (`0.92–0.97` on a 0.5 s note) because the reference
`--quantize` player dispatches events at 512-frame block boundaries while
native dispatches them at the exact event sample; pre-note edits (table
above) isolate mapping. This is the same event-timing caveat noted for
Phaser1 mode 2, not a coefficient difference.

### Residuals

- Remaining wet/dry level scatter is within roughly ±2–3% around the native
  dry baseline (`1.191–1.275x` absolute), with spectral cosine `0.981–0.995`;
  state-level dumps confirm the helper/manager/renderer parameters match the
  reference. The residual is dominated by the pre-existing SGP2 voice/synth
  waveform difference (dry baseline spectral cosine `0.991`), not effect
  coefficient mapping.
- F450 frequency tables are now extracted for all reference rates (11025,
  22050, 33075, 44100, 48000, 96000); 44.1 kHz is the verified SGP2 parity
  target. The native SGP2 synth path is not calibrated for other rates.
- Effect3/variation (`02 01 40..5F` and its routing offsets) remains
  parsed/ignored because the reference render path is audio-inert for it;
  direct probes of offsets 86–90 and 112–117 confirm zero audio effect in
  `SGP2.OLD`.

## 2026-12-28 NativeEngine controller scheduling and effect-send timing

`NativeEngine` mirrors the original driver's 432/448-frame command-17
drain schedule for part-derived controller updates: reverb/chorus/variation
send fields (`voice+104/+108/+112/+116`), gain, pan, and LFO depths refresh
through the 8-drain work-item rotation, while dirty pitch/filter/envelope
refreshes apply on the next drain. This is the default
(`[native] lag_free_controllers = false`); setting it `true` restores the
previous immediate controller updates. Dynamic CC11 and CC91/CC10/CC74 probes
match WDM timing to within a block (`dyn_cc11` default native vs WDM
`rms=1.0000`, `env=0.9989`, `spec=0.9999`).

Follow-up F-Zero fixes on 2026-12-28 corrected two pitch/one-shot semantics
that affected every wet and dry channel comparison:

- Drum descriptor byte 9 now controls Note Off receive (driver `sub_3A883`
  -> voice+141 -> `sub_3A818`/`sub_36CE1`), instead of the incorrect
  bytes-14/15 heuristic. Analog Kit note 28 now releases on Note Off in
  148 ms like WDM/VST; note 61 remains a one-shot with byte 9 clear.
- `sub_3459E` pitch-bend cents are cached on the Pitch Bend message
  (`PartState::pitch_bend_cents`, driver part+280) with exact positive
  clamp/floor arithmetic. RPN 0/0 and XG/GS bend-control edits update the
  stored range for the next Pitch Bend only; `apply_rpn_nrpn` no longer
  retroactively retunes active voices. This removed F-Zero channel 9's
  one-semitone Analog Kit pitch error (RPN 0/0=3/2 after Pitch Bend max)
  and channel 1's RPN range-32 mismatch (driver/VST clamp to 24).

Final F-Zero full wet render: native/WDM `rms 1.0038 / env 0.9942 /
spec 0.9995`, native/VST `rms 0.9679 / env 0.9828 / spec 0.9991`.
Channel 9 (0-based ch8) native/WDM spectral cosine moved `0.9751 -> 0.9990`
and native/VST `0.9742 -> 0.9988`; half-second per-window median spectral
cosine moved `0.89 -> 0.996`. Fresh `revonly`/`choonly`/`varonly` isolation
renders (all 19 SysEx retained) match VST spectral cosine `0.999` on
ch1/ch2/ch5/ch7 except reverb-only ch10 `0.990`; chorus-only ch10 is `0.999`
and variation-only `0.995`. Wet-only residual (`full - dry`) matches WDM
within 1% RMS/0.3% spectral except reverb-heavy ch8 `.945` and ch11 `.974`
vs VST (WDM/VST identical), i.e. the known VST Hall1/reference reverb and
global level/bandwidth divergence, not native coefficient mapping. Final
F-Zero per-channel numbers and remaining residual notes are in
`docs/08-progress-ledger.md`.

## 2026-12-27 plugin-path note: family-3 variation-chain residual

While validating `PluginRouter` into `NativeEngine`, PVL-only MIDI files that
send PVL plane 3 through an active XG variation type in family 3 (`01 01` =
family 3 index 2, `02 00` = family 3 index 3) still differ from the original
driver: Tableaux corr 0.9292 RMS 664.2/584.6, Wiene corr 0.9401 RMS 174.2/144.4.
The same files with `CC94=0` (plane 3 silent) match at 0.994-0.999, and
Dinojung (`09 01`, family 2, `kernel_23fa6`) matches at 0.9998, so the plugin
bus scaling is correct (1.0x for all planes); the remaining delta is in the
base-engine family-3 variation chain (`render_mode2_var_2ec20`), not the
PVL/SG integrations.

## 2026-12-30 default effect path follows VST gold

`NativeEngine` now runs the mode-1 x87/float effect chain by default, matching
the S-YXG50 VST gold reference; the mode-2 fixed-point (MMX/WDM) chain remains
available through `set_mode2_effects_enabled(true)` for original-driver parity
investigations. Analog Kit drum tails (notes 38/40/51/55/59, 0.5-1.0 s) moved
from 1.7-3.7x VST down to 0.7-1.3x VST, removing the excessive reverb tail
heard under heavy distortion while preserving the exact mode-2 code path.
