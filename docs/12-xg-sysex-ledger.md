# XG SysEx command ledger

Single-page ledger for every SysEx command in the Studio4All Yamaha XG
programming reference (`https://www.studio4all.de/htmle/frameset090.html`,
pages `main91`–`main96`; `main97` documents parameter value tables only).
Status applies to the current native engine, SGP2 engine, and PVL/SG plugin
router. For the odasan DTM General MIDI Level 2, controller, NRPN, RPN, and
GS SysEx tables, see [`13-gm-gs-xg-sysex-ledger.md`](13-gm-gs-xg-sysex-ledger.md).

## Status legend

- **DONE** — parsed and applied to synth state/audio (including live voice refresh where applicable).
- **STORED** — parsed and stored; reference driver intentionally ignores the audio effect (probe-verified).
- **OPT** — optional MU90/MU100/SW1000XG/SW60XG feature; stored or ignored without audio effect; not an S-YXG50/VST behavior.
- **N/A** — hardware-only A/D or SW60XG mixing feature; no corresponding S-YXG50 subsystem.
- **N/S/R** — NativeEngine / Sgp2Engine / PluginRouter (PVL+SG).
- **N/A in S** — SGP2 has no variation-effect chain; parameters are still accepted into its Effect1 block where applicable.

## 1. XG System parameters (`main91`)

| Message (hex) | Parameter | Range / default | N | S | R | Notes |
|---|---|---|---|---|---|---|
| `F0 7F 7F 04 01 00 XX F7` | Universal Real-Time Master Volume | 0–127 / 127 | DONE | DONE | pass | Uses the second payload byte as the reference does. |
| `F0 43 10 4C 00 00 04 XX F7` | XG Master Volume | 0–127 / 127 | DONE | DONE | pass | Live gain refresh. |
| `F0 43 10 4C 00 00 06 XX F7` | Master Transpose | 40–88 / 64 (-24..+24) | DONE | DONE | pass | Clamped, live pitch refresh. |
| `F0 43 10 4C 00 00 00 0W 0X 0Y 0Z F7` | Master Tune | 0000–07FF / 0400 | DONE | DONE | pass | Nibblized; nibble 0 ignored, clamp ±102. |
| `F0 43 10 4C 00 00 7D 00 F7` | Drum Setup 1 reset | — | DONE | DONE | pass | Resets table 0; `7D 01..07` reset extra tables 1–7. |
| `F0 43 10 4C 00 00 7D 01 F7` | Drum Setup 2 reset | — | DONE | DONE | pass | Resets table 1. |
| `F0 43 10 4C 00 00 7E 00 F7` | XG System On | — | DONE | DONE | pass | Enables XG mode, resets parts/effects; router resets routing/VL playback. |
| `F0 43 10 4C 00 00 7F 00 F7` | All Parameter Reset | — | DONE | DONE | pass | Classified as reset; restores XG defaults; router resets routing/VL playback. |
| `F0 41 10 42 12 40 00 7F 00 41 F7` | TG300B / GS Reset | — | DONE | DONE | pass | GS/TG300B mode; `F0 43 71 7E 09 01 F7` is also accepted as TG300B On. |
| `F0 7E 7F 09 01 F7` | General MIDI On | — | DONE | DONE | pass | GM1: disables Bank Select and NRPN receives; SysEx part selection remains honored; Bank Select can be re-enabled with `08 NN 40 01`; NRPN stays ignored in GM1 (VST-verified). |

Also accepted by the classifier (not on `main91`): GM Off `F0 7E 7F 09 02 F7`,
GM2 On `F0 7E 7F 09 03 F7`, Universal Real-Time fine/coarse tuning, Global
Parameter Control, Universal Real-Time 09/0A, MIDI Tuning Standard scale dumps,
and Yamaha Master Tuning.

## 2. XG Multi Part parameters (`main92`)

Template: `F0 43 10 4C 08 NN LL XX F7` (NN = part 0–15).
Two-byte fields use `LL` and `LL+1`; detune is nibblized (`LL` is 0x09 and
data is `0Y 0Z`).

| LL | Parameter | Range / default | N | S | R / plugin notes |
|---|---|---|---|---|---|
| `00` | Element Reserve | 0–32 (driver 512 pool; sum ≤ 512) | DONE | DONE | — |
| `01` | Bank Select MSB | 0–127 / 0 (part 10 = 127) | DONE | DONE | Router tracks SysEx writes into per-channel VL bank state; SysEx bank selection bypasses the XG/GM channel-10 default-drum policy (VST-verified). |
| `02` | Bank Select LSB | 0–127 / 0 | DONE | DONE | Same; preserves SysEx bank provenance. |
| `03` | Program Number | 0–127 / 0 | DONE | DONE | Locks pending bank/program against stale note-on args until MIDI PC/CC bank select. Router uses bank MSB/LSB to select PVL. |
| `04` | Receive MIDI Channel | 0–15, 16/0x7F off | DONE | DONE | Router maps part→receive-channel for SysEx banking. |
| `05` | Mono / Poly Mode | 0 mono, 1 poly / 1 | DONE | DONE | Hard-stops voices on change. |
| `06` | Same-Note Key On Assign | 0 single, 1 multi, 2 inst / 1 | DONE | DONE | 2 accepted for drum INST key assign. |
| `07` | Part Mode | 0 normal, 1 drum, 2 setup 1, 3 setup 2 (+4–9 extra tables) | DONE | DONE | Tables 0–7 supported. |
| `08` | Note Shift | 40–88 / 64 | DONE | DONE | Live pitch refresh. |
| `09` | Detune (nibbles) | 00 00–0F 0F / 08 00 | DONE | DONE | Converted with original 220 Hz ratio formula. |
| `0B` | Volume | 0–127 / 100 | DONE | DONE | |
| `0C` | Velocity Sense Depth | 0–127 / 64 | DONE | DONE | |
| `0D` | Velocity Sense Offset | 0–127 / 64 | DONE | DONE | |
| `0E` | Panorama | 0–127 / 64 | DONE | DONE | |
| `0F` | Note Limit Low | 0–127 / 0 | DONE | DONE | |
| `10` | Note Limit High | 0–127 / 127 | DONE | DONE | |
| `11` | Dry Level | 0–127 / 127 | STORED | STORED | Reference ignores audio effect. |
| `12` | Chorus Send | 0–127 / 0 | DONE | DONE | |
| `13` | Reverb Send | 0–127 / 40 | DONE | DONE | |
| `14` | Variation Send | 0–127 / 0 | DONE | STORED | SGP2 has no variation chain. |
| `15` | Vibrato Rate | 0–127 / 64 | DONE | DONE | |
| `16` | Vibrato Depth | 0–127 / 64 | DONE | DONE | |
| `17` | Vibrato Delay | 0–127 / 64 | DONE | DONE | |
| `18` | Filter Cutoff | 0–127 / 64 | DONE | DONE | |
| `19` | Filter Resonance | 0–127 / 64 | DONE | DONE | |
| `1A` | EG Attack Time | 0–127 / 64 | DONE | DONE | |
| `1B` | EG Decay Time | 0–127 / 64 | DONE | DONE | |
| `1C` | EG Release Time | 0–127 / 64 | DONE | DONE | |
| `1D` | MW Pitch Control | 40–88 / 64 | DONE | DONE | |
| `1E` | MW Filter Control | 0–127 / 64 | DONE | DONE | |
| `1F` | MW Amplitude Control | 0–127 / 64 | DONE | DONE | |
| `20` | MW LFO Pitch Mod Depth | 0–127 / 10 | DONE | DONE | |
| `21` | MW LFO Filter Mod Depth | 0–127 / 0 | DONE | DONE | |
| `22` | MW LFO Amp Mod Depth | 0–127 / 0 | DONE | DONE | |
| `23` | Bend Pitch Control | 40–88 / 66 | DONE | DONE | |
| `24` | Bend Filter Control | 0–127 / 64 | DONE | DONE | |
| `25` | Bend Amplitude Control | 0–127 / 64 | DONE | DONE | |
| `26` | Bend LFO Pitch Mod Depth | 0–127 / 0 | DONE | DONE | Raw 0..127 depth added to LFO PMOD by `sub_37520`; default 0 leaves pitch bend independent of LFO pitch depth. |
| `27` | Bend LFO Filter Mod Depth | 0–127 / 0 | DONE | DONE | Raw 0..127 depth added to LFO FMOD by `sub_3736A`. |
| `28` | Bend LFO Amp Mod Depth | 0–127 / 0 | DONE | DONE | Raw 0..127 depth added to LFO AMOD by `sub_37448`. |
| `30` | Receive Pitch Bend | 0/1 / 1 | DONE | DONE | router passes to PVL core |
| `31` | Receive Channel Aftertouch | 0/1 / 1 | DONE | DONE | |
| `32` | Receive Program Change | 0/1 / 1 | DONE | DONE | SysEx `03` selection bypasses this gate. |
| `33` | Receive Control Change | 0/1 / 1 | DONE | DONE | |
| `34` | Receive Poly Aftertouch | 0/1 / 1 | DONE | DONE | |
| `35` | Receive Note Messages | 0/1 / 1 | DONE | DONE | PVL core also enforces its own copy. |
| `36` | Receive RPN | 0/1 / 1 | DONE | DONE | |
| `37` | Receive NRPN | 0/1 / XG 1, GM 0 | DONE | DONE | Native/SGP2 ignore NRPN in GM1 even if re-enabled; SGP2 does not apply NRPN voice parameters separately. |
| `38` | Receive Modulation Wheel | 0/1 / 1 | DONE | DONE | |
| `39` | Receive Volume | 0/1 / 1 | DONE | DONE | |
| `3A` | Receive Pan | 0/1 / 1 | DONE | DONE | |
| `3B` | Receive Expression | 0/1 / 1 | DONE | DONE | |
| `3C` | Receive Hold Pedal | 0/1 / 1 | DONE | DONE | |
| `3D` | Receive Portamento | 0/1 / 1 | DONE | DONE | CC84 still received when off per manual. |
| `3E` | Receive Sostenuto Pedal | 0/1 / 1 | DONE | DONE | |
| `3F` | Receive Soft Pedal | 0/1 / 1 | DONE | DONE | |
| `40` | Receive Bank Select | 0/1 / XG 1, GM 0 | DONE | DONE | Gates CC0/32 and note-on bank fallback; SysEx `01`/`02`/`03` bank selection is not gated; router tracks the switch for VL routing. |
| `41`–`4C` | Scale Tuning C … B | 0–127 / 64 (-64..+63 cent) | DONE | DONE | |
| `59` | AC1 Controller Number | 0–95 / 16 | DONE | DONE | |
| `5A`–`5F` | AC1 Pitch/Filter/Amp + LFO depths | see `main92` | DONE | DONE | |
| `60` | AC2 Controller Number | 0–95 / 17 | DONE | DONE | |
| `61`–`66` | AC2 Pitch/Filter/Amp + LFO depths | see `main92` | DONE | DONE | |
| `67` | Portamento Switch | 0/1 / 0 | DONE | DONE | |
| `68` | Portamento Time | 0–127 / 0 | DONE | DONE | |
| `69` | Pitch EG Initial Level | 0–127 / 64 | DONE | DONE | |
| `6A` | Pitch EG Attack Time | 0–127 / 64 | DONE | DONE | |
| `6B` | Pitch EG Release Level | 0–127 / 64 | DONE | DONE | |
| `6C` | Pitch EG Release Time | 0–127 / 64 | DONE | DONE | |
| `6D` | Velocity Limit Low | 1–127 / 0 (Table 3-7 hex 00; writes clamp 1–127) | DONE | DONE | |
| `6E` | Velocity Limit High | 1–127 / 127 | DONE | DONE | |
| `72` | Part EQ Bass Gain (optional) | 0–127 / 64 | OPT | OPT | Stored raw; VST/original ignore audio effect. |
| `73` | Part EQ Treble Gain (optional) | 0–127 / 64 | OPT | OPT | Stored raw; ignored. |
| `76` | Part EQ Bass Frequency (optional) | 4–40 / 12 | OPT | OPT | Stored raw; ignored. |
| `77` | Part EQ Treble Frequency (optional) | 28–58 / 54 | OPT | OPT | Stored raw; ignored. |
| `0A NN 20` | Part High-Pass Filter Cutoff (optional) | 0–127 / 64 | OPT | OPT | Not applied; VST/original probe value 0 vs 127 identical. |
| `0A NN 10` | Part Output Select (SW1000XG+DS2416) | — | N/A | N/A | Hardware routing extension; ignored. |

## 3. Drum Setup 1 + 2 (`main93`)

Part basics (`08 NN 06/0B/0E/11/12/13/14`, part mode `08 NN 07`) and resets
`00 00 7D 00/01` are listed under `main92`/`main91`. Drum instrument template:
`F0 43 10 4C 30..37 RR LL XX F7` (table 0–7 = part mode 2–9; RR 13–91).

| LL | Parameter | Range / default | N | S | Notes |
|---|---|---|---|---|---|
| `00` | Pitch Coarse | 0–127 / 64 | DONE | DONE | |
| `01` | Pitch Fine | 0–127 / 64 | DONE | DONE | |
| `02` | Level | 0–127 / note-dependent | DONE | DONE | |
| `03` | Alternate Group | 0–127 / note-dependent | DONE | DONE | |
| `04` | Panorama | 0–127 / note-dependent | DONE | DONE | |
| `05` | Reverb Send | 0–127 / note-dependent | DONE | DONE | |
| `06` | Chorus Send | 0–127 / note-dependent | DONE | DONE | |
| `07` | Variation Send | 0–127 / 127 | DONE | STORED | SGP2 no variation chain. |
| `08` | Key Assign | 0 single, 1 multi / 0 | DONE | DONE | Effective when part assign mode is INST (2). |
| `09` | Receive Note Off | 0/1 / note-dependent | DONE | DONE | |
| `0A` | Receive Note On | 0/1 / 1 | DONE | DONE | |
| `0B` | Filter Cutoff | 0–127 / 64 | DONE | DONE | |
| `0C` | Filter Resonance | 0–127 / 64 | DONE | DONE | |
| `0D` | EG Attack Rate | 0–127 / 64 | DONE | DONE | |
| `0E` | EG Decay1 Rate | 0–127 / 64 | DONE | DONE | |
| `0F` | EG Decay2 Rate | 0–127 / 64 | DONE | DONE | |
| `20`/`21` | Note EQ Bass/Treble Gain (optional) | 0–127 / 64 | OPT | OPT | Stored raw; ignored. |
| `24`/`25` | Note EQ Bass/Treble Frequency (optional) | 4–40 / 28–58 | OPT | OPT | Stored raw; ignored. |
| `40` | Note Output Select (SW1000XG+DS2416) | — | N/A | N/A | Hardware routing extension; ignored. |

Drum Setup 3/4 (`32`/`33`, resets `7D 02`/`7D 03`) use extra tables 2/3 and
are accepted even though they are MU100/SW1000XG-optional.

## 4. Reverb + Chorus Effect1 (`main94`)

Template: `F0 43 10 4C 02 01 LL [YY] [XX] F7`.

| LL | Parameter | Range / default | N | S | Notes |
|---|---|---|---|---|---|
| `00` | Reverb Type `[MSB,LSB]` | 00/00 off; 01/00–01 Hall 1/2; 02/00–02 Room 1–3; 03/00–01 Stage 1/2; 04/00 Plate; 10/00 White Room; 11/00 Tunnel; 13/00 Basement | DONE | DONE | Native maps all 11 page types + GS types to driver internal IDs 1–18. |
| `02` | Reverb Time | 0–69 | DONE | DONE | |
| `03` | Diffusion | 0–10 | DONE | DONE | |
| `04` | Initial Delay | 0–63 | DONE | DONE | |
| `05` | HPF Cutoff | 0–52 | DONE | DONE | |
| `06` | LPF Cutoff | 34–60 | DONE | DONE | |
| `07` | Width (optional) | 0–37 | DONE | DONE | Driver param slot 5. |
| `08` | Height (optional) | 0–73 | DONE | DONE | |
| `09` | Depth (optional) | 0–104 | DONE | DONE | |
| `0A` | Wall Variation (optional) | 0–30 | DONE | DONE | |
| `0B` | Dry/Wet | 1–127 | DONE | DONE | |
| `0C` | Reverb Return | 0–127 / 64 | DONE | DONE | |
| `0D` | Reverb Pan | 1–127 / 64 | DONE | DONE | |
| `10` | Reverb Delay | 0–63 | DONE | DONE | |
| `11` | Density | 0–3 | DONE | DONE | |
| `12` | Early Reflection/Reverb Balance | 1–127 | DONE | DONE | |
| `14` | Feedback Level | 1–127 | DONE | DONE | |
| `20` | Chorus Type `[MSB,LSB]` | 00/00 off; 41/00–02,41/08 Chorus 1–4; 42/00–02,42/08 Celeste 1–4; 43/00,43/01,43/08 Flanger 1–3 | DONE | DONE | Native maps all types incl. page extensions. |
| `22` | LFO Frequency | 0–127 | DONE | DONE | |
| `23` | LFO Phase Mod Depth | 0–127 | DONE | DONE | |
| `24` | Feedback Level | 1–127 | DONE | DONE | |
| `25` | Delay Offset (chorus/celeste/flanger) | 0–127 / 0–63 | DONE | DONE | Range clamped by driver type table. |
| `27`/`28` | EQ Low Frequency / Gain | 8–40 / 52–76 | DONE | DONE | |
| `29`/`2A` | EQ High Frequency / Gain | 28–58 / 52–76 | DONE | DONE | |
| `2B` | Dry/Wet | 1–127 | DONE | DONE | |
| `2C` | Chorus Return | 0–127 / 64 | DONE | DONE | |
| `2D` | Chorus Pan | 1–127 / 64 | DONE | DONE | |
| `2E` | Send Chorus to Reverb | 0–127 / 0 | DONE | DONE | |
| `33` | LFO Phase Difference (flanger) | 4–124 | DONE | DONE | |
| `34` | Input Mode (optional, chorus/celeste) | 0 mono, 1 stereo | DONE | DONE | |

## 5. Variation Effect3 (`main95`)

Template: `F0 43 10 4C 02 01 LL [YY] [XX] F7`.
All common/type rows are accepted by the shared XG Effect1 parser.

| LL | Parameter | Range / default | N | S | Notes |
|---|---|---|---|---|---|
| `56` | Variation Return | 0–127 / 64 | DONE | DONE | |
| `57` | Variation Pan | 1–127 / 64 | DONE | DONE | |
| `58` | Send Variation to Reverb | 0–127 / 0 | DONE | DONE | |
| `59` | Send Variation to Chorus | 0–127 / 0 | DONE | DONE | |
| `5A` | Variation Connection | 0 insertion, 1 system / 0 | DONE | DONE | |
| `5B` | Variation Part | 0–15, 64/65 A/D, 127 off / 127 | DONE | DONE | A/D parts 64/65 have no source. |
| `5C`–`60` | Control Depths MW/BEND/CAT/AC1/AC2 | 0–127 / 64 | DONE | DONE | |
| `40` | Effect Type `[MSB,LSB]` | see type table below | DONE | STORED | `40 00 00` off, `40 40 00` thru; unknown types map to THRU. |
| `42`–`55` | Parameters 1–10 (even LL = `YY XX` 14-bit; odd LL = `XX` LSB/data) | per-type table / driver clamps | DONE | STORED | Generic address mapping covers every section 2–21 row. |
| `70`–`75` | Optional parameters 11–16 | per-type table / driver clamps | DONE | STORED | Generic address mapping. |

Effect type codes covered (all 42 page types):

| Codes | Types |
|---|---|
| `01 00`/`01 01` | Hall 1/2 |
| `02 00`/`01`/`02` | Room 1/2/3 |
| `03 00`/`01` | Stage 1/2 |
| `04 00` | Plate |
| `05 00` | Delay L,C,R |
| `06 00` | Delay L,R |
| `07 00` | Echo |
| `08 00` | Cross Delay |
| `09 00`/`01` | Early Reflections 1/2 |
| `0A 00` | Gate Reverb |
| `0B 00` | Reverse Gate |
| `14 00`/`01`/`02` | Karaoke 1/2/3 |
| `41 00`/`01`/`02`/`08` | Chorus 1–4 |
| `42 00`/`01`/`02`/`08` | Celeste 1–4 |
| `43 00`/`01`/`08` | Flanger 1–3 |
| `44 00` | Symphonic |
| `45 00` | Rotary Speaker |
| `46 00` | Tremolo |
| `47 00` | Auto Pan |
| `48 00`/`08` | Phaser 1/2 |
| `49 00` | Distortion |
| `4A 00` | Overdrive |
| `4B 00` | Amp Simulator |
| `4C 00` | 3-Band EQ (Mono) |
| `4D 00` | 2-Band EQ (Stereo) |
| `4E 00` | Auto Wah / Pedal Wah |

### 5.1 XG Multi EQ (`02 40 00..14`)

| Feature | N | S | Notes |
|---|---|---|---|
| XG Multi EQ type/gains (`02 40 00..14`) | IGNORED (parity) | IGNORED | Original S-YXG50 WDM driver ignores MULTI EQ writes; a probe with EQ type/gains was bit-identical to no-EQ. NativeEngine intentionally ignores the block to match; Sgp2Engine does not apply it either. |

## 6. SW60XG special (`main96`)

| Message range | Parameter | Status | Notes |
|---|---|---|---|
| `F0 43 10 7A 00 00 00..0B XX F7` | SW60XG line/mic/out mixing, voice-cancel chip | N/A | Model ID `7A`; hardware mixer/karaoke input; ignored. |
| `F0 43 10 49 01 00 00/01 XX F7` | A/D 1/2 part on/off, karaoke lock | N/A | Model ID `49`; no A/D hardware. |
| `F0 43 10 4C 11 00 00 XX F7` | A/D 1/2 mono/stereo mode | N/A | No A/D parts. |
| `F0 43 10 4C 10 NN 01/02/03/04/0B/0E/11/12/13/14/32/33/39/3A/3B/40/59/60 XX F7` | A/D part bank/program/channel/volume/pan/sends/switches | N/A | No A/D parts. |
| `F0 43 10 4C 02 01 40 50 00 F7` | Variation Pitch Change | OPT | SW60XG-only variation type; maps to THRU like other unknown types. |
| `F0 43 10 4C 02 01 70/71 XX F7` | Voice Cancel low/high adjust | OPT | SW60XG-only; parameters stored generically without effect. |
| `F0 43 10 4C 02 01 5B 40/41 F7` | Assign A/D Part 1/2 to variation | N/A | No A/D parts; part selector stored. |

## Reference value tables (`main97`)

`main97` contains lookup tables (LFO frequency, modulation delay, EQ
frequency, reverb time, delay time, room size, karaoke delay, reverb
width/height/depth, nibble conversions, note frequencies) rather than new
SysEx messages. The corresponding driver clamp/scale tables are implemented
in `native/sxg_sysex_tables.hpp`, `native/sxg_engine.cpp`, and
`native/sxg_sgp2_effect_tables.hpp`.

## 7. Effects scope and known parity caveats

- **NativeEngine:** all page-39 XG Effect1 reverb/chorus/variation type and
  parameter rows in §4–§5 are implemented (`DONE`), including insertion/system
  routing and MW/Bend/CAT/AC1/AC2 control depths. This is feature parity for
  the documented command surface, not bit-exact audio parity.
- **Sgp2Engine:** Effect1 reverb/chorus is implemented (`DONE`). The Effect3
  variation chain is intentionally absent (SGP2.OLD renders variation audio
  inert); variation type/parameter rows are `STORED`, while routing/depth
  writes are accepted into state without variation audio.
- **NativeEngine residual audio gaps** (details in
  `09-effect-parity-validation.md` and `08-progress-ledger.md`):
  - startup coefficient-smoothing ramp (~0.6–1.0 s) not implemented;
  - secondary `sub_28320`/`sub_211F9` coefficient bookkeeping not ported;
  - fallback variation families `23F90`, `24416`, `2442C`, `250B5` use
    portable approximations (Amp Simulator/Flanger gain/parameter mapping
    approximate);
  - family-3 variation-chain residual on the PVL path (`Tableaux`, `Wiene`);
  - `527.mid` dry-level offset with variation off and MIRROR/GS reverb
    character approximation;
  - Phaser1 mode-2 CLI event-timing caveat (use `--fast-midi` or block-aligned
    events).
- **Out of scope / unavailable:** non-DB50XG/extra `efctparamdeflt.pdf`
  insertion-block types are not in the original S-YXG50 page-39 driver tables;
  SW60XG-only `40 50 00` variation pitch-change maps to THRU like other unknown
  types; A/D hardware rows are N/A; XG Multi EQ is intentionally ignored
  (§5.1).

## Verification evidence (2026-12-27)

- Differential probes rendered with `sxg_vst_play` (gold standard),
  `sxg_original_play --no-pvl --no-sg`, and `sxg_native_tool native-render`:
  - XG SysEx part Bank Select/Program (`08 NN 01/02/03`) matches standard
    CC0/32 + PC for CC-bank, Receive-PC-off, and Receive-Bank-Select-off
    cases; VST/original honor SysEx bank selection even when Bank Select
    receive is off and across a later MIDI PC.
  - GM On: VST/original ignore NRPN and CC Bank Select; XG SysEx part
    bank/program selection still works; `08 NN 40 01` re-enables CC bank
    select, while NRPN remains ignored in GM1.
  - Optional Part EQ (`72/73`) and Part HPF (`0A NN 20`) have no effect in
    VST/original; Native matches.
  - Channel 10 XG/GM default-drum policy applies to Bank Select CC, not XG
    SysEx part selection: `08 09 01/02/03` with bank 0/LSB 1/program 0
    produces the same melodic output as channel 0 in VST/original/native,
    while CC bank select stays on drums.
- PVL router probes: selecting VL bank 81/LSB 112/program 21 on part 2 via XG
  SysEx `08 02 01/02/03` plus voice assignment `70 00 00 02` produces audio
  bit-identical to CC0=81/CC32=112/PC 21 in both the native portable router
  and the original VxD composite (`vl_sysexbank` vs `vl_ccbank` SHA-256
  identical per engine). The `vlSysexProgramChange.mid` sequence (a base-XG
  note on part 0, then `08 00 07 00` + `08 00 01/02/03` selecting bank
  81/LSB 112/program 26, `70 00 00 00`, then part-0 notes) was rechecked from
  a fresh router with no reset: native reproduces the original WDM+PVL render
  at correlation 0.999 (lag -1), matches the CC-selected render bit-for-bit,
  and plays only the post-SysEx notes on PVL. Original `CompositeEngine`
  (`original/sxg_plugin_engine.cpp`) now calls `resetRouter()` during
  `configure()` so initial XG defaults are active (part receive map 0..15,
  Receive Bank Select on); previously its zero-initialized `part_rcv_channel`
  and false `bank_select_receive` dropped CC-selected VL banks from init.
- Catch2 regressions added:
   `NativeEngine XG SysEx program selection is authoritative`,
   `NativeEngine XG SysEx bank selection enables channel 10 melodic part`,
   `NativeEngine GM mode ignores NRPN and Bank Select CC`,
  `SGP2 XG SysEx program selection is authoritative`,
   `PluginRouter routes VL bank selected via XG SysEx identically`,
   `PluginRouter selects a part-0 VL program from init via XG SysEx`,
   `PluginRouter honors SysEx resets and receive-switch enables`.
- Full local test run: `ctest --test-dir .work/build-tests -C Release` 5/5
  passed.
