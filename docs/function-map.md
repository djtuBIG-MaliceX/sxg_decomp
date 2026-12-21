# S-YXG50 driver function map
Source artifact: `sxgxgwdm.sys`, SHA-256 `b75a1c6a117466c875c49cf97c46b907cb3f7fe4c562f7d84f11e1921b62f8ca`.
Generated from IDA 9.5 analysis (REA IDA MCP provider inventory; direct IDB call-graph export for edges). Addresses are virtual addresses under image base `0x10000`. Counts are direct call edges only; indirect/com vtable dispatch is under-counted.
- Total functions: **1419**
- Named (non-`sub_`): **59**
- Direct call edges: **2080**
- Tags: `E` entry tree, `I` IOCTL/command tree, `N` miniport/NewStream tree, `R` render/event tree, `L` table/ROM loader tree, `C` config tree, `+root` no direct callers found.
Machine-readable full caller/callee lists: [`function-map.csv`](function-map.csv).
## Key entrypoints and control flow
| Address | Symbol | Role |
|---|---|---|
| `0xf5180` | `DriverEntry` | DriverEntry: PcInitializeAdapterDriver, hooks IRP_MJ_INTERNAL_DEVICE_CONTROL (+0x70) and DriverUnload (+0x34), saves old handlers in dword_57340/dword_57344. |
| `0x1048c` | `AddDevice` | AddDevice: PcAddAdapterDevice(DriverObject, PDO, StartDevice, 1, 0). |
| `0x10392` | `StartDevice` | StartDevice: PcNewPort(CLSID_PortDMus), builds CMiniportDMus, port Init, PcRegisterSubdevice(SXGXGWDM), reads sxgsetup config via sub_15071. |
| `0x1042c` | `sub_1042C` | IRP_MJ_INTERNAL_DEVICE_CONTROL hook: claims IOCTL 0x1DE004; input 3 DWORDs {cmd,arg1,arg2}, calls sub_15B50, returns DWORD in SystemBuffer[0]; otherwise chains old dispatch. |
| `0x10480` | `sub_10480` | DriverUnload hook: sub_1575C cleanup, then saved unload. |
| `0x1547e` | `sub_1547E` | Thunk to sub_15B50 (command dispatcher). |
| `0x15b50` | `sub_15B50` | IOCTL command dispatcher: special commands 24,25,34,35,37,38; all others -> sub_15EE8. |
| `0x15ee8` | `sub_15EE8` | Command table 0..33; jump table at 0x16107. Handles identification/version/config/render/reset/ROM commands. |
| `0x15071` | `sub_15071` | StartDevice registry setup: create/open sxgsetup, read defaults/values easyset,fs,reverb,chorus,variation,cpuload,poly,taskbar,waveset into unk_56EEC. |
| `0x13596` | `sub_13596` | IMiniportDMus::NewStream: allocates 0xC8-byte CSynthSinkDMus and 0x1D0-byte synth core; returns ISynthSinkDMus/IMXF stream. |
| `0x12f16` | `sub_12F16` | Synth sink init: allocates 0x1D0 core via sub_10DA8, sets 32 voices, spinlock, work item (sub_12A86), mutex. |
| `0x12ec4` | `sub_12EC4` | CSynthSinkDMus constructor (0xC8 bytes, vtables off_40974/off_40964, initializes context at +0x58). |
| `0x10da8` | `sub_10DA8` | Synth core constructor (0x1D0 bytes): 32+8 voice allocations (0x198 bytes), mutex, default rate 22050. |
| `0x1279e` | `sub_1279E` | Work item: drains DMUS_KERNEL_EVENTs and queues timestamped events via sub_155C3; returns list to allocator. |
| `0x155c3` | `sub_155C3` | Queue timestamped event node (24-byte header + copied event data) into global event list dword_5735C. |
| `0x157ad` | `sub_157AD` | ISynthSinkDMus render worker: buffers/time-slices output, calls command 7 (sub_17F57) for PCM rendering, updates timing. |
| `0x17e79` | `sub_17E79` | Render dispatcher (core): processes event/timing state and mixes in output buffer; returns status/counters. |
| `0x15e2a` | `sub_15E2A` | Wave ROM first-stage decrypt/load: allocates engine+0x10028 and decrypts whole encrypted wave table with toggling 0x5D/0xA2 key, ROL4, XOR 0x5C. |
| `0x15e97` | `sub_15E97` | Allocate sample copy and XOR every byte with 0xDC (sub_16733) - second-stage sample decode path. |
| `0x27bf7` | `sub_27BF7` | Load metadata table sxgbin21/41, load referenced wave ROM, send metadata to command 17/0x14. |
| `0x27b54` | `sub_27B54` | Load wave ROM named at metadata+0x10 and send it through command 30. |
| `0x31ad9` | `sub_31AD9` | Parse 100-byte metadata header; initialize 17 section pointers at file+0x64. |
| `0x30591` | `sub_30591` | Command 17 sub-dispatcher (arg1): 0=rdtsc/CPU, 5=clear CPU counters, 0x14=load metadata (sub_31AD9), 0x20/0x40/0x50=engine reset/init, 0x30=set word_E8CAC, 0x51=shutdown, 0x60/0x61=reset/clear. |

## API / COM interface map
- `CLSID_PortDMus` = `{b7902fe9-fb0a-11d1-81b0-0060083316c1}` at `0x4028c` (StartDevice `PcNewPort`).
- `IID_IMiniport` = `{b4c90a24-5791-11d0-86f9-00a0c911b544}`; `IID_IMiniportDMus` = `{c096df9d-fb09-11d1-81b0-0060083316c1}`.
- `IID_IMXF` = `{c096df9e-fb09-11d1-81b0-0060083316c1}`; `IID_ISynthSinkDMus` = `{1f476974-679b-11d2-8f7d-00c04fbf8fef}`.
- `CMiniportDMus` vtable `off_40924`: QI `0x12a4e` (forwards to outer `0x12558`), AddRef `0x12a66`, Release `0x12a76`, GetDescription `0x125f4`, DataRangeIntersection `0x12604`, Init `0x1260c`, Service `0x12298`, NewStream `0x13596`.
- `CSynthSinkDMus` vtable `off_40974`: QI `0x12a4e` (outer `0x126d0`), AddRef `0x12a66`, Release `0x12a76`, SetState `0x12732`, PutMessage `0x128aa`, ConnectOutput/DisconnectOutput `0x12798`, Render `0x13836`, SyncToMaster `0x13880`, SampleToRefTime `0x138fc`, RefTimeToSample `0x13922`.
## All functions
| Address | Name | Size | In | Out | Tags | Notes |
|---|---|---:|---:|---:|---|---|
| `0x10392` | `StartDevice` | `0x99` | 0 | 4 | E+root | StartDevice: PcNewPort(CLSID_PortDMus), builds CMiniportDMus, port Init, PcRegisterSubdevice(SXGXGWDM), reads sxgsetup config via sub_15071. |
| `0x1042c` | `sub_1042C` | `0x54` | 0 | 0 | E+root | IRP_MJ_INTERNAL_DEVICE_CONTROL hook: claims IOCTL 0x1DE004; input 3 DWORDs {cmd,arg1,arg2}, calls sub_15B50, returns DWORD in SystemBuffer[0]; otherwise chains old dispatch. |
| `0x10480` | `sub_10480` | `0xb` | 0 | 1 | E+root | DriverUnload hook: sub_1575C cleanup, then saved unload. |
| `0x1048c` | `AddDevice` | `0x19` | 0 | 1 | E+root | AddDevice: PcAddAdapterDevice(DriverObject, PDO, StartDevice, 1, 0). |
| `0x104a6` | `sub_104A6` | `0x25` | 1 | 0 | N |  |
| `0x104cc` | `sub_104CC` | `0x32` | 2 | 0 |  |  |
| `0x104fe` | `sub_104FE` | `0xc` | 0 | 1 | +root |  |
| `0x1050a` | `sub_1050A` | `0x22` | 2 | 0 | N |  |
| `0x1052c` | `sub_1052C` | `0x2a` | 1 | 0 | N |  |
| `0x10556` | `sub_10556` | `0x5` | 0 | 0 | +root |  |
| `0x1055c` | `sub_1055C` | `0x87` | 1 | 2 | N |  |
| `0x105e4` | `sub_105E4` | `0xc7` | 1 | 0 | N |  |
| `0x106ac` | `sub_106AC` | `0x9e` | 1 | 1 | N |  |
| `0x1074a` | `sub_1074A` | `0xd` | 2 | 0 | N |  |
| `0x10758` | `sub_10758` | `0x2c` | 1 | 0 |  |  |
| `0x10784` | `sub_10784` | `0x2a` | 1 | 0 |  |  |
| `0x107ae` | `sub_107AE` | `0xc7` | 1 | 4 | N |  |
| `0x10876` | `sub_10876` | `0x37` | 5 | 0 | EN |  |
| `0x108ae` | `??_GULI@@QAEPAXI@Z` | `0x1c` | 2 | 1 | N |  |
| `0x108ca` | `sub_108CA` | `0x48` | 3 | 3 | N |  |
| `0x10912` | `sub_10912` | `0x20` | 1 | 0 |  |  |
| `0x10932` | `sub_10932` | `0xb` | 1 | 0 |  |  |
| `0x1093e` | `sub_1093E` | `0x43` | 1 | 1 |  |  |
| `0x10982` | `sub_10982` | `0x23` | 2 | 0 | N |  |
| `0x109a6` | `sub_109A6` | `0x23` | 2 | 0 | N |  |
| `0x109ca` | `sub_109CA` | `0x7c` | 4 | 3 | N |  |
| `0x10a46` | `sub_10A46` | `0x58` | 1 | 3 |  |  |
| `0x10a9e` | `sub_10A9E` | `0x58` | 1 | 3 |  |  |
| `0x10af6` | `sub_10AF6` | `0x183` | 2 | 8 | N |  |
| `0x10c7a` | `sub_10C7A` | `0x76` | 1 | 4 | N |  |
| `0x10cf0` | `sub_10CF0` | `0x86` | 2 | 6 | N |  |
| `0x10d76` | `sub_10D76` | `0x2a` | 1 | 3 |  |  |
| `0x10da0` | `sub_10DA0` | `0x8` | 1 | 1 |  |  |
| `0x10da8` | `sub_10DA8` | `0x11b` | 1 | 8 | N | Synth core constructor (0x1D0 bytes): 32+8 voice allocations (0x198 bytes), mutex, default rate 22050. |
| `0x10ec4` | `sub_10EC4` | `0x22` | 2 | 1 | N |  |
| `0x10ee6` | `sub_10EE6` | `0x66` | 1 | 3 | N |  |
| `0x10f4c` | `sub_10F4C` | `0x5e` | 1 | 3 | N |  |
| `0x10faa` | `sub_10FAA` | `0x69` | 2 | 4 | N |  |
| `0x11014` | `sub_11014` | `0x71` | 1 | 3 | N |  |
| `0x11086` | `sub_11086` | `0x18` | 2 | 1 | N |  |
| `0x1109e` | `sub_1109E` | `0x21` | 2 | 0 | N |  |
| `0x110c0` | `sub_110C0` | `0x28` | 1 | 0 |  |  |
| `0x110e8` | `sub_110E8` | `0x37` | 1 | 2 | N |  |
| `0x11120` | `sub_11120` | `0xad` | 1 | 0 |  |  |
| `0x111ce` | `sub_111CE` | `0x26` | 3 | 0 | N |  |
| `0x111f4` | `sub_111F4` | `0x78` | 1 | 2 | N |  |
| `0x1126c` | `sub_1126C` | `0xeb` | 1 | 0 |  |  |
| `0x11358` | `sub_11358` | `0x26` | 2 | 2 |  |  |
| `0x113cc` | `sub_113CC` | `0x1b` | 1 | 2 |  |  |
| `0x113e8` | `sub_113E8` | `0x13` | 1 | 0 |  |  |
| `0x113fc` | `sub_113FC` | `0x2a` | 2 | 0 | N |  |
| `0x11426` | `sub_11426` | `0x83` | 1 | 0 |  |  |
| `0x114aa` | `sub_114AA` | `0x70` | 1 | 1 |  |  |
| `0x1151a` | `sub_1151A` | `0x2c` | 1 | 0 |  |  |
| `0x11546` | `sub_11546` | `0x2a` | 1 | 0 | N |  |
| `0x11570` | `??_GULI@@QAEPAXI@Z_0` | `0x1c` | 1 | 1 | N |  |
| `0x1158c` | `sub_1158C` | `0xf` | 1 | 2 | N |  |
| `0x1159c` | `sub_1159C` | `0x1b` | 1 | 1 | N |  |
| `0x115b8` | `sub_115B8` | `0x47` | 1 | 3 | N |  |
| `0x11600` | `sub_11600` | `0x6` | 0 | 0 | +root |  |
| `0x11606` | `sub_11606` | `0x3f` | 1 | 2 |  |  |
| `0x11646` | `sub_11646` | `0x44` | 1 | 2 |  |  |
| `0x1168a` | `sub_1168A` | `0x3e0` | 2 | 3 |  |  |
| `0x11a6a` | `sub_11A6A` | `0x11d` | 1 | 4 |  |  |
| `0x11b88` | `sub_11B88` | `0x8` | 1 | 1 | N |  |
| `0x11b90` | `sub_11B90` | `0x2f` | 2 | 2 |  |  |
| `0x11bc0` | `sub_11BC0` | `0x13` | 3 | 1 | N |  |
| `0x11bd4` | `sub_11BD4` | `0x56` | 1 | 2 | N |  |
| `0x11c2a` | `sub_11C2A` | `0x100` | 1 | 4 |  |  |
| `0x11d2a` | `sub_11D2A` | `0xc` | 1 | 0 | N |  |
| `0x11d36` | `sub_11D36` | `0x9` | 1 | 0 | N |  |
| `0x11d40` | `sub_11D40` | `0x2b` | 1 | 1 |  |  |
| `0x11d6c` | `sub_11D6C` | `0x18` | 1 | 1 |  |  |
| `0x11d84` | `??_GULI@@QAEPAXI@Z_1` | `0x1c` | 1 | 1 |  |  |
| `0x11da0` | `sub_11DA0` | `0x23` | 1 | 1 |  |  |
| `0x11dc4` | `??_GULI@@QAEPAXI@Z_2` | `0x1c` | 3 | 1 |  |  |
| `0x11de0` | `sub_11DE0` | `0x23c` | 1 | 11 |  |  |
| `0x1201c` | `sub_1201C` | `0xe4` | 1 | 3 |  |  |
| `0x12100` | `sub_12100` | `0xa4` | 0 | 5 | +root |  |
| `0x121a4` | `sub_121A4` | `0x8b` | 0 | 3 | +root |  |
| `0x12230` | `sub_12230` | `0x34` | 7 | 0 | N |  |
| `0x12264` | `sub_12264` | `0xf` | 5 | 0 | N |  |
| `0x12274` | `sub_12274` | `0x13` | 17 | 0 | NR |  |
| `0x12288` | `sub_12288` | `0xf` | 17 | 0 | NR |  |
| `0x12298` | `nullsub_1` | `0x3` | 5 | 0 | N |  |
| `0x1229c` | `sub_1229C` | `0xb6` | 1 | 0 | N |  |
| `0x12352` | `sub_12352` | `0x22` | 1 | 0 |  |  |
| `0x12374` | `sub_12374` | `0x69` | 1 | 1 | N |  |
| `0x123de` | `sub_123DE` | `0x83` | 1 | 0 |  |  |
| `0x12462` | `sub_12462` | `0x24` | 6 | 0 | N |  |
| `0x12486` | `sub_12486` | `0x4c` | 0 | 1 | +root |  |
| `0x124d2` | `sub_124D2` | `0x1a` | 0 | 1 | +root |  |
| `0x124ec` | `sub_124EC` | `0x13` | 0 | 1 | +root |  |
| `0x12500` | `sub_12500` | `0x13` | 0 | 1 | +root |  |
| `0x12514` | `sub_12514` | `0x13` | 0 | 1 | +root |  |
| `0x12528` | `sub_12528` | `0x30` | 3 | 0 | N |  |
| `0x12558` | `sub_12558` | `0x62` | 0 | 1 | N+root |  |
| `0x125ba` | `sub_125BA` | `0x39` | 1 | 1 |  |  |
| `0x125f4` | `sub_125F4` | `0xf` | 0 | 0 | +root |  |
| `0x12604` | `sub_12604` | `0x8` | 0 | 0 | +root |  |
| `0x1260c` | `sub_1260C` | `0x28` | 0 | 1 | +root |  |
| `0x12634` | `??_GULI@@QAEPAXI@Z_3` | `0x1c` | 2 | 1 | N |  |
| `0x12650` | `sub_12650` | `0x3b` | 1 | 0 | N |  |
| `0x1268c` | `sub_1268C` | `0x43` | 1 | 0 | N |  |
| `0x126d0` | `sub_126D0` | `0x62` | 0 | 1 | N+root |  |
| `0x12732` | `sub_12732` | `0x65` | 0 | 2 | +root |  |
| `0x12798` | `sub_12798` | `0x5` | 0 | 0 | +root |  |
| `0x1279e` | `sub_1279E` | `0x10c` | 0 | 3 | R+root | Work item: drains DMUS_KERNEL_EVENTs and queues timestamped events via sub_155C3; returns list to allocator. |
| `0x128aa` | `sub_128AA` | `0x5e` | 0 | 0 | +root |  |
| `0x12908` | `sub_12908` | `0x50` | 11 | 0 |  |  |
| `0x12958` | `sub_12958` | `0x20` | 0 | 1 | +root |  |
| `0x12978` | `sub_12978` | `0xd5` | 1 | 5 |  |  |
| `0x12a66` | `sub_12A66` | `0x10` | 0 | 0 | +root |  |
| `0x12a76` | `sub_12A76` | `0x10` | 0 | 0 | +root |  |
| `0x12a92` | `sub_12A92` | `0x108` | 1 | 3 |  |  |
| `0x12b9a` | `sub_12B9A` | `0xd3` | 1 | 3 |  |  |
| `0x12c6e` | `sub_12C6E` | `0x179` | 1 | 6 |  |  |
| `0x12de8` | `sub_12DE8` | `0x3f` | 1 | 2 |  |  |
| `0x12e28` | `sub_12E28` | `0x74` | 2 | 1 |  |  |
| `0x12e9c` | `sub_12E9C` | `0x27` | 3 | 1 |  |  |
| `0x12ec4` | `sub_12EC4` | `0x31` | 1 | 2 | N | CSynthSinkDMus constructor (0xC8 bytes, vtables off_40974/off_40964, initializes context at +0x58). |
| `0x12ef6` | `sub_12EF6` | `0x20` | 0 | 1 | +root |  |
| `0x12f16` | `sub_12F16` | `0x10b` | 1 | 8 | N | Synth sink init: allocates 0x1D0 core via sub_10DA8, sets 32 voices, spinlock, work item (sub_12A86), mutex. |
| `0x13022` | `sub_13022` | `0xc0` | 1 | 3 |  |  |
| `0x130e2` | `sub_130E2` | `0x48` | 1 | 2 |  |  |
| `0x1312a` | `sub_1312A` | `0x212` | 1 | 8 |  |  |
| `0x1333c` | `sub_1333C` | `0xc9` | 1 | 4 |  |  |
| `0x13406` | `sub_13406` | `0x1b` | 0 | 1 | +root |  |
| `0x13422` | `sub_13422` | `0x1b` | 0 | 1 | +root |  |
| `0x1343e` | `sub_1343E` | `0x1b` | 0 | 1 | +root |  |
| `0x1345a` | `sub_1345A` | `0xb5` | 0 | 2 | +root |  |
| `0x13510` | `sub_13510` | `0x1b` | 0 | 1 | +root |  |
| `0x1352c` | `sub_1352C` | `0x29` | 1 | 1 | E |  |
| `0x13556` | `sub_13556` | `0x3f` | 1 | 2 | E |  |
| `0x13596` | `sub_13596` | `0x15d` | 0 | 8 | N+root | IMiniportDMus::NewStream: allocates 0xC8-byte CSynthSinkDMus and 0x1D0-byte synth core; returns ISynthSinkDMus/IMXF stream. |
| `0x136f4` | `sub_136F4` | `0x38` | 1 | 1 |  |  |
| `0x1372c` | `sub_1372C` | `0x17` | 1 | 0 | N |  |
| `0x13744` | `sub_13744` | `0x5d` | 1 | 2 |  |  |
| `0x137a2` | `sub_137A2` | `0x3f` | 1 | 2 |  |  |
| `0x137e2` | `sub_137E2` | `0x34` | 1 | 2 |  |  |
| `0x13816` | `sub_13816` | `0x20` | 1 | 1 |  |  |
| `0x13836` | `sub_13836` | `0x4a` | 0 | 3 | R+root |  |
| `0x13880` | `sub_13880` | `0x7c` | 0 | 4 | +root |  |
| `0x138fc` | `sub_138FC` | `0x25` | 0 | 1 | +root |  |
| `0x13922` | `sub_13922` | `0x2c` | 0 | 1 | +root |  |
| `0x1394e` | `sub_1394E` | `0x10` | 1 | 1 | N |  |
| `0x1395e` | `sub_1395E` | `0x14` | 1 | 1 | N |  |
| `0x13972` | `sub_13972` | `0x5e` | 1 | 2 | N |  |
| `0x139ea` | `sub_139EA` | `0x12` | 1 | 2 | N |  |
| `0x139fc` | `sub_139FC` | `0x97` | 2 | 3 | N |  |
| `0x13b0a` | `sub_13B0A` | `0x56` | 1 | 1 | N |  |
| `0x13b60` | `_alldiv` | `0x6` | 6 | 0 | N |  |
| `0x13b66` | `_allmul` | `0x6` | 5 | 0 | N |  |
| `0x13b6c` | `_allshr` | `0x6` | 2 | 0 | N |  |
| `0x13b72` | `_allshl` | `0x6` | 2 | 0 | N |  |
| `0x13b78` | `__SEH_prolog` | `0x39` | 1 | 0 |  |  |
| `0x13bb1` | `__SEH_epilog` | `0x11` | 1 | 0 |  |  |
| `0x13bc2` | `_except_handler3` | `0x6` | 0 | 0 | +root |  |
| `0x13bc8` | `PcRegisterSubdevice` | `0x6` | 1 | 0 | E |  |
| `0x13bce` | `PcNewPort` | `0x6` | 1 | 0 | E |  |
| `0x13bd4` | `PcAddAdapterDevice` | `0x6` | 1 | 0 | E |  |
| `0x13bda` | `PcInitializeAdapterDriver` | `0x6` | 1 | 0 | E |  |
| `0x13be7` | `sub_13BE7` | `0x16` | 0 | 0 | +root |  |
| `0x13bfd` | `sub_13BFD` | `0x2b` | 0 | 0 | +root |  |
| `0x13c5e` | `sub_13C5E` | `0x1f` | 2 | 0 | EN |  |
| `0x13c7d` | `sub_13C7D` | `0x1d` | 0 | 0 | +root |  |
| `0x13ca0` | `__ftol` | `0x27` | 3 | 0 |  |  |
| `0x13cd0` | `_pow` | `0x2` | 0 | 1 | +root |  |
| `0x13cd4` | `__CIpow` | `0x1b` | 2 | 1 |  |  |
| `0x13cf8` | `start` | `0x1c5` | 1 | 6 |  |  |
| `0x13ebd` | `_test_whether_TOS_is_int` | `0x28` | 1 | 0 |  |  |
| `0x13f01` | `__fFEXP` | `0x35` | 0 | 1 | +root |  |
| `0x13fc7` | `zerotoxdone` | `0x1` | 0 | 0 | +root |  |
| `0x14012` | `_expbigret` | `0x1` | 0 | 0 | +root |  |
| `0x14031` | `_rtforexpinf` | `0xd` | 0 | 0 | +root |  |
| `0x1403e` | `__ffexpm1` | `0x43` | 1 | 0 |  |  |
| `0x14081` | `_isintTOS` | `0x25` | 0 | 0 | +root |  |
| `0x140a6` | `_isintTOSret` | `0x1` | 0 | 0 | +root |  |
| `0x140a7` | `notanint` | `0x7` | 0 | 0 | +root |  |
| `0x140ae` | `evenint` | `0x7` | 0 | 0 | +root |  |
| `0x140b5` | `_usepowhlp` | `0x1fe` | 0 | 1 | +root |  |
| `0x142c0` | `__startTwoArgErrorHandling` | `0x17` | 2 | 0 |  |  |
| `0x142d7` | `__startOneArgErrorHandling` | `0x3c` | 1 | 1 |  |  |
| `0x14320` | `__twoToTOS` | `0x15` | 1 | 0 |  |  |
| `0x14335` | `__load_CW` | `0x17` | 1 | 0 |  |  |
| `0x14365` | `__fload_withFB` | `0x43` | 2 | 0 |  |  |
| `0x143b9` | `special_exp` | `0x5` | 0 | 0 | +root |  |
| `0x143f5` | `__check_overflow_exit` | `0x14` | 0 | 0 | +root |  |
| `0x14409` | `__check_range_exit` | `0xa3` | 0 | 2 | +root |  |
| `0x144ac` | `sub_144AC` | `0x6a` | 1 | 2 |  |  |
| `0x14516` | `__powhlp` | `0x162` | 2 | 1 |  |  |
| `0x14678` | `__87except` | `0xdd` | 1 | 5 |  |  |
| `0x14755` | `sub_14755` | `0x13` | 1 | 0 |  |  |
| `0x14768` | `__fpclass` | `0x9a` | 1 | 1 |  |  |
| `0x14802` | `sub_14802` | `0x2a` | 1 | 0 |  |  |
| `0x1482c` | `__sptype` | `0x5b` | 1 | 0 |  |  |
| `0x14887` | `sub_14887` | `0xba` | 1 | 1 |  |  |
| `0x14941` | `sub_14941` | `0x55` | 1 | 1 |  |  |
| `0x14996` | `sub_14996` | `0x241` | 1 | 3 |  |  |
| `0x14bd7` | `__handle_exc` | `0x222` | 1 | 2 |  |  |
| `0x14df9` | `sub_14DF9` | `0x26` | 1 | 0 |  |  |
| `0x14e1f` | `sub_14E1F` | `0xd` | 1 | 0 |  |  |
| `0x14e2c` | `sub_14E2C` | `0xe` | 1 | 0 |  |  |
| `0x14e3a` | `__ctrlfp` | `0x24` | 1 | 0 |  |  |
| `0x14e5e` | `sub_14E5E` | `0x59` | 1 | 0 |  |  |
| `0x14eb7` | `sub_14EB7` | `0x28` | 2 | 0 | EINRC |  |
| `0x14edf` | `sub_14EDF` | `0x44` | 1 | 1 | EINRC |  |
| `0x14f23` | `sub_14F23` | `0x14` | 1 | 0 | EINRC |  |
| `0x14f37` | `sub_14F37` | `0x13a` | 3 | 2 | EINRC | Config read/copy helper to/from driver global config block unk_56EEC (36 bytes) by name. |
| `0x15071` | `sub_15071` | `0x322` | 1 | 2 | EC | StartDevice registry setup: create/open sxgsetup, read defaults/values easyset,fs,reverb,chorus,variation,cpuload,poly,taskbar,waveset into unk_56EEC. |
| `0x15393` | `sub_15393` | `0xb4` | 1 | 4 | EINRC | Config write command 35: write named value to sxgsetup key and refresh cached config. |
| `0x15447` | `sub_15447` | `0x22` | 2 | 1 | EINRC |  |
| `0x15469` | `sub_15469` | `0x15` | 2 | 1 | EINRC | Copy current config block unk_56EEC to caller buffer (used by command 37). |
| `0x1547e` | `sub_1547E` | `0x5` | 0 | 0 | +root | Thunk to sub_15B50 (command dispatcher). |
| `0x15483` | `sub_15483` | `0x5` | 1 | 0 | N |  |
| `0x15488` | `sub_15488` | `0xec` | 1 | 7 | IN | One-time init: allocate 1792-byte state buffer, cmd 2 object init, load sxgbin21/41 + wave ROM, send cmd 17/0x50 and cmd 29. |
| `0x15574` | `sub_15574` | `0x4f` | 1 | 2 | N |  |
| `0x155c3` | `sub_155C3` | `0x79` | 1 | 2 | R | Queue timestamped event node (24-byte header + copied event data) into global event list dword_5735C. |
| `0x1563c` | `sub_1563C` | `0xe9` | 1 | 2 | R | Event timing scheduler: consumes timestamped DMUS events and serializes them into MIDI ring. |
| `0x15725` | `sub_15725` | `0x37` | 1 | 1 | EI |  |
| `0x1575c` | `sub_1575C` | `0x51` | 1 | 5 | EI |  |
| `0x157ad` | `sub_157AD` | `0x164` | 1 | 4 | R | ISynthSinkDMus render worker: buffers/time-slices output, calls command 7 (sub_17F57) for PCM rendering, updates timing. |
| `0x15911` | `sub_15911` | `0x3` | 4 | 0 | EINRLC |  |
| `0x15914` | `sub_15914` | `0x25` | 1 | 0 | EINRC |  |
| `0x15939` | `sub_15939` | `0x1a` | 1 | 1 | IN | Selects sxgbin41.tbl if config waveset==1, else sxgbin21.tbl. |
| `0x15953` | `sub_15953` | `0x6` | 1 | 0 | IN |  |
| `0x15959` | `sub_15959` | `0x7d` | 1 | 2 | EINRC |  |
| `0x159d6` | `sub_159D6` | `0xd1` | 1 | 5 | EINRC |  |
| `0x15aa7` | `sub_15AA7` | `0x99` | 1 | 5 | EINRC | Load sxgmasys.tbl, decode/validate 92-byte record, copy feature fields into globals 0x5737C..0x5738C. |
| `0x15b40` | `sub_15B40` | `0x10` | 0 | 0 | +root |  |
| `0x15b50` | `sub_15B50` | `0x83` | 7 | 7 | EINRC | IOCTL command dispatcher: special commands 24,25,34,35,37,38; all others -> sub_15EE8. |
| `0x15bd3` | `sub_15BD3` | `0x8c` | 2 | 1 | EINRC | Apply config blob: effect enables (cmd 14 0x1A..0x1C), CPU load? (cmd 4 arg 5), polyphony (cmd 17 arg 0x30); XG vs XGlite branch. |
| `0x15c5f` | `sub_15C5F` | `0xa7` | 1 | 3 | N | Apply sample rate/quality and effects via commands 33,4 (called from sub_15574). |
| `0x15d06` | `sub_15D06` | `0x19` | 1 | 0 | EINRC |  |
| `0x15d1f` | `sub_15D1F` | `0x31` | 1 | 0 | EINRC |  |
| `0x15d50` | `sub_15D50` | `0x27` | 1 | 1 | EINRC |  |
| `0x15d77` | `sub_15D77` | `0x2b` | 1 | 1 | EINRC | sxgmasys.tbl 92-byte payload XOR decoder (0xAC, or 0xEB when payload[44]&0x10). |
| `0x15da2` | `sub_15DA2` | `0x25` | 1 | 0 | EINRC |  |
| `0x15dc7` | `sub_15DC7` | `0x57` | 1 | 1 | EINRC | Validate decoded sxgmasys.tbl fields (ranges at +44/+68/+76/+84, sub_15DA2 checks). |
| `0x15e1e` | `RtlRaiseException` | `0x6` | 1 | 0 |  |  |
| `0x15e24` | `PcNewRegistryKey` | `0x6` | 2 | 0 | EINRC |  |
| `0x15e2a` | `sub_15E2A` | `0x61` | 1 | 1 | EINRLC | Wave ROM first-stage decrypt/load: allocates engine+0x10028 and decrypts whole encrypted wave table with toggling 0x5D/0xA2 key, ROL4, XOR 0x5C. |
| `0x15e8b` | `sub_15E8B` | `0xc` | 1 | 0 | EINRLC |  |
| `0x15e97` | `sub_15E97` | `0x29` | 1 | 2 | EINRLC | Allocate sample copy and XOR every byte with 0xDC (sub_16733) - second-stage sample decode path. |
| `0x15ec0` | `sub_15EC0` | `0x16` | 1 | 1 |  |  |
| `0x15ed6` | `sub_15ED6` | `0x12` | 1 | 1 |  |  |
| `0x15ee8` | `sub_15EE8` | `0x21f` | 9 | 28 | EINRLC | Command table 0..33; jump table at 0x16107. Handles identification/version/config/render/reset/ROM commands. |
| `0x1618f` | `sub_1618F` | `0x91` | 2 | 1 | EINRLC | CPU feature/quality selector via sub_1876C: sets dword_57238=1 (x87) or 2 (MMX); not anti-debug. |
| `0x16220` | `sub_16220` | `0x6` | 4 | 0 | EINRLC |  |
| `0x16226` | `sub_16226` | `0x96` | 2 | 0 | EINRLC | Installs DSP kernel pointers: mode1 sub_18D6E/sub_18DBA (+sub_20927), mode2 sub_1926A/sub_19366 (+sub_21153). |
| `0x162bc` | `sub_162BC` | `0x3d` | 1 | 0 | EINRLC |  |
| `0x162f9` | `sub_162F9` | `0x32` | 2 | 0 | EINRLC |  |
| `0x1632b` | `sub_1632B` | `0x2ac` | 2 | 0 | EINRLC |  |
| `0x16631` | `sub_16631` | `0xa` | 1 | 1 | EINRLC |  |
| `0x1663b` | `sub_1663B` | `0x9` | 1 | 1 | EINRLC |  |
| `0x16644` | `sub_16644` | `0x35` | 2 | 0 | EINRLC |  |
| `0x16679` | `sub_16679` | `0x48` | 1 | 0 | EINRLC |  |
| `0x166c1` | `sub_166C1` | `0x2d` | 1 | 0 |  |  |
| `0x166ee` | `sub_166EE` | `0x1a` | 1 | 0 | EINRLC |  |
| `0x16708` | `sub_16708` | `0x2b` | 1 | 0 | EINRLC |  |
| `0x16733` | `sub_16733` | `0x6b` | 1 | 0 | EINRLC | In-place XOR decoder: dst[i] = src[i] ^ fill_byte, used with 0xDC for wave sample chunks. |
| `0x1679e` | `sub_1679E` | `0x4a` | 1 | 0 | EINRLC |  |
| `0x167e8` | `sub_167E8` | `0x3c` | 2 | 0 | EINRLC |  |
| `0x16824` | `sub_16824` | `0x34` | 1 | 0 | EINRLC |  |
| `0x16858` | `sub_16858` | `0x10a` | 4 | 0 | EINRLC |  |
| `0x16962` | `sub_16962` | `0x60` | 3 | 2 | EINRLC |  |
| `0x169c2` | `sub_169C2` | `0x5e` | 1 | 1 | EINRLC |  |
| `0x16a20` | `sub_16A20` | `0x3c` | 3 | 1 | EINRLC |  |
| `0x16a5c` | `sub_16A5C` | `0x46` | 3 | 1 | EINRLC |  |
| `0x16aa2` | `sub_16AA2` | `0x63` | 1 | 1 |  |  |
| `0x16b05` | `sub_16B05` | `0x110` | 1 | 3 | EINRLC | Voice start: uses voice+320/324/328 and scale=(flag&0x200?2:1) to set start/anchor/end fields (+32/+36/+44/+48). |
| `0x16c15` | `sub_16C15` | `0xc9` | 1 | 0 | EINRLC |  |
| `0x16cde` | `sub_16CDE` | `0x82` | 1 | 1 | EINRLC |  |
| `0x16d60` | `sub_16D60` | `0x84` | 3 | 3 | EINRLC |  |
| `0x16de4` | `sub_16DE4` | `0x538` | 1 | 7 | EINRLC | Command-12 per-voice/engine parameter setter (bulk mode 0x80000000 and single-param bitfield decode). |
| `0x1731c` | `sub_1731C` | `0x84` | 1 | 1 | EINRLC |  |
| `0x173a0` | `sub_173A0` | `0x5` | 1 | 0 | EINRLC |  |
| `0x173a5` | `sub_173A5` | `0xe` | 1 | 0 | EINRLC |  |
| `0x173b3` | `sub_173B3` | `0x312` | 11 | 3 | EINRLC | Performance trace/stat accumulator for render phases (used by sub_17715 getters). |
| `0x17715` | `sub_17715` | `0x5b` | 2 | 0 | EINRLC | Get performance/statistic accumulator by index (0..9). |
| `0x17798` | `sub_17798` | `0x5b` | 1 | 0 | EINRLC |  |
| `0x1781b` | `sub_1781B` | `0x5b` | 1 | 0 | EINRLC |  |
| `0x1789e` | `sub_1789E` | `0x5b` | 2 | 1 | EINRLC |  |
| `0x178f9` | `sub_178F9` | `0x27` | 2 | 0 | EINRLC |  |
| `0x17920` | `sub_17920` | `0x27` | 1 | 0 | EINRLC |  |
| `0x17947` | `sub_17947` | `0x27` | 1 | 0 | EINRLC |  |
| `0x1796e` | `sub_1796E` | `0x19` | 1 | 0 | EINRLC |  |
| `0x17987` | `sub_17987` | `0x11` | 1 | 0 | EINRLC |  |
| `0x17998` | `sub_17998` | `0x24` | 1 | 0 | EINRLC |  |
| `0x179bc` | `sub_179BC` | `0x30` | 1 | 0 | EINRLC |  |
| `0x179ec` | `sub_179EC` | `0x11` | 1 | 0 | EINRLC |  |
| `0x179fd` | `sub_179FD` | `0x17` | 1 | 0 | EINRLC |  |
| `0x17a14` | `sub_17A14` | `0x196` | 1 | 6 | EINRLC |  |
| `0x17baa` | `sub_17BAA` | `0x2f` | 1 | 0 | EINRLC |  |
| `0x17bd9` | `sub_17BD9` | `0x15` | 3 | 0 | EINRLC |  |
| `0x17bee` | `sub_17BEE` | `0x169` | 1 | 8 | EINRLC | Render helper: voice balance/stealing, swaps 32KB float staging buffers at engine+32/engine+32800, copies active mask to unk_6D110. |
| `0x17d57` | `sub_17D57` | `0x44` | 1 | 2 | EINRLC | Render helper: calls selected mix kernel dword_6E100 (sub_18D6E mode1 / sub_1926A mode2) and timings. |
| `0x17d9b` | `sub_17D9B` | `0x77` | 1 | 2 | EINRLC | Render helper: calls optional per-voice kernel dword_6E0FC (sub_20927/sub_21153 or nullsub_2) for 16 blocks. |
| `0x17e12` | `sub_17E12` | `0x67` | 1 | 2 | EINRLC | Render helper: calls selected output conversion kernel dword_6E104 (sub_18DBA mode1 / sub_19366 mode2). |
| `0x17e79` | `sub_17E79` | `0xde` | 2 | 7 | EINRLC | Render dispatcher (core): processes event/timing state and mixes in output buffer; returns status/counters. |
| `0x17f57` | `sub_17F57` | `0x2d` | 1 | 1 | EINRLC |  |
| `0x17f84` | `sub_17F84` | `0x8` | 1 | 0 | EINRLC |  |
| `0x17f8c` | `sub_17F8C` | `0x6` | 1 | 0 | EINRLC |  |
| `0x17f92` | `sub_17F92` | `0x22` | 1 | 0 | EINRLC |  |
| `0x17fb4` | `sub_17FB4` | `0x29` | 1 | 2 | EINRLC |  |
| `0x17fdd` | `sub_17FDD` | `0x33` | 2 | 0 | EINRLC |  |
| `0x18010` | `sub_18010` | `0x139` | 3 | 7 | EINRLC | Configure engine sample rate/ratio: sets tables/ratios, calls sub_17FDD, stores phase increments for 11025/22050/33075/44100; calls sub_208AF. |
| `0x18149` | `sub_18149` | `0x3f` | 2 | 1 | EINRLC |  |
| `0x18188` | `sub_18188` | `0xe2` | 1 | 10 | EINRLC | Engine state constructor: allocates large synth state (via sub_17F92), initializes 512 voice pointers (364 bytes each) and 512 secondary objects, 32 polyphony, 22050 Hz, calls setup helpers. |
| `0x1826a` | `sub_1826A` | `0x21e` | 1 | 16 | EINRLC |  |
| `0x18488` | `sub_18488` | `0x35` | 3 | 3 | EINRLC | Set output sample rate/resampler via sub_17FDD + sub_18010. |
| `0x184bd` | `sub_184BD` | `0x46` | 1 | 1 | EINRLC |  |
| `0x18503` | `sub_18503` | `0x4a` | 1 | 1 | EINRLC | Configure output sample rate (accepts 11025/22050/44100, computes resampler ratios). |
| `0x1854d` | `sub_1854D` | `0x7c` | 1 | 1 | EINRLC |  |
| `0x185c9` | `sub_185C9` | `0x134` | 1 | 0 | EINRLC |  |
| `0x186fd` | `sub_186FD` | `0x6f` | 1 | 0 | EINRLC |  |
| `0x1876c` | `sub_1876C` | `0x192` | 1 | 2 | EINRLC |  |
| `0x188fe` | `sub_188FE` | `0x3f` | 0 | 3 | +root |  |
| `0x1893d` | `sub_1893D` | `0x3f` | 0 | 3 | +root |  |
| `0x1897c` | `sub_1897C` | `0x19` | 1 | 0 | EINRLC |  |
| `0x18995` | `sub_18995` | `0x132` | 0 | 2 | +root | Float 4/3-style interpolation kernel used for 33.075->44.1 kHz rate path. |
| `0x18ac7` | `sub_18AC7` | `0x93` | 0 | 2 | +root | Float 2x interpolation kernel (average/current pattern). |
| `0x18b5a` | `sub_18B5A` | `0x123` | 1 | 2 |  | Float 4x interpolation kernel (3/4, 1/2, 1/4 pattern). |
| `0x18c7d` | `sub_18C7D` | `0xc2` | 1 | 1 |  | Final float stereo to signed 16-bit PCM conversion with master scale /1024 and clipping. |
| `0x18d3f` | `sub_18D3F` | `0x2f` | 2 | 1 |  | Resampling dispatch by ratio code: 1->sub_18B5A (4x), 2->sub_18AC7 (2x), 3->sub_18995 (4/3), 4/direct. |
| `0x18d6e` | `sub_18D6E` | `0x4c` | 0 | 2 | +root | Mode-1 float mix kernel: loops 4 staging buffers, calls rate-dependent sub_18D3F the block copy sub_166C1. |
| `0x18dba` | `sub_18DBA` | `0x3c` | 0 | 2 | +root | Mode-1 float->int16 output kernel: resamples if needed (sub_18D3F), then sub_18C7D does clipping/scaling. |
| `0x18e13` | `sub_18E13` | `0x1a` | 1 | 0 |  |  |
| `0x18e2d` | `sub_18E2D` | `0x13a` | 2 | 3 | EINRLC |  |
| `0x18f67` | `sub_18F67` | `0xeb` | 2 | 2 |  |  |
| `0x19052` | `sub_19052` | `0x52` | 1 | 1 |  |  |
| `0x190a4` | `sub_190A4` | `0xa0` | 1 | 1 |  |  |
| `0x19144` | `sub_19144` | `0x4a` | 0 | 4 | +root |  |
| `0x1918e` | `sub_1918E` | `0x4a` | 0 | 4 | +root |  |
| `0x19206` | `sub_19206` | `0x64` | 2 | 4 |  |  |
| `0x1926a` | `sub_1926A` | `0xfc` | 0 | 3 | +root | Mode-2 MMX mix kernel (sub_19052/sub_19206); pointer installed when CPU supports MMX path. |
| `0x19366` | `sub_19366` | `0x3c` | 0 | 2 | +root | Mode-2 MMX output conversion kernel -> sub_190A4. |
| `0x193a4` | `sub_193A4` | `0x264` | 2 | 29 | EINRLC |  |
| `0x1966d` | `sub_1966D` | `0xb6` | 4 | 2 | EINRLC |  |
| `0x19723` | `sub_19723` | `0x316` | 1 | 9 | EINRLC |  |
| `0x19a39` | `sub_19A39` | `0x888` | 1 | 9 | EINRLC |  |
| `0x1a2fd` | `sub_1A2FD` | `0x29d` | 1 | 8 | EINRLC |  |
| `0x1a59a` | `sub_1A59A` | `0x267` | 1 | 9 | EINRLC |  |
| `0x1a801` | `sub_1A801` | `0x343` | 1 | 8 | EINRLC |  |
| `0x1ab44` | `sub_1AB44` | `0x311` | 1 | 9 | EINRLC |  |
| `0x1ae55` | `sub_1AE55` | `0x26c` | 1 | 7 | EINRLC |  |
| `0x1b0f9` | `sub_1B0F9` | `0x29b` | 1 | 5 | EINRLC |  |
| `0x1b394` | `sub_1B394` | `0x292` | 1 | 7 | EINRLC |  |
| `0x1b666` | `sub_1B666` | `0x33a` | 1 | 6 | EINRLC |  |
| `0x1b9a0` | `sub_1B9A0` | `0x1d3` | 1 | 4 | EINRLC |  |
| `0x1bb73` | `sub_1BB73` | `0xb0` | 1 | 1 | EINRLC |  |
| `0x1bc23` | `sub_1BC23` | `0x47` | 3 | 1 | EINRLC |  |
| `0x1bc6a` | `sub_1BC6A` | `0x145` | 2 | 1 | EINRLC |  |
| `0x1bdaf` | `sub_1BDAF` | `0x99` | 2 | 1 | EINRLC |  |
| `0x1be48` | `sub_1BE48` | `0x2bc` | 1 | 8 | EINRLC |  |
| `0x1c104` | `sub_1C104` | `0x26e` | 1 | 7 | EINRLC |  |
| `0x1c372` | `sub_1C372` | `0x285` | 1 | 9 | EINRLC |  |
| `0x1c5f7` | `sub_1C5F7` | `0x2c6` | 1 | 8 | EINRLC |  |
| `0x1c8bd` | `sub_1C8BD` | `0x38d` | 1 | 4 | EINRLC |  |
| `0x1cc4a` | `sub_1CC4A` | `0x2f3` | 1 | 5 | EINRLC |  |
| `0x1cf3d` | `sub_1CF3D` | `0x151` | 1 | 1 | EINRLC |  |
| `0x1d08e` | `sub_1D08E` | `0x20` | 1 | 0 | EINRLC |  |
| `0x1d0ae` | `sub_1D0AE` | `0x115` | 1 | 3 | EINRLC |  |
| `0x1d1c3` | `sub_1D1C3` | `0xc5` | 2 | 3 | EINRLC |  |
| `0x1d288` | `sub_1D288` | `0x2db` | 1 | 6 | EINRLC |  |
| `0x1d597` | `sub_1D597` | `0xf2` | 2 | 3 | EINRLC |  |
| `0x1d689` | `sub_1D689` | `0x1d6` | 1 | 5 | EINRLC |  |
| `0x1d85f` | `sub_1D85F` | `0x22c` | 1 | 5 | EINRLC |  |
| `0x1da8b` | `sub_1DA8B` | `0x366` | 1 | 8 | EINRLC |  |
| `0x1ddf1` | `sub_1DDF1` | `0x236` | 1 | 5 | EINRLC |  |
| `0x1e027` | `sub_1E027` | `0x55` | 1 | 1 | EINRLC |  |
| `0x1e07c` | `sub_1E07C` | `0x181` | 1 | 6 | EINRLC |  |
| `0x1e1fd` | `sub_1E1FD` | `0x434` | 1 | 4 | EINRLC |  |
| `0x1e631` | `sub_1E631` | `0xc9` | 1 | 0 | EINRLC |  |
| `0x1e6fa` | `sub_1E6FA` | `0x201` | 1 | 0 | EINRLC |  |
| `0x1e980` | `sub_1E980` | `0x1ec` | 1 | 0 | EINRLC |  |
| `0x1eb6c` | `sub_1EB6C` | `0x6e` | 2 | 0 | EINRLC |  |
| `0x1ebda` | `sub_1EBDA` | `0xcc` | 1 | 0 | EINRLC |  |
| `0x1eca6` | `sub_1ECA6` | `0x18e` | 3 | 2 | EINRLC |  |
| `0x1ee34` | `sub_1EE34` | `0x14` | 11 | 0 | EINRLC |  |
| `0x1ee48` | `sub_1EE48` | `0x14` | 2 | 0 | EINRLC |  |
| `0x1ee5c` | `sub_1EE5C` | `0x58` | 15 | 0 | EINRLC |  |
| `0x1eeb4` | `sub_1EEB4` | `0x58` | 4 | 0 | EINRLC |  |
| `0x1ef0c` | `sub_1EF0C` | `0x1c` | 2 | 0 | EINRLC |  |
| `0x1ef28` | `sub_1EF28` | `0x27` | 8 | 0 | EINRLC |  |
| `0x1ef4f` | `sub_1EF4F` | `0x115` | 2 | 1 | EINRLC |  |
| `0x1f064` | `sub_1F064` | `0x95` | 1 | 1 | EINRLC |  |
| `0x1f0f9` | `sub_1F0F9` | `0x14a` | 5 | 1 | EINRLC |  |
| `0x1f243` | `sub_1F243` | `0x3c` | 36 | 1 | EINRLC |  |
| `0x1f27f` | `sub_1F27F` | `0x3c` | 17 | 1 | EINRLC |  |
| `0x1f2bb` | `sub_1F2BB` | `0xa8` | 2 | 1 | EINRLC |  |
| `0x1f363` | `sub_1F363` | `0x63` | 3 | 3 | EINRLC |  |
| `0x1f3c6` | `sub_1F3C6` | `0xcf4` | 27 | 3 | EINRLC |  |
| `0x20102` | `sub_20102` | `0x162` | 4 | 3 | EINRLC |  |
| `0x20264` | `sub_20264` | `0x27` | 11 | 1 | EINRLC |  |
| `0x2028b` | `sub_2028B` | `0x34` | 5 | 1 | EINRLC |  |
| `0x202bf` | `sub_202BF` | `0x28` | 8 | 1 | EINRLC |  |
| `0x202e7` | `sub_202E7` | `0x43` | 1 | 1 | EINRLC |  |
| `0x2032a` | `sub_2032A` | `0x65` | 1 | 2 | EINRLC |  |
| `0x2038f` | `sub_2038F` | `0x5` | 2 | 0 | EINRLC |  |
| `0x20394` | `sub_20394` | `0x83` | 1 | 0 | EINRLC |  |
| `0x20417` | `sub_20417` | `0x7d` | 1 | 2 | EINRLC |  |
| `0x20494` | `sub_20494` | `0xaa` | 2 | 3 | EINRLC |  |
| `0x2053e` | `sub_2053E` | `0x49` | 3 | 1 | EINRLC |  |
| `0x20587` | `sub_20587` | `0x115` | 2 | 1 | EINRLC |  |
| `0x2069c` | `sub_2069C` | `0xcf` | 1 | 9 | EINRLC |  |
| `0x2076b` | `sub_2076B` | `0x9c` | 1 | 6 | EINRLC |  |
| `0x20857` | `sub_20857` | `0x58` | 1 | 2 | EINRLC |  |
| `0x208af` | `sub_208AF` | `0x78` | 3 | 7 | EINRLC |  |
| `0x20927` | `sub_20927` | `0x4e` | 0 | 8 | +root |  |
| `0x20975` | `sub_20975` | `0x37e` | 1 | 0 | EINRLC |  |
| `0x20cf3` | `sub_20CF3` | `0x28` | 1 | 0 | EINRLC |  |
| `0x20d1b` | `sub_20D1B` | `0x6d` | 1 | 0 | EINRLC |  |
| `0x20d88` | `sub_20D88` | `0x32d` | 1 | 1 | EINRLC |  |
| `0x21106` | `sub_21106` | `0x4d` | 1 | 2 | EINRLC |  |
| `0x21153` | `sub_21153` | `0x51` | 0 | 8 | +root |  |
| `0x211a4` | `sub_211A4` | `0x55` | 1 | 0 | EINRLC |  |
| `0x211f9` | `sub_211F9` | `0x28` | 1 | 1 | EINRLC |  |
| `0x21221` | `sub_21221` | `0x58` | 1 | 0 | EINRLC |  |
| `0x21279` | `sub_21279` | `0x2ce` | 1 | 0 | EINRLC |  |
| `0x21655` | `sub_21655` | `0x9f` | 1 | 3 | EINRLC |  |
| `0x216f4` | `sub_216F4` | `0x3fe` | 0 | 0 | +root |  |
| `0x21af4` | `sub_21AF4` | `0x357` | 0 | 0 | +root |  |
| `0x21e4c` | `sub_21E4C` | `0x2ac` | 0 | 0 | +root |  |
| `0x220f8` | `sub_220F8` | `0x162` | 0 | 0 | +root |  |
| `0x2225c` | `sub_2225C` | `0x2bb` | 0 | 0 | +root |  |
| `0x22518` | `sub_22518` | `0x47c` | 0 | 0 | +root |  |
| `0x22994` | `sub_22994` | `0x4ea` | 0 | 0 | +root |  |
| `0x22e80` | `sub_22E80` | `0x486` | 0 | 0 | +root |  |
| `0x23308` | `sub_23308` | `0x373` | 0 | 0 | +root |  |
| `0x2367c` | `sub_2367C` | `0x2c8` | 0 | 0 | +root |  |
| `0x23944` | `sub_23944` | `0xa0` | 0 | 0 | +root |  |
| `0x239e4` | `sub_239E4` | `0x33` | 3 | 0 |  |  |
| `0x23a17` | `sub_23A17` | `0x7d` | 3 | 0 |  |  |
| `0x23a94` | `sub_23A94` | `0x34` | 0 | 3 | +root |  |
| `0x23ac8` | `sub_23AC8` | `0x34` | 0 | 3 | +root |  |
| `0x23afc` | `sub_23AFC` | `0x34` | 0 | 3 | +root |  |
| `0x23b30` | `sub_23B30` | `0x460` | 2 | 1 |  |  |
| `0x23f90` | `sub_23F90` | `0x16` | 0 | 1 | +root |  |
| `0x23fa6` | `sub_23FA6` | `0x470` | 2 | 0 |  |  |
| `0x24416` | `sub_24416` | `0x16` | 0 | 1 | +root |  |
| `0x2442c` | `sub_2442C` | `0x36c` | 0 | 0 | +root |  |
| `0x24798` | `sub_24798` | `0x202` | 0 | 0 | +root |  |
| `0x2499c` | `sub_2499C` | `0x447` | 0 | 0 | +root |  |
| `0x24de3` | `sub_24DE3` | `0x2d2` | 2 | 1 |  |  |
| `0x250b5` | `sub_250B5` | `0x16` | 0 | 1 | +root |  |
| `0x250cc` | `sub_250CC` | `0x11` | 2 | 0 |  |  |
| `0x250dd` | `nullsub_2` | `0x3` | 3 | 0 |  |  |
| `0x250e0` | `sub_250E0` | `0x115` | 1 | 1 |  |  |
| `0x251f5` | `sub_251F5` | `0x17f` | 1 | 1 |  |  |
| `0x25374` | `sub_25374` | `0x1f1` | 1 | 1 |  |  |
| `0x25565` | `sub_25565` | `0x5c` | 1 | 0 |  |  |
| `0x255c1` | `sub_255C1` | `0x5c` | 1 | 0 |  |  |
| `0x2561d` | `sub_2561D` | `0x5c` | 1 | 0 |  |  |
| `0x25679` | `sub_25679` | `0x4f` | 1 | 0 |  |  |
| `0x256c8` | `sub_256C8` | `0x30` | 1 | 0 | EINRLC |  |
| `0x256f8` | `sub_256F8` | `0x96` | 3 | 1 | EINRLC |  |
| `0x2578e` | `sub_2578E` | `0xb6` | 1 | 1 | EINRLC |  |
| `0x25844` | `sub_25844` | `0xb4` | 1 | 1 | EINRLC |  |
| `0x258f8` | `sub_258F8` | `0xb4` | 1 | 1 | EINRLC |  |
| `0x259ac` | `sub_259AC` | `0x63` | 1 | 3 | EINRLC |  |
| `0x25a0f` | `sub_25A0F` | `0x15d` | 1 | 0 | EINRLC |  |
| `0x25bcc` | `sub_25BCC` | `0x4f6` | 1 | 0 | EINRLC |  |
| `0x26136` | `sub_26136` | `0x2c0` | 1 | 0 | EINRLC |  |
| `0x263f6` | `sub_263F6` | `0x2c8` | 1 | 0 | EINRLC |  |
| `0x2677a` | `sub_2677A` | `0x46a` | 1 | 0 | EINRLC |  |
| `0x26cd8` | `sub_26CD8` | `0x457` | 1 | 0 | EINRLC |  |
| `0x27253` | `sub_27253` | `0x6ed` | 1 | 0 | EINRLC |  |
| `0x27a80` | `sub_27A80` | `0xd4` | 1 | 7 | EINRLC |  |
| `0x27b54` | `sub_27B54` | `0x6a` | 1 | 3 | INL | Load wave ROM named at metadata+0x10 and send it through command 30. |
| `0x27bbe` | `sub_27BBE` | `0x39` | 2 | 1 | EINL |  |
| `0x27bf7` | `sub_27BF7` | `0xbf` | 1 | 5 | INL | Load metadata table sxgbin21/41, load referenced wave ROM, send metadata to command 17/0x14. |
| `0x27cb6` | `sub_27CB6` | `0x2a` | 2 | 0 | EINRLC |  |
| `0x27ce0` | `sub_27CE0` | `0x11` | 2 | 0 | EINRLC |  |
| `0x27cf1` | `sub_27CF1` | `0x21` | 4 | 2 | EINRLC |  |
| `0x27d12` | `sub_27D12` | `0x17c` | 4 | 4 | EINRLC | Performance counter/CPU-load state (KeQueryPerformanceCounter); used for engine timing. |
| `0x27e8e` | `sub_27E8E` | `0x2a` | 1 | 2 | EINRLC |  |
| `0x27eb8` | `sub_27EB8` | `0x3c` | 1 | 1 | EINRLC |  |
| `0x27ef4` | `sub_27EF4` | `0x23` | 11 | 0 | EINRLC |  |
| `0x27f17` | `sub_27F17` | `0x10` | 11 | 0 | EINRLC |  |
| `0x27f27` | `sub_27F27` | `0x21` | 3 | 0 | EINRLC |  |
| `0x27f48` | `sub_27F48` | `0x2e` | 1 | 0 | R |  |
| `0x27f76` | `sub_27F76` | `0x37` | 18 | 0 | EINRLC |  |
| `0x27fad` | `sub_27FAD` | `0x2f` | 10 | 0 | EINRLC |  |
| `0x27fdc` | `sub_27FDC` | `0x13` | 12 | 0 | EINRLC |  |
| `0x27fef` | `sub_27FEF` | `0x25` | 5 | 0 | EINRLC |  |
| `0x28014` | `sub_28014` | `0x7f` | 2 | 1 | EINRLC |  |
| `0x28093` | `sub_28093` | `0x12c` | 4 | 1 | EINRLC |  |
| `0x281bf` | `sub_281BF` | `0xaf` | 1 | 1 | EINRC |  |
| `0x2826e` | `sub_2826E` | `0x41` | 2 | 0 | EINRC |  |
| `0x282af` | `sub_282AF` | `0x41` | 1 | 0 | EINRC |  |
| `0x282f0` | `memmove` | `0x6` | 1 | 0 | EINRLC |  |
| `0x282f6` | `sub_282F6` | `0x2a` | 3 | 2 | EINRLC |  |
| `0x28320` | `sub_28320` | `0x2a` | 2 | 2 | EINRLC |  |
| `0x2834a` | `nullsub_3` | `0x1` | 1 | 0 | EINRLC |  |
| `0x2834b` | `sub_2834B` | `0x1b` | 4 | 3 | EINRLC |  |
| `0x28366` | `sub_28366` | `0xa6` | 1 | 0 | EINRLC |  |
| `0x28484` | `sub_28484` | `0xa8c` | 1 | 0 |  |  |
| `0x28f14` | `sub_28F14` | `0xa95` | 1 | 0 |  |  |
| `0x299b0` | `sub_299B0` | `0x672` | 1 | 0 |  |  |
| `0x2a022` | `sub_2A022` | `0x72b` | 1 | 0 | EINRLC |  |
| `0x2a750` | `sub_2A750` | `0x155` | 1 | 0 |  |  |
| `0x2a8a5` | `sub_2A8A5` | `0xbc` | 1 | 0 |  |  |
| `0x2a961` | `sub_2A961` | `0x12f` | 1 | 0 |  |  |
| `0x2aa94` | `sub_2AA94` | `0x66e` | 1 | 0 |  |  |
| `0x2b104` | `sub_2B104` | `0x71d` | 0 | 0 | +root |  |
| `0x2b824` | `sub_2B824` | `0x473` | 0 | 0 | +root |  |
| `0x2bc98` | `sub_2BC98` | `0x3d7` | 0 | 0 | +root |  |
| `0x2c070` | `sub_2C070` | `0x26f` | 0 | 0 | +root |  |
| `0x2c2e0` | `sub_2C2E0` | `0x51b` | 0 | 0 | +root |  |
| `0x2c7fc` | `sub_2C7FC` | `0x744` | 0 | 0 | +root |  |
| `0x2cf40` | `sub_2CF40` | `0x744` | 0 | 0 | +root |  |
| `0x2d684` | `sub_2D684` | `0x74d` | 0 | 0 | +root |  |
| `0x2ddd4` | `sub_2DDD4` | `0x48c` | 0 | 0 | +root |  |
| `0x2e260` | `sub_2E260` | `0x3f0` | 0 | 0 | +root |  |
| `0x2e650` | `sub_2E650` | `0xdb` | 0 | 0 | +root |  |
| `0x2e72c` | `sub_2E72C` | `0x2ef` | 0 | 0 | +root |  |
| `0x2ea1c` | `sub_2EA1C` | `0x201` | 0 | 0 | +root |  |
| `0x2ec20` | `sub_2EC20` | `0x790` | 0 | 0 | +root |  |
| `0x2f3b0` | `nullsub_4` | `0x1` | 3 | 0 |  |  |
| `0x2f3b1` | `sub_2F3B1` | `0x5c` | 1 | 0 |  |  |
| `0x2f40d` | `sub_2F40D` | `0x5c` | 1 | 0 |  |  |
| `0x2f469` | `sub_2F469` | `0x5c` | 1 | 0 |  |  |
| `0x2f4c5` | `sub_2F4C5` | `0x5c` | 1 | 0 |  |  |
| `0x2f521` | `sub_2F521` | `0xe9` | 1 | 1 |  |  |
| `0x2f60a` | `sub_2F60A` | `0x180` | 1 | 1 |  |  |
| `0x2f78a` | `sub_2F78A` | `0x1df` | 1 | 1 |  |  |
| `0x2f96c` | `sub_2F96C` | `0x3f` | 1 | 1 | EINRLC |  |
| `0x2f9ab` | `sub_2F9AB` | `0x3b` | 2 | 1 | EINRLC |  |
| `0x2f9e6` | `sub_2F9E6` | `0x6e` | 1 | 0 | EINRLC |  |
| `0x2fa54` | `sub_2FA54` | `0x46` | 2 | 0 | EINRLC |  |
| `0x2fa9a` | `sub_2FA9A` | `0x1c` | 0 | 0 | +root |  |
| `0x2fab6` | `sub_2FAB6` | `0x35` | 1 | 0 |  |  |
| `0x2faeb` | `sub_2FAEB` | `0x3e` | 1 | 0 |  |  |
| `0x2fb29` | `sub_2FB29` | `0x5` | 4 | 0 |  |  |
| `0x2fb2e` | `sub_2FB2E` | `0x5` | 1 | 0 |  |  |
| `0x2fb33` | `sub_2FB33` | `0x6` | 1 | 0 |  |  |
| `0x2fb39` | `nullsub_5` | `0x3` | 5 | 0 |  |  |
| `0x2fb3c` | `nullsub_6` | `0x3` | 6 | 0 | EINRLC |  |
| `0x2fb3f` | `sub_2FB3F` | `0xb` | 1 | 0 | EINRLC |  |
| `0x2fb4a` | `sub_2FB4A` | `0xd` | 1 | 1 | EINRLC |  |
| `0x2fb57` | `sub_2FB57` | `0x20` | 1 | 0 | EINRLC |  |
| `0x2fb77` | `sub_2FB77` | `0x2a` | 1 | 3 | EINRLC |  |
| `0x2fba1` | `sub_2FBA1` | `0x5` | 1 | 0 | EINRLC |  |
| `0x2fba6` | `sub_2FBA6` | `0x5` | 1 | 0 | EINRLC |  |
| `0x2fbab` | `sub_2FBAB` | `0xa` | 3 | 0 | EINRLC |  |
| `0x2fbb5` | `sub_2FBB5` | `0x15` | 1 | 0 | EINRLC |  |
| `0x2fbca` | `sub_2FBCA` | `0x16` | 2 | 0 | EINRLC |  |
| `0x2fbe0` | `sub_2FBE0` | `0xf` | 1 | 0 | EINRLC |  |
| `0x2fbef` | `sub_2FBEF` | `0xf` | 1 | 0 | EINRLC |  |
| `0x2fbfe` | `sub_2FBFE` | `0xe` | 1 | 0 | EINRLC |  |
| `0x2fc0c` | `sub_2FC0C` | `0xe` | 1 | 0 | EINRLC |  |
| `0x2fc1a` | `sub_2FC1A` | `0xf` | 1 | 0 | EINRLC |  |
| `0x2fc29` | `sub_2FC29` | `0xf` | 1 | 0 | EINRLC |  |
| `0x2fc38` | `sub_2FC38` | `0xe` | 3 | 0 | EINRLC |  |
| `0x2fc46` | `sub_2FC46` | `0x48` | 2 | 0 | EINRLC |  |
| `0x2fc8e` | `sub_2FC8E` | `0x18` | 39 | 0 | EINRLC |  |
| `0x2fca6` | `sub_2FCA6` | `0x27` | 1 | 0 | EINRLC |  |
| `0x2fccd` | `sub_2FCCD` | `0x16` | 1 | 1 | EINRLC |  |
| `0x2fce3` | `sub_2FCE3` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fcfa` | `sub_2FCFA` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fd11` | `sub_2FD11` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fd28` | `sub_2FD28` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fd3f` | `sub_2FD3F` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fd56` | `sub_2FD56` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fd6d` | `sub_2FD6D` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fd84` | `sub_2FD84` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fd9b` | `sub_2FD9B` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fdb2` | `sub_2FDB2` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fdc9` | `sub_2FDC9` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fde0` | `sub_2FDE0` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fdf7` | `sub_2FDF7` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fe0e` | `sub_2FE0E` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fe25` | `sub_2FE25` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fe3c` | `sub_2FE3C` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fe53` | `sub_2FE53` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fe6a` | `sub_2FE6A` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fe81` | `sub_2FE81` | `0x17` | 1 | 1 | EINRLC |  |
| `0x2fe98` | `sub_2FE98` | `0x29` | 30 | 0 | EINRLC |  |
| `0x2fec1` | `sub_2FEC1` | `0x1c` | 2 | 1 | EINRLC |  |
| `0x2fedd` | `sub_2FEDD` | `0x1d` | 2 | 1 | EINRLC |  |
| `0x2fefa` | `sub_2FEFA` | `0x1d` | 1 | 1 | EINRLC |  |
| `0x2ff17` | `sub_2FF17` | `0x30` | 1 | 1 | EINRLC |  |
| `0x2ff47` | `sub_2FF47` | `0x1e` | 1 | 2 | EINRLC |  |
| `0x2ff65` | `sub_2FF65` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x2ff84` | `sub_2FF84` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x2ffa3` | `sub_2FFA3` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x2ffc2` | `sub_2FFC2` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x2ffe1` | `sub_2FFE1` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x30000` | `sub_30000` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x3001f` | `sub_3001F` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x3003e` | `sub_3003E` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x3005d` | `sub_3005D` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x3007c` | `sub_3007C` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x3009b` | `sub_3009B` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x300ba` | `sub_300BA` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x300d9` | `sub_300D9` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x300f8` | `sub_300F8` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x30117` | `sub_30117` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x30136` | `sub_30136` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x30155` | `sub_30155` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x30174` | `sub_30174` | `0x1f` | 1 | 2 | EINRLC |  |
| `0x30193` | `sub_30193` | `0x1b` | 3 | 1 | EINRLC |  |
| `0x301ae` | `sub_301AE` | `0x1d` | 2 | 1 | EINRLC |  |
| `0x301cb` | `sub_301CB` | `0x1d` | 2 | 1 | EINRLC |  |
| `0x301e8` | `sub_301E8` | `0x1b` | 1 | 1 | EINRLC |  |
| `0x30203` | `sub_30203` | `0x1b` | 1 | 1 | EINRLC |  |
| `0x3021e` | `sub_3021E` | `0x17` | 1 | 1 | EINRLC |  |
| `0x30235` | `sub_30235` | `0x17` | 1 | 1 | EINRLC |  |
| `0x3024c` | `sub_3024C` | `0x3e` | 1 | 2 | EINRLC |  |
| `0x3028a` | `sub_3028A` | `0x50` | 1 | 2 | EINRLC |  |
| `0x302da` | `sub_302DA` | `0x18` | 3 | 0 | EINRLC |  |
| `0x302f2` | `sub_302F2` | `0x15` | 3 | 0 | EINRLC |  |
| `0x30307` | `sub_30307` | `0x2f` | 2 | 0 | EINRLC |  |
| `0x30336` | `sub_30336` | `0x3e` | 3 | 2 | EINRLC |  |
| `0x30374` | `sub_30374` | `0x47` | 1 | 3 | EINRLC | Push short MIDI event (framing 1 + 3 bytes) into internal ring byte_E8CB0. |
| `0x303bb` | `sub_303BB` | `0x57` | 1 | 3 | EINRLC | Push long MIDI event (framing 2 + length + bytes) into internal ring byte_E8CB0. |
| `0x30412` | `sub_30412` | `0x79` | 1 | 2 | EINRLC | Short MIDI message parser: reads 3 bytes; 0xF5 updates channel group; otherwise calls sub_3234C(channel,status_hi,data1,data2). |
| `0x3048b` | `sub_3048B` | `0x79` | 1 | 4 | EINRLC | Long MIDI/SysEx parser: accumulates bytes in unk_CE928 and finalizes on status >= 0x80. |
| `0x30504` | `sub_30504` | `0x58` | 1 | 9 | EINRLC | MIDI ring consumer: parses framing bytes 1/2, calls sub_30412 (short) / sub_3048B (long SysEx), then engine finalize/update helpers. |
| `0x3055c` | `sub_3055C` | `0x1c` | 1 | 0 |  |  |
| `0x30578` | `sub_30578` | `0x11` | 1 | 0 |  |  |
| `0x30589` | `nullsub_7` | `0x3` | 4 | 0 |  |  |
| `0x3058c` | `sub_3058C` | `0x5` | 2 | 0 | EINRLC |  |
| `0x30591` | `sub_30591` | `0xc4` | 1 | 9 | EINRLC | Command 17 sub-dispatcher (arg1): 0=rdtsc/CPU, 5=clear CPU counters, 0x14=load metadata (sub_31AD9), 0x20/0x40/0x50=engine reset/init, 0x30=set word_E8CAC, 0x51=shutdown, 0x60/0x61=reset/clear. |
| `0x30655` | `sub_30655` | `0x50` | 0 | 3 | +root |  |
| `0x306a5` | `sub_306A5` | `0x337` | 1 | 0 | EINRLC |  |
| `0x309dc` | `sub_309DC` | `0x5b` | 1 | 3 | EINRLC |  |
| `0x30a37` | `sub_30A37` | `0x3e` | 1 | 0 |  |  |
| `0x30a75` | `sub_30A75` | `0x45` | 1 | 0 |  |  |
| `0x30aba` | `sub_30ABA` | `0x38` | 1 | 0 |  |  |
| `0x30af2` | `sub_30AF2` | `0x2d` | 1 | 2 | EINRLC |  |
| `0x30b1f` | `sub_30B1F` | `0x87` | 0 | 11 | +root |  |
| `0x30ba6` | `sub_30BA6` | `0x19` | 3 | 0 | EINRLC |  |
| `0x30bbf` | `sub_30BBF` | `0x17` | 1 | 0 |  |  |
| `0x30bd6` | `sub_30BD6` | `0xac` | 1 | 11 | EINRLC |  |
| `0x30c82` | `sub_30C82` | `0x41` | 2 | 2 |  |  |
| `0x30cc3` | `sub_30CC3` | `0x30` | 2 | 1 | EINRLC |  |
| `0x30cf3` | `sub_30CF3` | `0xe` | 2 | 1 | EINRLC |  |
| `0x30d01` | `sub_30D01` | `0xe` | 2 | 1 | EINRLC |  |
| `0x30d0f` | `sub_30D0F` | `0x19b` | 2 | 2 | EINRLC |  |
| `0x30eaa` | `sub_30EAA` | `0x1a` | 5 | 0 | EINRLC |  |
| `0x30ec4` | `sub_30EC4` | `0x17` | 1 | 0 |  |  |
| `0x30edb` | `sub_30EDB` | `0x1aa` | 6 | 0 | EINRLC |  |
| `0x31085` | `sub_31085` | `0x2c` | 2 | 0 | EINRLC |  |
| `0x310b1` | `sub_310B1` | `0x26e` | 1 | 21 | EINRLC |  |
| `0x3131f` | `sub_3131F` | `0x17f` | 2 | 9 | EINRLC |  |
| `0x3149e` | `sub_3149E` | `0x67` | 3 | 1 |  |  |
| `0x31505` | `sub_31505` | `0x45` | 3 | 1 | EINRLC |  |
| `0x3154a` | `sub_3154A` | `0x45` | 3 | 1 |  |  |
| `0x3158f` | `sub_3158F` | `0x5b` | 1 | 1 |  |  |
| `0x315ea` | `sub_315EA` | `0x5e` | 1 | 1 | EINRLC |  |
| `0x31648` | `sub_31648` | `0xdc` | 1 | 10 | EINRLC |  |
| `0x31724` | `sub_31724` | `0x6a` | 1 | 4 | EINRLC |  |
| `0x3178e` | `sub_3178E` | `0x4d` | 2 | 1 | EINRLC |  |
| `0x317db` | `sub_317DB` | `0x4b` | 1 | 1 | EINRLC |  |
| `0x31826` | `sub_31826` | `0xb` | 1 | 0 | EINRLC |  |
| `0x31831` | `nullsub_8` | `0x1` | 10 | 0 | EINRLC |  |
| `0x31832` | `sub_31832` | `0x12` | 6 | 0 | EINRLC |  |
| `0x31844` | `sub_31844` | `0x2c` | 7 | 1 | EINRLC |  |
| `0x31870` | `sub_31870` | `0x4a` | 4 | 1 | EINRLC |  |
| `0x318ba` | `sub_318BA` | `0x48` | 5 | 1 | EINRLC |  |
| `0x31902` | `sub_31902` | `0x60` | 2 | 1 | EINRLC |  |
| `0x31962` | `sub_31962` | `0x2f` | 2 | 1 | EINRLC |  |
| `0x31991` | `sub_31991` | `0x4e` | 1 | 1 | EINRLC |  |
| `0x319df` | `sub_319DF` | `0x32` | 1 | 1 | EINRLC |  |
| `0x31a11` | `sub_31A11` | `0x12` | 6 | 1 | EINRLC |  |
| `0x31a23` | `sub_31A23` | `0x72` | 1 | 0 | EINRLC | Store one of the 17 metadata section pointers (dword_F348C..dword_F34CC). |
| `0x31ad9` | `sub_31AD9` | `0x43` | 1 | 2 | EINRLC | Parse 100-byte metadata header; initialize 17 section pointers at file+0x64. |
| `0x31b1c` | `sub_31B1C` | `0x20` | 6 | 0 | EINRLC |  |
| `0x31b3c` | `sub_31B3C` | `0x22` | 1 | 0 | EINRLC |  |
| `0x31b5e` | `sub_31B5E` | `0x1a` | 1 | 0 |  |  |
| `0x31b78` | `sub_31B78` | `0x2a1` | 1 | 20 | EINRLC |  |
| `0x31e19` | `sub_31E19` | `0xbb` | 2 | 2 |  |  |
| `0x31ed4` | `sub_31ED4` | `0x21` | 1 | 0 | EINRLC |  |
| `0x31ef5` | `sub_31EF5` | `0x22` | 1 | 0 | EINRLC |  |
| `0x31f17` | `sub_31F17` | `0x97` | 1 | 9 | EINRLC |  |
| `0x31fae` | `sub_31FAE` | `0x23a` | 1 | 14 | EINRLC |  |
| `0x321e8` | `sub_321E8` | `0x30` | 0 | 2 | +root | MIDI 0xEn pitch-bend handler: stores 14-bit value at part+110, calls sub_3459E + sub_3431F. |
| `0x32218` | `sub_32218` | `0x1a` | 0 | 1 | +root | MIDI 0xDn channel-pressure handler: stores part+109 and calls sub_3431F. |
| `0x32232` | `sub_32232` | `0x61` | 1 | 2 |  |  |
| `0x32293` | `sub_32293` | `0x34` | 4 | 5 | EINRLC |  |
| `0x322c7` | `sub_322C7` | `0x28` | 1 | 4 |  |  |
| `0x322ef` | `sub_322EF` | `0x30` | 0 | 40 | +root | MIDI 0xBn control-change handler: CC<0x78 -> sub_34E14; CC>=0x78 -> funcs_34E3B table. |
| `0x3231f` | `sub_3231F` | `0x2d` | 0 | 1 | +root | MIDI 0xAn poly-aftertouch handler: per-key pressure byte at part+76+key. |
| `0x3234c` | `sub_3234C` | `0x58` | 1 | 0 | EINRLC | MIDI part dispatcher: maps 64 logical channels via byte_F34D0 to 288-byte part objects (byte_CF260), dispatches via off_4DF74[status>>4]. |
| `0x323a4` | `sub_323A4` | `0x5` | 1 | 0 | EINRLC | SysEx begin (thunk -> sub_351C4): resets unk_CE928 SysEx state and callback sub_35145. |
| `0x323a9` | `sub_323A9` | `0x5` | 1 | 0 | EINRLC | SysEx end (thunk -> sub_3503C): calls installed SysEx callback/cleanup. |
| `0x323ae` | `sub_323AE` | `0x5` | 1 | 0 | EINRLC | SysEx byte append (thunk -> sub_34F0B): shifts last bytes and calls parser callback at state+284. |
| `0x323b3` | `sub_323B3` | `0x46` | 3 | 0 | EINRLC |  |
| `0x323f9` | `sub_323F9` | `0x22` | 0 | 2 | +root | MIDI 0xCn program-change handler -> sub_32232/sub_32293. |
| `0x3241b` | `sub_3241B` | `0xe` | 1 | 1 | EINRLC |  |
| `0x32429` | `sub_32429` | `0x25` | 1 | 0 | EINRLC |  |
| `0x3244e` | `sub_3244E` | `0x10` | 3 | 0 | EINRLC |  |
| `0x3245e` | `sub_3245E` | `0x8a` | 1 | 1 | EINRLC |  |
| `0x324e8` | `sub_324E8` | `0xb1` | 1 | 8 | EINRLC |  |
| `0x32599` | `sub_32599` | `0x167` | 1 | 4 | EINRLC |  |
| `0x32700` | `sub_32700` | `0x12` | 1 | 3 | EINRLC |  |
| `0x32712` | `sub_32712` | `0x96` | 1 | 2 | EINRLC |  |
| `0x327c3` | `sub_327C3` | `0xe4` | 1 | 3 | EINRLC |  |
| `0x328a7` | `sub_328A7` | `0x1d0` | 1 | 11 | EINRLC |  |
| `0x32a77` | `sub_32A77` | `0x149` | 1 | 0 |  |  |
| `0x32bc0` | `sub_32BC0` | `0x35` | 1 | 1 | EINRLC |  |
| `0x32bf5` | `sub_32BF5` | `0x82` | 1 | 4 | EINRLC |  |
| `0x32c77` | `sub_32C77` | `0x6e` | 1 | 2 | EINRLC |  |
| `0x32ce5` | `sub_32CE5` | `0x9` | 1 | 0 | EINRLC |  |
| `0x32cee` | `sub_32CEE` | `0x29` | 1 | 0 |  |  |
| `0x32d17` | `sub_32D17` | `0x2c` | 2 | 0 | EINRLC |  |
| `0x32d43` | `sub_32D43` | `0x2f` | 2 | 1 | EINRLC |  |
| `0x32d72` | `sub_32D72` | `0x5d` | 1 | 3 | EINRLC |  |
| `0x32dcf` | `sub_32DCF` | `0x1c` | 1 | 2 |  |  |
| `0x32deb` | `sub_32DEB` | `0x8` | 5 | 1 |  |  |
| `0x32df3` | `sub_32DF3` | `0x74` | 3 | 1 | EINRLC |  |
| `0x32e67` | `sub_32E67` | `0x4d` | 3 | 1 | EINRLC |  |
| `0x32eb4` | `sub_32EB4` | `0x19` | 4 | 1 | EINRLC |  |
| `0x32ecd` | `sub_32ECD` | `0x40` | 3 | 0 | EINRLC |  |
| `0x32f0d` | `sub_32F0D` | `0x28` | 3 | 0 | EINRLC |  |
| `0x32f35` | `sub_32F35` | `0x10` | 3 | 0 | EINRLC |  |
| `0x32f45` | `sub_32F45` | `0x37` | 1 | 1 | EINRLC |  |
| `0x32f7c` | `sub_32F7C` | `0x4a` | 1 | 1 | EINRLC |  |
| `0x32fc6` | `sub_32FC6` | `0x56` | 1 | 1 | EINRLC |  |
| `0x3301c` | `sub_3301C` | `0x4c` | 0 | 1 | +root |  |
| `0x33068` | `sub_33068` | `0x4c` | 0 | 1 | +root |  |
| `0x330b4` | `sub_330B4` | `0x9f` | 1 | 1 |  |  |
| `0x33153` | `sub_33153` | `0xd1` | 2 | 13 |  |  |
| `0x33224` | `sub_33224` | `0x6b` | 3 | 0 | EINRLC |  |
| `0x3328f` | `sub_3328F` | `0x46` | 1 | 5 | EINRLC |  |
| `0x332d5` | `sub_332D5` | `0x60` | 4 | 0 | EINRLC |  |
| `0x33335` | `sub_33335` | `0x60` | 1 | 0 |  |  |
| `0x33395` | `sub_33395` | `0x8` | 0 | 1 | +root |  |
| `0x3339d` | `sub_3339D` | `0x35` | 1 | 3 | EINRLC |  |
| `0x333d2` | `sub_333D2` | `0x37` | 3 | 3 |  |  |
| `0x33409` | `sub_33409` | `0x22` | 1 | 0 | EINRLC |  |
| `0x3342b` | `sub_3342B` | `0x9f` | 1 | 7 | EINRLC |  |
| `0x334ca` | `sub_334CA` | `0x7c` | 2 | 3 | EINRLC |  |
| `0x33546` | `sub_33546` | `0x41` | 10 | 2 | EINRLC |  |
| `0x33587` | `sub_33587` | `0x11` | 1 | 0 | EINRLC |  |
| `0x33598` | `sub_33598` | `0x20` | 1 | 1 |  |  |
| `0x335b8` | `sub_335B8` | `0x7d` | 1 | 1 |  |  |
| `0x33635` | `sub_33635` | `0x31` | 1 | 2 |  |  |
| `0x33666` | `sub_33666` | `0x5` | 0 | 0 | +root |  |
| `0x3366b` | `sub_3366B` | `0x8` | 1 | 1 | EINRLC |  |
| `0x33673` | `sub_33673` | `0x44` | 3 | 0 | EINRLC |  |
| `0x336b7` | `sub_336B7` | `0x50` | 3 | 0 | EINRLC |  |
| `0x33707` | `sub_33707` | `0x14` | 2 | 0 |  |  |
| `0x3371b` | `sub_3371B` | `0x1a` | 2 | 1 |  |  |
| `0x33735` | `sub_33735` | `0x1a` | 2 | 1 |  |  |
| `0x3374f` | `sub_3374F` | `0x1a` | 2 | 0 |  |  |
| `0x33769` | `sub_33769` | `0x19` | 2 | 0 |  |  |
| `0x33782` | `sub_33782` | `0xe` | 2 | 0 |  |  |
| `0x33790` | `sub_33790` | `0x1a` | 2 | 1 |  |  |
| `0x337aa` | `sub_337AA` | `0x40` | 1 | 0 |  |  |
| `0x337ea` | `sub_337EA` | `0x58` | 1 | 0 |  |  |
| `0x33842` | `sub_33842` | `0x14` | 3 | 1 |  |  |
| `0x33856` | `sub_33856` | `0x14` | 3 | 1 |  |  |
| `0x3386a` | `sub_3386A` | `0x3e` | 1 | 0 |  |  |
| `0x338a8` | `sub_338A8` | `0x76` | 1 | 1 |  |  |
| `0x3391e` | `sub_3391E` | `0x46` | 4 | 2 |  |  |
| `0x33964` | `sub_33964` | `0x373` | 4 | 7 |  |  |
| `0x33d07` | `sub_33D07` | `0x49` | 2 | 0 |  |  |
| `0x33d50` | `sub_33D50` | `0x32` | 5 | 0 |  |  |
| `0x33d82` | `sub_33D82` | `0x19` | 2 | 1 |  |  |
| `0x33d9b` | `sub_33D9B` | `0x1c` | 2 | 0 |  |  |
| `0x33db7` | `sub_33DB7` | `0x12` | 2 | 1 |  |  |
| `0x33dc9` | `sub_33DC9` | `0x12` | 2 | 1 |  |  |
| `0x33ddb` | `sub_33DDB` | `0x19` | 2 | 1 |  |  |
| `0x33df4` | `sub_33DF4` | `0x18` | 2 | 1 |  |  |
| `0x33e0c` | `sub_33E0C` | `0x18` | 2 | 1 |  |  |
| `0x33e24` | `sub_33E24` | `0x6c` | 3 | 5 |  |  |
| `0x33e90` | `sub_33E90` | `0x49` | 2 | 2 |  |  |
| `0x33ed9` | `sub_33ED9` | `0x47` | 2 | 2 |  |  |
| `0x33f20` | `sub_33F20` | `0x74` | 2 | 1 |  |  |
| `0x33f94` | `sub_33F94` | `0x74` | 2 | 1 |  |  |
| `0x34008` | `sub_34008` | `0x82` | 2 | 2 |  |  |
| `0x3408a` | `sub_3408A` | `0x80` | 2 | 2 |  |  |
| `0x3410a` | `sub_3410A` | `0x27` | 5 | 1 |  |  |
| `0x34131` | `sub_34131` | `0x52` | 1 | 3 |  |  |
| `0x34183` | `sub_34183` | `0x7d` | 1 | 5 |  |  |
| `0x34200` | `sub_34200` | `0x8f` | 1 | 1 | EINRLC |  |
| `0x3428f` | `sub_3428F` | `0xc` | 0 | 0 | +root | MIDI 0x8n Note Off handler -> sub_34131. |
| `0x3429b` | `sub_3429B` | `0x1f` | 0 | 1 | +root | MIDI 0x9n Note On handler -> sub_34183(key,velocity,part). |
| `0x342ba` | `sub_342BA` | `0x65` | 6 | 5 |  |  |
| `0x3431f` | `sub_3431F` | `0x23` | 18 | 0 | EINRLC |  |
| `0x34342` | `sub_34342` | `0x23` | 2 | 1 |  |  |
| `0x34365` | `sub_34365` | `0x2f` | 4 | 1 | EINRLC |  |
| `0x34394` | `sub_34394` | `0x2f` | 2 | 1 | EINRLC |  |
| `0x343c3` | `sub_343C3` | `0x2f` | 3 | 1 | EINRLC |  |
| `0x343f2` | `sub_343F2` | `0x2f` | 2 | 1 | EINRLC |  |
| `0x34421` | `sub_34421` | `0x2d` | 2 | 1 | EINRLC |  |
| `0x3444e` | `sub_3444E` | `0x2d` | 2 | 1 | EINRLC |  |
| `0x3447b` | `sub_3447B` | `0x47` | 2 | 0 | EINRLC |  |
| `0x344c2` | `sub_344C2` | `0xdc` | 1 | 0 | EINRLC |  |
| `0x3459e` | `sub_3459E` | `0x3c` | 4 | 0 | EINRLC |  |
| `0x345da` | `sub_345DA` | `0x82` | 3 | 0 | EINRLC |  |
| `0x3465c` | `sub_3465C` | `0x72` | 2 | 2 | EINRLC |  |
| `0x346ce` | `sub_346CE` | `0x40` | 1 | 1 | EINRLC |  |
| `0x3470e` | `sub_3470E` | `0x32` | 1 | 2 | EINRLC |  |
| `0x34740` | `sub_34740` | `0x7a` | 1 | 1 | EINRLC |  |
| `0x347ba` | `sub_347BA` | `0x2f` | 2 | 2 | EINRLC |  |
| `0x347e9` | `sub_347E9` | `0x2f` | 1 | 1 | EINRLC |  |
| `0x34818` | `sub_34818` | `0x87` | 4 | 7 | EINRLC |  |
| `0x3489f` | `sub_3489F` | `0x2d` | 1 | 2 | EINRLC |  |
| `0x348cc` | `sub_348CC` | `0xfc` | 2 | 1 | EINRLC |  |
| `0x349c8` | `sub_349C8` | `0xb7` | 1 | 4 | EINRLC |  |
| `0x34a7f` | `sub_34A7F` | `0x151` | 1 | 3 | EINRLC |  |
| `0x34bd0` | `sub_34BD0` | `0x22` | 2 | 2 | EINRLC |  |
| `0x34bf2` | `sub_34BF2` | `0x11b` | 1 | 3 |  |  |
| `0x34d0d` | `sub_34D0D` | `0x26` | 1 | 1 |  |  |
| `0x34d33` | `sub_34D33` | `0x92` | 2 | 4 | EINRLC |  |
| `0x34dc5` | `sub_34DC5` | `0xe` | 2 | 0 |  |  |
| `0x34dd3` | `sub_34DD3` | `0xe` | 2 | 0 |  |  |
| `0x34de1` | `sub_34DE1` | `0xe` | 2 | 0 |  |  |
| `0x34def` | `sub_34DEF` | `0x17` | 2 | 0 |  |  |
| `0x34e06` | `sub_34E06` | `0xe` | 2 | 0 |  |  |
| `0x34e14` | `sub_34E14` | `0x31` | 1 | 38 |  |  |
| `0x34e5c` | `sub_34E5C` | `0x60` | 0 | 0 | +root |  |
| `0x34ebc` | `sub_34EBC` | `0x1a` | 0 | 0 | +root |  |
| `0x34ed6` | `sub_34ED6` | `0x35` | 0 | 0 | +root |  |
| `0x34f0b` | `sub_34F0B` | `0x22` | 0 | 0 | +root |  |
| `0x34f2d` | `sub_34F2D` | `0x4a` | 1 | 2 |  |  |
| `0x34f77` | `sub_34F77` | `0x1a` | 2 | 1 |  |  |
| `0x34f91` | `sub_34F91` | `0x2d` | 0 | 0 | +root |  |
| `0x34fbe` | `sub_34FBE` | `0x36` | 0 | 0 | +root |  |
| `0x34ff4` | `sub_34FF4` | `0x48` | 0 | 0 | +root |  |
| `0x3503c` | `sub_3503C` | `0x2c` | 0 | 1 | +root |  |
| `0x35068` | `sub_35068` | `0x2b` | 0 | 2 | +root |  |
| `0x35093` | `sub_35093` | `0xe` | 0 | 1 | +root |  |
| `0x350a1` | `sub_350A1` | `0x26` | 0 | 1 | +root |  |
| `0x350c7` | `sub_350C7` | `0x3d` | 0 | 0 | +root |  |
| `0x35104` | `sub_35104` | `0x41` | 0 | 0 | +root |  |
| `0x351c4` | `sub_351C4` | `0x20` | 0 | 1 | +root |  |
| `0x351e4` | `sub_351E4` | `0xf9` | 1 | 5 |  |  |
| `0x352dd` | `sub_352DD` | `0x19` | 3 | 0 | EINRLC |  |
| `0x352f6` | `sub_352F6` | `0x84` | 1 | 0 |  | Read 16-byte sample record into globals: C=anchor, B=after length, A=before length, flags12=format. |
| `0x3537a` | `sub_3537A` | `0x7d` | 1 | 4 |  |  |
| `0x353f7` | `sub_353F7` | `0x7d` | 1 | 3 |  |  |
| `0x35474` | `sub_35474` | `0x8f` | 1 | 5 |  |  |
| `0x35503` | `sub_35503` | `0xac` | 1 | 2 |  |  |
| `0x355af` | `sub_355AF` | `0xd8` | 2 | 11 |  |  |
| `0x35687` | `sub_35687` | `0xf` | 1 | 0 | EINRLC |  |
| `0x35696` | `sub_35696` | `0x2f` | 1 | 0 | EINRLC |  |
| `0x356c5` | `sub_356C5` | `0x26` | 5 | 1 | EINRLC |  |
| `0x356eb` | `sub_356EB` | `0x33` | 2 | 3 | EINRLC |  |
| `0x3571e` | `sub_3571E` | `0x3a` | 2 | 3 | EINRLC |  |
| `0x35758` | `sub_35758` | `0x31` | 1 | 3 | EINRLC |  |
| `0x35789` | `sub_35789` | `0x17` | 2 | 1 | EINRLC |  |
| `0x357a0` | `sub_357A0` | `0x25` | 2 | 0 | EINRLC |  |
| `0x357c5` | `sub_357C5` | `0x36` | 1 | 2 | EINRLC |  |
| `0x357fb` | `sub_357FB` | `0x1ec` | 2 | 5 |  | Send sample record setup through command-12 parameter packet (params 1600/1728/320/1536 etc). |
| `0x359e7` | `sub_359E7` | `0x8e` | 1 | 1 | EINRLC |  |
| `0x35a75` | `sub_35A75` | `0x42` | 2 | 3 | EINRLC |  |
| `0x35ab7` | `sub_35AB7` | `0x9e` | 1 | 0 | EINRLC |  |
| `0x35b55` | `sub_35B55` | `0x41` | 1 | 1 | EINRLC |  |
| `0x35b96` | `sub_35B96` | `0x38` | 2 | 0 |  |  |
| `0x35bce` | `sub_35BCE` | `0x3c` | 2 | 0 | EINRLC |  |
| `0x35c0a` | `sub_35C0A` | `0x3b` | 2 | 0 | EINRLC |  |
| `0x35c45` | `sub_35C45` | `0xf2` | 1 | 0 | EINRLC |  |
| `0x35d37` | `sub_35D37` | `0x66` | 3 | 0 | EINRLC |  |
| `0x35d9d` | `sub_35D9D` | `0xa1` | 3 | 2 | EINRLC |  |
| `0x35e3e` | `sub_35E3E` | `0x6d` | 2 | 2 | EINRLC |  |
| `0x35eab` | `sub_35EAB` | `0x2c` | 2 | 2 | EINRLC |  |
| `0x35ed7` | `sub_35ED7` | `0x3b` | 1 | 0 |  |  |
| `0x35f12` | `sub_35F12` | `0x62` | 4 | 0 | EINRLC |  |
| `0x35f74` | `sub_35F74` | `0x75` | 1 | 0 |  |  |
| `0x35fe9` | `sub_35FE9` | `0x38` | 2 | 0 |  |  |
| `0x36021` | `sub_36021` | `0x36` | 1 | 1 | EINRLC |  |
| `0x36057` | `sub_36057` | `0x6c` | 1 | 1 | EINRLC |  |
| `0x360c3` | `sub_360C3` | `0x66` | 1 | 2 |  |  |
| `0x36129` | `sub_36129` | `0x24` | 2 | 1 | EINRLC |  |
| `0x3614d` | `sub_3614D` | `0x47` | 1 | 1 | EINRLC |  |
| `0x36194` | `sub_36194` | `0x41` | 1 | 1 | EINRLC |  |
| `0x361d5` | `sub_361D5` | `0x137` | 1 | 4 |  |  |
| `0x3630c` | `sub_3630C` | `0x87` | 3 | 0 | EINRLC |  |
| `0x36393` | `sub_36393` | `0x42` | 2 | 0 |  |  |
| `0x363d5` | `sub_363D5` | `0x3c` | 1 | 0 |  |  |
| `0x36411` | `sub_36411` | `0x41` | 3 | 0 | EINRLC |  |
| `0x36452` | `sub_36452` | `0x3d` | 1 | 0 |  |  |
| `0x3648f` | `sub_3648F` | `0x39` | 2 | 1 | EINRLC |  |
| `0x364c8` | `sub_364C8` | `0x61` | 1 | 2 |  |  |
| `0x36529` | `sub_36529` | `0x95` | 1 | 3 | EINRLC |  |
| `0x365be` | `sub_365BE` | `0xae` | 1 | 2 |  |  |
| `0x3666c` | `sub_3666C` | `0x1b9` | 1 | 7 |  |  |
| `0x36825` | `sub_36825` | `0x41` | 1 | 1 | EINRLC |  |
| `0x36866` | `sub_36866` | `0x10b` | 1 | 0 | EINRLC |  |
| `0x36971` | `sub_36971` | `0x128` | 1 | 0 |  |  |
| `0x36a99` | `sub_36A99` | `0x4d` | 2 | 2 |  |  |
| `0x36ae6` | `sub_36AE6` | `0x41` | 2 | 0 |  |  |
| `0x36b27` | `sub_36B27` | `0x64` | 2 | 2 |  |  |
| `0x36b8b` | `sub_36B8B` | `0x55` | 2 | 1 | EINRLC |  |
| `0x36be0` | `sub_36BE0` | `0xe` | 1 | 0 | EINRLC |  |
| `0x36bee` | `sub_36BEE` | `0xe` | 1 | 0 |  |  |
| `0x36bfc` | `sub_36BFC` | `0x5c` | 1 | 1 |  |  |
| `0x36c58` | `sub_36C58` | `0x59` | 1 | 2 |  |  |
| `0x36cb1` | `sub_36CB1` | `0x30` | 3 | 0 |  |  |
| `0x36ce1` | `sub_36CE1` | `0x60` | 1 | 2 |  |  |
| `0x36d41` | `sub_36D41` | `0x200` | 1 | 17 |  |  |
| `0x36f41` | `sub_36F41` | `0x22f` | 3 | 2 | EINRLC |  |
| `0x37170` | `sub_37170` | `0x58` | 1 | 0 |  |  |
| `0x371c8` | `sub_371C8` | `0x6f` | 1 | 1 | EINRLC |  |
| `0x37237` | `sub_37237` | `0xb1` | 1 | 1 | EINRLC |  |
| `0x372e8` | `sub_372E8` | `0x82` | 1 | 1 | EINRLC |  |
| `0x3736a` | `sub_3736A` | `0xde` | 1 | 0 | EINRLC |  |
| `0x37448` | `sub_37448` | `0xd8` | 1 | 0 | EINRLC |  |
| `0x37520` | `sub_37520` | `0xcd` | 1 | 0 | EINRLC |  |
| `0x375ed` | `sub_375ED` | `0xd9` | 3 | 3 | EINRLC |  |
| `0x376c6` | `sub_376C6` | `0x8e` | 8 | 1 | EINRLC |  |
| `0x37754` | `sub_37754` | `0x3d` | 2 | 0 | EINRLC |  |
| `0x37791` | `sub_37791` | `0x25` | 1 | 1 |  |  |
| `0x377b6` | `sub_377B6` | `0x17c` | 3 | 2 | EINRLC |  |
| `0x37932` | `sub_37932` | `0x22` | 6 | 2 | EINRLC |  |
| `0x37954` | `sub_37954` | `0xae` | 1 | 1 | EINRLC |  |
| `0x37a02` | `sub_37A02` | `0x2c` | 0 | 2 | +root |  |
| `0x37a2e` | `sub_37A2E` | `0x14` | 3 | 1 | EINRLC |  |
| `0x37a42` | `sub_37A42` | `0x90` | 1 | 4 |  |  |
| `0x37ad2` | `sub_37AD2` | `0x67` | 2 | 3 |  |  |
| `0x37b39` | `sub_37B39` | `0x3d` | 2 | 2 | EINRLC |  |
| `0x37b76` | `sub_37B76` | `0x20` | 6 | 3 |  |  |
| `0x37b96` | `sub_37B96` | `0x14` | 2 | 1 | EINRLC |  |
| `0x37baa` | `sub_37BAA` | `0x48` | 3 | 2 | EINRLC |  |
| `0x37bf2` | `sub_37BF2` | `0x24` | 1 | 2 |  |  |
| `0x37c16` | `sub_37C16` | `0x37` | 1 | 2 | EINRLC |  |
| `0x37c4d` | `sub_37C4D` | `0x15` | 5 | 1 |  |  |
| `0x37c62` | `sub_37C62` | `0x21` | 2 | 0 |  |  |
| `0x37c83` | `sub_37C83` | `0x2f` | 3 | 0 |  |  |
| `0x37cb2` | `sub_37CB2` | `0x2a` | 2 | 0 |  |  |
| `0x37cdc` | `sub_37CDC` | `0x2a` | 2 | 0 |  |  |
| `0x37d06` | `sub_37D06` | `0x5c` | 1 | 2 |  |  |
| `0x37d62` | `sub_37D62` | `0x1e` | 0 | 0 | +root |  |
| `0x37d80` | `sub_37D80` | `0xd` | 0 | 0 | +root |  |
| `0x37d8d` | `sub_37D8D` | `0x11` | 0 | 1 | +root |  |
| `0x37d9e` | `sub_37D9E` | `0x16` | 0 | 0 | +root |  |
| `0x37db4` | `sub_37DB4` | `0x1a` | 0 | 0 | +root |  |
| `0x37dce` | `sub_37DCE` | `0x1b` | 0 | 1 | +root |  |
| `0x37de9` | `sub_37DE9` | `0x11` | 0 | 1 | +root |  |
| `0x37dfa` | `sub_37DFA` | `0x5` | 0 | 0 | +root |  |
| `0x37dff` | `sub_37DFF` | `0x16` | 0 | 0 | +root |  |
| `0x37e15` | `sub_37E15` | `0x64` | 1 | 2 |  |  |
| `0x37e79` | `sub_37E79` | `0x48` | 1 | 2 |  |  |
| `0x37ec1` | `sub_37EC1` | `0x84` | 1 | 2 |  |  |
| `0x37f45` | `sub_37F45` | `0x8` | 0 | 1 | +root |  |
| `0x37f4d` | `sub_37F4D` | `0x11` | 0 | 1 | +root |  |
| `0x37f5e` | `sub_37F5E` | `0x8` | 0 | 1 | +root |  |
| `0x37f66` | `sub_37F66` | `0x15d` | 3 | 0 | EINRLC |  |
| `0x380c3` | `sub_380C3` | `0x12d` | 3 | 0 |  |  |
| `0x381f0` | `sub_381F0` | `0x1f` | 1 | 0 | EINRLC |  |
| `0x3820f` | `sub_3820F` | `0x31` | 2 | 0 | EINRLC |  |
| `0x38240` | `sub_38240` | `0x1bc` | 2 | 2 | EINRLC |  |
| `0x383fc` | `sub_383FC` | `0x32b` | 7 | 13 | EINRLC |  |
| `0x3877a` | `sub_3877A` | `0x15` | 4 | 0 | EINRLC |  |
| `0x3878f` | `sub_3878F` | `0xf3` | 3 | 2 | EINRLC |  |
| `0x38882` | `sub_38882` | `0x12b` | 2 | 2 | EINRLC |  |
| `0x389ad` | `sub_389AD` | `0xb4` | 1 | 1 | EINRLC |  |
| `0x38a61` | `sub_38A61` | `0x182` | 1 | 3 | EINRLC |  |
| `0x38be3` | `sub_38BE3` | `0x117` | 1 | 1 | EINRLC |  |
| `0x38cfa` | `sub_38CFA` | `0xd3` | 4 | 15 | EINRLC |  |
| `0x38dcd` | `sub_38DCD` | `0x42` | 1 | 1 | EINRLC |  |
| `0x38e0f` | `sub_38E0F` | `0xab` | 1 | 1 | EINRLC |  |
| `0x38eba` | `sub_38EBA` | `0xc6` | 1 | 0 | EINRLC |  |
| `0x38f80` | `sub_38F80` | `0x20` | 1 | 0 | EINRLC |  |
| `0x38fa0` | `sub_38FA0` | `0x96` | 1 | 3 | EINRLC |  |
| `0x39036` | `sub_39036` | `0x64` | 3 | 1 | EINRLC |  |
| `0x3909a` | `sub_3909A` | `0x36` | 1 | 1 | EINRLC |  |
| `0x390d0` | `sub_390D0` | `0x37` | 1 | 1 | EINRLC |  |
| `0x39107` | `sub_39107` | `0x31` | 2 | 0 | EINRLC |  |
| `0x39138` | `sub_39138` | `0x31` | 2 | 0 | EINRLC |  |
| `0x39169` | `sub_39169` | `0x18` | 2 | 0 | EINRLC |  |
| `0x39199` | `sub_39199` | `0x29` | 1 | 0 | EINRLC |  |
| `0x391c2` | `sub_391C2` | `0x27` | 1 | 0 | EINRLC |  |
| `0x391e9` | `sub_391E9` | `0x47` | 2 | 2 | EINRLC |  |
| `0x39230` | `sub_39230` | `0x44` | 3 | 0 | EINRLC |  |
| `0x39274` | `sub_39274` | `0x68` | 1 | 1 |  |  |
| `0x392dc` | `sub_392DC` | `0x64` | 1 | 1 | EINRLC |  |
| `0x39340` | `sub_39340` | `0xca` | 1 | 1 |  |  |
| `0x3940a` | `sub_3940A` | `0x7f` | 1 | 2 |  |  |
| `0x39489` | `sub_39489` | `0x1c` | 1 | 2 |  |  |
| `0x394a5` | `sub_394A5` | `0x15` | 3 | 0 | EINRLC |  |
| `0x394ba` | `sub_394BA` | `0x2d` | 1 | 0 |  |  |
| `0x394e7` | `sub_394E7` | `0x43` | 1 | 0 | EINRLC |  |
| `0x3952a` | `sub_3952A` | `0x1b` | 10 | 0 | EINRLC |  |
| `0x39545` | `sub_39545` | `0x1b` | 1 | 0 | EINRLC |  |
| `0x39560` | `sub_39560` | `0x20` | 3 | 0 |  |  |
| `0x39580` | `sub_39580` | `0x35` | 2 | 0 | EINRLC |  |
| `0x395b5` | `sub_395B5` | `0xf` | 1 | 1 | EINRLC |  |
| `0x395c4` | `sub_395C4` | `0x1a` | 2 | 0 | EINRLC |  |
| `0x395de` | `sub_395DE` | `0x5b` | 2 | 7 | EINRLC |  |
| `0x39639` | `sub_39639` | `0x2a` | 3 | 0 | EINRLC |  |
| `0x39692` | `sub_39692` | `0x28` | 6 | 3 | EINRLC |  |
| `0x396ba` | `sub_396BA` | `0x1c` | 2 | 1 | EINRLC |  |
| `0x396d6` | `sub_396D6` | `0x47` | 1 | 1 | EINRLC |  |
| `0x3971d` | `sub_3971D` | `0x193` | 1 | 5 | EINRLC |  |
| `0x398b0` | `sub_398B0` | `0x10d` | 1 | 6 | EINRLC |  |
| `0x399bd` | `sub_399BD` | `0x16` | 6 | 3 | EINRLC |  |
| `0x399d3` | `sub_399D3` | `0x46` | 1 | 5 |  |  |
| `0x39a19` | `sub_39A19` | `0x7b` | 1 | 9 |  |  |
| `0x39a94` | `sub_39A94` | `0x32` | 2 | 5 |  |  |
| `0x39ac6` | `sub_39AC6` | `0x51` | 2 | 6 |  |  |
| `0x39b17` | `sub_39B17` | `0x47` | 1 | 10 |  |  |
| `0x39b5e` | `sub_39B5E` | `0x4f` | 1 | 12 | EINRLC |  |
| `0x39bad` | `sub_39BAD` | `0x79` | 2 | 2 | EINRLC |  |
| `0x39c26` | `sub_39C26` | `0x95` | 2 | 2 | EINRLC |  |
| `0x39d3b` | `sub_39D3B` | `0x1c` | 2 | 3 | EINRLC |  |
| `0x39d57` | `sub_39D57` | `0xe` | 2 | 0 |  |  |
| `0x39d65` | `sub_39D65` | `0xe` | 2 | 0 |  |  |
| `0x39d73` | `sub_39D73` | `0xe` | 2 | 0 |  |  |
| `0x39d81` | `sub_39D81` | `0xe` | 2 | 0 |  |  |
| `0x39d8f` | `sub_39D8F` | `0x4e` | 2 | 0 |  |  |
| `0x39ddd` | `sub_39DDD` | `0x5b` | 2 | 0 |  |  |
| `0x39e38` | `sub_39E38` | `0x2a` | 3 | 2 | EINRLC |  |
| `0x39e62` | `sub_39E62` | `0x35` | 3 | 2 | EINRLC |  |
| `0x39e97` | `sub_39E97` | `0x24` | 4 | 1 | EINRLC | Get voice-parameter block from section 4 (offset a1*256) or extended voice table via sub_31B3C. |
| `0x39ebb` | `sub_39EBB` | `0x24` | 5 | 0 | EINRLC | Get byte from section 5 pool at index a1 when <0x6000, else from caller table. |
| `0x39edf` | `sub_39EDF` | `0xa2` | 1 | 2 |  |  |
| `0x39f81` | `sub_39F81` | `0x24` | 1 | 1 | EINRLC |  |
| `0x39fa5` | `sub_39FA5` | `0x24` | 1 | 1 | EINRLC |  |
| `0x39fc9` | `sub_39FC9` | `0x67` | 2 | 2 |  |  |
| `0x3a030` | `sub_3A030` | `0x71` | 2 | 0 |  |  |
| `0x3a0a1` | `sub_3A0A1` | `0x92` | 1 | 2 |  |  |
| `0x3a133` | `sub_3A133` | `0x27` | 3 | 0 |  |  |
| `0x3a15a` | `sub_3A15A` | `0x5a` | 2 | 0 |  |  |
| `0x3a1b4` | `sub_3A1B4` | `0x3b` | 2 | 0 |  |  |
| `0x3a1ef` | `sub_3A1EF` | `0x2e` | 3 | 0 |  |  |
| `0x3a21d` | `sub_3A21D` | `0x46` | 2 | 3 |  |  |
| `0x3a263` | `sub_3A263` | `0x220` | 1 | 13 |  |  |
| `0x3a483` | `sub_3A483` | `0x75` | 1 | 2 |  |  |
| `0x3a4f8` | `sub_3A4F8` | `0x23e` | 1 | 15 |  |  |
| `0x3a736` | `sub_3A736` | `0x3f` | 1 | 4 |  |  |
| `0x3a775` | `sub_3A775` | `0x5c` | 1 | 2 |  |  |
| `0x3a7d1` | `sub_3A7D1` | `0x47` | 1 | 0 |  |  |
| `0x3a818` | `sub_3A818` | `0x6b` | 1 | 2 |  |  |
| `0x3a883` | `sub_3A883` | `0x93` | 1 | 2 |  |  |
| `0x3a916` | `sub_3A916` | `0x202` | 1 | 16 |  | Zone/instrument setup: reads section 13 descriptors and calls sample lookup, voice-state helpers. |
| `0x3ab18` | `sub_3AB18` | `0x47` | 1 | 0 |  |  |
| `0x3ab5f` | `sub_3AB5F` | `0x91` | 1 | 3 |  |  |
| `0x3abf0` | `sub_3ABF0` | `0x20` | 1 | 2 |  |  |
| `0x3ac10` | `sub_3AC10` | `0x45` | 1 | 0 |  |  |
| `0x3ac55` | `sub_3AC55` | `0x5a` | 1 | 2 |  |  |
| `0x3acaf` | `sub_3ACAF` | `0x3f` | 1 | 0 |  |  |
| `0x3acee` | `sub_3ACEE` | `0x20` | 1 | 2 |  |  |
| `0x3ad0e` | `sub_3AD0E` | `0xbb` | 1 | 3 | EINRLC |  |
| `0x3adc9` | `sub_3ADC9` | `0x57` | 1 | 2 | EINRLC |  |
| `0x3ae20` | `sub_3AE20` | `0x1c` | 2 | 1 | EINRLC |  |
| `0x3ae3c` | `sub_3AE3C` | `0x15` | 1 | 0 | EINRLC |  |
| `0x3ae51` | `sub_3AE51` | `0x22` | 2 | 1 |  |  |
| `0x3ae73` | `sub_3AE73` | `0x7a` | 0 | 1 | +root |  |
| `0x3aeed` | `sub_3AEED` | `0x72` | 0 | 1 | +root |  |
| `0x3af5f` | `sub_3AF5F` | `0x7c` | 2 | 1 | EINRLC | Program/voice map lookup across sections 0-3 (mode/bank dependent) plus override table sub_31B1C. |
| `0x3afdb` | `sub_3AFDB` | `0x12` | 1 | 0 |  |  |
| `0x3afed` | `sub_3AFED` | `0xb` | 1 | 0 |  |  |
| `0x3aff8` | `sub_3AFF8` | `0x25` | 2 | 0 | EINRLC |  |
| `0x3b01d` | `sub_3B01D` | `0x3a` | 2 | 0 |  |  |
| `0x3b057` | `sub_3B057` | `0x18` | 1 | 0 |  |  |
| `0x3b06f` | `sub_3B06F` | `0x4f` | 3 | 2 |  |  |
| `0x3b0be` | `sub_3B0BE` | `0x1e` | 1 | 0 | EINRLC |  |
| `0x3b0dc` | `sub_3B0DC` | `0x25` | 1 | 0 | EINRLC |  |
| `0x3b101` | `sub_3B101` | `0x67` | 1 | 0 | EINRLC | Mode/bank mapping predicate using sections 1/3/8/9/10. |
| `0x3b168` | `sub_3B168` | `0x27` | 3 | 0 |  |  |
| `0x3b18f` | `sub_3B18F` | `0xda` | 2 | 0 |  |  |
| `0x3b269` | `sub_3B269` | `0x9d` | 1 | 0 |  |  |
| `0x3b306` | `sub_3B306` | `0x19` | 2 | 0 |  |  |
| `0x3b31f` | `sub_3B31F` | `0x37` | 0 | 0 | +root |  |
| `0x3b356` | `sub_3B356` | `0x2f` | 0 | 3 | +root |  |
| `0x3b385` | `sub_3B385` | `0x43` | 0 | 3 | +root |  |
| `0x3b3c8` | `sub_3B3C8` | `0x4d` | 0 | 3 | +root |  |
| `0x3b415` | `sub_3B415` | `0x53` | 0 | 1 | +root |  |
| `0x3b468` | `sub_3B468` | `0x1f` | 0 | 0 | +root |  |
| `0x3b487` | `sub_3B487` | `0xb0` | 1 | 0 |  |  |
| `0x3b537` | `sub_3B537` | `0x84` | 1 | 0 |  |  |
| `0x3b5bb` | `sub_3B5BB` | `0xbf` | 0 | 2 | +root |  |
| `0x3b67a` | `sub_3B67A` | `0x16` | 0 | 1 | +root |  |
| `0x3b690` | `sub_3B690` | `0x15c` | 3 | 0 |  |  |
| `0x3b7ec` | `sub_3B7EC` | `0x16` | 0 | 1 | +root |  |
| `0x3b802` | `sub_3B802` | `0x16` | 0 | 1 | +root |  |
| `0x3b818` | `sub_3B818` | `0x2f` | 0 | 0 | +root |  |
| `0x3b847` | `sub_3B847` | `0x3f` | 0 | 0 | +root |  |
| `0x3b886` | `sub_3B886` | `0x23` | 0 | 1 | +root |  |
| `0x3b8a9` | `sub_3B8A9` | `0x31` | 0 | 2 | +root |  |
| `0x3b8da` | `sub_3B8DA` | `0x43` | 1 | 2 |  |  |
| `0x3b91d` | `sub_3B91D` | `0x11` | 0 | 0 | +root |  |
| `0x3b92e` | `sub_3B92E` | `0x41` | 0 | 1 | +root |  |
| `0x3b96f` | `sub_3B96F` | `0x20` | 0 | 0 | +root |  |
| `0x3b98f` | `sub_3B98F` | `0x6d` | 0 | 0 | +root |  |
| `0x3b9fc` | `sub_3B9FC` | `0x48` | 0 | 0 | +root |  |
| `0x3ba44` | `sub_3BA44` | `0x20` | 0 | 0 | +root |  |
| `0x3ba64` | `sub_3BA64` | `0x49` | 0 | 0 | +root |  |
| `0x3baf2` | `sub_3BAF2` | `0x20` | 0 | 0 | +root |  |
| `0x3bb77` | `sub_3BB77` | `0x21` | 1 | 0 |  |  |
| `0x3bb98` | `sub_3BB98` | `0x21` | 2 | 0 |  |  |
| `0x3bbb9` | `sub_3BBB9` | `0x2d` | 2 | 0 |  |  |
| `0x3bbe6` | `sub_3BBE6` | `0x11c` | 1 | 4 |  |  |
| `0x3bd02` | `sub_3BD02` | `0x6e` | 1 | 2 |  |  |
| `0x3bd70` | `sub_3BD70` | `0x121` | 1 | 10 |  |  |
| `0x3be91` | `sub_3BE91` | `0x95` | 4 | 0 |  |  |
| `0x3bf26` | `sub_3BF26` | `0x5e` | 4 | 0 |  |  |
| `0x3bf84` | `sub_3BF84` | `0xbd` | 1 | 0 |  |  |
| `0x3c041` | `sub_3C041` | `0x21` | 1 | 0 |  |  |
| `0x3c062` | `sub_3C062` | `0x57` | 1 | 0 |  |  |
| `0x3c0b9` | `sub_3C0B9` | `0x8e` | 2 | 1 |  |  |
| `0x3c147` | `sub_3C147` | `0x1d` | 1 | 1 |  |  |
| `0x3c164` | `sub_3C164` | `0x23` | 1 | 1 |  |  |
| `0x3c187` | `sub_3C187` | `0x5a` | 2 | 0 | EINRLC |  |
| `0x3c1e1` | `sub_3C1E1` | `0x58` | 4 | 0 | EINRLC |  |
| `0x3c239` | `sub_3C239` | `0x39` | 3 | 0 |  |  |
| `0x3c272` | `sub_3C272` | `0x5a` | 4 | 0 |  |  |
| `0x3c2cc` | `sub_3C2CC` | `0x6d` | 3 | 0 | EINRLC |  |
| `0x3c339` | `sub_3C339` | `0x2d` | 1 | 0 |  |  |
| `0x3c366` | `sub_3C366` | `0x19` | 1 | 0 |  |  |
| `0x3c37f` | `sub_3C37F` | `0x15` | 1 | 0 |  |  |
| `0x3c394` | `sub_3C394` | `0x95` | 1 | 6 |  |  |
| `0x3c429` | `sub_3C429` | `0x103` | 1 | 6 |  |  |
| `0x3c52c` | `sub_3C52C` | `0x1a0` | 1 | 2 |  |  |
| `0x3c6cc` | `sub_3C6CC` | `0x1e0` | 1 | 7 |  |  |
| `0x3c8ac` | `sub_3C8AC` | `0x55` | 4 | 4 | EINRLC |  |
| `0x3c901` | `sub_3C901` | `0xad` | 4 | 6 |  |  |
| `0x3c9ae` | `sub_3C9AE` | `0x76` | 4 | 0 |  |  |
| `0x3ca24` | `sub_3CA24` | `0x35` | 4 | 0 |  |  |
| `0x3ca59` | `sub_3CA59` | `0x66` | 2 | 1 | EINRLC |  |
| `0x3cabf` | `sub_3CABF` | `0x32` | 1 | 0 |  |  |
| `0x3caf1` | `sub_3CAF1` | `0x33` | 0 | 0 | +root |  |
| `0x3cb24` | `sub_3CB24` | `0x33` | 0 | 0 | +root |  |
| `0x3cb57` | `sub_3CB57` | `0x33` | 0 | 0 | +root |  |
| `0x3cb8a` | `sub_3CB8A` | `0x1f` | 1 | 1 |  |  |
| `0x3cba9` | `sub_3CBA9` | `0x25` | 1 | 1 |  |  |
| `0x3cbce` | `sub_3CBCE` | `0x1f` | 0 | 0 | +root |  |
| `0x3cbed` | `sub_3CBED` | `0x41` | 0 | 0 | +root |  |
| `0x3cc2e` | `sub_3CC2E` | `0x25` | 1 | 1 |  |  |
| `0x3cc53` | `sub_3CC53` | `0x64` | 0 | 0 | +root |  |
| `0x3ccb7` | `sub_3CCB7` | `0x90` | 1 | 2 |  |  |
| `0x3cd47` | `sub_3CD47` | `0x1f` | 1 | 1 |  |  |
| `0x3cd66` | `sub_3CD66` | `0x45` | 0 | 1 | +root |  |
| `0x3cdab` | `sub_3CDAB` | `0x23` | 4 | 0 | EINRLC |  |
| `0x3cdce` | `sub_3CDCE` | `0x38` | 2 | 1 |  |  |
| `0x3ce06` | `sub_3CE06` | `0x3e` | 2 | 1 |  |  |
| `0x3ce44` | `sub_3CE44` | `0x81` | 1 | 2 |  |  |
| `0x3cec5` | `sub_3CEC5` | `0xda` | 0 | 3 | +root |  |
| `0x3cf9f` | `sub_3CF9F` | `0x27` | 2 | 1 | EINRLC |  |
| `0x3cfc6` | `sub_3CFC6` | `0xa` | 1 | 0 | EINRLC |  |
| `0x3cfd0` | `sub_3CFD0` | `0x14` | 1 | 3 | EINRLC |  |
| `0x3cfe4` | `sub_3CFE4` | `0xa9` | 1 | 3 | EINRLC |  |
| `0x3d08d` | `sub_3D08D` | `0x23` | 2 | 1 | EINRLC |  |
| `0x3d0b0` | `sub_3D0B0` | `0x11` | 0 | 0 | +root |  |
| `0x3d0c1` | `sub_3D0C1` | `0x41` | 1 | 1 |  |  |
| `0x3d102` | `sub_3D102` | `0x13f` | 0 | 2 | +root |  |
| `0x3d241` | `sub_3D241` | `0x55` | 1 | 1 |  |  |
| `0x3d296` | `sub_3D296` | `0x7f` | 1 | 1 |  |  |
| `0x3d315` | `sub_3D315` | `0xfe` | 0 | 2 | +root |  |
| `0x3d413` | `sub_3D413` | `0x123` | 0 | 2 | +root |  |
| `0x3d536` | `sub_3D536` | `0x8` | 1 | 1 |  |  |
| `0x3d53e` | `sub_3D53E` | `0x8` | 0 | 1 | +root |  |
| `0x3d546` | `sub_3D546` | `0x8` | 1 | 1 |  |  |
| `0x3d54e` | `sub_3D54E` | `0x1f` | 1 | 1 |  |  |
| `0x3d56d` | `sub_3D56D` | `0x1f` | 1 | 1 |  |  |
| `0x3d58c` | `sub_3D58C` | `0x11` | 0 | 2 | +root |  |
| `0x3d59d` | `sub_3D59D` | `0x35` | 1 | 2 |  |  |
| `0x3d5d2` | `sub_3D5D2` | `0x14` | 0 | 0 | +root |  |
| `0x3d5e6` | `sub_3D5E6` | `0x2f` | 1 | 4 |  |  |
| `0x3d615` | `sub_3D615` | `0x28` | 0 | 3 | +root |  |
| `0x3d63d` | `sub_3D63D` | `0x16` | 1 | 2 |  |  |
| `0x3d653` | `sub_3D653` | `0x1f` | 0 | 1 | +root |  |
| `0x3d672` | `sub_3D672` | `0x15` | 0 | 1 | +root |  |
| `0x3d687` | `sub_3D687` | `0xe2` | 0 | 0 | +root |  |
| `0x3d769` | `sub_3D769` | `0x50` | 0 | 0 | +root |  |
| `0x3d7b9` | `sub_3D7B9` | `0x26` | 0 | 0 | +root |  |
| `0x3d7df` | `sub_3D7DF` | `0x41` | 0 | 0 | +root |  |
| `0x3d830` | `sub_3D830` | `0x22` | 0 | 0 | +root |  |
| `0x3d852` | `sub_3D852` | `0x7a` | 0 | 0 | +root |  |
| `0x3d8cc` | `sub_3D8CC` | `0x2d` | 2 | 0 |  |  |
| `0x3d8f9` | `sub_3D8F9` | `0x2a` | 2 | 1 |  |  |
| `0x3d923` | `sub_3D923` | `0xc` | 0 | 1 | +root |  |
| `0x3d92f` | `sub_3D92F` | `0x47` | 0 | 1 | +root |  |
| `0x3d976` | `sub_3D976` | `0x15` | 0 | 2 | +root |  |
| `0x3d98b` | `sub_3D98B` | `0x3d` | 0 | 1 | +root |  |
| `0x3d9c8` | `sub_3D9C8` | `0x19` | 0 | 1 | +root |  |
| `0x3d9e1` | `sub_3D9E1` | `0x12` | 0 | 0 | +root |  |
| `0x3d9f3` | `sub_3D9F3` | `0x28` | 0 | 3 | +root |  |
| `0x3da1b` | `sub_3DA1B` | `0x28` | 0 | 3 | +root |  |
| `0x3da43` | `sub_3DA43` | `0x3e` | 0 | 0 | +root |  |
| `0x3da81` | `sub_3DA81` | `0x45` | 0 | 2 | +root |  |
| `0x3dac6` | `sub_3DAC6` | `0x2d` | 0 | 1 | +root |  |
| `0x3daf3` | `sub_3DAF3` | `0x20` | 0 | 0 | +root |  |
| `0x3db13` | `sub_3DB13` | `0x20` | 0 | 0 | +root |  |
| `0x3db33` | `sub_3DB33` | `0x20` | 0 | 0 | +root |  |
| `0x3db53` | `sub_3DB53` | `0x20` | 0 | 0 | +root |  |
| `0x3db73` | `sub_3DB73` | `0x20` | 0 | 0 | +root |  |
| `0x3db93` | `sub_3DB93` | `0x26` | 0 | 1 | +root |  |
| `0x3dbb9` | `sub_3DBB9` | `0x20` | 0 | 0 | +root |  |
| `0x3dbd9` | `sub_3DBD9` | `0x20` | 0 | 0 | +root |  |
| `0x3dbf9` | `sub_3DBF9` | `0x20` | 0 | 0 | +root |  |
| `0x3dc19` | `sub_3DC19` | `0x20` | 0 | 0 | +root |  |
| `0x3dc39` | `sub_3DC39` | `0x20` | 0 | 0 | +root |  |
| `0x3dc59` | `sub_3DC59` | `0x20` | 0 | 0 | +root |  |
| `0x3dc79` | `sub_3DC79` | `0x20` | 0 | 0 | +root |  |
| `0x3dc99` | `sub_3DC99` | `0x20` | 0 | 0 | +root |  |
| `0x3dcb9` | `sub_3DCB9` | `0x20` | 0 | 0 | +root |  |
| `0x3dcd9` | `sub_3DCD9` | `0x20` | 0 | 0 | +root |  |
| `0x3dcf9` | `sub_3DCF9` | `0x26` | 0 | 1 | +root |  |
| `0x3dd1f` | `sub_3DD1F` | `0x26` | 0 | 1 | +root |  |
| `0x3dd45` | `sub_3DD45` | `0x37` | 0 | 1 | +root |  |
| `0x3dd7c` | `sub_3DD7C` | `0x20` | 0 | 0 | +root |  |
| `0x3dd9c` | `sub_3DD9C` | `0x39` | 0 | 0 | +root |  |
| `0x3ddd5` | `sub_3DDD5` | `0x26` | 0 | 1 | +root |  |
| `0x3ddfb` | `sub_3DDFB` | `0x20` | 0 | 0 | +root |  |
| `0x3de1b` | `sub_3DE1B` | `0x20` | 0 | 0 | +root |  |
| `0x3de3b` | `sub_3DE3B` | `0x20` | 0 | 0 | +root |  |
| `0x3de5b` | `sub_3DE5B` | `0x20` | 0 | 0 | +root |  |
| `0x3de7b` | `sub_3DE7B` | `0x20` | 0 | 0 | +root |  |
| `0x3de9b` | `sub_3DE9B` | `0x20` | 0 | 0 | +root |  |
| `0x3debb` | `sub_3DEBB` | `0x20` | 0 | 0 | +root |  |
| `0x3dedb` | `sub_3DEDB` | `0x20` | 0 | 0 | +root |  |
| `0x3defb` | `sub_3DEFB` | `0x20` | 0 | 0 | +root |  |
| `0x3df1b` | `sub_3DF1B` | `0x20` | 0 | 0 | +root |  |
| `0x3df3b` | `sub_3DF3B` | `0x20` | 0 | 0 | +root |  |
| `0x3df5b` | `sub_3DF5B` | `0x20` | 0 | 0 | +root |  |
| `0x3df7b` | `sub_3DF7B` | `0x20` | 0 | 0 | +root |  |
| `0x3df9b` | `sub_3DF9B` | `0x20` | 0 | 0 | +root |  |
| `0x3dfbb` | `sub_3DFBB` | `0x26` | 0 | 1 | +root |  |
| `0x3dfe1` | `sub_3DFE1` | `0x20` | 0 | 0 | +root |  |
| `0x3e001` | `sub_3E001` | `0x26` | 0 | 1 | +root |  |
| `0x3e027` | `sub_3E027` | `0x20` | 0 | 0 | +root |  |
| `0x3e047` | `sub_3E047` | `0x20` | 0 | 0 | +root |  |
| `0x3e067` | `sub_3E067` | `0x20` | 0 | 0 | +root |  |
| `0x3e087` | `sub_3E087` | `0x20` | 0 | 0 | +root |  |
| `0x3e0a7` | `sub_3E0A7` | `0x20` | 0 | 0 | +root |  |
| `0x3e0c7` | `sub_3E0C7` | `0x20` | 0 | 0 | +root |  |
| `0x3e0e7` | `sub_3E0E7` | `0x20` | 0 | 0 | +root |  |
| `0x3e107` | `sub_3E107` | `0x20` | 0 | 0 | +root |  |
| `0x3e127` | `sub_3E127` | `0x20` | 0 | 0 | +root |  |
| `0x3e147` | `sub_3E147` | `0x20` | 0 | 0 | +root |  |
| `0x3e167` | `sub_3E167` | `0x20` | 0 | 0 | +root |  |
| `0x3e187` | `sub_3E187` | `0x20` | 0 | 0 | +root |  |
| `0x3e1a7` | `sub_3E1A7` | `0x20` | 0 | 0 | +root |  |
| `0x3e1c7` | `sub_3E1C7` | `0x20` | 0 | 0 | +root |  |
| `0x3e1e7` | `sub_3E1E7` | `0x20` | 0 | 0 | +root |  |
| `0x3e207` | `sub_3E207` | `0x20` | 0 | 0 | +root |  |
| `0x3e227` | `sub_3E227` | `0x20` | 0 | 0 | +root |  |
| `0x3e247` | `sub_3E247` | `0x20` | 0 | 0 | +root |  |
| `0x3e267` | `sub_3E267` | `0x20` | 0 | 0 | +root |  |
| `0x3e287` | `sub_3E287` | `0x20` | 0 | 0 | +root |  |
| `0x3e2a7` | `sub_3E2A7` | `0x20` | 0 | 0 | +root |  |
| `0x3e2c7` | `sub_3E2C7` | `0x20` | 0 | 0 | +root |  |
| `0x3e2e7` | `sub_3E2E7` | `0x20` | 0 | 0 | +root |  |
| `0x3e307` | `sub_3E307` | `0x20` | 0 | 0 | +root |  |
| `0x3e327` | `sub_3E327` | `0x20` | 0 | 0 | +root |  |
| `0x3e347` | `sub_3E347` | `0x20` | 0 | 0 | +root |  |
| `0x3e367` | `sub_3E367` | `0x20` | 0 | 0 | +root |  |
| `0x3e387` | `sub_3E387` | `0x20` | 0 | 0 | +root |  |
| `0x3e3a7` | `sub_3E3A7` | `0x20` | 0 | 0 | +root |  |
| `0x3e3c7` | `sub_3E3C7` | `0x20` | 0 | 0 | +root |  |
| `0x3e3e7` | `sub_3E3E7` | `0x20` | 0 | 0 | +root |  |
| `0x3e407` | `sub_3E407` | `0x20` | 0 | 0 | +root |  |
| `0x3e427` | `sub_3E427` | `0x20` | 0 | 0 | +root |  |
| `0x3e447` | `sub_3E447` | `0x20` | 0 | 0 | +root |  |
| `0x3e467` | `sub_3E467` | `0x20` | 0 | 0 | +root |  |
| `0x3e487` | `sub_3E487` | `0x20` | 0 | 0 | +root |  |
| `0x3e4a7` | `sub_3E4A7` | `0x20` | 0 | 0 | +root |  |
| `0x3e4c7` | `sub_3E4C7` | `0x2e` | 0 | 0 | +root |  |
| `0x3e4f5` | `sub_3E4F5` | `0x2e` | 0 | 0 | +root |  |
| `0x3e523` | `sub_3E523` | `0x2e` | 0 | 0 | +root |  |
| `0x3e551` | `sub_3E551` | `0x2e` | 0 | 0 | +root |  |
| `0x3e57f` | `sub_3E57F` | `0x2e` | 0 | 0 | +root |  |
| `0x3e5ad` | `sub_3E5AD` | `0x2e` | 0 | 0 | +root |  |
| `0x3e5db` | `sub_3E5DB` | `0x2e` | 0 | 0 | +root |  |
| `0x3e609` | `sub_3E609` | `0x2e` | 0 | 0 | +root |  |
| `0x3e637` | `sub_3E637` | `0x26` | 0 | 0 | +root |  |
| `0x3e65d` | `sub_3E65D` | `0x26` | 0 | 0 | +root |  |
| `0x3e683` | `sub_3E683` | `0x26` | 0 | 0 | +root |  |
| `0x3e6a9` | `sub_3E6A9` | `0x26` | 0 | 0 | +root |  |
| `0x3e6cf` | `sub_3E6CF` | `0x26` | 0 | 0 | +root |  |
| `0x3e6f5` | `sub_3E6F5` | `0x26` | 0 | 0 | +root |  |
| `0x3e71b` | `sub_3E71B` | `0x26` | 0 | 0 | +root |  |
| `0x3e741` | `sub_3E741` | `0x26` | 0 | 0 | +root |  |
| `0x3e767` | `sub_3E767` | `0x26` | 0 | 0 | +root |  |
| `0x3e78d` | `sub_3E78D` | `0x26` | 0 | 0 | +root |  |
| `0x3e7b3` | `sub_3E7B3` | `0x26` | 0 | 0 | +root |  |
| `0x3e7d9` | `sub_3E7D9` | `0x26` | 0 | 0 | +root |  |
| `0x3e7ff` | `sub_3E7FF` | `0x26` | 0 | 0 | +root |  |
| `0x3e825` | `sub_3E825` | `0x26` | 0 | 0 | +root |  |
| `0x3e84b` | `sub_3E84B` | `0x26` | 0 | 0 | +root |  |
| `0x3e871` | `sub_3E871` | `0x26` | 0 | 0 | +root |  |
| `0x3e897` | `sub_3E897` | `0x26` | 0 | 0 | +root |  |
| `0x3e8bd` | `sub_3E8BD` | `0x46` | 1 | 0 |  |  |
| `0x3e903` | `sub_3E903` | `0x49` | 0 | 1 | +root |  |
| `0x3e94c` | `sub_3E94C` | `0x32` | 0 | 0 | +root |  |
| `0x3e97e` | `sub_3E97E` | `0x52` | 1 | 0 |  |  |
| `0x3e9d0` | `sub_3E9D0` | `0x49` | 0 | 1 | +root |  |
| `0x3ea19` | `sub_3EA19` | `0x4b` | 0 | 1 | +root |  |
| `0x3ea64` | `sub_3EA64` | `0x66` | 0 | 2 | +root |  |
| `0x3eaca` | `sub_3EACA` | `0x39` | 16 | 0 |  |  |
| `0x3eb03` | `sub_3EB03` | `0x11` | 0 | 1 | +root |  |
| `0x3eb14` | `sub_3EB14` | `0x12` | 0 | 1 | +root |  |
| `0x3eb26` | `sub_3EB26` | `0x12` | 0 | 1 | +root |  |
| `0x3eb38` | `sub_3EB38` | `0x12` | 0 | 1 | +root |  |
| `0x3eb4a` | `sub_3EB4A` | `0x12` | 0 | 1 | +root |  |
| `0x3eb5c` | `sub_3EB5C` | `0x12` | 0 | 1 | +root |  |
| `0x3eb6e` | `sub_3EB6E` | `0x12` | 0 | 1 | +root |  |
| `0x3eb80` | `sub_3EB80` | `0x12` | 0 | 1 | +root |  |
| `0x3eb92` | `sub_3EB92` | `0x12` | 0 | 1 | +root |  |
| `0x3eba4` | `sub_3EBA4` | `0x12` | 0 | 1 | +root |  |
| `0x3ebb6` | `sub_3EBB6` | `0x12` | 0 | 1 | +root |  |
| `0x3ebc8` | `sub_3EBC8` | `0x12` | 0 | 1 | +root |  |
| `0x3ebda` | `sub_3EBDA` | `0x12` | 0 | 1 | +root |  |
| `0x3ebec` | `sub_3EBEC` | `0x12` | 0 | 1 | +root |  |
| `0x3ebfe` | `sub_3EBFE` | `0x12` | 0 | 1 | +root |  |
| `0x3ec10` | `sub_3EC10` | `0x12` | 0 | 1 | +root |  |
| `0x3ec22` | `sub_3EC22` | `0x39` | 16 | 0 |  |  |
| `0x3ec5b` | `sub_3EC5B` | `0x11` | 0 | 1 | +root |  |
| `0x3ec6c` | `sub_3EC6C` | `0x12` | 0 | 1 | +root |  |
| `0x3ec7e` | `sub_3EC7E` | `0x12` | 0 | 1 | +root |  |
| `0x3ec90` | `sub_3EC90` | `0x12` | 0 | 1 | +root |  |
| `0x3eca2` | `sub_3ECA2` | `0x12` | 0 | 1 | +root |  |
| `0x3ecb4` | `sub_3ECB4` | `0x12` | 0 | 1 | +root |  |
| `0x3ecc6` | `sub_3ECC6` | `0x12` | 0 | 1 | +root |  |
| `0x3ecd8` | `sub_3ECD8` | `0x12` | 0 | 1 | +root |  |
| `0x3ecea` | `sub_3ECEA` | `0x12` | 0 | 1 | +root |  |
| `0x3ecfc` | `sub_3ECFC` | `0x12` | 0 | 1 | +root |  |
| `0x3ed0e` | `sub_3ED0E` | `0x12` | 0 | 1 | +root |  |
| `0x3ed20` | `sub_3ED20` | `0x12` | 0 | 1 | +root |  |
| `0x3ed32` | `sub_3ED32` | `0x12` | 0 | 1 | +root |  |
| `0x3ed44` | `sub_3ED44` | `0x12` | 0 | 1 | +root |  |
| `0x3ed56` | `sub_3ED56` | `0x12` | 0 | 1 | +root |  |
| `0x3ed68` | `sub_3ED68` | `0x12` | 0 | 1 | +root |  |
| `0x3ed7a` | `sub_3ED7A` | `0x3e` | 1 | 0 |  |  |
| `0x3edb8` | `sub_3EDB8` | `0x2b` | 26 | 1 |  |  |
| `0x3ede3` | `sub_3EDE3` | `0x10` | 0 | 1 | +root |  |
| `0x3edf3` | `sub_3EDF3` | `0x10` | 0 | 1 | +root |  |
| `0x3ee03` | `sub_3EE03` | `0x10` | 0 | 1 | +root |  |
| `0x3ee13` | `sub_3EE13` | `0x10` | 0 | 1 | +root |  |
| `0x3ee23` | `sub_3EE23` | `0x10` | 0 | 1 | +root |  |
| `0x3ee33` | `sub_3EE33` | `0x10` | 0 | 1 | +root |  |
| `0x3ee43` | `sub_3EE43` | `0x10` | 0 | 1 | +root |  |
| `0x3ee53` | `sub_3EE53` | `0x10` | 0 | 1 | +root |  |
| `0x3ee63` | `sub_3EE63` | `0x10` | 0 | 1 | +root |  |
| `0x3ee73` | `sub_3EE73` | `0x10` | 0 | 1 | +root |  |
| `0x3ee83` | `sub_3EE83` | `0x10` | 0 | 1 | +root |  |
| `0x3ee93` | `sub_3EE93` | `0x10` | 0 | 1 | +root |  |
| `0x3eea3` | `sub_3EEA3` | `0x10` | 0 | 1 | +root |  |
| `0x3eeb3` | `sub_3EEB3` | `0x10` | 0 | 1 | +root |  |
| `0x3eec3` | `sub_3EEC3` | `0x10` | 0 | 1 | +root |  |
| `0x3eed3` | `sub_3EED3` | `0x10` | 0 | 1 | +root |  |
| `0x3eee3` | `sub_3EEE3` | `0x10` | 0 | 1 | +root |  |
| `0x3eef3` | `sub_3EEF3` | `0x10` | 0 | 1 | +root |  |
| `0x3ef03` | `sub_3EF03` | `0x10` | 0 | 1 | +root |  |
| `0x3ef13` | `sub_3EF13` | `0x10` | 0 | 1 | +root |  |
| `0x3ef23` | `sub_3EF23` | `0x10` | 0 | 1 | +root |  |
| `0x3ef33` | `sub_3EF33` | `0x10` | 0 | 1 | +root |  |
| `0x3ef43` | `sub_3EF43` | `0x10` | 0 | 1 | +root |  |
| `0x3ef53` | `sub_3EF53` | `0x10` | 0 | 1 | +root |  |
| `0x3ef63` | `sub_3EF63` | `0x10` | 0 | 1 | +root |  |
| `0x3ef73` | `sub_3EF73` | `0x10` | 0 | 1 | +root |  |
| `0x3ef83` | `sub_3EF83` | `0xe` | 0 | 0 | +root |  |
| `0x3ef91` | `sub_3EF91` | `0xe` | 0 | 0 | +root |  |
| `0x3ef9f` | `sub_3EF9F` | `0xe` | 0 | 0 | +root |  |
| `0x3efad` | `sub_3EFAD` | `0xe` | 0 | 0 | +root |  |
| `0x3efbb` | `sub_3EFBB` | `0xe` | 0 | 0 | +root |  |
| `0x3efc9` | `sub_3EFC9` | `0xe` | 0 | 0 | +root |  |
| `0x3efd7` | `sub_3EFD7` | `0xe` | 0 | 0 | +root |  |
| `0x3efe5` | `sub_3EFE5` | `0xe` | 0 | 0 | +root |  |
| `0x3eff3` | `sub_3EFF3` | `0xe` | 0 | 0 | +root |  |
| `0x3f001` | `sub_3F001` | `0xe` | 0 | 0 | +root |  |
| `0x3f00f` | `sub_3F00F` | `0xe` | 0 | 0 | +root |  |
| `0x3f01d` | `sub_3F01D` | `0xe` | 0 | 0 | +root |  |
| `0x3f02b` | `sub_3F02B` | `0xe` | 0 | 0 | +root |  |
| `0x3f039` | `sub_3F039` | `0x3c` | 2 | 1 | EINRLC |  |
| `0x3f075` | `sub_3F075` | `0x1b` | 4 | 1 | EINRLC |  |
| `0x3f090` | `sub_3F090` | `0x1c` | 2 | 1 | EINRLC |  |
| `0x3f0ac` | `sub_3F0AC` | `0x287` | 6 | 2 | EINRLC |  |
| `0x3f333` | `sub_3F333` | `0x4a` | 9 | 1 | EINRLC |  |
| `0x3f37d` | `sub_3F37D` | `0xbe` | 5 | 4 | EINRLC |  |
| `0x3f43b` | `sub_3F43B` | `0x2d` | 1 | 1 | EINRLC |  |
| `0x3f468` | `sub_3F468` | `0xac` | 3 | 1 | EINRLC | Metadata voice/zone resolver: uses sections 7-14 to select zone/voice descriptor by program/key. |
| `0x3f514` | `sub_3F514` | `0x5b` | 1 | 2 | EINRLC |  |
| `0x3f56f` | `sub_3F56F` | `0x83` | 4 | 0 |  | Find 16-byte sample record in section 16 by key/velocity, starting from section 15 offset table. |
| `0x3f5f2` | `sub_3F5F2` | `0x191` | 1 | 3 | EINRLC |  |
| `0x3f783` | `sub_3F783` | `0x196` | 1 | 11 | EINRLC |  |
| `0x3f919` | `sub_3F919` | `0x4f` | 0 | 0 | +root |  |
| `0x3f968` | `sub_3F968` | `0x2b` | 0 | 0 | +root |  |
| `0x3f993` | `sub_3F993` | `0x2c` | 0 | 0 | +root |  |
| `0x3f9bf` | `sub_3F9BF` | `0x3b` | 0 | 0 | +root |  |
| `0x3f9fa` | `sub_3F9FA` | `0x2c` | 0 | 0 | +root |  |
| `0x3fa26` | `sub_3FA26` | `0x31` | 0 | 0 | +root |  |
| `0x3fa57` | `sub_3FA57` | `0x15` | 0 | 0 | +root |  |
| `0x3fa6c` | `sub_3FA6C` | `0x26` | 0 | 0 | +root |  |
| `0x3fa92` | `sub_3FA92` | `0x44` | 0 | 1 | +root |  |
| `0x3fad6` | `sub_3FAD6` | `0x15` | 0 | 0 | +root |  |
| `0x3faeb` | `sub_3FAEB` | `0x24` | 0 | 0 | +root |  |
| `0x3fb0f` | `sub_3FB0F` | `0x24` | 0 | 0 | +root |  |
| `0x3fb33` | `sub_3FB33` | `0x24` | 0 | 0 | +root |  |
| `0x3fb57` | `sub_3FB57` | `0x24` | 0 | 0 | +root |  |
| `0x3fb7b` | `sub_3FB7B` | `0x24` | 0 | 0 | +root |  |
| `0x3fb9f` | `sub_3FB9F` | `0x4d` | 0 | 1 | +root |  |
| `0x3fbec` | `sub_3FBEC` | `0x62` | 0 | 1 | +root |  |
| `0x3fc4e` | `sub_3FC4E` | `0x5e` | 0 | 0 | +root |  |
| `0x3fcac` | `sub_3FCAC` | `0x1e` | 0 | 0 | +root |  |
| `0x3fcca` | `sub_3FCCA` | `0x3d` | 2 | 2 |  |  |
| `0x3fd07` | `sub_3FD07` | `0x3d` | 0 | 1 | +root |  |
| `0x3fd44` | `sub_3FD44` | `0x3d` | 0 | 1 | +root |  |
| `0x3fd81` | `sub_3FD81` | `0x3b` | 20 | 1 |  |  |
| `0x3fdbc` | `sub_3FDBC` | `0x6e` | 0 | 3 | +root |  |
| `0x3fe2a` | `sub_3FE2A` | `0x7e` | 0 | 3 | +root |  |
| `0x3fea8` | `sub_3FEA8` | `0x9c` | 0 | 4 | +root |  |
| `0x3ff44` | `sub_3FF44` | `0x10` | 0 | 1 | +root |  |
| `0x3ff54` | `sub_3FF54` | `0x10` | 0 | 1 | +root |  |
| `0x3ff64` | `sub_3FF64` | `0x10` | 0 | 1 | +root |  |
| `0x3ff74` | `sub_3FF74` | `0x10` | 0 | 1 | +root |  |
| `0x3ff84` | `sub_3FF84` | `0x10` | 0 | 1 | +root |  |
| `0x3ff94` | `sub_3FF94` | `0x10` | 0 | 1 | +root |  |
| `0x3ffa4` | `sub_3FFA4` | `0x10` | 0 | 1 | +root |  |
| `0x3ffb4` | `sub_3FFB4` | `0x10` | 0 | 1 | +root |  |
| `0x3ffc4` | `sub_3FFC4` | `0x10` | 0 | 1 | +root |  |
| `0x3ffd4` | `sub_3FFD4` | `0x10` | 0 | 1 | +root |  |
| `0x3ffe4` | `sub_3FFE4` | `0x10` | 0 | 1 | +root |  |
| `0x3fff4` | `sub_3FFF4` | `0x10` | 0 | 1 | +root |  |
| `0x40004` | `sub_40004` | `0x10` | 0 | 1 | +root |  |
| `0x40014` | `sub_40014` | `0xf` | 0 | 1 | +root |  |
| `0x40023` | `sub_40023` | `0x10` | 0 | 1 | +root |  |
| `0x40033` | `sub_40033` | `0x10` | 0 | 1 | +root |  |
| `0x40043` | `sub_40043` | `0x10` | 0 | 1 | +root |  |
| `0x40053` | `sub_40053` | `0x10` | 0 | 1 | +root |  |
| `0x40063` | `sub_40063` | `0x10` | 0 | 1 | +root |  |
| `0xf5180` | `DriverEntry` | `0x38` | 0 | 1 | E+root | DriverEntry: PcInitializeAdapterDriver, hooks IRP_MJ_INTERNAL_DEVICE_CONTROL (+0x70) and DriverUnload (+0x34), saves old handlers in dword_57340/dword_57344. |
