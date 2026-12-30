# Synth core, MIDI ingress, and DSP architecture

This document complements [`function-map.md`](function-map.md) and the full
pseudocode in [`decompiled/`](decompiled/README.md). It records the paths that
turn DirectMusic events into PCM and identifies the DSP kernels and dispatch
tables that a portable reconstruction must reproduce.

## Engine state

The driver has a global engine pointer `dword_57390`, created by command 2
(`sub_18188`). Important sub-objects/fields:

- `sub_18188` allocates the large engine state via `sub_17F92(1)` and initializes:
  - 512 voice slots: 512 pointers in `dword_6B030 + engine`, each pointing to a
    **364-byte** (`0x16C`) voice object at `engine + 65584 + i*364`;
  - 512 secondary render objects at `engine + sub_3D830` plus the same stride
    (pointer array `dword_6B830 + engine`);
  - `dword_6E0B8 + engine = 32` (default polyphony/limit);
  - initial output rate 22,050 Hz via `sub_18010(22050, 22050, 1)`;
  - calls `sub_17F92`, `sub_178F9(100,1)`, `sub_18149(0,1)`, `sub_27D12(0)`,
    `sub_17998`, `sub_2FB3F`.
- The 0x1D0-byte synth core `sub_10DA8` (allocated in `sub_12F16`):
  - preallocates 32 + 8 objects of 0x198 bytes;
  - mutex at `+0x1AC`, spinlock/mutex fields, default rate 22050;
  - calls `sub_10CF0(22050)`, `sub_10982(2)`, `sub_108CA(600)`.
- `sub_10FAA(32, 32)` sizes the voice pool (command 17 subcommand 0x30 changes
  polyphony through `sub_30591`).

The exact semantic names of most voice fields are still being recovered; the
voice objects are the primary target for the portable DSP rewrite.

## Event ingress and MIDI message processing

### 1. `ISynthSinkDMus::PutMessage` → work item

`PutMessage` (`0x128AA`) appends the incoming `DMUS_KERNEL_EVENT` to a
spinlock-protected list at `stream+0x88` and queues the work item at
`stream+0x90` (routine `0x12A86` → `sub_1279E`).

`sub_1279E`:

- takes the whole list under `KfAcquireSpinLock`,
- for each event:
  - if `usFlags & DMUS_KEF_PACKAGE_EVENT` (bit 2), forwards to the stream's
    own vtable slot `+0x10` (another `PutMessage`/package path),
  - otherwise copies a compact event record (`cbEvent`, `usChannelGroup`,
    `usFlags`, event bytes) into a temporary buffer and calls `sub_155C3` with
    the 64-bit presentation time,
- returns the original event chain to the allocator at `stream+0x20`
  (vtable slot `+0x10` of `IAllocatorMXF`).

`sub_155C3` copies `{time_low, time_high, length, data}` into a linked-list
node (24-byte header + payload) and appends it to `dword_5735C`.

### 2. Event scheduler → internal MIDI byte stream

`sub_1563C(time_low, time_high)` walks `dword_5735C` and consumes events whose
timestamps fall in the current render window. The compact event format is:

| Offset | Field | Meaning |
|---:|---|---|
| `+0x00` | `cbEvent` (DWORD view) | event byte length (`<=4` = short MIDI event) |
| `+0x04` | `usChannelGroup` | channel group; change triggers an internal `0xF5`/reset control byte |
| `+0x10` | `usFlags` | DMUS flags |
| `+0x14` | event bytes | MIDI message payload |

For short events (`cbEvent <= 4`), the event payload is passed to command 17
subcommand `0x60`; for longer events (`cbEvent > 4`), a pointer/length pair is
passed to command 17 subcommand `0x61`. The handlers serialize the data into a
ring buffer at `byte_E8CB0` with head/tail/count globals
`word_EB4B0/word_EB4B4/word_EB4B8`:

- `sub_30307`: push byte, wrap at 0x2800;
- `sub_30336`: pop byte;
- `sub_30374`: push a short 3-byte event with framing byte `1`;
- `sub_303BB`: push a long event with framing byte `2`, 16-bit length, data;
- `sub_302DA`/`sub_302F2`: lock/unlock around pushes.

### 3. Ring consumer and MIDI dispatch

Command 17 subcommand `0` calls `sub_30504` (the rdtsc wrapper in `sub_30591`
case 0 measures this). `sub_30504` drains the ring:

- pops a byte; `0` = end, `1` = short → `sub_30412`, `2` = long → `sub_3048B`;
- after processing, calls engine update/finalize routines:
  `sub_3342B`, `sub_3328F`, `sub_32D72`, `sub_32BF5(4)`, `sub_32C77(8)`,
  `sub_32700(16)`.

`sub_30412` reads three bytes; if the first is `0xF5` it updates the channel
group byte `byte_E8CA8`, otherwise it calls:

```c
sub_3234C(channel = (status & 0x0F) + 16 * group,
          status_hi = status >> 4,
          data1, data2);
```

`sub_3234C` handles logical channels `< 64` (16 channels × 4 groups):

- `byte_F34D0[65*channel]` is a list of active part indices ending in `127`;
- each index maps to a **288-byte part object** at `byte_CF260 + 288*index`;
- `off_4DF74[status_hi]` selects the handler.

`off_4DF74` (VA `0x4DF74`) is the MIDI status handler table:

| High nibble | MIDI status | Handler VA | Notes |
|---:|---|---:|---|
| 0 | `0x8n` Note Off | `0x3428F` | clears `byte_CF1DF`, calls voice note-off `sub_34131` |
| 1 | `0x9n` Note On | `0x3429B` | calls `sub_34183(key, velocity, part)` |
| 2 | `0xAn` Poly Aftertouch | `0x3231F` | writes part pressure byte at `part+76+key` for key `0x24..0x61` |
| 3 | `0xBn` Control Change | `0x322EF` | CC `< 0x78` via `sub_34E14`; CC `>= 0x78` via table `funcs_34E3B` |
| 4 | `0xCn` Program Change | `0x323F9` | via `sub_32232` / `sub_32293` |
| 5 | `0xDn` Channel Pressure | `0x32218` | part+109 |
| 6 | `0xEn` Pitch Bend | `0x321E8` | 14-bit value at part+110; calls `sub_3459E` and `sub_3431F` |

 Part objects expose per-part fields at `+41`/`+42`/`+44`/`+45` (pitch bend,
 channel pressure, CC, poly-pressure enable flags), `+109` channel pressure,
 `+110` pitch bend, and note/CC state in the 0x120-byte region.

### Voice pool and stealing (`sub_390D0` / `sub_3C901`)

- The driver has 512 fixed 148-byte voice records (`unk_D3A80`). Idle active
  slots live in the 513-entry FIFO ring `word_F4908` (`word_F4D0C` head,
  `word_F4D10` tail), initialized with slots `0..511` and guarded by `-2`
  at index 512. A second LIFO stack `word_F4D18` (`word_F5118`) holds slots
  removed from the active pool by `sub_3342B`.
- `sub_3342B(poly)` grows/shrank the active pool. Shrinking drains active
  voices through `sub_392DC` while `(512 - free ring count) > poly`, then pops
  `old-new` free slots from the ring head into the inactive stack; growing
  pops the inactive stack and appends slots to the ring tail. Because of the
  `(512 - free ring count)` test, a shrink while notes are active retires
  every active voice before moving free slots; probe: poly 32 -> 5 active
  notes -> poly 31 leaves zero active voices, ring head 486 / tail 4.
- Note On (`sub_3C901`) allocates all layers for the note as a batch. It
  compares the ring free count with the needed layers; when short it calls
  `sub_39489` repeatedly, freeing victim note chains until enough slots are
  free, then pops the needed slots from the ring head. `sub_394BA` appends
  each allocated voice to its part's doubly linked list
  (part+224/head, part+228/tail, voice+40 next); `sub_3C9AE` links all layers
  of the note into a cyclic chain (`voice+128` count, `voice+130` next slot).
  `sub_39560` increments part+196 (held voices) and part+198 (all active
  voices) and sets voice+7/+8; `sub_3952A` clears voice+8 (Note Off/release
  tail), while `sub_391E9`/`sub_3C8AC` free whole chains and push their slot
  indices to the ring tail.
- Victim selection is `sub_3940A`: it scans parts in descending internal
  part order (drum channel 9 is internal part 0, then channels 0..8 and
  10..15). A part is eligible only when its active count `part+198` exceeds
  its **byte element reserve `part+0`** (defaults from `byte_516F0`: melodic
  2, drum part 0; these match XG spec Table 3-7 `08 nn 00` defaults
  part10=0, other=2). The XG spec lists `08 nn 00` data range `00H-20H`
  (0-32), but the observed original driver parser clamps the byte to 0-64:
  emulator probes store 33 and 64 unchanged and clamp 65+ to 64; NativeEngine
  and Sgp2Engine mirror that observed clamp. XG element-reserve and GS
  partial-reserve writes replace the value, including 0/1, with no
  minimum-2 floor. If an eligible part has active > held
  (`part+198 > part+196`, i.e. released tails exist), `sub_39274` selects
  the lowest-score released voice chain; otherwise the first eligible
  over-reserve part (or the requesting part when every part is at its
  reserve) is passed to `sub_39340`, which selects the lowest-score chain and
  avoids stealing the part's minimum-note voice when an alternative exists.
- `sub_39230` scores a chain by the maximum `voice+114` byte over its layers.
  The initial value is `255 - 2*sound118` (`sub_3BF84` velocity-curve
  attenuation); during rendering `sub_327C3` refreshes it from
  `sub_357C5`/diagnostics (`out[64]`: stage-complete 0x40, active-stage
  0x80, field120 amplitude attenuation >>5), subtracting `2*sound118`
  when bit 7 is set. `NativeEngine` now mirrors this pool ring/stack,
  per-part lists, chain stealing, reserve selection, held-flag lifecycle,
  and priority refresh in `native/sxg_engine.cpp`.

The CC handler table is at VA `0x4E210` (128 DWORD function pointers, indexed by
CC number; CC 120–127 enter through the stub at `0x34E45`).
`sub_34E14(part, cc, value)` also caches two assignable CCs:
if `part[0x52] == cc` it stores `part[0xC2]`, and if `part[0x59] == cc` it stores
`part[0xC3]`, then calls `table[cc](value, part)`.

Verified CC mapping from the table:

| CC | Default function | Role |
|---:|---|---|
| 0 / 32 | `0x336B7` / `0x33673` | Bank Select MSB / LSB |
| 1 | `0x33707` | Modulation |
| 5 | `0x33782` | Portamento time |
| 6 / 38 | `0x33964` / `0x3391E` | Data Entry MSB / LSB |
| 7 | `0x3371B` | Channel volume |
| 10 | `0x3374F` | Pan |
| 11 | `0x33735` | Expression |
| 64 | `0x33DDB` | Sustain (damper) |
| 65 | `0x33769` | Portamento on/off |
| 66 / 67 | `0x33D82` / `0x33D9B` | Sostenuto / soft pedal |
| 71 | `0x34DD3` | Resonance |
| 72 / 73 / 75 | `0x33856` / `0x33842` / `0x39D57` | Release / attack / decay time |
| 74 | `0x34DC5` | Brightness |
| 76 / 77 / 78 | `0x39D65` / `0x39D73` / `0x39D81` | Vibrato rate / depth / delay |
| 84 | `0x33790` | Portamento control |
| 91 / 93 / 94 | `0x34DE1` / `0x34E06` / `0x34DEF` | Reverb / chorus / variation send |
| 96–101 | `0x33E90`..`0x3408A` | RPN/NRPN increment/decrement and parameter select |
| 120 / 121 | `0x33DC9` / `0x33E24` | All Sound Off / Reset All Controllers |
| 122 | `0x30589` | Local Control (default handler) |
| 123 / 124 / 125 | `0x33DB7` | All Notes Off / Omni Off / Omni On |
| 126 / 127 | `0x33DF4` / `0x33E0C` | Mono / Poly mode |
| other | `0x30589` | Common/default CC handler |

This table is the fastest path to validating a reconstructed MIDI front end
against the XP driver.

### 4. SysEx path

`sub_3048B` handles long messages as a byte stream:

- `0xF0` → `sub_323A4` → `sub_351C4`: initialize/reset the SysEx state object
  `unk_CE928` (328 bytes zeroed by `sub_3BB77`, callback `sub_35145`);
- bytes `< 0x80` while active → `sub_323AE` → `sub_34F0B`: accumulate in the
  SysEx state (state fields `+312/+313`, parser callback at `+284`);
- a byte `>= 0x80` → `sub_323A9` → `sub_3503C`: end frame and call
  `sub_34F2D` cleanup if a parser callback is installed.

The SysEx object is the entry for XG Reset / XG parameter SysEx; the final
parser/state handlers (`sub_35145`, `sub_35104`, `sub_350C7`, `sub_34EBC`,
`sub_34F2D`) need detailed normalization in the next pass.

## Audio render path

### `ISynthSinkDMus::Render` → `sub_157AD`

`Render` (`0x13836`, vtable `off_40974 +0x1C`) locks the stream mutex at
`stream+0xA0`, calls `sub_157AD(buffer, length, position)`, unlocks, and stores
`position + length` at `stream+0x80`.

`sub_157AD`:

- maintains a 4-byte sample/PCM staging state (`dword_57360`, `dword_57364`,
  `dword_57368`, `dword_57370`, `dword_57374`) and a **64-entry block-size
  schedule** (`dword_57374 + 4*(index & 0x3F)`);
- before rendering a block, calls the stream's `SampleToRefTime` vtable slot
  (`+0x24`) and `sub_1563C` to consume events due at the current sample time;
- sends command 17 arg 0, which invokes `sub_30504` to process queued MIDI;
- calls command 7 (`sub_17F57` → `sub_17E79`) to fill PCM into the caller's
  buffer.

### Command 7 → `sub_17E79` render dispatcher

`sub_17E79(engine, descriptor)`:

1. `sub_27D12(1)`, `sub_173B3(0,0,1)` (performance/timing bookkeeping);
2. `sub_17BEE(&a1, length, pos)`:
   - checks/rebalances voices (`sub_1731C`),
   - while active voice count > polyphony limit, calls `sub_16C15` and
     `sub_16D60` (voice steal/release),
   - swaps two **32 KB sample staging buffers** (`engine+32` and
     `engine+32800`, 8192 floats each) and handles time-slice leftovers,
   - copies per-voice active counts into `unk_6D110`;
3. `sub_17D57(engine, ...)`: calls the selected mixing kernel
   `dword_6E100 + engine`;
4. `sub_17D9B`: calls the optional per-voice/render kernel
   `dword_6E0FC + engine` for 16 blocks if present;
5. `sub_17E12`: calls the output conversion kernel `dword_6E104 + engine` with
   the staging buffer and master clock/position;
6. `sub_27D12(2)`, reads performance counters `sub_17715(6/7/8)` into the
   output stats.

## CPU feature / kernel selection and resampling

`sub_1618F` detects CPU capability through `sub_1876C` (CPUID-like) and sets
`dword_57238`:

- mode 1: baseline/x87 path;
- mode 2: MMX-capable path when the CPUID feature bit `0x100` is present and
  family >= 5.

This is **not anti-debug**; it is the DSP feature/optimization selector.

**Playback finding (VST/XP parity):** the MMX path (mode 2) diverges from the
VST/XP x87 filter output, especially for filter envelope decay under CC75 and
for low CC74 settings. The original-driver player keeps the driver's native
mode 2 by default on modern hosts; `SXG_CPU_MODE=1` forces the x87 path for A/B
comparison. Filter EG levels and times continue to come from the driver's
patch data plus live CC/NRPN state. The native engine now also ports the
mode-2 fixed-point effect chain (`sxg_effect_mode2.cpp`,
`sxg_effect_mode2_setup.cpp`, `sxg_effect_mode2_chorus.cpp`, and the
`sxg_effect_mode2_var*.cpp` kernels) and runs the full chorus/variation/reverb
chain for aligned blocks.

`sub_16226` installs the selected kernels:

| Mode | Mix kernel (`+0x6E100`) | Output kernel (`+0x6E104`) | Optional kernel (`+0x6E0FC`) | Step (`+0x10020`) | Staging frames |
|---:|---|---|---|---:|---:|
| 1 | `sub_18D6E` | `sub_18DBA` | `sub_20927` or `nullsub_2` | 8 | 2048 floats per lane |
| 2 | `sub_1926A` | `sub_19366` | `sub_21153` or `nullsub_2` | 4 | MMX/integer path |

The optional kernel is enabled when `(*(BYTE*)(engine+450803) & 0x40)` is set.

`sub_18010` computes rate ratio fields:

- `dword_6E0E8 = 4 * a3 / a1` (input/output ratio code),
- `dword_6E0EC = 4 * a1 / a4`,
- `dword_6E0DC/6E0E0/6E0E4` depending on 11025/22050/33075/44100,
- sets the initial sample rate configuration and calls `sub_208AF(1, ...)`.

`sub_18D3F` dispatches by ratio code to interpolation/resampling kernels:

| Code | Kernel | Observed behavior |
|---:|---|---|
| 1 | `sub_18B5A` | 4× upsampling (3/4, 1/2, 1/4 interpolation pattern) |
| 2 | `sub_18AC7` | 2× upsampling (average/current pair pattern) |
| 3 | `sub_18995` | 4/3-style interpolation path (33.075→44.1 kHz) |
| 4 | direct copy | no resampling (44.1→44.1) |

At 44.1 kHz the original driver runs voices **and the optional effect chain**
at **33.075 kHz** (384 frames per 512 output frames). The mix kernel runs at
the internal rate with ratio code 4 (direct), the effect chain processes those
internal frames, and only the output converter resamples ratio code **3**
(3 internal frames → 4 output frames, linear interpolation) to 44.1 kHz. The
native engine now mirrors this order: `params_.rate_hz` is the internal voice
clock, `render_block` voice frames are `3/4` of output frames, effects process
those internal frames, and output conversion performs the 33.075→44.1 kHz
resample. Isolated dry drum probe: native vs original mode-1 waveform
correlation `0.9999999999`, zero lag, RMS ratio `1.000`, and equal energy in
all six 1000–22050 Hz spectral bands.

The external four-plane bus consumed by command 20 (`desc[2]`, passed as the
descriptor in `arg2`) uses this same 33.075 kHz internal clock, while `desc[3]`
receives the final 44.1 kHz stereo output. PVL/SG plugin planes are rendered at
44.1 kHz and must be resampled 4:3 before injection; host callers also pad
block lengths to 16 frames so the 3/4 scaling remains 4-frame aligned and drain
command `17/0` before rendering. The portable native engine instead keeps the
PVL/SG cores on a fixed 44.1 kHz clock and resamples their four planes to the
engine output rate inside `PluginRouter::render_bus`, so
`NativeEngine::add_plugin_bus_to_ring` injects one-for-one (ratio code 4
semantics) at any output rate; the 4:3 resample only applies when the engine
clock itself is 44.1 kHz.

The float mix kernels (`sub_18D6E`, `sub_18DBA`, `sub_18D3F`, `sub_18C7D`)
operate on stereo float pairs. `sub_18DBA` calls `sub_18C7D`, which converts
float stereo to **signed 16-bit PCM** using `a4 * 0.0009765625` and
`a5 * 0.0009765625` (effectively `master * 1/1024`), adds to the existing
int16 output, and clips to `[-32768, 32767]`. `sub_1926A`/`sub_19366` are the
MMX/integer equivalents using `sub_19052`/`sub_190A4`/`sub_19206`.

## Key function index

| Area | Functions |
|---|---|
| Synth core | `sub_10DA8`, `sub_10FAA`, `sub_18188`, `sub_18010`, `sub_18488`, `sub_18503` |
| Miniport/sink glue | `sub_13596`, `sub_12F16`, `sub_12EC4`, `sub_12732`, `sub_128AA`, `sub_13836` |
| Event queue | `sub_1279E`, `sub_155C3`, `sub_1563C` |
| MIDI byte stream | `sub_30307`, `sub_30336`, `sub_30374`, `sub_303BB`, `sub_30504`, `sub_30412`, `sub_3048B` |
| MIDI dispatch | `sub_3234C`, `off_4DF74` handlers `0x3428F/0x3429B/0x321E8/0x32218/0x322EF/0x3231F/0x323F9`, `funcs_34E3B` |
| SysEx | `sub_323A4/0x323A9/0x323AE`, `sub_3BB77`, `sub_351C4`, `sub_35104`, `sub_34F0B`, `sub_3503C` |
| Render/control | `sub_157AD`, `sub_17E79`, `sub_17BEE`, `sub_17D57`, `sub_17D9B`, `sub_17E12` |
| DSP kernels | `sub_16226`, `sub_18D6E`, `sub_18DBA`, `sub_18D3F`, `sub_18B5A`, `sub_18AC7`, `sub_18995`, `sub_18C7D`, `sub_1926A`, `sub_19366`, `sub_20927`, `sub_21153` |
| CPU/rate/stats | `sub_1618F`, `sub_1876C`, `sub_173B3`, `sub_17715`, `sub_27D12` |

## Rewrite gaps

- Recover exact voice fields/envelopes/filters/LFOs and the `sub_34E14` CC
  switch; the observable tables and `sub_16DE4` command-12 register writer are
  the bridge to the voice state.
- Recover the effects chain (reverb/chorus/variation) and map the `sub_208AF`
  subcommands (`0x1A/0x1B/0x1C` effect enables, `1/2/29` other engine modes).
- Decode the full SysEx parser (`sub_35145` and successors) for XG reset and
  parameter updates.
- Reproduce the float mode first for clarity, then compare against mode 2
  (MMX/integer) to choose the canonical portable arithmetic.
- Keep anti-debug handling separate: no anti-debug checks were found so far; if
  a new one appears, patch it out of the bridge/reference and omit it from the
  reimplementation.

## SGP2 Effect1 reverb and chorus (2026-12-26)

The S-YXG2006LE/SGP2 backend (`native/sxg_sgp2_engine.*` and
`native/sxg_sgp2_effect.*`) now ports the reference Effect1 effect chain
instead of the earlier fixed type-1 approximation:

- **State model:** `Sgp2Effect` keeps the helper A/B parameter arrays, manager
  reverb/chorus preset words and route words, and the renderer P/Q/delay
  state driven by `sub_1003DFC0`, `sub_1002CB40`/`sub_1002D6F0`,
  `sub_10038AB0`/`sub_10038B00`/`sub_10038C50`/`sub_10038D00`. Type writes
  initialize manager presets and apply the reference clamp/applier flow
  (`sub_10040450`, `sub_10040AF0`, `sub_10040E90`, `sub_1003E680`,
  `sub_1003E960`, `sub_1003F450`, `sub_1003EFA0`, `sub_1003EEC0`,
  `sub_1003ED80`, `sub_1003EE40`). XG reset loads the default Effect1 block
  through the reset path rather than replaying normal type-change presets.
- **Algorithms:** reverb internal IDs 1–18 use the generalized
  `sub_10046F40` kernel with helper-derived filters/delays/feedback and
  return/pan routes; chorus IDs 1–8 and 12–20 use `sub_100468C0` (kernel A)
  or `sub_10046B50` (kernel B for 4/5/6/13), prefilter `sub_10046870`, and
  the reference chorus/send mix and gate/ramp behavior. Type 0 disables the
  chain. Effect3/variation is parsed but audio-inert in the reference, so it
  has no audio path.
- **Live XG Effect1 edits:** `02 01 00..7D` writes update algorithm types,
  reverb parameters (offsets 2–11, 16–21), chorus parameters (offsets
  34–43, 48–53), reverb return/pan (12/13), and chorus return/pan/send
  (44/45/46). Routing updates port `sub_1002E540`/`sub_1002E720`/
  `sub_1002E9E0` and its attenuation tables; parameter writes go through
  the manager clamp tables and helper appliers. Offsets belonging to the
  audio-inert variation block remain ignored.
- **Reference-state validation:** after the latest parity pass, helper A/B
  parameters, renderer P/Q values, delay lengths, and cursor/phase state
  were dumped from `SGP2.OLD` and compared against the native effect object.
  The EEC0 magic-multiply slope arithmetic, exact A7/A8/A9 curve tables,
  F450 mode 0/1 Q lookup, renderer double-precision conversion/smoothing,
  B94=1 chorus delay base, and float32 reverb kernel arithmetic are matched;
  only unused helper A24/B62 and renderer scratch slots differ.
- **Verification:** reverb 1–18 and chorus 1–8/12–20 sweeps, live pre-note
  parameter edits, return/pan/send edits, and reset/default checks are
  compared with `SGP2.OLD` in `docs/09-effect-parity-validation.md`.
  F450 frequency tables are extracted for all reference rates (11025,
  22050, 33075, 44100, 48000, 96000); 44.1 kHz remains the verified SGP2
  parity target because the pre-existing SGP2 synth path is calibrated there.

## Variation routing, voice sends, and GS effect block (2026-12-25)

### Insertion and system variation routing

- `EffectDriver::apply_insertion_routing` ports `sub_38A61`: master volume,
  part volume, and expression attenuation from `byte_50188`; pan from
  `byte_50108` / `byte_50188[-pan]`; reverb/chorus offsets from `byte_4FA60`
  and `byte_F4543`; values are clamped by `sub_3877A` (`word_50008`) and
  written to driver word ids `24,15,20,21,3,6`.
- Setup (`sub_38A61`) updates target and current routing words immediately.
  Runtime part/master changes use `sub_3878F` (`set_insertion_routing_targets`)
  and `sub_38E0F` (`step_insertion_routing`), moving current words up to 8
  units toward targets per 432/448-frame drain through `sub_282F6`.
- System variation connection 1 (`sub_38882`) writes targets only and uses
  the same smoothing. `e1fd(9)` target words `id 4/7` stay under the driver's
  startup fade rather than being applied directly.
- Voice send refresh (`sub_36F41`) is applied both at note-on and for active
  voices on CC91/93/94/system changes; inserted selected parts mute direct
  dry/reverb/chorus sends and feed full variation send. Voice gain for
  inserted parts bypasses volume/expression/master (`sub_376C6`), while
  ordinary parts fold master volume into `part_effective_level`.
- `NativeEngine::refresh_insertion_routing_for_part` /
  `refresh_insertion_routing_for_master` wire CC7/10/11/91/93/94, XG/GS part
  volume/pan/sends, and master volume changes into the routing target and
  effect snapshot. `advance_eg_tick` advances the routing smoothing state.

### GS effect block `40 01 30..3F`

- GS Reset loads driver reverb type 2 with the captured reset parameter table
  and driver chorus type 1.
- Reverb macro/character select driver reverb types `{3,4,5,1,2,8,0,0}` and
  write captured 16-word driver parameter tables; pre-LPF/time map to driver
  reverb parameters 4/0; chorus macro and feedback/delay/rate/depth map
  driver chorus parameters. GS `0x35`/`0x39` are ignored to match the
  original driver. See `docs/08-progress-ledger.md` and
  `docs/09-effect-parity-validation.md` for probe evidence.
