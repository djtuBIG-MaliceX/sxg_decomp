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

## 2026-12-30 XG element vibrato delay/fade and Multi Part defaults

- **Root cause (DONE):** `original_9_forRANDOMINSTRUMENTALTOPIC.mid`
  channel 4 sends NRPN `01 09` (vibrato depth) = 127 before the first note.
  Program 73 (Flute) element byte 8 = 32 encodes a 27-tick vibrato delay
  (`sub_32A77`), so the original WDM driver stays flat for ~0.59 s before the
  base pitch LFO fades in with step 5. `NativeEngine` only gated the part
  delay table (`lfo_base_depth_enabled`) and ignored element bytes 8/9
  (delay/fade); `Sgp2Engine` defaulted CC78/CC77 to 0 instead of the XG
  Table 3-7 center 0x40, so the default CC78=0 clamped the leaf LFO delay
  down to 1 unit and applied the NRPN depth immediately.
- **Fix (DONE):** `NativeEngine` now ports `sub_32A77`/`sub_3245E`'s element
  delay and fade state per voice (`elem[8]` delay, `elem[9]` fade step,
  part vibrato-delay table combination, 0.022 s per tick) and latches the
  NRPN/CC77 base depth target at note-on. `Sgp2Engine` defaults
  `vibrato_rate/depth/delay` to 0x40 (64) and initializes all XG Multi Part
  Table 3-7 XG-reset defaults (including part 10 element reserve 0/Bank MSB
  127/part mode 2 and velocity limit low 0x00) in `make_default_part`;
  `NativeEngine`/`PartState` applies the same Table 3-7 defaults per channel,
  including `xg_raw` mirrors (part 10 reserve 0, Bank MSB 0x7F, mode 2,
  receive channel = part index) and velocity limit low 0x00.
- **Verification:** Added `NativeEngine element vibrato delay/fade gates
  NRPN depth`, `NativeEngine XG Multi Part reset applies Table 3-7 defaults`,
  and `SGP2 default vibrato delay honors element LFO delay` regressions
  (`sxg_engine_alloc_tests` 39 cases passed; `sxg_sgp2_tests` 46 cases passed).
  Isolated channel-4 program-73 probe: Native and original both remain flat
  through 0.45 s and ramp in at the same ~0.59 s element delay with matching
  frequency trajectories; SGP2 default output is bit-identical to explicit
  CC78=0x40 and differs from CC78=0, matching the SGP2.OLD probe.

## 2026-12-30 Gated alternate plugin-synth reset (`alternate_plugin_synth_reset`)

- **Implemented (DONE):** added `NativeConfig::alternate_plugin_synth_reset`
  (default false) and `PluginRouter::Options::alternate_plugin_synth_reset`.
  When enabled, `PluginRouter::reset_pvl_playback()` disposes/recreates PVL
  voice engines on MIDI system resets instead of sending CC120 to retained
  engines, clearing latched VL physical-model/pitch-envelope state;
  `ensure_voice_engine()` replays setup and warms up before the next note.
  Plumbed through `PluginInstance` (`config.ini` for CLAP/VST2),
  `sxg_native_play`, and wasm config flag bit 2048 (`Alternate plugin synth
  reset` checkbox in `web/index.html`); CLI flag is `--alt-plugreset`
  (counterpart `--no-alt-plugreset`). Default false preserves the original
  retained-engine reference behavior.
- **Verification:** `oxygen_badtest.mid` channel-1 render with
  `--alt-plugreset`: first pass 779 Hz/RMS 1127 and second pass 779 Hz/RMS
  1133 (previously 2716 Hz/RMS 5822 with the retained default). Config parser
  regression covers the repository default and override; plugin router
  regression covers reset/recreation routing. Wasm rebuild and smoke test
  pass.

## 2026-12-30 Channel-11 Analog Kit drum setup decay/index fix

- **Root cause (DONE):** XG Drum Setup NRPN attack/decay/decay2 overrides
  were applied in `NativeEngine::note_on_part()` by scaling the already-built
  envelope rate field with `pow(2, offset/64)` (and only field 288 for legacy
  drums). The driver uses the centered override value as an offset to the
  drum descriptor's rate indices (`desc[13]/[14]/[15]`, clamped 0..127)
  before the `kEnvRateTable` lookup. Analog Kit (bank 127/0 program 25) note
  46 is a legacy descriptor drum whose zero-start attack enters stage 1
  immediately, using field 292 (the `desc[14]` decay-index rate); the old
  scaling did not shorten its decay at all. In `oxygen_badtest.mid` channel
  11 sends NRPN 0x17 note 46 = 80; native kept the ~0.5 s tail while the
  original/VST dropped at ~0.3 s, and native channel-11 RMS was ~1.7x the
  original.
- **Fix (DONE):** legacy drum setup now derives effective attack/decay/decay2
  rates from shifted descriptor indices (`desc[13]/[14]/[15] +
  override - 64`, clamped 0..127) before building the drum envelope. The
  obsolete numeric override scaling was removed. Added
  `NativeEngine XG drum decay NRPN shifts descriptor rate index` in
  `tests/engine_alloc_test.cpp` (descriptor index 100 -> 116 for decay=80,
  field 292 163840*170 -> 753664*170).
- **Verification:** isolated note-46 decay sweep 0/32/48/64/80/96/112/127
  matches original/VST drop timing (decay80 drop at 0.325 s native/orig;
  decay96+ at 0.3 s; decay<=48 no drop in window). `oxygen_badtest.mid`
  channel-11 isolated renders: native before fix `1221/669` (5.4-6/6-8 s)
  vs original `783/365`; after fix `690/378`, matching original level.
  Full badtest and channel-11 renders still retain expected engine-level
  effects differences; no changes were made to the documented PVL retained
  state limitation.

## 2026-12-30 PVL retained state across restart (documented, not fixed)

- **Root cause/evidence:** `D:/Downloads/oxygen_badtest.mid` reproduces the
  channel-1 PVL latch after stop CC121 and replay at capture measure 14.
  `PluginRouter::reset_pvl_playback()` retains initialized PVL engines and
  only sends CC120, which does not clear VL physical-model/pitch-envelope
  state. The original PVL VxD reference also latches when retained; a
  provisional engine-dispose/recreate reset made second-pass channel 1 match
  the clean first pass.
- **Decision:** do not apply a fix now. The invasive reset pathways
  (recreate engines on system reset, dispose/re-init the VxD avoiding the
  one-shot `sub_C01722C0`, or selective core state clear) and trigger-scope
  tradeoff (system reset SysEx vs CC121/120/123) are documented in
  `docs/11-pvl-sg-native-reconstruction.md`.

## 2026-12-30 SGP2 stacked same-key Note Off pairing (GABBERXG ch2 regression)

- **Root cause (DONE):** `Sgp2Engine::note_off()` released every active voice
  matching the channel/key instead of only the oldest note instance. On
  `GABBERXG.mid` channel 2 (program 81 bank 0/LSB 6), eight stacked same-key
  Note Ons are retriggered at measures 1/5/9/13 with interleaved Note Offs; at
  measure 5 each Note Off killed the just-started new note, leaving only the
  final eighth note active. `NativeEngine` already pairs Note Off to the
  oldest `voice_instance_` and preserved all eight new slots; the failure was
  isolated to `Sgp2Engine`. The installed `sxg_decomp` config currently
  selects the S-YXG2006LE/SGP2 path, which reproduces this symptom.
- **Fix (DONE):** each SGP2 Note On allocates one shared `note_instance`
  (`age`) for all of its layers; Note Off now finds the oldest active voice
  for the channel/key with `note_off_received == false`, releases all layers
  sharing that instance, and marks them so repeated Note Offs advance to the
  next stacked instance. Polyphonic Note On remains fresh-slot allocation;
  only mono mode reuses the channel's saved mono voice slots.
- **Verification:** Added `SGP2 Note Off releases only the oldest stacked
  same-key instance` in `tests/sgp2_test.cpp` (three stacked notes, three
  successive Note Offs; active count 3 -> 2 -> 1 -> 0). Isolated
  GABBERXG channel-2 SGP2 render RMS before fix at measure 5 was
  `844/649/629` vs SGP2.OLD `1600/1866/1785`; after fix
  `1587/1879/1783`, matching the reference. Channel-2 `NativeEngine` 4MB
  probe already allocated eight distinct new slots at measure 5
  (`active=11`, new slots `8..15` beside release tails). Full SGP2 suite
  passes after the fix.

## 2026-12-30 CC121 Reset All Controllers preserves CC71-78 and channel/send state

- **Root cause (DONE):** a MIDI sequencer STOP sent CC121 Reset All
  Controllers. `Sgp2Engine::reset_controllers_part()` reset channel
  volume/pan, reverb/chorus sends, and sound controllers CC71-78 (including
  CC72 release, CC73 attack, CC75 decay, CC71 resonance, CC74 brightness) to
  defaults. SGP2.OLD CC121 probes keep all of those unchanged and only reset
  performance controllers (expression, modulation, pedals, portamento
  control, pitch bend, aftertouch); the old `sxg_sgp2_engine.cpp` reset set
  was too broad. NativeEngine already preserved CC71-78 and channel/send
  state on CC121; only regression coverage was missing.
- **Fix (DONE):** `Sgp2Engine::reset_controllers_part()` now matches
  SGP2.OLD: resets expression, modulation, pitch bend, channel/poly pressure,
  sustain/sostenuto/soft pedals and portamento switch (and releases voices
  held only by pedals), but leaves volume, pan, reverb/chorus sends and
  CC71-78 untouched. Added CC121 preservation regressions for Sgp2Engine and
  NativeEngine.
- **Verification:** SGP2.OLD part-state probe (`SGP2_PROBE=0`) with CC7=91,
  CC10=92, CC11=93, CC71-78 distinct, CC91=94, CC93=95 before/after CC121
  shows only expression/modulation and pedal/portamento fields reset; all
  CC71-78 and channel/send values persist. 32-bit `sxg_native_tool
  sgp2-render` CC121/keep probes are now bit-identical (`md5
  7920efb7fbdf30fa09e1e8e3c148060d`), matching the SGP2.OLD CC121/keep
  identity (`md5 33f5cf42590ffa31ec323b57d504e375`); pre-fix CC121 matched
  the reset-to-64 probe (`md5 59530b762e`). SGP2 and engine allocation
  regression suites pass.

## 2026-12-30 TyRUS FREE placeholder variations and placeholder docs

- **Fixed (DONE):** TyRUS variation rows fill every section-12 program slot;
  unsupported programs point to placeholder pre-voices whose 16-byte ASCII
  name immediately before the header is `      FREE      ` (six spaces,
  `FREE`, six spaces), with header id 0 / flags 1. `NativeEngine` treated
  them as real voices, so bank 0 LSB 1 programs absent from the row resolved
  valid but silent. `prevoice_is_placeholder()` now recognizes the exact
  TyRUS `FREE` name in addition to the VampireXG
  `NNN = Grand Pno ` / `NNN = Empty     ` names. Bank 0 variation fallback
  retries LSB 0 with the requested program: for `AB_Obstacle.MID`, channels
  6, 7, 11, 13, 14 and 16 (bank MSB 0/LSB 1, programs 68/71/48) now play
  capital Oboe/Clarinet/Strings 1 instead of silence. Real TyRUS entries
  remain on LSB 1; a real name merely ending in `FREE      ` is not filtered.
- **Documented (DONE):** expanded `docs/04-wave-rom.md` with a shared
  placeholder-variation section covering both VampireXG (`NNN = Grand Pno ` /
  `NNN = Empty     `, 15,178 entries across 125 rows, row 64 example program
  27 -> capital CleanGt2) and TyRUS (`      FREE      `, 15,458 entries across
  126 rows, 68 all-FREE rows, row 1 program 48 -> capital Strings 1).
- **Verification:** Added `TyRUS FREE placeholder variations fall back to
  capital tone` in `tests/engine_alloc_test.cpp` (capital program 48/68,
  real variation program 5, and a real name ending in `FREE      `).
  Synthetic engine test passes; 32-bit `sxg_native_play` renders of
  `AB_Obstacle.MID` over 95 s with `TyRUS.bin`/`TyRUS.smp` are bit-identical
  to the same MIDI with CC32 forced from 1 to 0 on channels 6, 7, 11, 13, 14
  and 16 (`md5 2e8669b6c56ef693605295bc2d020167`, RMS 4480.24). A six-channel
  bank LSB 1 vs LSB 0 fallback probe is bit-identical (`md5
  751413ec9910a75915efd73d521395d9`, RMS 164.64). Full engine allocation
  suite passes 35 cases / 1830 assertions.

## 2026-12-30 32-bit VST VampireXG load failure fixed (chunked stage-1 banks)

- **Root cause (DONE):** the 32-bit VST/CLAP loader read the variant wave file
  into one `std::vector<uint8_t>`. In a real 32-bit host only a 1.31 GB
  contiguous region was free, so allocating the 1.44 GB `Vampire.bsm` threw
  `std::bad_alloc` before any MIDI could sound. `PluginInstance::load()`
  caught the exception and returned false without a message, so the plugin
  appeared to load instantly and stayed silent. `sxg_native_play` succeeded
  only because its fresh 32-bit layout left a single 1.44 GB hole (TyRUS.smp
  at 1.11 GB succeeded in the same plugin process).
- **Fix (DONE):** variant wave files (`S-YXG2018RU`, TyRUS, Vampire, YmF-724m)
  stream through `WaveBank::from_sygx50_file` /
  `WaveBank::from_sygx50_variant_file` into fixed-size stage-1 chunks
  (4 MiB default) and apply the same XOR transform per chunk. `VoiceRenderEnv`
  carries the chunk table and both mode-1 voice renderers read through it
  (with a one-byte per-chunk overlap pad for 16-bit reads), while classic,
  SGP2, and wasm-adopted banks keep the direct-pointer fast path. The plugin
  core, `sxg_native_play`, and `sxg_native_tool native-render` share the file
  loader. Plugin load failures now report the missing path or caught
  exception on stderr instead of failing silently.
- **Verification:** 32-bit `sxg_vst2_probe --audio` passes with
  `Vampire.bin`/`Vampire.bsm` (2.3 s), TyRUS, YmF-724m, and the classic bank;
  pre-fix it failed in 0.06 s with no audio. A 32-bit `sxg_native_play` render
  of `05Wah.mid` on Vampire is bit-identical to the pre-change contiguous
  loader (`md5 b2a5128f7328536d12438ebdcb988750` for the 2 s config render;
  `5db8bbda19a11dba7e6d83ad69199eec` for the 1 s explicit-bank render). Added
  `Chunked variant WaveBank load and render match contiguous` in
  `tests/engine_alloc_test.cpp` (multi-chunk byte parity and identical audible
  NativeEngine PCM across all four variant layouts); `sxg_engine_alloc_tests`
  passes 34 cases / 1817 assertions.

## 2026-12-30 XG v1.26 / v2.00 specification audit

- Added [`14-xg-spec-audit.md`](14-xg-spec-audit.md): one-pager page-complete
  audit of `xg_spec.pdf` (Format Specifications ver. 1.26, 52 pp.) and
  `XGspec2-00e.pdf` (XG Specifications v2.00, 237 pp.) against the current
  NativeEngine/Sgp2Engine/router tree.
- Findings (docs only, no code changes): XG System On / All Parameter Reset
  lack the spec `data==00H` guard (classifier dispatches XG reset directly);
  Program Change part-mode revert-to memory and N drum-setup extra-table
  reset on PC are missing; Master Tuning reset/memory and Yamaha `27 30`
  nibble quirk differ from spec §4.1; CC121 retains RPN selectors; same-type
  effect re-send does not reload type defaults; optional v2 blocks
  (insertion Effect2, Multi EQ, part/drum EQ+HPF, AD/VL/plugin/display,
  v2-only effect types, CBC depths, requests, bulk checksum) are OPT/GAP as
  tabulated. Supported v1.26/page-39 channel, RPN/NRPN, SysEx, Multi Part,
  Drum Setup, voice/drum-map and Effect1 features are otherwise DONE.

## 2026-12-30 NativeEngine driver voice pool allocator and configurable reserves

- **Driver pool mechanics ported (DONE):** `NativeEngine` now uses the
  original WDM driver's 512-slot voice pool instead of first-free-slot
  allocation plus the synthetic reserve/oldest heuristic. The 513-entry FIFO
  free ring (`word_F4908`, head/tail), inactive 512-slot LIFO stack
  (`word_F4D18`), polyphony grow/shrink slot movement (`sub_3342B`), and
  FIFO slot-index reuse are implemented. At polyphony 32 the active slots are
  480..511, matching a driver runtime dump; shrinking while notes are active
  drains those voices before moving free slots (probe: poly 32 with 5 active
  notes -> poly 31 leaves 0 active, ring head 486 / tail 4).
- **Work-item index is the pool slot index:** the 513-slot work-item ring was
  actually the driver's voice-slot allocator (`sub_390D0`/`sub_39138`/
  `sub_39107`). Removed the separate `voice_work_item_`/work-item FIFO
  approximation; controller rotation now filters active pool slots by
  `(slot & 31) == word_F4528` as the driver does.
- **Batch allocation and note chains (DONE):** `note_on_part` allocates all
  layers before spawning voices (`sub_3C901`), links note layers into a
  cyclic chain (`voice+128` layer count, `voice+130` next slot via
  `sub_3C9AE`), and steals/frees whole note chains through `sub_391E9`/
  `sub_3C8AC`; freed slots are appended to the free ring tail.
- **Part lists, reserves, and victim selection (DONE):** added per-part
  linked lists (`part+224`/`228`, `voice+40`), held flags (`voice+8`), active
  counts (`part+196` held / `part+198` total), and priority marks. Victim
  selection ports `sub_3940A`: scan parts in descending internal part order;
  only parts with total active > `part+0` element reserve are eligible;
  released voices (`total > held`) use `sub_39274` (lowest-score released
  chain), otherwise `sub_39340` chooses the lowest-score chain with the
  driver's minimum-note avoidance. Chain score is max `voice+114` over
  layers (`sub_39230`); initial priority is `255 - 2*sound118` and is
  refreshed from work-item stage/attenuation state (`sub_327C3`/
  `sub_357C5` diagnostics out[64]) after render blocks.
- **Reserve defaults and configurability:** driver `byte_516F0` defaults are
  melodic channels = 2 and drum channel 9 = 0 (independent of polyphony);
  these match XG spec Table 3-7 (`08 nn 00`, default part10=0/other=2).
  The spec lists element-reserve data range `00H-20H` (0-32), but the
  observed original driver parser clamps to 0-64: emulator probe stored 33
  and 64 unchanged and clamped 65+ to 64. NativeEngine/Sgp2Engine mirror
  that observed clamp. XG element reserve (`08 nn 00`) and GS Partial
  Reserve (`40 01 10..1F`) replace the exact per-part value, including
  0/1/5, with no effective minimum-2 clamp. Removed the old
  `part_reserve_custom_`/priority heuristic paths. Verified with emulator
  probes: 32-note pool shrink/steal order,
  min-note avoidance (second note slot 481 stolen instead of lowest note
  60), released-tail stealing, and repeated polyphony shrink/grow.
- **Verification:** `ctest --test-dir build-win -C Release` passes all 5
  suites; `sxg_engine_alloc_tests` is 29 cases / 1530 assertions (new tests
  cover FIFO slot order, configurable reserves 0/1/5, released preference,
  and shrink drain), `sxg_sgp2_tests` 42 cases / 1833 assertions. Build is
  green (`build-win` Release).
- **Residual gap:** driver `voice+114` stage state machine (`sub_327C3`
  cases 1/3/4/5/6 and `voice+111..144`) is approximated by the diagnostics
  priority formula plus NativeEngine's existing envelope retirement; exact
  dynamic priority during release tails may differ by a few points until the
  work-item state machine is ported completely.

## 2026-12-30 VampireXG placeholder fallback and external hi-hat choke fix

- **Vampire placeholder variations fixed (DONE):** Vampire variation rows
  fill every table slot; unsupported programs point to placeholder voices
  whose 16-byte name immediately before the pre-voice header is
  `NNN = Grand Pno ` or `NNN = Empty     `. `NativeEngine` treated those as
  real voices, so on `BFVJDC_IcecapGF_XG(malicex-edit).mid` channel 8
  (0-based channel 7) Bank LSB 64 / program 27 (1-based PC 28 CleanGt2)
  resolved to the row-64 `"027 = Grand Pno "` placeholder instead of the
  capital bank 0/0 PC 27 CleanGt2. Added `prevoice_is_placeholder()` and
  treated placeholder rows as missing in the Bank 0 variation fallback
  (bank 0 LSB 0, same requested program); real `NNN = ...` names such as the
  GM2 row 4 voices remain valid. The Vampire DLL itself plays the placeholder
  piano; native now follows the XG capital-tone rule and the VampireXG `.ins`
  patch list, where PC 27 is absent from `[VMP 64 Other Wave]`.
- **External drum Alt Group choke fixed (DONE):** the alt-group choke scan
  accepted only `voice_drum_` (legacy descriptor drums), so VampireXG external
  drum voices never choked. In bank 127/0 program 25 (Analog Kit) the section-5
  descriptors for notes 42/44/46 all carry alt group 1, but open hi-hat note 46
  kept sounding after a closed/pedal note. The scan now checks
  `voice_is_drum_` and uses the reference hard stop (`deactivate_index`) for
  the exclusive group; normal melodic release on external drums was too slow.
- **Verification:** Native channel-8 render of the Icecap MIDI is now
  bit-identical to the same MIDI with CC32 forced from 64 to 0
  (`md5 d46e4093c34ee825d7afd002b7bcb958`); targeted probe spectral similarity
  to reference bank0 CleanGt is `0.987` (was matching piano placeholder at
  `0.745`). Held hi-hat probes: note 46 then note 42 after 144 ticks gives
  native 0.17-0.35 s RMS `35.2` vs reference `11.2` (previously `2442.6`);
  note 46 then note 44 gives `134.6` vs reference `149.0`. Actual Icecap
  channel 13 30 s native/reference RMS ratio `1.049`, 10 ms envelope
  correlation `0.898`. Classic S-YXG50 kit 127/0 note 46->42 probe likewise
  matches reference choke (`198` vs `298` in 0.17-0.35 s, tail `1.2` vs `2.1`).
- **Tests:** Added `Vampire placeholder variations fall back to capital tone`
  and `NativeEngine alt group chokes external drum voices` in
  `tests/engine_alloc_test.cpp`; engine allocation suite passes 33 cases /
  1553 assertions, build green (`build-win` Release), `ctest` 5/5 passed.

## 2026-12-30 VampireXG explicit Bank LSB 0 capital-tone fix

- **Fixed (DONE):** `NativeEngine::resolve_active_patch()` treated Bank 0
  LSB 0 as unassigned because its metadata row aliases the variation base row
  (Vampire maps bank/MSB 0 LSB 0 to row 0). After selecting a variation LSB,
  a later explicit CC32=0 + Program Change kept `saved_bank0_lsb` and played
  the variation voice instead of the capital tone; with Vampire bank LSB 41
  and program 2/5 this sounded like a piano preset rather than the requested
  capital program. Explicit LSB 0 is now always considered assigned and
  selects/commits LSB 0; unassigned nonzero LSBs still revert to the last
  assigned variation LSB per XG capital-tone rules.
- **Verification:** Reference Vampire.dll probes on `Vampire.bin`/`.bsm`:
  after LSB 41 PC 30, explicit LSB 0 PC 30 is bit-identical to clean bank 0
  PC 30 (corr 1.0), while unassigned LSB 5 and explicit LSB 41 both match the
  variation voice (corr -0.055 vs base 0). Native now renders the same
  relationship: after0 corr 1.0 vs base0, after5/after41 corr -0.055. Added
  `NativeEngine LSB 0 restores capital bank after variation LSB` in
  `tests/engine_alloc_test.cpp` (synthetic section 9 LSB map and two-row
  section 12 table); build green (`build-win` Release), `ctest` 5/5 passed,
  engine allocation suite passes 31 cases / 1537 assertions.

## 2026-12-30 SxgBig external drum voice index LE16 fix (SXGMU1KX SG_EVA)

- **Fixed (DONE):** `find_drum_ext_voice` read only `descriptor[17]` for
  `RomLayout::SxgBig`, but big-layout drum descriptors store the LE16 external
  voice index at `+16` (low byte in `descriptor[16]`, high byte in `+17`).
  SXGMU1KX kit program 6 descriptors (for example note 34 external index 73,
  note 36 index 156, note 49 index 157) therefore resolved to section-6 voice
  table entry 0 and played the wrong looping pre-voice; full SG_EVA renders
  built up to clipped RMS ~20k by 300 s. SxgBig now reads the LE16 field like
  Vampire; TyRus keeps the single-byte `descriptor[17]` index.
- **Verification:** Isolated SXGMU1KX kit-6 notes 36/49 now decay like the
  S-YXG1000 VST reference (note 36 .5-.6 s RMS 4230 vs 4391, 1-2 s 45.6 vs
  15.7; note 49 .5-.6 s 3535 vs 3526) instead of sustaining indefinitely;
  full SG_EVA native-vs-reference RMS ratio 0.903 (tail 305-312 s 6109 vs
  6303). Added `Big-layout ext drum index uses LE16 descriptor field` in
  `tests/engine_alloc_test.cpp`; engine allocation suite passes 30 cases /
  1534 assertions, build green (`build-win` Release).

## 2026-12-30 SGP2 element pool capped at reference 32 slots (Icecap regression)

- **Regression fixed (DONE):** `Sgp2Engine` extended the element/layer pool to
  configured polyphony up to 64 while keeping the reference 64 voice objects,
  so 64-element saturation exhausted the voice-object field: batch steals and
  free-queue elements with stale bindings failed `start_zone_voice`, dropping
  layers/notes on dense MIDI. On `BFVJDC_IcecapGF_XG(malicex-edit).mid` at
  requested polyphony 64 (128/256/512 clamp), 3113 of 10492 Note Ons returned
  false (active avg 62.1); at 32 all 10492 succeeded. SGP2.OLD and
  S-YXG2006LE.dll render identically at `--poly` 32/64/128/512 and keep the
  pool at 32 slots (VST trace `slots=32`), so `polyphony_`, `set_polyphony`,
  and `layer_capacity_` are now clamped to the reference 32 element slots.
- **Verification:** Icecap renders at requested poly 32/64/128/512 are now
  byte-identical with 0 Note On failures (13840/13840 layers started at 32);
  full-mix RMS ratio vs SGP2.OLD 0.983, 10 ms envelope correlation 0.890.
  Added `SGP2 caps element pool at reference 32 slots for high polyphony
  settings` in `tests/sgp2_test.cpp`; SGP2 suite passes 43 cases / 1919
  assertions, build green (`build-win` Release).

## 2026-12-30 SGP2 element pool and voice-object allocator

- **Reference allocator ported (DONE):** `Sgp2Engine` now implements the
  SGP2.OLD element/layer pool instead of the previous reserve/oldest-age
  heuristic: default 32 element slots in a FIFO free queue (extension to
  configured polyphony above 32 was later reverted; see entry above), 64 persistent voice
  objects, initial element `i -> voice i` bindings, and cursor-32 free voice
  rotation on natural voice finish and victim stealing. Note On allocates all
  layers as a batch before starting voices; stealing kills the victim voice,
  rebinds its element to the next free voice object, and reuses the element
  for the incoming layer. Killed/released voice objects are tracked as dying
  until the next 64-frame tick, matching the reference status transition.
- **Victim selection and ranks (DONE):** selector 8 (`sub_1000A1E0`) prefers
  active elements with payload flags bit 7 set / bit 3 clear (note-off release
  tails), requires rank > 0, and keeps the lowest element index on equal
  ranks; selector 0 (`sub_1000A0F0`) otherwise picks the highest rank across
  all active elements and the highest element index on ties. Ranks reset to 1
  on element allocation and refresh at the reference 120 ms scheduler cadence
  (`sub_10009490`, 5292 frames at 44.1 kHz; verified by runtime hook, not the
  earlier 5120-frame approximation) to velocity priority (DigiBell empirical
  `0x1000C290` curve) plus the amp-EG gain level
  (`sub_10031AB0(voice+680) >> 12`). Element release marks the payload release
  bit (0x80). GS partial reserve / XG element reserve SysEx remains parsed,
  but reference victim-order probes showed no per-part reserve floor in
  SGP2.OLD's selectors.
- **Residual gap:** on the Icecap channel-2 probe the first steals match the
  reference trace exactly (blocks 107/118: elements 7,9 then 11,1; block 129
  first victim element 3), but later victim choices can differ by a few rank
  points because the native amp-EG release gain trajectory is not bit-exact
  with the reference (`e13` rank 102 reference vs 99 native at block 129).
  Channel-2 30 s native-vs-VST correlation is 0.904 (RMS ratio 0.977), up from
  0.896 overall correlation / 0.988 RMS ratio before the allocator rewrite.
- **Verification:** SGP2 test suite updated to the reference selector tie
  order and a released-element selector test added: 42 cases / 1833 assertions
  pass. Build is green (`build-win` Release).

## 2026-12-30 Ext drum one-shot envelope and browser variant wave extensions

- **Held ext-drum cymbals fixed (DONE):** `NativeEngine` forced the final
  silent drum envelope stage (`272 = 2`) for all drum voices, including
  external pre-voice drum voices. That stage uses the legacy drum silent target
  (`284 = 0x07FF0000`), so a VampireXG channel-10 cymbal held past its initial
  envelope transition faded to silence in ~40 ms; releasing the note early
  before delayed decay applied took the melodic release path and rang out.
  Restrict the silent-stage transition to legacy descriptor drums
  (`voice_drum_`); external drum voices now follow their pre-voice element's
  delayed-decay target/rate like melodic voices. Verified VampireXG kit 0
  Crash note 49 held 2 s: native now rings to ~3.06 s (VST ~3.66 s with its
  longer tail), peak 4687.5 vs VST 4738.0, RMS at 0.15 s 1009.2 vs VST 1118.9,
  and 32-bit/x64 renders are byte-identical. Added
  `Held ext drum cymbal keeps sounding past delayed decay` in
  `tests/engine_alloc_test.cpp` (fails on the old condition, passes now).
- **Web variant wave picker (DONE):** `web/index.html` wave-bank input accepts
  `.bsm/.BSM/.smp/.SMP` in addition to `.tbl/.bin/.dec/.upcm`; the label and
  README list the variant extensions. `node web/smoke_test.js` still reports
  exports=14, and browser script syntax checks pass. Emscripten rebuild and
  Node wasm CLI Vampire cymbal render succeeded with the same 3.06 s tail.
- **Verification after final edits:** x64 native tests: engine allocations
  28 cases / 1399 assertions, SGP2 41/1825, plugin 7/11107, all passed.
  32-bit native and Emscripten `sxg_native_play` rebuilt; Vampire held-cymbal
  render verified in x64, 32-bit, and Node wasm CLI.

## 2026-12-30 Large variant banks in 32-bit native and wasm32

- **Single-buffer variant loading (DONE):** `native/sxg_wave_bank.cpp` now
  stores only the S-YXG50 stage-1 view (`pcm` remains SGP2-only), transforms
  variant PCM in place through new `decode_*_wave_to_stage1_in_place` helpers
  in `native/sxg_rom.cpp`, and offers rvalue `from_sygx50` plus non-owning
  `from_sygx50_variant_in_place`. `sxg_native_play`, plugin core, native tool,
  and wasm pass wave vectors by move; `NativeEngine::configure` accepts a raw
  wave pointer/size so a `WaveBank` can hold an external stage-1 view. This
  removes the ~4-5x 1.44 GB copies that made 32-bit `sxg_native_play` fail with
  `error: bad allocation` on VampireXG. The Windows low-arena allocator also
  retries with an OS-chosen address when fixed hints collide with the large
  bank, keeping PVL/SG enabled in the 32-bit player.
- **WASM ownership transfer (DONE):** added exported
  `sxg_wasm_create_adopt_with_config`, which takes ownership of the caller's
  wasm-heap wave pointer (freed on load failure or handle dispose) and uses
  the in-place variant loader; non-variant/SGP2 loads copy then release it.
  `web/index.html` streams the selected wave File into wasm heap in 16 MiB
  chunks to avoid a second JS-side 1.44 GB array, and uses the adopt API for
  both offline and live sessions. `web/smoke_test.js` checks the new export.
- **Verification after final edits:** 32-bit native `sxg_native_play --offline`
  Vampire `Vampire.bin`/`Vampire.bsm` 1 s render succeeded with no PVL/SG
  fallback and WAV SHA-256 identical to the x64 player
  (`a485c901...`); Emscripten rebuild succeeded; Node wasm module adopt test
  rendered 44100 frames (peak 5326, 87725 nonzero) and Node wasm CLI rendered
  a 176,492-byte 1 s WAV; `node web/smoke_test.js` reports exports=14. Added
  `Variant WaveBank move and in-place load match stage-1 decode` test in
  `tests/engine_alloc_test.cpp`; relevant tests pass (engine allocations
  27 cases/1395 assertions, SGP2 41/1825, plugin 7/11107).

## 2026-12-29 WASM config defaults, configuration pane, and playback CLI overrides

- **WASM render length (DONE):** `web/index.html` adds a "Full MIDI length"
  checkbox backed by `sxg_wasm_midi_duration`, removes the 300 s hard rejection
  and input max, clamps requested durations longer than the uploaded MIDI to
  the MIDI length, and enforces a 1-hour hard cap. The status and result
  details report MIDI length, clamping, and full-length mode.
- **WASM legato/porta option (DONE):** added `sxg_wasm_create_with_config`
  bit 32 for `fix_broken_legato_porta` (default ON), wired to both
  `NativeEngine` and `Sgp2Engine`; `web/index.html` exposes a checked-by-default
  "Fix broken legato/porta" checkbox for offline and live playback.
- **Effect enable flags (DONE):** added `NativeEngine` and `Sgp2Engine`
  reverb/chorus/variation enables (default ON) matching original driver
  command 14 `0x1A`/`0x1B`/`0x1C`; SGP2 has no variation chain, so its
  variation flag gates the external variation bus plane. Added
  `NativeConfig` `reverb`/`chorus`/`variation` parsing (used by native player,
  CLAP/VST2 plugin core, and native tool), `sxg_native_play`
  `--reverb`/`--no-reverb`, `--chorus`/`--no-chorus`, and
  `--variation`/`--no-variation`, plus WASM config bits 64/128/256 and
  checked-by-default Reverb/Chorus/Variation toggles in `web/index.html`.
- **Emscripten defaults (DONE):** added compile-time playback defaults in
  `native/sxg_config.hpp`: Emscripten/WASM builds default
  `allow_extended_pitch_bend`, `lag_free_controllers`, and
  `channel10_melodic_bank_select` to true, while desktop builds keep their
  existing false defaults and `fast_midi` remains experimental/false.
  `sxg_wasm.cpp` applies the same defaults to both `NativeEngine` and
  `Sgp2Engine` (lag-free applies to `NativeEngine`; SGP2 has no lag
  scheduler). Added `sxg_wasm_create_with_config(..., config_flags)` with
  bits 1 PVL, 2 SG, 4 extended pitch bend, 8 lag-free controllers, 16
  channel-10 melodic bank select; existing `sxg_wasm_create` and
  `sxg_wasm_create_with_options` preserve their signatures and use the
  Emscripten defaults for the new flags.
- **Web UI (DONE):** moved configuration into its own top pane with polyphony
  first (applied at engine initialization for both offline renders and live
  Web MIDI sessions), PVL/SG toggles, and the three Emscripten-default
  checkboxes. Offline/live calls use `sxg_wasm_create_with_config`; live
  details show the configured polyphony. `web/smoke_test.js` now checks 13
  exports including `sxg_wasm_create_with_config`.
 - **WASM MU voice-map selection (DONE):** added `sxg_wasm_create_with_config`
  bits 512 (`MU Basic`) and 1024 (`MU100 Native`) for SXG-Create-NF big
  WaveROMs; neither keeps the MAP2 appendix default, and conflicting bits are
  rejected. `web/index.html` exposes an "MU voice map" selector (Auto appendix
  default / MU100 Native / MU Basic) with the subscript "(for SXG-Create-NF
  'big' WaveROMs)" for offline and live playback. Verified against
  `SXGMU1KX.TBL`/`.UPCM`: Auto and MU100 Native produce the same render,
  MU Basic differs, and setting both bits returns no handle.
 - **CLI overrides (DONE):** `sxg_native_play` now accepts
  `--allow-extended-pitch-bend` / `--no-allow-extended-pitch-bend`,
  `--lag-free-controllers` / `--no-lag-free-controllers`, and
  `--channel10-melodic-bank-select` / `--no-channel10-melodic-bank-select`,
  overriding `config.ini` for the run. Verified all three flags affect wasm
  render output; `with_options` and `create()` defaults are bit-identical to
  explicit config flags `28` and `31`.

## 2026-12-29 WASM PVL/SG engines, Web MIDI live playback, and PVL wasm crash fix

- **WASM PVL/SG ABI + UI (DONE):** `native/sxg_wasm.cpp` now builds a
  `PluginRouter` alongside the AWM2/SGP2 base engine and enables PVL and SG by
  default (matching the desktop defaults). Added
  `sxg_wasm_create_with_options(..., pvl, sg)`, `sxg_wasm_plugin_status`
  (bit 0 PVL active, bit 1 SG enabled, bit 2 SG model configured), and the
  incremental live-session ABI `sxg_wasm_live_start` /
  `sxg_wasm_live_midi` / `sxg_wasm_live_render` / `sxg_wasm_live_stop`.
  Live render accepts arbitrary frame counts and emits 16-frame-aligned
  internal blocks (carry buffer keeps leftover frames), routing PVL/SG planes
  through the same `PluginBus` path as the desktop players. `web/index.html`
  is plain serif HTML with PVL/SG checkboxes, offline WAV rendering with plugin
  status, and Web MIDI live playback: MIDI messages are dispatched through
  `sxg_wasm_live_midi` and 512-frame blocks are streamed through an
  AudioWorklet (ScriptProcessor fallback). Added All notes off (CC120/123) and
  unaligned-block handling. `web/smoke_test.js` checks all exports.
- **PVL wasm crash and portability fixes (DONE):** the wasm build crashed in
  `pvl_send_long` during E_Kleine XG SysEx setup. Two latent issues in
  `native/sxg_pvl_core.c`: (1) the MIDI packet builders `sub_C01A4210`,
  `sub_C01A42C0`, `sub_C01A4340`, `sub_C01A43C0`, `sub_C01A4440` declared a
  2-byte stack array followed by scalar locals and passed 5 bytes to
  `sub_C01A40D0` (relying on MSVC x86 stack layout; clang/wasm treats the
  over-read as UB and miscompiles); they now build explicit `uint8_t packet[5]`
  buffers in the intended byte order; (2) `pvl_off_C00E4230` was typed
  `int (*)[4942]` but indexes up to ~10009+ (`[5880]`, `[8831]`, part tables
  up to `9835 + 16*15`), which clang optimized as out-of-bounds GEP poison on
  wasm; raised the bound to `[16384]` and made `dword_C0095F10` a plain
  `uint32_t*`. Relocation/function-table/arena-leave 32-bit stores now use
  `memcpy` (honor unaligned offsets). `sxg_low_arena.hpp` has an explicit
  Emscripten branch (null-hint `mmap` from wasm linear memory; Emscripten
  rejects address hints). `sxg_pvl_simd.h` replaces `nearbyintf` in
  `pvl_mm_cvt_ps2pi` with explicit `floorf` plus NaN/out-of-range handling,
  matching the render section's round-down mode independent of fenv (Emscripten
  musl fenv is a no-op). Scalar `pvl_mm_cvt_pi2ps`/support-function double math
  still uses default round-to-nearest on wasm, so wasm PVL output is
  approximate versus the native SSE2 reference (E_Kleine 8 s wasm RMS 1967 vs
  native 1957, correlation 0.90), while SG output matches native bit-identically.
- **Verification:** Emscripten 6.0.0 Release configure/build; `node
  web/smoke_test.js` (`exports=12`) and a Node ABI test: E_Kleine PVL offline
  8 s peak 18180 / RMS 1967 with `plugin_status=1`; SG_koi PVL+SG 4 s peak
  7406 / RMS 1026 (`plugin_status=7`) matching native; base E_Kleine fallback
  `status=0`; live PVL note + unaligned 100/37-frame live renders + live stop
  error handling pass. Headless Chromium UI test: offline E_Kleine 8 s and
  SG_koi 4 s renders, Web MIDI mock input enable/select, AudioWorklet live
  stream producing nonzero PCM for PVL and SG model SysEx, panic/stop cleanup,
  no console errors. Native `sxg_plugin_tests` passes 6 cases / 7005
  assertions after the PVL core fixes.

## 2026-12-29 GM2 Universal SysEx and SGP2 GS controller matrix parity

- **Original SGP2.OLD dispatch audit (REA/IDA):** real-time Universal sysEx
  `F0 7F <dev>` table `0x10057B20` has exactly seven entries:
  `04 01`, `04 03`, `04 04`, `04 05`, `09 01`, `09 03`, `0A 01`.
  Non-real-time `F0 7E` table `0x10057B74` has `08 08`, `09 01`, `09 02`,
  `09 03`; Roland `F0 43` table `0x10057BA4` carries `30 00` master tuning.
  `09 02`, other `0A` subIDs, and real-time `7F 08 08` are absent.
- **Universal `09/01` and `09/03` (DONE/DONE):** both engines now reset all
  six destination defaults (`64,64,64,0,0,0`) and apply every `pp rr` pair
  (first matching pair per destination; unknown destinations ignored),
  matching `sub_10007240`/`sub_10007320`. SGP2 applies the SGP2.OLD
  controller-scale table (`kSgp2ControllerScale`, `2*scale` for selector 5;
  `value>>1` for selector 4). `09/02` (poly-pressure destination form) is an
  explicit no-op in both engines.
- **Universal `0A/01` (DONE/DONE):** every `cc vv` pair applies; SGP2.OLD
  dispatches only `0A 01`, and `sub_100182C0` supports only selectors
  7/10/91/93 (drum setup level/pan/reverb/chorus). Other selectors and other
  `0A` subIDs are explicit no-ops. Probe confirmed program change clears the
  active GS drum setup override, so program change must precede `0A 01`.
- **GS parser mode and mode-set probes:** GS SysEx is accepted only after a GS
  reset switches the parser mode; XG SysEx is ignored while in GS parser mode.
  `40 00 7F 00` (GS Reset) and legacy `00 00 7F 00` work; `40 00 7F 7F`
  (Exit GS Mode) and `00 00 7F 01` (88 Double Module) are ignored by original
  SGP2.OLD; 88 Single (`00 00 7F 00` payload 0) acts as legacy GS Reset.
  Both engines now have explicit no-op handlers/comments for Exit/88 Double.
- **GS `40 2n 04/05/06` modulation depths and pressure matrix (DONE):** SGP2
  now consumes the MW pitch/filter/amp LFO depths through ported
  `matrix_lfo_depths` curves (`sub_1001A370`/`sub_1001AE30`/`sub_1001AEE0`/
  `sub_1001AF90`), plus channel-pressure (`4D–52`), poly-pressure, AC1 and
  AC2 direct/LFO destinations. Probe results (SGP2.OLD vs SGP2Engine):
  GS medium-depth LFO centroid 885.1/1168.2/1050.7 vs 922.8/1198.4/1074.6;
  TVF depth127 centroid 803.5 vs 818.2; TVA depth127 RMS 0.00954 vs 0.00944;
  channel-pressure amp RMS at pressure 0/16/32/64/127:
  0.02410/0.03214/0.04017/0.04017/0.04017 original vs
  0.02341/0.02965/0.03901/0.03901/0.03901 native (matching saturation).
- **SGP2 amp matrix approximation:** direct amplitude inputs use a helper
  derived from `word_1006A5E0` (`kSgp2PartGainAttenuation`; curve
  `(g*(64-depth))/64`), applied to the part level curve (`part_curve_level +
  amp_matrix_offset`, clamped 0..257, setup sum clamped 0..255) rather than
  total dry level; this fixed runaway gain and matches reference saturation.
  The exact 128×128 signed table is not extracted; the helper is documented
  as an approximation with matching endpoints/probe response.
- **Tests added:** `NativeEngine Universal 09/0A handlers apply all pairs and
  09/02 is a no-op` (`tests/engine_alloc_test.cpp`); SGP2
  `Universal 09/01 and 09/03 apply all pairs and 09/02 is a no-op`,
  `Universal 0A/01 applies every key-based pair`, and `GS controller depths
  and channel-pressure amp affect output` (`tests/sgp2_test.cpp`).
- Remaining reference-equiv/no-op items: GM2 System On has no persistent GM2
  flag in SGP2.OLD (reset type 2 only selects bank 121/120; bank/NRPN receive
  stay enabled); channel-10 melodic bank select remains opt-in; NRPN `01 0A`
  delay is voice-start only in SGP2; CC84 only resets SGP2 portamento source;
  SGP2 CC94 variation is ignored; GS Effect1 `40 01 30..3F` lacks a dedicated
  SGP2 regression test.

## 2026-12-29 SGP2 pedals, Partial Reserve, Active Sensing, and Native vibrato delay

- **SGP2 CC66 Sostenuto (DONE):** captures sounding voices on pedal-down,
  defers their Note Offs until pedal-up, keeps captured holds independent of
  CC64 Hold 1, and clears captured state on CC121.
- **SGP2 CC67 Soft pedal (DONE):** stored per part and applied at note-on by
  shifting the preset filter-velocity curve index down by 32 (minimum 1),
  mirroring the original driver `sub_35F74` behavior. Mid-note pedal changes
  do not retimbre held voices (probe-verified original/VST).
- **SGP2 CC121/CC123 (DONE):** Reset All Controllers clears sostenuto/soft
  pedal state and releases voices held only by pedals; All Notes Off now
  defers release under Hold 1/Sostenuto and marks one-shot drums low-priority.
- **SGP2 GS Partial Reserve / XG element reserve (DONE):** Sgp2Engine parses
  and stores GS Partial Reserve (`40 01 10..1F`, clamp 0-64, total ≤512) and
  XG element reserve (`08 nn 00`, observed parser clamp 0-64, total ≤512).
  SGP2.OLD's element-pool selectors do not apply a reserve floor; the later
  2026-12-30 SGP2 element-pool entry above supersedes the earlier
  reserve-aware/minimum-2 allocator experiment documented in older history.
- **SGP2 Active Sensing (DONE):** `active_sensing()` now records render time
  and a 300 ms no-data timeout runs All Notes Off, matching NativeEngine.
- **NativeEngine NRPN 01 0A vibrato delay (verified):** existing
  `lfo_base_depth_enabled` (`byte_4DF90`) gating applies; added regression
  test `NativeEngine NRPN 01 0A vibrato delay gates base pitch LFO`.
  Original/VST probe with CC77=127 also matched the Native delay onset for
  values 64/70/80/100/127.
- **GM2 Scale/Octave Tuning Adjust confirmation:** original WDM and VST
  probes for `F0 7F 7F 08 08 ... F7` (offsets 64/100) were bit-identical to
  baseline, while non-real-time `F0 7E 7F 08 08 ... F7` shifted pitch from
  261.7 to 266.7 Hz in both. Real-time `7F ... 08 08` therefore remains an
  intentional no-op with a comment in `native/sxg_sysex.cpp`.
- **RPN 00 05 confirmation:** original WDM (`sub_33964` case 5 ->
  `sub_39D8F`/`sub_39DDD`) and VST/original CC1 probes both respond to RPN
  00 05 (value 0 vs >=32), so this is original-engine behavior, not an
  extension. NativeEngine implements it; SGP2 keeps an explicit no-op handler
  and comment.
- Added SGP2 tests: `SGP2 sostenuto captures held notes and releases on
  pedal-up`, `SGP2 soft pedal shifts the filter velocity curve at note-on`,
  `SGP2 partial reserve protects per-part voice floors`, and `SGP2 Active
  Sensing timeout sends All Notes Off`.

## 2026-12-29 XG RPN/NRPN missing-handler implementation

- Added explicit XG RPN/NRPN handlers in `native/sxg_midi_state.cpp`,
  `native/sxg_engine.cpp`, and `native/sxg_sgp2_engine.cpp`:
  - **RPN 00 05 (Modulation Sensitivity, NativeEngine DONE):** implemented
    driver `sub_39D8F`/`sub_39DDD` scaling
    `clamp((5 * data_entry) >> 5, 0, 127)` into the part's MW LFO pitch
    modulation depth (`xg_raw[0x20]`, default 10). CC6 clears the LSB for
    this RPN as in the driver. Native/VST/original probes with CC1=127 matched
    the value-0 vs value->=32 modulation response.
  - **RPN 00 03/04 (Tuning Program/Bank Select):** explicit no-op handlers
    with comments in NativeEngine and Sgp2Engine; neither has a tuning
    program/bank table implementation.
  - **NRPN 01 0A (Vibrato Delay):** NativeEngine already gates the base
    pitch-LFO delay (`lfo_base_depth_enabled`, `byte_4DF90`) and Sgp2Engine
    applies it at voice start; corrected the NativeEngine ledger status from
    PARTIAL to DONE.
  - **Optional XG NRPN 01 24/25/30..3F (part HPF/EQ):** explicit no-op
    handlers with comments in `PartState::apply_registered_parameter` and
    `Sgp2Engine::apply_nrpn_parameter`; no part HPF/EQ DSP exists in either
    engine, matching the original/SGP2.OLD behavior.
  - **Optional drum NRPN 24/25/30..3F/40/41 (drum HPF/EQ and velocity
    pitch/LPF sensitivity):** explicit no-op handlers with comments in
    `NativeEngine::apply_rpn_nrpn` and `Sgp2Engine::apply_nrpn_parameter`.
- Added regression tests:
  - `tests/engine_alloc_test.cpp` — `NativeEngine XG RPN/NRPN missing
    handlers` (RPN 00 05 scaling, RPN 00 03/04 no-op, optional part/drum
    NRPN no-op state checks).
  - `tests/sgp2_test.cpp` — `SGP2 missing XG RPN and optional NRPN handlers
    are no-ops` (bit-identical rendered output with/without all new handlers).
- Updated `docs/13-gm-gs-xg-sysex-ledger.md` N/S statuses and gap summary;
  the 2026-12-28 audit entries above are superseded for these RPN/NRPN rows.

## 2026-12-29 XG/GS effect documentation audit

- Documented XG/GS effect coverage and NativeEngine audio residuals in
  [`12-xg-sysex-ledger.md`](12-xg-sysex-ledger.md) §5.1/§7 and
  [`13-gm-gs-xg-sysex-ledger.md`](13-gm-gs-xg-sysex-ledger.md) §5.8/§6:
  - NativeEngine implements all page-39 XG Effect1 reverb/chorus/variation
    types, parameters, routing, and control depths (`DONE`); Sgp2Engine
    implements reverb/chorus and accepts/stores Effect3 variation data without
    a variation audio chain.
  - XG Multi EQ `02 40 00..14` is intentionally ignored by NativeEngine (and
    not applied by Sgp2Engine) to match the original WDM driver.
  - NativeEngine audio residuals remain: startup coefficient-smoothing ramp,
    secondary `sub_28320`/`sub_211F9` bookkeeping, fallback variation families
    `23F90`/`24416`/`2442C`/`250B5`, Amp Simulator/Flanger approximation,
    family-3 PVL variation-chain residual (`Tableaux`/`Wiene`), `527.mid`
    dry-level offset, MIRROR/GS character approximation, and Phaser1 mode-2
    CLI timing caveat.
  - GS reverb/chorus macros are `DONE`/`DONE`; the extended GS Effect1 block
    `40 01 30..3F` is `DONE` for NativeEngine and mapped in current Sgp2Engine
    source, with no dedicated Sgp2Engine regression test (test-coverage gap).
- The older 2026-12-26 SGP2 GS-effect residual/TODO below is superseded by
  the later SGP2 Effect1 mapping entry.

## 2026-12-28 GM2 / GM-GS-XG controller, NRPN, RPN and GS SysEx audit

- Added [`13-gm-gs-xg-sysex-ledger.md`](13-gm-gs-xg-sysex-ledger.md) as the
  single-page ledger for the five odasan DTM pages (General MIDI Level 2,
  GM/GS/XG Controller Table, GS/XG NRPN Table, GS/XG RPN Table, GS System
  Exclusive excerpt). Every GM/GS/XG-marked row records the source marks,
  NativeEngine and Sgp2Engine status, and GS rows share the TG300B mode path
  (`F0 43 71 7E 09 01 F7` dispatches the GS reset/mode path in both engines).
- Audit findings (no engine code changed):
  - **NativeEngine gaps:** GM2 channel-10 melodic bank select `79H/xxH` is
    blocked by default unless `channel10_melodic_bank_select=true` or XG
    SysEx bank selection; RPN `00 05` (GM2 modulation sensitivity) and
    `00 03/04` are missing; optional NRPN HPF/EQ blocks (`01 24/25/30–3F`)
    and drum HPF/EQ/velocity-sensitivity blocks (`24/25/30–3F/40/41`) are
    ignored; GS Exit GS Mode and 88 Double Module Mode are missing (88 Single
    Module Mode acts as legacy GS Reset); CC94 maps to XG Variation Send
    rather than GS celeste/detune depth; NRPN `01 0A` vibrato delay is stored
    only; GM2 Controller Destination Setting/Control Change/Key-Based
    Instrument Controllers are partial (first destination pair/limited
    selectors).
  - **Sgp2Engine gaps:** CC66 Sostenuto and CC67 Soft Pedal are missing; CC94
    is ignored (no variation effect); Active Sensing is a no-op with no
    timeout; GM2 On sets bank 121/120 but leaves `gm_mode_` false (no
    persistent GM2 mode flag) and the channel-10 melodic rule remains blocked
    unless the config opt-in is enabled; RPN `00 05/03/04` are missing;
    GS `40 2n 04/05/06` modulation depths are stored only (not consumed by
    the LFO path); GS Partial Reserve is stored only (not used by voice
    allocation); NRPN `01 0A` delay applies only at voice start; optional
    NRPN HPF/EQ blocks are ignored; CC84 only resets the portamento source;
    GM2 Controller Destination Setting/Control Change/Key-Based Instrument
    Controllers are partial (pitch/filter paths only, limited selectors);
    GS Exit GS Mode and 88 Double Module Mode are missing (88 Single Module
    Mode acts as legacy GS Reset).
- Per-row status tables, message templates, and the full gap summary are in
  docs/13. Existing regression coverage for these paths lives in
  `tests/engine_alloc_test.cpp` and `tests/sgp2_test.cpp`.

## 2026-12-28 follow-up: F-Zero drum Note Off, cached pitch bend, and 32-bit CI

- **Drum receive-Note-Off descriptor byte 9 (fixed):** Driver `sub_3A883`
  copies drum descriptor byte 9 into voice+141; `sub_3A818`/`sub_36CE1`
  honor MIDI Note Off only when voice+141 is nonzero. Native had instead
  treated descriptor bytes 14/15 nonzero as the one-shot test. That matched
  most one-shot drums by accident but misclassified Analog Kit note 28
  (`desc[9]=1`, `desc[14]=30`, `desc[15]=127`): WDM/VST release it on Note
  Off (tail RMS 31/32 at 0.15 s), while native ignored Note Off and let the
  loud one-shot ring ~1.3 s (`rms 1391`, peak 11988). Note 61 has
  `desc[9]=0`, so it remains a one-shot that ignores Note Off. MIDI Note Off
  and CC123 All Notes Off now share the descriptor byte-9 rule (with an
  explicit Drum Setup Rcv Note Off override taking precedence).
- **Cached pitch-bend cents from `sub_3459E` (fixed):** Driver Pitch Bend
  (`sub_321E8`) stores raw 14-bit bend, calls `sub_3459E` to clamp positive
  full scale to `0x2000`, scale by `800 * (part+35 - 64)` cents and
  arithmetic-shift right 16 into part+280, then marks voices dirty. RPN 0/0
  data entry (`sub_33964`) and XG/GS bend-pitch-control edits only update the
  stored range for the next Pitch Bend message; they do not recalculate
  part+280 or retroactively retune sounding voices. Native recomputed bend
  cents from the current range and called `refresh_voice_pitch()` on every
  RPN/NRPN data entry. F-Zero channel 9 (0-based ch8) sends `Pitch Bend=max`
  followed by RPN 0/0=3/2, so native shifted the whole Analog Kit part by an
  extra semitone vs WDM/VST; the same issue affected channel 1's RPN 0/0=32
  segment (driver/VST clamp to 24, native config opt-in used 32). Added
  `PartState::pitch_bend_cents`, ported the exact `sub_3459E` arithmetic
  (including floor for negative values), updated reset-controller handling,
  and removed the spurious RPN/NRPN pitch refresh. Unit probes for RPN
  values `(2,0)/(12,0)/(24,0)/(32,0)` before/after Pitch Bend now match WDM
  and VST (WDM/VST clamp >24 to 24; native default matches). Added
  `NativeEngine caches pitch-bend cents at Pitch Bend messages` and
  `NativeEngine drum descriptor byte 9 controls Note Off release`.
- **F-Zero post-fix metrics (all 19 SysEx preserved; full 175 s renders):**
  full native/WDM `rms 1.0038 / env 0.9942 / spec 0.9995`; native/VST
  `rms 0.9679 / env 0.9828 / spec 0.9991`.
  Channel 9 (0-based ch8) native/WDM moved from
  `0.9867/0.9938/0.9751` to `0.9980/0.9976/0.9990`, and native/VST from
  `0.9213/0.9923/0.9742` to `0.9319/0.9920/0.9988`; half-second per-window
  median spectral cosine moved from `0.89` to `0.996`. Per-channel table
  remains:
  - ch0 `1.0027/1.0000/1.0000` vs WDM, `.9761/.9844/1.0000` vs VST
  - ch1 `1.0088/.9782/.9980` vs WDM, `.9545/.9692/.9976` vs VST
  - ch2 `1.0053/.9971/.9997` vs WDM, `.9531/.9884/.9983` vs VST
  - ch3 `1.0138/.9940/.9987` vs WDM, `.9377/.9914/.9972` vs VST
  - ch4 `1.0052/.9974/.9998` vs WDM, `.9724/.9926/.9993` vs VST
  - ch5 `1.0147/.9932/.9983` vs WDM, `.9446/.9914/.9967` vs VST
  - ch6 `0.3714/.8631/.9331` vs WDM, `.7845/.9791/.9921` vs VST
  - ch7 `1.0414/.9951/.9934` vs WDM, `1.0011/.9953/.9968` vs VST
  - ch8 `0.9980/.9976/.9990` vs WDM, `.9319/.9920/.9988` vs VST
  - ch9 `1.0091/.9970/.9982` vs WDM, `.9546/.9923/.9975` vs VST
  - ch10 `1.0394/.9954/.9802` vs WDM, `.9511/.9870/.9936` vs VST
  - ch11 `1.0029/.9989/.9994` vs WDM, `.8964/.9958/.9949` vs VST
- **Effects isolation:** fresh `revonly`/`choonly`/`varonly` F-Zero renders
  for ch1/2/5/7/10 preserve all SysEx. Spectral cosine vs VST: ch1
  `.998/.998/.998`, ch2 `.999/.999/.999`, ch5 `.997/.997/.997`, ch7
  `.997/.998/.997`, ch10 `.990/.999/.995` (reverb/chorus/variation).
  Wet-only residual (full minus dry) matches WDM within 1% RMS/0.3%
  spectral except reverb-heavy ch8 `.945` and ch11 `.974` vs VST (WDM/VST
  identical wet-only spectral), and ch6 `.978` (WDM/VST wet `.895`). These
  are VST-vs-original reverb/global-level/bandwidth reference divergences
  (default Hall1 wet-only VST cosine ~0.96 documented in
  `09-effect-parity-validation.md`), not native effect-coefficient errors.
- **VST reference offsets documented:** simple piano note probes show VST
  output ~3-4% louder, 171-172 samples later than WDM/native, and brighter
  above 10 kHz (native/VST high-band energy ~0.23-0.48 on F-Zero channels);
  WDM and native share the driver's 33.075->44.1 kHz linear-resampling path.
  VST also clamps RPN 0/0 to 24 semitones like the driver (native extended
  config is opt-in).
- **32-bit CI stack overflow (fixed):** the new portamento and lag-free
  controller tests held one or two `NativeEngine` objects plus `ParamTables`/
  `StaticTables` in the same 32-bit stack frame and crashed at test entry.
  Both test engines are now heap-allocated via `std::make_unique`; Windows
  x86 Release ctest is 5/5 passed and `sxg_engine_alloc_tests` reports 18
  cases / 311 assertions. Windows x64 Release build and ctest 5/5 passed.

## 2026-12-28 F-Zero per-channel parity findings (final)

- **Reference setup**: `F-Zero_GX_Intro.mid` filtered per MIDI channel with all
  19 SysEx events preserved; original WDM (`sxgxgwdm.sys`) and Win9x VxD
  (`xg9x/Sxgxgknl.vxd`) outputs are bit-identical on tested full/ch0/ch8
  renders (MD5 equal; `wdm_vxd` spectral/rms 1.0000 on every active channel).
  Original mode-1 voice/filter isolation uses `SXG_CPU_MODE=1 --no-pvl --no-sg`;
  the default native player uses the plugin router (early block-start MIDI
  dispatch matching the original player) and is compared against VST as the
  audible gold standard.
- **Melodic sample-record key transform (implemented)**:
  Driver `sub_3BE91` + `sub_3BF26` do not pass the raw MIDI note to
  `sub_3F56F`. The lookup key is the element key-scaled key (element byte 15
  curve around byte 16 center; byte 15 == 5 leaves byte 16) plus
  `element[13] - 64`, part note shift, and master transpose, clamped 0..127.
  Evidence from direct mode-1 driver dumps:
  - PC31/bank LSB64 (element 13=52, selector 78) has records 439 key0-63,
    440 key64-74, 441 key75-96, 442 key97-127; driver selects record 440 at
    note85 because effective key is 85-12=73, while native previously selected
    record 441 (record end-anchor 176 vs 218).
  - PC7/bank LSB65 has two elements with different selectors/transposes:
    element0 selector 81 (elem13=64) picks raw-note record 451 for note50;
    element1 selector 215 (elem13=83) picks record 978 (key54-77) for note50
    because effective key is 50+19=69. Driver slot-1 anchor matches record 978.
  - PC16/bank0 (selector 83, elem13=52) switches records at driver notes
    97 and 111 (effective keys 85 and 99), proving the -12 shift.
  - XG master transpose +2 shifts the PC31 record boundary from note76 to
    note74, confirming the master-transpose term. Element byte 8=5 (PC81)
    does not shift the lookup key.
  - Static PC31/bank64 note85 probe after the fix matches direct mode-1
    driver exactly (`rms=0.9999`, `env=1.000`, `spec=1.000`, `wcorr=1.000`,
    lag 0). Dry workset deltas vs direct mode 1: ch10
    `rms 0.8823 -> 0.9968`, `env 0.9449 -> 0.9962`,
    `spec 0.9820 -> 0.9997`; ch11 `spec 0.9915 -> 0.9997`,
    `rms 0.9543 -> 0.9910`. Remaining ch7 residual is dynamic automation, not
    static sample selection.
- **Driver work-item controller refresh cadence (implemented behind
  `lag_free_controllers`)**: `sub_30504` (command-17 drain) calls
  `sub_32BF5(4)`. Each call advances `word_F4528` modulo 32 four times and
  each step processes the 16 work items at `word_F4528 + 32*k` (k=0..15), so
  every one of the 512 work items is refreshed once every 8 driver drains.
  One drain corresponds to a 432/448-frame output render chunk (~10 ms at
  44.1 kHz), giving an effective ~80 ms refresh period for part-derived
  gain/sends/pan/LFO/envelope parameters queued by `sub_328A7`
  (`sub_357FB` spawn is immediate; `sub_3431F` marks work-item dirty flags,
  and `sub_324E8`/`sub_32599` process filter/pitch EG updates for all work
  items on every drain).
  - Probe: PC7/bank65 note50 with CC11 changed every 16 ticks (33 ms); driver
    `f76`/`f244` stepped only at ~0.64, 0.72, 0.80, 0.88, 0.96, 1.04, 1.12,
    1.20 s (~80 ms cadence), skipping intermediate CC11 values.
  - In contrast, dynamic CC74 dumps show `f72` filter cutoff changing every
    ~20 ms dump via the `sub_324E8` dirty path; CC74 is not on the 8-drain
    rotation.
  - F-Zero ch7 dry vs direct mode 1 is `rms=0.9016`, `env=0.9584`,
    `spec=0.9926`, while static single-note PC7/bank65 note50 (CC74=8,
    CC71=72) matches (`rms=0.9911`, `spec=0.9998`). Variant `fix74` (CC74
    fixed to 8) raises full-dry RMS to `1.0175` but leaves the first-note
    tail error (`worst=46.0s/0.54`); variant `no11` (CC11=127) gives
    `rms=0.9754`, `spec=0.9969` and moves the worst window to 133 s. Thus two
    residuals are present: CC11/gain 8-drain rotation lag and dynamic
    CC74/filter-smoothing cadence.
  - Implemented in `NativeEngine`: a 513-slot FIFO work-item ring reproduces
    the driver's `sub_390D0`/`sub_39138`/`sub_39107` allocation, and a
    432/448-frame frame-clock scheduler (`eg_tick_schedule_`, matching the
    driver `0x56F18` schedule starting at index 1) advances the 32-residue
    work-item rotation and processes per-channel dirty refresh masks
    (pitch/filter/envelope/EG-rate) on every drain. The audio block is not
    split into 432/448 chunks (the native voice renderer's 128-frame segment
    rounding would drop tail frames and distort spectra).
  - `[native] lag_free_controllers`: `false` (new default) applies gain/pan/
    sends/LFO through the 8-drain rotation and pitch/filter/envelope dirty
    refreshes on the next drain; `true` restores the previous native
    immediate-update behavior and flushes pending dirty channels. Verified
    dynamic CC11 probe against WDM: default native `rms=1.0000`,
    `env=0.9989`, `spec=0.9999`; lag-free `rms=0.9738`, `env=0.9835`
    (expected immediate-vs-rotated difference). Dynamic CC1/pan/send/CC74/
    pitch-bend probes confirm rotation vs next-drain timing respectively.
  - Dry F-Zero channel parity vs direct mode-1 WDM after controller/sample
    fixes: ch7 `rms=1.0226`, `env=0.9944`, `spec=0.9992`, worst 0.134;
    ch10 `rms=1.0047`, `env=0.9971`, `spec=0.9997`, worst 0.140;
    ch11 `rms=0.9910`, `env=0.9942`, `spec=0.9997`, worst 0.275.
- **Portamento source-key parity (implemented)**: driver `sub_3A483` selects
  the portamento source key from the previous note (part+203, default 60) or
  an active gliding work item; `sub_3BE91` under portamento uses the higher of
  source/target as the sample-lookup/pitch key (descending: source;
  ascending: target), while `sub_36971` computes
  `v5 = byte_50D18[elem[15]] * (target - source)` and either glides from 0 to
  `v5` (descending) or from `-v5` to 0 (ascending), snapping when CC5=0.
  `NativeEngine::note_on_part` now selects the record/pitch base with the
  effective key, bakes the descending shift into the voice base, and starts
  the portamento offset at `-v5`. Evidence: program 7/bank 65 multi-sample
  pairs (62->50, 50->62, 62->57, 57->50) now match driver RMS/tails and end
  at driver pitch words (`62->50`: source record + `-1200 c`; 50->62 target
  record); first note 50 with CC65 already enabled uses default source 60 and
  matches VST's lower-pitched tail (`end 0.72 s` both). F-Zero ch7 late
  segment 124-137 s improved from `rms=0.7921`, `env=0.8913`,
  `spec=0.9698`, worst 46.7% to `rms=1.0646`, `env=0.9878`, `spec=0.9939`,
  worst 9.3% vs direct mode-1 WDM; disabling portamento gives `rms=1.0482`,
  `env=0.9946`, `spec=0.9987`.
- **Ch9 analog-kit cymbal report (investigated, not reproducible on 4MB/SGP2
  note 61)**: Analog Kit is bank 127/0 MIDI program 25 (1-based PC26). Note
  61 maps to drum descriptor offset `0x5a0` (`root=78`, 16-bit sample anchored
  at `0x2c08c0`, `a_before=3468`, `b_after=0`, `desc[14]=16`,
  `desc[15]=126`, one-shot/ignores Note Off). Isolated probes across 4MB
  (`sxgbin41`), 2MB (`sxgbin21`), big-layout `SXGMU1KX`, GS/GM/XG resets,
  velocities, CC72/73/75, effects on/off, repeated 16th-note rolls and
  SGP2.OLD/native SGP2 all gave identical note-61 durations (`0.72 s` absolute
  from 0.5 s onset) and RMS within a few percent vs WDM/VST; the sample is
  short (0.157 s) and its envelope tail is not extended by Note Off or note
  length. Analog-kit cymbal keys 49/51/52/53/55/57/59 do show VST's
  near-silent retirement threshold cutting ~0.1-0.6 s earlier than WDM/native
  (e.g. key 49: VST 1.44 s vs native 1.77 s, WDM mode-1 1.85 s, WDM mode-2
  1.57 s) while envelopes and spectra agree until near silence (<0.1% FS).
  No audible longer ring-out was found for note 61; if the report refers to a
  different kit/note or a non-default ROM, that context is needed.
- **Final F-Zero per-channel verification (Release x64 native vs WDM/VST;
  full 175 s renders retaining all 19 SysEx)**: `rms/env/spec` (worst relative
  window ratio):
  | channel | vs WDM | vs VST |
  |---|---|---|
  | full | `1.0154/0.9800/0.9976` (worst 3.28) | `0.9790/0.9665/0.9970` (worst 1.51) |
  | ch0 | `1.0027/1.0000/1.0000` | `0.9761/0.9844/1.0000` |
  | ch1 | `1.0085/0.9783/0.9980` | `0.9543/0.9695/0.9976` |
  | ch2 | `1.0053/0.9971/0.9997` | `0.9531/0.9884/0.9983` |
  | ch3 | `1.0138/0.9940/0.9987` | `0.9377/0.9914/0.9972` |
  | ch4 | `1.0052/0.9974/0.9998` | `0.9724/0.9926/0.9993` |
  | ch5 | `1.0142/0.9932/0.9983` | `0.9441/0.9914/0.9967` |
  | ch6 (plugin route) | `0.3714/0.8631/0.9331` | `0.7845/0.9791/0.9921` |
  | ch7 | `1.0414/0.9951/0.9934` | `1.0011/0.9953/0.9968` |
  | ch8 | `0.9867/0.9938/0.9751` | `0.9213/0.9923/0.9742` |
  | ch9 | `1.0091/0.9970/0.9982` | `0.9546/0.9923/0.9975` |
  | ch10 | `1.0595/0.9915/0.9805` | `0.9694/0.9844/0.9930` |
  | ch11 | `1.0029/0.9989/0.9994` | `0.8964/0.9958/0.9949` |
  Channels 12-15 are inactive. WDM vs VxD reference WAVs remain byte-identical
  on full/ch0/ch8 (MD5 equality; full `954bb317c9310b5c96b62932391f9757`).
  New regression tests in `tests/engine_alloc_test.cpp` cover sample lookup
  key transforms (element transpose/note shift/key scale), portamento
  source-key/descending base and default source 60, and lag-free vs
  rotation/dirty scheduling; `sxg_engine_alloc_tests` 16 cases / 294
  assertions and `sxg_tests` 3 cases / 38 assertions pass.

## 2026-12-28 NativeEngine pitch-bend vibrato parity

- **Bend LFO matrix depth**: `part_lfo_pmod_ctrl` / `part_lfo_fmod_ctrl` /
  `part_lfo_amod_ctrl` treated `xg_raw[0x26..0x28]` as 64-centered values even
  though XG parameter defaults are raw 0 and driver `sub_37520` / `sub_3736A` /
  `sub_37448` add the raw 0..127 depth byte directly. With the default raw 0,
  NativeEngine synthesized a -64 bend depth and attenuated (or zeroed) CC1
  vibrato whenever pitch bend was off-center. Fixed all three matrices to use
  the raw byte; explicit XG `08 NN 26 40` now matches the original/VST response
  and default remains unaffected. Updated `docs/12-xg-sysex-ledger.md`.
- **Live vibrato offset across pitch updates**: `NativeEngine::refresh_voice_pitch`
  carried the old `field56 - field60` rate-space LFO delta across pitch bends,
  but `field100` (`pitch_lfo_scaled`) is derived from the new pitch word
  `field340` (octave/fraction scaling). Added `current_pitch_lfo_delta()` to
  recompute the live offset from the renderer's current LFO phase `field20`,
  wave table, and new `field100` before writing `field56`; this matches the
  renderer's 128-frame control formula and Sgp2Engine's convention of adding
  the current LFO pitch output to every post-bend pitch update.
- **Verification** (`GABBERXG.mid` channel 1 isolated, vs original):
  fixed -12 st bend RMS/env/spec/wave `1.014/.860/1.000/.988`, fixed +12 st
  `1.014/.934/1.000/.986`, explicit Bend LFO PMOD 64 `1.019/.999/1.000/.998`;
  vibrato peak-to-peak matches original (`0.67 Hz` at -12 st, `10.09 Hz` at
  +12 st, `19.51 Hz` with PMOD 64; previously native had `0.0 / 1.35 Hz`).
  Full 30 s GABBERXG native/orig `rms=0.963 env=0.957 spec=0.993` (was
  `1.020/.935/.984`). Added regression test `NativeEngine pitch-bend keeps
  raw LFO depth and live vibrato offset`; `sxg_engine_alloc_tests` 254
  assertions / 13 cases pass.

## 2026-12-28 NativeEngine rapid-note/long-release CPU and allocation audit

- **Profile**: on `DDRExtreme_MusicRollCreditsXG.mid` (measure 12, ticks
  5280-5760, ch4 rapid duplicated toms with ch5 long release) active voices
  peaked around 286; on `TalesofEternia_Luishka.mid` active voices stayed
  around 175 with loud long-release tails. Idle/effects were already faster
  than original; the excess cost was mode-1 voice DSP scaling with active
  voices (filter ~50% of voice time, sample generation ~26%, dry/slice mixes
  ~23%). Original default playback selects its MMX mode-2 voice kernels.
- **Per-note/per-block heap audit**: `NativeEngine::resolve_parts()` returned
  a freshly allocated `std::vector<int>` for every Note On/Off/CC/program/
  bend/pressure call; replaced with fixed stack `PartTargets` (16 entries,
  preserving invalid-channel and no-listener drop semantics). Audited the
  remaining note/render hot paths: `spawn_voice`, `refresh_voice_*`,
  `render_block`, `render_pcm_block`, `render_voice_*`, DSP/effects, and
  `sxg_render_pipeline.cpp` contain no per-note or per-block heap allocations.
  `temp_.resize` only grows on a larger block size, `EffectDriver`'s event
  queue is now reserved at construction, and the fast-MIDI player's per-block
  `std::function` dispatch closure was replaced with a stack context (its
  per-4-frame slot arrays are also no longer zero-initialized every segment).
- **Voice renderer fixes**: `native/sxg_voice_render.cpp` caches loop-invariant
  voice fields/gain/filter steps and uses a local 128-frame scratch buffer
  instead of ring-resident strided scratch. Added
  `native/sxg_voice_render_chunk.cpp` with batched rendering of up to four
  eligible voices (same frame count/start offset) in lockstep: control/sample/
  mix phases stay per-voice, while the filter phase runs four lanes in SSE2
  (scalar fallback on non-SSE2/ARM/wasm). Per-lane LFO zero-table selection,
  per-lane state progression, and per-frame ring addition order are preserved,
  so rendered audio is bit-exact (`MD5` unchanged from pre-optimization for
  full DDR 21 s, Luishka 30 s, and isolated ch4 measure-12 probes). The
  normal pipeline also skips unnecessary slot-array initialization.
- **Verification**: Windows x64 Release `ctest` 5/5 pass. DDR 21 s native
  median `0.83 s` vs original default `0.82 s` (was ~`1.15 s` native;
  original mode-1 ~`1.47 s`, Sgp2Native ~`1.12 s`; repeated runs show ~28-30%
  native reduction and near parity with original MMX). Luishka 30 s native
  median `0.78 s` vs original default `0.72 s` (was ~`1.00 s` native;
  original mode-1 ~`1.22 s`, Sgp2Native ~`1.52 s`). Isolated ch4 measure-12
  3 s probe `0.11 s` native vs `0.13 s` original. Full-song outputs remain
  bit-exact to the pre-optimization native baseline (`MD5` `807b9c2b...` DDR,
  `9d9c227c...` Luishka). Emscripten 7.0.5 rebuild and Node WASM smoke/CLI
  help checks pass with the new chunk renderer (scalar fallback).

## 2026-12-28 Emscripten 7.0.5 nightly build fix

- GitHub Actions run `52218458453` job `161478511489` failed at
  `Build WebAssembly module and Node CLI` because `emsdk install latest` now
  selects Emscripten 7.0.5 (LLVM 23/libc++ 23 dropped transitive header
  includes). `native/sxg_sgp2.cpp` used `std::abs` without including
  `<cstdlib>`; added the missing include.
- Fixed the smoke-test help check `node sxg_native_play.js --help | grep ...`
  to merge stderr (`2>&1`) because the CLI writes usage to `std::cerr`.
- Verified clean Emscripten 7.0.5 configure/build (`-G Ninja`,
  `Release`, tests/CLAP off), `web/smoke_test.js` (`wasm smoke OK: ... exports=6`),
  both Node CLI checks, and an incremental Emscripten 6.0.0 rebuild + smoke.
  YAML parse passes.

## 2026-12-28 Native parity sweep: pan law, drum pan, filter smoothing, SGP2 layers, WASM

- **NativeEngine pan law fix** (`part_pan_levels`, `native/sxg_engine.cpp`):
  WDM/VST (`0x35D37`/`0x35503`) add the nibble term indexed by part pan to the
  element table indexed by element pan only; the old port combined
  `part_pan + element_pan - 64` into one table index, over-attenuating quiet
  sides by ~3 nibbles. F-Zero channel-1/2 L/R ratios now match
  (ch1 native/VST side/mid `.341/.345`), full-mix native/orig side/mid
  `0.2326/0.2327` (was `.261/.233`), nat/VST RMS `0.9643`, env `0.9784`,
  spec `0.9968`.
- **NativeEngine drum descriptor pan gating**: legacy drum descriptor
  `kDrumPanOffset[desc[4]]` was suppressed whenever any NRPN drum override bit
  was set (e.g. pitch coarse). It is now suppressed only when the pan override
  bit (`mask & (1<<7)`) is set, in both `spawn_voice` and
  `refresh_voice_pan`; F-Zero ch8 note-46 NRPN pitch probe returns from
  native L/R 1.00 to 0.50 matching both references.
- **NativeEngine filter cutoff smoothing**: ported the driver's per-voice
  `sub_35AB7`/`sub_35D9D`/`sub_35A75` smoothing state
  (`filter_smooth_part_cutoff_`/`total_cutoff_`/`counter_`/`rate_`) and
  `byte_4F018` delta curve; CC71/CC74, filter EG and drum updates now queue
  `command 12` param `0x440` rate (`dword_47CC0[rate] * rate_scale`) instead of
  leaving field 260 at its spawn maximum (172,687,360). This fixes the
  resonant low-frequency ring when a cutoff jump lands on active voices:
  F-Zero ch6 native/VST RMS `2.43 -> 0.74`, env `0.773 -> 0.982`,
  spec `0.9169 -> 0.9939` (fx0: RMS `.815`, env `.969`, spec `.9989`);
  static probe RMS/centroid behavior is unchanged.
- **SGP2 drum/GM NRPN parity** (uncommitted work completed this pass):
  `refresh_voice_amp_rates` adds signed drum attack/decay rate offsets
  (sub_1000B620/B6F0/B7A0); drum pitch uses centered-64 coarse/fine
  (`sub_10015000`); drum level override uses
  `kSgp2PartGainAttenuation[min(2*level,255)]` with factory default 127;
  resonance override is additive `(124*(res-64))/128`; drum pan override adds
  centered offset and pan-0 takes the fixed pan-position-17 class; GS 0x41
  pitch is centered at 60 while XG/nRPN is centered at 64; NRPN `01 08/09/0A,
  20/21, 63/64/66` and drum NRPN `14..1F/24/30/31/34/35` are mapped;
  `commit_part_patch` resets drum setup overrides on drum patch commits and
  returns melodic parts to normal mode; CC6/96/97 apply both RPN and NRPN,
  CC38 RPN only.
- **SGP2 group fine pitch fix**: `sub_10014D20` adds
  `(25 * signed7(group.byte5)) / 32` cents for each zone group; the engine had
  omitted it, collapsing stereo/layered pairs whose groups carry opposite
  signed fine-pitch offsets. With the fix program 89 dry probe native/VST RMS
  `557/575`, L/R corr `.324/.334`, side/mid `.715/.707` (previously mono L/R
  corr 1.0); FERRYMAN full-song
  native/VST RMS `1.004` (was `1.42`/`+2.9 dB`), env `.992`, spec `.9987`,
  stereo width matches; CHORALO improved to RMS `.893`, env `.936`,
  spec `.995`. Full 33-song SGP2 sweep medians: RMS ratio `.9694`, env
  `.9914`, spectral cosine `.9980`, side/mid difference `+0.04 dB`.
- **Emscripten / WebAssembly frontend**: added `native/sxg_wasm.cpp` (memory
  only ABI: create/render/dispose/last_error/is_sgp2/midi_duration; supports
  both AWM2 and SGP2 engines), `web/index.html` (file pickers, offline render,
  Web Audio playback, WAV download), `web/smoke_test.js`, and the
  `emscripten` nightly job/artifact `sxg_decomp-web-wasm.tar.gz` plus release
  notes entry. Root CMake excludes `original/` under `EMSCRIPTEN`; native
  CMake adds the `sxg_native_wasm` target and NODERAWFS CLI builds; wasm32
  fixes in `native/sxg_low_arena.hpp` (`UINTPTR_MAX <= 0xFFFFFFFFu`) and
  `native/sxg_pvl_engine.cpp` (direct wasm32 `invoke_pvl` with typed args).
  Emscripten 6.0 binaryen `fpcast-emu` needs `-O1` link optimization; verified
  local emcc build and Node smoke (`wasm smoke OK`, AWM2/SGP2 renders
  non-zero, CLI `--help`).
- **Velocity Sense formula fix (both engines)**: replaced the old
  `velocity*depth/64 + offset - 64` mapping with the reference formulas.
  NativeEngine now mirrors WDM `sub_3CA24`:
  `velocity*depth/64 + 2*offset - 128`, clamped to 1..127 (a clamped result
  remains a valid Note On); Sgp2Engine mirrors SGP2 `sub_1001CD20`:
  `(velocity*depth)>>6 + 2*offset - 127`, clamped to 2..128. EPIC_6& isolated
  SGP2 ch1 `rms 1.590 -> 0.984, env 0.732 -> 0.992, spec 0.995 -> 1.000`;
  full SGP2 EPIC_6& `rms 0.842 -> 0.963, env 0.976 -> 0.995, spec 0.974 ->
  1.000`; AWM2 NativeEngine full EPIC_6& `rms 1.065 -> 0.934, env 0.922 ->
  0.981, spec 0.989 -> 0.991`.
- **SGP2 amplitude rate key/velocity scaling and controller rounding**:
  ported `sub_1000BC30/BCA0/BD10/BD80` key/velocity curve offsets (sub-block
  words +14/+18/+20/+22, scale nibbles sub[30]&0xf, sub[31]&0xf,
  sub[32]>>4, sub[32]&0xf) into attack/decay1/decay2 base indices before
  CC73/CC75 limits, and corrected CC73 decay limit `((127-cc)>>1)+4` and
  CC75 arithmetic-shift rounding. Program 33 probe decay ratios became
  `0.97` across notes 24..80 (previously `0.52..1.76` trend); SGP2 EPIC_6&
  ch1/ch3/ch6/full now `rms .984/.965/.970/.963`, env `.992/.997/.999/.995`,
  spec `1.000`. Added `SGP2 velocity sense uses SGP2 fixed-point depth and
  offset` and `SGP2 key and velocity amplitude rate scaling match reference
  offsets` tests.
- **SGP2 pitch quantization**: reference `sub_100349b0` converts element+268
  via `fixed=(cents*4096)/75`, 1024-entry table index `fixed>>6`, effective
  cents `index*75/64`; implemented the same quantization in
  `quantize_sgp2_pitch_ratio`. Probe pitch errors dropped from up to 1.27
  cents to 0.03..0.28 cents (FFT peak comparisons); program 19 dry layered
  waveform correlation `.998/.995/.976/.940/.931` over 0.05..1.7s (was
  dropping to ~0), dry19 envelope `.828 -> .892`; CHORALO full `rms .886 ->
  .894`, env `.936 -> .939`, spec `.994 -> .996`.
- **SGP2 mono no-carry update**: removed `MonoEgState`/saved EG/velocity carry;
  without portamento mono note changes stop previous layer voices and start
  fresh zone/EG/velocity state (portamento retune only while active).
  `fix_broken_legato_porta` docs updated accordingly.
- **Regression sweeps (after all engine changes)**: SGP2 33-song medians:
  RMS ratio `.97835` (abs dB `.190`), env `.99798`, spec cosine `.99950`,
  frame mean `.98880`, best-lag peak corr `.99264`; remaining outliers
  CHORALO (rms `.894`, env `.939`, reverb width), CYBRGATE (`spec .986`),
  CAROUSEL (`spec .993`, lag 385), DARKNESS (env `.970`, gt4k -3.4 dB).
  AWM2 34-song medians: native/VST rms `.9637`, env `.9867`, spec `.9967`,
  SM diff `.09 dB`; native/original rms `1.0138`, env `.9947`, spec `.9993`,
  SM diff `.19 dB`; F-Zero rms `.9643`, env `.9784`, spec `.9969`.
  x64 and Win32 `ctest` 5/5 pass; Emscripten rebuild succeeds and Node smoke
  prints `wasm smoke OK: sxg_native_wasm.js exports=6`; Chromium upload/render
  of `web/index.html` succeeds for both AWM2 (F-Zero 3 s: 132300 frames, peak
  32768, 84024 non-zero samples) and SGP2 (3 s: 132300 frames, peak 32767,
  84369 non-zero samples).

## 2026-12-28 Native Apple Silicon (macOS ARM64) high-address PVL/SG arena (DONE — native engine)

XNU on arm64 enforces the 4 GiB `__PAGEZERO`, so the low-address arenas used
by PVL and SG cannot exist on Apple Silicon. Added a portable high-address
guest-base mode selected automatically on Apple arm64 (and by
`-DSXG_FORCE_HIGH_ARENA` for local high-arena testing):

- `native/sxg_guest_ptr.h/.cpp`: shared capped pointer-token registry for PVL
  function pointers and non-arena pointers at `0x80000000..0xC0000000`.
- `native/sxg_low_arena.hpp`: maps PVL/SG arenas above 4 GiB with a positive
  low-32 guest base validated to `[0x10000000, 0x80000000 - size)`, rejects
  unsafe kernel fallback mappings and retries, returns token IDs from
  `low_function_thunk`, and runs entry points directly rather than switching
  to a low stack.
- `native/sxg_pvl_core.c`: dynamic guest base, native context-pointer shadow
  (`dword_C016CF18`), translated PVL table/function pointers and queue
  helpers, host render-plane plumbing, and pointer-parameter fixes for long
  SysEx and drum-note paths.
- `native/sxg_sg_core.c`: sets its guest base from `sg_set_arena`, translates
  guest pointers through `sg_host_ptr`, and fixes pointer-argument and
  pointer-field conversions across the mechanical translation.
- Added the `macos-arm64` nightly job on `macos-15` (Apple Silicon): configure,
  build native CLI tools/CLAP/tests, run `ctest`, verify arm64 Mach-O outputs,
  and publish `sxg_decomp-macos-arm64.tar.gz`; `release` now waits for it and
  lists the archive. CI path filters now include `**/*.c`.
- macOS ARM64 allocation fix: `allocate_low_arena` now uses
  `mach_vm_allocate(VM_FLAGS_FIXED)` over 4 GiB address bands and valid
  low-32 offsets on Apple platforms instead of relying on non-fixed `mmap`
  hints. The initial `macos-arm64` CI run failed to allocate both PVL/SG
  arenas because XNU ignored the hints and returned addresses whose low 32
  bits were outside the guest-base range. Verified locally on macOS 26.6.2
  (Apple Silicon): `ctest` passes 5/5, including all 6 `sxg_plugin_tests`
  cases (PVL reference hashes, SG note render, router cases), plus the
  workflow's arm64 Mach-O/`--help` smoke checks.
- macOS ARM64 high-arena PVL crash fix: several mechanically translated PVL
  helpers passed host pointers through decompiler `int` parameters
  (`sub_C0173FA0`, `sub_C0174110`, `sub_C0183AC0`, `sub_C017EDF0`,
  `sub_C017EEC0`, `sub_C0190340`). Their 32-bit truncation produced unmapped
  low guest addresses on Apple Silicon, so `demos/pvl_songs/BlkHole.mid`
  SIGSEGV'd at ~38 s (exit 139, incomplete WAV) while `--no-pvl` rendered
  fine. Changed those parameters and call sites to typed `uint8_t *` pointers.
- AArch64 PVL performance fix: the non-x86 SIMDe path was being slowed by
  scalar compatibility wrappers: per-float-op `pvl_ftz_m128` store/loop/load,
  manual `shuffle_ps` stack extraction instead of `simde_mm_shuffle_ps`, and
  `fegetround`/`fesetround` calls per sample. Dense PVL songs rendered slower
  than realtime, so AudioQueue underran and `StarStrp.MID` cut out in realtime
  playback. AArch64 rendering now enables FPCR round-down + FZ in
  `pvl_generated_b` (restored on exit), toggles nearest rounding via direct
  FPCR access, and uses SIMDe's `simde_mm_shuffle_ps`; non-AArch64 keeps the
  existing fallback. Full `StarStrp.MID` (219.8 s audio) now renders offline in
  17.7 s solo (19 s in the 16-way batch) and realtime 30 s null playback
  completes in 30.0 s wall (was 44.9 s); 10 s AudioQueue playback takes 10.4 s
  wall (was 12.4 s). PCM is bit-identical to pre-optimization for `E_Kleine`
  10 s, `BlkHole` 45 s, and full `StarStrp` (SHA-256 `0a828fbd...`).
- Scalar NaN comparison fix: SIMDe maps `simde_mm_cmpnle_ps`/`cmpnlt_ps` to
  `cmpgt`/`cmpge`, losing SSE's unordered (NaN) true result. PVL idle/range
  checks then treated NaN lanes as silent and truncated sustained notes on
  the non-x86 scalar fallback (`ForYou.MID` channels 1–4 VL patches decayed
  after ~44 ms while the x86 SSE path matched Windows). `native/sxg_pvl_simd.h`
  now derives both masks from inverted `cmple`/`cmplt`.
- Verification on macOS 26.6.2 (Apple Silicon): all 32 `demos/pvl_songs` and
  16 `demos/vl_songs` full offline renders exit 0 at their expected
  `smf-info` duration + tail with no `PVL disabled`/failure messages
  (`Ricrcare.mid` 487.5 s audio also completes); all 4 `demos/sg_songs`
  renders exit 0; `ctest` passes 5/5. SG uses the same high-address arena
  mechanism as PVL, but its translation keeps pointer arguments typed and the
  SG demos pass. Fixed ARM64 `ForYou.MID` full render matches the supplied
  Windows reference sample-for-sample across its 265.404 s span; x86_64
  low-arena and forced-scalar builds share the same 30 s hash; 48/48 PVL/VL
  demos pass.
- Verification on Linux x64:
  - `-DSXG_FORCE_HIGH_ARENA=1` and normal low-arena builds both pass
    `sxg_plugin_tests` (6 test cases, 7005 assertions), including PVL reference
    hashes and a new SG configured-note test.
  - 10 s `E_Kleine.MID` and `StarStrp.MID` PVL renders are byte-identical
    between high- and low-arena builds (`E_Kleine` SHA-256 `b3a84b02...`,
    `StarStrp` `01a218ed...`); 60 s renders are also byte-identical
    (`40fb9bc6...`, `bbc76638...`), and 6 s renders of `Dinojung.mid`,
    `A11.mid`, `BlkHole.mid`, `ForYou.MID`, and `AlienAtk.MID` match
    low-arena output byte-for-byte.
  - All four 10 s SG demo renders (`koi`, `mura`, `umi`, `yuki`) are
    byte-identical between high- and low-arena builds (`koi` `2c02f596...`,
    `mura` `2d1cc127...`, `umi` `5512e2e0...`, `yuki` `fe19d8f2...`).
  - 60 s PVL wall times on Linux x64: high-arena `E_Kleine` 4.42 s /
    `StarStrp` 6.04 s vs low-arena 3.99 s / 5.50 s.
- Limit: macOS ARM64 execution was initially verified only on the GitHub
  Actions job; the same high-arena code path was also exercised natively on
  Linux x64 with `SXG_FORCE_HIGH_ARENA`. After the fixed-address allocation
  fix, macOS ARM64 `ctest` and smoke checks pass locally on macOS 26.6.2.
  PVL/SG remain fixed to 44.1 kHz.

## 2026-12-27 CI portability fixes (Linux x86/ARM and macOS x64)

- The root `CMakeLists.txt` now accepts the CMake 4.1+ UNIX/Apple compiler
  architecture IDs (`x86_64`, `i686`, etc.) in addition to the older MSVC
  `x64`/`X86` spellings when deciding whether to build `original/`. The old
  regex rejected `x86_64`/`i686`, so the 32-bit Linux build silently skipped
  the original-driver/VST players and workers; its smoke-test step then failed
  on the missing `build-linux-x86/original/sxg_original_worker`. Local 32-bit
  Linux builds again produce all four original binaries.
- `native/sxg_native_play` on macOS now links `CoreFoundation`; `sxg_audio.cpp`
  and `sxg_midi_in.cpp` reference `CFRelease`, `CFStringGetCString`,
  `CFStringGetLength`, `CFStringGetMaximumSizeForEncoding`, and
  `___CFConstantStringClassReference`, which caused the macOS x64 link failure
  (undefined symbols for architecture x86_64).
- The `linux-arm64` and `linux-armv7` nightly jobs are now native-only
  cross-builds: they install no `qemu-user-static` (which no longer exists as
  an installation candidate on Ubuntu 26.04), configure with
  `-DSXG_BUILD_TESTS=OFF`, build only the portable native CLI tools and CLAP
  plugin, and verify the ELF architectures. The toolchain files no longer
  auto-detect QEMU or set `CMAKE_CROSSCOMPILING_EMULATOR`. Local Debian GCC 14
  cross-builds using those toolchains succeed for AArch64 and ARMv7 with
  `original/` absent.
- Renamed the VST2 and CLAP plugin product names to `SXG Native` and changed
  their output filenames to `SXG-Native.dll` / `SXG-Native.clap` (no spaces,
  and no `_vst2`/`_clap` suffix). The CLAP plugin ID and VST2 unique ID `GXYS`
  are unchanged; `sxg_vst2_probe`, CI packaging/smoke paths, and the macOS
  CLAP bundle name were updated. Per-target `ARCHIVE_OUTPUT_DIRECTORY` paths
  keep the MSVC `.lib`/`.exp` side files for CLAP and VST2 from colliding when
  both targets build in parallel (the `LNK1104: cannot open SXG Native.exp`
  failure on windows-x86).
- Pinned the Linux CI jobs (`linux-x86`, `linux-x64`, `linux-arm64`,
  `linux-armv7`) to `ubuntu-24.04`. Ubuntu 26.04's default `amd64v3` APT
  architecture variant made the Ubuntu-ports ARM multiarch resolver downgrade
  native compiler/runtime packages and abort with exit 100
  (`Packages were downgraded and -y was used without --allow-downgrades`); the
  ARM install steps also pass `--allow-downgrades` for ephemeral-runner
  version skew between archive and ports.

## 2026-12-27 PVL core CPU spikes and underruns (DONE — native engine)

Profiling `E_Kleine.MID` and `StarStrp.MID` exposed two sources of realtime
underruns in the portable PVL path; details and measurements are in
`docs/11-pvl-sg-native-reconstruction.md`.

- The native x86/x64 SIMD layer in `native/sxg_pvl_simd.h` implemented the
  64-bit MMX-style helpers with stack temporaries and scalar loops
  (`pvl_m_packssdw`, `pvl_m_pshufw`, shifts, lane extraction/insertion) and
  scored `pvl_mm_shuffle_ps` through stack arrays; the per-sample PVL voice
  kernels call them tens of times per rendered sample. They now use direct
  SSE2 intrinsics (movq, packssdw, pshuflw, variable-count shifts, shufps,
  lane moves) and cached stores for the smoothing/delay state that is read
  back on the next frame. `pvl_generated_a`'s two per-sample
  `fegetround()`/`fesetround()` switches now use direct MXCSR save/restore on
  x86-64 (32-bit x86 keeps the fenv path).
- `PvlEngine::initialize` re-inflated the embedded 1.77 MB VxD image and zeroed
  the full 4 MiB arena for every voice engine. A shared inflated/patched image
  template is now copied into the fresh zeroed arena, cutting a new engine
  from ~11.5 ms to ~2.3 ms after the one-time template build. `PluginRouter`
  preloads the eight one-voice engines in `initialize()`, mirroring the
  original plugin engine pool, so first notes no longer create engines inside
  the audio loop.
- Measured on Linux x64 Release (Ryzen 9 3900X, 60 s of each song through
  `PluginRouter` at 512-frame blocks; budget 11.61 ms/block):
  - `E_Kleine.MID`: average `6.33 -> 0.71 ms`, p99 `8.23 -> 0.93 ms`, over
    budget `2 -> 0` blocks; four lazy engine-creation spikes of `12.4-13.0 ms`
    at 2.0 s are gone.
  - `StarStrp.MID`: average `9.82 -> 1.01 ms`, p99 `14.7 -> 1.54 ms`, over
    budget `1642/5168 (31.8%) -> 0`; eight lazy engine-creation spikes of
    `9.2-12.4 ms` at 6.0-7.3 s are gone.
  - 256-frame blocks after the fix: average `0.37 ms` (`E_Kleine`) / `0.51 ms`
    (`StarStrp`) against a `5.81 ms` budget, zero overruns.
  - One PVL engine rendering 256 frames: `829 -> 75 us` (`0.30 us/frame`);
    eight engines show identical per-engine cost (`76.9 us`).
- Verification: 30 s renders of both demo songs are byte-identical to the
  pre-change native build (`md5 00d09312...` for `E_Kleine`, `126951a6...` for
  `StarStrp`), as are 6 s renders of `Dinojung.mid`, `A11.mid`, `BlkHole.mid`,
  `ForYou.MID`, and `AlienAtk.MID`; the PVL reference hash test in
  `tests/plugin_test.cpp` passes unchanged. Windows x64 `ctest -C Release`
  passes 5/5, and Win32 Release builds and renders cleanly. Full Windows
  offline renders now take 37 s for 320 s `E_Kleine.MID` and 33 s for 218 s
  `StarStrp.MID` (~9x / ~7x realtime).

## 2026-12-27 macOS x64 nightly build re-enabled

- Restored the `macos-x64` nightly job on the current `macos-15-intel`
  runner (the old `macos-13` label is retired), including configure/build,
  `ctest`, Mach-O smoke checks, and `sxg_decomp-macos-x64.tar.gz` packaging;
  the release job now waits for `macos-x64` and lists the archive.
- Added `-Wl,-pagezero_size,0x1000` to Intel macOS executable link flags in
  the root `CMakeLists.txt`. 64-bit macOS executables otherwise reserve the
  first 4 GiB as `__PAGEZERO`, which makes `allocate_low_arena` fail for the
  PVL/SG engines and their tests. The flag is gated to `APPLE` + `x86_64`;
  arm64 macOS rejects reduced `__PAGEZERO` binaries at exec, so ARM64 macOS
  remained outside the low-arena nightly matrix until the 2026-12-28
  high-address arena port above.
- Updated README and the PVL/SG reconstruction notes for the restored macOS
  build and the arm64 low-address limitation.
- Verification: workflow YAML and shell syntax validated; local macOS
  execution is unavailable on the Windows host, so the restored job is
  verified by CI configuration and static review rather than a local run.

## 2026-12-27 Windows ARM64 native nightly build

- Added a `windows-arm64` nightly job on `windows-11-arm`: it configures
  `-A ARM64 -DSXG_BUILD_TESTS=ON -DSXG_BUILD_VST2=OFF`, builds/tests the
  portable native CLI tools, CLAP plugin, and tests natively, verifies the
  outputs are ARM64 PEs, and publishes `sxg_decomp-windows-arm64.zip`. The
  release job now waits for and lists the Windows ARM64 artifact.
- ARM64 Windows is a native-only build: the root `CMakeLists.txt` gates
  `original/` on the compiler target architecture (so `-A ARM64` configured
  from an x64 host still skips the x86-only driver/VST hooks), and the nightly
  job disables the VST2 wrapper to match the CLAP/EXE-only scope.
- `native/sxg_low_arena.hpp` now emits a low-memory AAPCS64 stack-switch
  trampoline for Windows ARM64 (matching the ELF AArch64 assembly path) so
  reconstructed PVL entry points execute on the low 32-bit-address stack.
- Verification: local MSVC ARM64 Release cross-build (`-A ARM64`) produced
  `sxg_native_play.exe`, `sxg_native_tool.exe`, and `sxg_plugin_clap.clap`,
  all PE machine `0xAA64`, with no `original/` targets; the generated
  trampoline machine code was exercised under QEMU AArch64. Linux ARMv7/ARM64
  and Linux x64 test suites remain 5/5 passing.

## 2026-12-27 Linux ARMv7/ARM64 nightly builds

- Added Linux ARM build support to the nightly workflow:
  - `linux-arm64` (AArch64) and `linux-armv7` (32-bit ARMv7 hard-float) jobs
    cross-compile with `gcc-aarch64-linux-gnu`/`g++-aarch64-linux-gnu` and
    `gcc-arm-linux-gnueabihf`/`g++-arm-linux-gnueabihf` using
    `cmake/toolchains/linux-aarch64.cmake` and `linux-armv7.cmake`.
  - CI installs target ALSA development packages via Ubuntu ports
    (`libasound2-dev:arm64`/`:armhf`), runs `ctest` under `qemu-user-static`,
    smoke-tests the binaries, and publishes `sxg_decomp-linux-arm64.tar.gz`
    and `sxg_decomp-linux-armv7.tar.gz`; the release job now waits for both
    jobs and lists the new assets.
- The original-driver/VST players and workers are x86-only: the root
  `CMakeLists.txt` now adds `original/` only for x86/x64 targets, so ARM
  builds contain only the portable native CLI tools and CLAP plugin.
- ARM portability fixes:
  - `sxg_low_arena.hpp`: `low_function_thunk` returns direct function
    pointers on all 32-bit hosts (fixes ARMv7 PVL/SG function tables), and
    `sxg_pvl_engine.cpp` provides an AArch64 assembly trampoline that runs
    reconstructed VxD entry points on the low stack (the generated code
    truncates stack pointers to 32 bits).
  - `native/CMakeLists.txt`: compile GCC/Clang targets with `-fsigned-char`.
    The translated PVL core assumes x86's signed plain `char`; ARM's default
    unsigned `char` changed waveform/coefficient table generation and broke
    the PVL reference output.
- Verification: Debian GCC 14 cross builds using the committed toolchain
  files pass `ctest` 5/5 on AArch64 and ARMv7 under QEMU; `sxg_native_play`
  and `sxg_native_tool` smoke runs pass; `original/` is absent from both ARM
  build graphs.

## 2026-12-27 PVL/SG effect routing and non-44.1 kHz hosts (DONE — native engine)

Two plugin-engine defects are fixed; details and measurements in
`docs/11-pvl-sg-native-reconstruction.md`.

- `Sgp2Engine` now routes the external plugin bus like `NativeEngine` and the
  original driver: plane 0 dry, plane 1 into the Effect1 reverb input, plane 2
  into the chorus inputs, plane 3 dry at `kPluginVariationToDryGain` (SGP2 has
  no variation chain). The old code folded the send planes into dry at
  `kPluginSendToDryGain = 3.5`, which left PVL parts in the SGP2 backend
  completely dry. Evidence that the sends belong in Effect1: `sxg_original_play
  --pvl` on PVL-only `E_Kleine.MID` changes RMS by `0.604` between the default
  and `--no-reverb --no-chorus` renders. Post-fix wet-tail ratio is `0.0091`
  for SGP2 vs `0.0089` for `NativeEngine`, and exactly `0.0` with Effect1 off.
  Bus scale is now `kPluginToNormalized = 4.0 / 32768.0`, matching
  `kPluginBusToRingScale`; base-instrument CC91/CC93 sends are unchanged.
  `E_Kleine` SGP2 vs original RMS ratio is `1.003` (correlation `0.861`), and
  plane-3-dominant Dinojung went from `3.41x` too loud to ratio `1.071`
  (correlation `0.959`).
- Plugin parts no longer vanish at a non-44.1 kHz host rate. The PVL/SG cores
  keep their fixed 44.1 kHz clock, `PluginRouter::render_bus` resamples the
  four planes to `Options::output_rate_hz`, and `PluginInstance` arms the router
  at any host rate instead of disabling it. A 32-bit `PluginInstance` probe
  moves from RMS `0.0` to `751.8`/`836.0` at 48 kHz (XG/SGP2 banks) against
  `811.0`/`807.8` at 44.1 kHz; standalone 44.1 kHz output is byte-identical to
  the previous build. `NativeEngine` accepts a host-rate bus one-for-one via
  `mix_ratio == 4`.
- Checked by `ctest -C Release` (5/5, including the new host-rate router case in
  `tests/plugin_test.cpp`) and by the VL corpus renders above.

## 2026-12-27 Portable PVL/SG native reconstruction (DONE — native engine)

Portable PVL and SG playback is now implemented in `native/` and wired into
`sxg_native_play`:

- `native/sxg_pvl_core.c` + `sxg_pvl_engine.*` reconstruct `Sxgpvknl.vxd` in
  portable C/C++ with a low-address arena, low function thunks, a low-stack
  entry trampoline, per-engine arena rebinding, and a hardware SSE/MMX fast
  path (scalar fallback for other architectures); the known reference note
  sequence is bit-exact (hashes in `docs/11-pvl-sg-native-reconstruction.md`).
- `native/sxg_sg_core.c` + `sxg_sg_engine.*` provide the portable SG facade;
  lazy SG configuration replay and route-mask suppression are handled by the
  router.
- `native/sxg_plugin_router.*` ports the original eight one-voice PVL engine
  pool, VL voice allocator, explicit `F0 43 10 4C 70 00 vv cc F7` assignment
  handling, SysEx/short remapping, setup replay, 256-frame warm-up,
  reset/reassignment, retain-XG release forwarding, SG lazy setup, and route
  mask.
- `NativeEngine` and `Sgp2Engine` accept the four-plane `PluginBus` and inject
  it into their effect chains; the NativeEngine injection scale was calibrated
  to command-20 output (`kPluginBusToRingScale = 1.0`), and plugin-mode event
  dispatch now uses the original block-end lookahead.
- `config.ini` `[native] pvl`/`sg` switches and `sxg_native_play`
  `--pvl`/`--no-pvl`, `--sg`/`--no-sg` options are wired; both native PVL/SG
  defaults are `true` in code and in the checked-in `config.ini`, and
  `sxg_native_play`, CLAP, and VST2 instantiate the portable `PluginRouter`
  when enabled. The cores are limited to a 44.1 kHz internal clock; the router
  resamples their planes to the host/output rate (see the entry above, which
  supersedes the earlier "falls back to the base engine at other rates").
- Verified with `tests/plugin_test.cpp`, `tests/config_test.cpp`, single-note
  and multi-voice PVL comparisons against `sxg_original_play --pvl`
  (correlation 0.997-0.9997), SG `SG_koi.MID` comparison (correlation 0.991),
  and an SGP2+PVL smoke render. Full-corpus sweep remains a broader follow-up
  validation, not a missing engine feature.

## 2026-12-27 PVL/SG VxD playback in `sxg_original_play` (reference player)

### PolyVL / Speech Generation composition (DONE — original-driver reference player)

This is original-driver player work (`original/`), not a portable `native/`
engine feature. The portable native engine and CLAP/VST plugins are unchanged.

- Mapped `Sxgpvknl.vxd` (`SVL Ver.0.20d`, 1,834,123 bytes):
  critical/device init `0x171860`/`0x171870`, dispatcher `0x171910`,
  render-state init `0x16d121`, backend gate `0x159640`, and commands 3/4/
  5/6/7/13. Patched the eight SIDT/SGDT anti-debug checks, their restore
  companion, and the `0x19a4e0` `Get_DDB` debugger-probe loop to `ret`; VEH
  emulates remaining `Get_DDB` (`0x0146`) and `Get_Cur_VM_Handle` (`0x0001`)
  calls plus privileged FPU/ring instructions. PVL generates stack-resident
  VMMCall thunks and model setup code; execute-fault handling enables both the
  EIP page and the `ExceptionInformation[1]` page so code straddling a 4 KiB
  boundary does not re-fault forever (fixed intermittent init/first-note
  hangs). `PvlEngine` supports multiple simultaneous instances (VEH finds the
  instance containing EIP) and renders 256-frame quanta with four planes at
  `0x2000` byte stride.
- Multi-voice PVL underrun fix: eight one-voice `PvlEngine` instances are now
  loaded sequentially and `initialize()`d in parallel at `configure()` on a
  persistent fork-join pool capped at 8 total threads; active voices render
  concurrently per block. Reassignment/reset reuses initialized engines
  (CC120 + setup SysEx/short replay) and repeats the 256-frame silent warm-up
  before the next note; without the warm-up the first note per channel after
  stop/replay was swallowed. `ForYou.MID` 20 s offline render improved from
  16.7 s (1.2x realtime) to 7.8 s (2.5x realtime), with byte-identical output
  to the sequential reference; the 64-bit launcher + 32-bit worker matched
  direct 32-bit output at 3.4x realtime. A duplicated-`E_Kleine.MID` stop/play
  reset test now produces audible second-pass first notes (RMS 1063/2953 in
  the first 50/100 ms vs 0 before the warm-up fix).
- PVL per-voice model: one `PvlEngine` per assigned voice (polyphony 1,
  44100 Hz). Explicit `F0 43 10 4C 70 00 <voice> <channel> F7` assignments
  are remapped per engine to voice 0 / canonical channel 2; unassigned mono
  VL songs use voice 0 on the source channel. Setup history replays bank/
  program/CCs and remapped SysEx, followed by a 256-frame silent warm-up
  render before the first note (required for the VxD generated renderer).
  Non-note VL events also continue to the base engine so late PVL failure
  leaves complete state for AWM/capital-tone fallback.
- Mapped `sxgsgknl.vxd` (byte-identical to the hybrid reference, SHA-256
  `e096c8...`) with fixed base `0x20000000` and **1 MB LE object alignment**
  (object 0/1/2 at 0/`0x100000`/`0x200000`). Applied startup patch at
  `0x1533c8`, output selector `0x153bfd = 0x2000`, FPU/ring and VMM heap
  (`0x1804f`/`0x18051`) VEH handling, and init sequence control 0..2/27,
  dispatcher 5, `vfmOpen(44100)`, dispatcher `17/5`, `17/0x20`, and
  `sgEnable(1)`. Rate is re-applied explicitly after control calls because
  the local rate value was observed corrupted across those calls.
- SG routing uses `acceptsMidiChannel`; `sub_C0148EE6` accepts both bank MSB
  `0x52` (82, used by the demo songs) and `0x62` (98, hybrid plugin table)
  with bank LSB 0, so no bank conversion is needed. SG starts on
  `F0 43 10 5D ...`; setup history replays, and base note-on/note-off are
  suppressed only on channels in the SG route mask (channel 0 in the demo
  corpus). Other channels remain base AWM.
- Added `OriginalSynth::render_with_bus()` and command-20 bus render in both
  `OriginalEngine` (WDM) and `VxDEngine` (Win9x LE): descriptor is passed as
  **arg2** (`cmd(20, 0, desc)`), `desc[2]` is the prefilled external four-plane
  bus, `desc[3]` receives final stereo. Command 20 consumes the external bus at
  the base DSP internal 3/4 rate (33.075 kHz for 44.1 kHz output) and
  upsamples 3:4 at output. `CompositeEngine` pads blocks to 16 frames and
  downsamples each 44.1 kHz plugin plane 4:3 before placing it on the bus;
  omitting this made PVL/SG play five semitones flat with block-edge gaps.
  MIDI queues are drained before command 20, and output is copied back for the
  requested frame count.
- Added `CompositeEngine` to sum PVL/SG planes into the external bus and route
  events. Bank MSB 33/81/97 selects VL; explicit assignments choose per-voice
  engines; retain-XG note release/reassign logic is ported. PVL/SG failure
  disables only that plugin and forwards the base fallback.
- Syxg100-hybrid comparison: `HybridVst.cpp` fixes plugin workers at 44100 Hz
  and uses `StreamingRateAdapter` only for host-rate conversion; its
  `XgEffectsBridge` injects 128-frame float buses into the S-YXG50 VST voice
  render (not the Win9x command-20 S16 internal-rate bus), and its
  `enableCallbackStackCode()` pre-protects the callback stack range. The
  33.075 kHz command-20 bus rate is specific to the original-driver path.
- Shared `config.ini` parser now reads `[original] driver`, `pvl`, `sg`,
  `pvl_driver`, `sg_driver` (aliases `pvl_enabled`/`sg_enabled`; paths resolve
  relative to the config file), and `sxg_original_play` reads the shared
  `meta_bank`/`wave_bank` values when `--meta`/`--wave` are absent. Setting
  `[original] driver = Sxgxgknl.vxd` selects the Win9x VxD playback engine;
  leaving it unset keeps the WDM default. The 4 MB `sxgbin41.tbl`/`sxgwave4.tbl`
  default remains compatible with both engines; 2 MB tables are optional
  overrides. `sxg_original_play` accepts `--config`, `--pvl`/`--no-pvl`,
  `--sg`/`--no-sg`, `--pvl-driver`, `--sg-driver`, and `--driver`; CLI
  overrides config. The 64-bit launcher resolves config and appends the four
  plugin arguments to the 32-bit worker. PVL/SG playback requires 44100 Hz;
  non-44100 Hz playback, disabled plugins, or missing/failed VxD drivers use
  the base command-7 path and normal capital-tone/AWM output. Non-Windows
  builds ignore plugin composition and keep the base path.
- Verification:
  - All 16 `vl_songs` rendered in 8 s plugin-enabled and disabled with exit 0;
    16/16 final renders were byte-identical to the sequential PVL reference;
    earlier 11 produced different output within 8 s (first VL note earlier), the
    remaining 5 have first VL note after 8 s; `G01.mid` is silent in both
    (first note 38.55 s). Representative active mono VL: `A11.mid` 8 s plugin
    peak 17552, RMS 1536.5.
  - All 32 `pvl_songs` rendered 5 s plugin-enabled and disabled with exit 0;
    the final sweep matched the earlier sequential PVL reference byte-for-byte
    for 31/32 songs (`Taiga.mid`'s stored baseline was a truncated empty WAV;
    its final render produced 220,500 nonzero frames); 19 differ within 5 s;
    the 5 plugin/base-silent 5 s files have first VL
    notes at 5.85–8.12 s. Representative multi-voice results: `E_Kleine.MID`
    10 s plugin peak 16792/RMS 1848.2; `PRckStar.MID` 8 s plugin peak
    30424/RMS 2156.0; `Be-Bop.mid` 8 s plugin peak 3248/RMS 409.1; no
    multi-instance crashes after the VEH instance registry fix.
  - All 4 `sg_songs` rendered 35 s plugin-enabled and disabled with exit 0;
    SG plugin output nonzero and distinct from base (peaks
    `SG_koi` 19384, `SG_mura` 28360, `SG_umi` 14608, `SG_yuki` 27448). The
    first plugin/base sample difference is at 18.82 s (`SG_koi`), 15.68 s
    (`SG_mura`), 30.32 s (`SG_umi`), and 29.28 s (`SG_yuki`), matching each
    song's first channel-0 note time; output before that is identical.
  - Pitch check: `mini_vl.mid` (VL bank 97, C4 note) plugin 44.1 kHz output
    has harmonic peaks at 260/525/785 Hz after the 4:3 internal-rate
    resampling fix, matching the base C4 reference; plugin peak 3176 vs base
    2072. A 200-run stress loop of `mini_vl.mid` completed with zero timeouts
    after the stack page-crossing fix. `--block 100` for 2 s produced exactly
    88,200 frames and non-silent output.
  - All 34 `awm_songs` rendered 3 s with plugins enabled and disabled: exit
    0 and byte-identical WAVs for every song.
  - Fallback/CLI: `--no-pvl --no-sg`, `pvl=false` config, `--no-pvl` override,
    non-44100 Hz (22050 Hz), and missing `pvl_driver`/`sg_driver` all produced
    output identical to the disabled base render. Custom `--config` path
    resolution relative to `.work` matched the default PVL render; `--no-pvl`
    overrode config. 64-bit `sxg_original_play` + 32-bit worker matched the
    32-bit direct render byte-for-byte. WDM `sxgxgwdm.sys` mini VL command-20
    render matched the VxD plugin render byte-for-byte (exit 0).
  - Config `[original] driver = Sxgxgknl.vxd` resolved from the config
    directory and selected VxD playback with the default 4 MB bank; output
    matched the explicit `--driver Sxgxgknl.vxd --meta sxgbin41.tbl --wave
    sxgwave4.tbl` render byte-for-byte. CLI `--driver sxgxgwdm.sys` overrode
    the config value and matched the explicit WDM render. An invalid config
    `meta_bank` failed while `--meta`/`--wave` overrides succeeded; 2 MB
    `meta_bank`/`wave_bank` values matched explicit 2 MB playback. The 64-bit
    launcher with config-selected VxD matched the direct 32-bit render.
    `sxg_tests [config]` passed (28 assertions, 3 test cases).
  - Release builds: 32-bit `sxg_original_play`/`sxg_original_worker` and
    64-bit root `sxg_original_play` compile; temporary `pvl_probe`/`sg_probe`
    targets and sources were removed.
- Known limits: PVL/SG are Windows 32-bit VxD-only and 44100 Hz only; PVL
  has at most 8 per-voice engines; SG setup replay sends pre-config events
  immediately rather than replaying their original inter-event timing (demo
  songs configure before their first SG note).

## 2026-12-26 plugin block continuity, CI archives, and SGP2 drum policy

### Mono Note Off amplitude release phase (DONE)

- `NativeEngine` and `Sgp2Engine` now put the last mono key's voice through
  the normal amplitude-envelope release phase on Note Off instead of
  immediately deactivating or clearing it. Mono Note On replacement and
  legato slot reuse still keep the immediate mono layer-reinitialization path,
  and Hold1 still defers the release until CC64 clears.
- `Sgp2Engine` mono held-voice detection now excludes voices already in their
  release tail (or held only by sustain) so a new Note On after a released
  mono note starts a fresh envelope instead of retuning the release tail, and
  the saved velocity/EG carry is skipped for those voices.
- Release-phase completion retires the voice and deallocates its slot in both
  engines (`NativeEngine` via the render retire flag/near-silent steal and
  `Sgp2Engine` by clearing the Voice at the silent envelope level), leaving
  the slot reusable for following notes.
- Verification: `sxg_engine_alloc_tests` covers the mono release tail remaining
  active after the final Note Off, completing to `active_voice_count() == 0`,
  and reusing the freed slot for a new note; `sxg_sgp2_tests` covers the same
  sequence plus a following mono Note On clearing the release tail instead of
  retuning it.

### CC126/CC127 mono/poly mode ignore controller value (DONE)

- `NativeEngine` and `Sgp2Engine` now treat CC126 (Mono Mode) and CC127
  (Poly Mode) as presence-based mode switches for every controller value
  0..127 instead of gating on nonzero/zero values. Any CC126 sets mono mode
  and any CC127 restores poly mode.
- Mode changes now hard-stop active voices instead of taking the CC123
  release path: `NativeEngine` mirrors `sub_33546` (`sub_3952A` + `sub_37BAA`,
  the CC120 All Sound Off voice teardown), so Hold1/Sostenuto cannot defer
  the flush and one-shot drums do not survive; it clears the held-key count
  (part+213), mono flags (part+218), and resets the current mono note
  (part+203) to 60 while retaining the saved mono voice slots (part+214) and
  last Note On velocity (part+219). `Sgp2Engine` invokes its hard-stop path
  (`sub_10026160` calls part vtable `+12`, the CC120 All Sound Off path) and
  clears mono state.
- The portamento paths consume the same mono flag, so fixed mono legato
  retune-in-place (`fix_broken_legato_porta=true`) and the original/VST
  portamento bypass (`false`) behave identically for CC126=0 and CC126=1,
  and for CC127=127 and CC127=0.
- Verification: added NativeEngine and SGP2 regression tests covering
  CC126/CC127 values 0/1/2/64/127, immediate hard flush under Hold1 and of
  released tails, and portamento behavior in `tests/engine_alloc_test.cpp`
  and `tests/sgp2_test.cpp`.

### SysEx compatibility expansion for NativeEngine and Sgp2Engine (DONE)

- Extended `native/sxg_sysex.{hpp,cpp}` with explicit kinds and sub-IDs for
  GM2 Off, universal realtime master fine/coarse tuning, Global Parameter
  Control, universal realtime 09/0A part/drum matrix messages, and MIDI Tuning
  Standard `7E 08 08` scale dumps. Yamaha Master Tuning now requires the
  `43 1n 27 30 00 00 d0 d1 d2` layout.
- Added shared original-driver SysEx tables in `native/sxg_sysex_tables.hpp`
  (UR 09 controller matrices, GPC reverb/chorus tables, GS reverb/chorus macros,
  and master attenuation table).
- `NativeEngine` now applies the original driver's quirks and clamp rules:
  universal master volume uses only the second data byte (and requires both);
  fine/coarse tuning combine into voice pitch; Yamaha master tuning uses
  `clamp(16*d0+d1, 28, 228)` and 1-cent steps; XG/GS nibble master tuning
  ignores nibble 0 and clamps nibbles 1..3; GS `40 1n 00` is a two-byte
  `[bank_msb, program]` field while `40 1n 01` is ignored; XG multipart fields
  clamp receive switches, AC CC numbers, note shift, velocity limits, portamento
  switch, and assign/part modes; GS part fields map internal part modes 2/3,
  apply assign-mode `2 -> 1`, receive switches, AC CC clamps, scale tuning only
  in GS mode, and element-reserve sum enforcement; XG Drum Setup selects one of
  eight tables (`30..37`), GS map 0/1 share tables 0/1, and `00 00 7D` resets
  only the selected table. GS/GS-risk resets set GS part-10 internal mode 2 and
  single assign mode; GM2 On selects bank 121 melodic / 120 drum; GM2 Off resets
  to XG mode; GM/GM2/GS/XG resets clear master tune/fine/coarse/transpose.
  Universal realtime 09/01, 09/03, 0A/01, GPC, and MTS scale dumps update
  Native part/effect state and live voice pitch.
- `Sgp2Engine` now shares the classifier and implements the corresponding GS,
  XG, universal, Yamaha master-tuning, GPC, MTS, realtime 09/0A, and reset
  dispatch. Added SGP2 part state for XG receive switches, note/velocity limits,
  velocity sense, note shift, detune, scale tuning, element reserve, assign
  mode, routing channel, AC cache, and master tuning/transpose/attenuation.
  SGP2 GS effect block `40 01 30..3F` now writes Effect1 reverb/chorus
  parameters; GS drum setup tables expand to eight with part-mode selection;
  XG/GS drum override fields apply in both modes, including per-note key
  assign, cutoff/resonance and attack/decay overrides. SGP2 voice pool and
  eight drum-override tables are heap-backed (`std::vector`) to keep the
  expanded engine below test-thread stack limits.
- Follow-up parity fixes:
  - GS DT1 classification now requires the trailing checksum byte (its value
    is still ignored, matching the original parser).
  - `NativeEngine` distinguishes GM1 (`gm_mode_ = 1`) from GM2 On (`= 2`) so
    GM2 On keeps bank 121 melodic / 120 drum and bank select enabled; GM1
    keeps bank-select inhibition and channel-10 drum reservation.
  - Native GS effect macro/character/chorus writes keep the raw XG type bytes
    synchronized with the driver `CF180/CF181` and `CF194/CF195` state; GM2 On
    arms the reference reverb `(1,7)` / chorus `(0x41,5)` types.
  - Added `sxg::is_reset_sysex()` so players/plugins also reset cached
    bank/program state for GM2 Off, TG300B On, and XG All Parameter Reset
    (`00 00 7F`), and use GM2 melodic bank 121 / SGP2 vs Native GS drum bank
    defaults.
  - SGP2 receive-channel routing now covers controller/all-notes/all-sound-off
    helpers; AC controller caching honors CC receive gates; programmable
    pitch/filter matrix controls (`08 nn 1D..22/4D..55/5A..66`, GS `40 2n`
    mappings), channel pressure and poly aftertouch are wired into SGP2 voice
    pitch/filter state.
- Verification: `.work/build-root` Release build of `sxg_tests`,
  `sxg_sgp2_tests`, `sxg_effect_tests`, `sxg_engine_alloc_tests`; ctest 4/4
  passed (SGP2 609 assertions / 27 cases). Standalone Native SysEx probe
  checked universal volume/fine/coarse, Yamaha/XG tuning clamps, GS two-byte
  tone selection, GS part mode, eight drum tables and `7D` selection, GS
  element-reserve clamping, XG multipart clamps, MTS channel mapping, GPC
  reverb/chorus mapping, UR 09 state, and GM2 On/Off bank defaults. SGP2 probe
  checked note/velocity limits, receive switches, channel routing, master
  coarse tuning, GS/GPC/effect/drum paths, MTS scale, and XG master volume.

### Mono legato portamento config and driver curve (DONE)

- Added `config.ini` `[native]` key `fix_broken_legato_porta` (default
  `true`), wired through `sxg_native_play`, `sxg_native_tool`,
  `PluginInstance` (CLAP/VST2), `NativeEngine`, and `Sgp2Engine`.
- Preferred mode (`true`) retunes the active shared mono voice(s) in place
  on every mono Note On and Note Off held-key restore while portamento is
  active, preserving the voice's zone/sample and envelope runtime. This is
  the NativeEngine legato fix; Sgp2Engine implements the same in-place retune
  path and now accepts CC126/CC127 for any value 0..127 as a presence-based
  mono/poly mode toggle. SGP2
  fixed held-key restores intentionally retune every active mono voice on the
  channel regardless of `voice.note`: the released staccato key is still
  sounding, so filtering for the target held key previously fell through to
  the slot-respawn path and restarted the attack. The regression test checks
  immediate post-Note-Off amplitude continuity for the fixed path.
- Setting it to `false` reproduces the original/VST behavior present in both
  the S-YXG50 VST and S-YXG2006LE VST: while portamento is active, mono voice
  allocation is bypassed, so every gliding note allocates a new voice like
  polyphonic portamento and the previous voice follows the normal release
  path; held-key restore is not wired through the shared mono voice. Poly
  mode is unaffected. Without portamento, the original mono slot-reuse path
  remains. This matches the long-G1 + staccato-D5 behavior in
  `GABBERXG3.mid` channel 1 and the `xgportatest.mid` legato cases.
- NativeEngine portamento follows the original `sub_36866` curve at the
  432/448-frame drain tick in cents: time values below 24 step by
  `2 * word_4F318[time]`, while values >= 24 use the high-byte base step and
  the low-byte accumulator (`voice+56`) with the original clamp behavior.
  The previous continuous `1200/4096 * rate/128` approximation was removed.
- Verification: `xgportatest.mid` program-79 channel-1 cases (held 43 with
  83/63/71 staccato, 71/63 releases restoring 43):
  - Native false vs original: overall RMS `3346 vs 3342`, envelope
    correlation `0.992`, overlap segments spectral similarity
    `0.999-1.000` (old key and new key both sounding like the reference).
  - Native true (fixed): RMS `2699`, no old-key overlap, distinct from false.
  - Sgp2 false vs SGP2.OLD/S-YXG2006LE: RMS `4466 vs 3658`, envelope
    correlation `0.994`, overlap segments spectral similarity `0.998-1.000`.
  - Sgp2 true (fixed): RMS `4016`, no old-key overlap, distinct from false.
  - `GABBERXG3.mid` channel-1 probe: Sgp2 false RMS `11000`, low/high ratio
    `7.00` vs original `11280`/`7.22`; Sgp2 true fixed RMS `8310`, ratio
    `5.97`. Native true/false remain distinct (`7459` vs `8044`).
  - Poly CC5=80 glide slope: original `994.72 cents/s`, native
    `995.63 cents/s` (previous approximation `1004.53`). Release build +
    ctest 4/4 passed; `sxg_sgp2_tests` is 627 assertions / 27 cases.

### Native plugin host-block continuity (DONE)

- Root cause of the VST2/CLAP stutter: `PluginInstance::render_pcm` fed host
  block sizes directly into `NativeEngine::render_block`. The native voice
  scheduler rounds internal frames to 128-frame control chunks, which requires
  complete 512-output-frame blocks at 44.1 kHz; smaller host buffers advanced
  the engine past the output actually consumed, causing pitch jumps, dropped
  audio, and apparent restarts. Event offsets also split calls into
  non-quantum segments.
- `native/sxg_plugin_core.{hpp,cpp}` now clocks S-YXG50 in 16-frame-aligned
  quanta using `NativeEngine` fast-midi callbacks and buffers carry frames
  across calls; SGP2 runs in 64-frame quanta with carry. Both wrappers queue
  MIDI/SysEx with frame offsets into the shared scheduler instead of splitting
  `render_block` at event boundaries.
- VST2/CLAP wrappers (`native/vst2/sxg_vst2_plugin.cpp`,
  `native/clap/sxg_clap_plugin.cpp`) queue all block events and call
  `render_pcm` once for the host block.
- Verification via a VST2 host against the real 4 MB ROM: block sizes
  64/100/128/256/441/512/1000/1024/2048 all render 261.4 Hz C4 at identical
  RMS (~0.0353) and waveform correlation 1.0000 against 512; sample-accurate
  event offsets still land at the correct frame. `sxg_vst2_probe --audio`
  passes. A direct CLAP host probe loaded `sxg_plugin_clap.clap` and rendered
  block sizes 64/128/441/512/1024 with matching RMS (~0.0359) and peak
  (0.1321), confirming both plugin wrappers share the fixed scheduler.

### CI archive rename (DONE)

- `.github/workflows/nightly.yml` now names staged archives, uploaded
  artifacts, checksum globs, release notes, and release assets
  `sxg_decomp-*` instead of `syxg50-*` (`sxg_decomp-windows-x86.zip`,
  `sxg_decomp-windows-x64.zip`, `sxg_decomp-linux-x86.tar.gz`,
  `sxg_decomp-linux-x64.tar.gz`). Worker handoff artifacts remain
  `sxg-worker-*`.

### SGP2 channel-10 Bank Select policy (DONE)

- Added `Sgp2Engine::set_xg_channel10_melodic_bank_select` (default false)
  and wired `config.ini` `channel10_melodic_bank_select` through
  `PluginInstance`, `sxg_native_play`, and `sxg_native_tool sgp2-render`.
- Channel 10 keeps the drum bank when CC0/32 selects a melodic bank
  (including MSB 0); explicit drum/SFX banks 118/120/126/127 remain available.
  With the option enabled, bank 0 resolves melodic voices normally.
- Probe: bank 127/0 program 0 + note 60 on channel 10 matches bank 127/0
  drum output; MSB 0 without the option also matches drum output; with
  `channel10_melodic_bank_select=true` it matches the melodic bank-0 probe.
  `tests/sgp2_test.cpp` covers both modes.

### SGP2 stored-loop Note Off, voice retirement, and Alt Group choke (DONE)

- **Drum Note Off rule (corrected):** `start_zone_voice` sets
  `ignore_note_off` from metadata section-8 byte `+9` (Note Off receive), not
  from the sample's byte-6 loop/one-shot flag. Section-8 records with byte
  `+9` clear are one-shot percussion: their preset envelope decays naturally
  or Alt Group choke ends them, and MIDI Note Off is ignored. Records with
  byte `+9` set (analog/standard kit notes 26/28/29/71/72, including drum
  roll and whistles) enter release on Note Off. Open hi-hat A#2 (note 46)
  ignores Note Off and is stopped by group-1 hi-hat choke (42/44/46) or its
  preset envelope. This matches the S-YXG50 engine rule: descriptor byte 9 is
  copied to voice+141 and solely controls whether Note Off is honored
  (descriptor bytes 14/15 are release/decay parameters).
- **Voice-slot release:** Added `active_voice_count()` and tests proving a
  completed one-shot frees its slot and a released sustaining drum returns
  to zero active voices. Real SGP2.OLD dry probes of bank 127/0 program 25
  confirm note 46/36 ignore Note Off while notes 26/28/29/71/72 release;
  `tests/sgp2_test.cpp` covers both section-8 flag states.
- **Alt Group choke:** SGP2 metadata section 8 has 18 kit rows × 79 note
  entries (notes 13..91); voice header byte `+6` selects the kit row and
  record byte `+3` is the per-note Alt Group. On Note On in a nonzero group,
  active voices on the same channel/group are hard-stopped before the new
  voice starts. Standard bank 127/0 kit 1 gives notes 42/44/46 group 1;
  reference dry probes confirm every 42/44/46 pairing leaves only the new
  voice (tail diff 0 in native and reference), bank 120/0 program 48 kit 8
  has no hat group, and notes 80/81 use group 2. `tests/sgp2_test.cpp` covers
  the metadata-driven choke behavior.

### NativeEngine one-shot slot coverage (DONE)

- Added `NativeEngine::active_voice_count()` exposing the existing voice-pool
  `active_count` for test/diagnostic parity with `Sgp2Engine`.
- Added a synthetic SXG50 drum-metadata test in `sxg_engine_alloc_tests`:
  a one-shot drum voice (descriptor byte 9 clear; bytes 14/15 still carry
  release/decay data) ignores Note Off, remains active with count 1, then
  retires and drops the count to 0 when its sample reaches the end. Existing
  reservation/low-priority stealing tests remain in place.

### SGP2 low-priority voice stealing and polyphony cap (DONE)

- Fixed `Sgp2Engine::allocate_voice` to enforce `polyphony_` before handing out
  an inactive slot; previously it used all 64 voice objects before applying
  the configured 32/CLI polyphony limit.
- Added a `low_priority` voice flag. Release tails are marked low priority;
  Note Off and All Notes Off mark keyed-off one-shot percussion low priority
  while preserving its ringing tail. Allocation reclaims the oldest
  low-priority voice before falling back to the oldest held voice.
- Added `active_voice_count(channel, note)` diagnostics and tests covering
  oldest-voice fallback, keyed-off one-shot percussion, and stored-loop
  release tails.
- Final verification: `ctest` 4/4 passes after the final build;
  `sxg_engine_alloc_tests` 118 assertions / 4 cases, `sxg_tests`
  11 assertions / 1 case pass.

### SGP2 GS Reset bank mapping (DONE)

- Root cause of silent valid GS patches (e.g. GunstarHeroes_Intro.mid
  channel 8 Bank 5 PC82): `Sgp2Engine` treated GS Bank Select MSB as an XG
  bank MSB, so banks 1/5/8/16/24/26 had no metadata row and committed silent
  parts.
- `Sgp2Engine::resolve_part_patch` now tracks a GS mode set by GS Reset:
  melodic GS parts map CC0 (GS variation) to metadata bank 119 LSB, ignoring
  CC32; unassigned rows use bank-119 fallback (saved LSB, then LSB 0).
  GS rhythm channel 10 ignores Bank Select and resolves bank 120/0. GM, GM2,
  and XG resets clear GS mode and restore XG bank mapping.
- Reference probes: GS bank 16 PC39 == XG bank119/16/39, bank 24 PC4 ==
  119/24/4, bank 8 PC62 == 119/8/62, bank 1 PC80 == 119/1/80 (all exact
  waveform matches in SGP2.OLD); GS bank 5 PC82 falls back to 119/0 capital
  tone; GS channel-10 PC24 matches bank120/0 PC24 for both CC0 0 and 127.
- GunstarHeroes_Intro.mid channel isolation (20 s, SGP2.OLD vs native):
  all 12 active channels now render audible audio (previously channels 6/8/
  11/12 included silent GS banks); full-track RMS ratio 1.30, per-channel
  ratios 1.11-1.62 matching the existing SGP2 dry gain calibration residual.
- Added synthetic GS test covering bank 119 variation resolution, bank-119
  fallback, and GS rhythm bank 120. `sxg_sgp2_tests` now 475 assertions /
  18 cases.
### SGP2 CC72/73/75 amplitude envelope controllers (DONE)

- `Sgp2Engine::control_change` now handles CC72 (release time), CC73 (attack
  time), and CC75 (decay time), with defaults 64 and reset on CC121.
- Ported the reference SGP2.OLD controller mappings:
  - CC73 attack index: below 64 adds `64 - cc`; above 64 clamps to the
    0x10058D80 limit table (`sub_1000B660`). CC73 also caps the decay1 index
    for melodic voices via `sub_1000B730`.
  - CC75 decay index: `sub_1000B7E0` / `sub_1000B870` curve using
    `byte_100636E0[cc] = cc - 64`, `+abs(c)/2` below 64 and
    `- floor(c*112/128)` above 64, applied to decay2 and release2 indices.
  - CC72 release index: `sub_1000B940` mapping (below 64 adds `64 - cc` with
    max 110; above 64 clamps to the 0x10058E00 limit table).
- Stored sub-block base indices in each voice and refresh active voices when
  the controllers change, matching the reference live-update path
  (`sub_1000B1A0`/`sub_1000B460`/`sub_100301D0`/`sub_10030230`).
- Reference SGP2.OLD Applause (program 126) dry probes across CC72/73/75
  values 0/32/48/64/80/96/112/127 match native relative envelopes; piano CC75
  pre/mid probes also track. Added a deterministic SGP2 regression test;
  `sxg_sgp2_tests` is 488 assertions / 19 cases, ctest 4/4.
### SGP2 GS SysEx classification, rhythm parts, master volume, drum setup (DONE)

- Fixed SGP2 GS Reset classification: only GS DT1 `40 00 7F 00` (and legacy
  `00 00 7F 00`) resets the engine. Non-reset GS part/effect/drum-setup SysEx
  no longer resets voices; this fixes chiho.mid/yun_wan.mid continuously
  resetting at every GS message.
- GS master volume `40 00 04` implemented with the reference quadratic
  `(value/127)^2` output response (SGP2.OLD probe ratios 1.0/0.80/0.567/
  0.400/0.250/0.0625 across 127/112/96/80/64/32 matched).
- GS rhythm part mode `40 1P 15` implemented: Map1/Map2 parts resolve program
  changes against drum bank 120/0 (GS reset defaults channel 10 to Map1).
  GS Drum Setup `41 mP rr` stores per-note Map1/Map2 pitch, level, alt group,
  pan, reverb/chorus send, and Note Off/On receive overrides; GS drum pitch is
  centered at note 60. GS part volume/pan `40 1P 19/1C` update part gains.
- Reference verification: isolated GS rhythm-mode probes for channels 1/2
  match bank 120/0 PC32 (max waveform diff 0-1 sample); chiho.mid,
  yun_wan.mid, and MIRROR.MID render 20 s with normal SGP2 dry gain ratios
  (native/reference `1.22/1.30/1.24`) after the fixes (MIRROR previously
  0.73 and missing GS rhythm parts on channels 2/3). `tests/sgp2_test.cpp`
  covers non-reset DT1, GS rhythm mapping, master volume, and drum alt-group
  overrides; `sxg_sgp2_tests` is 500 assertions / 21 cases, ctest 4/4.
- **Residual/TODO (2026-12-26):** GS effect parameter blocks `40 01 30..3F`
  are now treated as non-reset but are not yet mapped into SGP2 Effect1
  macro/character parameters; other GS part/modulation blocks remain
  ignored. (Superseded: the later "SysEx compatibility expansion for
  NativeEngine and Sgp2Engine" entry records SGP2 mapping of `40 01 30..3F`
  into Effect1.)

### SGP2 portamento and GS Bend Pitch Control (DONE)

- SGP2 portamento derived from the original engine: CC65 (>= 64) stores the
  boolean enable at part+98 (`sub_100267E0`), CC5 stores the time at part+99,
  `sub_10016740` returns speed `127 - part[99]`, and CC84 resets the
  portamento source (`sub_1002546` case 84; reference probes show the next
  note jumps directly). Every melodic voice starts at the previous real Note
  On key even after Note Off and glides linearly in cents to the played key.
- The portamento rate table is the 128-entry SGP2 parameter-provider table
  (provider+0x58, dumped from SGP2.OLD); one entry is a fixed-pitch step per
  64-sample engine tick, with fixed pitch unit 75/4096 cents
  (`sub_10014D20`), so `cents/sec = table[127 - CC5] * 75/4096 *
  sample_rate/64`. Reference pitch-curve probes at CC5 32/64/96 match native
  slopes within ~1% (only a constant ~one-block event-timing offset remains);
  CC5 4..124 spans ~85,000..16 cents/sec and CC5 127/0 are effectively
  minimal/instant.
- GS Bend Pitch Control `40 2n 10` (MIRROR.MID sets `40 22..27 10 4C`)
  implemented with the GS part-to-channel table: bend range =
  `clamp(value - 64, 0, 24)` semitones. Reference probes: channel-3 max
  pitch bend is +201 cents by default, +1200 cents after `40 24 10 4C`, and
  0 cents after value 64; `40 22 10 4C` correctly leaves channel 3 unchanged,
  and `40 01 10` is ignored by SGP2.OLD. The `sxg_sgp2_tests` regression
  compares GS value 76 with RPN bend sensitivity 12 and gets bit-identical
  PCM.
- Extended pitch bend range: both `NativeEngine` and `Sgp2Engine` now apply
  `allow_extended_pitch_bend` consistently to all three range sources: RPN
  0/0, XG multipart `08 nn 23`, and GS `40 2n 10`. Without the flag the
  semantic clamp is 0..24 semitones (XG reference probe `08 03 23 7F` gives
  +2400 cents); with the flag the clamp rises to 127 semitones (value 127
  gives 63 semitones). Reference probe `08 03 23 4C` gives +1200 cents.
  Added regression coverage in `tests/sgp2_test.cpp` (GS/XG SysEx PCM equals
  the matching RPN range in both modes) and `tests/engine_alloc_test.cpp`
  (both SysEx paths in NativeEngine); `sxg_sgp2_tests` is 547 assertions /
  24 cases, `sxg_engine_alloc_tests` is 124 assertions / 5 cases, ctest 4/4.

### SGP2 mono mode and CC73/LFO envelope parity (DONE)

- SGP2 mono mode: any CC126 value 0..127 sets `Part::mono_mode` (SGP2 part+7);
  any CC127 value restores poly (the command presence is the mode toggle and
  the value is ignored in both `NativeEngine` and `Sgp2Engine`; with
  `fix_broken_legato_porta=false` and portamento
  active it falls back to polyphonic voice allocation like the reference).
  The engine maintains an 8-key held-note stack, `mono_current_note`, and
  `mono_voice_slots` (up to four saved voice-slot indices per part). In the
  original mono path every mono note change stops the previous layer voices
  immediately and initializes the target note's zone/sample/layer selection
  into those saved slots, stealing the saved slot back if another channel
  has occupied it. The slot's velocity-curve setup and current amplitude-EG
  dynamic state are carried across the zone reinitialization, matching
  SGP2.OLD element+524 and element+468/+478 probes. Portamento glides from
  the previous sounding key. Releasing the current key restores the highest
  held key into the same slots; releasing an older held key leaves the
  current note sounding; releasing the last key enters the normal
  amplitude-envelope release phase (Hold1 still defers).
  `tests/sgp2_test.cpp` covers held-note
  restoration, portamento glide crossing, CC127 poly restore, and explicit
  saved-slot reuse under a two-voice pool with cross-channel stealing.
- CC73 attack/initial level: the mapped attack index before the 0..126 clamp
  chooses the start level (sub[8] for >127, else sub[7]) via `sub_1000BC10`.
  This fixes patches with raw attack 128 (piano PC0/harmonica PC23) switching
  from fast to slow attack correctly at CC73=80.
- Amplitude LFO fix: element amplitude LFO is now a separate multiplicative
  gain factor `level_to_gain(static_base + lfo_amp) /
  level_to_gain(static_base)` instead of overwriting the envelope gain with
  `level_to_gain(eg_level + lfo_amp)`. The old overwrite replaced the linear
  slope/intercept attack and high-index release ramps with an exponential
  attenuation curve, making harmonica PC23 CC73=80 attack too slow and
  distorting CC72 release shapes. Isolated SGP2.OLD probes for harmonica PC23
  (CC73 64/72/80/96; CC72 0/32/64/80/96/112/127) now match native envelopes
  and levels (peak ratio ~1.22); piano PC0 CC73=80 also matches. Full OHC40
  SGP2 render ratio 1.232 (normal dry calibration), spectral similarity
  0.785.
- GABBERXG3 mono verification after slot-reuse rework: isolated channel-0
  render ratio 1.031, spectral similarity 0.783, 20 ms envelope correlation
  0.816; full GABBERXG3 ratio 1.038, similarity 0.778, envelope correlation
  0.796. Controlled program87 dry mono probes: long-note 19→59→restore
  ratio 1.047 / similarity 0.911, same-zone 19→30→restore ratio 1.151 /
  similarity 0.978. Reference probes showed each mono transition creates
  target-zone element state while preserving the previous velocity-curve
  setup and legato/EG runtime fields.
- Open parity item: standalone program87 high-zone envelope/level calibration
  still differs (reference decays while native holds near-constant and runs
  ~1.28x on dry standalone note 59 velocity 127), contributing to the
  residual GABBER spectral similarity.
- `sxg_sgp2_tests` is now 609 assertions / 27 cases; ctest 4/4.

### SGP2 RPN/NRPN selector mutual cancellation (DONE)

- `Sgp2Engine` Part RPN/NRPN selector nibbles now use `-1` for cleared state
  and track NRPN MSB/LSB alongside RPN. Receiving CC98/99 clears any active
  RPN selector; receiving CC100/101 clears any active NRPN selector. CC6/38/
  96/97 apply RPN 0/0/1/2 only when both RPN nibbles are populated, so data
  entry intended for an NRPN effect cannot update a stale RPN 0/0 pitch-bend
  range. CC121 Reset All Controllers still retains selector/data-entry state;
  GM/GS/XG resets rebuild default part state.
- Added `tests/sgp2_test.cpp` coverage for full and partial NRPN selection
  after RPN 0/0, incomplete RPN selection, and switching from NRPN back to
  RPN. `sxg_sgp2_tests` is 563 assertions / 25 cases; ctest 4/4.
- **Residual:** NRPN parameter dispatch (CC98/99 effect mapping) is not yet
  implemented in `Sgp2Engine`; only selector arming/cancellation is tracked.

## 2026-12-26 SGP2 Effect1 reverb/chorus completion

### SGP2 Effect1 algorithms, live parameters, and routing (DONE)

- Added `native/sxg_sgp2_effect.hpp`, `native/sxg_sgp2_effect.cpp`, and
  `native/sxg_sgp2_effect_data.hpp` (tables extracted from `SGP2.OLD`), and
  wired `Sgp2Effect` into `Sgp2Engine`.
- Ported the helper / manager / renderer state model and appliers
  (`sub_1003DFC0`, `sub_1002CB40`/`sub_1002D6F0`, `sub_10038AB0`/`38B00`/
  `38C50`/`38D00`, `sub_10040450`, `sub_10040AF0`, `sub_10040E90`,
  `sub_1003E680`, `sub_1003E960`, `sub_1003F450`, `sub_1003EFA0`,
  `sub_1003EEC0`, `sub_1003ED80`, `sub_1003EE40`), including reference reset
  behavior (`sub_1002CA40` flow) and clamp/preset tables.
- Ported generalized reverb kernel `sub_10046F40` (internal IDs 1–10,
  12–18 reachable from XG; ID 11 paths retained) and chorus kernels
  `sub_100468C0` / `sub_10046B50` (IDs 1–8, 12–20), prefilter
  `sub_10046870`, return/send mixes, gates, and send ramps. Effect3/variation
  remains parsed but audio-inert as in the reference.
- Live XG Effect1 writes now cover algorithm types, reverb parameters
  (offsets 2–11, 16–21), reverb return/pan (12/13), chorus parameters
  (34–43, 48–53), and chorus return/pan/send-to-reverb (44/45/46) through
  `sub_1002E540`/`sub_1002E720`/`sub_1002E9E0` and its attenuation tables.
- Final reference-state and parity pass (44.1 kHz, block 512, 0.5 s probes;
  dry baseline native/reference `1.215x`):
  - Dumped/matched `SGP2.OLD` helper A/B, renderer P/Q, delay, cursor, and
    LFO state against `Sgp2Effect`.
  - Fixed F450 mode 0/1 Q lookup (frequency tables use `kFilterQ[q]`
    directly; this removed reverb type 3/7/8/14/18 level offsets), renderer
    conversion/smoothing precision, EEC0 magic-multiply slope arithmetic and
    exact A7/A8/A9 curves, chorus B94=1 delay base in `3E680`/`3E960`
    (removed c13/c8 offsets), renderer id26 rejection, and reverb kernel
    float32 arithmetic. Extracted F450 frequency tables for 11025, 22050,
    33075, 44100, 48000, and 96000 Hz.
  - Reverb reachable types: spectral `0.988–0.993`, RMS `1.191–1.242x`.
  - Chorus 1–8/12–20: spectral `0.988–0.995`, RMS `1.217–1.255x`.
  - Pre-note parameter edits/routing: spectral `0.981–0.992`, RMS
    `1.199–1.275x`; mid-note edits retain the 512-frame reference
    quantization timing caveat. Offsets 86–90 and 112–117 probe as
    audio-inert variation controls in `SGP2.OLD`.
- Added deterministic tests for distinct reverb/chorus algorithms, live
  parameter/routing edits; `sxg_sgp2_tests` passes 13 cases / 297 assertions.
- Residuals: remaining `~±2–3%` wet/dry scatter tracks the pre-existing SGP2
  voice/synth dry waveform difference (dry spectral `0.991`), not effect
  coefficient state; non-44.1k synth parity is outside the calibrated SGP2
  path; Effect3/variation remains parsed/ignored as audio-inert.

## 2026-12-25 effect routing, AutoWah, and GS block completion

### AutoWah and effect-driver coefficient fixes (DONE)

- AutoWah variation (`4E/00`, family 3 index 9) was silent because the
  driver's family-3 `sub_20D88` update for ids `0x85..0x87` was mis-ported as
  a family-2 sum write to `CBEB4`. The original updates `CBBB8[id] =
  CC070[id] * 8`; `id 0x7E` computes `CBEB4 = CC370 * 0x4CFCC
  (0.00390625)`. Fixing this clears the AutoWah parity failure:
  insertion AutoWah `MW=100` RMS native/original/VST `632.1/637.2/884.2`,
  native/original ratio `0.992`, spectral cosine `1.000`; system AutoWah
  `0.0-0.7%` RMS delta and spectral cosine `1.000`.
- Fixed the `b_1c8bd` (Phaser1) parameter-11 branch to read `word_CBB64`
  (`HIWORD(dword_CBB62)`) rather than `CBB62`.
- Variation control parameter selection now follows `sub_38FA0` exactly:
  MSB `0x45..0x47` and `0x49..0x4B` -> parameter 1; `0x4E` -> parameter 3;
  `0x41..0x44`, `0x48`, and other nonzero types -> parameter 10 (dry/wet).
  The pitch-bend depth keeps the driver's literal `(pitch_bend - 32) / 32`
  arithmetic (driver quirk), with `byte_F4906` smoothed ±4 per drain.
  Chorus/distortion/amp/autowah MW and bend probes match original within
  `~0.99-1.00` RMS and `1.000` spectral cosine.

### Insertion and system variation routing (DONE)

- `sub_38A61` insertion routing (`apply_insertion_routing`) writes target and
  current routing words immediately for setup. Runtime part/master changes
  use `sub_3878F` (`set_insertion_routing_targets`) and `sub_38E0F`
  (`step_insertion_routing`), stepping current words by up to 8 per
  432/448-frame drain toward the target and applying through `sub_282F6`.
- System variation connection 1 (`sub_38882`) now writes target globals only;
  the same drain smoothing ramps ids 24/15/20/21/3/6. The driver's `e1fd(9)`
  target update for ids 4/7 is no longer applied immediately (those words are
  part of the driver's startup fade).
- Runtime CC7/10/11/91/93/94, XG/GS part volume/pan/sends, master volume, and
  XG System/GS Master Volume now refresh selected-part insertion routing;
  CC91/93/94 also refresh active voice send attenuation so system variation
  changes take effect on sounding notes.
- Master volume is folded into `part[282]`-equivalent voice level (quadratic
  driver attenuation preserved by `part_effective_level`) instead of scaling
  the final output; inserted selected parts bypass voice master/volume/
  expression and carry them through variation routing, matching `sub_376C6`.
  Runtime probes after the fixes: insertion CC7/10/11/master/XG-part-volume
  native/original RMS ratios `1.003-1.004` with spectral cosine `1.000`;
  system CC94 sweep `1.004-1.007` RMS / `1.000` spectral cosine (was
  `1.38x` before smoothing); CC91 `1.001`, CC93 `0.944` RMS / `0.999`
  spectral cosine at runtime.

### GS effect block `40 01 30..3F` (DONE for S-YXG50 behavior)

- GS Reset now arms driver reverb type 2 with the captured reset parameter
  set (`[18,10,8,13,49,0,0,0,0,40,0,3,52,7,64,0]`) and driver chorus type 1,
  matching the original driver state instead of using the old captured
  approximation.
- Reverb macro `0x30` and character `0x31` map to driver types
  `{3,4,5,1,2,8,0,0}` with the exact captured 16-word driver parameter
  tables. GS `0x32` pre-LPF maps to driver reverb parameter 4 via the
  captured 0..7 table; `0x34` time maps parameter 0 via the captured
  128-entry table. `0x33` return, `0x3A` chorus return and `0x3F`
  chorus->reverb send map to the effect-3 shadow parameters. `0x35` delay
  feedback and `0x39` chorus pre-LPF are ignored by the original driver and
  are now ignored by native.
- Chorus macro `0x38` maps to driver chorus parameter table
  `{0:{8,6,64,112}, ...}` (values >=7 clamp to macro 7); `0x3B` feedback is
  `64 + value/2`, `0x3C` delay is `value`, `0x3D` rate is
  `min(127, value*8/3)`, and `0x3E` depth is `min(127, value*4/3)`.
- Audio probes (GS Reset + one parameter, 44.1 kHz):
  - reverb macro 0..7: native/original RMS `1.005-1.007`, spectral cosine
    `1.000`;
  - reverb character 0..7: native/original RMS `1.005-1.007`, spectral
    cosine `1.000`;
  - reverb pre-LPF, time, chorus macro 0/4/7, feedback, delay, rate and depth:
    native/original RMS `1.007`, spectral cosine `1.000`.

### Geometry/scope notes

- XG Multi EQ `02 40 00..14` remains intentionally ignored for parity with the
  WDM driver (see ledger table).
- Effect types documented only in non-DB50XG/extra `efctparamdeflt.pdf`
  insertion-block tables, outside the original S-YXG50 page-39 list, are out
  of scope for this reconstruction and are not wired.
- Phaser1 validation note: late-onset (`48/00`) probes in mode 2 showed a
    level delta versus the original player, but the mode-2 kernel/coefficient
    state matches the driver. The delta is event alignment: the original
    player quantizes note events to 512-frame block starts while native
    `--fast-midi` dispatches at the exact sample, and mode-2 variation skips
    silent 12-frame chunks through the driver's `dword_57338` gate. With the
    note at block start (`phaser_t0`), native mode 2 matches mode 1 and the
    original player (`560.2 / 561.9 / 562.5` RMS; `m2/m1 = 1.003` RMS,
    `0.997` spectral; `orig/m1 = 1.004` RMS, `0.999` spectral). Mode-1
    processing hides the gate difference within the note block because it
    runs the kernel over the whole block.

## 2026-12-25 parity, effect audit, SGP2 backlog, and voice-allocation update

### SGP2 analog drumkit hi-hat pitch (DONE)

- Ported the reference pitch setup from `sub_10014D20`/`sub_100196A0`:
  percussion voices use the fixed key-60 path through `sub_100196A0`, while
  `sub_10014D20` adds sample coarse/fine, element base-block coarse/fine
  (`base[26]`/`base[27]`, signed-7, 100 cents and 25/32 cent), and
  `100*(key-root)` for melodic voices or `100*(60-root)` for percussion.
  Root-special (sample byte-0 bit 7) samples use only the sample offset.
- Regression test: `tests/sgp2_test.cpp` synthetic analog metadata at key 46
  resolves to `-597` cents (`-2400 + 3 + 400 + 1400`).
- Real `SGP2.OLD` differential probes: analog notes 36/38/40/42/46 peak
  frequencies match within 0.1%; note 46 centroid `8032.6` vs `8025.7` Hz,
  peak `7130.7` vs `7128.0` Hz in the final build.

### Native polyphony and voice allocation 32..512 (DONE)

- `NativeEngine` clamps polyphony to 32..512. Default per-channel
  `element_reserve` is distributed evenly as `polyphony/16` with remainder
  allocated to the lowest channels and a minimum of 2 per channel;
  explicit XG element-reserve writes are preserved as custom values while
  voice stealing keeps an effective floor of 2.
- `select_steal_candidate_reserved` now consumes low-priority slots first:
  released/one-shot-off/finished voices (including `voice_low_priority_`
  set on one-shot drum Note Off and All Notes Off, and voice flag `0x20000`)
  are candidates before reserved active voices.
- CLI/config clamps raised from 24 to 32..512 in `sxg_config`,
  `sxg_native_play`, `sxg_original_play`, and `sxg_vst_play`; SGP2 CLI
  polyphony clamp is 32..64 (reference SGP2 pool has 64 voice objects).
- Tests: `sxg_engine_alloc_tests` 105 assertions / 2 cases pass (clamps,
  reserves for 32/33/48/64/512, low-priority stealing). Dense 512-note stress
  probe: native `--poly 512` RMS 0.5625 vs original 0.5595; `--poly 32` RMS
  0.2429; no crash.

### Plugin artifact rename (DONE)

- CLAP/VST2 targets are now `sxg_plugin_clap` / `sxg_plugin_vst2`, producing
  `sxg_plugin_clap.clap` and `sxg_plugin_vst2.dll` on Windows and Linux
  archive/test paths. Updated `.github/workflows/nightly.yml`, `README.md`,
  plugin log prefixes, and `sxg_vst2_probe` defaults; vendor strings remain
  unchanged. Archive names were subsequently renamed to `sxg_decomp-*` (see
  the latest ledger section above).

### XG page-39 effect audit and parity (DONE for page-39 families)

- `native/sxg_engine.cpp` effect dispatch now maps all manual page-39
  reverb/chorus/variation types to the driver's internal IDs, including
  White Room/Tunnel/Basement, chorus `41/42/43` LSB 03..08 and `43/07`,
  and the full page-39 variation set (`01..0B`, `09/00..01`, `14/00..02`,
  `40..4E`, `4D` 2-band EQ, unknown nonzero -> THRU).
- `native/sxg_effect_driver.cpp` replaces all 14 stub builders
  (`b_1a801`, `b_1b394`, `b_1b9a0`, `b_1bb73`, `b_1be48`, `b_1c104`,
  `b_1c372`, `b_1c5f7`, `b_1cc4a`, `b_1cf3d`, `b_1d288`, `b_1d689`,
  `b_1e07c`, `b_1d0ae`, helpers `b_1bc23/b_1bc6a/b_1bdaf/b_1d08e/b_1e027`)
  and fixes the family-0 index `0x13` clamp table (`0x49770`), `b_1cf3d`
  mode-0 EQ fallthrough, `b_1c8bd` phaser1 stages, and `f1ebda`
  sign/comparison defect.
- Differential verification vs the Unicorn original driver: 43
  type/parameter cases, 0 coefficient mismatches outside known startup
  smoothing baseline IDs. `sxg_effect_tests` 288 assertions / 5 cases pass.
- 30 s parity sweep (final build, 44.1 kHz, block 512, poly 512):
  - F-Zero: native/VST RMS `0.939`, env `0.946`, spectrum `0.996`;
    native/original `0.968/0.962/0.995`.
  - All 29 Yaponskaya XG MIDIs: median native/VST `0.928/0.946/0.992`,
    mean `0.952`, median native/original `0.988/0.953/0.984`,
    mean RMS `0.997`; raw results in `.work/final_parity/metrics.json`.
  - Residuals: `527.mid` native/VST RMS `1.560` (pre-existing native dry
    level ~1.47x original with variation off, amplified by distortion),
    `Arizu No Moerukami` `0.664`, `Robo No Koi` `0.798`; startup smoothing
    and `sub_28320`/`sub_211F9` secondary coefficient bookkeeping remain
    unported model gaps.

### SGP2 backlog completion (DONE with documented residual)

- **Exact part curve (`sub_10019CB0`):** ported `sub_1001A750` volume/
  expression combination (`word_10063360`, 257-entry `word_1005D150`) and
  exact `word_100630A0` level-curve mapping; CC7/CC11 now fold into setup
  level. Reference element `+524` probe: 0/128 key mismatches and 0/127
  velocity mismatches; native/reference CC7/CC11 ratios constant.
- **Pitch EG release (`sub_10015c40`):** added base-block release target
  (`base+16` -> element+290) and rate (`base[7]&0x7F` -> element+280) with
  key/velocity scale and signed `base[1]` half-scaling; release state 8/9
  ramps to the reference target. Voice 416 GM2 bank 121 LSB 1 program 89
  probe matches `element+280=0`, `element+290=-4/+4`.
- **LFO waveform type 8:** identified shared sampled source at manager
  LFSR `sub_100323F0` (+108 exposed to waves 3/8/12 via `sub_10031EB0`);
  implemented `init_lfo_shared_source`/`step_lfo_shared_source` (x/y LFSR,
  `x*2^-35 + y/8`), wave-8 slopes/biases (`sub_10036660`) and S&H latch
  (`sub_100366E0`); process-block 3 state matches reference
  `x=0xf9c65a6f, y=3, value=0.496960342`.
- **Reset mode/config (`sub_10018970`):** added `kSgp2Effect1Defaults`,
  reset/apply Effect1 defaults, and reset of both reverb/chorus state on
  GM/GM2/GS/XG reset; preserved GM/XG drum bank 127 and GM2/GS bank 120.
- **XG Effect1 SysEx (`02 01 00..7F`):** added XG parameter-change parser
  and 128-byte Effect1 image, reference type maps
  (`kSgp2Effect1TypeMap`, `kSgp2Effect1TypeMapHigh`,
  `kSgp2Effect2TypeMap`), algorithm enable/disable, and reset defaults;
  type 0 disables the corresponding chain, XG reset restores algorithm 1.
- `sxg_sgp2_tests`: 273 assertions / 12 cases passed at that checkpoint.
  The remaining Effect1 algorithms were completed in the 2026-12-26 section
  above: all reachable reverb/chorus kernels, parameters, and routing are now
  rendered and differential-tested; only documented small level offsets and
  the 44.1 kHz F450-table limitation remain.

### Native modulation and controller matrix completion (DONE)

- Ported the full XG direct and LFO controller matrices from driver
  `sub_344C2`/`sub_35C45`/`sub_35D9D`/`sub_37954`/`sub_37520`/
  `sub_3736A`/`sub_37448`:
  - Bend Amplitude Control (`xg_raw[0x25]`) and Bend Filter Control
    (`xg_raw[0x24]`) are now applied; filter matrix uses driver cutoff-word
    scale (`(ctrl-64)*value/4`, bend `(delta*(ctrl-64))>>8`) instead of the
    former 1/128 approximation. Probes: MW filter 0 with CC1 127 matches
    VST RMS/centroid `46.0/134.0` vs native `43.4/134.9`; Bend filter 127
    matches VST `50.8/120.2` vs native `45.5/98.0`; MW/Bend amp response
    remains matched.
  - Full MW/Bend/CAT/PAT/AC1/AC2 LFO PMOD/FMOD/AMOD depths are computed from
    `sub_37520`/`sub_3736A`/`sub_37448`, mapped through driver tables
    `byte_4F6A8`/`byte_4F728` (pitch), `byte_4F698` (filter), and
    `byte_4E110`/`byte_4E190` (part vibrato base); element pitch-LFO depth
    `VoiceParamState` field100 is now initialized/refreshed instead of
    always zero (`sub_371C8`/`sub_37237`/`sub_372E8`/`sub_32A77`).
  - Vibrato rate now clamps the element LFO speed through
    `byte_4F828[rate+14]` (`sub_37170`/`sub_375ED`); probe rates
    native/original/VST: `0 -> 1.56/1.56/1.56 Hz`, `32 -> 2.15/2.15/2.05`,
    `64 -> 5.08/5.08/5.08`, `96 -> 7.42/7.42/7.42`,
    `127 -> 10.64/10.74/10.74`.
  - Vibrato delay (`sub_32A77` / `byte_4DF90`) gates the part base pitch LFO
    depth; probe onset times match reference (`68 -> 0.42/0.44 s`,
    `80 -> 0.60/0.62 s`, `88 -> 0.72/0.72 s`, `96 -> 1.02/1.02 s`,
    `112 -> 1.80/1.80 s`). Removed the duplicate floating-point vibrato
    path; all vibrato now runs through the driver LFO fields.
  - CAT/PAT/AC/MW/Bend amplitude/filter matrix probes and element filter
    parity retained; `soft_pedal` already matches `sub_35F74` filter-velocity
    semantics (verified against driver formula).
- GM2 reset distinction verified against original/VST: GM reset disables
  Bank Select (`gm_bank` == `gm_nobank`), while GM2 reset keeps Bank Select
  enabled (`gm2_bank` differs from `gm2_nobank`); native already matched.
  GS Assign Mode probes: mode 0 releases prior same-key voices; modes 1/2/3
  layer identically in original/VST and native. GS bank MSB/tone-map probes
  match reference RMS/centroid trends. QS300 live voice import is confirmed
  not required: the original driver retains raw 4B bulk payloads rather than
  converting them to live voices.

### Mode-2 chorus/variation full-chain completion (2026-12-25)

- **Mode-2 fixed-point kernels (DONE):** ported chorus `2BC98/2B824`,
  family-0 variation kernels `2E650/2E260/2DDD4/2C070/2C2E0/2C7FC/2CF40/2D684`,
  and family-1/2/3 kernels `2E72C/2EA1C/2EC20` plus
  `23A94/23AC8/23AFC` float-state bridges. Direct Unicorn differential tests
  are byte-exact for output slices, delay rings, and `CC750..CC877` state.
  `select_mode2_chorus_kernel`/`select_mode2_variation_kernel` implement the
  exact `sub_1632B` mapping and the full mode-2 chain is now active.
- **Coefficient/event bookkeeping (DONE):** ported `sxg_effect_mode2_setup.cpp`
  (`256C8/256F8/2578E/25844/258F8/259AC/263F6/2677A/26CD8/27253`) with
  30,205 Unicorn cases / 0 mismatches; fixed `convert_21279`,
  `qword_writer_26136` id `0x34`, chronological `sub_282F6`/`sub_28320`
  event replay with active family/index, startup fade restricted to ids
  2/4/5/7/17, XG reset default variation Delay (`family0/0x0E`), mix-balance
  refresh (`sub_1F2BB`), connection routing clears, and `byte_F4543` chorus
  type `0x43` routing offset. Default Hall1 coefficients `CC4E8..CC748`
  match emulator exactly.
- **Verification:** F-Zero 30 s native/original `0.980/0.974/0.995`,
  native/VST `0.950/0.955/0.996`; 29 Yaponskaya 30 s median native/original
  `0.992/0.959/0.992` (mean `0.997/0.953/0.988`, spectral mean up from
  `0.953`), native/VST median `0.941/0.949/0.984` with expected
  original-mode2/VST-mode1 divergence on `527`/`Okisama`/`Ancient Moon`.
  Arizu native/original `1.054/0.988/0.997`; 527 `0.862/0.964/0.958`.
  `ctest` 4/4 passes with new dispatch/full-chain tests.
- **Residuals:** mode-2 voice filter divergence (F-Zero ch6, low-CC74
  harmonica), isolated chorus `0x0D` load RMS sensitivity (spectral cosine
  `0.995`), and residual level/spectral differences where original mode2 and
  VST mode1 genuinely diverge.

### Follow-up parity fixes and mode-2 reverb port (2026-12-25)

- **Drum Setup NRPN tables / part mode / variation insertion (DONE):**
  channel-9 (part index 9) owns the default drum setup table while all other
  XG channels share `drum_setup_shared_`; XG Part Mode `1..5` selects drums on
  non-default channels; Variation Connection 0 + selected part mutes that
  part's direct dry path and routes only through variation. `527.mid` 30 s
  native/original/VST RMS `1292/1246/1272` (spectral cosine n/o `0.945`,
  n/v `0.993`), Arizu 30 s `3121/3220/3517` (n/o `0.987`, n/v `0.998`).
  `fzero-drumtest` 20 s RMS `6045/6068/6510` (dry spec `0.971`).
- **Mode-2 fixed-point reverb chain (DONE for reverb):** added
  `native/sxg_effect_mode2.{hpp,cpp}` with scalar MMX arithmetic, `sub_21153`
  wrappers, `sub_2B104` reverb kernel, coefficient seeding, 12-frame chunk
  processing, and driver `dword_57330` silence gating. `EffectDriver` now
  models the startup fade of `word_CEB58` ids 2/4/5/7/17 from `0x3FC` toward
  `word_CB910` by 4 per 432/448-frame drain. Default Hall 1 wet-only probe:
  native/original spectral cosine `0.9996`, RMS `111` vs `117` (VST `121`);
  sustained-note 0.25 s wet windows track original/VST closely. The mode-2
  path now runs the complete chorus/variation/reverb chain.
- **Tests/verification:** `sxg_effect_tests` now covers the startup word fade
  and silent-chunk gate; `sxg_engine_alloc_tests` covers shared/default NRPN
  drum tables. Full `ctest` 4/4 passes after the final build.
- **Full 30 s parity sweep (`.work/final_parity/metrics.json`):** F-Zero
  native/VST `0.950/0.956/0.996`, native/original `0.979/0.974/0.996`
  (RMS/env/spec). All 29 Yaponskaya MIDIs: median native/VST
  `0.923/0.950/0.991`, mean `0.929/0.926/0.978`; median native/original
  `0.975/0.958/0.988`. `527`, `Arizu`, and `Robo No Koi` are tracked in the
  effect validation note; Robo matches the original closely
  (`0.988/0.991/0.947`).
- **Documented residuals:** mode-2 voice filter divergence (F-Zero ch6,
  low-CC74 harmonica), isolated chorus `0x0D` / 527 level residuals, and
  original-mode2 vs VST-mode1 effect divergence; details and channel-isolated
  evidence are in `docs/09-effect-parity-validation.md`.

## S-YXG2006LE / SGP2 support update (2026-12-24)

- **SGP2 metadata parser (DONE):** `native/sxg_sgp2.*` parses `UTG VPRM`
  metadata: 10-entry offset table, 128x128 bank map, 87x128 program map,
  754 voice records (groups/zones), 6048 parameter records, 4x128 key curves,
  1064x128 velocity curves, 1989 sample records, and 1422 drum setup entries.
  Group/zone lookup implements the DLL's signed-7-bit transpose and
  key-scaling rules (`sub_1002BFA0`/`sub_1002C950`).
- **SGP2 wave decoder (DONE):** two-stage decode (`sub_1004C900` flip/rotate
  then pair swap) produces signed 16-bit LE PCM byte-identical to
  `sxgdat6l.dec`; the DLL's extra in-memory `0x5A` XOR and playback-time
  cancellation are modeled. `sxg_native_tool rom-info/rom-decode` and
  `tools/sxg_rom.py info/decrypt` auto-detect `UTG VPRM`.
- **Sample geometry (DONE):** runtime sample pointer is
  `wave_base + 4*record[8]`; sample region is
  `[anchor - 2*attack, anchor + 2*loop)` with all 1989 records in bounds and
  covering the wave ROM.
- **Reference playback (DONE):** `sxg_vst_play` host callback now returns the
  `YAMAHA` vendor string for SGP2 opcode 32, allowing the unpatched
  `SGP2.OLD` host lock to pass; `SGP2.OLD` and patched `S-YXG2006LE.dll` render
  identical 44.1 kHz output on `Grounseed_Ending_XG.mid` (2 s:
  peak 17043, RMS 2848.9, 88,200 frames).
- **Anti-debug handling:** SGP2 DLL checks (`IsDebuggerPresent`, SoftICE
  registry probes) are documented and not reproduced in native code; the host
  callback only supplies the VST host vendor/product information.
- **Native SGP2 playback backend (DONE for playback/unique features; parity gaps documented below, 2026-12-24):**
  - Added `native/sxg_sgp2_engine.hpp/.cpp` (`sxg::Sgp2Engine`), a dedicated
    portable SGP2 backend independent of `NativeEngine`.
  - Implemented: bank/program lookup, zone entry selection (including
    fallback layer resolution), sample PCM framing, PCM-autocorrelation pitch
    calibration (natural fundamental from sample PCM; rate is concert pitch for
    the played key, no global 24 kHz factor or root-byte-only pitch),
    integer-cycle loop trimming from the anchor to sample end for melodic
    parts, one-shot drum handling (channel 9 default bank MSB 127), configurable
    polyphony defaulting to 32, voice stealing, sustain pedal, pitch bend,
    bank/program changes, CC7/CC10/CC11/CC74, all-notes/sound-off, and
    GM/GM2/GS/XG reset SysEx; CC94 is ignored (no variation effect).
  - Wired into `sxg_native_tool` via `sgp2-render` and `native-render`
    auto-detection, into `PluginInstance` (CLAP/VST2 shared core, with an owned
    decoded-wave buffer because `Sgp2Engine` keeps a non-owning pointer), and
    into `sxg_native_play` (SGP2 metadata/wave pair selected via `--meta` and
    `--wave`, default SGP2 polyphony 32, native fast-MIDI disabled for SGP2);
    `decode_wave_auto` detects plain, encrypted, or runtime-XOR SGP2 waves.
  - RE findings recorded: sample mode 3 is 16-bit mono reader `sub_10034ED0`
    (2 bytes/frame, reader XOR 0x5A); element state (5680 bytes) has sample
    descriptor +232, pitch offset +268, filter cutoff/resonance +316/+318,
    envelope state fields +464..+484; corrected parameter-tree navigation
    (`sub_1002C320/380/3F0`) maps sub[1..4] to +468..+474 (0x80 -> 126) and
    sub[7..10] to +478..+484, deep[4..6] to +356..+360.
  - Verified: `sxg_sgp2_tests` 163 assertions/5 test cases pass after latest
    engine edits; SGP2 `sxg_native_tool sgp2-render` and `sxg_native_play
    --offline --meta ... --wave ...` both render real SGP2 SMFs to non-zero
    stereo WAV; `sxg_vst_play` restored from probe and rebuilt. Native vs
    reference pitch peaks: program 0 C4/A4/C5 ~261/442/523 Hz vs
    261/440/522 Hz; bank 121 LSB 1 program 84 ~262/522/784 vs
    262/522/784 Hz.
  - **Amplitude EG + velocity + resampling (DONE, 2026-12-24):**
    - Corrected `param_sub_block`/`param_deep_block` to match
      `sub_1002C380/3F0`; the previous implementation returned the shared base
      sub block for every parameter.
    - Ported the SGP2 amplitude EG state machine (`sub_100307F0`/
      `10030980`/`100310A0`/`10031160`): initial/attack/decay/sustain levels
      and attack/decay/release rates come from sub block bytes
      `[1..5],[7..10]`; rate tables `kSgp2AttackRate`/`DecayRate`/
      `ReleaseRate` were extracted from the reference runtime
      (`native/sxg_sgp2_eg_tables.hpp`). Release switches to state 8 and ramps
      Q12 attenuation to `0x100000`; 64-sample ticks match the reference
      cadence. Verified against reference RMS envelopes: piano held-note decay
      ratio is constant (~0.66 before level tuning) across 0.1-0.5s, and voice
      415/84 sustained levels match reference decay shapes.
    - Replaced `velocity^1.5` with a linear-dB response (~0.20 dB/step), which
      keeps reference/native RMS ratios stable across velocity 64/100/127
      (piano 1.51/1.51/1.40; voice 415 2.05/1.92 — remaining offset is the
      unported setup-context gain).
    - Fixed short-loop handling: loops >=16 frames with <1 fundamental period
      now loop the raw post-anchor region instead of becoming one-shot, and
      added 4-point Catmull-Rom interpolation for closer HF retention.
    - Added a lightweight stereo feedback-delay reverb (default send 40) so
      release tails exist; after 0.6s the piano/84/415 wet tails track the
      reference tail range (native ~77/53/39 vs reference ~80/75/82 RMS at
      0.6-0.7s).
  - Verified after these edits: `sxg_sgp2_tests` 163 assertions/5 cases pass;
    SGP2 `sxg_native_tool sgp2-render` and `sxg_native_play --offline` render
    non-zero WAVs; reference `sxg_vst_play` restored clean.
  - **Reset semantics + frontend ownership (DONE, 2026-12-24):** verified
    reference GM/XG reset => channel-10 drum bank MSB 127 (peak 12633), while
    GM2/GS reset => bank MSB 120 (peak 9601; matches explicit bank 120/0/0).
    `Sgp2Engine::sysex`, `sxg_native_tool`, `sxg_native_play`, and
    `PluginInstance` now propagate the 120/127 channel-10 bank accordingly.
    Also fixed a lifetime regression in `sxg_native_play` introduced by the
    backend facade: native `Metadata`, decoded wave, `ParamTables`, and
    `StaticTables` were local to the branch and destroyed before playback,
    causing silence on S-YXG50 and SXG-Create-NF; they are now kept alive for
    playback. Verified S-YXG50 default (peak 4320/RMS 1162.9) and
    SXGMU1KX.TBL+UPCM (peak 5358/RMS 1631.3) renders are non-silent.
  - **Pitch/level/pan/RPN/canonical bank update (DONE, 2026-12-24):**
    - Replaced PCM-autocorrelation pitch with the reference setup pitch model:
      `element+268` = `100*(key-root) + 100*signed7(byte1) +
      (25*signed7(byte2))/32` for melodic parts; drum parts use only the
      sample coarse/fine offset (reference probes: snare D2/E2 -352/-498c,
      hi-hats -352c). Playback ratio `2^(cents/1200)` scaled by output rate;
      loops use the stored post-anchor region and `byte6 bit7` selects
      one-shot. Fixed the low-pitched SGP2 drumkit bug; drum spectral
      centroids now match reference within ~2%.
    - Ported the normal setup level/pan module (`sub_1000C110/C290/C310/C350`,
      `sub_10014580`) using metadata section-5 curves and the pan attenuation
      table at VA `0x100651F8`; per-layer dry gain uses `sub_10037130`
      (`level_to_gain((level+8+pan)<<12)`) with a calibrated global output
      scale. Reference dry RMS matches within ~0-7% for piano/84/415 at
      velocities 64/100/127; hi-hat L/R attenuation ratios match exactly
      (0.308/0.344/0.321). `key60` level is exact; extreme-key part curve
      (`sub_10019CB0`) is approximated by its key-60 offset (11).
    - Added RPN 0/0 pitch-bend sensitivity, RPN 0/1 fine tuning, and RPN 0/2
      coarse tuning (CC101/100 selection, CC6/38 data entry, CC96/97
      increment/decrement). Default clamps match the reference: RPN 0/0
      0..24 semitones, RPN 0/2 -24..+24, RPN 0/1 -100..+100 cents; opt-in
      `allow_extended_pitch_bend` raises RPN 0/0 to 0..127 and RPN 0/2 to
      -64..+63. Verified +12 bend -> C5 (523 Hz) and RPN 0/2 MSB 76 -> 523 Hz
      and MSB 100 -> 1045 Hz (reference + native default) in both engines.
      The config flag is wired into `Sgp2Engine` from `sxg_native_play`,
      `PluginInstance`, and `sxg_native_tool`.
    - Added canonical `bank::WaveBank` (`native/sxg_wave_bank.*`) shared by
      S-YXG50/SXG-Create-NF and SGP2 loaders: plain signed PCM, canonical
      `SampleRegion` descriptors, and the stage-1 view for NativeEngine;
      `Sgp2Engine`, `NativeEngine`, `PluginInstance`, `sxg_native_play`, and
      `sxg_native_tool` all load through it. Fixed a stale `bank_map` pointer
      in copied `sgp2::Metadata` (lookup now uses the owned section buffer).
    - All SGP2 sample records are 16-bit mono mode3; no interleaved stereo
      flag exists. Observed stereo imaging comes from layered zone entries
      with per-layer pan attenuation (e.g., voice 84's two layers 23/25 and
      35/19), now reproduced by the engine.
    - `sxg_sgp2_tests`: 176 assertions / 7 cases pass (added canonical-bank
      and RPN bend-range cases).
  - **Filter cutoff port (DONE, 2026-12-24):** ported the normal low-pass
    cutoff setup (`sub_10011530`/`sub_10011A90`/`sub_10011AE0`/`sub_10011B20`)
    from deep block +44 (20-byte stage descriptors; bytes2/3 base cutoff,
    bytes10/11 and 12/13 key/velocity section-5 curves, byte18 scale nibbles).
    Predicted element+316 cutoffs match reference dumps within 1 Hz
    (piano 18276, 84a 12881, 84b 13350, 415a 16003, 415b 14500 Hz). The engine
    now applies a fixed-Q Butterworth biquad low-pass with CC74 brightness
    scaling; reference dry RMS stays within ~0-6% after this change.
  - **Descriptor filter, envelope timing, LFO and pitch EG update (DONE,
    2026-12-24):**
    - Replaced the fixed-Q biquad with the reference Chamberlin SVF
      (`sub_10033040`/`sub_10033200`), including the reference fixed-point
      coefficient conversion, `word_10093198` cutoff cap, state output
      semantics, and descriptor/CC71-derived damping. CC74 is a linear
      +-4800 cutoff offset centered at 64 (127 uses the +4800 endpoint); CC71
      applies the `sub_10012180` resonance curve (negative offset subtracts,
      positive offset imposes a 16+offset floor). Reference band-energy checks
      for piano/84 at CC74 0/64/127 and CC71 0/64/127 now track the reference
      (previously CC74 over-attenuated and CC71 had no effect).
    - Ported filter EG common-header setup (deep+4/5/6 rates, +10 initial and
      +12/+14/+16 hold targets, +24 velocity curve, +33 scale), filter EG
      state machine, and standard zero release rate/target (+362/+372); fixed
      the amplitude EG off-by-one target mapping and added the reference
      linear-gain slope/intercept attack/release behavior and state timing.
    - Ported LFO leaf descriptor setup, `sub_10035aa0` phase increment, phase/
      period tables, waveform types 5/6, pitch/amp/filter output scaling, and
      CC76/77/78 vibrato rate/depth/delay (`kSgp2VibratoRatePeriod`,
      `kSgp2VibratoDelay`). Removed a leftover per-sample LFO accumulator that
      corrupted the new 20-bit phase accumulator. Reference vibrato sweeps and
      CC78 delay onsets match (e.g. CC77 96/127 span 247-276 / 235-291 Hz;
      CC78 80/88/96/104 onset 0.28/0.44/0.68/1.10 s).
    - Ported pitch EG setup and runtime (`sub_10015290`/`10034310..10034560`/
      `100349b0`/`10034b00..10034d30`) from the base block: target levels,
      rate offsets, delay, key/velocity scaling, shared filter-rate table
      (`kSgp2FilterRate`), immediate transition for zero delay, and gate-gated
      segment transitions. Reference pitch_a/pitch_d onset traces and the
      voice element+268..298 probe values now match.
    - Added `native/sxg_sgp2_filter_tables.hpp`,
      `native/sxg_sgp2_lfo_tables.hpp`, and
      `native/sxg_sgp2_pitch_tables.hpp` with the extracted reference tables.
    - Verified `sxg_sgp2_tests` (181 assertions/7 cases) and `sxg_tests`
      (11 assertions/1 case) pass; reference `sxg_vst_play` restored and
      rebuilt clean. Remaining minor gaps: LFO wave type 8 uses the triangle
      fallback (only two drum/SFX-layer descriptors in the shipped bank),
      pitch EG alternate setup mode (`sub_10015c40`) and part curve12
      (`sub_10012120`) are not separately wired, and sample-independent
      waveform correlation still reflects the pre-existing polarity/curve
      approximations.
  - **Chorus effect parity (DONE, 2026-12-25):**
    - Ported the reference SGP2.OLD SIMD chorus chain (`0x10094CB0`, entry 24
      `sub_100468C0`) into `Sgp2Engine`: 64-sample block processing, dry
      polarity inversion, CC93 send routing through `kSgp2SendAttenuation`
      (`byte_100697D0[byte_10063460[cc]]` in
      `native/sxg_sgp2_effect_tables.hpp`), send-trim ramp (0 -> -3.21875,
      step -5/64 every 512 frames), stereo pre-filter `sub_100467B0`,
      modulated 32768-sample single-ring delay with 4-sample LFO hold
      (p58 0x420/0x4f0/0x500/0x600/0x690), activity gate, and smoothed return
      mix `sub_100478A0` (p58 0x0e0/0x170 = 0.177734375). Chorus cross-send
      p58 0x120/0x130 is zero for the default connection.
    - Reference raw mix-buffer probe validated the kernel, pre-filter, gate,
      send ramp, and return mix exactly: program 0 and program 84 post blocks
      match within <4e-4 (float), including left-only combined ring writes.
      Reference CC93=0/32/64/96/127 WAV probes show matching stereo side
      energy; CC93=127 wet-difference RMS for program 0 is 506.9 vs 508.6
      reference (-0.3%) and side RMS 374.6 vs 378.4 (-1.1%); spectral cosine
      0.981. Program 84 early windows (0-0.3s) mid/side wet energy is within
      ~0-8%, while post-release tail differences remain tied to the existing
      amplitude-envelope release approximation.
    - `sxg_sgp2_tests` 181 assertions/7 cases and `sxg_tests` 11 assertions/
      1 case pass after the change.
  - **Reverb effect parity (DONE, 2026-12-25):**
    - Replaced the compact Freeverb-style approximation with the reference
      SGP2.OLD type-1 reverb (`sub_10046F40` SIMD / `sub_1003A560` scalar
      network and `sub_10047750` return mix): CC91 mono send via the send
      attenuation table, pre-filter, 131072-sample delay network with the
      SIMD renderer's four-sample-aligned delay lengths and four-lane state
      recurrences, send trim ramp 0 -> -2.0 every 512 frames, activity gate
      (2048-block quiet limit), and smoothed return mix. Implementation uses
      portable 4-lane arrays, no x86 intrinsics.
    - Reference raw-buffer validation of the lane-exact model matches program
      0 CC91=127 post blocks within <1e-4 float error. Native 1.5 s CC91=0/40/
      127 renders track the reference; CC91=127 wet RMS is 238/476 vs 270/490
      reference per channel (pre-existing dry amplitude/timbre differences
      account for the residual).
    - `sxg_sgp2_tests` 181 assertions/7 cases and `sxg_tests` 11 assertions/
      1 case pass.
  - **Part volume/expression/pan attenuation parity (DONE, 2026-12-25):**
    - CC7/CC11 now use the reference controller attenuation curve
      `level_to_gain((66 + 2*send_atten[value]) << 12) /
      level_to_gain(66 << 12)` (CC7 normalized to default 100, CC11 to 127);
      CC10 offsets the tone setup pan position by `value - 64` before the
      reference pan attenuation table, updating sounding voices as well as new
      voices. Reference raw probes match CC7 ratios (32/64/100/127 =
      0.1042/0.4167/1/1.6667), CC11 ratios (0.0625/0.25/0.6/1), and CC10
      table-pan ratios exactly (e.g. CC10=48 L/R 1.2/0.8; CC10=0 1.4667/0).
    - Combined CC7=64/CC11=64 and live mid-note CC7/CC11/CC10 probes track the
      reference with a constant pre-existing dry scale offset (~0.956x);
      controller step responses match without extra lag.
    - `sxg_sgp2_tests` 181 assertions/7 cases and `sxg_tests` 11 assertions/
      1 case pass.
  - **Drum voice / patch commit parity (DONE, 2026-12-25):**
    - Drum playback is selected from the resolved voice header byte +1
      (`voice.field1`), not channel 9: bank 127/120 kits play without key
      transposition and ignore note-off on any channel, while channel-9
      bank 0 plays melodic. Reference probes match channel 0/9/15 bank-127
      kits (D2 centroid 1207.7 vs native 1207.2 Hz) and channel-9 bank-0
      melodic behavior.
    - Bank select (CC0/CC32) is pending until program change or reset commits
      the bank+program; invalid programs retain the current kit when the
      pending bank maps the current program, otherwise fall back to program 0
      in the pending bank (bank 127/0 PC26 => kit 0). This fixes non-channel-10
      drumkits playing down-transposed and the bank-127 fallback to melodic
      bank 0 program 26. Added `SGP2 drum voices are selected by patch, not
      channel` regression coverage.
    - `sxg_sgp2_tests` 188 assertions/8 cases and `sxg_tests` 11 assertions/
      1 case pass after the change.
  - **Capital-tone fallback parity (DONE, 2026-12-25):**
    - SGP2.OLD VST + S-YXG50 VST/original differential probes fixed the
      fallback model in both engines:
      - Drum banks 118/120/127 ignore LSB and retain the last valid program
        per drum bank (initial 0). 1-based PC27 (MIDI 26) after PC26 (MIDI 25)
        keeps the PC26 kit; a fresh invalid kit keeps program 0. Switching
        drum banks uses the destination bank's saved program, not the previous
        bank's kit.
      - Bank 0/119 unassigned LSB rows use that bank's last resolved LSB;
        missing programs in assigned variation rows fall back to bank LSB 0.
        SGP2 bank 121 falls back to LSB 0. S-YXG50 bank 121 unassigned LSB
        rows keep the last resolved bank-121 LSB, matching original/VST.
      - Unknown MSBs, bank 64 missing programs, and SGP2/drum bank 126 missing
        programs commit silent patches instead of retaining the old voice.
      - SGP2 note_on now uses the committed active patch instead of falling
        back to bank 0/0 and retaining previous voices.
      - NativeEngine drum lookup now uses classic metadata sections 0..3
        (GS/XG/SFX/GM2 program-to-block maps) instead of the nearest-lower
        `kDrumKitBlock`, adds bank 120/126 drum routing, and enables classic
        external drum voices via section 6 (bank 126 SFX kit now matches the
        reference level). Program-change resolution tracks active vs pending
        bank/program state so bank select alone and fallback slots behave like
        the original driver/VST.
    - Differential probe matrix (SGP2.OLD `VST` and S-YXG50 `original`/`VST`):
      all sequence probes selecting fallback voices match reference identity
      by exact same-probe waveform diff (0.0) or committed silence; no
      mismatches. Added `SGP2 capital-tone fallback follows reference rules`
      regression coverage.
    - `sxg_sgp2_tests` 253 assertions/9 cases and `sxg_tests` 11 assertions/
      1 case pass.
  - Reset probing (2026-12-25): after program/controller changes, GM/GM2/GS/XG
    resets restore the reference default state on channel 0 (waveform
    correlation 1.0); channel-9 drum resets select the same GM/XG (127) or
    GM2/GS (120) bank as native (waveform correlation 0.995 after one-block
    event-dispatch alignment).
  - The `sub_10019CB0` part curve, `sub_10015c40` pitch-EG release fields,
    LFO waveform type 8 shared source, `10018970` reset tables, and XG
    Effect1 SysEx parsing/type gating listed here as remaining gaps were
    completed in the 2026-12-25 section above. SGP2 Effect1 reverb/chorus
    DSP kernels, parameter mappings, and return/pan/send routing were
    completed in the 2026-12-26 section above; detailed parity checks use
    `sxg_vst_play --vst ...` as oracle.

## Platform, worker, and device-selection update (2026-12-24)

- **32-bit worker helpers (DONE):** Added `original/sxg_worker_protocol.hpp`
  and `original/sxg_worker_client.*`. 32-bit Windows/Linux builds retain
  standalone in-process `sxg_original_play`/`sxg_vst_play`; 64-bit Windows/Linux
  builds launch `sxg_original_worker`/`sxg_vst_worker`. The worker protocol
  frames events, render blocks, and close over stdin/stdout with binary-clean
  streams. `SYXG50_WORKER`/`SYXG50_WORKER_DIR` and local `worker/`, `driver/`,
  and build-output search paths locate helpers.
- **Native Linux execution, no Wine (DONE):** 32-bit Linux workers are ELF
  processes. `sxg_driver.cpp` maps/relocates the original WDM PE with
  `mmap`, installs kernel shims, and executes dispatch through a GCC naked x86
  thunk; a SIGBUS `ucontext` handler clears the driver CPU probe's leftover
  `EFLAGS.AC`. `sxg_linux_pe.cpp` loads the VST PE DLL via a native PE loader,
  relocations, export lookup, `DllMain`, a `set_thread_area` TEB/FS setup, and
  Win32 shims (UTF-16 wide strings, file/INI/registry/string/heap/TLS shims).
  Windows hardcoded `SXGBIN41.TBL`/`SXGWAVE4.TBL` paths resolve
  case-insensitively to local repo/data files on Linux.
- **Linux 32-bit build path (DONE):** `original/CMakeLists.txt` builds direct
  32-bit players/workers for any 32-bit host (Windows or Linux) and launchers
  for 64-bit. Root CMake includes `original/` on Windows/Linux; nightly CI adds
  `linux-x86` (multilib + `libasound2-dev:i386`) and propagates native ELF
  workers to `linux-x64`.
- **Verification:** Linux 32-bit ELF worker and 64-bit Linux launcher renders
  for `AB_Legacy.MID` (10 s, 44100 Hz, block 512, poly 512) are byte-identical
  to Windows 32-bit original and VST renders; Windows 64-bit launcher worker
  renders are also byte-identical to standalone 32-bit renders. `sxg_native_play
  --audio-device` was verified for valid index selection (`0`), name-substring
  selection, and out-of-range diagnostics (`999`). 32-bit Linux native compile
  fixes were also required (`<array>` in config, avoiding a GCC goto-over-init
  in voice rendering, and PIC for the CLAP/native-core link).
- **Audio device selection (DONE):** `AudioDeviceInfo.id` plus
  `create_audio_output(..., device_index)` select the filtered display index
  on WinMM (raw device id), CoreAudio (AudioQueue current-device UID), and ALSA
  (reference skip rules, default-first ordering, selectable PCM names including
  `pulse`/`jack`). `sxg_native_play` exposes `--audio-device N|NAME`.

## Effect-engine parity update (2026-12-24)

- **Effect driver port (DONE for the tested corpus):** `native/sxg_effect_driver.*`
  and `native/sxg_effect_sync.*` now port the original driver's effect
  coefficient memory/builders and connection-mode-1 routing targets. Reverb
  builders `sub_19723`/`sub_19A39`, chorus builders `sub_1A2FD`/`sub_1A59A`,
  and the variation builders used by the nominated/AWM files are wired into
  `NativeEngine`; XG Effect1/2/3 type/parameter/return/pan/send edits update
  the same coefficient state as the original driver. Routing now uses the
  driver's pan/attenuation/gain tables (`0x50108`/`0x4FA60`/`0x50008`) rather
  than the previous immediate `e1fd` approximations.
- **Nominated-file validation (30 s, VST reference):** F-Zero (`amp sim`)
  final native/VST RMS `0.949`, env `0.955`, spec `0.996` (was `1.021/0.952/0.994`);
  Mario (`flanger`) `0.926/0.979/0.994` (was `1.119/0.967/0.995`);
  sd3-dreambeyondabird (`amp sim`) `0.831/0.904/0.995` (was `0.912/0.939/0.993`);
  Xgroove `0.758/0.920/0.951` (was `0.772/0.914/0.928`);
  AB Legacy `0.870/0.838/0.983` (was `0.827/0.836/0.982`). Full tables,
  original-vs-VST discrepancies, and residual notes are in
  [`09-effect-parity-validation.md`](09-effect-parity-validation.md).
- **AWM corpus validation (33 unique files, 30 s):** native/VST median RMS
  `0.929`, envelope `0.981`, spectral `0.997`; native/original median RMS
  `0.990`, envelope `0.966`, spectral `0.996`; original/VST median RMS `0.950`,
  envelope `0.963`, spectral `0.998`. Outliers: `ELECTRIC` envelope
  `0.747/0.781` (native/VST vs original/VST), `CAFEJUNG` `0.889/0.873`,
  `EPIC_6&` `0.915/0.956`; original/VST spectral discrepancies are largest in
  `MOZART` (`0.687`) and `STRAUSS` (`0.927`) while native/VST is `0.999`.
- **Known gaps:** the driver's startup coefficient-smoothing ramp (~0.6–1.0 s)
  is not implemented; some variation types outside the tested corpus still
  have stub builders; the secondary `sub_28320`/`sub_211F9` coefficient
  bookkeeping path is not ported; AB Legacy retains a stereo/kernel residual.
- **CLI/portability:** all three player CLIs now support `--list-devices`
  (non-null stereo audio outputs plus MIDI inputs); input MIDI `--list-midi`
  remains. Nightly CI now builds/tests Linux x86_64 (ALSA) and Intel macOS
  (CoreAudio/CoreMIDI) alongside Windows.

## Native engine implementation audit (2026-12-23)

This is the current audited status of the portable `native/` engine against
`db50xge-ownersmanual.pdf` (DB50XG owner's manual) and the Yamaha XG/GS SysEx
formats handled by the driver. It supersedes the older feature checklists and
outstanding-gap lists later in this file; those are retained only as historical
notes. Status key: **DONE** = implemented and wired in `NativeEngine` (or the
native wrappers) for the stated scope; **PARTIAL** = stored/implemented only
for part of the manual/sysex behavior or verified with a known residual delta;
**MISSING** = no native implementation; **PORTED** = kernel/data ported but not
fully wired into normal playback.

### Channel messages, controllers, RPN/NRPN

| Feature | Status | Native implementation / gap |
|---|---|---|
| Key On / Off, velocity, note limits, velocity limits | DONE | `NativeEngine::note_on/note_off`, per-element note/velocity ranges, per-part note/velocity limits, velocity curves/attenuation. Drum one-shot rule below. |
| CC0/32 Bank Select MSB/LSB | DONE | Stored and applied at note-on; GM disables Bank Select; GM2 reset keeps Bank Select enabled (probe-verified); XG bank127 and GS metadata section-7 bank MSB/tone-map rows work (GS bank LSB is ignored by the reference GS lookup). |
| CC1 Modulation | DONE | Per-voice LFO uses the driver element LFO fields and full MW/CAT/PAT/AC/bend PMOD matrix (`byte_4F6A8`/`byte_4F728`), part vibrato rate (`byte_4F828[rate+14]`) and delay (`byte_4DF90`); probe frequency and onset match original/VST. |
| CC5 Portamento Time / CC65 Portamento / CC84 Portamento Control | DONE | `PartState` + `note_on` start-pitch portamento; source key from portamento control when set, otherwise the previous real Note On retained across Note Off. Portamento pitch update now runs after the EG-tick voice refresh (so it is not overwritten) and uses the driver `word_4F318` time table (VA 0x4F318) on the 128-frame update schedule. Verified XG/GS CC5=64 and CC5=100 glide timing against original; CC5=0/CC65=0 defaults remain off. |
| CC6/38 Data Entry MSB/LSB | DONE | 14-bit entry; resolves only the active complete RPN or NRPN selector. Receiving any RPN byte clears NRPN (-1) and receiving any NRPN byte clears RPN; both nibbles must be populated before CC6/38 applies, preventing stale RPN 0/0 from consuming later NRPN data entry. |
| CC7 Volume / CC11 Expression | DONE | Part gain recalculated for sounding voices. |
| CC10 Pan | DONE | Part pan + element/drum pan tables; sounding voices refreshed. |
| CC64 Hold1 / CC66 Sostenuto | DONE | Note-off defers release; pedal-up releases pending voices; supported by `all_notes_off`. |
| CC67 Soft Pedal | DONE | Stored; ported `sub_35F74` filter-velocity soft-pedal semantics (velocity-32 shifted curve with minimum 1); no separate gain path exists in the original driver. |
| CC71 Resonance / CC74 Brightness | DONE | Active melodic filter recomputed; drum voices now recompute cutoff and filter type from descriptor[12] + CC74/CC71 using the driver `sub_16DE4` cutoff/type clamping (`word+106`, cutoff cap 2048/1920 rule). Verified against original drum voice dumps and audio probes. |
| CC72 Release / CC73 Attack / CC75 Decay | DONE | Part times stored; envelope/EG rates and active drum decay refreshed. NRPN 01 64 active-drum delayed-rate update added. Residual timing/spectral parity noted below. |
| CC76/77/78 Vibrato Rate/Depth/Delay | DONE | Rate clamps element LFO speed through `byte_4F828[rate+14]` (`sub_375ED`), depth maps through `byte_4E110` and the controller PMOD/FMOD/AMOD matrices, and delay gates part base pitch LFO through `byte_4DF90` (`sub_32A77`); probes match original/VST frequency and onset. |
| CC91 Reverb / CC93 Chorus / CC94 Variation Send | DONE | Voice sends, effect routing, 33.075 kHz internal effect clock, and driver-table connection-mode-1 returns/sends are wired; all page-39 reverb/chorus/variation builders are ported. Residuals: startup smoothing ramp, secondary coefficient bookkeeping, and `527.mid` dry-level delta noted in `09-effect-parity-validation.md`. |
| CC96/97 Increment/Decrement | DONE | RPN/NRPN data entry increment/decrement. |
| CC98/99 NRPN LSB/MSB | DONE | Latching NRPN state and part/drum NRPN dispatch; receiving either byte clears the RPN selector so CC6/38 cannot apply a stale RPN. |
| CC100/101 RPN LSB/MSB | DONE | Pitch bend range, fine tune, coarse tune, and null selection; receiving either byte clears the NRPN selector. Both RPN nibbles must be populated before CC6/38 applies. |
| CC120 All Sounds Off | DONE | Immediately deactivates voices without changing controller state, including one-shot percussion. |
| CC121 Reset All Controllers | DONE | Resets modulation, expression, pedals, pitch bend, pressure, portamento control; retains RPN/NRPN values as manual specifies. |
| CC123 All Notes Off | DONE | Defers release under Hold1/Sostenuto; drum voices with receive-Note-Off descriptor byte 9 clear are preserved unless XG Drum Setup Rcv Note Off=1 forces release, matching Note Off. |
| CC124/125 Omni Off/On | IGNORED (parity) | Original-driver probes with Omni On/Off before notes show no routing/output difference beyond All Notes Off; native performs the All Notes Off channel-mode action without adding an unsupported Omni receive state. |
| CC126/127 Mono/Poly | DONE | `mono_poly` stored; Mono releases the part's active notes before each new note-on and Poly restores normal allocation; verified with mono note-steal probe. Exact original legato priority variants remain approximate. |
| Program Change | PARTIAL | Player/engine program change, GM/SysEx receive restrictions and drum-set reset work; full XG/GS bank+tone-map interaction is incomplete. |
| Pitch Bend | DONE | 14-bit bend with part pitch-bend range and active voice refresh. |
| Channel Aftertouch | DONE | Stored; applies CAT pitch/filter/amp controls from multipart parameters. |
| Polyphonic Aftertouch | DONE | Stored per note; applies PAT pitch/filter/amp controls; receive switch checked. |
| Active Sensing (`FE`) | DONE | 300 ms receive timeout performs all-notes-off. |

### RPN/NRPN parameter map

| Parameter | Status | Notes |
|---|---|---|
| RPN `00 00` Pitch Bend Sensitivity | DONE | default 2, clamped 0–24 semitones unless `allow_extended_pitch_bend=true` (up to 127); reset by XG/GM/GM2/GS resets. |
| RPN `00 01` Fine Tuning / `00 02` Coarse Tuning | DONE | 14-bit fine tune and MIDI coarse tune applied to pitch; coarse tune is clamped -24..+24 unless `allow_extended_pitch_bend=true` (-64..+63). |
| RPN `7F 7F` Null | DONE | Selects no registered parameter. |
| NRPN `01 08/09/0A` Vibrato Rate/Depth/Delay | PARTIAL | Rate/depth applied; delay stored only. |
| NRPN `01 20/21` Filter Cutoff/Resonance | DONE | Mapped to part brightness/resonance and active filters. |
| NRPN `01 63/64/66` EG Attack/Decay/Release | DONE | Part times updated; NRPN 01 64 also updates active drum envelopes. |
| Drum NRPN `14..1F` (drum setup pitch/level/pan/sends/filter/EG) | DONE | `drum_setup_` overrides; active/new-note application as tested. Cutoff/resonance now follow the driver `sub_35B96`/`sub_35BCE`/`sub_35C0A` indexing into `word_50B98`; send fields 5/6/7 are per-note scaling factors applied to part sends (`sub_36F41`), not direct send levels. |
| XG NRPN `01 64` decay parity | PARTIAL | State/rate updates work and original player drain was fixed; residual spectral delta remains in `nrpndecay.mid` comparison (see verification). |

### System Exclusive

| Message / address | Status | Notes |
|---|---|---|
| Universal Real Time Master Volume `F0 7F 7F 04 01 ss tt F7` | DONE | Master volume applied. |
| GM Mode On (`7E 7F 09 01`) / GM2 reset (`09 02/03`) | DONE | GM reset disables Bank Select; GM2 reset keeps Bank Select enabled (original/VST probe-verified; native matches). Reset dispatch, bank-select gating, and drum-bank defaults match reference. |
| XG Native Parameter Change `43 1n 4C addr data` | DONE | Address dispatch for System, Effect1, Multi Part, Drum Setup below. Legacy `0x49`/`0x48` forms are classified as bulk dump/parameter but not fully implemented. |
| XG System `00 00 00/04/06/7D/7E/7F` | DONE | Master tune (nibble-packed), master volume, transpose, drum setup reset, XG System On, All Parameter Reset. |
| XG Effect1 `02 01 xx` | DONE | All page-39 reverb/chorus/variation type MSB/LSB combinations map to internal driver IDs; reverb `sub_19723`/`sub_19A39`, chorus `sub_1A2FD`/`sub_1A59A`, and all variation builders (including replaced stubs) are wired with driver clamp tables and routing targets. Parameter maps cover the manual tables; residual startup smoothing and secondary bookkeeping are documented in `09-effect-parity-validation.md`. |
| XG Multi EQ `02 40 00..14` | IGNORED (parity) | Original S-YXG50 WDM driver ignores MULTI EQ writes; probe with EQ type/gains was bit-identical to no-EQ. Native intentionally ignores this optional block to match the driver. |
| XG Multi Part `08 nn xx` | DONE | All address fields implemented: element reserve, bank/program, receive-channel routing, mono/poly, key assign, part mode, note shift, detune, volume, velocity-sense depth/offset, pan, note/velocity limits, dry-level storage (reference ignores its audio effect), sends, vibrato rate/depth/delay, brightness/resonance, attack/decay/release, bend pitch control, scale tuning, portamento, receive switches, pitch EG, velocity limits, and full MW/Bend/CAT/PAT/AC1/AC2 direct + LFO PMOD/FMOD/AMOD matrices with AC controller assignment. Verified against original/VST probes for pitch, filter cutoff-word scale, amplitude curve, LFO rate/depth/delay, and element pitch-LFO base. |
| XG Multi Part bulk dump | DONE | `08 nn xx` contiguous 0x70-byte records feed the same multipart handler as individual parameter writes; all fields above are implemented. |
| XG Drum Setup `30/31 rr xx` | DONE | Pitch coarse/fine, level, alt group, pan, sends, key assign storage, Rcv Note On/Off, filter cutoff/resonance, attack/decay/decay2; applied in `note_on` for drum voices. |
| XG bulk dump `4C` (System/Effect1/Multi Part/Drum Setup) | PARTIAL | System/Effect1/Multi Part generic bulk paths implemented; QS300 user-voice (`4B`) payloads are now classified as bulk dumps and retained via `qs300_bulk()`; TG300-specific data is not stored. |
| XG Master Tuning `43 1n 27 30 ...` | PARTIAL | Classified and last two data bytes applied as 14-bit master tuning; full format checksum/device handling not audited. |
| GS Reset `41 10 42 12 40 00 7F 00 41` / legacy `00 00 7F 00 01` | DONE | Switches to GS/TG300B voice path and resets part/effect state. ASKM1388-style `00 00 7F 00` is treated identically to standard `40 00 7F 00` (probe-verified bit-identical to original). In GS mode bank 127 no longer forces percussion; rhythm parts require GS `40 1P 15` (part10 ID0 default Map1). Effect state resets to driver reverb type 2 with the captured GS reset parameter table and driver chorus type 1. |
| GS Drum Setup `41 01..08 rr`, `41 11..18 rr` | PARTIAL | Map 1/Map 2 level, assign group, pan, reverb/chorus sends, Rcv Note Off/On applied per GS part mode 1/2. Play Note Number is accepted but not applied as pitch: original probes with values 36/60/65 produced identical voice pitch fields, and applying it made MIRROR toms far too wide. |
| GS Effect1 macro parameters `40 01 30..3F` | DONE | Reverb macro/character map to driver reverb types `{3,4,5,1,2,8,0,0}` with captured 16-word parameter tables; pre-LPF/time map driver reverb params 4/0 via captured tables; return/chorus return/send-to-reverb map effect-3 shadows; chorus macro maps driver chorus params, feedback = `64+v/2`, delay = `v`, rate = `min(127,v*8/3)`, depth = `min(127,v*4/3)`. `0x35` and `0x39` are ignored to match the original driver. Audio probes match RMS within ~0.5% and spectral cosine `1.000`. |
| GS Part parameters `40 1n/2n xx` | DONE | Tone/program, Rx channel storage, assign mode, rhythm part mode, note shift, volume, velocity sense depth/offset application, pan, note limits, chorus/reverb send, scale tuning, bend pitch control, receive switches 03..12 mapped to the shared XG receive-byte table, mono/poly 13, CC1/CC2 numbers 1F/20, tone-modify 1..8 30..37, and GS master key shift are implemented. GS system master panorama is ignored by the original driver (probe-verified) and intentionally not applied. GS tone-map/drum-map lookup uses the metadata GS bank/index sections; GS reset now applies part-10 Single/Map1 defaults and Chorus Macro 2. |
| TG300B-specific parameters | DONE | `F0 43 71 7E 09 01 F7` is classified as `tg300b-on` and dispatches the GS-compatible mode/tone-map reset; verified with `sysex-info`. TG300B uses the shared GS parameter and metadata tone-map path. |
| QS300 User Normal Voice Bulk Dump (`4B`) | DONE | Both 4B bulk/parameter forms are classified and raw payload/address retained (`qs300_bulk()`/`qs300_bulk_address()`); verified with `sysex-info`. QS300 user voices are retained as driver payload rather than converted to S-YXG50 XG prevoices (the QS300 wave set is not part of this ROM). |
| Active Sensing timeout | DONE | Handled in `render_block`. |
| Unknown SysEx | DONE (ignored) | Dropped without altering state. |

### Effects

| Feature | Status | Notes |
|---|---|---|
| Reverb kernel `sub_216F4` | DONE | Ported and wired; default state and type presets 1–19 loaded from `sxg_effect_presets.cpp`. |
| Reverb type/return/pan/send/SysEx params | DONE (XG/GS) | XG reverb types 1–18 builders are ported from `sub_19723`/`sub_19A39` and synced into the driver reverb kernel; GS macro/character select driver reverb types and captured parameter tables; return/pan taps use the driver table formulas. |
| Chorus kernels `sub_21AF4`/`sub_21E4C` | DONE | Both ported and selected by type/macro; presets 1–20 loaded. |
| Chorus parameters/return/pan/send-to-reverb | DONE (XG/GS) | Chorus types 1–8/15 builders are ported from `sub_1A2FD`/`sub_1A59A` and synced; GS macro/feedback/delay/rate/depth map driver chorus parameters; return/pan and send-to-reverb routing use the driver targets. |
| Variation simple families `01..0B`, `14..16`, `41..4E` plus fallback `12`/`1A..4E` | DONE (page-39) | All page-39 variation types map to driver internal families and kernels; unknown nonzero types map to THRU; parameter clamps use driver tables. Residual startup smoothing/secondary bookkeeping documented in `09-effect-parity-validation.md`. |
| Variation kernels `0C/0D`, `0E..11`, `13`, `17`, `18`, `19` | DONE (page-39) | All 14 builder stubs replaced by driver builders/helpers; 43 type/parameter differential cases had 0 coefficient mismatches; `sxg_effect_tests` covers mappings/clamps. |
| Variation connection/part routing | DONE | Insertion connection 0 uses `sub_38A61` setup and `sub_3878F`/`sub_38E0F` runtime routing smoothing; system connection 1 uses `sub_38882` target smoothing; part 127 is treated as no insertion; connection values other than 0/1 follow system routing; runtime CC/master/part changes update routing and active voice sends. |
| Variation control depths (MW/Bend/CAT/AC1/AC2) | DONE (with tracked phaser mode-2 timing residual) | `sub_38FA0` parameter selection and smoothing match the driver; literal pitch-bend depth arithmetic is preserved; applied through the driver parameter/rebuilt effect path for all page-39 variation families. |
| Non-DB50XG/extra `efctparamdeflt.pdf` insertion-block types | OUT OF SCOPE | Not present in original S-YXG50 page-39 driver tables; intentionally unsupported by this reconstruction. |
| Effect bypass masks/returns/pan | DONE | Dynamic slice masks, return levels, pans, sends, and effect-to-effect routing are generated in `update_effect_config`. |

### Voice, drum, polyphony, and controller behavior

| Feature | Status | Notes |
|---|---|---|
| 16 parts and part state | PARTIAL | All 16 parts exist; most common controllers/sends/levels/pans/banks are applied. Gaps listed under Multi Part. |
| Normal prevoices and drum kits | PARTIAL | Dynamic prevoice/element/sample and drum-set lookup implemented; not exhaustively validated over all 676 voices/21 kits. |
| One/two-element voices | DONE | `note_on` selects up to two matching elements and spawns a voice per element. |
| Element reserve / part priority / stealing | DONE | 512-voice pool with 513-entry FIFO free ring and inactive LIFO stack; 32..512 polyphony clamp; driver `byte_516F0` default reserves melodic 2 / drum channel 0 (XG spec default part10=0/other=2); XG `08 nn 00` spec range 0..32 with observed driver parser clamp 0..64 (mirrored), GS Partial Reserve `40 01 10..1F` clamp 0..64, both total ≤512; exact reserves (no min-2 floor); batch whole-note chain allocation/stealing; `sub_3940A`/`sub_39274`/`sub_39340` released preference, over-reserve threshold, and min-note avoidance; dynamic `voice+114` priority refresh; `sxg_engine_alloc_tests` covers clamps/reserves/slot order/shrink drain. |
| Velocity depth/offset | DONE | Applied to incoming note velocity before element range selection/voice gain; verified velocity-sense probes against original (depth 0/64/127 and offset 0/64/127). |
| Note/velocity limits and element key/velocity ranges | DONE | Enforced in `note_on`. |
| Pitch keytracking (element 15/16) | DONE | Element byte 15 selects {100,50,20,10,5,0}% key scaling around byte 16 center; verified against original for SFX programs (e.g. PC 122/123, 118/119, 125/126/127). |
| Multi-part part mode / drum-channel map | PARTIAL | XG Bank MSB 127 and GS section-0 drum map work; GS/XG drum reset/mode interactions partly tested. |
| Mono/poly, key assign, assign mode | DONE | CC126/127 mono/poly and XG/GS same-key rules implemented; original/VST probes verify GS Assign Mode 0 releases prior same-key voices while modes 1/2/3 layer identically (native matches). |
| Receive channel routing (`rcv_channel`) | DONE | Public MIDI note/CC/bend/aftertouch/reset/program paths broadcast to every part whose Rx Channel matches the MIDI channel; verified two GS parts on the same Rx channel both render, with native/original RMS ratios 0.977 for single-part and broadcast probes. |
| Detune | DONE | Stored from multipart SysEx and included in voice pitch offset in cents. |
| Dry level | REFERENCE ONLY | Stored from multipart SysEx; original-driver probe showed no response to the tested dry-level write, so native intentionally matches original rather than forcing dry attenuation. |
| Portamento | DONE | On/off/time/control and start-pitch glide implemented with driver `word_4F318` rate table; XG/GS CC5=64 and 100 glide curves verified against original. |
| Filter EG / Pitch EG work-item machines | DONE | 432/448-frame tick schedule, live cutoff/pitch writes and release/attack/decay stages implemented; Puyo/Alundra comparisons improved substantially. |
| AWM amplitude envelope / delayed decay | PARTIAL | Delayed stage-1 decay from element 71/74 and CC75; drum delayed decay from descriptor 15/CC75. NRPN active decay updates delayed rate for drums. Residual timing/spectral deltas remain. |
| Element LFO (amp/filter/speed/delay) | DONE | Element bytes 5/7/11/12 plus part vibrato rate/depth/delay (`sub_375ED`/`sub_32A77`) initialize LFO tables, amp/filter/pitch depths (`field92`/96/100, 348/352/344), speed (`field300`) and wave tables; controller PMOD/FMOD/AMOD matrices refresh live voices. Probe rates/delays match original/VST. |
| Voice auto-spare at near-silence | DONE | After rendering, active voices in stage <2 with `0x05FF0000 < field64 < stage target` are stolen into the spare/work list via `sub_16D60`-equivalent `steal_voice`, freeing the active slot immediately. Fixes sustain-target voice accumulation and random note stealing in long playback (`ST-Icarus_theme--enhanced.mid`: peak active 191, zero steals). |
| Drum special attack modes | DONE | Descriptor byte 13 values above 94 are no longer clamped to 94; the `sub_3C52C` wrapped special attack mode uses stage-0 target 0, stage-1 silent target `0x07F80000`, stage-0 rate from the wrapped attack index (`table47cc0[attack & 0x7F]`), and stage-1 rate from descriptor byte 15. Fixes the looping body on XG drum notes G#1/B1/C2 (notes 20/23/24), whose dry envelope now ends in ~10–20 ms like original. |
| Drum note-off / one-shot rule | DONE | Driver `sub_3A883` copies descriptor byte 9 into voice+141; voices with byte 9 clear are one-shot and ignore Note Off, while byte 9 set (e.g. roll/whistle, Analog Kit note 28) releases at rate index 80 (unless Drum Setup Rcv Note Off=0). GS/XG drum kits use the same descriptor rule; NRPN/CC75 decay still applies to one-shots. |
| Default channel 10 drum initialization | DONE | Engine/wrappers initialize part 10 bank MSB 127; default-note probe matches the original drum output rather than piano. GM always treats channel 10 as drums; GS uses SysEx part-mode/channel selection with channel 10 drum by default. In XG mode the default drum part stays on drums when Bank Select would choose a melodic bank unless `channel10_melodic_bank_select=true` is set in `config.ini`. |
| Effects/aftertouch/MW/bend modulation | DONE | Full XG MW/Bend/CAT/PAT/AC1/AC2 direct pitch/filter/amplitude matrices (driver cutoff-word scale for filter) and PMOD/FMOD/AMOD LFO matrices wired and probed against original/VST; GS 40 2n mapping shared. |
| Polyphony defaults | DONE | Native engine/players default 512 and clamp 32..512; `config.ini` `polyphony` overrides it for native play/tool/CLAP when CLI `--poly` is absent; SGP2 CLI clamps 32..64. |
| Release envelope parity | PARTIAL | Release path/tables ported and now uses drum rate 80 for sustaining drums; long-tail/drum decay residuals remain in full-mix comparisons. |

### Current verification snapshot

| Probe | Result |
|---|---|
| XG default-channel-10 note | Native matches original RMS/decay (drum, not piano); bank initialization verified. |
| XG short drums: one-shots 36/38 vs sustaining 29/71/72 | One-shots ignore short Note Off and decay naturally; 29/71/72 release at rate 80; native envelope follows original in the short-note probes. |
| SFX keytracking probes (PC 118/119/122/123/125/126/127) | Native spectral-centroid trajectories now follow original (e.g. PC123: 2485/3217/3505/4037/4829 vs 2353/3172/3360/3843/4629) instead of chromatic tracking. |
| Velocity Sense probes (depth/offset 0/64/127) | Native [0,334,1277] matches original [0,325,1245]. |
| GS program-32 short drum probe | Descriptor 14/15 nonzero → one-shot ignores Note Off; native/original RMS trajectories match closely. |
| `PuyoPuyo2_AreaC_XG.mid` | Native/original RMS ratio 0.95, envelope correlation 0.953, spectral correlation 0.966. |
| `Alundra_TheVillageOfInoa.mid` | RMS ratio 0.95, envelope correlation 0.963, spectral correlation 0.950. |
| `GM/mm2.mid` | RMS ratio 0.91, envelope correlation 0.983, spectral correlation 0.962. |
| `djtBMX_HakaiShiriNoDensetsu.mid` | Full-mix RMS ratio 0.914 vs original with max reverb; used to calibrate driver reverb bus scaling and sustained-sine wet energy. |
| `nrpndecay.mid` | RMS ratio 0.958, envelope correlation 0.942, spectral correlation 0.831 after aligning to original; native-vs-VST spectral 0.883 (was 0.798) after implementing the driver's 33.075 kHz voice clock + 4/3 resampling path. Isolated dry drum note35 now matches original mode-1 waveform at correlation 0.9999999999, zero lag, RMS 1.000, and equal band energy across 0–22.05 kHz. Residual full-mix delta is now event/render block timing rather than voice timbre. — delayed-decay transitions now wait for a subsequent 432/448 work-item tick, bringing drum-38 DT0/64/127 early trajectories and the midi envelope closer; residual high-frequency/attack-timing spectral delta remains; VST reference check shows native-vs-VST spectral 0.797 and original-vs-VST 0.768, so part of the residual is shared between references while per-segment waveform lags of 78-182 samples indicate driver event-dispatch jitter differences. Native-vs-VST waveform aligns at a roughly fixed -170-sample offset (correlation 0.666 vs -0.056 at zero), but aligned spectral correlation stays 0.797, confirming the remaining timbre/envelope delta is not just timeline offset. Probe data: original early drum attack field268 is ~0x1449e116 while native uses ~0x2893c240 (2x); halving the drum attack shortcut did not improve overall nrpndecay (RMS/spec unchanged, drum-38 DT64 slightly worse) and was reverted. Drum filter coefficient/flag now matches original dumps (0x3F600000, flag 0x4000 clear for maximal cutoff), improving nrpndecay RMS 0.924 -> 0.932 and MIRROR slightly. Remaining dump difference: original drum f140=0x3F800000 vs native 0x3F400000 (44100 Hz filter_coeff_scale 0.75); globally setting the scale to 1.0 left nrpndecay output unchanged and was reverted. |
| GS single-program probes (PC 5/26/27/37/48/50/60/81/95) | Native/original RMS ratios 0.92-1.13, confirming GS reset + program selection matches the driver for tested MIRROR melodic tones; full GS bank/tone-map table still not exhaustively audited. |
| `MIRROR.MID` | Mono RMS ratio 1.022, stereo 1.025, envelope correlation 0.965 (was 1.37/0.869/0.879) — GS routing/bend/drum channels, GS Drum Setup maps 1/2, and GS reverb macro/time behavior now track; dry/fx-off RMS ratio 1.05; GS character rebuild remains approximate. |
| Builds | Native all targets (`sxg_native_tool`, `sxg_native_play`, `sxg_plugin_clap`) and 32-bit original/VST player targets build successfully after the latest changes. |

### Highest-priority remaining gaps

1. **Reverb residual wet/return and GS parameter rebuild** (MIRROR 0.914x mono RMS after GS drum setup and GS time fix; GS character parameter coefficients remain approximate).
2. **NRPN decay spectral/filter parity** (`nrpndecay.mid` envelope is close; spectral content differs).
3. **Multi-part remaining live fields**: vibrato delay, receive-channel routing, assign-mode/key-assign behavior; velocity sense/detune/mono implemented.
4. **Reverb/chorus edit parameter coverage** (remaining 16-parameter fields and pre-LPF/character mapping).
5. **Variation coverage**: detailed parameter maps, full connection/system routing and control-depth application; driver dispatch table families are wired for ported kernels, while unported families (`23F90`, `24416`, `2442C`, `250B5`) still use the portable fallback.
6. **GS/TG300B completeness**: GS tone-map/bank remap, assign modes, TG300-specific parameters; QS300 bulk dump.
7. **Cleanup residual**: native engine ad-hoc debug hooks removed; original reference tool retains its diagnostic env switches.

## Drum setup NRPN parity fix (2026-12-24)

The channel-9 F-Zero defect was localized by spectral comparison of isolated
channel-9 renders and confirmed with channel-9 NRPN variants:

- F-Zero channel 9 carries drum-setup NRPNs (`14` cutoff, `15` resonance,
  `18` pitch coarse, `1D` reverb send), not per-channel SysEx. The original
  driver's XG cutoff path indexes `word_50B98` with
  `descriptor[11] + override[11] - 64` (`sub_35B96`), the resonance path uses
  `descriptor[12] + override[12] - 64` then `>> 1` (`sub_35BCE`) through
  `sub_35C0A`, and drum send bytes 5/6/7 scale the part sends (`sub_36F41`).
  Native had applied cutoff/resonance as linear parameter deltas/filter-type
  replacements and treated send bytes as direct levels; both are now fixed,
  with GS-mode override indexing kept separate.
- Isolated note-40 NRPN probes now match both references for cutoff 28
  (`1.2–3 kHz` response 0.84 native / 0.79 VST / 0.79 original) and combined
  cutoff 28 + resonance 105 (`2.48 / 2.36 / 2.40`); note-54 reverb-send 127
  raises the wet tail by 1.30x native, 1.34x VST, and 1.24x original.
- Channel-9 F-Zero 26–32 s and 54–62 s `1.2–3 kHz` energy ratios recovered
  from `0.30/0.21` (native/VST) to `1.07/1.10`; overall isolated channel-9
  native/VST RMS moved `0.986 -> 1.021` with spectral cosine
  `0.971 -> 0.986`.
- Regression check: `nrpndecay.mid` native/original RMS improved
  `0.956 -> 0.996` and native/VST `0.919 -> 0.958` with envelope correlation
  unchanged at `0.981`.

## SXG-Create-NF big-layout table / UPCM loading (2026-12-24)

- **DONE:** native metadata parsing now accepts both the original classic
  S-YXG50 layout and the SXG-Create-NF "Full"/patched-table big layout
  (`SXGMU1KX.TBL`): 32-bit LE voice/ext/wavedata offsets, 768 multisamples in
  three pages (entry 768 page-2 start), 32-bit sample addresses at wavedata
  `+0x09` with format at `+0x0D`, and wide drum descriptors (24-bit start/loop
  length, 30-bit address + format bits, LE ext index at `+0x10`, root key at
  `+0x0A`). `Metadata::parse` marks `big_layout`, exposes the MAP2 appendix
  MSB 48 row, and `find_drum_ext_voice` resolves 32-bit ext drum voices.
- **DONE:** `decode_wave` / `wave_to_stage1` auto-detect and decode original
  encrypted waves, stage-1/plain signed PCM (`rom/decrypted/*.plain.bin`), and
  SXG-Create-NF unsigned U8/U16 `.UPCM` data. `sxg_native_play`,
  `sxg_native_tool native-render`, and the CLAP plugin share this loader, and
  `--meta`/`--wave` plus `config.ini` `meta_bank`/`wave_bank` accept absolute
  or relative paths to the big table/UPCM pair.
- **Validation:** `sxg_native_tool rom-info` reports `layout: big`, 10,369
  records (2,760 8-bit / 7,609 16-bit) for `SXGMU1KX.TBL`; `prevoice` resolves
  XG row bank 0 program 0 and page-2 GS bank 0 program 4 to sample record 1209
  with the expected 768-page index; `rom-decode ... auto` reports `upcm` and
  its output matches direct unsigned-to-signed conversion for sampled 8/16-bit
  records; big renders are non-silent for melodic and internal/ext drum keys
  (e.g. standard kit keys 36, 30, 32); classic encrypted and
  `rom/decrypted/sxgwave4.plain.bin` renders are byte-identical; and
  `sxg_native_play --offline` renders identically from `--meta`/`--wave` and
  from `config.ini` `meta_bank`/`wave_bank`.
- **Drum distortion fix (2026-12-24):** standard-kit keys 40 (snare), 52
  (china/crash), and 64 (conga) distorted because their internal sample ranges
  live in big-layout section-5 descriptors, outside `meta.records`, so
  `sample_ranges()` omitted them from unsigned `.UPCM` conversion. They were
  therefore played as if signed, giving a near-full-scale DC offset and
  clipping. `sample_ranges()` now unions big-layout internal drum ranges;
  verified decoded bytes XOR 0x80 for key 40/52/64 ranges, dry renders have
  zero DC offset and no clipping, and output/raw spectral ratios match the
  descriptor pitch formula (key 52: 1.0206 vs expected 1.0204; key 64: 0.635
  vs expected 0.630; key 40 noise-band ratio 0.630 vs expected 0.630).
- **Residual 8-bit drum fix (2026-12-24):** keys 46 (open hihat) and 52
  (crash) still distorted after range inclusion because the depth filter in
  `sample_ranges(meta, 0, ...)` skipped 8-bit drum ranges during the stage-1
  XOR pass (`decode_plain_from_stage1`). Depth 0 now means all sample regions.
  Key 46 dropped from peak 9234/rms 1007 to peak 3618/rms 330 with zero clip,
  and output/raw spectral ratios are 1.0262 vs expected 1.0263 (key 46) and
  1.0206 vs expected 1.0204 (key 52); key 52 loop point/length
  (`0x4ea36d1` / 26,250 samples) and 8-bit decoding are preserved.
- **Big-layout ext drum voice fix (2026-12-24):** ext drum voices (e.g. 81
  triangle, 83 jingle bells) selected sampled records by fixed key 64 instead
  of the element's wave-slot byte `+0x0D`, picking the wrong record and
  producing extreme pitch errors. Lookup now uses `element[13]`; spectral
  rate ratios match the expected formulas (key 81: 0.9902 vs 0.9902; key 83:
  0.5365 vs 0.5365) with no clipping.
- **Key 84 (C6 wind chimes) sustain/release fix (2026-12-24):** the shared
  legacy-drum negative-attack path (descriptor attack value 127) left the
  stage-0 target at `4<<19` instead of the driver's `0` from param 1217.
  With a nonzero stage-0 target, the envelope spent ~2.5 s ramping through
  stage 0 before entering stage 1, so the sample loop held at the pre-release
  level far longer than expected. The stage-0 target is now zero, matching
  `sxg_original_play` and `sxg_vst_play`: 0.25 s RMS windows (dry, classic
  ROM) now read native `[262,472,271,134,93,89,61,27,12,5]` vs original
  `[285,511,285,137,94,90,60,25,11,5]` and VST
  `[333,571,296,144,99,95,70,31,14,6]`, with the release phase starting at
  the same time (~1.5 s) and reaching silence by ~3.5 s. SXGMU1KX big-layout
  key 84 shows the same fixed envelope (`[283,509,292,145,100,96,67,29,13,6]`).
  Descriptor loop fields (`a_before=28173`, `b_after=4884`, anchor) were
  unchanged and the fix is shared by classic, decrypted, and big-table drums.

## Fast MIDI scheduling and extended pitch-bend config (2026-12-24)

- **`fast_midi` (DONE, opt-in):** `sxg_config` parses `fast_midi` (default
  false); `--fast-midi` overrides it on `sxg_native_tool native-render` and
  offline `sxg_native_play` (live MIDI remains block-rate). `sxg_native_play
  --offline` renders a file to WAV without an audio backend or realtime pacing
  (`--offline --fast-midi` completed a 1 s probe in ~0.11 s and matched the
  `sxg_native_tool --fast-midi` PCM exactly). Both keep the exact default 512-frame
  event-drain path when false; when true, `NativeEngine` renders voices in
  4-internal-frame segments inside each 512-frame effects/output block and
  invokes a callback before each segment so `sxg_native_tool` dispatches queued
  SMF events there. The voice renderer preserves the original 128-frame
  envelope/LFO control cadence across segments, and `refresh_voice_pitch`
  updates the live per-sample pitch increment (`field56`) while preserving the
  active LFO delta. This follows the sw10_plug low-latency approach: keep the
  phase/effects timebase intact and only reduce control/event latency.
- **SysEx queue reassembly (DONE):** In `fast_midi` mode, partial `F0...`
  segments are queued; following `F7` escape segments append continuation bytes
  and emit only when the packed message contains a terminating `F7` (an empty
  `F7` escape also terminates). A new `F0` flushes the previous pending buffer
  and end-of-stream performs an explicit flush. Default mode's direct SysEx
  dispatch is unchanged.
- **Validation (`D:/Downloads/transcendental-.mid`):** default 512-frame render
  is byte-identical before/after (`md5 fbf0ce35da31316293fd0ec0e268109c`);
  `fast_midi=true` changes timing while preserving the same 7,041,672-frame
  length. Splitting transcendental's first GM-reset SysEx into partial `F0` +
  `F7` events yields a byte-identical fast-mode WAV (`md5
  c4321ce4dee0b758adff67c0020e939d`). On an aligned probe the fast renderer is
  bit-identical to default, confirming tone/cadence preservation. A square-lead
  pitch-bend probe (event at frame 4961) moves the audible bend transition from
  default frame 5647 to fast 5910 versus VST 5881 (original 5734), reducing the
  event-timing error against VST from ~234 to ~29 samples. On the 30 s
  transcendental mix, fast mode improves envelope correlation vs VST from
  0.9694 to 0.9737; the VST itself applies pitch-bend transitions on an
  internal ~256-frame chunk grid, so spectral-profile similarity is not a
  strict monotonic measure of event-timing accuracy for dense polyphony.
- **`allow_extended_pitch_bend` (DONE, opt-in):** `sxg_config` parses
  `allow_extended_pitch_bend` (default false), wired into `NativeEngine` for
  `sxg_native_tool`, `sxg_native_play`, and CLAP. When true, RPN 0/0
  pitch-bend sensitivity can use `0..127`, RPN 0/2 coarse tuning can use
  `-64..+63`, and XG/GS part pitch-bend range SysEx can also exceed 24
  semitones; when false all existing 24-semitone clamps remain. Verified with
  isolated probes: RPN 0/0 range 36 vs default clamp gives peak 2090 Hz vs
  1045 Hz (2x), and RPN 0/2 coarse +36 gives 2095 Hz vs 1045 Hz (2x).

## Latest verified update (2026-12-23)

This section supersedes older status cells below where they conflict.

### Verified in the native engine

- **XG SysEx parameter frontend** (`NativeEngine::sysex`,
  `apply_xg_parameter`): System (`00 00 00` master tune, `00 00 04` master
  volume, `00 00 06` transpose, `00 00 7D` drum setup reset, `00 00 7E`
  XG System On, `00 00 7F` all parameter reset), Effect1 (`02 01 xx` reverb,
  chorus and variation types, parameters, returns, pans, sends, connection,
  part and control depths), Multi Part (`08 nn xx`), and Drum Setup
  (`30/31 rr xx`) writes are parsed and applied. Effect type selection follows
  the ported `sub_1632B` families.
- **GS drum setup maps** (`apply_gs_parameter`): `41 01..08 rr` and
  `41 11..18 rr` populate separate Map1/Map2 note overrides (level, assign
  group, pan, reverb/chorus send, Rcv Note Off/On). Play Note Number is
  accepted but not used as pitch: original voice probes with values 36/60/65
  were identical, and transposing from it made MIRROR's toms too wide. GS
  `USE FOR RHYTHM PART` values 1/2 select Map1/Map2; drum override level now
  scales the existing velocity/descriptor gain instead of replacing it.
  MIRROR.MID RMS ratio improved 1.37 -> 1.086, spectral 0.879 -> 0.922.
- **GS reverb time edit** (`update_effect_config`): GS macro presets now keep
  their captured coefficients and apply only a small main-feedback nudge from
  the GS time parameter; the previous 0.90..0.99 rebuild over-lengthened and
  brightened plate tails. MIRROR.MID now mono RMS 0.914 / stereo 0.929,
  envelope 0.952, spectral 0.950; effects-off RMS ratio 1.05.
- **Delayed AWM decay work-item gating** (`NativeEngine::render_block`):
  delayed stage-1 transitions are checked at 432/448-frame ticks and wait one
  additional tick after the target is reached, matching the driver's work-item
  cadence. `nrpndecay.mid` improved RMS 0.893 -> 0.924, envelope
  0.993 -> 0.998, spectral 0.757 -> 0.787; MIRROR stays ~0.922 mono / 0.940
  stereo RMS, envelope 0.951, spectral 0.950.
- **Drum filter field parity**: drum voices now use the original dump's
  coefficient `0x3F600000` with filter flag `0x4000` clear for maximal cutoff;
  `nrpndecay` RMS 0.924 -> 0.932, MIRROR mono 0.922 -> 0.925 / stereo
  0.940 -> 0.943.
- **Single assign mode** (`NativeEngine::note_on`): GS Assign Mode 0 and
  XG Key Assign 0 now release previous same-key voices instead of cutting or
  layering them; original GS probe showed the previous slot entering release
  with a fast tail. Default Limited Multi behavior is unchanged.
- **Multi-part Rx broadcast**: MIDI note/CC/program/bend/aftertouch/reset
  messages now resolve and apply to every part whose `rcv_channel` matches.
  Two GS parts sharing one Rx channel both render; probes match original at
  0.977 RMS ratio. Single-part/global reset paths unchanged.
- **TG300B mode-on SysEx**: `43 71 7E 09 01` is now classified as
  `tg300b-on` and applies the GS-compatible reset path; verified with
  `sysex-info` and offline rendering.
- **QS300 4B bulk capture**: Yamaha `43 0n 4B` bulk and parameter-change
  forms are classified as XG bulk dumps, and `NativeEngine` retains the raw
  payload/address through `qs300_bulk()`; live voice import remains separate.
- **Chorus dry/wet edit parameter**: `cho.params[9]` now scales the
  slice2 return output; default zero remains bypass.
- **Reverb bus scaling/polarity**: restored the driver's normalized 1/32
  send scalar with inverted polarity (`slice1_gain = -1.77`, calibrated
  against max-reverb Hakai and sustained-sine wet energy) while using captured
  driver coefficients directly. Hajai full-mix RMS is 0.914 vs original;
  MIRROR mono/stereo RMS 1.022/1.025, envelope 0.965; nrpndecay 0.944/0.998/0.798.
- **Reverb dry/wet edit parameter**: fixed `rev.params[9]` wet gain being
  applied before return pan setup and then overwritten; pan and wet gain now
  combine. Probe with param 9 = none/64/2 shows expected reverb tail scaling.
- **Variation control-depth summation**: simple variation modulation now sums
  active MW/Bend/CAT/AC1/AC2 control-depth contributions across routed parts
  rather than averaging over all 16 parts; default zero-control behavior unchanged.
- **GS reverb character mapping**: the captured GS reverb preset table is now
  indexed by `40 01 31` character (0..5) rather than macro; GS macro 0..5 keeps
  the base reverb, matching original macro0/5 probes. MIRROR mono/stereo RMS is
  now 1.022/1.025 with envelope 0.965.
- **Note Off voice pairing**: a Note Off now releases only the oldest active
  note instance for that key (all elements of that instance), leaving newer
  same-key retriggers sounding. Verified with two-overlap/one-Note-Off probes;
  also improves nrpndecay/MIRROR dense-note behavior.
- **GS effect pre-LPF**: reverb (`40 01 32`) and chorus (`40 01 39`)
  pre-LPF values apply a one-pole low-pass to the corresponding effect send
  slices (`EffectConfig::pre_lpf1/2`); 0 stays bypass. Character (`40 01 31`)
  is stored but coefficient remapping remains open (probe shows distinct per-value presets, not a simple curve).
- **Universal / system resets** (`NativeEngine::sysex`): Universal Master
  Volume (`F0 7F 7F 04 01 ll mm F7`), Logical/Standalone Master Tuning,
  GM/GM2/XG/GS resets, and common GS master volume / reverb / chorus macro
  parameters are dispatched.
- **GS/TG300B mode**: GS reset (`F0 41 10 42 12 40 00 7F 00 41 F7`) switches
  the engine to `voice_mode_ = 0`; normal voices use the GS bank/index tables
  (sections 7/11) and drums use the GS section-0 program-to-drum-set map.
  XG and GM/GM2 resets switch back to `voice_mode_ = 1`. Verified by rendering
  `GunstarHeroes_SubterraneanCaves.mid` and by checking the mode flag.
- **Pitch bend range reset**: RPN 00 00 and XG Multi Part `0x23` changes are
  reset to 2 by every XG, GM, GM2 and GS SysEx reset (`PartState::reset_midi`).
  Verified with the feature probe (`12 -> 2` for each reset path).
- **MIDI/CC and reset defaults**: power-on and every SysEx reset restore
  CC7=100, CC11=127, CC10=64, CC1=0, CC0/CC32=0, CC91=40, CC93=0, CC94=0,
  CC71/72/73/74=64 and pitch-bend range 2. DB50XG samples most of these at the
  next voice start; Hold1/Sostenuto defer release and All Sound Off kills
  voices. RPN/NRPN MSB/LSB latch; data entry/increment/decrement, receive
  switches, CAT/PAT pitch response, portamento, and block-rate vibrato are
  wired. GM reset disables Bank Select receive; GS reset selects GS/TG300B
  voice/drum tables; power-on/XG reset use XG mode.
- **Drum addressing**: drum setup pitch/level/pan/sends/filter/EG fields,
  Rcv Note On/Off, descriptor-based one-shot/sustaining note-off behavior,
  and the GS drum-set map are wired. Descriptor byte 9 marks the receive-Note-Off flag copied to
  voice+141: clear means one-shot (ignores Note Off), set means release at
  rate index 80, while NRPN/CC75 decay still applies to one-shots. NRPN
  `01 64` updates drum decay rates for
  new notes and active drum voices, including the delayed decay rate.
- **Native players/CLI/CLAP**: all SysEx messages are forwarded to
  `NativeEngine::sysex`; reset messages also clear the local part/bank state in
  the CLI players and CLAP wrapper. `nrpndecay.mid` and
  `F-Zero_GX_Intro.mid` render without crashing.
- **Original 32-bit player NRPN/decay and buffering**: IDA confirms NRPN
  `01 64` writes part+0x1b; `sub_3C272` stores the derived decay in work-item
  +111, and `sub_327C3` applies it through `sub_35758` (voice params
  1280/1281) only when work state +2 == 5 (`sub_32599` key-on delay completion).
  The missing piece was command-17(0)/`drain()` before every command-7 render;
  without it the work-item state machine did not tick. `OriginalEngine::render`
  and the reference harness now drain before each block. The native x86 loader
  also initializes `dword_EB780` (the Unicorn harness hid it by mapping page
  zero), preventing `sub_31832` spinlock crashes during reset.
- **WaveOut backend latency/stability**: WaveOut uses a dedicated worker
  thread with 256-frame (5.8 ms) buffers, a 12-buffer queue, a ~62 ms bounded
  total lookahead, and `CALLBACK_EVENT` completion wakeups. The worker requeues
  completed buffers independently of MIDI/render polling. This removes the
  ~700 ms staging latency while keeping enough buffered audio for the original
  player. Realtime WAV logging is byte-identical to offline rendering for the
  same duration (verified on `nrpndecay.mid`, 3 s real-time vs offline), and
  both waveOut smoke runs complete near real-time with rc=0. The 32-bit loader
  also initializes the driver lock pointer that the Unicorn harness had hidden
  by mapping page zero.
- **Original-player filter parity**: `OriginalEngine::configure` now calls
  driver command `4/3` to set the engine filter-enable bit (`engine+0x6E0F0`
  bit 27). Without it, CC74 brightness and CC71 resonance updated cached part
  state but never reached the voice filter; enabling it brings isolated Rhodes
  and saw-lead CC74/CC71 tests and F-Zero much closer to the VST reference.
  `OriginalEngine::render` also pads partial command-7 blocks to 16 frames,
  matching the normal API's partial-block behavior.
- **Original-player CPU mode parity (VST/XP filter + CC75)**: the real driver
  CPU probe selects mode 2 (MMX) on modern hosts, but mode 2 diverges from the
  VST/XP x87 filter envelope. Isolated Rhodes CC75 tests: at CC75=64 VST
  high-band `-64.7 dB`, x87 mode 1 `-64.9 dB`, MMX mode 2 `~-41 dB`; at
  CC75=127 VST `-59.7 dB`, mode 1 `-61.0 dB`, mode 2 `~-40 dB`. CC75 reset
  default verified `0x40` (64) at `part+27`. `sxg_original_play` now forces
  x87 mode 1 by default (`SXG_CPU_MODE=2` restores MMX for comparison).
- **Original-player render tick**: `OriginalEngine::render` uses the driver's
  432/448-frame tick schedule from `unk_56F18`, buffers leftover audio across
  caller blocks, and relies on the per-tick command-17(0) drain instead of
  extra player-side drains. See docs/07 for the historical 256-frame note.
  Also sends `cmd(29, 0, 0)` to select the default drum kit table as in
  `sub_15488`.
- **VST reference entrypoint / event queue**: `S-YXG50.dll` export `main`
  (`0x10003610`) returns the embedded `AEffect`; `sxg_vst_play` (32-bit)
  exercises it offline, keeping short MIDI + SysEx events in chronological
  order and backing storage alive through `processReplacing`. `sxgapi32.dll`
  `recMessage` message 2/3/4 confirms the original driver uses command
  17/0x60/0x61 enqueue and command 17/0x00 drain + command 7 render; the
  original player already uses this queue, now with drain/retry on ring-full.

- **Per-voice Filter/Pitch EG**: native now runs the driver's filter and pitch EG work-item state machines in the 432/448-frame tick schedule, including live cutoff/pitch writes between render chunks. Filter/pitch rate key and velocity offsets use the original signed-char arithmetic, fixing the default piano filter-EG regression below middle C.
- **AWM amplitude decay**: the native voice applies the driver's delayed stage-1 decay update (`elem[71]/elem[74]` plus part CC75) once the initial stage-1 envelope reaches its element-73 target, so piano decays to silence and Planet's two elements enter delayed decay at the driver's timing (Planet RMS 0.5/1/2 s: 841/584/101 vs original 943/658/118). Drum voices use descriptor bytes 14/15 for the initial and delayed decay and also switch to delayed target `-1` when the initial target is reached; active NRPN decay changes refresh the stored delayed rate.
- **Voice slot lifecycle**: finished voices (`voice flags & 0x20000`) are retired after rendering; release tails no longer consume polyphony slots. A 540-note stress probe kept the highest used slot at 52 instead of exhausting 512.
- **Default effect send levels**: reverb/chorus use the driver's normalized inverted bus send scalar (`slice1_gain=-1.77`, `slice2=-1.5`); captured driver reverb coefficients are used unscaled. Max-reverb Hakai full-mix ratio is 0.914; sustained sine wet energy is tuned to the original scale.
- **XG Bank MSB 127**: in XG mode Bank MSB 127 selects the drum table on any channel, and a drum channel whose bank is changed away from 127 uses melodic voices. Channel 9 bank 0 matches channel 0 piano exactly; channel 0 bank 127 matches channel 9 drums exactly.
- **Reverb/chorus type builders**: type coefficient sets are now captured/ported from the original driver builders (`sub_19723`/`sub_19A39` reverb, `sub_1A2FD`/`sub_1A59A` chorus) into `native/sxg_effect_presets.cpp` and selected when the effect type changes without overwriting live parameter edits. Verified reverb type 1 vs 2 rendering trends match original.
- **Drum delayed-decay retirement**: when a one-shot drum reaches its delayed envelope target, the delayed-decay work item now advances the envelope stage to 2 so the renderer retires it. `TheSuxorianDiamond_BGM1_new.mid` steady drum-active counts stay near the original (~30–40 vs saturation at 512), and the isolated drum-59 probe retires at 10 s (original ~8 s).
- **Native player startup banks**: the offline player now performs the driver's channel-9 Bank MSB 127 default and applies bank-select updates consistently, fixing default drum-channel presets and explicit Bank MSB 127 routing.
- **Drum controller and mono fixes**: CC73 attack values above 64 update drum attack envelopes; CC74/CC71 filter offsets apply to drum voices; CC126/CC127 mode switching is presence-based for all values 0..127 and hard-flushes active voices plus mono state; mono note-on releases existing part voices and portamento rate/CC5 remains active.
- **Verified probes**: Planet/Waspy pitch/band probes remain aligned with the original RMS/centroid envelopes; B3 long-note RMS matches original at 0.1/1/2/3/3.9 s (native 1276/786/339/134/48 vs original 1263/701/310/121/44).
- **GS SysEx fixes**: Roland DT1 checksums are stripped from payloads; GS `40 2n xx` modulation-matrix controls now map to the XG MW/BEND/CAF/PAF/CC1/CC2 pitch/filter/amp matrix; GS Drum Setup parameter 1 is applied as per-note coarse pitch using the original driver's note-60-centered drum pitch baseline (isolated note-36 probe: values 52/57/64/69 shift approximately -8/-3/+4/+8 semitones). This addresses drum pitch changes in `Jim_Andron_Tetris_CD-i_-_Level_1_MIDI.mid` and channel-7 transpose/controller effects in `YS4DW_8820.MID`. Isolated GS drum pitch probe correlation is `0.976` vs original after the fix.
- **Filter EG clamp fix**: filter-EG rate key scaling now uses the clamped attack byte as in `sub_35F12`, fixing part-time/attack clamping behavior relevant to WaspySyn.
- **XG detune fix**: `08 nn 09/0A` is now decoded as the XG 14-bit nibble-packed detune centered at `0x80`, in 0.1 Hz units at A3 (220 Hz), and converted to note cents; previously `08 04` was misread as a large negative cent offset. `Xgroove` full-mix RMS now `0.2108` vs original `0.2036`.
- **GS channel transpose/matrix probe**: isolated GS part-7 pitch-key-shift (`40 17 16`) changes a channel-6 C4 as expected; native and original both shift the note by the encoded -6 semitones (native spectral peak 185.2 Hz, original 185 Hz fundamental with stronger 370 Hz harmonic). GS `40 2n xx` matrix effects are now wired.
- **WaspySyn probe**: `JazzJackrabbit_CDDeckstar_XG.mid` isolated WaspySyn attack probe correlation `0.989`, high-band/centroid envelopes aligned with original; full-track RMS `0.362` vs `0.322` remains a mix-level delta.
- **Xgroove probe**: full-mix RMS now `0.2108` vs original `0.2036`. Transpose (`+2` master, part note shifts including part 7 `+12`, part 2 `-12`, part 11 `+5`), detune, Phaser1 variation, and channel-4 MW-LFO vibrato were exercised. Isolated `08 04 20 1f` MW-LFO part probe shows native and original vibrato oscillating over the same frequency bins and rate.
- **Mono restore velocity fix**: mono Note Off retrigger now uses `part+219` semantics, i.e. the most recent real note-on velocity, rather than the saved velocity of the restored key. Isolated mono-restore probe amplitude improved from native `0.200` vs original `0.078` to `0.087` vs `0.078`. Full `GABBERXG3.mid` channel-1 note/timing articulation still remains open.
- **Mono portamento legato**: with CC65 portamento enabled in mono mode, overlapping notes now retune the active mono voice (both on new Note On and Note Off held-note restore) instead of releasing and respawning, preserving envelope/amplitude and gliding pitch. Isolated full-pre probe: native RMS `0.33/0.324/0.263` at 0.6/0.8/1.2 s vs original `0.403/0.398/0.402`; pitch tracks `26.9 -> 247.6 -> 26.9 Hz` in both. `GABBERXG3` channel-1 RMS improved `0.1888 -> 0.2411` vs original `0.3692`.
- **Mono voice-slot reuse**: each part now records its last allocated mono voice slots (up to 4 layers, currently 2-element voices use the first two) and reuses those exact slots for subsequent monophonic notes/layers instead of searching the global free pool. This prevents another channel's allocation from changing mono slot identity and matches the driver's last-allocated internal voice reuse model. Mono note-off tails are deactivated immediately, matching `sub_3A0A1`/`sub_3952A`.
- **Strict mono release**: mono Note Off now uses the immediate `sub_3A0A1`-style deactivation path instead of CC72 release tails, so held-note changes cannot leave overlapping mono voices. Legato retune only reuses active layers when the new note has the same element count; otherwise old layers are released immediately and the channel re-consumes its saved mono slots.
- **Mono steal / portamento source**: in mono mode a new Note On always steals the active voice by legato pitch change (retunes same layers when counts match; releases and re-consumes saved slots when layers differ). Portamento only controls whether the retune glides or jumps. A separate `part_last_pressed_note_` tracks the last real MIDI Note On regardless of subsequent Note Off, and is used as the XG portamento starting-pitch source.
- **Portamento start-note across Note Off**: newly spawned voices now capture the previous real Note On before recording the current key, so a new voice starts at the prior pitch and glides to the target even when the previous note was released (including newly pressed poly voices). Verified on the `GABBERXG3.mid` portamento part and controlled poly/mono note-off probes against `sxg_original_play`: the 59→19 transition now starts at ~150 Hz and settles to the ~43 Hz spectral peak (original ~151→43 Hz) instead of jumping directly to ~43 Hz; poly/mono probes track the same ~269→453 Hz trajectory within one FFT bin.
- **CC126 mono mode**: any nonzero CC126 value now enables mono mode (previously values above 16 were ignored, including the value used in `GABBERXG3.mid`). `GABBERXG3` channel-1 RMS improved from `0.2411` to `0.2715` vs original `0.3692`.
- **Open parity items**: mono/portamento amplitude decay during held-note restore still differs on `GABBERXG3.mid` channel 1.
- **Native config.ini and XG channel-10 bank policy**: added `sxg_config.{hpp,cpp}` with INI parsing, search order (`SYXG50_CONFIG`, executable/plugin directory and ancestors, then cwd), and native defaults for `polyphony`, `meta_bank`, `wave_bank`, `waveset`, and `channel10_melodic_bank_select`. CLI flags override config values in `sxg_native_play`; `sxg_native_tool native-render` loads config for polyphony/channel10 policy; CLAP resolves config relative to the `.clap` directory before cwd and uses configured bank files. Verified probes: XG channel 10 bank 0 defaults to the drum output (RMS `173.2` like bank 127, vs melodic `599.8`); with `channel10_melodic_bank_select=true` it matches the channel-1 piano reference bit-exactly (`rmsdiff 0.0`); GM and GS channel 10 remain drums with the option enabled (`rmsdiff 0.0` bank0 vs no-bank). Root `config.ini` now carries the `[native]` example defaults and Catch2 is available as `extern/Catch2` with an optional `sxg_tests` target (`load_native_config` test passes).
- **Drum CC73 attack**: positive CC73 delta now uses the driver `sub_3C187`/`sub_3C52C` attack-index path (descriptor byte 13 + `kAttackCurve`, `field332=0x07F80000`, target 0) and preserves the nonzero start level after `start_voice`; negative path keeps the one-shot zero start. Verified `drum_cc73_{0,64,65,70,80,100,127}.mid` envelopes against original/VST.
- **All Notes Off drum preservation**: CC123/124/125 no longer truncate one-shot percussion; verified note-49/51/57/59 tails are bit-identical with and without CC123 while CC120 still cuts them immediately.
- **RPN/NRPN selector clearing**: RPN/NRPN nibble fields use `-1` for cleared state; an RPN byte clears NRPN and an NRPN byte clears RPN, and CC6/38 applies only when both nibbles of the active selector are populated. Verified a probe with RPN 0/0 range 12, then NRPN MSB-only/incomplete, then complete NRPN 127/127, then RPN 0/0 range 0: pitch-bend output 522/522/522/262 Hz matches original.
- **Per-note vibrato LFO phase**: the LFO phase now advances every render block from Note On even when CC1/vibrato depth is zero or vibrato delay is pending; the depth merely gates application. Notes started at different times keep different phases when CC1 is raised, matching the per-note latching observed in original/VST (`Unison Test.mid` / staggered-note probes).
- **Variation fallback Amp Simulator / Flanger**: XG DRY/WET is params[9] and EDGE params[10]; Amp Simulator now uses wet-only post-distortion gain (RMS `0.314` vs original `0.298` on the isolated drive127/tube/output78 probe, previously `0.045`) and Flanger uses the corrected send makeup (on/off RMS delta `0.0120` vs original `0.0116`, previously `0.00048`). Type `0x4B` AMP TYPE=OFF bypasses; parameter-index and gain mapping remain approximate vs the unported `sub_2442C`/`sub_2E72C` kernels.
- **Harmonica PC23/ch4 filter probe**: dry OHC harmonica stem spectral shape and note-on filter response match original x87 and VST closely; original default mode2 fixed-point SVF at very low CC74 is brighter (centroid `1012` vs native/x87/VST `605/608/588`), which is the same unported mode-2 voice-filter gap as the reverb mode-2 note rather than a mode-1 filter regression.
- **Effect clock / reverb decay**: effects now process the internal 33.075 kHz voice frames before the output converter's 3→4 resample, matching `sub_17D9B` (32 calls × 12 frames per 512 output frames) instead of resampling ring slices before effects. Reverb tail decay now matches original x87/VST: `short2` native 1.4–2.2 s RMS `0.0111/0.0069/0.0046/0.0038/0.0021/0.0014/0.0012/0.0004` vs original x87 `0.0129/0.0079/0.0057/0.0045/0.0024/0.0017/0.0014/0.0005` and VST `0.0140/0.0096/0.0060/0.0035/0.0025/0.0017/0.0013/0.0006`; previous native tail was `0.0083/0.0045/0.0030/0.0017/0.0010/0.0006/0.0003/0.0001`.
- **Element LFO**: melodic voice setup now ports the element LFO fields from bytes 5/7/11/12 (`byte_4EE68`, `byte_4F8D0`, `byte_4F698` tables): amp depth into `field348/92`, filter depth into `field352/96`, speed into `field300`, and wave table selection into `field304/308` plus flag bit 7. It also applies the `sub_16824` gate: voice flag bit `0x40` is cleared when `field100/96/92` are nonzero so the renderer's LFO block actually runs (and set with LFO fields cleared otherwise). Choral (`Bank LSB 41 / MSB 0`, PC 55) dry probe: RMS envelope correlation vs original improved from `0.761` (fields present but LFO skipped) to `0.902`; native `std/mean` `0.248` vs original `0.228`.
- **Voice auto-spare**: `render_block` now mirrors `sub_17A14`'s near-silence check and calls the existing `steal_voice` (`sub_16D60`) when `stage < 2 && 0x05FF0000 < field64 < stage target`, freeing active slots while the spare/work voice state handles the tail. Long `ST-Icarus_theme--enhanced.mid` render now peaks at 191 active voices and logs zero steals instead of filling the pool with near-silent program-46 voices.
- **Drum special attack mode**: descriptor byte 13 values >94 are preserved; the wrapped special branch from `sub_3C52C` sets stage-0 target 0, stage-1 target `0x07F80000`, stage-0 rate from the wrapped attack index, and stage-1 rate from descriptor byte 15. Isolated XG drum notes 20/23/24 (the looping-square G#1/B1/C2 descriptors) now end in ~10–20 ms dry, matching original instead of sustaining ~60–80 ms.

### Remaining deltas / verification notes

- **Exact effect coefficient builders**: reverb/chorus/legacy variation
  selection and parameter mapping are wired, and the 0x01..0x0B/0x14..0x16
  and 0x41..0x4E variation families have native simple implementations.
  The original driver's per-type coefficient-builder functions
  (`sub_19723`, `sub_19A39`, `sub_1C8BD`.., `sub_2BC98`..) are still not
  fully ported, so complex effect timbres remain approximate even though
  parameters, returns, pans, sends and routing respond.
- **Element template/pan**: element panning now uses the driver's
  `4EF10/4EF8F` pan tables plus the element pan field (`elem[65]` /
  `4EDD8` offsets); `program 50` two-element voice pan fields now match the
  original (`0x120/0x40` and `0x40/0x120`) and single-note correlation improved
  from ~0.61 to ~0.79. Remaining small template differences are envelope/filter
  state and pitch-rate scaling fields during playback.
- **QS300 user-voice bulk dumps** (Model ID 4B) and some TG300-specific
  parameters are not stored; XG native bulk dumps are parsed.
- **Full multi-instrument waveform parity** is not yet claimed: 8-second
  comparisons of complex files (`F-Zero_GX_Intro.mid`, `AB_Legacy.MID`) still
  show voice/effect timing differences, while the portable kernels and
  single-voice probes pass their scoped comparisons.
- **CLAP host check (verified)**: SAVIHostCLAP x64 loads `sxg_plugin_clap.clap`
  with a responding main window (`S-YXG50 XG Synth Program 0:`) on the current
  build.
- **Windows VST2 instrument**: added `native/vst2/` with an independently
  declared VST 2.4 ABI header (no Steinberg SDK) and a Windows-only
  `sxg_plugin_vst2.dll` MODULE target (unique ID `GXYS`, stereo instrument, MIDI
  and SysEx input, no editor). Engine loading/MIDI/render logic moved to
  `native/sxg_plugin_core.{hpp,cpp}` and is shared with the CLAP plugin.
  `sxg_vst2_probe` verifies the DLL ABI/MIDI path without a DAW; nightly CI
  builds both x86/x64 DLLs, runs the probe, and packages them. Verified locally
  on MSVC x64/x86: probe passes, including `--audio` with the 4 MB ROM banks.
  State chunks are not advertised yet (engine state serialization remains
  open).
- **Effect verification measurements**: realtime WAV logging for the original
  player is byte-identical to offline rendering; reverb tail RMS at CC91=127
  is 16.3 vs 18.2 original (CC91=0: 5.9 vs 5.5), variation echo tail is 535 vs
  577, and amp voice RMS is 2557 vs 2568. Complex full-song F-Zero and AB
  comparisons still show waveform/timbre differences because legacy coefficient
  builders are approximate.
## Current verified baseline

| Area | State | Evidence |
|---|---|---|
| ROM/metadata parsing and decryption (2 MB / 4 MB) | DONE | `native/sxg_rom.{hpp,cpp}`; byte-identical decrypted wave dumps and metadata counts |
| SMF parsing and tempo map | DONE | `native/sxg_smf.{hpp,cpp}` |
| Core voice renderer kernels `sub_28484` / `sub_28F14` | DONE | `native/sxg_voice_render.{hpp,cpp}`; bit-exact scoped probes |
| Mode-1 resampling/output kernels | DONE | `native/sxg_dsp.{hpp,cpp}` |
| Effect ring wrapper/scaler/mix kernels | DONE | `native/sxg_dsp.cpp`, `native/sxg_render_pipeline.cpp`; differential-tested with null kernels |
| Reverb kernel `sub_216F4` | DONE (kernel), PARTIAL (configuration) | `native/sxg_reverb.{hpp,cpp}`; default state initialized in `NativeEngine::configure`; default reverb is wired in `sxg_engine.cpp` |
| Alternate XG effect kernels from `sub_1632B` | PORTED, WIRED (mode-2) | `native/sxg_variation.{hpp,cpp}`, `native/sxg_effect_kernels.{hpp,cpp}`, and the mode-2 fixed-point kernels in `native/sxg_effect_mode2_*.cpp`; selected by `select_mode2_chorus_kernel`/`select_mode2_variation_kernel` for the full mode-2 chain |
| Native players/CLI/CLAP plumbing | DONE | `sxg_native_play`, `sxg_native_tool`, `sxg_plugin_clap.clap` build; live MIDI, file playback, WAV logging, waveOut prefill |
| Native pitch mapping | DONE for tested melodic path | output-rate pitch divisor fixed; program-0/note-60 peak `262 Hz` matches reference |
| Native XG drum mapping | PARTIAL | section-4 kit lookup and descriptor pitch/sample fields in `sxg_engine.cpp`; drum-36 reference correlation `0.924`; dynamic drum envelope/filter fields still need matching |
| Native release envelope | PARTIAL | derived from `sub_3C2CC`, `dword_47CC0`, `byte_511E0`, `sub_16DE4`; current tail still decays faster than reference |
| Full XG SysEx parameter frontend | MISSING | `native/sxg_sysex.cpp` classifies messages; players apply reset messages only |
| Full parity for all provided test MIDIs | REFERENCE ONLY | 54 Yamaha demo renders and extra MIDIs were validated through the reference path in `tools/sxg_render.py` |

## DB50XG manual feature checklist (historical — superseded by audit above)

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
| TG300B Reset `F0 41 1n 42 12 40 00 7F 00 41 F7` | DONE | Classified as GS reset; applies GS mode/tone-map defaults. |
| Master Tuning `F0 43 1n 27 30 00 00 mm 11 cc F7` | DONE | Parsed and applied as master tune cents. |
| QS300 User Normal Voice Bulk Dump `4B` | DONE | 4B bulk/parameter classification and raw payload/address retention implemented. |
| Active Sensing `FE` / no-data timeout | DONE | Handled in note dispatch/render_block timeout. |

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

## Outstanding work: XG DSP effects (historical — superseded by audit above)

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

## Outstanding work: XG SysEx / MIDI frontend (historical — superseded by audit above)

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

## Outstanding work: voice, drum, and envelope parity (historical — superseded by audit above)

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

## Windows 9x VxD playback support (2026-12-26)

- Mapped the Win9x `Sxgxgknl.vxd` engine and the `sxgma.drv`/`sxgxg.dll`/
  `sxgapi.dll` ring-3 chain in
  [`SXG_ORIGINAL_VXD_MAP.md`](../xg9x/SXG_ORIGINAL_VXD_MAP.md); retained IDA
  databases beside it.
- Added `original/sxg_le_image.*` (LE object/fixup loader) and
  `original/sxg_vxd_driver.*` (`VxDEngine` runtime, VEH, service shims, direct
  command 7 render path, command 17/`0x60`/`0x61` MIDI).
- Added `original/sxg_engine.*` interface/factory; `sxg_original_play` and the
  32-bit original worker select WDM PE or Win9x LE VxD by image signature.
- Verified on 32-bit Windows: 2 MB and 4 MB tables at 44.1 kHz, 2 MB at
  22.05 kHz, `--block 100` (88200 frames), SysEx `0x27fd` accepted and
  `0x27fe` rejected, WDM baseline byte-identical, 64-bit launcher output
  byte-identical to the direct 32-bit render, and the 32-bit Linux build
  reporting `VxD playback requires 32-bit Windows`.
- Runtime findings recorded in the map: command 17/`0x50` must precede
  `0x40`; effect types need direct `sub_C00A83D3(0xFF, 0x01010001)` before
  per-slot `sub_C00A84FB` enables; VxD MIDI command 17 return code 67 includes
  the full `0x2800` event ring and is drained/retried; the VEH emulates
  `cli`/`sti`, `mov eax, cr0`, `clts`, and `mov cr0, eax` in the FPU guard.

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

## 2026-12-27 PVL/SG signed tables and plugin-bus variation-plane calibration

- Root-caused two PVL DIVERGENCES to C signedness transcription errors by
  extracting IDA global types from `pvl_dec_work.i64` and comparing every
  generated `char[]`/`__int16[]` macro against IDA:
  - 66 `char[]` globals in `native/sxg_pvl_core.c` changed from `uint8_t` to
    `int8_t`; 32 `__int16[]` globals changed from `uint16_t` to `int16_t`.
  - `word_C00F2FB8`/`word_C00F2FBA` hold signed clamp bounds (`-64..+63`);
    with `uint16_t`, CC74 clamped every signed-range parameter to `-64`
    (reference `FCF0 a1=-3 a2=24 lo=65472 hi=63` stored 0). After the fix the
    channel-param table matches the reference exactly and `E_Kleine.MID`
    correlation rose from 0.7556 to 0.9965.
  - `byte_C00EAC68` is a signed LFO waveform table (e.g. byte `0xF5` = -11);
    with `uint8_t` it became +245, causing modulation divergence at the LFO
    wrap. After the fix direct PVL engine audio for `CC1=30` is bit-exact
    against the original VxD for 24 blocks.
- Plugin bus variation plane investigation:
  - A global 2x scale for plane 3 was tried and rejected. `plane_peek` on a
    Dinojung replay reports `peaks 0 0 0 8951` for both the original VxD and
    native core, i.e. Dinojung's PVL output is entirely in plane 3; global 2x
    doubled its RMS (4269 -> 8533) and peak (15300 -> 30994). The external bus
    therefore injects all four planes at 1.0x (`kPluginBusToRingScale = 1.0`).
  - Tableaux/Wiene (`XG Effect3` type `01 01` / `02 00`, variation family 3)
    still show lower correlation with the original (0.929 / 0.940) when CC94
    sends PVL plane 3 into the base variation chain, while their `CC94=0`
    variants match at 0.994-0.999 and Dinojung (type `09 01`, family 2)
    matches at 0.9998. This points to a pre-existing base-engine family-3
    variation-chain parity gap (`render_mode2_var_2ec20`), not plugin bus
    scaling; see `docs/09-effect-parity-validation.md`.
- Final targeted verification (44.1 kHz, block 512, poly 512, 10 s unless
  noted; original reference vs final native):
  - `E_Kleine.MID` pure PVL: RMS 1848.2/1862.1, peak 16792/16862,
    corr 0.9965@-2; isolated channels 0..3 corr 0.9961/0.9991/0.9942/0.9967.
  - `E_Kleine` CC91=0: RMS 1645.9/1634.0, peak 14816/14705, corr 0.9969@-2.
  - Filtered PVL corpus (8 s): BlkHole 0.9787, ExprWay 0.9994, GRPlayer 0.9969,
    GrayTide 0.9962, NStrangr 0.9994, Taiga 0.9977, VLTechno 0.9989,
    Virtual 0.9994.
  - Filtered VL corpus (8 s): Dinojung 0.9998 (RMS 4271.4/4269.0), A11 0.9984,
    Kavaller 0.9944, T11 0.9988, VLJzAcid 0.9991, Oxygen 0.9888; residual
    Tableaux 0.9292, Wiene 0.9401 (family-3 variation chain above).
  - SG full 10 s (`--no-pvl --sg`): koi 0.9897, mura 0.9653, umi 0.9849,
    yuki 0.9983 (RMS ratios within ~7%).
  - Config enable test with `SYXG50_CONFIG=.work/pvl_config_test.ini`
    (`[native] pvl=true sg=false`) is bit-identical to CLI `--pvl --no-sg`
    (441008 stereo, no differing sample).
  - Combined `--pvl --sg` smoke runs on both players (`combined2.mid`):
    RMS 19.8/20.0, peak 96/108; both engines verified active separately.
  - `cmake --build .work/build-tests --config Release` then
    `ctest -C Release --output-on-failure`: 5/5 passed after the final edits.

## 2026-12-27 correction: disabled PVL falls back to standard XG AWM2

- A synthetic probe using bank 81/LSB 112/program 21 was not representative of
  `E_Kleine.MID`; that song uses bank MSB 97, LSB 115/112, programs
  40/42/40/41 on channels 0..3 and falls back to standard XG AWM2 presets when
  PVL is disabled.
- Verified `E_Kleine.MID` (8 s) through the shared `PluginInstance` used by
  CLAP and VST2:
  - original `--no-pvl --no-sg`: RMS 3526.9, peak 24120.
  - native `sxg_native_play --no-pvl --no-sg`: RMS 3235.1, peak 22852.
  - plugin core with `[native] pvl=false, sg=false`: RMS 3415.5, peak 23090
    (non-silent AWM2 fallback).
  - plugin core with default enabled config (`pvl=true, sg=true`): RMS 2051.0,
    peak 17363 (PVL path active).
- CLAP/VST2 share this `PluginInstance` path; disabling `[native] pvl`/`sg` or
  running outside 44.1 kHz leaves base AWM playback intact.

## 2026-12-27 SGP2 plugin-bus plane-3 route and output-level calibration

- Root-caused missing PVL output under SGP2: `Sgp2Engine::render_block` ignored
  plugin-bus plane 3 because SGP2 has no variation effect. `Dinojung` (and
  other VL patches) render entirely on plane 3, so SGP2 produced silence.
  Plane 3 is now folded into the SGP2 dry path before Effect1 processing;
  Dinojung SGP2 render is RMS 3836.3 / peak 8965 (non-silent, matching native
  PVL plane energy).
- SGP2 base loudness was compared with the original SGP2.OLD VST reference
  (`sxg_vst_play --vst SGP2.OLD`, 44.1 kHz, 6 s, no plugins): original/native
  old ratios were 0.845 (SG_koi), 0.824 (SG_mura), 0.787 (AlienAtk), 0.745
  (ExprWay), 0.784 (BlkHole), 0.821 (GrayTide), 0.660/0.638 on
  SG_umi/SG_yuki. `Sgp2Engine` now applies `kSgp2BaseOutputGain = 0.8` to its
  voice dry/effect-send buffers before external bus injection (so PVL/SG bus
  planes stay at NativeEngine-calibrated level). New native/original RMS
  ratios are 0.947/0.971/1.017/1.075 on SG_koi/SG_mura/AlienAtk/ExprWay
  (SG_koi RMS 911.1 vs 962.5).
- Added `tests/sgp2_test.cpp` regression: SGP2 renders a constant plane-3 bus
  into non-silent dry output. Catch2 remains 5/5 passing after the change.

## 2026-12-27 Linux 32/64-bit CI and plugin-host playback fixes

- Linux x86 CI configure failure reproduced in Debian 14/GCC: enabling the C
  language in `native/CMakeLists.txt` without `CMAKE_C_FLAGS=-m32` compiled
  the C compiler probe as x86-64 and linked it with `-m32`, producing
  `i386:x86-64 architecture ... incompatible with i386 output`.
  `.github/workflows/nightly.yml` now passes `-DCMAKE_C_FLAGS=-m32` for
  `linux-x86`.
- Made the mechanically translated PVL/SG cores build with GCC/Clang:
  - `native/sxg_pvl_core.c`: replaced 48 MSVC `unsigned __int8` casts with
    `uint8_t`; gave conflicting no-prototype declarations exact definition
    signatures and made the few functions called with extra cdecl arguments
    variadic (extra args remain ignored as before).
  - Added `native/sxg_msvc_compat.h` providing `_controlfp` and `_PC_24`/
    `_MCW_PC`/`_RC_CHOP`/`_MCW_RC` compatibility for the SG FPU shim.
  - Added scalar-fallback `_mm_getcsr`/`_mm_setcsr` stubs in
    `native/sxg_pvl_simd.h`.
  - Non-MSVC C builds now use `-fno-strict-aliasing` plus non-fatal flags for
    the generated cores' legacy C idioms. Strict aliasing was required for
    the Linux x64 PVL note-hash test to pass.
- Verified in WSL Debian: 32-bit Linux Release build (`-m32`) completes and
  all three smoke binaries (`sxg_native_play`, `sxg_original_play`,
  `sxg_vst_play`) exit 0 for `--help`; 64-bit Linux Release build with tests
  passes `ctest` 5/5 (`sxg_tests`, `sxg_sgp2_tests`, `sxg_effect_tests`,
  `sxg_engine_alloc_tests`, `sxg_plugin_tests`).
- Plugin-host regression in CLAP/VST2:
  - Root cause: when plugins were enabled, `PluginInstance` set
    NativeEngine `fast_midi=false` but rendered host requests in arbitrary
    16-frame-aligned quanta; NativeEngine's legacy renderer rounds voice work
    to 128 internal frames (512 output frames), so host buffers not aligned
    to 512 skipped/smeared audio (crackle/distortion). Restored `fast_midi`
    for NativeEngine host rendering.
  - PVL requires its 256-frame command-7 cadence; PluginInstance now keeps
    host-block quantum dispatch while `PluginRouter::render_bus` renders PVL
    voices in buffered 256-frame cadences and slices them to the requested
    block. Small host blocks no longer change PVL state progression.
  - Standalone `sxg_native_play` default (`fast_midi=false`, plugin-mode
    512-frame blocks) is unchanged and remains the reference. With a 512
    host block, CLAP/VST2 output matches standalone plugin-mode output
    bit-identically: `E_Kleine.MID` RMS/peak 1865.6/16862 and correlation
    1.0 at lag 0; normal AWM `AlienAtk.MID` plugin-on matches standalone
    plugin-on at correlation 1.0 (RMS 49.41 vs 49.41), and plugin-on vs
    plugin-off aligned correlation is 0.99955. Dinojung PVL host output
    matches standalone at correlation 0.995 (RMS 4526.8 vs 4532.0).
  - The earlier big-bank PVL distortion report was not bank-specific; it
    reproduces with the normal bank and is resolved by the plugin-host fix.

## 2026-12-27 follow-up: 32-bit Windows PVL and CI portability

- `sxg_plugin_tests` failed on Windows x86 after the Linux port because:
  - `low_function_thunk()` returned 0 on non-x64 x86 and
    `invoke_on_low_stack()` passed six 64-bit values to 32-bit cdecl targets,
    leaving PVL silent. On x86 the underlying pointer already fits the VxD
    table and low-stack entry now calls the target with 32-bit arguments.
  - MSVC x86 maps `__m64` to MMX registers; mixing those with x87 scalar
    float arithmetic in the generated PVL kernels corrupted output
    (C4730). The PVL SIMD layer now uses its scalar-equivalent fallback on
    MSVC x86 while keeping hardware SIMD on x64/GCC; `pvl_apply_cw()` also
    loads the VxD x87 control word on x86. Exact reference note hashes now
    pass on both Windows x86 and x64.
- Hardened 64-bit low mappings for CI: `mmap(MAP_32BIT)` fallback without
  an address hint and `endbr64` on x64 low thunks/stubs; `-fno-strict-aliasing`
  now also applies to native C++ for GCC.
- Verified: Windows x64 Release tests 5/5, Windows x86 Release tests 5/5,
  Linux x86 Release build, Linux x64 Release tests 5/5.

## 2026-12-27 runtime PVL fallback, SIMDe, and FP baseline

- Added a runtime-selected PVL API: SSE2-capable x86/x64 uses the hardware
  vector core; CPUs without SSE2 select a second core compiled with
  `PVL_FORCE_SCALAR`. The scalar translation unit (`sxg_pvl_core_scalar.c`)
  includes a build-generated symbol-prefix map (`sxg_pvl_scalar_prefix.h`)
  so both cores coexist in `sxg_native_core`; on MSVC x86 the hardware core
  keeps the non-MMX hybrid `pvl_m64` union and `/arch:SSE2`, while the scalar
  core is baseline `/arch:IA32` and avoids native MMX on old CPUs.
- Non-x86/scalar PVL SIMD ops now use the `extern/simde` submodule with
  explicit FTZ and rounding-mode conversion matching the VxD MXCSR model
  (round-down + FTZ during render). Floor/round conversion and shuffle helpers
  are implemented portably so SIMDe builds without native SSE.
- Linux x64 CI showed GCC 15 / Ubuntu runner output differing from local
  GCC 12-14 despite identical code; the remaining difference was compiler
  ISA/FP contraction (Ubuntu's newer default tuning). `sxg_native_core` now
  compiles non-MSVC x86_64 with `-march=x86-64` and `-ffp-contract=off`
  (probed in CMake) so the generated PVL kernel stays on its reference SSE2
  path and rejects FMA contraction.
- Verification: Windows x64 Release tests 5/5, Windows x86 Release tests 5/5,
  Linux x64 Release PVL reference passes, Linux x64 forced-scalar PVL passes
  both with native SIMDe and `SIMDE_NO_NATIVE`, and Linux x64 with
  `-march=x86-64-v3 -mfma` passes with the baseline flags enforced.

## 2026-12-27 big-layout external drum descriptor level

- Fixed loud big-layout (SXGMU1KX.TBL/UPCM) shared-kit cymbals such as Ride 1:
  `NativeEngine` applied `drum_descriptor[2]` only to internal `legacy_drum_voice`
  keys. MU1000/MU128 drum keys converted to external pre-voices carry their
  base level in `element[55] * prevoice_id / 99`; `sub_377B6` then still
  multiplies by the per-key descriptor level `(descriptor[2] + 1) >> 7` in XG
  drum mode. External drum keys now apply the same descriptor factor instead
  of staying at full element volume. Added a synthetic big-layout ext-drum
  regression (`sxg_engine_alloc_tests`) comparing levels 127 and 64.
- Verification after this fix: Windows x64 and x86 Release ctest 5/5, Linux
  x64 PVL reference hash and synthetic ext-drum level test pass.

## 2026-12-27 XG SysEx command audit and enables

- Added [`docs/12-xg-sysex-ledger.md`](12-xg-sysex-ledger.md) as the single
  command-by-command ledger for every SysEx command in the Studio4All XG
  reference pages (`main91`–`main96`): System, Multi Part, Drum Setup,
  Reverb/Chorus, Variation, and the optional SW60XG/A/D rows.
- XG SysEx program/bank selection (`08 NN 01/02/03`) is now authoritative
  across the plugin/player path:
  - `PluginRouter` tracks XG part bank MSB/LSB, receive MIDI channel, and
    Receive Bank Select from SysEx, including part-number-to-channel mapping,
    and resets routing/VL playback for every reset kind (`is_reset_sysex`:
    XG System On, XG All Parameter Reset, GM On/Off, GM2 On, GS Reset,
    TG300B On) instead of the previous three-message subset. Original
    `CompositeEngine` mirrors this routing for reference playback.
  - SysEx-selected VL bank 81/LSB 112/program 21 on part 2 plus assignment
    `70 00 00 02` renders bit-identically to CC0=81/CC32=112/PC 21 in both
    `PluginRouter` and the original VxD composite (`vl_sysexbank` vs
    `vl_ccbank` SHA-256 identical per engine).
  - `PartState`/`Sgp2Engine::Part` track `bank_from_sysex` and
    `sysex_program_locked`: Bank Select receive-disable no longer overrides
    SysEx-selected banks, stale note-on bank/program arguments cannot undo
    them, and a later MIDI PC keeps the SysEx bank until an accepted CC0/32
    bank select arrives.
  - The XG/GM channel-10 default-drum reservation now applies to Bank Select
    CC only; XG SysEx part bank/program selection (`08 09 01/02/03`) selects
    the melodic patch on part 10 just like VST/original, while CC bank select
    remains on drums.
- GM1 mode now ignores NRPN as well as Bank Select (VST/original match):
  GM On clears receive switches 37/40; NativeEngine hard-ignores NRPN in GM1
  even if re-enabled; SysEx part bank/program selection and SysEx
  re-enabling Bank Select (`08 NN 40 01`) still work. SGP2 mirrors the reset
  defaults/state flags.
- Verified with VST/original/native differential MIDI probes and Catch2
  regressions: `NativeEngine XG SysEx program selection is authoritative`,
  `NativeEngine XG SysEx bank selection enables channel 10 melodic part`,
  `NativeEngine GM mode ignores NRPN and Bank Select CC`,
  `SGP2 XG SysEx program selection is authoritative`,
  `PluginRouter routes VL bank selected via XG SysEx identically`,
  `PluginRouter honors SysEx resets and receive-switch enables`; Release
  `ctest` 5/5 passed. Optional Part EQ/HPF and SW60XG A/D rows documented as
  ignored/not applicable after VST/original probes.

## 2026-12-29 plan: hacked S-YXG50 VST ROM banks and MU Basic map toggle

Goal: add native metadata/wave-ROM support for the modified S-YXG50 VST
packages without regressing `NativeEngine`, `Sgp2Engine`, or the classic /
SXG-Create-NF big-table paths:

- `Yamaha Tyrus/S-YXG2018RU/S-YXG2018RU.bin` + `.smp`
- `Yamaha Tyrus/TyRUS2020/TyRUS.bin` + `.smp`
- `VampireXG/Vampire.bin` + `.bsm`
- `Ymf-724m-88khz/YmF-724m.bin` + `.smp` (same family, smaller classic-like table)
- `YmF-7x4-final` and embedded-wave variants: inspect after the first four

Format findings (from DLL diff + metadata validation; reference renders with
the 32-bit `sxg_vst_play` succeed for all four banks):

- Header: same 100-byte header and 17 LE32 section sizes; `0x1F` bit 0 is set
  on all four banks (no stage-1 encryption), bit 7 is embedded-wave.
- All four use big-layout 16-byte sample records: `A`/`B` are BE24 at
  `+3`/`+6`, anchor is BE32 at `+9`, format byte is at `+0x0D` (bit 7 =
  8-bit), keys at `+0x0E/+0x0F`. Vampire anchors are 16-bit sample frames and
  are doubled by the DLL; the other three store byte anchors.
- Wave files are plain PCM: signed 16-bit LE and unsigned 8-bit (Vampire has
  two 8-bit records). Registry/INI loader skips the stage-1 transform and the
  MMX/SSE sample readers clear the `^0x5C`/`-0x8000` constants.
- Pre-voice tables: RU/YmF keep classic 16-bit selectors; SXGMU1KX/TyRUS/
  Vampire use 32-bit LE byte offsets from section 13 (`sec13+sec14` area).
  RU expands sections 11/12 to 256x128 entries. TyRUS/Vampire sandwich names
  and headers in section 16; only section-15-reachable records are samples.
- Elements: RU/YmF/classic = 78 bytes; TyRUS/Vampire = 79 bytes with 16-bit
  wave index `element[0] | element[0x4E]<<8`. TyRUS/Vampire trim sample `A`
  with `(element[75]<<8) | element[76]` (classic: `<<7 + element[76]`).
  Vampire pre-voice header byte 1 is an element count, not a flag bitmask.
- Sample index: classic 16-bit record offset; RU/YmF 16-bit byte offsets;
  TyRUS/Vampire 32-bit byte offsets (0 = unused); SXG-Create-NF big retains
  its 3-page 768-multisample table.
- Drum descriptors: RU A=BE24@+19/B=BE16@+22/C=BE32@+24, fmt=16; YmF
  A=BE16@+19/B=BE16@+22/C=BE32@+23/fmt@+27; TyRUS A/B/C=BE24@+18/+21/+24;
  Vampire same with C*2. TyRUS/Vampire root key moves to descriptor +0x0A
  and all their drum keys are external voices through section 6 (TyRUS u32
  table indexed by descriptor[17]; Vampire LE16 index at +0x10 with 0xFFFF
  internal marker). RU/YmF keep classic root key at +0x12.
- MAP2 appendix (SXG-Create-NF Full tables) already carries MU Native / MU
  Basic rows; add a toggle that swaps sections 0..3 and 7..10 reads to the
  appendix rows (`+0x08` drum maps, `+0x208` bank maps, default bit at `+4`).

Stages (commit each separately, local only):

1. Ledger + format notes (this entry).
2. `Metadata` layout model and variant wave decode (`sxg_rom.*`), plus
   reachable-only sample ranges so names/gaps in section 16 are not treated
   as samples.
3. `find_prevoice` / `find_drum_ext_voice` / `prevoice_element` /
   `find_sample_record` + `NativeEngine` drum descriptor/pitch/stride
   handling (`sxg_voice.*`, `sxg_engine.*`).
4. Frontends (`sxg_native_tool` layout/reporting + `rom-decode variant`,
   `sxg_native_play`, plugin/WASM bank loading) and native tests.
5. MU100Native / MU Basic voice-map toggle (engine API, config key, CLI
   switch, tools) with synthetic MAP2 tests.
6. Real-bank A/B renders against the four variant VST DLLs; fix
   discrepancies; update `docs/04-wave-rom.md`, `docs/07-emulator-cli.md`,
   this ledger; final local commits.

Stretch: keep the canonical `WaveBank` loading path shared so all S-YXG50
derived banks load through the same native metadata descriptors, and assess
whether SGP2 can consume the same canonical bank without changing its synth
semantics.

## 2026-12-29 status: hacked VST ROM banks implemented and MU Basic toggle

Stages 2-6 of the plan are implemented for `S-YXG2018RU`, `TyRUS`,
`Vampire`, and `YmF-724m`; commits are local only (no push).

- Core ROM support (`native/sxg_rom.*`, `native/sxg_voice.*`,
  `native/sxg_engine.*`):
  - `RomLayout` detection by magic (`S-YXG2018`, `TyRUS`, `Vampire`,
    `YmF-724`); classic/SXG-Create-NF big paths retained. Variant record
    parsing uses BE32 anchors (`+0x09`), format `+0x0D`, Vampire anchor ×2.
  - Variant pre-voice lookup handles 16-bit selector tables (RU/YmF) vs
    32-bit byte-offset tables (TyRUS/Vampire), 78/79-byte elements, and
    Vampire's element-count header byte. 16-bit wave indices
    (`elem[0]|elem[0x4E]<<8`), direct offset sample tables, and wide pitch
    trim are implemented. TyRUS/RU zero offset semantics are preserved.
  - Variant sample-region discovery walks only section-15-reachable chains
    plus internal section-5 drum descriptors, avoiding TyRUS/Vampire section-16
    strings/gaps. Vampire 8-bit ranges get `0x80` centering; TyRUS 16-bit
    regions are bitwise-inverted to match the patched DLL's `~word` reader
    polarity. RU/YmF zero-offset record chains are included.
  - `decode_drum_sample_record()`/`is_internal_drum_descriptor()` implement
    RU/TyRUS/Vampire/YmF drum descriptor fields, root keys, external voice
    tables, and big-layout ext-drum voices.
  - MAP2 appendix parsing adds default-map byte, drum/bank row offsets and
    the shared MSB 48 row. `metadata_map_byte()` swaps sections 0..3/7..10
    for MU Basic; `NativeEngine::set_mu_basic_voice_map()` switches the map
    and re-resolves active programs. `MUBasic` config key and
    `--mu-basic`/`--mu-native` (player/tool) plus `prevoice --basic` are
    wired.
- Frontends/tests:
  - `sxg_native_tool rom-info` reports `layout` and MAP2 defaults;
    `rom-decode` accepts `variant`; `native-render` accepts MU map flags.
    `sxg_native_play`, `sxg_plugin_core`, and `sxg_wasm` benefit from the
    shared loader; plugin/player config reads `MUBasic`.
  - Synthetic tests added in `tests/engine_alloc_test.cpp` for all four
    layout lookups, Vampire element count/anchor scaling, drum descriptor
    decoding, variant wave conversion/polarity, and MAP2 native/basic map
    switching. `tests/config_test.cpp` covers `MUBasic`.
- Verification after the final edits:
  - `ctest --test-dir build-win -C Release` 5/5 passed.
  - Probe renders (`smoke.mid`, program 0, 0.4 s onset, signed correlation
    at native latency 171) against the four 32-bit variant VST DLLs:
    YmF `+0.9988`, S-YXG2018RU `+0.9988` (per-channel RMS within 1%),
    TyRUS `+0.9958` (polarity fix verified), Vampire `+0.9871`.
  - Vampire residual: dual-element presets show higher native level and a
    longer tail vs VST, traced to the existing element-envelope/delayed-decay
    approximation (`elem[73]/[74]` paths, already marked PARTIAL in the AWM
    amplitude-envelope ledger row), not to variant ROM lookup. Single-element
    Vampire program 10 matched VST waveform at 0.998.
- Documentation updated: `docs/04-wave-rom.md` now has a format inventory
  table, MAP2 appendix table, and hacked-variant offset tables;
  `docs/07-emulator-cli.md` documents `MUBasic`, `--mu-basic/--mu-native`,
  `prevoice --basic`, and variant pair support.
- Stretch assessment: all S-YXG50-derived banks share the canonical
  `Metadata`/`WaveBank` NativeEngine path; SGP2's UTG VPRM parser and
  zone/parameter-tree semantics would require a separate translation layer to
  consume those banks, so engine selection stays auto-detected. `YmF-7x4-final`
  ships only a self-contained `YmF-724-F.dll`/`.exe` without a `.bin`/`.smp`
  pair; the `Ymf-724m-88khz` pair is supported.
- User follow-ups recorded in the active TODO list: troubleshoot VL SysEx
  program change from init (`D:/Downloads/vlSysexProgramChange.mid`), produce
  full waveROM/metadata offset/description/status documentation, and work
  through `sxg_decomp` issues #3 and #19 when done.

## 2026-12-29 VL SysEx program-change from-init check

- `D:/Downloads/vlSysexProgramChange.mid` was rendered from a fresh state in
  `sxg_native_play`, WASM, `PluginInstance` and the original composite, with
  and without XG/GM/GS reset prefixes and with variant ROM banks. The exact
  sequence (early base-XG note on part 0; `08 00 07 00` + bank 81/LSB 112/
  program 26 XG SysEx; assignment `70 00 00 00`; later part-0 notes) selects
  program 26 on PVL: post-SysEx output is silent with `--no-pvl`, bit-identical
  to CC0=81/CC32=112/PC26, and native vs original WDM+PVL correlation is 0.999
  at lag -1. No native routing or PVL program-selection defect remains in
  these paths.
- Found and fixed an original-composite init defect: `Impl::configure()` did
  not initialize router defaults, leaving `part_rcv_channel` all zero and
  `bank_select_receive` false until a reset SysEx. CC-selected VL banks from
  init now work and match SysEx selection bit-for-bit (`vl_cc_after` vs
  `vl_sysex`: max sample difference 0).
- Added regression `PluginRouter selects a part-0 VL program from init via XG
  SysEx`; verified Release `sxg_plugin_tests` and the full local ctest suite.

## 2026-12-29 issue #19: NativeEngine CC72=0 is a finite release, not a voice kill

- Root cause of the distorted/silent tiny-note repetitions with CC72=0:
  `NativeEngine::release_voice()` treated `release_time == 0` as an immediate
  `deactivate_index()`, discarding the voice before any release envelope ran.
  Driver `sub_3C2CC` has no such bypass: CC72=0 takes the negative-delta branch
  (`element72 + 32`, clamped to 55) and produces a finite release parameter.
  Removed the special case; Note Off now always calls `apply_release()` with the
  mapped rate.
- Reference check: repeated-tick probe with CC72=0 (piano PC0, harmonica PC23)
  went from native RMS 1.5/0.0 vs original 103.4/25.9 to 71.0/14.8 (remaining
  gap is same-block note dispatch/attack edge, no longer hard silence); long
  note and CC72=64/127 release shapes remain matched to original WDM/VST.
- Verified CC73 extremes against `sub_3C1E1`: below-64 halving, above-64
  `kAttackCurve` clamp, and `attack == 0 -> 4` already match the decompiled
  reference; SGP2.OLD CC72/73 long-note probes (PC0/PC23) stay at corr
  0.998-1.000 across values 0/32/64/96/127.
- Added regression `NativeEngine CC72=0 keeps a finite release envelope`.

## 2026-12-29 issue #3 review: preset accuracy comments

- C5 wind-chime drum release was already fixed in `c63c638b44`; no regression
  found in the current engine.
- `NativeEngine` Bank 101/0 PC 113 AsianBel now matches both references:
  probe note 60 against S-YXG50 VST at latency 171 gives corr 0.9986 and
  against original WDM driver at lag 1 gives corr 0.9963 (RMS 414 vs 437 vs
  422). No pitch-layer defect reproduced after the current prevoice/lookup
  work.
- SGP2 GS Bank 69/0 PC 99 DigiBell (GS variation 69 falls back to bank 119/0
  PC 99 voice 509): dry onset corr 0.995, RMS 225 vs 221 against SGP2.OLD;
  normal Note Off, CC123 All Notes Off, and CC120 All Sound Off all follow
  the SGP2.OLD release/hard-stop split. The earlier high-release reverse-ramp
  symptom is not reproducible after the amplitude-EG slope/LFO fixes.
- Analog Kit cymbals/hi-hats: `NativeEngine` matches original WDM tails within
  the normal 0.87-1.06 RMS ratio over 0.2-1.0 s (e.g. splash note 55 native
  52.2 vs WDM 54.2 with effects, 22.3 WDM no-effect vs VST 29.2), so the
  extra tails are the known VST-vs-WDM effect/cadence residual rather than a
  sample-decode or one-shot release bug. SGP2 Analog Kit drum probes likewise
  stay within ~5-15% of SGP2.OLD early level and decay shape.
- Remaining issue #3 items are perceptual/preset-specific (filter-baked
  transient and VST-effect-tail calibration), not deterministic state bugs;
  leave the GitHub issue open for the next audio sweep.

## 2026-12-30 issue #3 items 2/4 and issue #19 follow-up

- **SGP2 DigiBell filter/attack transient (DONE):** the reference SGP2 sample
  reader is a linear 16-bit interpolation of adjacent frames with the 15-bit
  phase fraction (the `pmaddwd` path in `sub_299B0`/`sub_2AA94`), not a cubic
  kernel. `Sgp2Engine::sample_at()` now uses that linear interpolation instead
  of Catmull-Rom, and `kSgp2BaseOutputGain` was recalibrated `0.8 -> 0.824`
  against SGP2.OLD dry windows. GS Bank 69/0 PC 99 DigiBell note 48/60/84
  probes now match SGP2.OLD RMS within `0.988-1.005x` and spectral centroid
  within `2-4 Hz` (previously +1.5-2% centroid and a consistent ~3% level
  deficit). CC74 cutoff sweeps (0/32/64/96/127) match the reference centroid
  within 1-2%.
- **SGP2 All Notes Off same-block STOP (DONE):** SGP2.OLD drops voices whose
  Note On and CC123 All Notes Off arrive in the same render block before any
  samples are rendered. `Voice::rendered` now tracks whether a voice reached a
  render block; `all_notes_off_part()` clears unrendered voices instead of
  starting a release tail. DigiBell short-hold STOP probes (`h0/h5/h10` ticks)
  now render exact silence like SGP2.OLD (previously an ~231 RMS release blip);
  held-note CC123 tails stay within 1-5% of SGP2.OLD. Added regression
  `SGP2 All Notes Off before first render drops the pending voice`.
- **Analog Kit cymbal/hi-hat tail excess vs VST (DONE):** `NativeEngine`
  defaulted to the original WDM mode-2 fixed-point effect chain, which is not
  the VST gold reference and produced 1.7-3.7x longer 0.5-1.0 s tails on
  Analog Kit drum notes. NativeEngine now defaults to the mode-1 x87/float
  effect chain matching S-YXG50 VST; the mode-2 chain remains selectable via
  `set_mode2_effects_enabled(true)` for WDM fixed-point parity work. Analog Kit
  note 38/40/51/55/59 0.5-1.0 s tails moved from `20.7/15.6/37.8/52.2/39.6`
  RMS to `6.9/6.0/13.9/21.2/16.8` against VST `5.6/4.6/18.9/29.2/23.1`
  (heavy distortion in Oxygen.mid no longer exposes the long mode-2 reverb
  tail).
- **Issue #19 release parameter dispatch (DONE):** `NativeEngine::release_voice()`
  now uses the actual driver release command paths instead of hand-built
  envelope fields: release indices below `0x60` call `apply_voice_param()` for
  parameter 1280 (`release_index | 0x80`) and 1281 (`0xFF`), including
  `sub_16858`'s stage-dependent target/rate snapshot; indices at/above `0x60`
  (CC72=0 for DigiBell/piano elements) apply the   `sub_16D60` spare-tail field
  snapshot (`target0/1 = current`, `rate0/1 = silence`) and clear the 128-frame
  pending-start delay so the tail renders immediately like the driver spare
  loop. The CC72=0 tiny-note probe pre-render voice state now matches the
  original driver field-for-field, and the regression checks the exact fields
  and zero pending delay. CC73 attack extremes remain matched to `sub_3C1E1`
  (CC73=0/32/64/96/127 probes within a few percent of WDM/VST RMS).

## 2026-12-31 issue #12 SGP2 loudness audit (DONE)

- **No EQ or limiter in SGP2.OLD's VST output path.** The reference chain
  render (`sub_1002EEB0`/`sub_1002EF60`) zeroes the 3584-byte seven-slice mix
  buffer, runs the voice mixer (`sub_10036B00` -> linear bus sum
  `sub_10037B40`) and Effect1 (`sub_1003E200`), then hands the buffer to the
  output converter (`sub_1004B8D0`/`sub_1004B920`). The converter applies a
  fixed gain ramp (`sub_1004B7E0`, initialized to 1.0; its setter is not
  called in the VST path) and writes unclipped floats (`sub_1004BB40` /
  `sub_1004BDE0`/`sub_1004BE50`); hard ±32768 clipping exists only in the
  int16 helper paths (`sub_1004B970`/`sub_1004BA40`), which
  `processReplacing` does not use. The voice mixer is a linear sum; there is
  no dynamics stage or output EQ. Reference-vs-native probe checks agree:
  octave-band ratios stay within ±0.1 dB for piano/bass/drum notes 24-84 and
  for 4-32 voice chords, and RMS ratios stay at 1.000 across velocities
  16-127, chord sizes 4-32, and XG/GS master volumes 16-127. The S-YXG2006LE
  "bass" character is in its ROM/voice setup, not an output EQ.
- **Real cause was a static gain calibration.** The reference voice/output
  pipeline's fixed-point levels normalize to an effective voice gain of 4.0
  (its float output converter runs at chip gain 1.0 with a fixed `/8192`
  scale, and the path has no dynamics or EQ). `Sgp2Engine` carried
  `kSgp2SetupGainScale = 4.85` plus an empirical
  `kSgp2BaseOutputGain = 0.824` (effective 3.9964, 0.09% low, producing the
  residual reference/native ~1.0008 RMS ratio). Folded the calibration into
  `kSgp2SetupGainScale = 4.0` and removed the post-mix multiplier, so base
  voices/sends are scaled exactly like SGP2.OLD while external PVL/SG bus
  planes keep their NativeEngine calibration.
- **Verification after the final edit:** `sxg_sgp2_tests` (1944 assertions/46
  cases) and `sxg_plugin_tests` (11111 assertions/8 cases) pass; SGP2 dry
  probe RMS ratios reference/native are 0.99990-0.99999 on program 0 notes
  24-84 and program 33 basses (was 1.00044-1.00079).
