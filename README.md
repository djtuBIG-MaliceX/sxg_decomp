# Reverse engineering the S-YXG50/100plus and S-YXG2006LE

### This repo is a work-in-progress and will likely change and break quite often.

This repository documents and reimplements the Yamaha XG SoftSynthesizer
based on a binary analysis of the Windows driver(s) powering it, for the
purpose of enhancement and expansion.

While there will be differences, this is first and foremost a black-box reverse-engineering
effort to recreate XG MIDI playback based on how the original stuff worked, and possibly
enhance how they work without resorting to expensive CPU emulation.  More importantly,
the goal is to bring XG MIDI multiplatform!

## Quick start

Try it on the web here (BYO TBL files): [online demo](https://www.codingchords.com/junk/my_temu_xg)

```bash
## compile
cmake -B build-win32 -A Win32
cmake -B build-win64

cmake --build build-win32 --config Release
cmake --build build-win64 --config Release

# note: below assumes you have the sxgbin41.tbl and sxgwave4.tbl in root of repo.

## show help (eg: if you need to figure out midi inputs or something)
.\build-win64\native\Release\sxg_native_play.exe --help

## Run decompiled native version via CLI
.\build-win64\native\Release\sxg_native_play.exe --block 1024

## Run the Windows XP WDM driver via CLI (standalone 32-bit or 64-bit launcher)
.\build-win32\original\Release\sxg_original_play.exe --block 1024
.\build-win64\original\Release\sxg_original_play.exe --block 1024

## Run the VST plugin version via CLI (standalone 32-bit or 64-bit launcher)
.\build-win32\original\Release\sxg_vst_play.exe --block 1024
.\build-win64\original\Release\sxg_vst_play.exe --block 1024

```

-# Note: 32-bit Windows/Linux builds link the original/VST hosts directly. 64-bit Windows/Linux builds produce launchers that spawn the 32-bit worker helper (`sxg_original_worker` / `sxg_vst_worker`); place the workers beside the executable, under `worker/`, or point `SYXG50_WORKER` at them. See [`docs/10-platform-workers.md`](docs/10-platform-workers.md).

## WebAssembly / browser build

The native engines also build with Emscripten as a memory-only WebAssembly
module for browser rendering (AWM2, SGP2, and the portable PVL/SG plugin
engines; no copyrighted ROM files are included). With the Emscripten SDK active:

```bash
emcmake cmake -S . -B build-emscripten -G Ninja -DCMAKE_BUILD_TYPE=Release -DSXG_BUILD_TESTS=OFF -DSXG_BUILD_CLAP=OFF
cmake --build build-emscripten --parallel
# Serve web/index.html with the generated module beside it:
cp web/index.html build-emscripten/native/
cp build-emscripten/native/sxg_native_wasm.js build-emscripten/native/sxg_native_wasm.wasm build-emscripten/native/
# smoke test the exported ABI without ROM files:
node web/smoke_test.js build-emscripten/native/sxg_native_wasm.js
```

 Open the page over HTTP(S) (for example `python -m http.server` in that
directory), select your local metadata/wave-bank files (`.tbl`, `.bin`,
`.dec`, `.upcm`, or variant `.bsm`/`.smp` banks) and a MIDI file, then render
and audition or download the WAV. For SXG-Create-NF big WaveROMs,
 the configuration pane also selects the MU Basic or MU100 Native voice map
 (or keeps the MAP2 appendix default).

Web MIDI real-time playback is also supported: enable Web MIDI,
select an input port, and start live playback; 512-frame blocks are rendered by
`sxg_wasm_live_*` and streamed through an AudioWorklet (ScriptProcessor
fallback). On wasm32 the PVL/SG arenas are allocated from the wasm heap and the
scalar PVL core uses explicit floor conversion because Emscripten's fenv has no
dynamic rounding mode, so it might run slower than usual.

Large variant banks (for example VampireXG `Vampire.bin` + ~1.44 GB
`Vampire.bsm`) are supported in the wasm32 build using the default 2 GiB memory
limit: `web/index.html` streams the selected wave file into wasm memory in
16 MiB chunks and calls `sxg_wasm_create_adopt_with_config`, which takes
ownership of the wasm-heap wave buffer and transforms it in place into the
stage-1 view. The handle frees the adopted buffer on dispose (or on load
failure), so the caller must not free the wave pointer after that call.

## CI builds

[`.github/workflows/nightly.yml`](.github/workflows/nightly.yml) builds and tests the portable native targets on Windows, Linux x86/x64, macOS x64/ARM64, and Emscripten/WebAssembly, per commit to master.

## Reverse-engineering inputs

<strong>NO COPYRIGHTED WAVEROMS OR SYSTEM FILES ARE TO BE COMMITED IN THIS REPO</strong>

The original binaries and wavetable sources are **not** committed to this
repository. Supply them locally in the repository root or otherwise in the same location as
the binary exe/plugin files to run the synth builds.

The files used for the analysis and their SHA-1 hashes are:

| File | SHA-1 | Description |
|---|---|---|
| `sxgxgwdm.sys` | `363baa974141570d1199cb8c3d9d6c784d6c0ec8` | WinXP Driver entrypoint |
| `sxgapi32.dll` | `33cb8524e7eb492cdabedfe934e119301bd0bcdc` | WinXP API helper, don't believe we use this |
| `sxgmacpl.cpl` | `68e9d96f89f230a44e2dbb45f80cc7087bc68035` | Control Panel, we don't use this |
| `sxgtkbar.exe` | `db2d57affa6ba53a6516259f74a0772fa883876e` | System Tray Toolbar, we don't use this |
| `sxgbin21.tbl` | `4b59d9a11a4caa2a9425b3c025541bbe3e6dd4b9` | 2MB Bank metadata |
| `sxgbin41.tbl` | `fe6e1b39c808704fd1a59a6238807bc819d20a11` | 4MB Bank metadata |
| `sxgwave2.tbl` | `08d2f3801b0305a3dad3910f635a2ca816b8be90` | 2MB Bank encrypted WaveROM |
| `sxgwave4.tbl` | `22b0a62d13e013ef7f459b1255ffd079d7b3aac7` | 4MB Bank encrypted WaveROM |
| `sxgmasys.tbl` | `4f1a80094fb96029c449b7f8255040de0c38a4ae` | System file, don't believe we use this |
| `Sxgxgknl.vxd` | `61fa8a000dd4a8e7cf93c981e106d551531418dc` | Win9x VxD base synth engine |
| `Sxgpvknl.vxd` | `538193fc17223ddf3f844c6996a1bd5771769e2c` | Win9x PolyVL (PVL) plugin VxD engine |
| `sxgsgknl.vxd` | `41d8ae86e628f76f9f6bd8beb9a5d61c3c0d516e` | Win9x Speech Generation (SG) plugin VxD engine |
| `sxgma.drv` | `71e87dcbee9d839b040a54aa5305dc15fb0f17ce` | Win9x 16-bit MME ring-3 driver wrapper (analysis only) |
| `sxgxg.dll` | `2750ee28c24ceba45876da4c358661412d58d638` | Win9x 16-bit message/long-event API wrapper (analysis only) |
| `sxgapi.dll` | `f3e690849faa532c96f587e1b4a479b939c9f14d` | Win9x 16-bit `recMessageDrv` bridge (analysis only) |
| `S-YXG50.dll`  | `b0d4b5d45900e860e7911630268e7bb65140277f` | VST version, one of many "patched" versions |
| `S-YXG2006LE.dll` | `66447042c54ce69046986ed17fd4a493f0583830` | S-YXG2006LE / SGP2 VSTi (patched host lock; local only) |
| `SGP2.dll` | `53b1ddebb2614d02eca28c0003961b804553525b` | Original S-YXG2006LE / SGP2 DLL (host-locked) |
| `sxgbnw6l.tbl` | `e7b277c6a7097f04ec94a1e6ce2c6de505be0c4c` | SGP2 `UTG VPRM` metadata |
| `sxgdat6l.tbl` | `7620c53b07f6f528bdd889b70097c14502deef65` | SGP2 encrypted WaveROM |

This list is subject to expand based on ongoing research inputs.

Bot-friendly research dump all located in [`docs/`](docs/README.md).

## Notes

There are most certainly going to be inaccuracies with this reverse-engineered attempt, but there will be best attempts at retaining the overall spirit of what is supposed to be a black-box reverse-engineering of a wonderful MIDI synthesizer.  Find something, say something.

Of course, this repository only exists thanks to significant advancements in AI-assisted development, as well as other resources available over the years:

- [omp](https://github.com/can1357/oh-my-pi) and [opencode console](https://opencode.ai/console/models)
- DeepSeek v4.1 Flash 1214 and Qwen3.8-Flash-Next-oQ6e-Uncensored-mtp
- [REA](https://github.com/morluto/rea) + IDA MCP
- Yamaha Owner's Manuals for DB50XG, PLG100/150-VL, PLG100-SG (English translated)
- [The Beggar's DB-50XG SysEx Guide](http://www.jososoft.dk/yamaha//pdf/Beggar_SysExGuide.pdf)
- Studio4All Yamaha XG Programming [Webpage](https://www.studio4all.de/htmle/frameset090.html)
- [DTM MIDI Reference Material](https://odasan.s48.xrea.com/dtm/) for General MIDI Level 2, GM/GS/XG controller, GS/XG NRPN, GS/XG RPN, and GS System Exclusive tables
- XG Level 1 specification [PDF](https://www.polyphone.io/doc/files/xg_spec.pdf)

Special thanks:

- Soundshock and NightFright2k19 [SXG-Create-NF](https://github.com/NightFright2k19/SXG-Create-NF) for improving on the idea of transplanting new sounds to the existing S-YXG50 VST.
- OnjLouis [SYXG100-Hybrid](https://github.com/OnjLouis/syxg100-hybrid) for the VXD/DLL hook inspiration, the native PVL/SG integration reference, and kickstarting the concept of transplanting old softsynths outside of Win9x.
- tarboh [S-MU2000](https://github.com/tarboh/S-MU2000) for fixing up MAME's swp30 emulation and effectively bringing the MU1000/2000 to the desktop.
- mudlord, kode54 and Falcosoft, for [VST MIDI Driver](https://github.com/Falcosoft/vstdriver).

Yamaha XG are trademarks of Yamaha Corporation, and are NOT affiliated with this project.

<details>
<summary>slop soup</summary>

### Linux and macOS support

The root `CMakeLists.txt` adds `original/` on x86/x64 Windows and Linux; non-x86 targets such as Windows ARM64 and Linux ARM (ARMv7 `armhf` and AArch64/ARM64) build only the portable native CLI tools and CLAP plugin because the original-driver/VST hooks are x86-only. 32-bit Windows/Linux builds link the original/VST hosts directly in-process; 64-bit Windows/Linux builds produce launchers that spawn the 32-bit worker helper. On Linux the worker is a native 32-bit ELF process that maps/executes the original PE driver and loads the VST PE DLL via a small in-process PE loader and Win32 shim layer; Wine is not required. See [`docs/10-platform-workers.md`](docs/10-platform-workers.md) for the protocol, build matrix, ARM cross-build instructions, and 32-bit Linux instructions. On Linux, install `cmake`, `ninja-build`, `g++`, `pkg-config`, and `libasound2-dev` (plus `g++-multilib` and `libasound2-dev:i386` for 32-bit x86 builds, or the `gcc-arm-linux-gnueabihf`/`gcc-aarch64-linux-gnu` cross toolchains with `libasound2-dev:armhf`/`libasound2-dev:arm64` for ARM). Cross-compilation toolchain files live under `cmake/toolchains/`. Windows ARM64 builds natively with the Visual Studio ARM64 toolchain (`-A ARM64 -DSXG_BUILD_VST2=OFF`). On macOS the native audio/MIDI backends link `AudioToolbox`, `CoreAudio`, `CoreMIDI`, and `CoreFoundation`; the CLAP target builds a bundled `SXG-Native.clap` (`Contents/MacOS`, `Info.plist`), with ad-hoc signing left as future work. Every player CLI exposes `--list-devices`; `sxg_native_play` supports `--audio-device N|NAME` in addition to `--midi-device N`.

The portable native engine, CLAP plugin, and tests build on Linux (ALSA enabled when `libasound2-dev` is installed), including Linux ARMv7 (`armhf`) and ARM64 (AArch64) native-only cross-builds, and on macOS x64 and Apple Silicon ARM64 (AudioQueue/CoreAudio/CoreMIDI; PVL/SG use the high-address guest-base arena path on ARM64 without Rosetta or emulation). Nightly CI builds and tests Linux x86_64/32-bit, Windows x86/x64/ARM64, Intel macOS x64, and Apple Silicon macOS ARM64; the Linux ARMv7/ARM64 jobs cross-compile the native CLI tools and CLAP plugin without QEMU or ARM test execution. `sxg_original_play` and `sxg_vst_play` are standalone 32-bit builds on Windows/Linux x86; 64-bit Windows/Linux x86 builds launch 32-bit worker helpers, with the Linux workers executing the PE images natively without Wine. ARM builds skip the x86-only original-driver/VST targets; Windows ARM64 builds the native CLI tools and CLAP plugin only. macOS x64 and ARM64 build the portable native targets and CLAP bundle (ad-hoc signing remains future work).


## Emulator CLI and reference playback

`tools/sxg_render.py` is the working reference MIDI-to-WAV / desktop playback
CLI. It runs the supplied 32-bit engine under Unicorn and therefore matches the
original driver's synthesis and effect behavior.

```bash
python tools/sxg_render.py render \
  --midi song.mid --out song.wav \
  --rate 44100 --set 4 --poly 512 --cpuload 90
```

Defaults in `config.ini` and `tools/sxg_render.py` are 44.1 kHz, the 4 MB
`sxgbin41` / `sxgwave4` set, maximum polyphony 512, CPU limit 90, and reverb,
chorus, and variation all enabled. See [`docs/07-emulator-cli.md`](docs/07-emulator-cli.md)
for all flags and limitations.

## Native C++ port

`native/` contains the portable C++17 reimplementation. All known mode-1 DSP
output kernels, voice renderers, effect wrappers, and alternate `sub_1632B`
effect kernels have been ported and differential-tested against the emulator.
The native engine has a MIDI note path and C++ playback/plugin frontends; full
multi-instrument parity still requires the remaining per-part voice frontend.

```bash
cmake -S . -B build
cmake --build build --config Release
```

The build produces `SXG-Native.clap` (under `build/native/Release/` on
multi-config generators), a CLAP synthesizer instrument with MIDI input and
stereo audio output. It uses the `extern/clap` submodule for the CLAP headers.
On Windows the build also produces `build/native/Release/SXG-Native.dll`, a
VST 2.4 instrument with unique ID `GXYS` and no editor. Both plugins report the
name and vendor `SXG Native`; the CLAP plugin ID (`com.codingchords.GSYX`) and VST2
unique ID (`GXYS`) are unchanged. The VST2 ABI is declared independently in
`native/vst2/sxg_vst2_abi.h`; no Steinberg VST2 SDK is used or bundled. Supply
the original `sxgbin41.tbl` and `sxgwave4.tbl` through `SYXG50_DATA_DIR`, the
current directory, or an ancestor of the plugin path:

```bash
SYXG50_DATA_DIR=/path/to/original/files savihost SXG-Native.clap
```

`sxg_vst2_probe.exe` loads `SXG-Native.dll` without a DAW and checks its ABI,
stereo instrument declaration, `GXYS` ID, MIDI input, and finite output; pass
`--audio` with the ROM banks present to also require audible audio. CI builds
the VST2 DLL for 32-bit and 64-bit Windows and runs the probe. Both plugins
clock the engine in its native render quanta and buffer carry audio across
host blocks, so arbitrary DAW buffer sizes (including sub-512 buffers) stay
continuous; MIDI events are scheduled by frame offset in the shared core.

`sxg_native_play` is the multiplatform realtime C++ playback CLI for the
portable engine:

```bash
# play a MIDI file
sxg_native_play --meta sxgbin41.tbl --wave sxgwave4.tbl song.mid
# live hardware MIDI input to desktop audio
sxg_native_play --meta sxgbin41.tbl --wave sxgwave4.tbl --midi-device 0
# list live MIDI inputs
sxg_native_play --list-midi
# list stereo audio outputs and MIDI inputs
sxg_native_play --list-devices
# select a listed audio output by index or name substring
sxg_native_play --backend waveout --audio-device 1 --meta sxgbin41.tbl --wave sxgwave4.tbl song.mid
# already-decrypted 4 MB wave from rom/decrypted/ (original metadata)
sxg_native_play --meta sxgbin41.tbl --wave rom/decrypted/sxgwave4.plain.bin song.mid
# SXG-Create-NF big-layout MU1000 table and unsigned PCM wave data
sxg_native_play \
  --meta "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG1000/SXGMU1KX.TBL" \
  --wave "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG1000/SXGMU1KX.UPCM" song.mid
# fast offline WAV render (no realtime pacing/audio backend)
sxg_native_play --offline --wav out.wav song.mid
# portable PVL/SG are enabled by the checked-in config.ini; override per run
sxg_native_play --offline --no-pvl --no-sg --wav out.base.wav song.mid
# offline render with fine-grained MIDI dispatch
sxg_native_play --offline --fast-midi --wav out.fast.wav song.mid
# press W to toggle WAV logging (default: song.native.wav or
# sxg_live.native.wav), Q/Esc to stop
```

### Native configuration (`config.ini`)

`sxg_native_play`, `sxg_native_tool native-render`, `SXG-Native.clap`, and the
Windows `SXG-Native.dll` load defaults from `config.ini`. Search order is
`SYXG50_CONFIG` override, the executable/plugin directory and its ancestors,
then the current working directory. For the CLAP and VST2 plugins the
directory containing the plugin comes before the working directory. CLI flags
override config values.

The root example [`config.ini`](config.ini) carries these `[native]` keys:

| Key | Default | Meaning |
|---|---|---|
| `polyphony` | `512` | Default voice limit, clamped to 32..512 |
| `meta_bank` | `sxgbin41.tbl` | Default metadata table; accepts classic SXG tables or SXG-Create-NF big-layout tables such as `SXGMU1KX.TBL` (relative or absolute path) |
| `wave_bank` | `sxgwave4.tbl` | Default wave bank; accepts encrypted `.tbl`, `rom/decrypted/*.plain.bin`, or SXG-Create-NF unsigned U8/U16 `.UPCM` data (auto-detected) |
| `waveset` | `4MB` | Fallback bank selection (`2MB`/`4MB`) when explicit bank keys are absent |
| `channel10_melodic_bank_select` | `false` (`true` on Emscripten) | Opt in to melodic presets on XG channel 10 via MIDI CC0/32 Bank Select (applies to the native engine and the SGP2 backend) |
| `pvl` | `true` | Enable portable PolyVL (`Sxgpvknl.vxd`) reconstruction in `sxg_native_play`, CLAP, and VST2; routes VL-bank channels and explicit VL voice assignments into the base effect bus. The core clocks at 44.1 kHz and its planes are resampled to the output rate, so any host/engine rate works; set `false` to disable |
| `sg` | `true` | Enable portable Speech Generation (`sxgsgknl.vxd`) reconstruction in `sxg_native_play`, CLAP, and VST2; activates on SG SysEx model `0x5D` configuration and routes accepted channels into the base effect bus. Like PVL the core clocks at 44.1 kHz and its planes are resampled to the output rate; set `false` to disable |
| `fast_midi` | `false` | Opt in to fine-grained event dispatch in `sxg_native_tool native-render`: apply events between 4-internal-frame voice segments inside 512-frame blocks instead of at block boundaries; partial `F0...F7` SysEx is queued until the terminating `F7` or explicit flush |
| `allow_extended_pitch_bend` | `false` (`true` on Emscripten) | Allow RPN 0/0 pitch-bend sensitivity and RPN 0/2 coarse tuning outside the default 24-semitone limits (`0..127` and `-64..+63`) |
| `lag_free_controllers` | `false` (`true` on Emscripten) | Apply controller changes (gain/pan/sends/LFO and pitch/filter/envelope refreshes) immediately instead of through the driver's 8-drain work-item rotation |
| `fix_broken_legato_porta` | `true` | Retune the active shared mono voice in place on mono Note On and Note Off held-key restores only while portamento is active; without portamento mono note changes release the previous layer voices and initialize fresh voice/slot state (fresh EG and velocity). Set `false` for the original/VST fallback where mono voice allocation is bypassed while portamento is active so gliding notes allocate new voices like polyphonic portamento (applies to NativeEngine and Sgp2Engine; poly mode is unaffected) |
| `alternate_plugin_synth_reset` | `false` | Alternate plugin-synth reset behavior for the portable PVL/SG router: on MIDI system reset (GM/XG/All Parameter Reset SysEx), dispose and recreate PVL voice engines and replay setup instead of retaining initialized VxD arenas. Clears latched VL physical-model/pitch-envelope state across stop/restart (e.g. Oxygen channel-1 timbres); CLI `--alt-plugreset` / `--no-alt-plugreset`; wasm config bit 2048 |
| `reverb` | `true` | Enable the reverb stage (`--reverb` / `--no-reverb` in `sxg_native_play`; applies to NativeEngine and Sgp2Engine) |
| `chorus` | `true` | Enable the chorus stage (`--chorus` / `--no-chorus` in `sxg_native_play`; applies to NativeEngine and Sgp2Engine) |
| `variation` | `true` | Enable the variation stage (`--variation` / `--no-variation` in `sxg_native_play`; applies to NativeEngine; SGP2 has no variation chain and gates the external variation bus plane) |

GM mode always keeps MIDI channel 10 on drums; GS uses the SysEx
drum-channel/part-mode setting (default channel 10). XG normally keeps the
default drum part on channel 10 when Bank Select changes its bank; set
`channel10_melodic_bank_select = true` to restore melodic bank selection on
channel 10.

`fast_midi` (also selectable with `--fast-midi` in `sxg_native_tool
native-render` and for offline `sxg_native_play`, where it overrides
`config.ini`) leaves the default 512-frame render/event-drain path unchanged.
When enabled, `sxg_native_tool native-render` dispatches queued MIDI/SysEx
events at 4-internal-frame boundaries (about 5 output samples at 44.1 kHz)
while preserving the voice renderer's 128-frame envelope/LFO control cadence
and the 512-frame effects/output block. SysEx fragments are reassembled in a
queue and processed only at the terminating `F7` or on an explicit flush.
`allow_extended_pitch_bend = true` removes the driver-compatible 24-semitone
clamp on RPN 0/0 pitch-bend sensitivity and RPN 0/2 coarse tuning; default
false keeps the existing clamp on desktop builds. Emscripten/WASM builds
default `allow_extended_pitch_bend`, `lag_free_controllers`, and
`channel10_melodic_bank_select` to true; `fast_midi` stays false. Explicit
`config.ini` values still override the built-in defaults. `sxg_native_play`
also accepts `--allow-extended-pitch-bend` /
`--no-allow-extended-pitch-bend`, `--lag-free-controllers` /
`--no-lag-free-controllers`, and `--channel10-melodic-bank-select` /
`--no-channel10-melodic-bank-select` to override the file for one run.

`alternate_plugin_synth_reset` (CLI `--alt-plugreset` / `--no-alt-plugreset`;
 wasm `Alternate plugin synth reset` checkbox) opts into disposing and
 recreating PVL voice engines on MIDI system reset. This clears latched VL
 physical-model/pitch-envelope state when a song is stopped and replayed
 without unloading the synth, at the cost of recreating the engine arena on
 the first VL note after a reset. Default `false` retains the original
 initialized-engine pool behavior.

`pvl` and `sg` select the portable PolyVL and Speech Generation plugin
reconstructions in `sxg_native_play`, `SXG-Native.clap`, and
`SXG-Native.dll`. Both default to enabled (built-in and in the checked-in
`config.ini`); set either key to `false` or pass `--no-pvl`/`--no-sg` to
`sxg_native_play` to disable. Matching VL-bank (`33`/`81`/`97`) channels, VL
SysEx voice assignments (`F0 43 10 4C 70 00 vv cc F7`), and SG model `0x5D`
setup are synthesized by the portable router and summed into the base engine's
four-plane effect bus. The PVL/SG cores run on a fixed 44.1 kHz clock and the
router resamples their planes to the engine/host rate, so plugin parts keep
playing in a 48 kHz DAW; disabled plugins or missing assets fall back to the
base XG engine.

`sxg_original_play` is the 32-bit C++ player that natively maps and executes
the original `sxgxgwdm.sys` WDM image (or the Win9x `Sxgxgknl.vxd` VxD) without
Unicorn or Python:

```bash
cmake -S original -B build-win32 -A Win32
cmake --build build-win32 --config Release
build-win32/original/Release/sxg_original_play.exe --meta sxgbin41.tbl --wave sxgwave4.tbl song.mid
build-win32/original/Release/sxg_original_play.exe --list-midi
build-win32/original/Release/sxg_original_play.exe --list-devices
build-win32/original/Release/sxg_original_play.exe --offline --wav out.wav song.mid
```

`--offline` renders as fast as possible and is byte-identical to
`tools/sxg_render.py` for the same settings and block size.

On 32-bit Windows, `--driver Sxgxgknl.vxd` selects the Win9x LE VxD engine
instead of the default WDM PE. The same selection can be made persistent in
`config.ini`:

```ini
[original]
driver = Sxgxgknl.vxd
```

Use the VxD path if it is not in the config or working directory;
`--driver` overrides the config value. Leave `driver` unset/commented to keep
the default WDM `sxgxgwdm.sys`.

`sxg_original_play` also uses the shared `meta_bank`/`wave_bank` values from
`config.ini` unless `--meta`/`--wave` is passed. The default remains the 4 MB
pair `sxgbin41.tbl`/`sxgwave4.tbl`, which is compatible with both the WDM and
Win9x VxD playback engines; pass the 2 MB tables (`sxgbin21.tbl`/
`sxgwave2.tbl`) only when explicitly desired. The VxD entrypoint map is in
[`SXG_ORIGINAL_VXD_MAP.md`](xg9x/SXG_ORIGINAL_VXD_MAP.md); other build targets
report `VxD playback requires 32-bit Windows`.

On 64-bit Windows/Linux, the same commands are built as launchers that find
`sxg_original_worker`/`sxg_vst_worker` beside the executable, in `worker/` or
`driver/`, or via `SYXG50_WORKER`. 32-bit Windows and 32-bit Linux builds keep
the standalone in-process player path. Linux 32-bit builds use a native ELF
worker (PE mapping/relocation/import shims), not Wine. See
[`docs/10-platform-workers.md`](docs/10-platform-workers.md).

The detailed native completion ledger is in
[`docs/08-progress-ledger.md`](docs/08-progress-ledger.md).

On 32-bit Windows, `sxg_original_play` can also compose the PolyVL
(`Sxgpvknl.vxd`) and Speech Generation (`sxgsgknl.vxd`) VxD engines into the
base WDM/Win9x four-plane output. The `[original]` section of `config.ini`
controls this:

| Key | Default | Meaning |
|---|---|---|
| `driver` | unset (`sxgxgwdm.sys`) | Playback engine image for `sxg_original_play`; set to `Sxgxgknl.vxd` (or its path) for Win9x VxD playback. Shared `meta_bank`/`wave_bank` default to the compatible 4 MB tables |
| `pvl` | `true` | Enable PolyVL synthesis for VL bank/voice-assignment parts |
| `sg` | `true` | Enable Speech Generation synthesis for SG-configured parts |
| `pvl_driver` | `Sxgpvknl.vxd` | PolyVL VxD default filename; configured paths resolve relative to the config file or working directory |
| `sg_driver` | `sxgsgknl.vxd` | SG VxD default filename; configured paths resolve relative to the config file or working directory |

CLI flags override the file: `--config PATH`, `--pvl`/`--no-pvl`,
`--sg`/`--no-sg`, `--pvl-driver PATH`, and `--sg-driver PATH`. Config discovery
uses `SYXG50_CONFIG`, the executable directory and its ancestors, then the
current working directory. The checked-in `config.ini` points the driver keys
at the local package location.

PVL runs one `PvlEngine` per assigned voice and handles VL bank MSB `33`/`81`/
`97` parts, bank LSB `112..119` with valid programs, and explicit
`F0 43 10 4C 70 00 <voice> <channel> F7` assignments; unassigned mono VL songs
use voice 0 on the source channel. Eight one-voice PVL instances are
preinitialized at configure and simultaneous voices render concurrently on a
bounded worker pool (one thread per voice, up to 8). Channel reassignment or a
MIDI reset reuses the initialized instance, silences the old channel with
CC120, replays setup SysEx/controllers, and performs a 256-frame silent warm-up
before the next note so the first note after stop/replay is not swallowed. SG
starts on `F0 43 10 5D ...` configuration
and accepts bank MSB `0x52`/`0x62` with bank LSB `0` on its configured route
(channel 0 in the demo songs), suppressing only those channels from base AWM.
Plugin output is rendered at 44.1 kHz, resampled 4:3 to the base command-20
internal rate, and mixed through the base effects; this follows the
S-YXG100-Hybrid approach of fixing plugin engines at 44.1 kHz and keeping
rate and stack handling in the host.

PVL/SG playback requires 44.1 kHz and Windows 32-bit. Non-44100 Hz playback,
disabled plugins, or missing/failed plugin VxDs fall back to the base XG engine
(normal capital-tone/AWM playback). The 64-bit Windows launcher forwards these
settings to `sxg_original_worker`; other builds keep the base engine path.

The native engine now implements the MIDI/CC, RPN/NRPN, XG/GS SysEx, drum
setup, aftertouch and live envelope paths, the portable voice renderer,
the default reverb/chorus kernels, and variation-effect selection/routing
(including the 0x41..0x4E variation families). Exact coefficient-builder
translation for every legacy reverb/chorus/variation parameter combination
and fine two-element voice-template panning remain engineering work.

`sxg_native_tool native-render` also drives the portable `NativeEngine` from an
SMF file:

```bash
sxg_native_tool native-render sxgbin41.tbl sxgwave4.tbl song.mid out.wav 44100
# optional CLI override for the config.ini fast_midi flag:
sxg_native_tool native-render sxgbin41.tbl sxgwave4.tbl song.mid out.wav 44100 --fast-midi
# decrypted wave or SXG-Create-NF big table/UPCM work the same way:
sxg_native_tool native-render sxgbin41.tbl rom/decrypted/sxgwave4.plain.bin song.mid out.wav 44100
sxg_native_tool native-render SXGMU1KX.TBL SXGMU1KX.UPCM song.mid out.wav 44100
```

The native loaders accept the original classic S-XG50 metadata with encrypted,
stage-1, or already-decrypted `rom/decrypted/sxgwave{2,4}.plain.bin` waves, and
the SXG-Create-NF-style big layout (`SXGMU1KX.TBL` / `.UPCM`) used by the
patched VST tables: 32-bit voice/ext/wavedata offsets, 768 multisamples in
three pages, wide wavedata/drum sample records, and unsigned U8/U16 `.UPCM`
decoding.

The native core has optional Catch2 tests under `tests/`. Initialize the
submodule and configure with `-DSXG_BUILD_TESTS=ON`, then run `ctest`.

`tools/sxg_render.py` remains the reference playback path for full parity.

### S-YXG2006LE / SGP2 support

The portable native tooling can inspect and decode the S-YXG2006LE ROM pair:

```bash
sxg_native_tool rom-info "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgbnw6l.tbl"
sxg_native_tool rom-decode "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgbnw6l.tbl" \
    "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgdat6l.tbl" sgp2.plain.bin auto
# inspect one voice / sample / lookup
sxg_native_tool sgp2-voice "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgbnw6l.tbl" 0
sxg_native_tool sgp2-sample "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgbnw6l.tbl" 132
sxg_native_tool sgp2-lookup "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgbnw6l.tbl" 0 0 0 60 100
# render a MIDI file with the portable native SGP2 backend
sxg_native_tool sgp2-render "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgbnw6l.tbl" \
    "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgdat6l.tbl" song.mid out.sgp2.native.wav 44100 32
```

Reference playback uses the 32-bit VST host; the host callback supplies the
`YAMAHA` vendor string required by `SGP2.OLD`'s original host lock:

```bash
build-win32/original/Release/sxg_vst_play.exe \
  --vst "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/SGP2.OLD" \
  --offline --rate 44100 --block 512 --duration 5 --wav out.sgp2.wav --start-logging song.mid
```

The portable `Sgp2Engine` backend handles SGP2 sample/zone selection, the
reference pitch model (`sample+0/+1/+2` coarse/fine, parameter base-block
coarse/fine, played key; percussion voices use the fixed key-60 path from
`sub_100196A0`), stored-region looping with byte-6 one-shot selection, 16-bit
cubic sample interpolation, the SGP2 amplitude EG
state machine (parameter-tree sub-block rates/levels and the reference
128-entry rate tables), setup level/pan curves (`sub_1000C7C0`/`sub_1000C110`
and the pan attenuation module), per-layer stereo balances, drum-bank playback,
basic MIDI CCs, RPN 0/0 pitch-bend range, RPN 0/1 fine tuning, and RPN 0/2 coarse tuning (0..24 semitones/default clamp; allow_extended_pitch_bend raises the clamp to 0..127 for bend range and -64..+63 for coarse tuning), sustain, pitch bend,
32-voice allocation, a lightweight stereo reverb, and GM/GM2/GS/XG resets
(SGP2 selects channel-10 drum bank MSB 120 after GM2/GS resets and 127 after
GM/XG resets). SGP2 base voices use the reference `4.0` level-to-gain scale to
match the original `SGP2.OLD` output level (dry probes match within <1%; the
reference output path has no EQ or limiter); external PVL/SG bus planes remain
at their NativeEngine-calibrated level, and
the PVL/SG variation plane is folded into the SGP2 dry path because SGP2 has
no variation effect. Both engines load their wave ROMs through the shared
canonical `bank::WaveBank` form (`native/sxg_wave_bank.*`).
`PluginInstance` (CLAP/VST2) auto-detects SGP2 metadata;
`sxg_native_tool sgp2-render` / `native-render` render SGP2 SMFs, and
`sxg_native_play` accepts SGP2 with an explicit metadata/wave pair:

```bash
sxg_native_play --offline --meta "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgbnw6l.tbl" \
  --wave "D:/Apps/Audio/Vstplugins/ROMpler/S-YXG2006LE/sxgdat6l.tbl" \
  --wav out.sgp2.native.wav song.mid
```

The SGP2 backend includes the amplitude/filter/pitch EG state machines,
reference key/velocity amplitude-rate scaling, 1024-entry-per-octave pitch
quantization, LFO/modulation, and the Effect1 reverb/chorus chains; detailed
verification against `sxg_vst_play --vst ...` remains the oracle, with
remaining residuals concentrated in a few layered/effect-heavy songs
(e.g. CHORALO, CYBRGATE, CAROUSEL, DARKNESS).

</details>
