# GM2 / GM-GS-XG controller, NRPN, RPN and GS SysEx ledger

Single-page ledger for the five odasan DTM reference pages:

- General MIDI Level 2: <https://odasan.s48.xrea.com/dtm/gm2.html>
- GM/GS/XG Controller Table: <https://odasan.s48.xrea.com/dtm/control.html>
- GS/XG NRPN Table: <https://odasan.s48.xrea.com/dtm/nrpn.html>
- GS/XG RPN Table: <https://odasan.s48.xrea.com/dtm/rpn.html>
- GS System Exclusive (excerpt): <https://odasan.s48.xrea.com/dtm/sysex.html>

Index: <https://odasan.s48.xrea.com/dtm/>

This is the companion to [`12-xg-sysex-ledger.md`](12-xg-sysex-ledger.md)
(Studio4All XG SysEx command ledger). Status reflects the current source of
`NativeEngine` (`N`) and `Sgp2Engine` (`S`); PVL/SG plugin routing is not
included except where noted.

## Legend

- **DONE** — message/controller parsed and applied to synth state/audio
  (including live refresh where applicable).
- **PARTIAL** — parsed/stored with incomplete coverage or a documented
  default-mode limitation.
- **STORED** — parsed and stored, but not applied to audio.
- **MISSING** — not implemented or ignored.
- **IGNORED** — accepted/no-op (often matching original driver parity).
- **Marks** — `GM`, `GS`, `XG` reproduce the source page marks; `△` is the
  page's GS mark for controller numbers 71–74 ("not specified in GS but
  functional on Roland GS devices"); `GM2 req`/`GM2 rec` are the General MIDI
  Level 2 required/recommended marks.
- **GS / TG300B** — every row marked `GS` applies identically under TG300B
  mode. Both engines route `F0 43 71 7E 09 01 F7` (`tg300b-on`) through the
  same GS reset/mode path as GS Reset (`voice_mode_ = 0` in NativeEngine,
  `gs_mode_ = true` in Sgp2Engine).
- GS DT1 messages require a trailing checksum byte in the classifier; the
  checksum value itself is ignored, matching the original parser.

## 1. General MIDI Level 2 (`gm2.html`)

### 1.1 General rules, sound sets and reverb types

| Item | Spec | N | S | Notes |
|---|---|---|---|---|
| 16 MIDI channels, 32+ note polyphony | GM2 | DONE | DONE | Both engines have 16 parts. Native pool clamps 32–512 (default 512); SGP2 defaults 32 (CLI clamps 32–64). |
| Melodic bank select `79H/xxH` (GM2 sound set; `xxH=00H` is GM1) | GM2 | DONE | DONE | Bank MSB 121 lookup in both. Missing variation rows/programs fall back to the capital LSB-0 tone (Native remembers the last resolved bank-121 LSB for unassigned rows; SGP2 resolves to LSB 0). |
| Rhythm bank select `78H/xxH` (GM2 percussion; `xxH=00H` is GM1 drums) | GM2 | DONE | DONE | Bank MSB 120 drum table; LSB ignored; last valid kit retained. |
| Ch.10 initially rhythm | GM2 | DONE | DONE | GM2 On sets channel 10 to drum bank 120 / drum path. |
| Ch.10 can become melodic via `79H/xxH` | GM2 | PARTIAL | PARTIAL | Blocked by default on desktop: Native keeps the channel-10 drum `part_mode` unless `channel10_melodic_bank_select=true` (default true on Emscripten/WASM) or the part was selected via XG SysEx bank (`bank_from_sysex`); SGP2 `normalize_channel10_bank` redirects bank `0x79` to `0x7F` unless `channel10_melodic_bank_select=true`. |
| Ch.11 initially melodic | GM2 | DONE | DONE | Default melodic channel/part. |
| Ch.11 can become rhythm via `78H/xxH` | GM2 | DONE | DONE | Bank 120 resolves a drum voice on any channel in both engines. |
| GM2 sound set / percussion sound set tone lists (`gm2tone.html`, `gm2drum.html`) | GM2 | DONE (data-driven) | DONE (data-driven) | Resolved from metadata bank 121 (melodic) and 120 (drum) rows; tone lists are not embedded in the engines. |
| Reverb types `0` Small Room, `1` Medium Room, `2` Large Room, `3` Medium Hall, `4` Large Hall, `8` Plate | GM2 | DONE | DONE | Global Parameter Control (04 05 mode `01 01`, selector 0) maps to driver pairs `(2,5),(2,6),(2,7),(1,6),(1,7),(4,7)`; page-undefined values 5–7/≥9 map to index 4 (Large Hall). |

GM2 controller requirements/initial values and GM2 RPNs are folded into the
unified controller table in §2 and the unified RPN table in §4.

### 1.2 GM2 other messages and Universal SysEx

| Function | Message / mechanism | N | S | Notes |
|---|---|---|---|---|
| Pitch Bend (initial `40H/00H`) | Channel `E0` | DONE | DONE | 14-bit center 8192; range from RPN `00 00`; Native caches bend cents at the Pitch Bend message (`sub_3459E`). |
| Channel Pressure (initial 0) | Channel `D0` | DONE | DONE | Native stores and applies the full pitch/filter/amp matrix. SGP2 now consumes the channel-pressure matrix destinations: pitch/filter/amp direct (`4D–4F`) and LFO depths (`50–52`), verified by probes and `SGP2 GS controller depths and channel-pressure amp affect output`. |
| Active Sensing (required) | `FE` / 300 ms timeout | DONE | DONE | Both engines record active sensing and perform All Notes Off after a 300 ms render-time timeout. |
| Master Volume | `F0 7F <dev> 04 01 ll mm F7` | DONE | DONE | Both use the second payload byte (`mm`) as the reference does. |
| Master Fine Tuning | `F0 7F <dev> 04 03 ll mm F7` | DONE | DONE | 14-bit centered at 8192 → ±100 cents. |
| Master Coarse Tuning | `F0 7F <dev> 04 04 ll mm F7` | DONE | DONE | Second payload byte centered at 64 → ±12 semitones. |
| Reverb Parameters: Reverb Type, Reverb Time | Global Parameter Control `F0 7F <dev> 04 05 01 01 01 01 01 ss vv F7` | DONE | DONE | Mode `01 01`; selector 0 = reverb type, selector 1 = reverb time. |
| Chorus Parameters: Chorus Type, Mod Rate, Mod Depth, Feedback, Send to Reverb | Global Parameter Control `F0 7F <dev> 04 05 01 01 01 01 02 ss vv F7` | DONE | DONE | Mode `01 02`; selectors 0–4 map to chorus type, param0 (rate), param1 (depth), param2 (feedback), send-to-reverb. |
| Controller Destination Setting | `F0 7F <dev> 09 01 0n pp rr [pp rr ...] F7` | DONE | DONE | Channel-pressure form (`09/01`): resets all six destination defaults (`64,64,64,0,0,0`) and applies every `pp rr` pair (first matching pair per destination; trailing pairs/unknown destinations ignored), matching SGP2.OLD `sub_10007240`. SGP2 uses `kSgp2ControllerScale` for destination selector 5 and `value>>1` for selector 4. Poly-pressure form `09/02` is not in SGP2.OLD's real-time dispatch table and is an explicit no-op in both engines. |
| Control Change (GM2) | `F0 7F <dev> 09 03 0n cc pp rr [pp rr ...] F7` | DONE | DONE | Assigns one AC2 controller (`cc` 1–1F or 40–5F), resets all six AC2 destinations to defaults, and applies every `pp rr` pair (first matching pair per destination), matching SGP2.OLD `sub_10007320`. SGP2 uses the same destination scaling as `09/01`. |
| Scale/Octave Tuning Adjust | `F0 7E <dev> 08 08 ff gg hh ss*12 F7` | DONE | DONE | Non-real-time 1-byte form; per-channel mask and 12 semitone offsets (-64..+63). Native refreshes voices immediately; SGP2 applies part scale tuning in per-block pitch updates. Real-time `7F ... 08 08` form is confirmed ignored by original WDM/VST (baseline-identical), so it remains an intentional no-op/classifier comment. |
| Key-Based Instrument Controllers | `F0 7F <dev> 0A 01 0n kk cc vv F7` | DONE | DONE | Notes 13–91 on drum-setup parts; every `cc vv` pair applies (selectors 7 level, 10 pan, 91 reverb send, 93 chorus send). SGP2.OLD dispatches only `0A 01` and its `sub_100182C0` supports only selectors 7/10/91/93; other selectors and other `0A` subIDs are explicit no-ops. Verified by `SGP2 Universal 0A/01 applies every key-based pair` and `NativeEngine Universal 09/0A handlers apply all pairs and 09/02 is a no-op`. |
| GM2 System On | `F0 7E 7F 09 03 F7` | DONE | PARTIAL | Native sets `gm_mode_ = 2`, keeps Bank Select enabled, selects bank 121 melodic / 120 drum and arms reverb `(1,7)` / chorus `(0x41,5)`. SGP2 matches SGP2.OLD: reset type 2 selects bank 121/120 and resets, but there is no persistent GM2 mode flag in the original, so later behavior follows XG defaults. |
| GM1 System On | `F0 7E 7F 09 01 F7` | DONE | DONE | Resets state; disables Bank Select and NRPN receives (`xg_raw 0x40/0x37 = 0`). Native keeps NRPN hard-ignored in GM1 even if the receive switch is re-enabled. |
| GM System Off | `F0 7E 7F 09 02 F7` | DONE | DONE | Resets to normal XG/default mode and effects. |

## 2. GM/GS/XG Controller Table (`control.html`)

Marks are from the controller table (`○` = specified, `△` = page note that the
controller works on GS devices though not specified in GS). `GM2` is from the
GM2 page (`req` required, `rec` recommended; `rules` = required by the GM2
general bank-select rules, not the GM2 controller list). Every `GS` mark also
applies in TG300B mode.

| CC | Hex | Function | GM | GS | XG | GM2 | Initial | N | S | Notes |
|---:|---|---|---|---|---|---|---|---|---|---|
| 0 | 00 | Bank Select MSB | — | ○ | ○ | rules | — | DONE | DONE | GM1 disables Bank Select; GM2 keeps it enabled (Native; SGP2 reset default enabled). SysEx part bank selection is authoritative. |
| 1 | 01 | Modulation wheel MSB | ○ | ○ | ○ | req | 0 (GM2) / vibrate depth | DONE | DONE | SGP2 drives pitch-LFO modulation curve 3 plus pitch/filter matrix controls. |
| 5 | 05 | Portamento Time MSB | — | ○ | ○ | req | 00H / 0 | DONE | DONE | CS5 timing via driver portamento tables (Native) / SGP2 part+99. |
| 6 | 06 | Data Entry MSB | ○ | ○ | ○ | req | 0 | DONE | DONE | Resolves active complete RPN/NRPN selector. |
| 7 | 07 | Channel Volume MSB | ○ | ○ | ○ | req | 64H / 100 | DONE | DONE | Active voices refreshed. |
| 10 | 0A | Panpot MSB | ○ | ○ | ○ | req | 40H / 64 | DONE | DONE | Active voices refreshed. |
| 11 | 0B | Expression MSB | ○ | ○ | ○ | req | 7FH / 127 | DONE | DONE | Active voices refreshed. |
| 32 | 20 | Bank Select LSB | — | ○ | ○ | rules | GS: map select | DONE | DONE | Stored in both. GS variation uses CC0 MSB (SGP2 maps it to bank 119 LSB in GS mode); the progress ledger notes the reference GS lookup ignores bank LSB. |
| 38 | 26 | Data Entry LSB | ○ | ○ | ○ | req | 0 | DONE | DONE | RPN 14-bit entry; SGP2 applies CC38 to RPN only (NRPN is MSB-only per reference). |
| 64 | 40 | Hold 1 (damper/sustain) | ○ | ○ | ○ | req | 00H / off | DONE | DONE | SGP2 defers release while `sustain` is set. |
| 65 | 41 | Portamento switch on/off | — | ○ | ○ | req | 00H / off | DONE | DONE | SGP2 threshold >= 64. |
| 66 | 42 | Sostenuto (chord hold) | — | ○ | ○ | req | 00H / off | DONE | DONE | Native defers pending Note Offs under sostenuto. SGP2 captures sounding voices on pedal-down, defers their Note Offs until pedal-up, and keeps captured holds independent of Hold 1. |
| 67 | 43 | Soft pedal | — | ○ | ○ | req | 00H / off | DONE | DONE | Native applies driver `sub_35F74` velocity/filter semantics. SGP2 shifts the preset filter-velocity curve index at note-on like the original driver; held notes are not retroactively retimbred (probe-verified original/VST). |
| 71 | 47 | Timbre/harmonic intensity (Filter Resonance) | — | △ | ○ | rec | 40H / 64 | DONE | DONE | Native recomputes filter resonance; SGP2 applies CC71 resonance curve. |
| 72 | 48 | Release time | — | △ | ○ | rec | 40H / 64 | DONE | DONE | SGP2 updates amp EG release rates. |
| 73 | 49 | Attack time | — | △ | ○ | rec | 40H / 64 | DONE | DONE | SGP2 updates amp EG attack rates. |
| 74 | 4A | Brightness | — | △ | ○ | rec | 40H / 64 | DONE | DONE | SGP2 updates filter cutoff (CC74). |
| 75 | 4B | Decay time | — | — | — | rec | 40H (GM2) | DONE | DONE | Controller table leaves 75 unmarked; GM2 lists it recommended (initial 64). Both engines handle CC75 decay. |
| 76 | 4C | Vibrato rate | — | — | — | rec | 40H (GM2) | DONE | DONE | Controller table leaves 76 unmarked; GM2 lists it recommended. |
| 77 | 4D | Vibrato depth | — | — | — | rec | 40H (GM2) | DONE | DONE | XG Table 3-7 default 40H (64) now applied by both NativeEngine and Sgp2Engine resets. SGP2 applies depth for values >64; reset restores 64. |
| 78 | 4E | Vibrato delay | — | — | — | rec | 40H (GM2) | DONE | DONE | XG Table 3-7 default 40H (64) now applied by both engines; SGP2's default 64 preserves element leaf LFO delay (CC78<64 clamps it), and delay is consumed at voice start. |
| 84 | 54 | Portamento control | — | ○ | ○ | — | — | DONE | PARTIAL | Native stores the CC84 source key and glides from it. SGP2 CC84 only resets the portamento source note (next note jumps); the CC84 value is not used as a source key. |
| 91 | 5B | Reverb send level | — | ○ | ○ | req | reverb 28H / 40 | DONE | DONE | Active voices refreshed. |
| 93 | 5D | Chorus send level | — | ○ | ○ | req | chorus 00H / 0 | DONE | DONE | Active voices refreshed. |
| 94 | 5E | Celeste (detune) depth; GS(SC88): Delay | — | ○ | ○ | — | 00H; GS(SC88) Delay | PARTIAL | MISSING | Native maps CC94 to XG Variation Send (driver behavior), not GS celeste/detune depth or SC-88 delay. SGP2 explicitly ignores CC94 (no variation effect). |
| 96 | 60 | Data increment | — | — | ○ | — | — | DONE | DONE | Increments 14-bit RPN/NRPN data entry. |
| 97 | 61 | Data decrement | — | — | ○ | — | — | DONE | DONE | Decrements 14-bit RPN/NRPN data entry. |
| 98 | 62 | NRPN LSB | — | ○ | ○ | — | — | DONE | DONE | Selector mutual cancellation with RPN; NRPN parameter coverage in §3. |
| 99 | 63 | NRPN MSB | — | ○ | ○ | — | — | DONE | DONE | Selector mutual cancellation with RPN. GM1 ignores NRPN; Native GM2/SGP2 keep selector handling. |
| 100 | 64 | RPN LSB | ○ | ○ | ○ | req | 127 NULL | DONE | DONE | Both nibbles must be populated; selector cancellation with NRPN. |
| 101 | 65 | RPN MSB | ○ | ○ | ○ | req | 127 NULL | DONE | DONE | Both nibbles must be populated; selector cancellation with NRPN. |
| 120 | 78 | All Sound Off | — | ○ | ○ | — | — | DONE | DONE | Immediate voice teardown, controller state preserved. |
| 121 | 79 | Reset All Controllers | — | ○ | ○ | — | — | DONE | DONE | Both retain RPN/NRPN state. Reset modulation, expression, pedals, pitch bend, pressure, portamento control, and release voices held only by pedals. Preserve channel volume/pan, effect sends, and the sound controllers CC71-78 (timbre/resonance, release/attack/decay, vibrato rate/depth/delay); this matches SGP2.OLD and original behavior, so a sequencer STOP sending CC121=0 does not reset CC71-75. |
| 123 | 7B | All Notes Off | — | ○ | ○ | — | — | DONE | DONE | Native defers release under Hold1/Sostenuto and honors drum descriptor byte-9 Note Off rule. SGP2 now defers under Hold1/Sostenuto and marks one-shot drums low-priority. |
| 124 | 7C | OMNI off | — | ○ | ○ | — | — | IGNORED | IGNORED | Treated as All Notes Off only; neither engine implements Omni receive state (Native parity with original). |
| 125 | 7D | OMNI on | — | ○ | ○ | — | — | IGNORED | IGNORED | Same as 124. |
| 126 | 7E | MONO | — | ○ | ○ | — | — | DONE | DONE | Presence-based mono mode for any value 0–127; hard-stops/clears active voices. |
| 127 | 7F | POLY | — | ○ | ○ | — | — | DONE | DONE | Presence-based poly restore for any value 0–127. |

Unmarked rows on the controller page (no GM/GS/XG mark; not required by this
page). Named-but-unmarked: CC2, 4, 8, 12–13, 16–19, 33–34, 36–37, 39–40, 42–45,
48–51, 68–70, 92, 95. Blank rows: CC3, 9, 14–15, 20–31, 35, 41, 46–47,
52–63, 79–83, 85–90, 102–119, 122. CC122 is recognized by the classifier as
Local Control only; both engines are no-op.

## 3. GS/XG NRPN Table (`nrpn.html`)

All `GS` entries also apply in TG300B mode. Data entry is MSB-only (`-` in the
LSB column). The page notes GS legacy range -50..+50 extended to -64..+63 on
SC-88 and later, while XG uses 00H–40H–7FH (-64..+63); both engines accept the
full 0–127 value range. Unless stated otherwise, the XG range for every `mmH`
row is `00H–40H–7FH` (-64..+63); GS part-level rows are `0EH–40H–72H`
(-50..+50); GS drum level/pan/send rows are `00H–7FH`; XG drum velocity
sensitivity rows are `00H–0FH`. `rr` = drum instrument note number. `**` is an
optional XG extension marker printed on the page (the page carries no footnote
text).

| NRPN (MSB LSB) | GS function (range) | XG function (range) | N | S | Notes |
|---|---|---|---|---|---|
| `01 08` | Vibrato Rate (-50..+50) | Vibrato Rate (-64..+63) | DONE | DONE | Native applies rate; SGP2 reads rate live in LFO tick. |
| `01 09` | Vibrato Depth (-50..+50) | Vibrato Depth (-64..+63) | DONE | DONE | Native applies depth; SGP2 applies depth >64. |
| `01 0A` | Vibrato Delay (-50..+50) | Vibrato Delay (-64..+63) | DONE | DONE | Native gates the base pitch LFO delay via `lfo_base_depth_enabled` (`byte_4DF90`; probes match original/VST onset); SGP2 applies delay at voice start (not live on sounding voices). |
| `01 20` | TVF Cutoff Frequency (-50..+50) | Filter Cutoff Frequency (-64..+63) | DONE | DONE | Maps to part brightness/filter cutoff; SGP2 refreshes active filters. |
| `01 21` | TVF Resonance (-50..+50) | Filter Resonance (-64..+63) | DONE | DONE | Maps to part resonance. |
| `01 24` | — | HPF Cutoff Frequency** (-64..+63) | IGNORED | IGNORED | Optional XG HPF cutoff: explicit no-op handlers in both engines (no part HPF DSP exists; SGP2.OLD audio-inert; original driver ignores). |
| `01 25` | — | HPF Resonance (reserved)** | IGNORED | IGNORED | Reserved; explicit no-op handlers in both engines. |
| `01 30` | — | EQ BASS** (-64..+63) | IGNORED | IGNORED | Optional XG part EQ bass gain: explicit no-op handlers (no part EQ DSP; SGP2.OLD audio-inert). |
| `01 31` | — | EQ TREBLE** | IGNORED | IGNORED | Optional XG part EQ treble gain: explicit no-op handlers (no part EQ DSP). |
| `01 32` | — | EQ MID-BASS (reserved)** | IGNORED | IGNORED | Reserved; explicit no-op handlers in both engines. |
| `01 33` | — | EQ MID-TREBLE (reserved)** | IGNORED | IGNORED | Reserved; explicit no-op handlers in both engines. |
| `01 34` | — | EQ BASS Frequency** | IGNORED | IGNORED | Optional part EQ bass frequency: explicit no-op handlers. |
| `01 35` | — | EQ TREBLE Frequency** | IGNORED | IGNORED | Optional part EQ treble frequency: explicit no-op handlers. |
| `01 36` | — | EQ MID-BASS Frequency (reserved)** | IGNORED | IGNORED | Reserved; explicit no-op handlers in both engines. |
| `01 37` | — | EQ MID-TREBLE Frequency (reserved)** | IGNORED | IGNORED | Reserved; explicit no-op handlers in both engines. |
| `01 38`–`01 3F` | — | Reserved for EQ** (↑/↓ range markers) | IGNORED | IGNORED | Reserved EQ block; explicit no-op handlers in both engines. |
| `01 63` | TVF&TVA Envelope Attack Time (-50..+50) | EG Attack Time (-64..+63) | DONE | DONE | Part attack time updated; SGP2 refreshes amp rates. |
| `01 64` | TVF&TVA Envelope Decay Time (-50..+50) | EG Decay Time (-64..+63) | DONE | DONE | Native updates part decay and active-drum delayed decay; residual spectral parity noted in progress ledger. SGP2 refreshes amp rates. |
| `01 66` | TVF&TVA Envelope Release Time (-50..+50) | EG Release (-64..+63) | DONE | DONE | Part release time updated; SGP2 refreshes amp rates. |
| `14 rr` | — | Drum Filter Cutoff Frequency (-64..+63) | DONE | DONE | Native writes channel-9 table 0 / shared table for other channels. SGP2 requires part mode 2–9 and note 13–91 and writes the mode-selected table. |
| `15 rr` | — | Drum Filter Resonance (-64..+63) | DONE | DONE | Same drum-table routing notes as `14 rr`. |
| `16 rr` | — | Drum EG Attack Rate (-64..+63) | DONE | DONE | Same drum-table routing notes. |
| `17 rr` | — | Drum EG Decay Rate (-64..+63) | DONE | DONE | SGP2 sets decay/decay2 offsets. |
| `18 rr` | Drum Instrument Pitch Coarse (-64..+63) | Drum Pitch Coarse (-64..+63) | DONE | DONE | SGP2 GS 0x41 path is centered at 60 while XG/NRPN is centered at 64 (reference behavior). |
| `19 rr` | — | Drum Pitch Fine (-64..+63) | DONE | DONE | |
| `1A rr` | Drum Instrument TVA Level (0–MAX) | Drum Level (0–Max) | DONE | DONE | |
| `1B rr` | — | — (blank row) | — | — | Page row has no function/range. |
| `1C rr` | Drum Instrument Panpot (0 random, 1–40H–7FH L-C-R) | Drum Pan (same) | DONE | DONE | |
| `1D rr` | Drum Instrument Reverb Send Level (0–MAX) | Drum Reverb Send Level (0–Max) | DONE | DONE | |
| `1E rr` | Drum Instrument Chorus Send Level (0–MAX) | Drum Chorus Send Level (0–Max) | DONE | DONE | |
| `1F rr` | Drum Instrument Delay Send Level (0–MAX) | Drum Variation Send Level (0–Max) | DONE | STORED | Native applies per-note variation send scaling. SGP2 stores the override but has no variation effect chain. |
| `24 rr` | — | Drum HPF Cutoff Frequency** (-64..+63) | IGNORED | IGNORED | Optional drum HPF cutoff: explicit no-op handlers in both engines (no drum HPF DSP; SGP2.OLD audio-inert). |
| `25 rr` | — | Drum HPF Resonance (reserved)** | IGNORED | IGNORED | Reserved; explicit no-op handlers in both engines. |
| `30 rr` | — | Drum EQ BASS** | IGNORED | IGNORED | Optional drum EQ bass gain: explicit no-op handlers (no drum EQ DSP). |
| `31 rr` | — | Drum EQ TREBLE** | IGNORED | IGNORED | Optional drum EQ treble gain: explicit no-op handlers. |
| `32 rr` | — | Drum EQ MID-BASS (reserved)** | IGNORED | IGNORED | Reserved; explicit no-op handlers in both engines. |
| `33 rr` | — | Drum EQ MID-TREBLE (reserved)** | IGNORED | IGNORED | Reserved; explicit no-op handlers in both engines. |
| `34 rr` | — | Drum EQ BASS Frequency** | IGNORED | IGNORED | Optional drum EQ bass frequency: explicit no-op handlers. |
| `35 rr` | — | Drum EQ TREBLE Frequency** | IGNORED | IGNORED | Optional drum EQ treble frequency: explicit no-op handlers. |
| `36 rr` | — | Drum EQ MID-BASS Freq. (reserved)** | IGNORED | IGNORED | Reserved; explicit no-op handlers in both engines. |
| `37 rr` | — | Drum EQ MID-TREBLE Freq. (reserved)** | IGNORED | IGNORED | Reserved; explicit no-op handlers in both engines. |
| `38 rr`–`3F rr` | — | Reserved for EQ** (↑/↓ range markers) | IGNORED | IGNORED | Reserved EQ block; explicit no-op handlers in both engines. |
| `40 rr` | — | Drum VELOCITY PITCH SENS. (0–15)** | IGNORED | IGNORED | Optional drum velocity pitch sensitivity: explicit no-op handlers in both engines (no preset velocity-sensitivity override DSP; original/SGP2.OLD ignore). |
| `41 rr` | — | Drum VELOCITY LPF CUTOFF SENS. (0–15)** | IGNORED | IGNORED | Optional drum velocity LPF cutoff sensitivity: explicit no-op handlers in both engines. |

## 4. GS/XG RPN Table (`rpn.html`)

| RPN (MSB LSB) | Function | GS | XG | GM2 | Initial | N | S | Notes |
|---|---|---|---|---|---|---|---|---|
| `00 00` | Pitch Bend Sensitivity | ○ | ○ | req | 02H / — (GM2 02H/00H) | DONE | DONE | Default 2 semitones; clamp 0–24 (0–127 with `allow_extended_pitch_bend`). Native caches bend cents at next Pitch Bend; range reset by resets. |
| `00 01` | Fine Tuning | ○ | ○ | req | 40H / 00H | DONE | DONE | 14-bit centered at 8192 → ±100 cents. |
| `00 02` | Coarse Tuning | ○ | ○ | req | 40H / — | DONE | DONE | MSB centered at 64; clamp ±24 (±64 with `allow_extended_pitch_bend`). |
| `00 03` | Tuning Program Select | — | — | — | — | IGNORED | IGNORED | Explicit no-op handlers in both engines; neither has a tuning-program table implementation. |
| `00 04` | Tuning Bank Select | — | — | — | — | IGNORED | IGNORED | Explicit no-op handlers in both engines; neither has a tuning-bank implementation. |
| `00 05` | Modulation Sensitivity | — | — | req | — (GM2 00H/40H) | DONE | IGNORED | Confirmed supported by original WDM (`sub_33964` case 5 -> `sub_39D8F`/`sub_39DDD`) and VST (0 vs >=32 modulation-wheel probes), so this is not an extension. NativeEngine implements the driver formula into XG Multi Part `0x20` MW LFO pitch modulation depth (default 10). Sgp2Engine has no modulation-sensitivity path; explicit no-op handler/comment. |
| `7F 7F` | RPN Null | ○ | ○ | req | — | DONE | DONE | Selects no parameter; RPN/NRPN selectors mutually cancel on any selector byte. |

## 5. GS System Exclusive (excerpt) (`sysex.html`)

Every `GS` row below applies identically under TG300B mode. Both engines route
TG300B On (`F0 43 71 7E 09 01 F7`) into the same GS mode path as GS Reset.

### 5.1 Mode Set

| Function | Spec | Message (hex) | N | S | Notes |
|---|---|---|---|---|---|
| GM System On | GM | `F0 7E 7F 09 01 F7` | DONE | DONE | GM1 reset: disables Bank Select and NRPN; resets parts/effects. |
| GM System Off | GM | `F0 7E 7F 09 02 F7` | DONE | DONE | Resets to normal XG/default state. |
| GS Reset | GS/TG300B | `F0 41 10 42 12 40 00 7F 00 41 F7` | DONE | DONE | Switches to GS mode, resets parts/effects, sets part-10 Map1/single-assign and GS reverb/chorus defaults. Legacy address `00 00 7F 00` is accepted identically. |
| Exit GS Mode | GS/TG300B | `F0 41 10 42 12 40 00 7F 7F 41 F7` | IGNORED | IGNORED | Original SGP2.OLD requires data byte 0 in its GS-reset branch and ignores `40 00 7F 7F`; explicit no-op in both engines, no exit-to-XG/GS-off handling. |
| 88 Single Module Mode | GS/TG300B | `F0 41 10 42 12 00 00 7F 00 01 F7` | PARTIAL | PARTIAL | Address `00 00 7F` with payload byte 0 = 00 is classified as legacy GS Reset and resets GS mode (matches SGP2.OLD); no SC-88 2-port/32-part split is implemented. |
| 88 Double Module Mode | GS/TG300B | `F0 41 10 42 12 00 00 7F 01 00 F7` | IGNORED | IGNORED | Classified as GS parameter and explicitly ignored; original SGP2.OLD ignores `00 00 7F 01` (it only accepts the exact 11-byte reset message with data 0); no 16-part ×2 module mode. |

### 5.2 Reverb Macro (GS/TG300B)

| Function | Message (hex) | N | S |
|---|---|---|---|
| Room 1 | `F0 41 10 42 12 40 01 30 00 0F F7` | DONE | DONE |
| Room 2 | `F0 41 10 42 12 40 01 30 01 0E F7` | DONE | DONE |
| Room 3 | `F0 41 10 42 12 40 01 30 02 0D F7` | DONE | DONE |
| Hall 1 | `F0 41 10 42 12 40 01 30 03 0C F7` | DONE | DONE |
| Hall 2 (default) | `F0 41 10 42 12 40 01 30 04 0B F7` | DONE | DONE |
| Plate | `F0 41 10 42 12 40 01 30 05 0A F7` | DONE | DONE |
| Delay | `F0 41 10 42 12 40 01 30 06 09 F7` | DONE | DONE |
| Panning Delay | `F0 41 10 42 12 40 01 30 07 08 F7` | DONE | DONE |

Both engines handle `40 01 30`: Native maps the macro/type to driver reverb
state and captured parameter tables; SGP2 writes the same macro parameter
tables into its Effect1 reverb block.

### 5.3 Chorus Macro (GS/TG300B)

| Function | Message (hex) | N | S |
|---|---|---|---|
| Chorus 1 | `F0 41 10 42 12 40 01 38 00 07 F7` | DONE | DONE |
| Chorus 2 | `F0 41 10 42 12 40 01 38 01 06 F7` | DONE | DONE |
| Chorus 3 (default) | `F0 41 10 42 12 40 01 38 02 05 F7` | DONE | DONE |
| Chorus 4 | `F0 41 10 42 12 40 01 38 03 04 F7` | DONE | DONE |
| Feedback Chorus | `F0 41 10 42 12 40 01 38 04 03 F7` | DONE | DONE |
| Flanger | `F0 41 10 42 12 40 01 38 05 02 F7` | DONE | DONE |
| Short Delay | `F0 41 10 42 12 40 01 38 06 01 F7` | DONE | DONE |
| Short Delay Feedback | `F0 41 10 42 12 40 01 38 07 00 F7` | DONE | DONE |

Both engines handle `40 01 38`; SGP2 writes the corresponding Effect1 chorus
parameters.

### 5.4 Assign Mode (GS/TG300B)

| Function | Message (hex) | N | S | Notes |
|---|---|---|---|---|
| Limited-Multi Part10 | `F0 41 10 42 12 40 10 14 01 1B F7` | DONE | DONE | Internal assign mode 1 (Limited-Multi). |
| Limited-Multi Part11 | `F0 41 10 42 12 40 1A 14 01 11 F7` | DONE | DONE | Same for GS part 11 (block `1A`). |
| Full-Multi Part10 | `F0 41 10 42 12 40 10 14 02 1A F7` | DONE | DONE | Value 2 is forced to assign mode 1 (Roland manufacturer quirk), matching the original driver. |
| Full-Multi Part11 | `F0 41 10 42 12 40 1A 14 02 10 F7` | DONE | DONE | Same for GS part 11. |

Part 10 defaults to Single Assign (mode 0); other parts default to
Limited-Multi (mode 1) in GS mode.

### 5.5 Modulation (LFO1) (GS/TG300B)

Address byte `40 2n`: channel 1–9 → `n` = 1–9; channel 10 → `n` = 0;
channel 11–16 → `n` = A–F. The checksum changes with the address (e.g. ch1
`40 21`, ch8 `40 28`, ch12 `40 2B`). The page's example messages below are for
channel 1 (`40 21`).

| Function | Value (hex) | Range | Message (hex) | Initial | N | S |
|---|---|---|---|---|---:|---|
| Pitch Depth | 00 | 0 cent | `F0 41 10 42 12 40 21 04 00 9B F7` | 0AH | DONE | DONE |
| Pitch Depth | 20 | 150 cent | `F0 41 10 42 12 40 21 04 20 7B F7` | 0AH | DONE | DONE |
| Pitch Depth | 40 | 300 cent | `F0 41 10 42 12 40 21 04 40 5B F7` | 0AH | DONE | DONE |
| Pitch Depth | 60 | 450 cent | `F0 41 10 42 12 40 21 04 60 3B F7` | 0AH | DONE | DONE |
| Pitch Depth | 7F | 600 cent | `F0 41 10 42 12 40 21 04 7F 1C F7` | 0AH | DONE | DONE |
| TVF Depth | 00 | 0 cent | `F0 41 10 42 12 40 21 05 00 9A F7` | 00H | DONE | DONE |
| TVF Depth | 20 | 600 cent | `F0 41 10 42 12 40 21 05 20 7A F7` | 00H | DONE | DONE |
| TVF Depth | 40 | 1200 cent | `F0 41 10 42 12 40 21 05 40 5A F7` | 00H | DONE | DONE |
| TVF Depth | 60 | 1800 cent | `F0 41 10 42 12 40 21 05 60 3A F7` | 00H | DONE | DONE |
| TVF Depth | 7F | 2400 cent | `F0 41 10 42 12 40 21 05 7F 1B F7` | 00H | DONE | DONE |
| TVA Depth | 00 | 0 % | `F0 41 10 42 12 40 21 06 00 99 F7` | 00H | DONE | DONE |
| TVA Depth | 20 | 25 % | `F0 41 10 42 12 40 21 06 20 79 F7` | 00H | DONE | DONE |
| TVA Depth | 40 | 50 % | `F0 41 10 42 12 40 21 06 40 59 F7` | 00H | DONE | DONE |
| TVA Depth | 60 | 75 % | `F0 41 10 42 12 40 21 06 60 39 F7` | 00H | DONE | DONE |
| TVA Depth | 7F | 100 % | `F0 41 10 42 12 40 21 06 7F 1A F7` | 00H | DONE | DONE |

Native maps the three depths to `xg_raw[0x20]` (MW LFO pitch), `xg_raw[0x21]`
(MW LFO filter) and `xg_raw[0x22]` (MW LFO amp), applies them to the LFO
matrices, and refreshes voices. SGP2 stores the same `xg_raw` fields and now
consumes them through the ported `matrix_lfo_depths` curves
(`sub_1001A370`/`sub_1001AE30`/`sub_1001AEE0`/`sub_1001AF90`), alongside
channel-pressure/poly-pressure/AC LFO depths; probe and
`SGP2 GS controller depths and channel-pressure amp affect output` verify all
three MW LFO depth paths.

### 5.6 Use For Rhythm Part (GS/TG300B)

All 32 messages below have **N DONE / S DONE**: both engines map value 1 to
internal part mode 2 (Map 1) and value 2 to mode 3 (Map 2); values >=3 map to
mode 2. `P` uses the GS part-block mapping: `11`=part1 … `19`=part9,
`10`=part10, `1A`=part11 … `1F`=part16.

| Part (channel) | Map 1 message (hex) | Map 2 message (hex) |
|---|---|---|
| 1 (ch1) | `F0 41 10 42 12 40 11 15 01 19 F7` | `F0 41 10 42 12 40 11 15 02 18 F7` |
| 2 (ch2) | `F0 41 10 42 12 40 12 15 01 18 F7` | `F0 41 10 42 12 40 12 15 02 17 F7` |
| 3 (ch3) | `F0 41 10 42 12 40 13 15 01 17 F7` | `F0 41 10 42 12 40 13 15 02 16 F7` |
| 4 (ch4) | `F0 41 10 42 12 40 14 15 01 16 F7` | `F0 41 10 42 12 40 14 15 02 15 F7` |
| 5 (ch5) | `F0 41 10 42 12 40 15 15 01 15 F7` | `F0 41 10 42 12 40 15 15 02 14 F7` |
| 6 (ch6) | `F0 41 10 42 12 40 16 15 01 14 F7` | `F0 41 10 42 12 40 16 15 02 13 F7` |
| 7 (ch7) | `F0 41 10 42 12 40 17 15 01 13 F7` | `F0 41 10 42 12 40 17 15 02 12 F7` |
| 8 (ch8) | `F0 41 10 42 12 40 18 15 01 12 F7` | `F0 41 10 42 12 40 18 15 02 11 F7` |
| 9 (ch9) | `F0 41 10 42 12 40 19 15 01 11 F7` | `F0 41 10 42 12 40 19 15 02 10 F7` |
| 10 (ch10) | `F0 41 10 42 12 40 10 15 01 1A F7` | `F0 41 10 42 12 40 10 15 02 19 F7` |
| 11 (ch11) | `F0 41 10 42 12 40 1A 15 01 10 F7` | `F0 41 10 42 12 40 1A 15 02 0F F7` |
| 12 (ch12) | `F0 41 10 42 12 40 1B 15 01 0F F7` | `F0 41 10 42 12 40 1B 15 02 0E F7` |
| 13 (ch13) | `F0 41 10 42 12 40 1C 15 01 0E F7` | `F0 41 10 42 12 40 1C 15 02 0D F7` |
| 14 (ch14) | `F0 41 10 42 12 40 1D 15 01 0D F7` | `F0 41 10 42 12 40 1D 15 02 0C F7` |
| 15 (ch15) | `F0 41 10 42 12 40 1E 15 01 0C F7` | `F0 41 10 42 12 40 1E 15 02 0B F7` |
| 16 (ch16) | `F0 41 10 42 12 40 1F 15 01 0B F7` | `F0 41 10 42 12 40 1F 15 02 0A F7` |

### 5.7 Partial Reserve (GS/TG300B)

Message: `F0 41 10 42 12 40 01 10 aa bb cc dd ee ff gg hh ii jj kk ll mm nn oo pp 17 F7`
where `aa`=part10 and `bb`..`pp`=part1..part16 (16 values); the page's sum=24
(18H) example produces the constant checksum `17`.

| Function | N | S | Notes |
|---|---|---|---|
| Partial Reserve (16 parts) | DONE | DONE | Both accept `40 01 10..1F`, clamp each part 0–64, and apply only when the 16-value sum ≤ 512. Native stores exact `Part::element_reserve` values (defaults from `byte_516F0`: melodic 2, drum part 0) and uses them as the `sub_3940A` over-reserve threshold, with released-voice preference (`sub_39274`) before held voices (`sub_39340`); values 0/1 and custom values are not clamped to a 2-voice floor. SGP2 parses/stores GS Partial Reserve and XG element reserve but SGP2.OLD's element-pool selectors do not apply a reserve floor (selector 8 prefers released payload flags, selector 0 chooses rank/tie); see the SGP2 allocator note in `docs/04-wave-rom.md`. Page notes SC-88 and later ignore partial reserve; S-YXG50 behavior here is an implementation choice. |
| XG Element Reserve (`08 nn 00`) | DONE | DONE | XG specification Table 3-7 defines data range `00H–20H` (0–32 voices) and default part10=0, other=2. The original S-YXG50 parser clamps the byte to 0–64 rather than the spec's 32 (emulator probe: 33 and 64 stored unchanged, 65+ clamped to 64); NativeEngine and Sgp2Engine mirror the observed parser behavior and enforce the 16-part total ≤ 512. NativeEngine uses the exact value as the `sub_3940A` over-reserve threshold with no minimum-2 clamp; SGP2's element-pool selectors do not apply a reserve floor. |

### 5.8 Related GS effect status (beyond the excerpt)

The odasan page lists only the Reverb Macro (`40 01 30`) and Chorus Macro
(`40 01 38`) messages in §5.2–§5.3; all 16 are `DONE` in both engines. The
full GS Effect1 block `40 01 30..3F` is tracked in `08-progress-ledger.md` and
`09-effect-parity-validation.md`:

- **NativeEngine:** `DONE` — macro/character, pre-LPF, reverb level/time,
  chorus macro/feedback/delay/rate/depth/return, and send-to-reverb. `0x35`
  delay feedback and `0x39` chorus pre-LPF are ignored to match the original
  driver.
- **Sgp2Engine:** current source maps `40 01 30..3F` into its Effect1
  reverb/chorus block, including the same macro/character/edit parameters; no
  dedicated Sgp2Engine regression test covers this block yet (test-coverage
  gap).
- **Sgp2Engine variation:** no Effect3/variation audio chain; CC94 is ignored
  and NRPN `1F rr` drum variation sends are stored only (also in §6).

## 6. Gap summary (source-audited 2026-12-28; RPN/NRPN handlers updated 2026-12-29)

NativeEngine tracked gaps:

- GM2 channel-10 melodic bank select `79H/xxH` is blocked by default on
  desktop (part-mode drum path); requires
  `channel10_melodic_bank_select=true` (default true on Emscripten/WASM) or
  XG SysEx bank selection.
- XG RPN/NRPN handler status: RPN `00 05` implemented (`DONE`); RPN
  `00 03/04` and optional NRPN HPF/EQ/drum velocity-sensitivity blocks
  (`01 24/25/30–3F`, drum `24/25/30–3F/40/41`) have explicit no-op handlers
  (`IGNORED`; no corresponding DSP/tuning-table implementation exists,
  matching the original driver).
- GS Exit GS Mode and 88 Double Module Mode are explicit no-ops matching
  original SGP2.OLD; 88 Single Module Mode only acts as legacy GS Reset.
- CC94 maps to XG Variation Send rather than GS celeste/detune depth.
- GM2 Controller Destination Setting (`09/01`, `09/03`), Key-Based
  Instrument Controllers (`0A/01`) now apply all pairs in both engines;
  `09/02` is an explicit no-op (absent from SGP2.OLD), and unsupported `0A`
  selectors/subIDs are explicit no-ops.
- GM2 Scale/Octave real-time `7F ... 08 08` confirmed ignored by original/VST (non-real-time `7E ... 08 08` is applied).

Sgp2Engine tracked gaps:

- CC94 ignored (no variation effect).
- GM2 mode flag not retained on GM2 On (behaves as XG for later state); GM2
  channel-10 melodic rule blocked unless config opt-in.
- XG RPN `00 03/04/05` and optional NRPN HPF/EQ/drum velocity-sensitivity
  blocks (`01 24/25/30–3F`, drum `24/25/30–3F/40/41`) have explicit no-op
  handlers (`IGNORED`; no corresponding implementation exists in Sgp2Engine).
- GS `40 2n 04/05/06` modulation depths are `DONE` (consumed by the matrix
  LFO pitch/filter/amp paths; channel pressure `4F–52` and poly-pressure
  matrix paths also active).
- NRPN `01 0A` delay applied only at voice start; CC84 only resets
  portamento source (does not use CC84 value).
- GM2 Controller Destination Setting (`09/01`, `09/03`) and Key-Based
  Instrument Controllers (`0A/01`) apply all pairs with the documented
  selector restrictions; `09/02` and unsupported selectors/subIDs are explicit
  no-ops. NRPN drum overrides require part mode 2–9 and note 13–91.
- GS Exit GS Mode and 88 Double Module Mode are explicit no-ops matching
  original SGP2.OLD; 88 Single Module Mode only acts as legacy GS Reset.
- GS Effect1 block `40 01 30..3F` is mapped into Effect1 in current SGP2
  source, but lacks dedicated SGP2 regression coverage (test-coverage gap;
  §5.8).

GS effect status: the Reverb/Chorus macros in §5.2–§5.3 have no gap
(`DONE`/`DONE`); the extended GS Effect1 block is `DONE` for NativeEngine and
mapped in Sgp2Engine with only the test-coverage gap above. XG Effect1/Effect3
status and NativeEngine audio-residual caveats are tracked in
`12-xg-sysex-ledger.md` §7 and `09-effect-parity-validation.md`.

Verification basis: source audit of `native/sxg_sysex.cpp`,
`native/sxg_midi_state.cpp`, `native/sxg_engine.cpp`, and
`native/sxg_sgp2_engine.cpp`, plus regression coverage in
`tests/engine_alloc_test.cpp` (`NativeEngine NRPN 01 0A vibrato delay gates
base pitch LFO`, `NativeEngine XG RPN/NRPN missing handlers`) and
`tests/sgp2_test.cpp` (`SGP2 sostenuto captures held notes and releases on
pedal-up`, `SGP2 soft pedal shifts the filter velocity curve at note-on`,
`SGP2 partial reserve protects per-part voice floors`, `SGP2 Active Sensing
timeout sends All Notes Off`, `SGP2 missing XG RPN and optional NRPN handlers
are no-ops`, `SGP2 Universal 09/01 and 09/03 apply all pairs and 09/02 is a no-op`,
`SGP2 Universal 0A/01 applies every key-based pair`, `SGP2 GS controller depths
and channel-pressure amp affect output`), along with existing GM/GM2/GS/XG
reset, bank select, RPN/NRPN selector, GS part/effect/drum setup, and RPN
pitch-bend cases.
