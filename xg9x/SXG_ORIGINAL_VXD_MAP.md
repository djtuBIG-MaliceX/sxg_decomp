# S-YXG50 Windows 9x VxD entrypoint map

Evidence for the supplied Windows 95/98 package. The actual synthesizer is
the 32-bit LE VxD `Sxgxgknl.vxd`; `sxgma.drv` and `sxgxg.dll` are 16-bit NE
ring-3 wrappers around it. The PolyVL and Speech Generation plugin VxDs
(`Sxgpvknl.vxd`, `sxgsgknl.vxd`) are mapped in the later sections.

## Artifacts and hashes

SHA-256 values were verified with REA `inspect file_strings` /
`inspect byte_entropy`; SHA-1 values are recorded for the input table:

| File | SHA-1 | SHA-256 |
|---|---|---|
| `Sxgxgknl.vxd` | `61fa8a000dd4a8e7cf93c981e106d551531418dc` | `a6c042284b4f21e936d9957c0b98a9cfea8a2980da191da545acd89f30abebf7` |
| `sxgma.drv` | `71e87dcbee9d839b040a54aa5305dc15fb0f17ce` | `198ab9b06cc8ddf4b0ef05df5995722d371184488c4eb264d3a6ee972dba5cc8` |
| `sxgxg.dll` | `2750ee28c24ceba45876da4c358661412d58d638` | `c2c2b51ba7414abcdbf89189f4ec20295a291d3cc1db8e0bb7056c4bbbb86ec1` |
| `Sxgpvknl.vxd` | `538193fc17223ddf3f844c6996a1bd5771769e2c` | `308c43dbc35fc8ae06a4cbf4b76276af1a00121773c43b137c3b433b698abcfd` |
| `sxgsgknl.vxd` | `41d8ae86e628f76f9f6bd8beb9a5d61c3c0d516e` | `e096c887c5b0492a0a0e205890933fbf5bcd259b102a8eddcfa3ed1cfe0154fa` |
| `sxgapi.dll` | `f3e690849faa532c96f587e1b4a479b939c9f14d` | `5af13e74acd687b7ca88cd440c0ae30d6c3ea18f4a75c0c169653aea44a79eb8` |

`sxgapi.dll` is a supporting 16-bit `recMessageDrv` thunk, not part of the engine.

IDA databases beside this file: `Sxgxgknl.vxd.i64`, `sxgma.drv.i64`,
`sxgxg.dll.i64`. LE/NE disassembly used IDA MCP because REA's automatic loader
does not accept LE/NE. The `Sxgxgknl.vxd.i64` image base is `0xc0000000`.

## LE image layout and fixups

Verified from the file header and object/page tables (offsets relative to the
LE header unless noted):

| Field | Value |
|---|---:|
| DOS `e_lfanew` | `0xb8` |
| Page size | `0x200` |
| Page count | `0x798` |
| Bytes on last page | `4` |
| Object table | `0xc4`, 2 objects |
| Object page table | `0xf4` |
| Fixup page table | `0x1f6a` (`page_count + 1 = 0x799` entries) |
| Fixup record table | `0x3dce` |
| Import module table / count | `0x162fe` / `0` |
| Import procedure table | `0x162fe` |
| Data pages (file offset) | `0x16400` |
| Non-resident names (file offset) | `0x109204`, size `0x18` |
| Version resource (file offset) | `0x10921c`, size `0x244` |

Object table:

| Object | Size | Declared base | Flags | Page table index | Pages | Raw data |
|---:|---:|---:|---:|---:|---:|---|
| 1 | `0xf2e00` | `0` | `0x2045` | `1` | `0x797` | file `0x16400` |
| 2 | `4` | `0` | `0x2015` | `0x798` | `1` | file `0x109200` |

The page table is 1-based in the object table (object 1 starts at page-table
entry 0; object 2 at entry `0x797`), and each page-table entry is 4 bytes: a
3-byte big-endian physical page number followed by flags. The data-pages offset
is file-absolute: object 1's page 0 is at `0x16400`, and object 2's page is at
`0x109200`. For the in-memory image, object 1 is placed at offset 0 and object
2 is placed at `0xf3000` (object 1 size rounded up to `0x1000`). Object 2
contains `f8 c3 f8 c3` (`clc; ret; clc; ret`), matching IDA at
`0xc00f3000`.

Fixup verification:

- `7051` fixup records, expanding to `12033` source patches.
- Source type 7 (32-bit offset): `7049` records; source type 8 (32-bit
  self-relative): `2` records.
- All targets are internal (target type 0): `7049` target object 1, `2` target
  object 2.
- No additive values; source lists are present (`2..85` source offsets per
  list). Target offsets are 32-bit (`flags & 0x10`) in `6846` records and
  16-bit in `205` records.
- No import module table entries. For source type 8, the value is
  `target - (place + 4)`; for type 7, the value is the relocated target address.
- Fixup records for page `p` run from fixup-page-table entry `p - 1` to `p`.
  The parsed table had no malformed/overrunning records.

## VxD anchors

| Item | Image offset | Notes |
|---|---:|---|
| Device descriptor (DDB) | `0xc0c58` | name at `0xc0c64` = `VTG     `; device `0x3e37`; SDK `0x0400`; init order `0x80000000`; `ctrl_ofs`/`pm_ctrl_ofs` are internal fixups, so after relocation they hold absolute addresses within the mapped image |
| Control procedure | `0xcd1d0` | `Control_0`; DDB `ctrl_ofs`; handles control messages `0x1b`, `0x1c`, `0x22`, `0x23`; messages 0/1 go to `clc; ret` stubs in object 2 |
| PM API procedure | `0xcd223` | `PM_0`; DDB `pm_ctrl_ofs`; pushes registers, passes the register frame to `sub_C00A6530` |
| PM API decoder | `0xa6530` | combines register pairs into `(command, arg1, arg2)` and handles commands 24/25 |
| Command dispatcher | `0xa6850` | handles commands `0..33` except 24/25 (and default 32) |
| Commands 24/25 | `0xa66ec` | stream-active flag helper, called outside `0xa6850` |
| Engine create / destroy | `0xaa110` / `0xaa250` | commands 2 / 3; global engine pointer `dword_C00000B4` at `0xb4` |
| Metadata load | `0xd8d20` | command 17/`0x14`; copies 100-byte header and 17 section pointers |
| Wave ROM load / free | `0xa6b40` / `0xa6bc0` | commands 30 / 31; load decrypts/copies wave bytes into a heap buffer |
| PCM render (command 7) | `0xa9740` | builds a descriptor and calls `0xa977b` |
| Descriptor render/query | `0xa977b` | command 20; six-DWORD descriptor |
| Command 17 dispatcher | `0xd6032` | subcommand switch |
| MIDI short | `0xd6196` | command 17/`0x60` |
| MIDI long | `0xd6296` | command 17/`0x61` |
| Drain/timing helper | `0xd633f` | called by command 17/`0x00`; returns no meaningful status |
| Effect type setter | `0xa83d3` | direct function; slots 0/1/2 or `0xff`; not exposed by the VxD command-14 dispatcher |
| Effect enable setter | `0xa84fb` | direct function; slots 0/1/2 or `0xff` |
| Effect mode | `0xa7ff8` | called from command 4/`0x398` via `sub_C00AA990` |
| Effect status bitmask | `0xa857e` | computes global effect/status bits |
| Engine render callback setup | `0xa6d63` | mode 1: `+0x6e100 = 0xaaf04`, `+0x6e104 = 0xaaf7b`; mode 2: `+0x6e100 = 0xab6ba`, `+0x6e104 = 0xab807` |

### PM API register ABI

The 16-bit ring-3 callers use `_VswpCall` (`sxgma.drv` `0xe904`), which loads a
far entry pointer returned by `<<VxDGetEntry>>` and uses:

| Register | Meaning |
|---|---|
| `AX` | command |
| `BX` | `arg1` low 16 bits |
| `CX` | `arg1` high 16 bits |
| `DX` | `arg2` low 16 bits |
| `SI` | `arg2` high 16 bits |
| return `DX:AX` | 32-bit result (`AX` low, `DX` high) |

`sub_C00A6530` reads command from `a1[14]`, combines `a1[8]`/`a1[12]` into
`arg1`, and combines `a1[10]`/`a1[2]` into `arg2`; this corresponds to
`arg1 = (CX << 16) | BX` and `arg2 = (SI << 16) | DX`. The host calls
`sub_C00A6850(command, arg1, arg2)` directly instead of going through `PM_0`.

## VxD command semantics

- Command 7 (`sub_C00A9740(engine, buffer, frames)`) builds a descriptor
  `{0, frames, 0, buffer, 0, unused}` and calls `sub_C00A977B`. It writes
  interleaved 16-bit stereo PCM into `buffer`; `arg2` is a frame count.
- Command 20 (`sub_C00A977B(engine, desc)`) uses a caller-supplied six-DWORD
  descriptor:
  - `desc[0]`: frame/start offset (input and updated timing output; current
    `sub_C00A7970` stubs return 0)
  - `desc[1]`: frame count
  - `desc[2]`: optional four-plane intermediate buffer pointer (plane stride
    `0x2000` bytes); `0` renders in place into the internal buffer
  - `desc[3]`: final output PCM buffer pointer
  - `desc[4]`: output state from `engine + 0x6e0c0`
  - `desc[5]`: output status from `sub_C00A60B3(3)`
  - return is nonzero only if both internal render stages succeed.
  The first stage dispatches `[engine+0x6e100]` with `(internal_buffer,
  desc[2], offset, ...)`; the second dispatches `[engine+0x6e104]` with
  `(internal_buffer, desc[3], frames, ...)`.
- Command 17/`0x60` (`sub_C00D6196`) takes packed
  `status | d1<<8 | d2<<16`, serializes `1,status,d1,d2`, and returns 0 when
  `word_C00C3574 + 4 <= 0x2800` (67 when the event ring is full).
- Command 17/`0x61` (`sub_C00D6296`) takes a pointer to
  `{uint8_t* data; uint32_t length}`. It checks
  `word_C00C3574 + length + 3 <= 0x2800`, where `word_C00C3574` is the current
  fixed-ring occupancy, and returns `67` when the check fails. With an empty
  ring the maximum accepted payload is `0x27fd` (10237) bytes including
  `F0..F7`; command 17/`0x60` likewise checks occupancy + 4 <= 0x2800. Return
  code `67` therefore means a full queue for a valid message, not only an
  oversized SysEx. Drain with command 17/`0x00` and retry the same event to
  preserve ordering. It serializes `2,len_hi,len_lo,bytes...`.
- Command 17/`0x00` calls `sub_C00D633F`, bracketed by `sub_C00D65F7()` for a
  cycle-count delta; ignore the return value. Command 17/`0x05` resets timing
  counters (`sub_C00D6176`). Command 17/`0x14` loads metadata
  (`sub_C00D8D20`). Command 17/`0x20` calls `sub_C00D9ABF` + `sub_C00D7C40`;
  `0x30` sets `word_C00C0D6A`; `0x40` calls `sub_C00D9A2C`; `0x50` calls
  `sub_C00D8939`; `0x51` calls `sub_C00D8948`; unknown subcommands return 2.
  `sub_C00D8939` sets `dword_C00C3838` to the relocated table address
  `dword_C00C3840`. Command 17/`0x40` reaches `sub_C00D9A2C` ->
  `sub_C00DE463` -> `sub_C00D894D`, which writes through that table pointer, so
  command 17/`0x50` must be sent before `0x40` (the ring-3 `XGDRIVEROPEN` sends
  it before engine creation). The host's configure sequence therefore sends
  `17/0x50` early as well as in the normal initialization group.
- Commands 24/25 are handled only outside `sub_C00A6850`:
  `sub_C00A66EC(1,0,0)` for command 24 and `sub_C00A66EC(0,0,0)` for command 25.
- The VxD also executes privileged instructions in the user-mode host on the
  live FPU/effect path. The VEH must handle `cli` at `0xa648f`,
  `mov eax, cr0` at `0xa6490` and `0xa64c6`, `clts` at `0xa649b`,
  `mov cr0, eax` at `0xa64cf`, and `sti` at `0xa64d2` (all in
  `sub_C00A6482`, the FPU critical-section guard). It also handles the normal
  MIDI `cli`/`sti` wrappers `sub_C00D6207` (`0xd6217`) and `sub_C00D6227`
  (`0xd6238`). `mov eax, cr0` reports `TS=0`; `mov cr0, eax` and `clts` are
  skipped as no-ops.
- Command 4/`0x398` calls `sub_C00AA990(engine, value, 1)`, setting
  `engine+0x6e0f0` bit 31 and calling `sub_C00A7C50(29, value)` ->
  `sub_C00A7FF8(value)`. Command 4/3 sets bit 27 of `engine+0x6e0f0` (per-voice
  filter enable). Command 4/5 sets the CPU limit via `sub_C00A7BA3`.
- Command 30 loads `(wave_pointer, wave_size)`; command 31 frees the wave
  buffer. Command 17/`0x14` loads metadata from a pointer.

### Effect slot order and type initialization

`sub_C00A83D3(0xFF, packed)` is the type setter. Its lanes are:

- slot 0 (reverb): `HIBYTE(packed)` = bits 24..31
- slot 1 (chorus): `BYTE2(packed)` = bits 16..23
- slot 2 (variation): low word/low byte of `packed`

`sub_C00A84FB(slot, enabled)` sets enable bytes `byte_C00001A3` (slot 0),
`byte_C00001A4` (slot 1), and `byte_C00001A5` (slot 2), then calls
`sub_C00C0AAF(slot)`. `sub_C00A857E` gates each effect with both its enable byte
and its type/status byte (`A3` with `A0`, `A4` with `A1`, `A5` with `A2`).

This matches WDM `sub_20494` / `sub_2053E` / `sub_20587`: slot 0 = reverb,
slot 1 = chorus, slot 2 = variation. Important detail: command 4/`0x398`
reaches `sub_C00A7FF8`, which passes `0x01000000` to `sub_C00A83D3`, arming only
lane 0. The WDM initialize path additionally sends command 14 subcommand 9 with
`0x01010001` to arm all three lanes, then sends `0x1a/0x1b/0x1c` enables. The
VxD command-14 dispatcher only wires subcommand `0x1a` (slot 0 enable) and does
not expose 9/`0x1b`/`0x1c`, so the host should call `sub_C00A83D3(0xFF,
0x01010001)` directly when effects are on, then call `sub_C00A84FB` for each
slot's enable value.

## VxD host service shims

| Site | Wrapper | Service / bytes | Host shim |
|---|---:|---|---|
| `0xa6037` | `sub_C00A6030` | VMM `Get_System_Time` (`cd 20 3f 00 01 00`) | no-arg 64-bit monotonic time; caller uses `EAX` low |
| `0xa60a8` | `sub_C00A609E` | VTD `Get_Real_Time` (`cd 20 07 00 05 00`) | no-arg 64-bit monotonic time |
| `0xa63ab` | `sub_C00A6398` | VMM `_HeapAllocate` (`cd 20 4f 00 01 00`) | cdecl `(size, flags)`; zeroed process-heap allocation, at least 1 byte |
| `0xa63ef` | `sub_C00A63DC` | VMM `_HeapFree` (`cd 20 51 00 01 00`) | cdecl `(pointer, flags)`; free pointer |
| `0xcd2c8` | `sub_C00CD2B8` | `MMDEVLDR_Register_Device_Driver` (`cd 20 00 00 4a 04`) | patch six bytes with NOPs; not needed for direct command playback |

The heap wrapper callers push `(flags, value)` so the patched cdecl shim sees
`(value, flags)` on the stack and leaves stack cleanup to the caller's
`add esp, 8`. The two time services take no stack arguments. `sub_C00CD240`
(`Control_0` case `0x22`) invokes `MMDEVLDR` through `sub_C00CD2B8`; with the
call NOPed it is a harmless no-op.

## Ring-3 chain

### `sxgma.drv` (primary MME driver, NE)

- `DriverProc` (`0x2534`) loads `sxgxgknl.vxd` at `0x256d` via `_VxDLoad`
  (`0xe950`), calls `_VxDGetEntry` (`0xe986`) with device ID `0x3e37` at
  `0x257f`, and stores the returned far entry in `dword_1BA1C`. It calls
  `XGDRIVEROPEN` at `0x25ad`; unload paths call `_VxDUnload` at `0x259a` /
  `0x263b`.
- `XGDRIVEROPEN` (`0x2d80`): calls `_VswpCall` with command 17/`0x50` at
  `0x2da7` before engine creation, calls `SGMSWPOPEN` at `0x2dc4`, loads
  metadata/wave data through `_LoadWaveData` (`0x4282`, which calls command
  17/`0x14` at `0x4476`), and calls `SXGXG_SGMPMODINIT` at `0x2e41`.
- `SGMSWPOPEN` (`0xa9d2`): calls VxD command 2 at `0xaaad` and command 6 at
  `0xad2d`; established `[object+0x40]` is the far VxD API pointer used by
  later ring-3 calls.
- `modMessage` (`0x26a0`) sends command 17/`0x05` at `0x2890`, `0x20` at
  `0x2943`, `0x40` at `0x29e7`, short MIDI `0x60` at `0x2a90`, and long MIDI
  `0x61` at `0x2ba4`. It calls `SXGXG_SGMPRESET` at `0x29c8`/`0x2a0e`,
  `SXGXG_MOHMESSAGE` at `0x2a2f`, and `SXGXG_SGMPMESSAGELONG` at `0x2afc`.
- `recMessageDrv` (`0x3dd3`, external entry `XGDRV_20`) is the message path:
  - message 0: command 22 at `0x3e99`
  - message 1: command 23 at `0x3f85`, command 6 at `0x3ff2`
  - message 2: command 17/`0x60` at `0x4083` (packed short message)
  - message 3: command 17/`0x61` at `0x410a` (long message pointer)
  - message 4: `SXGRECGENERATE` at `0x413f`
- `SXGRECGENERATE` (`0xbb7c`) calls command 17/`0x00` at `0xbba0`, builds the
  six-DWORD descriptor at `dword_1A2A4`, and calls command 20 at `0xbceb`.
- `TimerCallback` (`0x7ac2`) also builds `dword_1A2A4` and calls command 20 at
  `0x7e17`; it passes a generation buffer from `_SgmWaveOutGetGenerationBuffer`
  in descriptor `+0x0c` and `dword_1C33C` in descriptor `+0x00`.
- `_lpSendBuf` is allocated by `sub_2F70` (`0x2f70`) as `0x8000` bytes
  (`_SgmSwpGlobalAlloc(0x8000)`). It is four planes of `0x2000` bytes each:
  `SXGRECGENERATE`/`TimerCallback` zero `frames * 4` bytes per plane and advance
  the plane pointer by `0x2000` (4 bytes/frame = interleaved stereo S16; 2048
  frames per plane).
- Other verified command sites: `SGMSWPWRITEWAVEMEMORY` (`0xa784`) calls
  command 11 at `0xa8a7` with the flat wave buffer when `arg_2 == 0` and
  `_dwMode != 0`; `_SgmMemoryCopy32` (`0x7a4c`) calls command 4 subcodes
  `0x3d4/0x3d5/0x3d6`; `SGMSWPSENDPARAM` (`0x8d1e`) calls command 4 at
  `0x8d55`; `SGMSWPEFFECTSENDPARAM` (`0xb1e4`) calls command 14 at `0xb21b`;
  `TGMSETSAMPLERATE` (`0xb942`) calls command 19 at `0xbb38`.
- `sxgma.drv` does not call command 7; its PCM generation path uses command 20
  with the four-plane descriptor. Command 7 is the simpler host-facing form of
  the same render path.

### `sxgxg.dll` (16-bit message/long-event API)

Imports from `XGDRV`: `SGMSWPGETMAXVOICE` (`0x28460`), `SGMPSWPOUT` (`0x28461`),
`SGMPSWPIN` (`0x28462`). Exports used by `sxgma.drv`:

| Export | Offset | Behavior |
|---|---:|---|
| `MOHMESSAGE` | `0x320c` | queues short MIDI messages and calls `sub_19C2` (`0x19c2`) |
| `SGMPRESET` | `0x32e2` | calls `sub_18BA` (`0x18ba`) |
| `SGMPMESSAGELONG` | `0x32f0` | calls `sub_1A88` (`0x1a88`) for long SysEx |
| `SGMPMODINIT` | `0x330a` | calls `sub_173C` (`0x173c`) |

`sxgxg.dll` calls `SGMPSWPOUT`/`SGMPSWPIN` from `sub_8E0` (`0x8e0`),
`sub_F02` (`0xf02`), `sub_101E` (`0x101e`), `sub_11F0` (`0x11f0`),
`sub_16BC` (`0x16bc`), `sub_1906` (`0x1906`), and `sub_3466` (`0x3466`) to
read part/voice state and push tone-generator parameters. These are the
16-bit message/part-state bridge; the actual VxD stream input is the
`recMessageDrv` / `modMessage` command 17/`0x60`/`0x61` path in `sxgma.drv`.

### `sxgapi.dll` (16-bit `recMessageDrv` bridge)

`LIBMAIN` (`0x5d4`) loads `sxgma.drv` (`LoadLibrary` at `0x5e8`) and resolves
`recMessageDrv` with `GetProcAddress` at `0x60e` (also `SxgGetGenStatus` and
`SXGRecTgStopChk`). The exported `RECMESSAGE16` stub at `0x6a2` switches on
messages 0..5 and calls the resolved `recMessageDrv`; message 4 passes the
six-word argument set used by `SXGRECGENERATE`. `sxgapi32.dll` is the 32-bit
side of this API.

## PolyVL (`Sxgpvknl.vxd`) and Speech Generation (`sxgsgknl.vxd`)

Both plugin VxDs are mapped and implemented in `original/sxg_pvl_engine.*`,
`original/sxg_sg_engine.*`, and `original/sxg_plugin_engine.*`. Integration
was guided by the S-YXG100 Hybrid reference
(`github.com/OnjLouis/syxg100-hybrid`, `Source/NativeVlEngine.cpp` and
`Source/NativeSgEngine.cpp`; local mirror
`D:/Downloads/sbpci128_unpacked/syxg100-hybrid-ref`). The supplied PVL image is
a different build from the S-YXG100 Hybrid VST copy, so its offsets must stay
in `sxg_pvl_engine.cpp`; the SG VxD is byte-identical between the packages
(`e096c887c5b0492a0a0e205890933fbf5bcd259b102a8eddcfa3ed1cfe0154fa`).

Rate/stack strategy of the hybrid reference: `HybridVst.cpp` fixes
`nativeSampleRate` at 44100 and constructs `NativeVlEngine`/`NativeSgEngine`
at that rate; `StreamingRateAdapter` linearly resamples plugin buses only
when the host rate differs from 44100. `XgEffectsBridge` hooks the S-YXG50
VST voice render (128-frame float buses) rather than the Win9x command-20
S16 internal-rate bus, and `NativeVlEngine::enableCallbackStackCode()`
proactively makes the callback stack range executable. The base command-20
path instead consumes the external four-plane bus at the base engine's
internal 3/4 rate (33.075 kHz at 44.1 kHz output), so `CompositeEngine`
must resample 44.1 kHz PVL/SG planes to 33.075 kHz before command 20; see
below.

### PVL VxD build

`Sxgpvknl.vxd` is `1,834,123` bytes (`0x1aee3c` mapped object image) and
reports `SVL Ver.0.20d` at image offset `0x95dac`
(`SHA-256 308c43dbc35fc8ae06a4cbf4b76276af1a00121773c43b137c3b433b698abcfd`).

| Item | Offset | Notes |
|---|---:|---|
| Version string | `0x95dac` | `SVL Ver.0.20d` |
| Critical init | `0x171860` | returns 1 |
| Device init | `0x171870` | invokes VMM `Get_DDB` checks |
| Command dispatcher | `0x171910` | cdecl `(command, arg1, arg2)` |
| Render-state init | `0x16d121` | command 2 path |
| Backend gate | `0x159640` | `0` = software renderer active |
| Backend available | `0x15972c` | 1 after initialization |
| Generated renderer pointer | `0x159644` | image-resident generated code |
| Generated heap pointer | `0x15971c` | storage for generated code/state |
| Generated callback base | `0x16d2d0` | callback code target in generated range |
| Voice 0 state | `0x95f10` | `0x9c64` bytes per voice |
| Active voice channel flag | `0x9bc53` | `0xff` unassigned; source channel when active |

Dispatcher commands verified in this build:

- Command 4: sample rate; both arguments must equal `0xac44` (44100).
- Command 5: short MIDI packed `status | d1<<8 | d2<<16`.
- Command 6: pointer to `{uint8_t *data; uint32_t size}` for SysEx.
- Command 7: render descriptor `{frame_offset, frames, reserved, planes,
  result}`; four contiguous planes at `0x2000` byte strides (dry, reverb,
  chorus, variation). The VxD uses 256-frame internal cadence.
- Command 13: polyphony `1..8`; command 3 disposes engine state.

The PVL VxD contains eight SIDT/SGDT anti-debug checks at image offsets
`0x16d1ba`, `0x172f80`, `0x17ba40`, `0x1830e0`, `0x188020`, `0x18a170`,
`0x18d760`, and `0x19a5c0`, with restore companion `0x16d26e`. Each uses key
constants `0x00aec13c` / `0x00a60684`; they are patched to `ret` at image
load. The debugger-probe loop at `0x19a4e0` (which builds a stack VMMCall
thunk and calls `Get_DDB` with device IDs `0x0002` SICE, `0x0202` SIWVID, and
`0x7a5f` SoftICE) is also patched to `ret`. Any remaining VMMCall
`Get_DDB` (`int 20h`, service `0x0146`) or `Get_Cur_VM_Handle` (`0x0001`)
probes are emulated by the VEH without invoking the real VMM.

PVL also generates executable code on the stack for VMMCall thunks and
setup/decoder loops (for example a stack VMMCall stub
`CD 20 46 01 01 00 C3` and a generated stack decoder loop). The VEH must make
**both** the page containing EIP and the
page containing `ExceptionInformation[1]` executable when an execute
fault occurs: these small code blocks can straddle a 4 KiB page boundary. Protecting
only the EIP page makes an instruction at page-end re-fault forever (observed
as an intermittent hang during `deviceInit` or the first note).

PVL bank/program selection is validated by the VxD against the `Sxgpv.dll`
plugin table: VL content uses bank MSB `0x21`/`0x51`/`0x61` (33/81/97), bank
LSB `0x70..0x77` (112..119), and a valid program for that LSB row (for
example LSB `0x70` with program `0x15` or `0x38`). Sending an invalid
bank/program leaves voice flag `0xff` and produces no voice. A
`F0 43 10 4C 70 00 <voice> <channel> F7` assignment binds a voice; explicit
multi-voice assignments are remapped per engine to voice 0 / canonical
channel 2, while unassigned mono VL songs use voice 0 on the source channel
(typically channel 0). The VxD must be warmed up by rendering 256 silent
frames after bank/program/assignment setup and before the first note; without
this pre-render the generated renderer remains zero.

### SG VxD

`sxgsgknl.vxd` (365,827 bytes) uses three LE objects; unlike the base and PVL
loaders, the SG image requires **1 MB object alignment** (object 0 at offset
0, object 1 at `0x100000`, object 2 at `0x200000`; total image
`0x20005c`). It is mapped at image base `0x20000000`.

| Item | Offset | Notes |
|---|---:|---|
| Control dispatcher | `0x21e` | cdecl 4 args; operations 0..2 and 27 init, 28 shutdown |
| SG dispatcher | `0x1419f8` | cdecl `(operation, arg1, arg2)` |
| `vfmOpen` / `vfmClose` | `0x143699` / `0x1437d5` | 44100 Hz |
| `processEvents` | `0x142109` | pump MIDI short/long queue |
| `acceptsMidiChannel` | `0x15064e` | returns 0 for accepted channels |
| `sgEnable` | `0x14911d` | unary 0/1 |
| Render host bridge | `0x1460f9` | `(HostState*, RenderRequest*)`, 0x1000-sample plane stride |
| Output plane selector | `0x153bfd` | set to `0x2000` |
| Startup patch | `0x1533c8` | `80 65 fc 00` -> `c6 45 fc 01` (one-slot init fix) |
| VMM heap services | `0x0001804f` / `0x00018051` | `int 20h` `_HeapAllocate` / `_HeapFree` |

The SG engine calls control operations 0, 1, 2, 27, dispatcher reset 5, opens
`vfmOpen(44100)`, sends `17/5`, `17/0x20`, enables `sgEnable(1)`, then sends
all short and SysEx MIDI events through dispatcher commands `17/0x60`/`17/0x61`
followed by `processEvents`. Rendering runs in 256-frame host-bridge quanta.
`acceptsMidiChannel` validates the current route via `sub_C0148EE6`, which
accepts either bank MSB `0x52` (82, used by the demo songs) or `0x62` (98,
the hybrid plugin-table value) with bank LSB 0; both values are valid. The
configured SG model in the demo corpus routes channel 0 (`routeMask=0x0001`);
notes on that channel are suppressed from the base XG engine while other
channels remain AWM. `SgEngine::render` calls the host bridge with
`HostState{0, 1}` and `RenderRequest{0, frames, 0, output, done}` in 256-frame
quanta, copying four planes of `0x1000` int16 samples (`0x2000` bytes) each.
The bridge's host-callback globals at `0x146121`/`0x14612a` point to
`0x1210c0`/`0x1210c4`; both must be nonzero for host rendering, which occurs
after SG configuration. `SgEngine::initialize` calls `vfmOpen(44100)` after
the control operations using a literal 44100: a local rate value carried
across the VxD control calls was observed corrupted.

### Composite bus integration

The original player wraps the base engine (`OriginalEngine` for WDM PE or
`VxDEngine` for Win9x VxD) in `CompositeEngine`:

- PVL voice engines and the SG engine render four-plane stereo S16 output
  (dry, reverb, chorus, variation; `0x2000` byte plane stride).
- `CompositeEngine` preloads eight one-voice PVL engines during configure
  (image loads sequentially, `initialize()` runs on a persistent fork-join
  pool capped at 8 total threads) and renders simultaneous started voices
  concurrently. Channel reassignment and MIDI reset keep the initialized
  engines, send CC120 to the old native channel, replay setup SysEx/short
  state, and run the 256-frame silent warm-up again before the next note;
  without that warm-up the first note per channel after stop/replay is
  swallowed by the VxD renderer generation. Multi-voice `ForYou.MID` offline
  render dropped from 16.7 s to 7.8 s for 20 s audio (about 2.5x realtime on
  one 32-bit process); the 64-bit launcher + 32-bit worker path renders about
  3.4x realtime.
- Plugin output is summed into the external four-plane bus and passed through
  base command 20 via `render_with_bus()`. PVL and SG render at 44.1 kHz, but
  command 20 consumes `desc[2]` at the base engine's internal 3/4 rate
  (33.075 kHz for 44.1 kHz output: 384 internal frames per 512 output frames)
  and its output stage upsamples 3:4. Composite therefore resamples each
  plugin plane 4:3 (polyphase linear 4 input -> 3 output) before the bus and
  pads blocks to 16 frames. Feeding 44.1 kHz frames directly makes plugin
  audio play 3/4 speed (about five semitones flat) with block-edge gaps and
  distortion.
- Base command 20's descriptor is passed as **arg2** (`cmd(20, 0, desc)`) in
  both base engines. `desc[2]` is the prefilled four-plane bus; the base engine
  adds its own internal planes and runs effects/final output into `desc[3]`.
- Command 20 is fed 16-frame-padded frame counts so the MMX stage's 3/4
  scaling stays 4-frame aligned; the MIDI drain (`command 17/0`) runs before
  command 20 just as command 7 does.
- `sxg_original_play` defaults to the WDM `sxgxgwdm.sys` engine; set
  `[original] driver = Sxgxgknl.vxd` in `config.ini` (or pass `--driver`) to
  use the Win9x VxD as the playback engine. Shared `meta_bank`/`wave_bank`
  config values default to the 4 MB `sxgbin41.tbl`/`sxgwave4.tbl` pair, which
  is compatible with both engines.
- VL routing selects PVL for bank MSB `33`/`81`/`97` plus explicit voice
  assignments; bank selects are sent to both the base and PVL engines,
  and non-note VL events continue to the base engine so a late PVL failure
  leaves a valid AWM/capital-tone fallback state. Retain-XG note
  release/reassignment logic is ported from the hybrid engine.
- SG starts on `F0 43 10 5D ...`; setup history (short events and SysEx) is
  replayed, and base note-on/note-off suppression is limited to channels in
  the SG route mask. Other channels remain base AWM.
- When PVL/SG are disabled (or non-44100 Hz playback is requested), the
  composite sends every event to the base XG engine and uses the normal
  command-7 path, preserving the original capital-tone/AWM fallback. Missing
  or failed plugin VxDs disable only that plugin; non-note base forwarding
  keeps the fallback state complete.
