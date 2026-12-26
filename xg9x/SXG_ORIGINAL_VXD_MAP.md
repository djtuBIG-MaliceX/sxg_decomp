# S-YXG50 Windows 9x VxD entrypoint map

Evidence for the Windows 95/98 package in `xg9x/`. The actual synthesizer is
the 32-bit LE VxD `Sxgxgknl.vxd`; `sxgma.drv` and `sxgxg.dll` are 16-bit NE
ring-3 wrappers around it.

## Artifacts and hashes

SHA-256 values were verified with REA `inspect file_strings` /
`inspect byte_entropy`:

| File | SHA-256 |
|---|---|
| `Sxgxgknl.vxd` | `a6c042284b4f21e936d9957c0b98a9cfea8a2980da191da545acd89f30abebf7` |
| `sxgma.drv` | `198ab9b06cc8ddf4b0ef05df5995722d371184488c4eb264d3a6ee972dba5cc8` |
| `sxgxg.dll` | `c2c2b51ba7414abcdbf89189f4ec20295a291d3cc1db8e0bb7056c4bbbb86ec1` |
| `sxgapi.dll` | supporting 16-bit `recMessageDrv` thunk, not part of the engine |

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

## Deferred PolyVL / Speech Generation hooks

Not implemented in this change and not verified in `xg9x/`. Known hook sources
in the separate `syxg100-hybrid` reference tree
(`D:/Downloads/sbpci128_unpacked/syxg100-hybrid-ref/Source/`, mirrored in the
local hybrid package) are:

- `NativeVlEngine.cpp` (PolyVL, `Sxgpvknl.vxd` / `Sxgpv.dll`):
  `criticalInitOffset=0x00172100`, `deviceInitOffset=0x00172110`,
  `commandDispatcherOffset=0x001721b0`, `renderStateInitOffset=0x0016d9c1`,
  `callbackPrepareOffset=0x00197620`, `callbackInstallOffset=0x00195730`,
  `callbackSourceOffset=0x00095ee0`,
  `callbackSourcePointerOffset=0x000e4200`,
  `callbackPointerOffset=0x000f1f60`, `backendGateOffset=0x00159ee0`,
  `backendAvailableOffset=0x00159fcc`,
  `backendCoefficientUploadOffset=0x001a6dcf`,
  `backendTransportReadbackOffset=0x001a6e20`,
  `backendTransportEpilogueOffset=0x001a6e94`, `planeStride=0x2000`,
  `nativeQuantumFrames=256`.
- `NativeSgEngine.cpp` (Speech Generation, `Sxgsgknl.vxd` / `Sxgsg.dll`):
  `controlDispatcherOffset=0x21e`, `sgDispatcherOffset=0x001419f8`,
  `vfmOpenOffset=0x00143699`, `vfmCloseOffset=0x001437d5`,
  `processEventsOffset=0x00142109`, `acceptsMidiChannelOffset=0x0015064e`,
  `sgEnableOffset=0x0014911d`, `renderHostBridgeOffset=0x001460f9`,
  `outputPlaneSelectorOffset=0x00153bfd`, `fpuGuardStartOffset=0x00143573`,
  `fpuGuardEndOffset=0x001435df`, `ringCliOffset=0x001422ef`,
  `ringStiOffset=0x0014230e`, `vmmHeapAllocate=0x0001804f`,
  `vmmHeapFree=0x00018051`, `outputPlaneStrideSamples=0x1000`,
  `nativeQuantumFrames=256`.

These addresses are recorded only as future hooks; do not add PolyVL/SG classes,
factory branches, or build targets until their images are mapped and verified
in this package.
