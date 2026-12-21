# Driver entrypoint and dispatch map

Image: `sxgxgwdm.sys` (SHA-256 `b75a1c6a...`). Virtual addresses are under image
base `0x10000`. The PE entry point RVA is `0xE5180`, which is VA **`0xF5180`**
in the `INIT` section.

```mermaid
flowchart TD
    PE["PE entry 0xF5180"] --> DE["DriverEntry"]
    DE --> PcInit["PcInitializeAdapterDriver(DriverObject, RegistryPath, AddDevice)"]
    DE --> Hook1["MajorFunction[14] = sub_1042C"]
    DE --> Hook2["DriverUnload = sub_10480"]
    PcInit --> AddDev["AddDevice 0x1048C"]
    AddDev --> PcAdd["PcAddAdapterDevice(..., StartDevice, 1, 0)"]
    PcAdd --> Start["StartDevice 0x10392"]
    Start --> NewPort["PcNewPort(CLSID_PortDMus)"]
    Start --> Mini["CMiniportDMus via sub_13556"]
    Start --> InitPort["OutPort->Init(...)"]
    Start --> RegSub["PcRegisterSubdevice(SXGXGWDM)"]
    Start --> ReadCfg["sub_15071: read sxgsetup config"]
    Hook1 --> IOCTL["IRP_MJ_INTERNAL_DEVICE_CONTROL"]
    IOCTL --> Claim{"Major=14 AND IoControl=0x1DE004?"}
    Claim -->|yes| Dispatch["sub_1547E -> sub_15B50(cmd,arg1,arg2)"]
    Claim -->|no| OldIRP["old MajorFunction[14] in dword_57340"]
    Dispatch --> Complete["SystemBuffer[0]=result; IoStatus.Information=4; complete IRP"]
```

## `DriverEntry` — `0xF5180`

Function extent: `0x38` bytes (`0xF5180..0xF51B8`, with data after the code in
`INIT`). The decompiled and disassembled form is:

```c
NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath)
{
    NTSTATUS status = PcInitializeAdapterDriver(DriverObject, RegistryPath, AddDevice);

    dword_57340 = (int)DriverObject->MajorFunction[14];  // +0x70
    DriverUnload = DriverObject->DriverUnload;           // +0x34
    DriverObject->MajorFunction[14] = sub_1042C;         // +0x70
    DriverObject->DriverUnload = sub_10480;              // +0x34
    dword_57344 = (int)DriverUnload;

    return status;
}
```

Key facts:

- `0xF518F` calls `PcInitializeAdapterDriver` (import thunk `0x13BDA`).
- `0x70` is `MajorFunction[14] = IRP_MJ_INTERNAL_DEVICE_CONTROL` (concrete
  driver-object offsets: `MajorFunction[14]` is at `0x70` in the x86
  `DRIVER_OBJECT`).
- `0x34` is `DriverUnload`.
- The old handler/function pointers are stored in globals `dword_57340` and
  `dword_57344`, so the hooks chain to PortCls/previous behavior.
- No anti-debug checks occur before or after the hook installation.

The `INIT` section contains a code/PDB trailer after the `ret 8` at `0xF51B5`;
do not interpret those bytes as instructions.

## `AddDevice` — `0x1048C`

```c
NTSTATUS __stdcall AddDevice(PDRIVER_OBJECT DriverObject, PDEVICE_OBJECT Pdo)
{
    return PcAddAdapterDevice(DriverObject, Pdo, StartDevice, 1, 0);
}
```

- `StartDevice` is passed as the `PDEVICE_ADD` callback (`0x10392`).
- `MaxObjects = 1`, `DeviceExtensionSize = 0`.
- The callback is invoked by `PcAddAdapterDevice` during PnP device add.

## `StartDevice` — `0x10392`

The function checks `ResourceList != NULL` (returns `0xC000000D` /
`STATUS_INVALID_PARAMETER` when null). It creates a DirectMusic port and
registers the synthesized subdevice.

Relevant constants:

- `ClassID` at VA `0x4028C`:
  `{B7902FE9-FB0A-11D1-81B0-0060083316C1}` = **`CLSID_PortDMus`**
  (confirmed against `dmusicks.h`).
- Subdevice name at VA `0x10380`: Unicode `L"SXGXGWDM"`.

Call sequence:

1. `PcNewPort(&OutPort, &ClassID)`.
2. `sub_13556(&v9, 0, NonPagedPool)`:
   allocates `0x3C` bytes with tag `'DmMp'` (`0x704D6D44`) and constructs a
   `CMiniportDMus` object (`sub_1352C`).
3. Calls the port's vtable slot `+0x0C` (`IPort::Init`) with:
   `OutPort` (`this`), `DeviceObject`, `Irp`, `CMiniportDMus`, outer unknown
   `NULL`, `ResourceList`.
4. On success: `PcRegisterSubdevice(DeviceObject, L"SXGXGWDM", OutPort)`.
5. Calls `sub_15071(DeviceObject)` to initialize the driver's `sxgsetup`
   registry config.
6. Releases the miniport and port objects through their `Release` slots.

The helper object `CMiniportDMus` is described in the COM section below.

## `IRP_MJ_INTERNAL_DEVICE_CONTROL` hook — `0x1042C`

This is the custom control surface used by both `sxgapi32.dll` and
`sxgmacpl.cpl`. It intercepts only IOCTL `0x1DE004`; all other IRPs are passed
to the previous handler `dword_57340`.

```c
// Simplified from 0x1042C..0x1047D
PIO_STACK_LOCATION stack = Irp->Tail.Overlay.CurrentStackLocation; // [Irp+0x60]
if (stack->MajorFunction == IRP_MJ_INTERNAL_DEVICE_CONTROL /* 14 */
    && stack->Parameters.DeviceIoControl.IoControlCode == 0x1DE004)
{
    DWORD *in = Irp->AssociatedIrp.SystemBuffer; // [Irp+0x0C]
    DWORD cmd  = in[0];
    DWORD arg1 = in[1];
    DWORD arg2 = in[2];

    // 0x10450 calls 0x1547E, a jmp to sub_15B50
    in[0] = sub_15B50(cmd, arg1, arg2);

    Irp->IoStatus.Status = STATUS_SUCCESS;
    Irp->IoStatus.Information = 4;
    IofCompleteRequest(Irp, 8);
    return STATUS_SUCCESS;
}
// else: jmp [dword_57340]
```

Notes:

- `sub_1547E` is a thunk (`jmp 0x15B50`). The call in the IRP hook is the
  actual entry into the command dispatcher.
- `IofCompleteRequest` is the complete request call observed at `0x10466`.
  The second argument is the compiler/IDA rendering; the important observable
  is status `0` and `Information = 4`.
- The input buffer is the system buffer for a `METHOD_BUFFERED`-style IOCTL.
  The user-mode wrappers pass only a 12-byte input and a 4-byte output buffer,
  then pass additional 32-bit pointers as `arg1`/`arg2` values in that input
  array. The driver reads those pointers directly (x86 WDM assumption).

## `DriverUnload` hook — `0x10480`

```c
int sub_10480()
{
    sub_1575C();                 // stop engine, release wave/config state
    return dword_57344();        // previous DriverUnload
}
```

`sub_1575C` (0x1575C) checks the global init flag `dword_57358` and, when set:

- stops any pending event state (`sub_15725` if `dword_5735C` is nonzero),
- sends command 28,
- sends command 17 with subcommand `0x51`,
- frees the system table (`sub_27BBE`),
- sends command 3 to destroy the engine object,
- frees `dword_57360`,
- clears the initialized flag.

## COM objects created by `StartDevice`

### `CMiniportDMus`

- Allocation: `0x3C` bytes, tag `'DmMp'` (`sub_13556`), constructed by
  `sub_1352C`.
- Primary interface vtable `off_40924` (8 slots) implements
  **`IMiniportDMus`**:

| Slot | VA | Method | Observed behavior |
|---:|---:|---|---|
| 0 | `0x12A4E` | `QueryInterface` | Forwards to outer unknown at `[this+0x0C]` |
| 1 | `0x12A66` | `AddRef` | Forwards to outer unknown |
| 2 | `0x12A76` | `Release` | Forwards to outer unknown |
| 3 | `0x125F4` | `GetDescription` | `*out = &unk_40818` (filter descriptor) |
| 4 | `0x12604` | `DataRangeIntersection` | Returns `STATUS_NOT_IMPLEMENTED` |
| 5 | `0x1260C` | `Init` | Stores Port (`a4`) at +0x10, AddRef, ServiceGroup=NULL, initializes mutex |
| 6 | `0x12298` | `Service` | `nullsub_1` (no-op) |
| 7 | `0x13596` | `NewStream` | Allocates synth sink + synth core; main synthesis entry |

- Embedded unknown object at `+4` uses vtable `off_40914`:
  QI `0x12558` (accepts `IID_IUnknown`, `IID_IMiniport`, `IID_IMiniportDMus`),
  AddRef `0x13BE7`, Release `0x13BFD`, delete `0x12958`.
- `sub_13C5E` initializes the embedded unknown/outer pointer at object `+0x0C`;
  the constructor overwrites the vtable with `off_40914`.

### `CSynthSinkDMus` (returned by `IMiniportDMus::NewStream`)

- Allocation: `0xC8` bytes, tag `'DmSs'` (`0x73536D44`), construction through
  `sub_12EC4`; core setup in `sub_12F16`.
- Primary vtable `off_40974` implements **`ISynthSinkDMus`**
  (`ISynthSinkDMus : IMXF : IUnknown`):

| Byte offset | VA | Method | Observed behavior |
|---:|---:|---|---|
| `+0x00` | `0x12A4E` | `QueryInterface` | Forwards to outer unknown at +0x0C |
| `+0x04` | `0x12A66` | `AddRef` | Forwards to outer unknown |
| `+0x08` | `0x12A76` | `Release` | Forwards to outer unknown |
| `+0x0C` | `0x12732` | `SetState` | Resets timing counters; state 0–2 calls `sub_10DA0(core)`, state 3 calls `sub_10D76`; stores state at +0x48 |
| `+0x10` | `0x128AA` | `PutMessage` | Enqueues `DMUS_KERNEL_EVENT` on a spinlock-protected list; queues work item `0x12A86` |
| `+0x14` | `0x12798` | `ConnectOutput` | No-op (returns 0) |
| `+0x18` | `0x12798` | `DisconnectOutput` | No-op (returns 0) |
| `+0x1C` | `0x13836` | `Render` | Locks mutex +0xA0, calls `sub_157AD(buffer,len,position)`, updates position at +0x80 |
| `+0x20` | `0x13880` | `SyncToMaster` | Synchronizes against master clock; uses `sub_13744`/`sub_13816` |
| `+0x24` | `0x138FC` | `SampleToRefTime` | Adds stored sample offset then calls `sub_137A2` |
| `+0x28` | `0x13922` | `RefTimeToSample` | Calls `sub_137E2` and subtracts stored offset |

- Embedded unknown at +4 uses vtable `off_40964`:
  QI `0x126D0` (accepts `IID_IUnknown`, `IID_IMXF`, `IID_ISynthSinkDMus`),
  AddRef `0x13BE7`, Release `0x13BFD`, delete `0x12EF6`.
- Constructor initializes a 28-byte timing/render context at object `+0x58`
  (`sub_1372C`, default sample rate 22050) and stores fields including the synth
  core pointer, state, spinlock, work item, and a mutex.

## `IMiniportDMus::NewStream` — `0x13596`

This is the central bridge from the DirectMusic port layer to the synthesizer.

Observed logic (simplified; exact argument names from `IMiniportDMus::NewStream`):

```c
NTSTATUS NewStream(
    PMXF *MXF,
    PUNKNOWN OuterUnknown,
    POOL_TYPE PoolType,
    ULONG PinID,
    DMUS_STREAM_TYPE StreamType,  // 0 = MIDI render, 2 = wave sink
    PKSDATAFORMAT DataFormat,
    PSERVICEGROUP *ServiceGroup,
    PAllocatorMXF AllocatorMXF,
    PMASTERCLOCK MasterClock,
    PULONGLONG SchedulePreFetch)
{
    if (StreamType != 0 && StreamType != 2) return STATUS_INVALID_PARAMETER;
    // only one stream at a time (byte at miniport + 0x38)
    // searches existing stream list at +0x14 for a compatible stream
    // otherwise:
    //   v14 = sub_12EC4(a3)   // 0xC8-byte CSynthSinkDMus
    //   if (a6 == 0) sub_12650(a9,a10)  // bind allocator + master clock
    //   else         sub_1268C(a7)      // wave-sink format
    //   sub_12F16(miniport? stream?)    // create synth core, work item, mutex
    //   AddRef(v14); *MXF = v14;
}
```

Key points:

- It returns an object that supports `IMXF` and `ISynthSinkDMus` (the object
  vtable in `off_40974`).
- `sub_12F16` allocates the 0x1D0-byte synth core through `sub_10876` with tag
  `'DmSS'` and constructs it with `sub_10DA8`, then calls `sub_10FAA(32, 32)`
  to size the voice pool (32 initial polyphony).
- The synth core constructor (`sub_10DA8`) preallocates 32 + 8 objects of
  `0x198` bytes and initializes a mutex, state, and default output rate
  `22050 Hz`.
- `StreamType` values come from `dmusicks.h`:
  `DMUS_STREAM_MIDI_RENDER = 0`, `DMUS_STREAM_MIDI_CAPTURE = 1`,
  `DMUS_STREAM_WAVE_SINK = 2`. The driver explicitly accepts only 0 and 2.

## Entry-tree summary

- **PnP/adapter**: `DriverEntry` → `PcInitializeAdapterDriver` → `AddDevice` →
  `PcAddAdapterDevice` → `StartDevice` → PortDMus/CMiniportDMus/`SXGXGWDM`.
- **Control plane**: custom IRP hook `sub_1042C` → `sub_15B50`/`sub_15EE8` →
  command handlers, including config (14/4/17/34/35/37), render command 7,
  wavetable commands 30/31, and state commands 2/3.
- **DirectMusic data plane**: `IMiniportDMus::NewStream` → `ISynthSinkDMus` →
  `PutMessage`/`Render` → event queue → synth core/DSP.
