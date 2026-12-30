# User/kernel protocol, configuration, and control panel mapping

This document covers how the XP user-mode pieces find and talk to
`sxgxgwdm.sys`, the custom IOCTL command surface, and how the Control Panel
settings map to driver state.

## Device identity and enumeration

### User-mode API (`sxgapi32.dll`)

`sub_10001640` tries to open the device in this order:

1. Find a Media-class device whose friendly description is
   `YAMAHA XG WDM SoftSynthesizer`.
2. Fall back to `YAMAHA XGlite WDM SoftSynthesizer`.

The lookup (`sub_10001000`, `sub_10001030`) uses:

- Class GUID `GUID_DEVCLASS_MEDIA = {4D36E96C-E325-11CE-BFC1-08002BE10318}`
  at `sxgapi32.dll` VA `0x10005110`.
- `SetupDiGetClassDevsA`, `SetupDiEnumDeviceInfo`,
  `SetupDiGetDeviceRegistryPropertyA(SPDRP_DEVICEDESC)`, and
  `SetupDiGetDeviceInstanceIdA`.

Opening the device interface (`sub_100011B0`) enumerates:

- Interface class **`KSCATEGORY_AUDIO` =
  `{6994AD04-93EF-11D0-A3CC-00A0C9223196}`** at VA `0x10005100`.
- `SetupDiEnumDeviceInterfaces` / `SetupDiGetDeviceInterfaceDetailA`.
- `CreateFileA(devicePath, 0xC0000000, share=0, NULL, OPEN_EXISTING, 0, NULL)`.
- The resulting handle is used for `DeviceIoControl` with
  `dwIoControlCode = 0x1DE004`.

The Control Panel applet (`sxgmacpl.cpl`) duplicates the same device lookup
(`sub_10001000`/`sub_10001030`/`sub_100011B0`, then `sub_10003240` wrapper) and
the same IOCTL.

### IOCTL envelope

`DeviceIoControl(hDevice, 0x1DE004, InBuffer, 12, OutBuffer, 4, &returned, NULL)`

- Input `DWORD InBuffer[3] = { command, arg1, arg2 }`.
- Output: one `DWORD` (4 bytes).
- Driver IRP hook: `sub_1042C` (see [`02-entrypoint.md`](02-entrypoint.md)).
- The driver writes `sub_15B50(command, arg1, arg2)` into `SystemBuffer[0]` and
  completes the IRP with `Information = 4`.
- `arg1` and `arg2` are untyped 32-bit values. For string/pointer commands they
  are **32-bit user-mode pointers** passed inside the 12-byte input; the driver
  dereferences them in the calling process context. A direct user-mode CLI for
  the original XP driver must therefore be 32-bit (or use a 32-bit helper /
  DirectMusic API).

## IOCTL command table

`sub_15B50` handles six special command numbers; all others go to the
jump-table dispatcher `sub_15EE8` (valid range 0..33). The handlers below were
recovered from `sub_15B50` and the `sub_15EE8` jump table at VA `0x16107`.

| Cmd | Dispatch target | Current interpretation | Evidence / status |
|---:|---|---|---|
| 0 | `0x17F8C` | Returns `8193` (`0x2001`) | Verified |
| 1 | `0x17F84` | Returns string `"(C)YAMAHA 1996 - 2000"` | Verified |
| 2 | `0x18188(&dword_57390)` | Create/initialize global synth engine; returns 0, 1, or 4 (already initialized) | Verified |
| 3 | `0x17FB4(&dword_57390)` | Destroy global synth engine/context | Verified |
| 4 | `0x1826A(engine, subcmd, arg)` | Engine control/status sub-dispatcher (see below); includes CPU limit, format, stats, build date | Verified structurally |
| 5 | `0x184BD(engine, hz)` | Configure engine sample rate/resampler (11.025/22.05/44.1 kHz paths) | Verified |
| 6 | `0x179BC(value)` | Update global timing/phase accumulators (`dword_57468`, `dword_57474`) | Verified structurally |
| 7 | `0x17F57(engine, buffer, length)` | Render PCM into a user-supplied buffer (via `sub_17E79`) | Verified |
| 8 | `0x15911` | Stub returning 0 | Verified |
| 9 | `0x179EC` | Clear global timing/phase accumulators | Verified |
| 10 | `0x179FD` | Restore timing/phase accumulators from shadow values | Verified |
| 11 | inline at `0x160A3` | Store `arg1`/`arg2` at `engine+0x10028/+0x1002C`; XOR `arg1` buffer bytes with `0x5C` in place | Verified; alternate wave/input pre-decrypt path |
| 12 | `0x16DE4(engine, encoded_param, value)` | Per-voice/parameter control setter (bitfield-encoded parameter address; large MIDI/CC-style switch) | Verified structurally; exact parameter names pending |
| 13 | `0x1679E(engine, encoded_param)` | Getter counterpart for command 12 (byte or DWORD per group) | Verified structurally |
| 14 | `0x208AF(arg1, arg2)` | Engine control/effect sub-dispatcher (used by config apply for effect/handler setup) | Partially mapped |
| 15 | `0x15911` | Stub returning 0 | Verified |
| 16 | `0x173A0(engine, arg)` | Returns 0 (no-op/placeholder in this build) | Verified |
| 17 | `0x30591(arg1, arg2)` | Engine sub-dispatcher (see below): CPU timing, metadata load, engine reset/init, shutdown | Verified |
| 18 | `0x17987(engine, arg1, arg2)` | Returns 0 if engine nonzero, else 5 | Verified |
| 19 | `0x1854D(engine, code_a, code_b)` | Map quality codes to sample-rate pair and call `sub_18488` | Verified |
| 20 | `0x17E79(engine, descriptor)` | Render/parameter query using a 6-DWORD descriptor passed as **arg2**; `desc[2]` is an optional prefilled external four-plane bus, `desc[3]` receives final stereo PCM; the bus runs at the internal 3/4 rate and host callers pad frame counts to 16 | Verified; used for PVL/SG bus composition |
| 21 | `0x2FB77(arg1, arg2)` | Calls `sub_2F9AB`; if `arg2 != 0`, `sub_2F96C` + `sub_2F9E6` | Partially mapped |
| 22 | `0x173A5(1)` | `dword_573A0 = 1`: disables the CPU-load timing/limiter. While set, `sub_1731C` skips timing-based polyphony calculation and forces `engine+0x6E0B8 = 512`. Part of the normal `recMessage` message 0 open sequence; without it the engine recalculates polyphony from timing statistics and can clamp to the startup value 32. | Verified |
| 23 | `0x173A5(0)` | `dword_573A0 = 0`: re-enables CPU-load timing/limiting | Verified |
| 24 | `0x15914(1)` | Sets/checks the active-stream flag `dword_57378`; returns 1 on first set. First step in the normal `recMessage` message 0 open sequence. | Verified |
| 25 | inline | Clears `dword_57378`; returns 1 | Verified |
| 26 | `0x3028A(arg1, arg2)` | Parse/dispatch instrument/sample descriptor (`arg2[0]==1 → sub_31724`, `==2 → sub_3024C`); `sub_3024C` calls sample loader `sub_30BD6` | Partially mapped |
| 27 | `0x2FBA1(arg)` | Thunk → `sub_30B1F(arg)` | Handler address verified |
| 28 | `0x2FBA6()` | Thunk → `sub_30655()`; walks global sample/voice list at `dword_E8B24` | Handler address verified |
| 29 | `0x2FB57(arg)` | Selects global pointer `dword_E8C80` (`&dword_E8C84` vs `&unk_E8C94`) | Handler address verified |
| 30 | inline → `0x15E2A` | First-stage decrypt and load of wave ROM (see [`04-wave-rom.md`](04-wave-rom.md)) | Verified |
| 31 | inline | Free `engine+0x10028` wave buffer and zero it | Verified |
| 32 | no-op | Returns 0 | Verified |
| 33 | `0x18503(engine, hz)` | Output sample-rate/resampler setup (11.025/22.05/44.1 kHz; uses 44.1 kHz output pair) | Verified |
| 34 | `0x15447(name)` | Read named setting from driver config (returns value; `-1` on failure) | Verified through API/CPL usage |
| 35 | `0x15393(name, value)` | Write named setting to `sxgsetup` registry value and refresh cached config | Verified |
| 36 | default → `0x15EE8` | Not handled by switch; returns 0 | Verified |
| 37 | inline: `sub_15469(buf); sub_15BD3(buf)` | Copy the 36-byte config block and apply settings to the engine | Verified |
| 38 | inline: `return sub_15AA7() == 0` | Load/validate `sxgmasys.tbl`; true if success | Verified |

### Command 17 sub-dispatcher (`0x30591`)

| `arg1` | Calls | Current interpretation |
|---:|---|---|
| `0x00` | `rdtsc` / `sub_30504` | Measure/track CPU timing |
| `0x05` | clears `word_EB4B0/B4/B8` | Reset timing/CPU counters |
| `0x14` | `sub_31AD9(arg2)` | Parse 100-byte metadata header (`sxgbin21/41.tbl`) into 17 section pointers |
| `0x20` | `sub_3366B`, `sub_30AF2` | Engine/XG reset and init. `sub_3366B` -> `sub_39B5E(0)` resets XG state, then `sub_399BD(3)` -> `sub_398B0(3)` initializes per-part element reserves from the XG default table `byte_516F0` (drum parts 0/16/32/48 = 0, melodic parts = 2; totals clamped to 512 by `sub_3CBED`). `sub_30AF2` resets the event/work state. |
| `0x30` | `word_E8CAC = arg2` | Set the voice-pool polyphony target. `sub_30504` calls `sub_3342B(word_E8CAC)` on each drain to grow/shrink the active voice-slot pool (clamped to 512). The 512-slot pool keeps its free-slot FIFO ring and inactive LIFO stack (`sub_390D0`/`sub_3342B`); shrinking moves free ring slots to the inactive stack and drains active voices through `sub_392DC`, so shrinking while notes are active retires them. This is separate from `engine+0x6E0B8`, the render/voice-stealing limit maintained by `sub_1731C`. |
| `0x40` | `sub_32BC0` | Engine reset (calls `sub_3571E`) |
| `0x50` | `sub_31826` | Set global pointer `dword_EB780 = &unk_EB788` |
| `0x51` | `nullsub_8` | Shutdown/no-op |
| `0x60` | `sub_30374` | Render/engine helper |
| `0x61` | `sub_303BB` | Render/engine helper |
| other | returns 2 | Unknown subcommand |

### Command 4 sub-dispatcher (`0x1826A`) highlights

`sub_1826A(engine, code, value)` is a mixed engine control/status API. The
verified cases include:

- `code = 5`: `sub_178F9(value, 1)` — CPU load setting; called from
  `sub_15BD3` with the `cpuload` config value.
- `code = 0x398`: `sub_18149(engine, value, 1)` — sets effect mode
  `dword_CBBA8` (and engine+0x6E0F0 bit 31). With `dword_CBBA8=1`, command 14
  subcommands `9..28` dispatch through `sub_2076B`; `0x1A/0x1B/0x1C` are
  decimal 26/27/28. Note that enabling chorus/variation does not set their
  effect types: `sub_20587` still bypasses them while
  `byte_CB90A/byte_CB90B` remain 0 (`sub_1632B` returns 0). Command 14
  subcommand 9 calls `sub_20494(0xFF, packed)`; packed `0x01010001` sets
  reverb/chorus/variation types to 1.
- `code = 6`: `sub_1618F(value, 0)`, `sub_3058C()`, `sub_18010(0,0,0)` —
  format/engine reconfiguration path.
- `code = 0x387`: `sub_1789E(0)`; `code = 0x386` returns/clears a status field;
  `code = 0x389` returns `[engine+0x6E0B8]` (render/voice-state field).
- `code = 0x38E/0x38F/0x390`: `sub_17715(4/5/6)` statistics.
- `code = 0x3DE`: copies build string `"Nov 27 2001 11:26:52"`.
- `code = 0x3D4/0x3D5/0x3D6`: stores two values and calls `sub_16708`.

## Original playback initialization requirements

The normal API open path (`sxgapi32.dll` `recMessage` message 0) sends commands
`24` and `22` before configuring the sample rate. `sxg_original_play` must do
the same after engine reset:

- Command `24` marks the stream active.
- Command `22` sets `dword_573A0 = 1`, disabling the timing-based CPU limiter.
- Without command `22`, `sub_17BEE` calls `sub_1731C` while voices are active;
  `sub_1731C` computes `engine+0x6E0B8` from performance-counter statistics and
  can clamp it back to the constructor's startup value of 32, producing
  premature voice stealing even when command 17/0x30 requested 512.
- The per-channel XG element reserves are already initialized by command
  17/0x20 (`sub_399BD(3)` -> `sub_398B0(3)`); they do not need a separate
  initialization step. Defaults are drum part 0 and melodic part 2, matching
  XG spec Table 3-7 `08 nn 00` (default part10=0, other=2; spec data range
  00H-20H = 0-32). The original driver parser actually clamps the XG data
  byte to 0-64 (emulator probe: 33 and 64 accepted, 65+ -> 64), and the
  portable parsers mirror that observed clamp.

## `sxgapi32.dll` API mapping

`SxgGetStatus(DWORD *out, UINT size)`:

1. Sends command `903` (`0x387`) and gets a DWORD.
2. Sends command `902` (`0x386`) and gets a DWORD.
3. Writes `{status_903, status_386, 100}` (12 bytes max) to `out`.
4. Returns `1` if `out` is non-NULL, else `0`.

`recMessage(message, arg1, arg2)`:

| Message | User-mode behavior | Driver commands |
|---:|---|---|
| 0 | Probe/open device, init state, query `fs`, set sample rate | 24; if nonzero 22; 34 `"fs"`; 5 (sample rate) |
| 1 | Query `fs`; configure output and enable flags | 34 `"fs"`; 33 (rate); 23; 25 |
| 2 | Send engine subcommand 96 | 17, `arg1=96` |
| 3 | Send engine subcommand 97 | 17, `arg1=97` |
| 4 | Render PCM into caller-supplied buffer | 17 (arg 0); 7 (buffer pointer/length) |
| other | Returns 1 | none |

For message 4, the API calls `sub_10001510(OutBuffer, a3)` and the actual
`DeviceIoControl` body is command 7 with `arg1 = recMessage(arg2)` and
`arg2 = recMessage(arg1)`; the 32-bit output pointer is the caller's PCM buffer
and the first argument is its byte length.

### Control-panel cache / read / write path

`sxgmacpl.cpl` uses a small cache table (`off_1000A288`, pairs of name and
DWORD defaults). The helper functions are:

- `sub_100032C0` — raw `DeviceIoControl(0x1DE004)` wrapper.
- `sub_100030F0` / `sub_10002E70` — get a setting: if cache changed, send
  command 34 (`0x22`) with the name; if driver fails, fall back to the default.
- `sub_10003150` — set a setting: if cache changed, send command 35 (`0x23`)
  with name and value.
- `sub_10002100` — push all settings to the driver (via command 35) and send
  command 37 (`0x25`) to apply the config block.
- `sub_10002280` — read the UI defaults from
  `HKLM\SOFTWARE\YAMAHA\sxgb\setup\` and set radio/checkbox/slider controls.
- `sub_10002CA0` — read current settings into the same UI/model variables using
  the cache/driver getter, with range clamping.

The driver's persistent runtime key is a **PortCls-created device key
subkey named `sxgsetup`** (`sub_15071` creates `PcNewRegistryKey` then
`NewSubKey(L"sxgsetup")`). `sub_15393` (command 35) writes values there and
refreshes the cached 36-byte config block `unk_56EEC`.

## Configuration values

Names and defaults observed in the driver and control panel:

| Name | Meaning | Driver default (`sub_15071`) | Control-panel read default (`sub_10002280`) | Range / mapping |
|---|---|---:|---:|---|
| `easyset` | Easy-setup/basic mode flag | `0` | (cache) | 0/1; driver path uses it to choose simplified defaults |
| `fs` | Sample-rate quality | `1` (22,050) | `2` (44,100) | 0 = 11,025; 1 = 22,050; 2 = 44,100 |
| `reverb` | Receive Reverb | `1` | `1` | bool; disabled on XGlite-style branch |
| `chorus` | Receive Chorus | `1` | `1` | bool; disabled on XGlite-style branch |
| `variation` | Receive Variation | `1` | `1` | bool; disabled on XGlite-style branch |
| `cpuload` | Max CPU usage | `70` | `70` | percent; clamped 40..90 |
| `poly` | Polyphony | `32` | `32` | voices; clamped 32..512 |
| `taskbar` | Show taskbar icon | `1` | `1` | bool |
| `waveset` | Wave ROM size | `0` (2 MB) | `0` (2 MB) | 0 = `sxgbin21.tbl`/`sxgwave2.tbl`; 1 = `sxgbin41.tbl`/`sxgwave4.tbl` |

### Settings shown in the supplied Control Panel screenshot

- **Polyphony**: 32 selected (UI also offers 48, 64, 96, 128, 256, 512 and a
  slider; implementation clamps to 32..512).
- **Size**: 4 MB selected → `waveset=1`.
- **Maximum CPU Usage**: 90% (`cpuload=90`; UI presets 40/50/60/70/80/90 and a
  slider clamped to 40..90).
- **Receiving Effects**: Reverb, Chorus, Variation all checked.
- **Quality**: CD Quality 44K selected (`fs=2`), alternatives Radio Quality
  22K (`fs=1`) and Telephone Quality 11K (`fs=0`).
- **Show icon on the taskbar**: unchecked (`taskbar=0`).
- **Default Setting** button resets to UI defaults; the driver and CPL default
  tables are the source of truth, not the screenshot alone.

## Notes and edge cases

- The driver's `sub_15071` reads/writes values through PortCls registry
  handles; it does not store the config in the root `SOFTWARE\YAMAHA` key.
  The CPL's `SOFTWARE\YAMAHA\sxgb\setup\` reads are the UI bootstrap/persisted
  defaults; command 34/35 is the live driver channel.
- `sub_15BD3` applies a saved 36-byte config block (`a1[2..6]` are reverb,
  chorus, variation, cpuload, poly) and branches on `byte_5738C` (from the
  decoded `sxgmasys.tbl` bitmask) to either enable effects or force a reduced
  XGlite-style setup (`reverb/chorus/variation` set to 1/0/0 and poly=32).
- Commands 4/5/17/33 can reconfigure engine timing and resampling; they should
  be sequenced exactly as the original API/CPL does when reproducing the XP
  behavior.
- Commands 11 and 30 both store through `engine+0x10028/+0x1002C`; command 11
  is an in-place XOR-`0x5C` path, while command 30 is the full file decryptor
  described in [`04-wave-rom.md`](04-wave-rom.md).
