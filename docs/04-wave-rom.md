# Wave ROM loading, metadata, and encryption

This is the current map of the S-YXG50 sample-ROM path. The important result is
that `sxgwave2.tbl` and `sxgwave4.tbl` are **not plain PCM**:

1. `sub_15E2A` (command 30) applies a whole-file transform to the encrypted
   file and stores the result at `engine+0x10028` (`engine+0x1002C` = length).
2. The metadata describes 16-byte **sample records**. Each record selects a
   region `[anchor - scale*A, anchor + scale*B)` in that stage-1 wave buffer.
3. The mode-1 voice renderers (`sub_28484` for 8-bit, `sub_28F14` for 16-bit)
   convert stage-1 sample bytes to signed PCM during playback:
   - 8-bit: `((byte ^ 0x5C) << 8) - 0x8000`, equivalent to signed
     `byte ^ 0xDC`;
   - 16-bit: `((word ^ 0x5CDC) - 0x8000)`, equivalent to signed 16-bit
     `word ^ 0xDCDC` (both bytes XORed with `0xDC`).

   Thus **all** sample regions (8-bit and 16-bit) use the same byte-wise
   second-stage XOR `0xDC`; the command-26 path applies that XOR directly
   through `sub_15E97`/`sub_16733`.

After applying these rules the data is plausible signed 8-bit / signed 16-bit
PCM. Pre-decoded wave files and a reproducible decoder are checked into
`rom/decrypted/` and `tools/sxg_rom.py`.

## Format inventory and native status

The native loader (`native/sxg_rom.*`, `native/sxg_voice.*`) currently handles
these S-YXG50-derived metadata/wave families (magic detection is in
`Metadata::parse`; SGP2 has its own parser/engine):

| Family / magic | Pre-voice & elements | Sample index / records | Drums | Wave data | Status |
|---|---|---|---|---|---|
| Classic S-YXG50 (`MU50 2MB V2.0`, `MU50 4MB V2.0`) | sections 11/12 `uint16` selectors; 78-byte elements; header bit 1 = two elements | sec15 `uint16 >> 4`; 16-byte records, BE24 A/B/C, format at `+0x0C` | sec0..3 maps, sec4/5 descriptors, sec6 `uint16` ext voices, root key `+0x12` | encrypted stage-1 ROM; signed PCM after XOR `0xDC` | Native + VST parity; supported |
| SXG-Create-NF big (`SXG MU100/128/2000`, or sec15 > 512) | 32-bit LE table byte offsets; 78-byte elements | sec15 32-bit LE 3-page 768 multisamples; records BE32 anchor `+9`, format `+0x0D` | big descriptors: BE24 A/B, 30-bit address + fmt bit31, root `+0x0A`, sec6 `uint32` ext voice | unencrypted unsigned U8/U16 `.UPCM`; MAP2 appendix rows | Native supported; MAP2 MU Basic/Native toggle wired (`MUBasic`, `--mu-basic/--mu-native`) |
| `S-YXG2018RU` | sec11/12 `uint16` selectors; 78-byte elements; header bit mask | sec15 256×u16 byte offsets (0 = record 0 chain); BE32 anchor, format `+0x0D` | RU descriptor fields (see below); sec6 `uint16` ext voices; root `+0x12` | plain signed 16-bit LE | Native A/B .999 corr vs VST on probe; supported |
| `TyRUS v2.000` | sec11/12 32-bit LE byte offsets; 79-byte elements (16-bit wave index `+0x00/+0x4E`) | sec15 32768×u32 byte offsets (0 = unused); BE32 anchor, format `+0x0D` | 23-bit A/B, BE24 anchor, root `+0x0A`, sec6 u32 ext voices | plain signed 16-bit LE; VST reader returns `~word` | Native A/B .996 corr vs VST; polarity applied in decode; supported |
| `Vampire Synth` | sec11/12 32-bit LE byte offsets; 79-byte elements; header byte 1 = element count (1..4), not flags | sec15 32768×u32 byte offsets; BE32 anchor stored in 16-bit frames (×2) | BE24 A/B/C (C×2), root `+0x0A`, sec6 u32 ext voices indexed by LE16 at `+0x10` | plain signed 16-bit LE + unsigned 8-bit (format bit 7) | Native supported; residual note-on envelope/delayed-decay level delta vs VST on some dual-element presets |
| `YmF-724m 44100` | sec11/12 `uint16` selectors; 78-byte elements | sec15 247×u16 byte offsets; BE32 anchor, format `+0x0D` | 16-bit A/B, BE32 anchor at `+0x17`, format `+0x1B`, root `+0x12` | plain signed 16-bit LE | Native A/B .999 corr vs VST; supported |
| SGP2 UTG (`UTG VPRM`) | separate zone/parameter tree (see SGP2 section) | separate 16-bit/24-bit zone records | section-8 drum setup | two-stage wave transform | Supported by `Sgp2Engine` (not the classic path) |

The `YmF-7x4-final` package is not a metadata/wave pair: its directory ships
only the self-contained `YmF-724-F.dll`/`.exe` and no `.bin`/`.smp` table, so
the native loader has no pair to open. The `Ymf-724m-88khz` pair
(`YmF-724m.bin` + `YmF-724m.smp`) is supported through the `YmF-724m 44100`
layout above.

S-YXG50-derived banks (classic, SXG-Create-NF big, and the hacked VST
variants) all share the canonical `Metadata`/`WaveBank` path in
`NativeEngine`. `Sgp2Engine` uses the separate UTG VPRM parser and its
zone/parameter-tree semantics, so the hacked S-YXG50 banks are not directly
loadable by `Sgp2Engine`; frontends auto-detect SGP2 metadata and dispatch to
the matching engine. A future shared bank layer would need a
descriptor/zone translation layer rather than another record-format flag.

## Set selection and load path

```mermaid
flowchart TD
    A["config waveset"] --> B{"waveset == 1?"}
    B -->|no| C["sxgbin21.tbl"]
    B -->|yes| D["sxgbin41.tbl"]
    C --> E["sub_27BF7: load metadata file"]
    D --> E
    E --> F["sub_27B54: copy 100-byte header"]
    F --> G["wave filename at header+0x10: SXGWAVE2.TBL / SXGWAVE4.TBL"]
    G --> H["sub_28093: ZwCreateFile/ZwReadFile whole wave file"]
    H --> I["command 30: sub_15E2A stage-1 whole-file transform"]
    I --> J["engine+0x10028 = stage-1 buffer; +0x1002C = length"]
    J --> K["metadata records select sample region + bit depth"]
    K --> L["stage-2: XOR 0xDC per sample byte (8-bit and 16-bit)"]
```

- `sub_15939` (0x15939): if `sub_15447("waveset") == 1`, select
  `sxgbin41.tbl`; otherwise `sxgbin21.tbl`.
- `sub_27BF7` (0x27BF7): convert ANSI path to UNICODE, load the entire metadata
  file with `sub_28093` (`ZwCreateFile` / `ZwQueryInformationFile` /
  `ZwReadFile`; page-rounded pool allocation), unload a previous set if the
  path changed (`sub_27BBE`), load the referenced wave ROM through
  `sub_27B54`, then send the metadata header to command 17 subcommand `0x14`
  (`sub_31AD9`).
- `sub_27B54` (0x27B54): copies the 100-byte metadata header, uses bytes
  `+0x10` as the wave filename, loads the whole wave file with `sub_28093`,
  calls command 30 (`sub_15E2A`) with the buffer and length, then frees the
  temporary file buffer.

## Metadata format (`sxgbin21.tbl` / `sxgbin41.tbl`)

Header (100 bytes, `0x64`):

| Offset | Size | Meaning |
|---:|---:|---|
| `0x00` | 16 | Product magic: `MU50 2MB V2.0` or `MU50 4MB V2.0` |
| `0x10` | 16 | Wave filename ASCII: `SXGWAVE2.TBL` or `SXGWAVE4.TBL` |
| `0x20` | 68 | 17 little-endian `DWORD` section sizes |
| `0x64` | variable | Section data |

Section pointers are formed cumulatively:

```c
uint32_t off = 0x64;
for (int i = 0; i < 17; ++i) {
    dword_F348C[i] = (sizes[i] == 0) ? NULL : metadata_base + off;
    off += sizes[i];
}
```

The 17 pointer globals are `0xF348C` through `0xF34CC`. The first 100 bytes are
copied to a stack buffer by `sub_31AD9`; the 17 pointers are stored by
`sub_31A23`.

### Metadata section consumers

| Sec | Size (2MB/4MB) | Main consumers | Observed role |
|---:|---:|---|---|
| 0 | `0x80` | `sub_3AF5F` | 128-entry program/voice map for default mode |
| 1 | `0x80` | `sub_3AF5F`, `sub_3B101` | 128-entry map for one bank/mode |
| 2 | `0x80` | `sub_3AF5F` | 128-entry map for `~`/XG-ish case |
| 3 | `0x80` | `sub_3AF5F`, `sub_3B101` | 128-entry map for `x`/case |
| 4 | `0x1f00` | `sub_39E97` | 256-byte voice/parameter blocks |
| 5 | `0x2490` | `sub_39EBB` | indexed byte pool (`< 0x6000` offsets) |
| 6 | `0xae` | `sub_3A916` | 87-entry `uint16` offset table into section 13 |
| 7 | `0x80` | `sub_3F468` | program-to-zone-map selector |
| 8 | `0x80` | `sub_3F468` | program-to-zone selector |
| 9 | `0x80` | `sub_3F468`, `sub_3B101` | program-to-zone selector |
| 10 | `0x80` | `sub_3F468` | program-to-zone selector |
| 11 | `0x1800` | `sub_3F468`, `sub_3B101` | 16-bit zone/offset index table |
| 12 | `0x3800` | `sub_3F468` | 16-bit zone/offset index table |
| 13 | `0xfb2a` | `sub_3A916`, `sub_3F468` | large zone/voice descriptor table |
| 14 | `0x5cae` | `sub_3F468` | secondary zone/descriptor table |
| 15 | `0x1ec` | `sub_3F56F` | 246 `uint16` offsets into section 16 (`>>4` = record index) |
| 16 | `0x44a0`/`0x4410` | `sub_3F56F` | 1,098 / 1,089 16-byte sample records |

Capital-tone fallback in the S-YXG50 path mirrors the original driver/VST:
sections 0..3 are drum program-to-block maps for GS (`0`), XG bank 127 (`1`),
SFX bank 126 (`2`) and GM2/GS bank 120 (`3`). `NativeEngine` keeps per-bank
saved drum programs (127 and 120, initially 0), a bank-0 LSB slot and a
bank-121 LSB slot; missing variation rows/voices use those slots or the
bank LSB-0 capital tone, while unknown/64/126 banks commit silent instead of
borrowing bank 0/0. Classic drum blocks may reference external voices through
section 6 (16-bit offsets into section 13); this path is now enabled for
classic tables as well as big tables.

`sub_3F56F` scans the 16-byte records in section 16 from an index derived from
section 15 until the record's high byte covers the requested key/velocity.
Each record's bytes 14 and 15 contain the low/high range (`byte15 & 0x7F`,
with `0xFF` used by record 0 as a special/all-range value).

### Pre-voice element tables (sections 13/14)

`sub_3F468` resolves a pre-voice definition from the index tables
(sections 7–12) into section 13 (`dword_F34C0`) or section 14
(`dword_F34C4`). A 16-bit selector `> 0x8000` uses section 14; otherwise it
indexes section 13 at `2 * value`.

Each pre-voice definition has a 2-byte header followed by 1 or 2 78-byte
elements:

```text
[0]      pre-voice id
[1]      flags: bit 1 selects two elements; bit 0 selects element 0
[2+i*78] element i (i = 0 or 1), 78 bytes
```

Evidence: `sub_3AFDB` returns `1 + ((header[1] & 2) != 0)`, and `sub_3AFF8`
returns `base + 2 + 78*i` only when `(header[1] >> i) & 1` is set.

The first five bytes of each element are verified by `sub_3B01D` (key/velocity
zone matching) and `sub_3A916`/`sub_3F468` (selection):

| Element offset | Field | Evidence |
|---:|---|---|
| `0` | section-15/16 sample selector index | passed to `sub_3F56F` path |
| `1` | key range low | `sub_3B01D` compares against note key |
| `2` | key range high | `sub_3B01D` compares against note key |
| `3` | velocity range low | `sub_3B01D` compares against velocity |
| `4` | velocity range high | `sub_3B01D` compares against velocity |

The remaining 73 bytes carry the oscillator/envelope/filter/LFO element
parameters. `sub_3F468` selects the definition; `sub_3B06F`, `sub_3A916`,
`sub_3A263`, and `sub_3A4F8` walk the elements and link the selected sample
record (`elem+0` → `sub_3F56F` → section 16) into voice state.

### Sample-record lookup key (driver `sub_3BE91` + `sub_3BF26`)

`sub_3F56F` does **not** receive the raw MIDI note. Before lookup,
`sub_3BE91` applies element byte 15's key-scaling curve around element byte
16's center key (`{100, 50, 20, 10, 5, 0}%`; byte 15 == 5 leaves the center
key). For example, for delta = note - center and percentage p, positive delta
uses truncating `delta*p/100 + center`, while negative delta floors the
scaled term (`center - floor((-delta*p)/100)`).

`sub_3BF26` then computes the final lookup key as:

```
key = key_scaled + (elem[13] - 64) + part_note_shift + master_transpose
key = clamp(key, 0, 127)
```

`elem[13]` is a signed transpose centered at 64, `part[183]` is part note
shift, and `part[8]` / `byte_CF1DE` supply the master/key-shift terms
(64-centered; the XG voice-setup path uses `part[8]` with a 64 center).
Metadata sample-record key ranges (`record+14`/`record+15`) are matched
against this transformed key, not the played MIDI key. Verified with driver
dumps: PC31/LSB64 (elem13=52) shifts the selector-78 boundaries from record
keys 63/74/96/127 to driver notes 75/86/108/127; PC7/LSB65 element1
(elem13=83) selects record 978 for note50 (effective key 69); XG master
transpose +2 shifts the PC31 boundary from note76 to note74. Element byte 8
does not shift the lookup key.

### Portamento source-key and glide semantics (`sub_3A483` / `sub_3BE91` / `sub_36971`)

The XG polyphonic path (`sub_3A483`) records the previous note in part+203
(default 60) or, when an active gliding work item exists, its stored source
key; CC84 supplies the explicit portamento-control source. `sub_3A15A` can
select the highest active gliding source `workitem+137` when the part/voice
state is still overlapping.

While portamento is active, `sub_3BE91` uses the higher of source and target
as the transformed sample-lookup/pitch key: descending portamento uses the
source key, ascending uses the target key. `sub_36971` then computes

```
v5 = byte_50D18[elem[15]] * (target_key - source_key)   // cents
```

with `byte_50D18 = {100,50,20,10,5,0}`. A descending voice starts at the
source-key base and glides by `v5` (`sub_36866`); an ascending voice starts at
`-v5` and glides to the target-key base. CC5=0 snaps to the final base.
Consequently, multi-sampled patches can land on a different sample record than
the static target note: program 7/bank 65 note 62->50 selects the note-62
record and ends at pitch word `0xF6CA` (source record shifted -1200 cents),
while 50->62 uses the note-62 target record and ends at `0x06CA`. Native
renders of those probes and F-Zero ch7's 124-137 s portamento section match
the direct mode-1 driver after applying this rule.

### Analog Kit note 61 drum descriptor (bank 127/0, MIDI program 25)

Analog Kit is the XG drum preset at MIDI program 25 (1-based PC26). Note 61
(C#4) selects section-5 descriptor offset `0x5a0`: `desc[1]=105`, root key
`desc[18]=78`, 16-bit sample anchored at `0x2c08c0` with `a_before=3468` and
`b_after=0`, `desc[14]=16`, `desc[15]=126`, `desc[27]=0`. Its descriptor
byte 9 (the receive-Note-Off flag copied by `sub_3A883` into voice+141) is 0,
so it is a one-shot voice that ignores Note Off and retires at sample end;
`desc[14]/desc[15]` are release/decay parameters, not the one-shot selector.
The sample is short (3468 frames, 0.157 s at natural rate), and its envelope
ends at 0.72 s absolute for a 0.5 s onset in 4MB, 2MB, big-layout
`SXGMU1KX`, SGP2.OLD and native SGP2 probes, with matching RMS/tails against
VST and WDM. Note 28 is different: `desc[9]=1` with nonzero
`desc[14]=30`/`desc[15]=127`, so the driver/VST release it on Note Off
(148 ms tail versus ~1.3 s when Note Off is absent); native previously used
the incorrect `desc[14]/desc[15]` heuristic and ignored that Note Off. Keys
49/51/52/53/55/57/59 are the analog-kit cymbals; their looped samples sustain
until the envelope decay target, and VST's near-silent voice retirement
threshold cuts their final sub-0.1%-FS tails ~0.1-0.6 s earlier than WDM/native
while envelopes and spectra agree above that floor.

XG Drum Setup NRPN attack/decay overrides do not scale the already-built
envelope rate value by a power of two: they add the centered override
(`value - 64`) to the legacy drum descriptor's rate indices before table
lookup (`desc[13]` attack, `desc[14]` decay, `desc[15]` decay2, clamped
0..127). For Analog Kit note 46, `decay=80` therefore shifts the decay index
from 100 to 116 (`kEnvRateTable` 163840 -> 753664) and shortens the one-shot
tail to the reference ~0.32 s drop; scaling the field directly was too weak
and left the tail ~0.5 s. This also fixes channel 11's Analog Kit note 46
NRPN decay in `oxygen_badtest.mid`.

## 16-byte sample record layout

Record `i` is at `section16 + i*16`. Parsing from `sub_352F6` and
`sub_16B05`:

| Offset | Size | Field | Notes |
|---:|---:|---|---|
| `0x00` | 1 | flags0 | 0 for normal samples; record 0 has `1` |
| `0x01` | 1 | byte1 | likely base pitch/key-related |
| `0x02` | 1 | byte2 | unknown |
| `0x03..0x05` | 3 | `A` (24-bit BE) | bytes before anchor; multiplied by `scale` |
| `0x06..0x08` | 3 | `B` (24-bit BE) | bytes after anchor; multiplied by `scale` |
| `0x09..0x0b` | 3 | `C` (24-bit BE) | anchor offset in stage-1 wave buffer |
| `0x0c` | 1 | flags12 | bit 7 set = 8-bit sample; clear = 16-bit sample; low bits also used as voice parameter |
| `0x0d` | 1 | byte13 | observed 0 |
| `0x0e` | 1 | key/range low | |
| `0x0f` | 1 | key/range high | low 7 bits; high bit/special value used by record 0 |

The sample region is:

```
scale = (byte12 & 0x80) ? 1 : 2     // 8-bit vs 16-bit element step
start = C - scale * A
end   = C + scale * B
```

All 1,098 (2 MB) and 1,089 (4 MB) records satisfy
`0 <= start <= end <= wave_size`. The records can share samples (overlapping
ranges), so decryption must XOR the **union** of 8-bit intervals, not each
record naively.

Why `scale` is 1 or 2 is visible in `sub_16B05`: when `(byte12 & 0x80) == 0`,
command 12 parameter `1536` sets a voice flag `0x200`; `sub_16B05` then uses
`scale = (flag_0x200 ? 2 : 1)` and computes:

```
voice+48 = C
voice+32 = C - scale * A
voice+44 = C + scale * B
```

That is the start/anchor/end state used by sample playback.

## First-stage whole-file transform — `sub_15E2A` (0x15E2A)

Inputs from command 30:

- `arg1` = length in bytes,
- `arg2` = engine global `dword_57390`,
- `arg3` = pointer to the encrypted wave file buffer.

The function allocates a page-rounded output buffer with `sub_27EF4(length)`
and stores `engine+0x10028 = output`, `engine+0x1002C = length`. The exact loop
(verified from assembly at `0x15E5E`):

```c
uint8_t key = 0x5D;
uint8_t counter = 0;
for (size_t i = 0; i < length; ++i) {
    uint8_t t = ciphertext[i] ^ key ^ counter;
    key = (uint8_t)~key;                  // 0x5D, 0xA2, 0x5D, ...
    uint8_t r = (uint8_t)((t << 4) | (t >> 4));  // ROL8(t, 4)
    output[i] = r ^ 0x5C;
    ++counter;                            // 8-bit wrap
}
```

Python:

```python
def decrypt_wave_stage1(data: bytes) -> bytes:
    out = bytearray(len(data))
    key, ctr = 0x5D, 0
    for i, b in enumerate(data):
        t = b ^ key ^ (ctr & 0xFF)
        key = (~key) & 0xFF
        out[i] = (((t << 4) | (t >> 4)) & 0xFF) ^ 0x5C
        ctr = (ctr + 1) & 0xFF
    return bytes(out)
```

The inverse can be written as:

```python
def encrypt_wave_stage1(data: bytes) -> bytes:
    out = bytearray(len(data))
    key, ctr = 0x5D, 0
    for i, plain in enumerate(data):
        v = plain ^ 0x5C
        t = ((v << 4) | (v >> 4)) & 0xFF
        out[i] = t ^ key ^ (ctr & 0xFF)
        key = (~key) & 0xFF
        ctr = (ctr + 1) & 0xFF
    return bytes(out)
```

### Command 11 alternative path

`sub_15EE8` case 11 (inline at `0x160A3`) stores `arg1`/`arg2` at
`engine+0x10028/+0x1002C`, then XORs the `arg1` buffer in place with `0x5C`:

```c
engine->wave_ptr = (void *)arg1;
engine->wave_len = arg2;
for (i = 0; i < arg2; ++i)
    ((uint8_t *)arg1)[i] ^= 0x5C;
```

This is distinct from command 30 and does not allocate a new buffer.

## Second-stage per-sample decode

`sub_359E7` (0x359E7, called from `sub_3CFD0`) resets sample/render state
(`unk_F45E0`, etc.) and captures the current wave base pointer:

```c
dword_F45D8 = sub_15E8B();   // returns *(engine + 0x10028)
```

`sub_352F6` reads a sample record into the global sample setup variables:

```c
dword_F45D4 = record.B;                  // post-anchor length
dword_F45D0 = record.C;                  // anchor
byte_F45CB  = record.flags12;            // bit 7 = 8-bit/16-bit flag
dword_F45CC = max(0, record.A - pitch);  // pre-anchor length adjusted by pitch/key term
```

`sub_357FB` then sends these values through the command-12 bulk parameter writer
(`sub_318BA`/`sub_31962` build a packed `{param, value}` array in
`dword_EB780` and call command 12 with `arg1 = 0x80000000`). The voice fields
include:

- parameter 1600 → voice `+328` (`C`),
- parameter 1728 → voice `+324` (`B`),
- parameter 320 → voice `+320` (`A - pitch term`),
- parameter 1536 → voice flag / format byte (`flags12`).

For the **command 26 / sample-construction path**, `sub_30BD6` calls
`sub_15E97(src, len)` which allocates a page-rounded copy and calls
`sub_16733(src, dst, len, 0xDC)`. `sub_16733` is a simple broadcast XOR:

```c
for (i = 0; i < len; ++i)
    dst[i] = src[i] ^ fill_byte;   // fill_byte = 0xDC
```

The observed wave data matches that XOR for 8-bit sample regions:

- For all 923 8-bit records in `sxgbin21.tbl`, XOR 0xDC lowers the mean absolute
  sample-to-sample delta for 922/923 records.
- For all 838 8-bit records in `sxgbin41.tbl`, it lowers the delta for 837/838.
- Example (2 MB record 1, `start = 884034`, `A=4047`, `B=3204`): stage-1 bytes
  begin `dd d8 db d6 ...`; after `^ 0xDC` they begin a smooth signed waveform
  `01 04 07 0a 0d 0f 12 15 ...`.
- 16-bit records (`byte12 & 0x80 == 0`) are also XORed per byte by `0xDC`.
  `sub_28F14` computes `((word ^ 0x5CDC) - 0x8000)`, which is the signed
  16-bit value of `word ^ 0xDCDC`; e.g. 4 MB record 1 at `C - 2*A = 2,589,892`
  begins with stage-1 bytes `23 23 af 23 ...`, giving signed samples
  `-1, -141, -553, -1655, ...` after the second-stage XOR. Raw stage-1 16-bit
  values are an offset-binary/encoded representation, not direct PCM; the
  earlier direct-PCM interpretation was incorrect.

The playback conversion is isolated in `sub_28484` (8-bit) and `sub_28F14`
(16-bit) in `docs/decompiled/`; both subtract `0x8000` after the XOR, yielding
signed PCM. The portable decoder therefore applies the XOR to the union of
**all** sample regions (8-bit and 16-bit).

### Empirical coverage

| Set | Records | 8-bit records | 16-bit records | 8-bit union bytes | 16-bit union bytes | Uncovered wave bytes |
|---|---:|---:|---:|---:|---:|---:|
| 2 MB (`sxgbin21`) | 1,098 | 923 | 175 | 2,034,963 | 882 | 57,149 |
| 4 MB (`sxgbin41`) | 1,089 | 838 | 251 | 3,370,063 | 837,330 | 92,083 |

No 8-bit and 16-bit intervals overlap. Overlaps within the same format are
common (multiple key zones share a sample); use the union of intervals when
decrypting in place.

## Permanent decrypted artifacts

Checked into this repository:

| File | Size | SHA-256 | Contents |
|---|---:|---|---|
| `rom/decrypted/sxgwave2.plain.bin` | 2,092,994 | `04076db3edc193824ab72514bb3c17a53ef3c1bac6534d102715cd1be523d70f` | 2 MB stage-1 transform with all sample regions XOR 0xDC; mixed signed 8-bit / signed 16-bit LE sample regions |
| `rom/decrypted/sxgwave4.plain.bin` | 4,299,476 | `44f90705a030b167c7a38e9b53e1a9267f8025fd74bad76b5d62d825c1061f90` | 4 MB equivalent |
| `rom/decrypted/sxgwave2.manifest.json` | — | — | Metadata and complete record table for 2 MB |
| `rom/decrypted/sxgwave4.manifest.json` | — | — | Metadata and complete record table for 4 MB |

The original encrypted `sxgwave2.tbl` / `sxgwave4.tbl` remain untouched. The
plain files are for a portable engine or analysis; they are **not** drop-in
files for the original XP driver (which expects to perform command 30 itself).
The native loaders accept them directly with the matching original metadata,
e.g. `--meta sxgbin41.tbl --wave rom/decrypted/sxgwave4.plain.bin` (or the
same paths in `meta_bank`/`wave_bank` in `config.ini`). Auto-detection compares
sample smoothness across signed plain PCM, stage-1, encrypted, and unsigned
UPCM candidates.

## SXG-Create-NF big-layout tables and `.UPCM`

The native ROM loader also accepts the patched-table format produced for the
MU100/MU128/MU1000/MU2000 models by SXG-Create-NF (for example the
`SXGMU1KX.TBL` + `SXGMU1KX.UPCM` pair from an S-YXG1000 plugin folder).
Compared with the classic S-YXG50 layout:

- voice program maps and the ext-drum-voice offset table use 32-bit LE byte
  offsets from voice bank A;
- the wavedata offset table uses 32-bit LE entries and supports 768
  multisamples in three pages (entries 256..511 for bank B and 512..767 for
  page 2, whose start is stored in entry 768);
- wavedata records hold a 32-bit sample address at `+0x09` and the format byte
  at `+0x0D`;
- drum descriptors use a 24-bit start/loop length, a 30-bit address with the
  format in the top two bits, an LE 16-bit ext-voice index at `+0x10`, and the
  root key at `+0x0A`;
- `.UPCM` wave data is unencrypted unsigned U8/U16LE PCM and is converted to
  the engine's signed-PCM/stage-1 representation at load time. The conversion
  must cover internal drum sample ranges from section 5 as well as section-16
  wavedata records: big-layout kit keys such as snare (40), china/crash (52),
  and conga (64) reference section-5 sample regions directly, and leaving them
  unsigned produces a large DC offset and loud clipped distortion. The
  unsigned-to-signed conversion and the stage-1 XOR pass both use the union
  of section-16 records and section-5 drum ranges; depth `0` means every
  sample region, so 8-bit drum ranges must not be skipped there (open hihat
  key 46 and crash key 52 depend on this). Big-layout ext drum voices select
  their sampled record using element byte `+0x0D` as the wave slot, not the
  fixed reference key `0x40`; selecting by `0x40` picks the wrong sample and
  shifts ext drum keys such as 81/83 far off pitch.
- Drum descriptor byte `+0x02` is the per-key level byte. `sub_377B6` scales
  the pre-voice/element base volume by `(descriptor[2] + 1) >> 7` for both
  internal and external drum voices in XG drum mode. MU1000 standard-kit
  cymbal keys (for example Ride 1, converted with a low trimmed level byte)
  therefore become unusually loud if an external voice ignores the descriptor
  level and uses only its element volume.

`Metadata::parse` detects the big layout from the model magic or the
wavedata-offset table size and keeps the MAP2 appendix's MSB 48/LSB row
available. The native player/tool/CLAP paths share `wave_to_stage1` so classic
encrypted waves, `rom/decrypted/*.plain.bin`, and `.UPCM` all load through the
same `--meta`/`--wave` (or `config.ini`) path.

### MAP2 appendix and MU tone map

SXG-Create-NF "Full" tables append a `MAP2` appendix after all 17 sections
(`table_end` = `0x64 + sum(section_sizes)`):

| Offset (from appendix) | Size | Meaning |
|---:|---:|---|
| `+0x00` | 4 | `"MAP2"` |
| `+0x04` | 1 | Default tone map: `0` = MU100 Native, `1` = MU Basic |
| `+0x05` | 1 | Nonzero when the shared MSB 48/LSB row exists at `+0x408` |
| `+0x08` | `4*128` | MU Basic drum program rows for sections 0..3 (GS/XG/SFX/GM2) |
| `+0x208` | `4*128` | MU Basic bank-map rows for sections 7..10 (GS/SFX/XG/GM2) |
| `+0x408` | 128 | Shared MSB 48/LSB bank row (same in both maps) |

`metadata_map_byte()` swaps only sections 0..3 and 7..10 to the appendix
rows when MU Basic is selected; sections 4..6, 11..16 and the MSB 48 row are
shared. `NativeEngine` initializes its map from `+0x04`; `config.ini`
`MUBasic=1`/`0` (or `mu_basic_voice_map`) and
`sxg_native_play`/`sxg_native_tool` `--mu-basic`/`--mu-native` override it.
`NativeEngine::set_mu_basic_voice_map()` re-resolves active programs on all
parts, so the next note uses the selected map.

## Hacked S-YXG50 VST variant banks (RU/TyRUS/Vampire/YmF)

The Yamaha TyRUS, S-YXG2018RU, VampireXG and YmF-724m VST packages ship
patched `S-YXG50.dll` engines with modified 100-byte metadata headers,
modified section-15/16 tables, and plain-PCM wave files. They share the
100-byte header / 17 LE32 section sizes layout, with `header_flags` at
`+0x1F` bit 0 set (no stage-1 encryption); bit 7 is the embedded-wave flag.
Native `RomLayout` values are `Sxg2018Ru`, `TyRus`, `Vampire`, `Ymf724`.

### Pre-voice / element formats

| Layout | Pre-voice table | Selector/offset rule | Header byte 1 | Element stride | Wave index | Pitch trim |
|---|---|---|---:|---:|---|---|
| `Sxg2018Ru` | sec11/12 row×128 `uint16` | selector `> 0x8000` → sec14 `(sel&0x7fff)*2`; else sec13 `sel*2` | bitmask (`0x03` = 2 elems) | 78 | `elem[0]` (0xFF dynamic) | `elem[76] \| elem[75]<<7` |
| `Ymf724` | same as RU | same as RU | bitmask | 78 | `elem[0]` | same as RU |
| `TyRus` | sec11/12 `uint32` byte offsets into sec13+14 | direct byte offset | bitmask | 79 | `elem[0] \| elem[0x4E]<<8` | `(elem[75]<<8) \| elem[76]` |
| `Vampire` | sec11/12 `uint32` byte offsets into sec13+14 | direct byte offset | element count 1..4 | 79 | `elem[0] \| elem[0x4E]<<8` | `(elem[75]<<8) \| elem[76]` |

All variants keep the same 78-byte element field meanings as the classic
layout (`0` wave index, `1/2` key range, `3/4` velocity range, `13/14`
coarse/fine pitch, `15/16` key-scale index/center, `31` resonance base,
`33` filter cutoff index, `34..41` filter key scaling, `42..54` filter EG,
`55` element volume, `65` element pan, `69..77` amp envelope/LFO fields);
TyRUS/Vampire append byte 78 as the high wave-index byte. True value of the
TyRUS/Vampire sample bounds parser uses `(elem[75]<<8)|elem[76]`, with
`0xFFFF` wave index treated as dynamic/no trim.

### Placeholder variation pre-voices

Vampire and TyRUS allocate a section-12 table entry for every program in
variation rows, including unsupported programs. Missing entries are not null
offsets; they point to placeholder pre-voices whose 16-byte ASCII name sits
immediately before the pre-voice header. `NativeEngine` treats these exact
placeholder names as absent during bank-0 variation resolution: if the
selected LSB row has no real voice for the requested program,
`resolve_active_patch()` retries bank 0 LSB 0 with the same program (capital
tone) instead of committing a silent/placeholder patch. Real variation entries
remain on their selected LSB.

| Bank | Placeholder name before header (16 bytes) | Shipped-bank occurrences | Detection |
|---|---|---|---|
| VampireXG | `NNN = Grand Pno ` or `NNN = Empty     `, where `NNN` is the zero-padded three-digit program | 15,178 entries across 125 of 128 section-12 rows; row 64 (LSB 64) has 88 placeholders / 40 real programs, row 1 has 118 / 10 | Exact 16-byte name and `NNN` must match the requested program; real `NNN = ...` entries such as the GM2 row 4 voices stay valid |
| TyRUS | `      FREE      ` (six spaces, `FREE`, six spaces) | 15,458 entries across 126 of 128 rows; 68 rows are entirely `FREE` | Exact 16-byte match only; real names that merely end in `FREE      ` stay valid |

Concrete fallback examples:

- **VampireXG bank 0/LSB 64:** `Vampire.bin` row 64 has 88 placeholder
  programs. Program 27 (1-based PC 28, CleanGt2) points to `027 = Grand Pno `
  and falls back to bank 0 LSB 0 program 27; real row-64 programs (for example
  program 4, 1-based PC 5) stay on LSB 64.
- **TyRUS bank 0/LSB 1:** `TyRUS.bin` row 1 has only 10 real programs
  (`0..7, 11, 12`) and 118 `FREE` entries. Program 48 (1-based PC 49,
  Strings 1), program 68 (PC 69, Oboe), and program 71 (PC 72, Clarinet) are
  `FREE`, so they fall back to the same program in bank 0 LSB 0. This fixes
  `AB_Obstacle.MID` channels 6, 7, 11, 13, 14 and 16, which select bank
  MSB 0/LSB 1 with programs 68/71/48. Rows 89 and 94 are entirely `FREE`;
  rows 2 and 3 have 8 and 10 real programs respectively.

### Sample records and section 15

All four layouts use the big-layout 16-byte record geometry: `A`/`B` are
BE24 at `+0x03`/`+0x06`, anchor is BE32 at `+0x09`, format byte at `+0x0D`
(bit 7 = 8-bit), key range at `+0x0E`/`+0x0F` (low 7 bits / sign bit stops
scan). Differences:

| Layout | Section 15 entries | Record anchor | Special behavior |
|---|---|---|---|
| `Sxg2018Ru` | 256×`uint16` byte offsets | BE32 bytes | offset `0` is a valid record-0 chain |
| `Ymf724` | 247×`uint16` byte offsets | BE32 bytes | offset `0` valid |
| `TyRus` | 32768×`uint32` byte offsets | BE32 bytes | offset `0` = unused; reader returns bitwise `~word` (XOR 0xFFFF), applied as polarity inversion in native wave decode |
| `Vampire` | 32768×`uint32` byte offsets | BE32 stored in 16-bit sample frames, multiplied by 2 | offset `0` = unused; some records use 8-bit format |

Because section 16 contains names/strings/gaps in TyRUS/Vampire, native
sample-region scanning walks only records reachable from section-15 index
chains plus internal section-5 drum descriptors; walking every 16-byte chunk
would incorrectly treat strings as wave bounds.

### Drum descriptors and external voices

| Layout | `A` (before anchor) | `B` (after anchor) | `C` (anchor) | Format | Root key | Internal marker | Ext table |
|---|---|---|---|---|---|---|---|
| Classic | BE16 `+19` | BE24 `+21` | BE24 `+24` | `+27` | `+18` | `d[16]==0xFF` | sec6 `uint16` |
| SxgBig | BE24 `+18` | BE24 `+21` | BE32 `+24` (flags bit7 from address bit31) | address bits | `+10` | `d[17]==0xFF` | sec6 `uint32`, index LE16 `+16` |
| `Sxg2018Ru` | BE24 `+19` | BE16 `+22` | BE32 `+24` | byte 0 | `+18` | `d[16]==0xFF` | sec6 `uint16` |
| `TyRus` | BE24 `+18` | BE24 `+21` | BE24 `+24` | byte 0 | `+10` | `d[16]==0xFF` | sec6 `uint32` indexed by `d[17]` |
| `Vampire` | BE24 `+18` | BE24 `+21` | BE24 `+24`, ×2 | byte 0 | `+10` | `d[17]==0xFF` | sec6 `uint32` indexed by LE16 `+16` |
| `Ymf724` | BE16 `+19` | BE16 `+21` | BE32 `+23` | `+27` | `+18` | `d[16]==0xFF` | sec6 `uint16` |

The native engine uses `decode_drum_sample_record()`/`is_internal_drum_descriptor()`
for these layouts and keeps the legacy classic fallback paths unchanged.
TyRUS/Vampire drum keys in the shipped banks are external voices through
section 6 (all target descriptors have the external marker). External drum
voices follow their pre-voice element's amp envelope and delayed-decay target
like melodic voices; only legacy descriptor drums force the final silent drum
stage. This keeps held one-shot cymbals (for example VampireXG bank 127 kit 0
Crash/Ride notes) sounding for the full sample instead of stopping at the
initial envelope transition.

### Wave encoding

Variant `.smp`/`.bsm` files are plain PCM rather than the classic encrypted
stage-1 stream: 16-bit signed little-endian samples, plus unsigned 8-bit
samples (centered at `0x80`) where a record's format bit 7 is set. Native
 `decode_wave(..., "auto" | "variant")` returns `variant-pcm`: it shifts only
 8-bit region bytes by `0x80`, leaves 16-bit samples signed, and for TyRUS
 bitwise-inverts 16-bit sample regions (XOR `0xFF` per byte) to match the
 patched DLL's `~word` reader polarity. RU/YmF and Vampire do not invert.

For playback, `WaveBank::from_sygx50` converts variant PCM directly to the
engine's stage-1 view in place and stores only `stage1` (the plain `pcm` copy
is SGP2-only), avoiding multi-gigabyte duplication for the ~1.44 GB VampireXG
`.bsm`. The file-backed frontends (`sxg_native_play`, `sxg_native_tool
native-render`, CLAP/VST2) use `WaveBank::from_sygx50_file`, which streams
variant PCM into fixed-size stage-1 chunks (4 MiB default) and applies the
same XOR transform per chunk so 32-bit hosts do not need one contiguous
wave-sized allocation. The engine reads chunked banks through the chunk
table; `WaveBank::from_sygx50_variant_in_place` exposes a non-owning view for
frontends that own the buffer, which the WebAssembly ABI uses to adopt the
caller's wasm-heap wave allocation without copying it.

## Decoder tool

`tools/sxg_rom.py` supports:

- `info` — inspect metadata record counts and section sizes;
- `decrypt` — decode a wave ROM; `--format auto|encrypted|stage1|plain`;
- native `sxg_native_tool rom-decode <meta> <wave> <out> [auto|variant|...]`
  accepts the hacked VST banks and reports `input format: variant-pcm`;
  `rom-info` reports `layout: s-yxg2018ru|tyrus|vampire|ymf-724` and MAP2
  defaults;
- `roundtrip` — verify the stage-1 inverse and sample-region XOR round-trip.

Auto-detection compares sample smoothness of the plain, stage-1, and encrypted
candidates, so it accepts:

- original encrypted `sxgwave*.tbl`,
- the driver's stage-1 buffer (`sub_15E2A` output, before the second-stage XOR),
- already-plain mixed sample data.

Examples:

```bash
python tools/sxg_rom.py info --meta sxgbin21.tbl
python tools/sxg_rom.py decrypt --set 2MB --out rom/decrypted/sxgwave2.plain.bin \
    --manifest rom/decrypted/sxgwave2.manifest.json
python tools/sxg_rom.py decrypt --set 4MB --out rom/decrypted/sxgwave4.plain.bin \
    --manifest rom/decrypted/sxgwave4.manifest.json
python tools/sxg_rom.py roundtrip --meta sxgbin21.tbl --wave sxgwave2.tbl
```

Verified during creation:

- encrypted, stage-1, and plain inputs all decode to the same plain bytes;
- auto-detection reports `encrypted`, `stage1`, and `plain` correctly for the
  three input forms;
- `roundtrip` passed for both 2 MB and 4 MB sets;
- re-running `decrypt` on `sxgwave2.plain.bin` is idempotent.

## S-YXG2006LE / SGP2 (`UTG VPRM`, `sxgbnw6l.tbl`, `sxgdat6l.tbl`)

The S-YXG2006LE engine (`SGP2.OLD` / `S-YXG2006LE.dll`) uses a newer engine and
a separate metadata/wave pair. The metadata magic is
`UTG VPRM 06 07 28 15 28\0`; the 10-entry little-endian offset table starts at
`0x18` (indices 7 and 9 are absent, `0xFFFFFFFF`). Observed sections:

| Sec | Offset | Size | Role |
|---:|---:|---:|---|
| 0 | `0x40` | `0x4000` | `bank_map[msb][lsb]` -> row |
| 1 | `0x4040` | `0x5700` | `program_map[87][128]` u16 -> voice index |
| 2 | `0x9740` | `0x297a8` | 754 u32 offsets + voice records (headers, groups, zones) |
| 3 | `0x32ee8` | `0x489a4` | 6048 u32 offsets + variable parameter records |
| 4 | `0x7b88c` | `0x200` | 4 x 128-byte key-zone curves |
| 5 | `0x7ba8c` | `0x21400` | 1064 x 128-byte velocity-zone curves |
| 6 | `0x9ce8c` | `0x9b64` | 1989 x 20-byte sample records |
| 8 | `0xa69f0` | `0x8550` | 1422 x 24-byte drum setup entries (18 kits x 79 notes) |

Voice records start with a 16-byte header (`+2` = group count). Each group has
a 12-byte header (`+1` = entry count) followed by 16-byte zones. Zone bytes
`+0/+1` are key high/low, `+2/+3` velocity high/low, `+6` layer flags, and
`+12` is the section-3 parameter record index. Group key transposition uses
signed-7-bit `group[2]` and the SGP2 group key-scaling table
(`{100,50,20,10,5}` percent, mode `group[4] & 7`). `group[7]` is the
group pan position and `group[5]` is a signed-7-bit fine-pitch offset in
units of `25/32` cent (`sub_10014D20`; stereo/layered pairs commonly carry
opposite signed values).

Sample record fields verified from `sub_10017050`/`sub_10034590`:

| Offset | Size | Meaning |
|---:|---:|---|
| `+0x00` | 1 | root key (`byte0 & 0x7f`); bit 7 selects the special pitch path |
| `+0x01` | 1 | signed-7-bit coarse pitch offset (100 cents per unit) |
| `+0x02` | 1 | signed-7-bit fine pitch offset (`25 * value / 32` cents) |
| `+0x03` | 1 | signed-7-bit sample pitch term (element+260 = 2 * signed7) |
| `+0x04` | 1 | setup level/pan sample index (base level in `sub_1000C290`) |
| `+0x05` | 1 | sample mode in low 3 bits (3 = 16-bit mono PCM); higher bits runtime |
| `+0x06` | 1 | bit 7 selects one-shot stop-at-end, bit 6 alternate loop flag, low 6 runtime |
| `+0x07` | 1 | low 5 bits runtime field |
| `+0x08` | 4 | loop anchor in 4-byte units (byte anchor = 4 * value) |
| `+0x0c` | 4 | attack/negative offset in 16-bit sample frames |
| `+0x10` | 4 | forward/loop length in 16-bit sample frames |

The PCM region is `[anchor - 2*attack, anchor + 2*loop)`; all 1,989 shipped
records satisfy `0 <= start <= end <= wave_size` and the union of regions covers
the wave ROM except the trailing signature/tail. For melodic playback the
reference engine treats the post-anchor region as a loop (the `+6` bit 6 field
is zero on the GM piano and most shipped samples); percussion samples with
`byte6 bit 7` set use the one-shot stop-at-end generator, while percussion
samples with bit 7 clear keep the stored loop. Note Off behavior is controlled
by drum-setup section-8 byte `+9` (below), not by byte-6. SGP2 does not
normalize every
sample to concert pitch with a global 24 kHz clock. The setup pitch module
(`sub_10014D20`/`sub_10014F80`) computes a
cents offset in element+268 from:
- the sample record's signed-7-bit coarse/fine bytes (`+1`/`+2`):
  `100*coarse + (25*fine)/32`;
- the parameter base-block coarse/fine bytes (`+26`/`+27`, signed 7-bit) in
  the same units;
- `100 * (key - sample_root)` for melodic voices (`a2[1]` is the played key);
- for percussion voices (`voice header +1`), `sub_100196A0` forces the pitch
  key to 60, so the term is `100 * (60 - sample_root)` and is combined with
  the sample and base-block pitch offsets. Sample root bit 7 selects the
  special pitch branch, which uses only the sample coarse/fine offset.

For example, the analog kit bank 127/0 program 25 open hi-hat (key 46, voice
731, parameter 5150, sample 1695) has root 46, sample coarse -24 semitones,
fine +4, and parameter base-block coarse +4. Its reference element+268 is
`-2400 + 3 + 400 + 1400 = -597` cents; native previously used only the
sample offset (-2397 cents) and played an octave and a half flat. The same
formula matches reference probes for notes 36/38/40/42/46. The reference
playback ratio quantizes the fixed pitch word to the 1024-entry-per-octave
table (`sub_100349b0`): `fixed = (cents * 4096) / 75`,
`index = fixed >> 6`, effective cents `= index * 75 / 64` (1.171875-cent
steps), then `2^(effective_cents / 1200)` scaled by output rate / 44.1 kHz.
Credited loops use the stored post-anchor region (`record+16` frames);
`byte6 bit 7` selects the one-shot stop-at-end generator. Percussion Note
Off follows section-8 byte
`+9`: entries with the bit clear are one-shot drums whose preset envelope
decays them naturally (or Alt Group choke ends them), so MIDI Note Off is
ignored; entries with byte `+9` set (e.g. standard-kit notes 26/28/29/71/72,
drum roll and whistles) enter release on Note Off. Open hi-hat A#2 (note 46)
ignores Note Off and is stopped by the group-1 hi-hat choke or its preset
envelope, not by key release. One-shot/decayed voices retire and free their
slots when their envelope/sample finishes.

### SGP2 drum setup and Alt Group choke

Section 8 holds 18 kit rows × 79 note entries covering MIDI notes 13..91.
Voice header byte `+6` is the kit row; record byte `+3` is the per-note
Alt Group (0 = no exclusive group). On Note On in a nonzero group, active
voices on the same MIDI channel with that group are hard-stopped before the
new voice starts. In the standard bank 127/0 kit (voice 726, header kit 1),
notes 42/44/46 (F#2 closed hat, G#2 pedal hat, A#2 open hat) all carry group
1, matching the SGP2.OLD choke probes for every 42/44/46 pairing. Other kits
use the same table: bank 120/0 program 0 (kit 12) has group 1 hats, bank
120/0 program 48 (kit 8) has no hat group, and notes 80/81 use the group 2
entry in the standard kit. These rules come from the metadata table, not
hardcoded MIDI notes.

Section-8 byte `+9` is also the drum-setup Note Off receive flag. Reference
dry probes of bank 127/0 program 25 show notes 26/28/29/71/72 release on Note
Off while the remaining kit notes ignore it; the flag matches every probed
kit (including open hi-hat note 46, which ignores Note Off and relies on the
group-1 choke). The S-YXG50 engine uses the same byte-9 receive flag directly
from its section-5 drum descriptor (`sub_3A883` copies descriptor[9] to
voice+141; `sub_3A818`/`sub_36CE1` honor Note Off only when it is nonzero).

Wave decoding differs from S-YXG50 and is two-stage
(`sub_1004C900` + `sub_10002EF0`):

1. `t = input[i] ^ flip ^ (i & 0xff)`, `stage1[i] = rol4(t)`, `flip = ~flip`,
   initial `flip = 0x5B`.
2. Swap adjacent bytes of `stage1`; this is the **plain signed 16-bit LE PCM**
   output (byte-identical to the supplied `sxgdat6l.dec`).
3. The DLL's in-memory buffer (`0x1009E6D4`) is additionally XORed with `0x5A`
   per byte; the playback sample readers XOR `0x5A`/`0x5A5A` while reading, so
   the extra XOR cancels at playback. `rom-decode` and `tools/sxg_rom.py`
   output plain PCM by default and accept `sgp2-runtime` for the in-memory
   obfuscated form.

Example native tool usage:

```bash
sxg_native_tool rom-info "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgbnw6l.tbl"
sxg_native_tool rom-decode "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgbnw6l.tbl" \
    "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgdat6l.tbl" out.plain.bin auto
sxg_native_tool sgp2-voice "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgbnw6l.tbl" 0
sxg_native_tool sgp2-sample "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgbnw6l.tbl" 132
sxg_native_tool sgp2-lookup "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgbnw6l.tbl" 0 0 0 60 100
# render an SMF through the native SGP2 backend
sxg_native_tool sgp2-render "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgbnw6l.tbl" \
    "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgdat6l.tbl" song.mid out.sgp2.native.wav 44100 32
```

`rom-info`/`rom-decode` and `native-render` auto-detect the `UTG VPRM`
metadata magic; classic S-YXG50 and SXG-Create-NF big tables continue to use
the existing path. `tools/sxg_rom.py info` / `decrypt` support the same SGP2
pair. The native SGP2 backend (`native/sxg_sgp2_engine.*`) implements
bank/program lookup, zone selection, PCM sample playback, 32-voice polyphony,
the SGP2 amplitude EG (element+468..484 built from the parameter-tree sub
block and the reference attack/decay/release rate tables in
`native/sxg_sgp2_eg_tables.hpp`), the reference element/layer pool allocator:
`Sgp2Engine` tracks a FIFO element-slot free queue capped at the reference
32 slots (SGP2.OLD keeps 32 element slots even when the host requests higher
polyphony; 128/256/512 all resolve to the same 32-slot pool), separate 64-slot
voice objects, and element->voice bindings that rotate through free voice
slots from cursor 32 on natural finish or victim stealing. Note On
allocates all layers before starting any voice. When the element pool is full,
selector 8 first prefers active elements whose payload flags have bit 7 set
and bit 3 clear (released voices), choosing the highest element rank and
keeping the lowest element index on ties; selector 0 otherwise chooses the
highest rank among all active elements and picks the highest element index on
ties. Element ranks initialize to 1 and are refreshed by the reference 120 ms
scheduler cadence (`sub_10009490`; 5292 frames at 44.1 kHz, not 5120) to
`velocity_priority(velocity) + amp_EG_gain_level` (the reference
`0x1000C290`/`0x1000C420` velocity-priority curve plus
`sub_10031AB0(voice+680) >> 12`), with the parser still accepting GS partial /
XG element reserve messages (XG spec Table 3-7 lists `08 nn 00` as `00H-20H`
= 0..32 with default part10=0/other=2, while the observed original parser
clamps to 0..64; SGP2.OLD's victim selectors do not apply a per-part reserve
floor). CC73 attack / CC75 decay / CC72 release
time controllers (including live active-voice updates using the reference
0x10058D80 and 0x10058E00 limit tables), exact setup level/pan curves, cubic
sample interpolation, stored-region looping, byte-6 one-shot selection, sustain,
  pitch bend, RPN 0/0 pitch-bend sensitivity (CC6/CC38), CC7/10/11/72/73/74/75, the
  reference SGP2 Effect1 reverb (algorithms 1–18) and chorus (algorithms
  1–8 and 12–20) chains, and GM/GS/XG reset SysEx; CC94 is ignored because
  SGP2 Effect3/variation is audio-inert in the reference. XG Effect1 SysEx
  parameters and routing controls are parsed into the reference helper /
  manager / renderer state (`native/sxg_sgp2_effect.*`); reverb/chorus types,
  parameter edits, return/pan, and chorus send-to-reverb track the reference
  (see `docs/06-dsp-engine.md` and `docs/09-effect-parity-validation.md`).
  SGP2 reset semantics were verified against the
reference: GM/XG resets select channel-10 drum bank MSB 127, while GM2/GS
resets select bank MSB 120 (bank 120/0 program 0 is the GM2/GS drum bank).

In polyphonic mode a Note Off releases only the oldest unreleased note instance
for that channel/key; all layers of one Note On share the same instance age so
they release together, while newer same-key retriggers keep sounding.
Polyphonic Note On still allocates a fresh element/voice slot per layer
whenever the pool has free elements; only mono mode reuses the current
channel's saved mono voice slots.

The newer SGP2 samples are signed 16-bit mono (sample mode 3 uses reader
`sub_10034ED0`, 2 bytes/frame with runtime XOR 0x5A). Sample record byte0 is
the root key, bytes1/2 are signed-7-bit coarse/fine pitch offsets, byte4 is
the setup level/pan index, byte5 selects the sample mode, byte6 bit7 selects
the one-shot buffer generator and bit6 the alternate loop flag. No interleaved
stereo flag exists in the sample records or mode readers: observed stereo
spread (for example, voice 84's two layers) comes from layered zone entries
with independent setup pan attenuation. The reference pitch computation uses
the setup pitch module (`sub_10014D20`/`sub_10014F80`/`sub_10034310`), with
sample `signed7(byte1)*100 + (signed7(byte2)*25)/32`, parameter base-block
`signed7(byte26)*100 + (signed7(byte27)*25)/32`, group `signed7(byte5)*25/32`
fine pitch, and `100 * (key - root)` for melodic parts. Percussion voices (`voice.field1 != 0`) are selected by
patch, not channel (bank 127/120 kits and SFX kits play identically on
channels 0/9/15; section-8 byte `+9` selects Note Off receive: one-shot
percussion with the bit clear ignores Note Off, while sustaining roll/whistle
entries release on Note Off), and use a fixed pitch key of 60:
`100 * (60 - root)` plus the sample and base-block offsets. For analog kit
key 46 (`root=46`, sample coarse -24, fine +4, base coarse +4), this yields
`-597` cents and matches the SGP2.OLD reference centroid/peak; the earlier
"sample offset only" assumption ignored the fixed key-60 term and base-block
tuning and was wrong for this kit. Bank select is pending until a program
change commits the patch (bank select alone keeps the previous voice). The
native SGP2 backend keeps channel 10 on the drum bank when Bank Select
requests a melodic bank (including MSB 0), matching normal native mode;
`channel10_melodic_bank_select = true` in `config.ini` opts in to melodic
bank selection (Emscripten/WASM builds default this option to true). Explicit
drum/SFX banks 118/120/126/127 remain available.
GS Reset (`F0 41 10 42 12 40 00 7F 00 41 F7`) switches the SGP2 patch
resolver to GS mode: the GS Bank Select MSB (CC0) is the GS variation number
and is mapped to metadata bank 119 LSB (`bank_map[119][CC0]`), while CC32 is
ignored for melodic parts. Unassigned GS variation rows use the bank-119
fallback rules (last resolved LSB, then LSB 0). GS rhythm parts (channel 10
by default, or any part set by GS SysEx `40 1n 15` to Map1/Map2) ignore Bank
Select and address drum bank 120/0; the GS reset default channel 10 is Map1.
GM, GM2, and XG resets return to the normal XG bank mapping. Reference probes:
GS bank 16 PC39, bank 24 PC4, bank 8 PC62, and bank 1 PC80 are bit-identical
to XG bank 119/16/39, 119/24/4, 119/8/62, and 119/1/80 respectively; GS bank
5 PC82 falls back to bank 119/0 PC82 (matching XG capital tone), and GS
channel-10 PC24 matches XG bank 120/0 PC24 regardless of CC0 0 or 127.

Only actual GS Reset DT1 messages (`40 00 7F 00`, or legacy `00 00 7F 00`)
reset the SGP2 engine. Non-reset GS system/part/effect/drum-setup DT1 messages
do not reset voices. GS master volume (`40 00 04`) uses the reference
quadratic level response; GS part volume/pan (`40 1P 19/1C`) update part gain;
GS Drum Setup (`41 mP rr`) overrides drum pitch (centered at note 60), level,
alt group/choke, pan, reverb/chorus sends, and Note Off/On receive for the
selected Map1/Map2. GS Bend Pitch Control (`40 2n 10`) uses the same GS
part-to-channel table and sets the part bend range to
`clamp(value - 64, 0, 24)` semitones by default (value 64 = zero range,
76 = 12 semitones). The same default clamp and `value - 64` mapping apply
to XG multipart Bend Pitch Control (`08 nn 23`); the `allow_extended_pitch_bend`
config setting raises the upper limit to 127 semitones for RPN, XG SysEx,
and GS SysEx in both `NativeEngine` and `Sgp2Engine`. MIRROR.MID sends
`40 22 10 4C` through `40 27 10 4C` for its melodic parts and pitch-bends
channels 3/4; reference probes confirmed channel-3 max bend moves from +201
cents (default) to +1200 cents after `40 24 10 4C`, while value 64 gives
0 cents and `40 22 10 4C` leaves channel 3 at the default (the GS system
block `40 01 10` is ignored by SGP2.OLD; XG `08 03 23 4C` gives +1200 cents
and `08 03 23 7F` clamps to +2400 cents / 24 semitones without the extended
flag). GS portamento uses CC65 (>= 64 enables it, SGP2 part+98), CC5
(part+99 time), and CC84 (clears the portamento source so the next Note On
jumps directly). Each new melodic voice starts at the previous real Note On
key and glides linearly in cents to the played key; the speed table is
indexed by `127 - CC5`, and each 64-sample engine tick advances
`table[speed] * 75 / 4096` cents. SGP2 mono mode (CC126 sets mono at part+7
and CC127 restores poly for any controller value 0..127; the engine treats
the command presence as the mode toggle and ignores the value, consistently
in `NativeEngine` and `Sgp2Engine`) keeps an 8-key held-note stack
and remembers the last voice-slot indices used for its mono layers (up to
four). In fixed mode (`fix_broken_legato_porta=true`) each mono Note On and
Note Off held-key restore retunes the active shared voice(s) in place and
portamento glides from the sounding key. With `fix_broken_legato_porta=false`
the original/VST portamento path bypasses mono voice allocation while
portamento is active: gliding notes allocate new voices like polyphonic
portamento, the previous voice enters its normal release path, and Note Off
releases by key. Without portamento, each mono Note On stops the previous
layer voice(s) and initializes the new note's zone/sample/layer selection and
fresh envelope/velocity state through the normal voice pool/slot handling;
the previous slot runtime's velocity-curve setup and amplitude-EG state are
not carried over. Releasing the current key restores the highest
still-held key by reinitializing the same slots (gliding from the released
key, using the last real Note On velocity), releasing an older held key
leaves the current key sounding, and releasing the last key puts the mono
voice into the normal amplitude-envelope release phase unless Hold1 defers
it; release completion retires and frees the voice slot. Mono Note On
replacement still stops the previous layers immediately.
CC126=127 exercises the same gated
behavior in `NativeEngine` and `Sgp2Engine`. Other GS part/effect blocks are
non-reset
messages; GS effect macro/character mapping into SGP2 Effect1 remains a
residual item.
Capital-tone fallback follows SGP2.OLD VST probes:
- Drum banks 118/120/127 ignore the bank LSB and keep per-bank saved program
  slots (initial program 0). An invalid kit program falls back to the last
  valid program in that same bank: 1-based PC27 (MIDI 26) after PC26 (MIDI 25)
  retains the PC26 kit, and switching to another drum bank uses that bank's
  own saved kit rather than the previous bank's program.
- Bank 0 and 119 variation rows fall back to the bank's last resolved LSB
  when the pending LSB row is unassigned, and then to LSB 0 (capital tone)
  when the program is missing in that row. Vampire placeholder pre-voices
  (`NNN = Grand Pno ` / `NNN = Empty     `) count as missing programs and
  fall back to bank 0 LSB 0 with the same program. Explicit Bank Select LSB 0
  always selects the capital bank row even when its metadata row aliases the
  variation base row (Vampire row 0); it must not stay on the previously
  selected variation LSB. Bank 121 (GM2) falls back directly to LSB 0. Bank
  64/126/unknown MSB without a matching voice commits a silent patch rather
  than retaining the previous voice.
- Startup/reset defaults have saved program 0 and saved LSB 0.

Reverse-engineered setup state (from `.work` probe dumps and
`docs/decompiled/`): active voice element state is a 5680-byte object with
sample descriptor at +232, pitch offset at +268, filter stage cutoff/resonance
at +316/+318, amplitude/pan fields at +524/+528/+530, and parameter-tree
leaf/sub/deep/base blocks consumed by setup modules
(`sub_1000E630`/`sub_1000E740`). Corrected navigation of the parameter tree
(`sub_1002C320/380/3F0`) resolves the actual sub/deep blocks; the sub block
bytes are consumed as: `[1]` attack rate (raw >127 selects initial level
`[8]` instead of `[7]`, clamped to 126), `[2]` decay1 rate, `[3]` decay2
rate, `[4]` release-mode selector, `[5]` release rate, `[8]` attack level,
`[9]` decay level and `[10]` sustain level. Element `+468..+484` is the
amplitude EG state-machine input (`sub_100307F0`/`sub_10030980`/
`sub_100310A0`/`sub_10031160`), with Q12 attenuation levels converted by
`sub_10031A60` and rate tables extracted from the reference runtime.

Setup level/pan is now ported for the normal module (`sub_1000C110` /
`sub_1000C290` / `sub_1000C310` / `sub_1000C350` and `sub_10014580`):
- Level base = `sample.byte4 + entry.byte4 + param_rec.byte0`; C420 adds
  `((sub[30]>>4)+1) * signed8(curve[sub[12]][key]) / -8`; C510 adds the same
  for `sub[16]` and `curve[velocity]`; C310 adds `voice.header[14] +
  group.byte6`; C350 adds the default part curve `sub_10019CB0` (11 at key
  60). Curves are read from metadata section 5 (`Metadata::curve_byte`).
- Pan position = `(entry.byte5 & 0x7f) - 64 + (group.byte7 & 0x7f)` (plus the
  optional secondary-sample curve); the pan window at VA `0x100651F8` maps it
  to left/right attenuation: `L = 8 + pan[p] + pan[64]`,
  `R = 8 + pan[128-p] + pan[64]`. Element `+528/+530` are these attenuations.
- Per-layer dry gain is `sub_10037130`: layer 0 uses
  `level_to_gain((level + 8 + pan_side) << 12)`; layer 1 is the mono
  reverb-send gain. Probe data across piano, 84, and 415 at velocities
  64/100/127 and keys 48/60/72 confirmed the level formula (exact at key 60;
  +/-4 levels at extreme keys from the approximated part curve).
- Reference dry RMS now matches within ~0-7% for piano/84/415 at velocities
  64/100/127 with the reference 4.0 level-to-gain output scale (the SGP2.OLD
  output converter is a fixed 1/8192 scale with no EQ or limiter); hi-hat
  left/right attenuation ratios (0.308/0.344/0.321) match the reference
  exactly.
- Part CC7 (volume), CC11 (expression), and CC10 (pan) now use the reference
  attenuation domain for both new and sounding voices. CC10 offsets the tone's
  setup pan position by `value - 64` (clamped 1..127) before the pan
  attenuation table is applied. Volume/expression use the controller curve
  `level_to_gain((66 + 2*send_atten[value]) << 12) /
  level_to_gain(66 << 12)`; CC7 is normalized to its default 100 and CC11 to
  its default 127 so the default 100/127 level is unchanged. Reference raw
  probes match the CC7, CC11, and CC10 gain ratios exactly, including the
  asymmetric table-pan endpoints.
- CC93 chorus send uses the reference part attenuation table
  (`native/sxg_sgp2_effect_tables.hpp`, `byte_100697D0[byte_10063460[cc]]`):
  the send bus gain is `level_to_gain((level + pan + send_atten) << 12)`
  where the dry bus uses offset 8 (`element+532`). The default SGP2.OLD SIMD
  chorus (renderer vtable `0x10094CB0`, entry 24 `sub_100468C0`) is ported as
  a 64-sample block chain: dry polarity inversion and ramped chorus send trim
  (0 -> -3.21875 over 42 blocks of 512 frames), stereo pre-filter
  `sub_100467B0` (p58 0x490..0x4e0), modulated 32768-float single-ring delay
  with 4-sample LFO hold, activity gate, and smoothed return mix
  `sub_100478A0` (0.177734375 return; p58 0x120/0x130 cross-send is zero for
  the default connection). Reference dry output is polarity-inverted.
  Reference raw-buffer validation reproduces program 0 and program 84 post
  blocks with max float error < 4e-4; CC93=127 wet-difference RMS for program
  0 is 506.9 vs 508.6 reference (-0.3%) and side RMS 374.6 vs 378.4 (-1.1%).
- The reference reverb type 1 is also ported (`sub_10046F40` /
  `sub_1003A560` kernel and `sub_10047750` return mix): CC91 uses the same
  send attenuation table with a mono average of the stereo bus gains, a
  ramped send trim (0 -> -2.0 over 26 blocks of 512 frames), the mono
  pre-filter, the ported 131072-sample delay network with the SIMD renderer's
  four-sample-aligned delay lengths and four-lane state recurrences, and the
  smoothed return mix (`sub_10047750`). Reference raw-buffer validation of the
  kernel matches program 0 CC91=127 post blocks within < 1e-4 float error;
  native WAV wet RMS at CC91=127 is within ~3-11% per channel of the
  reference (remaining differences track the pre-existing dry timbre/phase).
- Canonical wave-bank form: `native/sxg_wave_bank.hpp/.cpp` loads either
  S-YXG50/SXG-Create-NF or SGP2 wave inputs into plain signed PCM plus
  format-independent `SampleRegion` descriptors (root, coarse/fine, loop,
  one-shot, byte4, source flags) and, for S-YXG50, the stage-1 renderer view.
  `Sgp2Engine` owns its canonical bank; `NativeEngine::configure` accepts the
  shared bank; `sxg_native_play`, `PluginInstance`, and `sxg_native_tool` all
  route through it. This also fixed a latent stale-pointer bug in copied
  `sgp2::Metadata::bank_map` by making `lookup_voice` use the owned section
  buffer.

RPN 0/0 pitch-bend sensitivity, RPN 0/1 fine tuning, and RPN 0/2 coarse
tuning are implemented (CC101/100 select, CC6/38 data entry, CC96/97
increment/decrement). RPN 0/0 uses MSB semitones (default clamp 0..24, opt-in
`allow_extended_pitch_bend` up to 127); RPN 0/2 uses MSB centered at 64 with
the same opt-in clamp (-24..+24 default, -64..+63 extended); RPN 0/1 uses the
14-bit centered fine value. RPN and NRPN selector arming mutually cancels
(CC98/99 clears any active RPN selector and CC100/101 clears any active NRPN
selector), and CC6/38/96/97 apply RPN parameters only when both RPN nibbles
are populated. This prevents data entry intended for an NRPN effect from
updating a stale RPN 0/0 pitch-bend range. In `NativeEngine`, the Pitch Bend
message handler mirrors `sub_321E8`/`sub_3459E`: it stores the 14-bit bend,
clamps positive full scale to `0x2000`, multiplies by
`800 * (pitch_bend_range)` cents, arithmetic-shifts right 16
(floor), and caches the result in `PartState::pitch_bend_cents` (driver
part+280). RPN 0/0 (`sub_33964` case 0) and XG/GS bend-pitch-control edits
update the stored range for the next Pitch Bend message; they do not
retroactively retune sounding voices or the cached bend. Reference
verification: RPN=12 with max bend gave C5 (523 Hz) in both engines, and
RPN 0/2 MSB 76 gave 523 Hz, MSB 100 gave 1045 Hz (reference clamps to +24
semitones; native default matches). NRPN part/drum parameter dispatch,
CC6/38 data entry, and CC96/97 increment/decrement are implemented in
`Sgp2Engine`; GM1 ignores NRPN as in the reference. The config flag is wired
into `Sgp2Engine` from `sxg_native_play`, `PluginInstance`, and
`sxg_native_tool`.

Filter setup ports the normal low-pass cutoff (`sub_10011530` /
`sub_10011A90` / `sub_10011AE0` / `sub_10011B20`): deep block `+44` holds one
20-byte descriptor per stage; bytes 2/3 are the base cutoff (clamped
4800..19200 after modulation), descriptor bytes 10/11 and 12/13 are
key/velocity curve indices from section 5, and descriptor byte 18 holds the
coarse/fine modulation scales. Verified cutoffs match the reference
element+316 dumps within 1 Hz for piano, 84, and 415
(18276/12881/13350/16003/14500 Hz). CC74 adds a linear +-4800 cutoff offset
centered at 64 (reference probes: 0/64/96/127 -> -4800/0/+2400/+4800; value
127 uses the full endpoint); CC71 (part byte 27) applies `sub_10012180`:
negative curve offsets subtract 124*curve/64, positive offsets impose a
resonance floor of 16+124*curve/64. Descriptor byte 1 is clamped 16..140,
plus the velocity curve, and converted to the reference damping value v16.

The filter kernel is the reference Chamberlin SVF (`sub_10033040`/
`sub_10033200`): coefficient conversion `(256+frac)/2^(24-exp)`, cutoff cap
from `word_10093198`, output is old `state2`, and damping comes from the
descriptor/CC71 resonance chain. Filter EG setup consumes the 44-byte common
header at the deep-block base: bytes 4/5/6 are rate indices into the runtime
filter rate table (`kSgp2FilterRate`), offsets 10/12/14/16 are initial and
three hold targets, offset 24 is the velocity level curve, and byte 33 holds
the coarse scale nibble. The 30 ms note-start gate (`voice+104`) and state
machine (`sub_10032a80`/`sub_10032d60`) are ported; standard setup leaves the
release rate/target fields (element+362/+372) zero, so release uses rate-table
index 0 and a zero fixed cutoff target.

The amplitude EG (`sub_100307f0`/`10030980`/`10030a70`/`10030c20`/
`10030cb0`/`10030d40`/`10030ee0`/`100310a0`/`10031160`) is also ported with
the reference delay/attack/decay/sustain/release state machine, linear-gain
slope/intercept correction in attack and high-index release states, and the
30 ms start gate. CC73's mapped attack index (before the final 0..126 clamp)
also selects the initial level via `sub_1000BC10`: >127 uses sub-block [8],
otherwise [7], so a raw 128 attack rate switches from a silent start at
CC73=64 to a slow [7]-start attack at CC73=80. Amplitude rate indices include
the reference key/velocity scaling before the controller limits: sub-block
word `+14` is the key rate curve with scale `(sub[30] & 0x0f) + 1` (key
position direct); words `+18/+20/+22` are the attack/decay1/decay2 velocity
rate curves with scales `(sub[31] & 0x0f)+1`, `(sub[32] >> 4)+1`, and
`(sub[32] & 0x0f)+1` (curve position `velocity - 1`); decay1 also includes
the key curve. Each offset is `level_curve_value(curve_value) * scale / 16`
(truncating toward zero); drum setup fields 13..15 add signed rate offsets
before CC73/CC75 limits. `sub_1001CD20` applies XG velocity sense as
`(velocity * depth >> 6) + 2 * offset - 127`, clamped to 2..128; the WDM
`sub_3CA24` formula for NativeEngine is `velocity*depth/64 + 2*offset - 128`,
clamped to 1..127; a zero/minimum result is still a valid Note On rather than
a dropped event. CC73 decay1 uses limit `((127 - cc) >> 1) + 4`, and CC75
uses arithmetic-shift rounding for negative controller offsets. Element
amplitude LFO is
applied as the reference multiplicative attenuation factor
`level_to_gain(static_base + lfo_amp) / level_to_gain(static_base)`; it must
not replace the EG gain, because doing so destroyed the linearized attack
and high-index release ramps (verified with SGP2.OLD harmonica PC23 and piano
PC0 CC73/CC72 probes: envelopes match across values 64/72/80/96 and 0..127).

The LFO module consumes the parameter-tree leaf block as element+380: low
nibble selects the waveform via `kSgp2LfoWaveMap`, byte 1 indexes the period
table (`kSgp2LfoPeriod`), byte 2 the initial phase table, byte 3 amplitude
depth, bytes 6/7 filter depth, bytes 8/9 fade flags, bytes 10/11 delay/fade,
and byte 15 output slope signs. The phase increment function `sub_10035aa0`
and output conversion (pitch fixed units = cents*4096/75, amp Q12, filter
cutoff add/sub) are ported. CC76 (rate), CC77 (depth 0..127 centered at 64;
`depth_word = (value-64)*400/63`), and CC78 (delay via `word_10064308`) match
reference vibrato rate/depth/delay measurements; delay/fade use `sub_10035970`
with the shared 30 ms gate. Pitch EG setup (base block words +8/+10/+12/+14
targets, bytes +4..+7 rate offsets, word +2 delay, key/velocity curve bytes
+23/+24, section-5 level scale) and runtime state machine
(`sub_10034310..10034560`, `sub_100349b0`, `sub_10034b00..10034d30`) are
  ported, including immediate transition when delay is zero and gate-gated
  segment transitions. The 2026-12-25 backlog pass closed the pitch EG
  release helper (`sub_10015c40`, element+280/+290 target/rate scaling), LFO
  waveform type 8 (shared manager LFSR `sub_100323F0` plus wave-8 slopes and
  sample-and-hold latch), the `sub_10019CB0` part-level curve/table, reset
  mode/config tables in `10018970`, and XG Effect1 SysEx parsing/reset with
  driver type maps. The remaining SGP2 Effect1 reverb (1–18) and chorus
  (1–8, 12–20) algorithms and their helper parameter mapping, kernels,
  return/pan, and send-to-reverb routing are now ported in
  `native/sxg_sgp2_effect.*` and validated against `SGP2.OLD` (see
  `docs/09-effect-parity-validation.md`). Effect3/variation remains parsed
  but audio-inert as in the reference.

All SGP2 wave samples are mono mode3; no interleaved stereo flag exists in the
records or readers. Stereo imaging comes from layered zone entries with
per-layer pan attenuation. Sample playback uses linear interpolation of the
adjacent 16-bit frames with the 15-bit phase fraction, matching the reference
`pmaddwd` reader path (`Sgp2Engine::sample_at`). The canonical
`bank::WaveBank` representation is used by both engines and all frontends
(`Sgp2Engine` owns its bank; `NativeEngine` consumes the stage-1 view).

## Remaining work

- Name the remaining fields in the 16-byte record (bytes 0–2, 13, and the
  low bits of byte 12) and the role of record 0's special `0xFF` range.
- Determine what the uncovered wave bytes (57 KB in 2 MB, 92 KB in 4 MB)
  belong to (unreferenced samples, padding, or special/percussion data).
- Isolate the DSP playback read of 8-bit data to confirm where the `0xDC` XOR
  is applied relative to interpolation and envelope scaling.
- Fully decode the larger section 13/14 zone descriptors and how they select
  section 16 sample records and pitch/time parameters.
