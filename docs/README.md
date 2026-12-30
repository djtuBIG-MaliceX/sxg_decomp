# Yamaha S-YXG50 WDM driver — reverse-engineering notes

This directory records the static reverse-engineering work on the Windows XP WDM
soft synthesizer package in the repository root. The goal is to reach a portable,
recompilable implementation of the synth engine (DSP, sample loader, and control
surface), with a CLI that can accept MIDI and either play to desktop audio or
render a WAV. The existing XP driver remains the reference.

## Artifact inventory

| File | Size | SHA-256 | Role |
|---|---:|---|---|
| `sxgxgwdm.sys` | 966,784 | `b75a1c6a117466c875c49cf97c46b907cb3f7fe4c562f7d84f11e1921b62f8ca` | Windows XP WDM kernel driver; PortCls `PortDMus` miniport + synth engine |
| `sxgapi32.dll` | 36,864 | `08d4584626f7eb8b82e1b1e52275333608aef867439ff09823fbcf8cbe94337e` | 32-bit user-mode API wrapper (`recMessage`, `SxgGetStatus`) |
| `sxgmacpl.cpl` | 229,376 | `86f260e83ddbb677c4272d919661ee20e2d3cb51940d88f51a2f7920a60020f3` | 32-bit Control Panel applet; config UI |
| `sxgtkbar.exe` | 53,248 | `04b259a78e656834233c2f9dbd2a7f957c8b743e697f075561b92ddbe340a0a8` | Taskbar/tray helper and launcher |
| `sxgbin21.tbl` | 145,158 | `42f856db430735133e04f4ebb4e3d35d674942e64e3cc64927e01b8fc02821ba` | 2 MB waveset metadata/index (`SXGWAVE2.TBL`) |
| `sxgbin41.tbl` | 145,014 | `ee672326528fd4b7b5687c2776f9773e636593f10ab496941d289c407267cd65` | 4 MB waveset metadata/index (`SXGWAVE4.TBL`) |
| `sxgwave2.tbl` | 2,092,994 | `846c15907ce2f381224ea3bff316989e9b0114661eaa58a9a8e79106461702fa` | 2 MB encrypted wave ROM |
| `sxgwave4.tbl` | 4,299,476 | `1619a008c1ec6f9ef7e67ab0466c57b0a3f894b8b3ac653b8d41057af8c4fffc` | 4 MB encrypted wave ROM |
| `sxgmasys.tbl` | 108 | `c9e0e897bf0a282f5f04e65e5353423f32297cce3562ae26a758c51f0b70c05b` | Encoded system/setup record (`1.00.04`); decodes to `sxgbin41.tbl` and `sys50.ini` references |

All four PE files are 32-bit x86 PE images. `sxgxgwdm.sys` is a native subsystem
driver with image base `0x10000` and entry point `0xf5180` (`DriverEntry`).

### Windows 9x VxD package

| File | Size | SHA-1 | SHA-256 | Role |
|---|---:|---|---|---|
| `Sxgxgknl.vxd` | 1,086,560 | `61fa8a000dd4a8e7cf93c981e106d551531418dc` | `a6c042284b4f21e936d9957c0b98a9cfea8a2980da191da545acd89f30abebf7` | Windows 9x LE VxD base synth engine |
| `Sxgpvknl.vxd` | 1,834,123 | `538193fc17223ddf3f844c6996a1bd5771769e2c` | `308c43dbc35fc8ae06a4cbf4b76276af1a00121773c43b137c3b433b698abcfd` | PolyVL (PVL) VxD plugin engine |
| `sxgsgknl.vxd` | 365,827 | `41d8ae86e628f76f9f6bd8beb9a5d61c3c0d516e` | `e096c887c5b0492a0a0e205890933fbf5bcd259b102a8eddcfa3ed1cfe0154fa` | Speech Generation (SG) VxD plugin engine |
| `sxgma.drv` | 171,152 | `71e87dcbee9d839b040a54aa5305dc15fb0f17ce` | `198ab9b06cc8ddf4b0ef05df5995722d371184488c4eb264d3a6ee972dba5cc8` | 16-bit MME driver/ring-3 wrapper around `Sxgxgknl.vxd` |
| `sxgxg.dll` | 166,224 | `2750ee28c24ceba45876da4c358661412d58d638` | `c2c2b51ba7414abcdbf89189f4ec20295a291d3cc1db8e0bb7056c4bbbb86ec1` | 16-bit message/long-event API wrapper |
| `sxgapi.dll` | 9,228 | `f3e690849faa532c96f587e1b4a479b939c9f14d` | `5af13e74acd687b7ca88cd440c0ae30d6c3ea18f4a75c0c169653aea44a79eb8` | 16-bit `recMessageDrv` bridge |

## Main findings (current state)

1. **Entry point**: `DriverEntry` at `0xf5180` calls `PcInitializeAdapterDriver`
   and replaces two `DRIVER_OBJECT` callbacks:
   - `MajorFunction[14]` (`IRP_MJ_INTERNAL_DEVICE_CONTROL`, offset `+0x70`) →
     `sub_1042C`
   - `DriverUnload` (offset `+0x34`) → `sub_10480`
2. **Device path**: `AddDevice` (`0x1048c`) calls `PcAddAdapterDevice` with
   `StartDevice` (`0x10392`). `StartDevice` creates an `IPortDMus` port with
   `CLSID_PortDMus` (`{b7902fe9-fb0a-11d1-81b0-0060083316c1}`), builds a
   `CMiniportDMus` object, registers subdevice `SXGXGWDM`, and loads the
   `sxgsetup` registry values into the engine's 36-byte config block.
3. **User/kernel control surface**: `sxgxgwdm.sys` claims custom IOCTL
   `0x1DE004` on `IRP_MJ_INTERNAL_DEVICE_CONTROL`. The 12-byte input is
   `{command, arg1, arg2}`; the 4-byte output is the command return value.
   `sxgapi32.dll` and `sxgmacpl.cpl` both use this single IOCTL.
4. **Audio path**: The driver is a DirectMusic PortCls miniport
   (`CLSID_PortDMus`). `IMiniportDMus::NewStream` (`0x13596`) allocates a
   0xC8-byte `CSynthSinkDMus` (implements `ISynthSinkDMus` / `IMXF`) and a
   0x1D0-byte synth core (`0x10DA8`). MIDI events enter via
   `ISynthSinkDMus::PutMessage` (`0x128aa`), are drained by a work item
   (`0x12A86` → `0x1279E`), timestamped into a queue (`0x155C3`), and consumed
   during `ISynthSinkDMus::Render` (`0x13836` → `0x157AD` → command 7 →
   `0x17E79`).
5. **Wave ROM loading/encryption**: `sub_15939` chooses `sxgbin21.tbl` or
   `sxgbin41.tbl` from the `waveset` setting. `sub_27BF7` loads the metadata
   file, and `sub_27B54` reads the wave filename at offset `0x10` of that file
   (`SXGWAVE2.TBL` / `SXGWAVE4.TBL`) and loads it. `sub_15E2A` performs the
   first-stage whole-file transform:
   `out[i] = ROL8(cipher[i] ^ key[i] ^ (i & 0xFF), 4) ^ 0x5C`, where `key[i]`
   alternates `0x5D`, `0xA2`, `0x5D`, ...
   Section 16 of the metadata contains 16-byte sample records: each selects
   `[anchor - scale*A, anchor + scale*B)` in the stage-1 buffer, with
   `scale=1` for 8-bit samples and `scale=2` for 16-bit samples. All sample
   regions (8-bit and 16-bit) are XOR-decoded with `0xDC` per byte; the 16-bit
   voice path (`sub_28F14`) uses `(word ^ 0x5CDC) - 0x8000`, equivalent to
   signed 16-bit `word ^ 0xDCDC`. Decoded files and `tools/sxg_rom.py` are in
   `rom/decrypted/` (see `04-wave-rom.md`).
6. **Configuration**: Runtime names are `easyset`, `fs`, `reverb`, `chorus`,
   `variation`, `cpuload`, `poly`, `taskbar`, `waveset`. The control panel
   exposes reverb/chorus/variation booleans, CPU load 40–90%, polyphony
   24–512, waveset 2 MB/4 MB, sample rate 11.025/22.05/44.1 kHz, and taskbar
   toggle. Settings are sent to the driver via commands 35 (set) and 37
   (apply). See `03-ioctl-config.md`.
7. **Anti-debug**: No anti-debug API imports, debugger checks, `int 2d`, or
   PEB/BeingDebugged logic were found in the driver. `rdtsc` appears only in
   the CPU-load/timing path (`0x30591` case 0). If a later path is identified,
   the project rule is: patch it out; never reproduce it in reconstructed code.
8. **IDA/REA note**: REA IDA MCP opened the driver and provided the initial
   1417-procedure inventory and entry-point evidence. IDA 9.5's
   `auto_is_ok()` becomes false after a Hex-Rays decompile, so REA's
   `server_health` gate rejects subsequent IDA calls; bulk decompilation/call
   graph export was therefore completed against an isolated IDA database copy
   with the same artifact and symbols. The final function map contains all
   1419 functions from the IDA inventory.
9. **Reference engine execution and CLI**: `tools/sxg_emu.py` maps the original
   driver into Unicorn x86-32, stubs kernel imports, and runs the real engine
   commands. `tools/sxg_render.py` renders SMF MIDI to stereo WAV or plays it
   through Windows desktop audio, with `config.ini`/CLI settings matching the
   Control Panel. Both supplied MIDI files rendered end-to-end (see
   `07-emulator-cli.md`). This is a reference/oracle path, not the final
   recompiled engine.
10. **Portable native components**: `native/` now contains C++17 ROM/metadata
    decryption, SMF parsing, bit-exact mode-1 DSP resampling/output kernels,
    pre-voice/sample lookup/bounds, and the complete mode-1 voice renderers
    (`sub_28484`/`sub_28F14`). Outputs match the Python tools and emulator on
    both wave sets, both MIDI files, 4,224 pre-voice queries, 38,016 sample
    queries, randomized DSP vectors, and 12 voice-renderer differential cases
    (8/16-bit, multiple notes, frame counts, and sample rates). The native
    render-block pipeline (`sxg_render_pipeline`) also matches the emulator's
    command-7 path for a 256-frame single-voice block with effects bypassed.
    Native SysEx/CC classification (`sxg_sysex`, `sysex-info`) and a 16-channel
    MIDI control-state model (`sxg_midi_state`, `midi-state`) cover both
    supplied MIDI files. The native `sub_16DE4` parameter writer
    (`sxg_voice_param`, `sxg_param_tables.bin`) matches emulator voice bytes,
    diagnostics, and engine side arrays across 59 differential cases. The
    `sub_16B05`/`sub_16D60`/`sub_16C15`/`sub_16AA2` voice lifecycle is also
    ported and matched emulator lifecycle scenarios plus 40 randomized
    steal-selection cases. The effects dry stage (`sub_25679`),
    `sub_2561D`/`sub_255C1`/`sub_25565` slice scalers,
    `sub_250E0`/`sub_251F5`/`sub_25374` wrapper state/mix logic, and
    `sub_20587` disable-mask calculation are ported and differential-tested;
    the full `sub_20927` effect chain matches the emulator with null kernel
    hooks across 180 cases. The default `sub_216F4` reverb kernel is ported
    and matches ring, delay-buffer, and state data. `render_engine_block`
    matches an emulator 256-frame single-voice command-7 block PCM
    byte-for-byte after normalizing voice wave offsets. The `sub_23944`,
    `sub_220F8`, `sub_2225C`, `sub_24798`, `sub_2499C`, and `sub_24DE3`
    variation kernels and the remaining `sub_1632B` alternate kernels are
    ported and individually differential-tested, but runtime effect selection,
    chorus/variation wiring, XG SysEx parameter dispatch, and full MIDI/CC
    parity remain open. See [`08-progress-ledger.md`](08-progress-ledger.md).

## Document index

- [`01-artifacts.md`](01-artifacts.md) — PE metadata, imports/exports, hashes,
  table headers.
- [`02-entrypoint.md`](02-entrypoint.md) — `DriverEntry`, `AddDevice`,
  `StartDevice`, IRP/COM dispatch, call-flow map.
- [`03-ioctl-config.md`](03-ioctl-config.md) — user/kernel IOCTL protocol,
  command table, device interface GUIDs, control-panel registry settings.
- [`04-wave-rom.md`](04-wave-rom.md) — metadata tables, 17 sections, wave ROM
  decryption layers, sample data observations.
 - [`05-reconstruction-plan.md`](05-reconstruction-plan.md) — CLI/audio/WAV
   design, universal reimplementation plan, test MIDI inputs, anti-debug and
   encryption policy, open work.
 - [`06-dsp-engine.md`](06-dsp-engine.md) — synth core, DirectMusic/MIDI
   ingress, voice/part dispatch, render pipeline, DSP kernels and resampling.
 - [`07-emulator-cli.md`](07-emulator-cli.md) — Unicorn-based execution of the
   original 32-bit engine, MIDI→WAV rendering, desktop playback, verified
   outputs, and limitations.
 - [`08-progress-ledger.md`](08-progress-ledger.md) — native port completion
   ledger: implemented kernels, unwired XG effects, SysEx/MIDI/frontend gaps,
   and the reference-vs-native test matrix.
 - [`09-effect-parity-validation.md`](09-effect-parity-validation.md) —
   effect-driver port status, five-file 30 s validation, original-vs-VST
   discrepancies, and the 33-file `Awm_songs/` corpus sweep.
- [`10-platform-workers.md`](10-platform-workers.md) — 32-bit worker helper
  protocol, 64-bit launcher/32-bit standalone matrix, native Linux PE
  execution (driver and VST, no Wine), and audio/MIDI device selection.
- [`11-pvl-sg-native-reconstruction.md`](11-pvl-sg-native-reconstruction.md) —
  portable PolyVL/Speech Generation cores, plugin router, bus injection, and
  reference/plugin parity evidence.
- [`12-xg-sysex-ledger.md`](12-xg-sysex-ledger.md) — single-page ledger of
  every Studio4All XG SysEx command with NativeEngine/SGP2/router status and
  verification evidence.
- [`13-gm-gs-xg-sysex-ledger.md`](13-gm-gs-xg-sysex-ledger.md) — single-page
  ledger for the odasan DTM General MIDI Level 2, GM/GS/XG controller,
  GS/XG NRPN, GS/XG RPN, and GS System Exclusive tables with
  NativeEngine/SGP2/TG300B status.

- [`14-xg-spec-audit.md`](14-xg-spec-audit.md) — one-pager audit of the
  Yamaha XG Format Specifications v1.26 and XG Specifications v2.00 across
  all pages, with NativeEngine/SGP2 implementation status and spec gaps.
 - [`SXG_ORIGINAL_VXD_MAP.md`](../xg9x/SXG_ORIGINAL_VXD_MAP.md) — Windows 9x
   base VxD entrypoints, ring-3 wrappers, PolyVL/Speech Generation entrypoints,
   VEH/service shims, and command-20 PVL/SG bus integration.
 - [`function-map.md`](function-map.md) — complete 1419-function mapping
   (address, symbol, size, call degree, tags, key notes).
 - [`function-map.csv`](function-map.csv) — same data with complete direct
   caller/callee lists.
 - [`decompiled/README.md`](decompiled/README.md) — index of exported Hex-Rays
   pseudocode for all 1,419 functions (1,414 non-empty decompilations; 5
   functions are documented by disassembly/manual pseudocode instead).

## Test inputs

The user supplied two MIDI files for validation of a future CLI:

- `D:/MY SHIT/My Music/Sequences/Complete/Grounseed_Ending_XG.mid`
- `D:/Downloads/AB_Legacy.MID`

They are not copied into the repository in this pass.

 ## Immediate next work

- Decode the larger section 13/14 zone descriptors, voice envelope/filter
  fields, and the `sub_34E14` CC switch behind the MIDI note handlers.
- Reconstruct the effects chain (`sub_208AF`, `sub_2076B`, `sub_2053E`, etc.)
  and the XG SysEx parser (`sub_35145`, `sub_35104`, `sub_350C7`, `sub_34EBC`).
- Finish the remaining IOCTL command semantics (4/5/12/13/21/26–29/38
  subcommands) and confirm the 16-byte sample-record fields not yet named.
 - Compare mode 1 (x87) and mode 2 (MMX) DSP kernels to select canonical
   portable arithmetic, then implement the native portable renderer and WAV
   writer.
 - Use the Unicorn harness (`tools/sxg_emu.py` / `tools/sxg_render.py`) as the
   differential oracle while porting the voice/mix/effect code to portable
   source; use `tools/sxg_midi_cli.py` against a real XP install for additional
   reference captures.
