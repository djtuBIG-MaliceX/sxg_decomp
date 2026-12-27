# Platform and 32-bit worker architecture

## Goal

`sxg_original_play` executes the original 32-bit `sxgxgwdm.sys` WDM image and
`sxg_vst_play` hosts the 32-bit `S-YXG50.dll` VST. Both are x86 Windows images,
so they cannot run directly in a 64-bit process. The player CLIs are therefore
split into a thin launcher and an optional 32-bit worker helper:

| Build | `sxg_original_play` / `sxg_vst_play` | Worker helpers |
|---|---|---|
| Windows x86 | standalone in-process players | `sxg_original_worker.exe`, `sxg_vst_worker.exe` |
| Windows x64 | 64-bit launchers using the worker protocol | 32-bit Windows `sxg_original_worker.exe`, `sxg_vst_worker.exe` |
| Windows ARM64 | not built (x86-only original/VST hooks) | not built |
| Linux x86 | standalone 32-bit ELF players | native 32-bit ELF `sxg_original_worker`, `sxg_vst_worker` |
| Linux x64 | 64-bit ELF launchers using the worker protocol | native 32-bit ELF `sxg_original_worker`, `sxg_vst_worker` |
| Linux ARMv7 (armhf) | not built (x86-only original/VST hooks) | not built |
| Linux ARM64 (AArch64) | not built (x86-only original/VST hooks) | not built |
| macOS x64 (Intel) | not built (no x86 driver/VST hooks on macOS) | not built |
| macOS ARM64 | not built (no x86 driver/VST hooks on macOS) | not built |

The worker split preserves standalone 32-bit builds: a 32-bit player keeps the
original in-process engine path and needs no helper. A 64-bit or cross-build
launcher speaks the same binary protocol to the helper. The portable native
CLI tools and CLAP plugin support both Intel macOS x64 and Apple Silicon macOS
ARM64; Apple Silicon uses the high-address PVL/SG arena path.

On 32-bit Windows, `sxg_original_play` and `sxg_original_worker` also accept
the Win9x LE VxD `Sxgxgknl.vxd` through the unchanged `--driver`/worker
argument. The factory selects PE (WDM) or LE (VxD) from the image signature;
32-bit Linux and other non-32-bit-Windows builds report
`VxD playback requires 32-bit Windows`. See
[`SXG_ORIGINAL_VXD_MAP.md`](../xg9x/SXG_ORIGINAL_VXD_MAP.md) for the VxD
entrypoint map.

## Worker protocol

The helper is launched with fixed positional arguments:

- Original worker: `driver meta wave rate polyphony cpu_limit reverb chorus variation`
- VST worker: `vst_dll rate block_frames polyphony`

The original worker accepts four optional trailing arguments for PVL/SG
composition: `pvl sg pvl_driver sg_driver` (`pvl`/`sg` are `0` or `1`). The
64-bit launcher resolves `config.ini` — including `[original] driver` and the
shared `meta_bank`/`wave_bank` defaults, which remain the compatible 4 MB
`sxgbin41.tbl`/`sxgwave4.tbl` pair — and passes the resolved driver, metadata,
wave, plugin arguments, and CLI overrides to the worker; older 9-argument
worker invocations remain valid and default to base XG playback. PVL/SG
plugin engines are compiled for 32-bit Windows workers only; other workers
ignore the plugin arguments and keep the base engine path.

After initialization, the worker writes one status byte to stdout (`0` ok,
`1` error followed by a little-endian `u32` length and UTF-8 message). Commands
are framed over stdin/stdout:

| Command | Payload | Response |
|---|---|---|
| `1` event | `i32 delta_frames`, `u32 length`, MIDI/SysEx bytes | status |
| `2` render | `u32 frames` | status, then `frames * 2` little-endian `int16_t` samples |
| `3` close | none | status, then exit |

The WDM helper delivers every event at block start; the VST helper feeds
events to the next `processReplacing` call with their delta frames. All
diagnostics go to stderr so stdout remains binary-clean. On Windows the worker
sets stdin/stdout to binary mode.

The launcher searches for helpers in `SYXG50_WORKER`, `SYXG50_WORKER_DIR`,
beside the executable and its ancestors, `worker/`, `driver/`, `native/bin/`,
and local build output directories (`build-win32/original/Release`,
`build-linux-x86/original/Release`, etc.). On Windows the helper name gets an
`.exe` suffix; on Linux the native ELF helper name is used as-is.

## Native Linux execution (no Wine)

Linux does not rely on Wine. The 32-bit Linux helper is a normal i386 ELF
process that maps and executes the original x86 Windows PE images directly:

- **Original WDM driver:** `sxg_driver.cpp` maps the PE sections, applies base
  relocations, patches the import table to local shim functions, installs the
  driver's CPU/MMX probe overrides, and calls command dispatch through a
  GCC naked x86 thunk. Memory allocation uses `mmap` (`sxg_win_compat.hpp`),
  and the original driver's CPU probe toggling `EFLAGS.AC` is handled with a
  SIGBUS `ucontext` handler that clears AC and retries the instruction. The
  driver is loaded with `mmap(MAP_FIXED_NOREPLACE)` at its preferred 0x10000
  base when available, with relocation fallback.
- **VST DLL:** `sxg_linux_pe.cpp` implements the small PE loader needed for
  `S-YXG50.dll`: section mapping, base relocations, import-table patching,
  export lookup for `main`, and a `DllMain` call. A minimal PE/TEB FS segment
  is installed with `set_thread_area` so Windows CodeView/SEH prologues that
  read `FS:[0]` work. The import shims cover the KERNEL32 file/environment/
  heap/TLS/string APIs and the USER32/GDI32/registry/version/WinMM stubs used
  by the headless VST path. Wide strings use UTF-16 (`uint16_t`), matching the
  Windows ABI rather than Linux's 4-byte `wchar_t`.
- ROM/data paths: the DLL looks for `SXGBIN41.TBL`, `SXGWAVE4.TBL`, and
  `syxgvst.ini` under its hardcoded Windows install directory. On Linux the
  file shim resolves missing Windows paths to case-insensitive matches in the
  current directory, `SYXG50_DATA_DIR`, or the directory containing the
  loaded VST DLL. The normal repo files `sxgbin41.tbl`/`sxgwave4.tbl` are
  therefore found without Wine path mapping.

The native Linux 32-bit worker and 64-bit launcher were checked against the
Windows 32-bit original/VST renders for `AB_Legacy.MID` (10 s, 44100 Hz,
block 512, poly 512); both outputs were byte-identical to the Windows renders.

## Building 32-bit Linux targets

```bash
sudo dpkg --add-architecture i386
sudo apt-get update
sudo apt-get install -y cmake ninja-build g++ g++-multilib pkg-config \
  libasound2-dev:i386

PKG_CONFIG_LIBDIR=/usr/lib/i386-linux-gnu/pkgconfig \
cmake -S . -B build-linux-x86 -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_CXX_FLAGS=-m32 -DCMAKE_EXE_LINKER_FLAGS=-m32 -DSXG_BUILD_TESTS=OFF
cmake --build build-linux-x86 --parallel
```

This builds the 32-bit standalone players and native 32-bit ELF workers
(plus the portable native tools when their 32-bit dependencies are present).
The 64-bit Linux build produces launchers that consume those workers; in a
packaged archive they live under `worker/`.

## Building Windows ARM64 targets

Windows ARM64 builds the portable native CLI tools, CLAP plugin, and tests
only. Use the Visual Studio ARM64 toolchain on an Arm64 Windows host (or a
cross-configured Visual Studio installation) and disable the native VST2
wrapper to match the CI artifact:

```powershell
cmake -S . -B build-win-arm64 -A ARM64 -DSXG_BUILD_TESTS=ON -DSXG_BUILD_VST2=OFF
cmake --build build-win-arm64 --config Release --parallel
ctest --test-dir build-win-arm64 -C Release --output-on-failure
```

The root `CMakeLists.txt` skips the x86-only `original/` driver/VST hooks on
ARM64, and `native/sxg_low_arena.hpp` provides the Windows ARM64 low-stack
trampoline used by the portable PVL engine. Nightly CI runs this on the
`windows-11-arm` runner and publishes `sxg_decomp-windows-arm64.zip`.

## Cross-building Linux ARM targets

The original/VST host and worker targets map and execute x86 Windows images,
so the root `CMakeLists.txt` skips `original/` on non-x86 architectures. ARM
Linux builds produce the portable native CLI tools and CLAP plugin only.
Cross-compilation toolchain files for Debian/Ubuntu cross packages live in
`cmake/toolchains/`:

- `linux-armv7.cmake` — 32-bit ARMv7 hard-float (`armhf`)
- `linux-aarch64.cmake` — 64-bit ARM (`AArch64`)

```bash
sudo dpkg --add-architecture arm64
sudo apt-get install -y gcc-aarch64-linux-gnu g++-aarch64-linux-gnu \
  libasound2-dev:arm64

PKG_CONFIG_LIBDIR=/usr/lib/aarch64-linux-gnu/pkgconfig:/usr/share/pkgconfig \
cmake -S . -B build-linux-arm64 -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/linux-aarch64.cmake \
  -DSXG_BUILD_TESTS=OFF
cmake --build build-linux-arm64 --target sxg_native_play sxg_native_tool sxg_plugin_clap --parallel
```

ARMv7 is the same with `armhf`, `gcc-arm-linux-gnueabihf`,
`g++-arm-linux-gnueabihf`, `libasound2-dev:armhf`,
`/usr/lib/arm-linux-gnueabihf/pkgconfig`, and
`cmake/toolchains/linux-armv7.cmake`. On Ubuntu amd64 hosts, add the
`ports.ubuntu.com/ubuntu-ports` source for the target architecture (the
nightly workflow configures this automatically). No emulator is configured:
the nightly CI jobs run on `ubuntu-24.04`, use Ubuntu ports multiarch packages
for the target ALSA headers, cross-compile the native tools and CLAP plugin
with tests disabled, and verify the produced ELF architectures.

## Audio/MIDI device selection

`sxg_audio.cpp` enumerates non-null stereo output devices using the same
filtered ordering for both listing and opening:

- WinMM WaveOut: filtered `waveOutGetDevCaps` list; selection opens the raw
  device id.
- CoreAudio/AudioQueue: filtered output device list; selection sets
  `kAudioQueueProperty_CurrentDevice` from the device UID.
- ALSA: hints with the reference route-device skip rules; `default` is listed
  first; PCM names (`pulse`, `jack`, etc.) remain selectable where ALSA exposes
  them. `--backend pulse` / `--backend jack` map to the corresponding ALSA PCM
  plugins while retaining the normal `alsa` backend.
- `AudioDeviceInfo.id` carries the platform selector.

`sxg_native_play`, `sxg_original_play`, and `sxg_vst_play` expose
`--list-devices` (audio outputs + MIDI inputs) and `--midi-device N`.
`sxg_native_play` additionally supports `--audio-device N|NAME` (0-based list
index or name/id substring), resolving the choice through the shared backend
before opening audio.
