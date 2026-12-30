# XG specification implementation audit (one-pager)

Audit of every feature class in both supplied Yamaha XG specifications against
the current native tree. `N` = `NativeEngine` (`native/`, final deliverable);
`S` = `Sgp2Engine` (S-YXG2006LE backend); `R` = plugin router (XG part/SysEx
bank and receive-channel routing for PVL/SG). The original S-YXG50 WDM driver
and VST (`S-YXG50.dll`) remain the behavioral gold standard: items marked
**OPT (driver parity)** are optional in the specs and intentionally ignored
because the reference ignores them (probes recorded in `12-xg-sysex-ledger.md`
and `13-gm-gs-xg-sysex-ledger.md`).

**Documents audited**

- `D:/Downloads/xg_spec.pdf` — *Format Specifications ver. 1.26* (1996, 52 pp.):
  overview pp.1–5; MIDI pp.6–16; effect map/parameter list/tables pp.17–28;
  effect defaults and parameter-change tables pp.29–35; melody/drum maps and
  drum defaults pp.36–51; bank expansion p.52.
- `D:/Downloads/XGspec2-00e.pdf` — *XG Specifications v2.00* (2001, 237 pp.):
  overview/extensions pp.1–6; tone-generation model pp.7–14; MIDI
  pp.15–55; issues pp.56–57; Attached Charts 1–11 pp.58–237 (effect map,
  effect parameter list/tables/defaults, parameter addresses, melody/rhythm
  voice maps, drum-setup defaults, voice-extension methods, bank-MSB
  categories).

**Status key:** DONE = implemented/wired; PARTIAL = implemented with listed
gap; STORED = parsed/stored, no audio effect (reference parity); OPT =
optional/non-S-YXG50 feature, ignored or unimplemented; N/A = no matching
subsystem; GAP = spec requirement absent in both engines unless noted.
Audio-residual caveats for features marked DONE are tracked in
`09-effect-parity-validation.md` and `08-progress-ledger.md`.

## 1. Tone-generation model, voice/drum data

| Spec feature (pages) | N | S | Notes |
|---|---|---|---|
| 16-part model, receive-channel broadcast, per-part banks/program/sends/level/pan (v2 pp.7–14; v1 pp.2–5) | DONE | DONE | R follows receive channel and XG SysEx banks for PVL/SG. |
| Pitch: note/velocity, bend, MW/CAT/PAT/AC1/AC2 matrices, master tune/transpose, note shift, detune, fine/coarse tune, scale tuning, portamento, pitch EG (v2 pp.9–14, 36–49; v1 pp.6–9, 32–33) | DONE | DONE | Portamento curve and pitch-EG tick machines ported. |
| Filter: LPF cutoff/resonance, velocity/CC/NRPN/controller matrices, filter EG (v2 pp.11–14; v1 pp.8–11) | DONE | DONE | Residual EG/decay timing deltas only. |
| Optional HPF and part/drum EQ (v2 pp.12–14; Table 3-7, Charts 5/8–9) | OPT | OPT | Ignored: original/VST probes show no audio effect. |
| Amplitude/AEG/LFO: velocity sense, CC7/11, controller amp matrices, AEG notes/decay, vibrato and LFO delay/matrices (v2 pp.10–14; v1 pp.7–12) | DONE | DONE | N residual delayed-decay timing noted in ledger. |
| Volume/pan/routing: master volume/attenuator, part volume, dry level, pan/drum pan, sends, reverb/chorus/variation returns, system vs insertion variation routing (v2 pp.7, 13–14; v1 pp.7–10, 17–18) | DONE | PARTIAL | N: attenuator/dry level state-only (driver parity); S: no variation audio chain (routing/sends stored). |
| Melody/rhythm voice maps, bank expansion/categories, drum defaults (v1 Tables 1–2 pp.36–51, p.52; v2 Charts 6–11 pp.104–237) | DONE | DONE | Data-driven from shipped S-YXG50 metadata/ROM; v2 extra banks, voices and kits absent from the ROM are OPT/silent. Drum defaults and overrides (below) use the same descriptors. |

## 2. Channel messages, controllers, RPN/NRPN (v1 pp.6–13; v2 pp.16–27)

| Feature | N | S | Notes |
|---|---|---|---|
| Key On/Off, Rcv Note, note/velocity limits, Same-Note Assign 0/1/2, oldest-instance key-off, key-on voice-stealing priority (v2 pp.16, 34–35; v1 p.6, 34) | DONE | DONE | Oldest active instance released on Note Off; matches spec recommendation. |
| Program Change, Bank Select MSB/LSB (incl. defaults, delayed apply, bank-0 LSB and drum-kit fallbacks, silent unsupported banks), drum-setup reset on PC (v1 pp.6–7, 32–34; v2 pp.16–19, 33–35) | PARTIAL | PARTIAL | Bank/program/fallback/kit reset work; §3.1.2 part-mode revert-to memory (Drum Setup 2 after XG On for parts ≠10) is not tracked; N PC reset clears setup 0/shared only, not extra tables 1–7. |
| Pitch Bend, Channel Aftertouch, Polyphonic Aftertouch (default inert, receive switches, controller widths) (v1 pp.6, 13; v2 pp.16–17) | DONE | DONE | CAT/PAT default widths zero/centered; Rcv switches enforced. |
| CC0/32 bank, CC1 mod, CC5 porta time, CC6/38 data entry, CC7 volume, CC10 pan, CC11 expression, CC64 hold1, CC65 portamento, CC66 sostenuto, CC67 soft pedal, CC71 resonance, CC72 release, CC73 attack, CC74 brightness (+ CC75 decay, CC76–78 vibrato rate/depth/delay) (v1 pp.6–11; v2 pp.18–23) | DONE | DONE | CC75–78 are GM/GS extensions; all applied live where applicable. |
| CC84 Portamento Control (v1 p.9; v2 p.23) | DONE | PARTIAL | N selects source key; S only resets the portamento source. |
| CC91/93/94 send levels (v1 p.10; v2 p.23) | DONE | PARTIAL | S: CC91/93 applied; CC94 explicit no-op (no variation chain). |
| CC96/97 data increment/decrement, CC98/99 NRPN selectors, CC100/101 RPN selectors (v1 pp.10–11; v2 pp.24–26) | DONE | DONE | Data byte ignored for 96/97; RPN/NRPN selectors mutually cancel. |
| Channel mode CC120 all sound off, CC121 reset all controllers, CC123 all notes off, CC124/125 omni off/on, CC126/127 mono/poly (v1 p.12; v2 pp.26–27) | DONE* | DONE* | GAP: CC121 retains RPN/NRPN selector/data (spec lists RPN reset); CC126/127 ignore value byte (driver parity vs spec 0–16 condition); OMNI ON is same as All Notes Off per spec. |
| RPN 00 00 pitch-bend sensitivity, 00 01 fine tune, 00 02 coarse tune, 7F 7F null (v1 p.11; v2 pp.25–26) | DONE | DONE | RPN 00 03/04 tuning program/bank explicit no-op; RPN 00 05 (GM2 modulation sensitivity, driver extension) DONE in N, no-op in S. |
| NRPN 01 08/09/0A vibrato, 01 20/21 filter, 01 63/64/66 EG (v1 p.11; v2 p.24) | DONE | DONE | v2 optional NRPN 01 24/25/30–3F part HPF/EQ are OPT no-ops (driver parity). |
| Drum NRPN 14–1F filter/EG/pitch/level/pan/sends (v1 p.11; v2 pp.25) | DONE | DONE | Optional drum NRPN 24/25/30–3F/40/41 HPF/EQ/velocity-sense are OPT no-ops. |

## 3. System Exclusive (v1 pp.13–16, 30–35; v2 pp.27–55, Chart 5 pp.97–103)

| Message/feature | N | S | Notes |
|---|---|---|---|
| XG System On `00 00 7E` (v1 p.13; v2 p.31) | PARTIAL | PARTIAL | Reset works, but classifier dispatches it as reset for any data byte (spec: accept only `00H`); master tune is reset to 0 rather than preserving latest MIDI Master Tuning/panel value (§4.1); reset-to-default matches original/VST probes. |
| All Parameter Reset `00 00 7F` (v1 p.30; v2 p.32) | PARTIAL | PARTIAL | Restores XG defaults; same missing `data==00H` guard (nonzero data reset accepted). |
| System data: Master Tune `00 00 00`, Master Volume `04`, Master Attenuator `05`, Transpose `06`, Drum Setup Reset `7D n` (v1 pp.30–31; v2 pp.30–31, 97) | DONE | DONE | Nibble master tune ignores nibble 0/clamps ±102; attenuator is state-only/audio-inert (driver parity); `7D` supports tables 0–7. |
| Multi Effect Data `02 01`: reverb/chorus/variation type (2 bytes), 16 parameters, return/pan/sends, connection/part, control depths, defaults (v1 pp.17–32; v2 pp.32–33, 58–98) | see §4 | see §4 | Shared Effect1 parser; all page-39 types/params wired in N. |
| Multi EQ `02 40 00–14` (optional) | OPT | OPT | Ignored (original WDM/VST probe bit-identical with/without EQ). |
| Insertion Effect (Effect2 `03 nn 00–25`, multiple insertion-only chains; optional) | OPT | OPT | Not in S-YXG50 driver; variation insertion mode is implemented under Effect1 in N. |
| Display Data `06/07` (optional) | OPT | OPT | Not implemented. |
| Multi Part `08 nn 00–6E` (v1 Table 3-7; v2 §3.2.1.7/Chart 5 pp.99–101) | see §5 | see §5 | All v1.26 fields implemented; v2 optional additions excluded. |
| AD Part `10/11/12 pp` (external input, optional) | N/A | N/A | No S-YXG50 audio-input subsystem. |
| VL part `09 pp 00–16`, PLG plugin `70/71` (optional) | OPT | OPT | Not implemented via XG parameter table; PVL/SG playback uses the separate VxD/plugin router path. |
| Drum Setup `3n rr 00–0F` (v1 Table 3-9 p.35; v2 pp.49–53, 102) | DONE | DONE | Pitch/level/alt-group/pan/sends/key-assign/rcv-note/filter/EG overrides; optional `20–2D` EQ, `40` output select, `50/51` HPF, `60/61` velocity sense, `70` source kit are OPT. |
| Yamaha MIDI Master Tuning `43 1n 27 30 00 00 mm ll cc` (v1 p.14; v2 pp.53–54) | PARTIAL | PARTIAL | Driver-quirk interpretation `clamp(16*d0+d1, 28, 228)` at 1-cent steps; full 14-bit `100/8192`-cent resolution is not implemented. |
| Parameter Request `3n` / Dump Request `2n` / System Information `01 00 00` (optional) | OPT | OPT | Not implemented (no MIDI OUT). |
| Bulk Dump `0n 4C` for System/Effect1/Multi Part/Drum Setup (v1 p.16; v2 pp.28–29) | PARTIAL | PARTIAL | Payload applied per block; checksum not verified and byte count not strictly validated; QS300 `4B` payload retained in N only. |
| GM System On `7E 7F 09 01`, XG Parameter Change `43 1n 4C`, Universal Master Volume `7F 7F 04 01 ll mm` (v1 pp.14–15; v2 pp.54–55) | DONE | DONE | GM2 On/Off, realtime fine/coarse, GPC and MTS scale also accepted beyond these specs. |
| "SysEx not accepted if Rcv System Exclusive is OFF" (v1 p.15) | GAP | GAP | No receive-enable state; SysEx is always accepted (matches S-YXG50). |
| Multibyte Parameter Change short-message rejection (v2 p.28) | DONE | DONE | Implemented handlers check required byte count (master tune 4, type 2, detune 2, etc.). |

## 4. Effects detail (v1 pp.17–29; v2 pp.32–33, 56–57, Charts 1–4 pp.58–96)

| Feature | N | S | Notes |
|---|---|---|---|
| Reverb types: v1.26 map (00 off; 01 Hall 1/2; 02 Room 1–3; 03 Stage 1/2; 04 Plate; 10 White Room; 11 Tunnel; 12 Canyon; 13 Basement) | DONE | DONE | All page-39 types map to driver internal types 1–18 and kernels. |
| Reverb types added in v2 (Large/Medium Hall, Warm/Woody Room, Rich/GM Plate, Room S/M/L, Hall M/L, etc.) | OPT | OPT | Not in S-YXG50 driver tables; unmapped -> No Effect. |
| Chorus types: v1.26 map (41 Chorus 1–4 incl. 03–08 extensions; 42 Celeste 1–4; 43 Flanger 1–3; 44 Symphonic; 48 Phaser) | DONE | DONE | Page-39 mappings and extension LSBs wired. |
| Chorus types added in v2 (GM Chorus 1–4, FB Chorus, GM Flanger, Ensemble Detune, etc.) | OPT | OPT | Unmapped -> off in N/SGP2 maps. |
| Variation types: v1.26/page-39 set (01–0B halls/rooms/stage/plate/delays/ER/gate/reverse; 14 Karaoke 1–3; 40–4E chorus/celeste/flanger/symphonic/rotary/tremolo/autopan/phaser/distortion/overdrive/amp-sim/3-band EQ/2-band EQ/auto-wah) | DONE | STORED | N: all 42 page types map to driver kernels (residuals in `09-effect-parity-validation.md`); S: parameters stored, no variation audio chain. |
| Variation/add-on types added in v2 (Tempo Delay/Cross, 2-Way/Dual Rotary, Ensemble, Ambience, Vocoder/Harmony variants, Lo-Fi, Distortion+Delay/Tempo combos, V-Distortion, V-Flange, Multi-Band Comp, Dynamic Filter/Flange/Phaser/Ring, Slice, Isolator, Low Resolution, Turntable/Scratch, Vibe Vibrate, 3D Manual/Auto, etc.) | OPT | OPT | Not in S-YXG50 driver; unknown non-zero variation types map to THRU in N; stored per Effect1 parser in S. |
| Effect parameters, clamps, defaults (Charts 2–4; v1 pp.19–29): Dry/Wet, connection/part, control depths MW/Bend/CAT/AC1/AC2, optional params 11–16 | DONE* | PARTIAL | N reaches feature parity for supported types; GAP: re-sending the same effect type does not reinitialize parameters to type defaults (v2 §3.2.1.3); v2 CBC1/CBC2 control-depth addresses are OPT; S stores Effect1 block and renders reverb/chorus only. |
| Type substitution rules (unsupported MSB -> No Effect/Thru; LSB fallback to basic block, v2 p.32) | DONE | DONE | Unknown variation -> THRU; unsupported reverb/chorus -> off/basic. |
| Multi EQ, insertion-only effects, and insertion chaining rules (v2 §4.2 p.57) | OPT / PARTIAL | OPT / STORED | System/insertion variation connection+part routing DONE in N; multiple insertion-only blocks (Effect2) OPT/not implemented; S stores variation settings without audio. |

## 5. Multi Part parameter detail (`08 nn`; v1 Table 3-7 pp.32–34; v2 §3.2.1.7 pp.33–49, Chart 5 pp.99–101)

Both engines reset all 16 parts to the Table 3-7 defaults (including part 10
element reserve 0 / Bank MSB 7F / part mode 2, CC76/77/78 = 40H, and velocity
limit low 00H) and mirror the values in the raw XG multipart state.

| Addresses | Feature | N | S |
|---|---|---|---|
| `00` | Element reserve (spec 0–32; driver observed clamp 0–64, sum ≤512) | DONE | DONE |
| `01–03` | Bank Select MSB/LSB, Program Number (SysEx selection authoritative; bypasses Rcv PC/Bank Select) | DONE | DONE |
| `04–07` | Receive channel, mono/poly, same-note key-on assign, part mode (tables 0–7/modes 2–9) | DONE | DONE |
| `08–0E` | Note shift, detune (nibble-packed), volume, velocity sense depth/offset, pan | DONE | DONE |
| `0F–14` | Note limits, dry level (STORED/inert), chorus/reverb/variation sends | DONE | DONE (variation send STORED) |
| `15–1C` | Vibrato rate/depth/delay, filter cutoff/resonance, EG attack/decay/release | DONE | DONE |
| `1D–28` | MW/Bend pitch, filter, amp controls and PMOD/FMOD/AMOD LFO depths | DONE | DONE |
| `30–40` | 17 receive switches (bend/CAT/PC/CC/PAT/note/RPN/NRPN/mod/vol/pan/expr/hold/porta/sostenuto/soft/bank) | DONE | DONE |
| `41–4C` | Scale tuning C…B | DONE | DONE |
| `4D–58` | CAT/PAT pitch/filter/amp and LFO depths | DONE | DONE |
| `59–66` | AC1/AC2 controller numbers, pitch/filter/amp, LFO depths | DONE | DONE |
| `67–6C` | Portamento switch/time, pitch-EG initial level/attack/release level/time | DONE | DONE |
| `6D–6E` | Velocity limit low/high | DONE | DONE |
| v2 additions `70–7B` | Bend pitch low control, filter EG depth, part EQ gain/frequency (optional) | OPT | OPT |
| v2/extension tables | Part HPF, VL part `09 pp`, AD part `10–12 pp`, plugin `70/71`, Display `06/07` | OPT / N/A | OPT / N/A |

## 6. Audit findings (prioritized spec deviations)

1. **Reset gating:** XG System On and All Parameter Reset execute even with
   nonzero data byte (spec: accept only `00H`).
2. **Part-mode memory:** Program Change to/from drum kits does not restore the
   previously used Drum/Drum Setup mode (§3.1.2); XG Reset does not seed the
   spec's virtual Drum Setup 2 revert target for parts other than 10.
3. **Drum setup reset scope:** Program Change clears setup table 0/shared in N
   but not extra setup tables 1–7; `7D n` does clear all 8 tables.
4. **Master tuning:** resets clear master tune instead of applying the §4.1
   "latest MIDI Master Tuning / panel" memory rule; Yamaha `43 1n 27 30`
   uses the driver's nibble/1-cent quirk, not full 14-bit tuning resolution.
5. **CC121:** retains RPN/NRPN selector/data; specs say RPN is reset.
6. **Effect type re-send:** same type written again does not reset parameters
   to the type defaults required by v2 §3.2.1.3.
7. **Optional/unimplemented blocks:** insertion-only Effect2, Multi EQ,
   part/drum EQ+HPF, AD/VL/plugin/display tables, v2-only effect types,
   CBC1/CBC2 depths, Parameter/Dump Request, System Information, and bulk-dump
   checksum validation are OPT/GAP as listed above.
8. **Audio residuals** inside otherwise-implemented effects/envelopes remain
   documented in `09-effect-parity-validation.md` and
   `12-xg-sysex-ledger.md` §7.

## 7. Verification basis

Examined all 52 pages of `xg_spec.pdf` and all 237 pages of
`XGspec2-00e.pdf` (including decoded chart pages), then source-audited
`native/sxg_engine.cpp`, `native/sxg_midi_state.cpp`, `native/sxg_sysex.cpp`,
`native/sxg_sgp2_engine.cpp`, `native/sxg_sgp2_effect.cpp`,
`native/sxg_effect_driver.cpp`, and `native/sxg_variation.cpp`, cross-checked
against `08-progress-ledger.md`, `09-effect-parity-validation.md`,
`12-xg-sysex-ledger.md`, `13-gm-gs-xg-sysex-ledger.md`, and the existing
Catch2 tests. Documentation-only audit; no engine code changed.
