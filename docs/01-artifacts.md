# Artifact inventory and PE metadata

All hashes are SHA-256 of the unmodified files in the repository root.

## PE images

### `sxgxgwdm.sys`

- PE32 native driver, x86 (Intel 80386), subsystem `1` (native).
- Image base: `0x10000`; entry point RVA: `0xe5180` → VA **`0xf5180`** (`DriverEntry`).
- `SizeOfImage`: `0xec080`; no export directory.
- PDB path (CodeView RSDS): `h:\work\vswp2\winxp\objfre\i386\sxgxgwdm.pdb`
  - Debug directory at RVA `0x46c88`, type CodeView (2), signature
    `ED82E5A0-D2B0-426B-AA69-06A72371B572`, age `1`.
- Sections:

| Section | VA | Virtual size | Raw offset | Raw size | Notes |
|---|---:|---:|---:|---:|---|
| `.text` | `0x10380` | `0x1808c` | `0x380` | `0x18100` | Driver entry stubs, miniport, PortCls glue, first synth helpers |
| `_LTEXT` | `0x28480` | `0x17bf3` | `0x18480` | `0x17c00` | Contains executable functions despite the name |
| `_LDATA` | `0x40080` | `0x48` | `0x30080` | `0x80` | Loader data |
| `.rdata` | `0x40100` | `0x16bcd` | `0x30100` | `0x16c00` | GUIDs, vtables, strings, constants |
| `.data` | `0x56d00` | `0x91f30` | `0x46d00` | `0x91f80` | Global engine state, many runtime tables |
| `_LDATA` | `0xe8c80` | `0xc4e8` | `0xd8c80` | `0xc500` | Loader data |
| `INIT` | `0xf5180` | `0x5c8` | `0xe5180` | `0x600` | `DriverEntry` and discardable init data |
| `.rsrc` | `0xf5780` | `0x450` | `0xe5780` | `0x480` | Resources |
| `.reloc` | `0xf5c00` | `0x6466` | `0xe5c00` | `0x6480` | Base relocations |

#### Imports (`sxgxgwdm.sys`)

`inspect_pe_imports` reports 3 DLLs, 52 imported functions, 0 delay imports.

- **`ntoskrnl.exe`** (44): `KeRestoreFloatingPointState`, `KeSaveFloatingPointState`,
  `KeInitializeMutex`, `KeWaitForSingleObject`, `KeReleaseMutex`,
  `KeInitializeSpinLock`, `KeQueryPerformanceCounter` (via HAL/nt),
  `KeQuerySystemTime`, `ExAllocatePoolWithTag`, `ExFreePool`, `ExQueueWorkItem`,
  `InterlockedIncrement`, `InterlockedDecrement`, `IoAllocateMdl`, `IoFreeMdl`,
  `MmProbeAndLockPages`, `MmUnlockPages`, `MmMapLockedPagesSpecifyCache`,
  `IofCompleteRequest`, `ZwClose`, `ZwCreateFile`, `ZwReadFile`, `ZwWriteFile`,
  `ZwOpenKey`, `ZwQueryValueKey`, `ZwQueryInformationFile`, `RtlInitUnicodeString`,
  `RtlInitAnsiString`, `RtlAnsiStringToUnicodeString`, `RtlFreeUnicodeString`,
  `RtlEqualUnicodeString`, `RtlAppendUnicodeStringToString`, `RtlRaiseException`,
  `RtlExtendedIntegerMultiply`, `RtlExtendedLargeIntegerDivide`,
  `RtlTimeToTimeFields`, `RtlTimeFieldsToTime`, `memmove`, plus compiler
  helpers `_alldiv`, `_allmul`, `_allshr`, `_allshl`, `_except_handler3`.
- **`HAL.dll`** (3): `KeQueryPerformanceCounter`, `KfAcquireSpinLock`,
  `KfReleaseSpinLock`.
- **`portcls.sys`** (5): `PcInitializeAdapterDriver`, `PcAddAdapterDevice`,
  `PcNewPort`, `PcRegisterSubdevice`, `PcNewRegistryKey`.

No debugger-related APIs (`IsDebuggerPresent`, `DbgBreakPoint`,
`NtQueryInformationProcess`, etc.) are imported.

#### Exports

None. The driver exposes no named or ordinal exports.

### `sxgapi32.dll`

- PE32 DLL, x86, image base `0x10000000`, entry RVA `0x18cd`.
- Exports:

| Ordinal | Name | RVA | VA |
|---:|---|---:|---:|
| 1 | `SxgGetStatus` | `0x1580` | `0x10001580` |
| 2 | `recMessage` | `0x12c0` | `0x100012c0` |

- Imports of interest: `KERNEL32!DeviceIoControl`, `CreateFileA`, `CloseHandle`,
  `KERNEL32!GetPrivateProfile*` (none), `SETUPAPI!SetupDi*`, `WINMM!midiOut*`,
  `USER32!MessageBoxA`, `wsprintfA`. Device I/O is via `DeviceIoControl` with
  IOCTL `0x1DE004`.

### `sxgmacpl.cpl`

- PE32 DLL/CPL, x86, image base `0x10000000`, entry RVA `0x361e`.
- Exports:

| Ordinal | Name | RVA | VA |
|---:|---|---:|---:|
| 1 | `CPlApplet` | `0x1520` | `0x10001520` |
| 2 | `_SxgCplGetInfo@4` | `0x2f20` | `0x10002f20` |
| 3 | `SxgCplSetVersionInfo` | `0x13b0` | `0x100013b0` |

- Registry/config strings include:
  `SOFTWARE\YAMAHA\sxgb\setup\`, `Software\YAMAHA\sxgb\env\`,
  `Software\YAMAHA\sxgb\web\`, `Software\Microsoft\Multimedia\sxgb\setup\`.
- Settings names referenced by the UI: `fs`, `reverb`, `chorus`, `variation`,
  `cpuload`, `poly`, `waveset`, `taskbar`, `easyset`.
- The applet does not import `RegSetValue*` or `WritePrivateProfile*`; writes
  are routed through the driver IOCTL (commands 35/37).

### `sxgtkbar.exe`

- PE32 GUI executable, x86, image base `0x400000`, entry RVA `0x2743`.
- No exports.
- Notable strings: `c:\yamaha\syxg50`, `\XGPlayer.exe`, `\XGPlayer.hlp`,
  `\sxgctrl.hlp`, `sxgma.ini`, `rundll32.exe shell32.dll,Control_RunDLL
  sxgmacpl.cpl`, `YAMAHA SXG Driver`, `YAMAHA XG WDM SoftSynthesizer`,
  `YAMAHA XGlite WDM SoftSynthesizer`, `SXGTASKBARWINDOW`.
- Uses `DeviceIoControl` and MIDI WinMM APIs to detect/launch the configured
  device and taskbar UI.

## Data tables / ROM files

### `sxgbin21.tbl` and `sxgbin41.tbl`

Both are 100-byte headers followed by 17 sections. The header layout is:

| Offset | Size | Meaning |
|---:|---:|---|
| `0x00` | 16 | Product/version magic: `MU50 2MB V2.0` or `MU50 4MB V2.0` |
| `0x10` | 16 | Wave ROM filename (ASCII): `SXGWAVE2.TBL` or `SXGWAVE4.TBL` |
| `0x20` | 68 | 17 little-endian `DWORD` section sizes |
| `0x64` | variable | Section data; section pointers are formed cumulatively |

`sub_31AD9` reads the 100-byte header into a local stack copy, then for each
nonzero size at `header+0x20+i*4` sets global `dword_F348C[i]` to
`file_base + 0x64 + sum(previous sizes)`. The 17 global pointer slots are
`0xF348C` through `0xF34CC`.

| Section | 2 MB size | 4 MB size | 2 MB file offset | Notes / first bytes |
|---:|---:|---:|---:|---|
| 0 | `0x80` | `0x80` | `0x64` | `01 01 01 01...` |
| 1 | `0x80` | `0x80` | `0xe4` | `0b 0c 0b 0b...` |
| 2 | `0x80` | `0x80` | `0x164` | `14 15 00 00...` |
| 3 | `0x80` | `0x80` | `0x1e4` | `16 16 16 16...` |
| 4 | `0x1f00` | `0x1f00` | `0x264` | mostly `0xff` |
| 5 | `0x2490` | `0x2490` | `0x2164` | differs between 2 MB and 4 MB (`3c7066...` vs `3c3466...`) |
| 6 | `0xae` | `0xae` | `0x45f4` | differs at first bytes |
| 7 | `0x80` | `0x80` | `0x46a2` | sequence `00 01 02 ...` |
| 8 | `0x80` | `0x80` | `0x4722` | `01 00 00...` |
| 9 | `0x80` | `0x80` | `0x47a2` | `01 02 01 03...` |
| 10 | `0x80` | `0x80` | `0x4822` | `2e 2f 30 ...` |
| 11 | `0x1800` | `0x1800` | `0x48a2` | interleaved 16-bit table; differs between wavesets |
| 12 | `0x3800` | `0x3800` | `0x60a2` | `6d 74 6d 74...` |
| 13 | `0xfb2a` | `0xfb2a` | `0x98a2` | differs between wavesets |
| 14 | `0x5cae` | `0x5cae` | `0x193cc` | mostly identical |
| 15 | `0x1ec` | `0x1ec` | `0x1f07a` | 16-bit increasing values |
| 16 | `0x44a0` | `0x4410` | `0x1f266` | final per-waveset table |

The total `0x64 + sum(17 sizes)` equals the file size for both files.

### `sxgwave2.tbl` and `sxgwave4.tbl`

- Both begin with the same 4,196 ciphertext bytes; they diverge at offset
  `4196` (`0x1064`).
- The driver first transforms the whole file in `sub_15E2A`, then per-sample
  copies are XORed with `0xDC` in `sub_15E97`/`sub_16733`.
- Details and Python-verifiable formula are in [`04-wave-rom.md`](04-wave-rom.md).

### `sxgmasys.tbl`

- 108 bytes. First 16 bytes:
  `31 2e 30 30 2e 30 34 00 0e 57 40 00 00 08 00 00` (`"1.00.04\0"` then
  header words).
- Remaining 92 bytes are decoded by `sub_15D77`:
  1. choose key `0xAC`, or `0xEB` when payload byte 44 has bit `0x10` set;
  2. XOR all 92 bytes with that key;
  3. rotate every byte right by 1 (key `0xAC`) or 5 (key `0xEB`);
  4. restore byte 44 (rotate it back by the remaining 7 or 3 bits).
- Decoded for this file (`key=0xAC`, rotate 1):
  - payload offset `4`: `"sxgbin41.tbl"` (4 MB waveset metadata filename);
    `sub_15AA7` copies file offsets 20..35 into the 16-byte buffer at
    `unk_5737C`, and `sub_15953` returns that buffer as the fallback table path;
  - payload offset `24`: `"sys50.ini"` (timestamp/license filename used by
    `sub_159D6` when the expiry flag is set);
  - payload flags/fields: byte 44 = `0x01` (copied to `byte_5738C`; nonzero
    `byte_5738C & 0xEF` enables the full effects path), byte 68 = `0x00`,
    byte 76 = `0x01`, byte 84 = `0x01`.
- `sub_15DC7` validates printable-string fields via `sub_15DA2` and checks field
  ranges; `sub_15959`/`sub_159D6` implement optional expiry/time checks when
  payload byte 44 bit `0x10` is set.
- The decoded payload is checked in as
  `rom/decrypted/sxgmasys.plain.bin` (108 bytes; header unchanged, payload
  decoded; SHA-256 `684ea5917c98ce12bd833f7ba4bde8a111f93a5dca30aacabfb878b90d7e5f7c`).
  `tools/sxg_rom.py sys` reproduces it and prints the ASCII strings.
- This is a feature/system-setup record rather than synth wave data; remaining
  record fields are still being mapped.

## Windows 9x VxD package

Hashes are SHA-1 and SHA-256 of the unmodified package files. Detailed LE/NE
layout and fixup evidence are in [`SXG_ORIGINAL_VXD_MAP.md`](../xg9x/SXG_ORIGINAL_VXD_MAP.md).

| File | Size | SHA-1 | SHA-256 | Role |
|---|---:|---|---|---|
| `Sxgxgknl.vxd` | 1,086,560 | `61fa8a000dd4a8e7cf93c981e106d551531418dc` | `a6c042284b4f21e936d9957c0b98a9cfea8a2980da191da545acd89f30abebf7` | Windows 9x LE VxD base synth engine |
| `Sxgpvknl.vxd` | 1,834,123 | `538193fc17223ddf3f844c6996a1bd5771769e2c` | `308c43dbc35fc8ae06a4cbf4b76276af1a00121773c43b137c3b433b698abcfd` | PolyVL (PVL) VxD plugin engine |
| `sxgsgknl.vxd` | 365,827 | `41d8ae86e628f76f9f6bd8beb9a5d61c3c0d516e` | `e096c887c5b0492a0a0e205890933fbf5bcd259b102a8eddcfa3ed1cfe0154fa` | Speech Generation (SG) VxD plugin engine |
| `sxgma.drv` | 171,152 | `71e87dcbee9d839b040a54aa5305dc15fb0f17ce` | `198ab9b06cc8ddf4b0ef05df5995722d371184488c4eb264d3a6ee972dba5cc8` | 16-bit MME driver/ring-3 wrapper around `Sxgxgknl.vxd` |
| `sxgxg.dll` | 166,224 | `2750ee28c24ceba45876da4c358661412d58d638` | `c2c2b51ba7414abcdbf89189f4ec20295a291d3cc1db8e0bb7056c4bbbb86ec1` | 16-bit message/long-event API wrapper |
| `sxgapi.dll` | 9,228 | `f3e690849faa532c96f587e1b4a479b939c9f14d` | `5af13e74acd687b7ca88cd440c0ae30d6c3ea18f4a75c0c169653aea44a79eb8` | 16-bit `recMessageDrv` bridge |

## Import/export helper evidence

REA's PE helpers (run without a disassembler) confirmed complete import and
export tables for all four PE files. Evidence was generated with
`mcp-rea inspect_pe_imports` and `mcp-rea inspect_native_exports` (complete
detail). The driver's import hash and module inventory are reproducible from
the original file and SHA-256 above.
