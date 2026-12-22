# S-YXG50 Windows XP WDM driver reverse engineering

This repository documents and reimplements the Yamaha S-YXG50 Windows XP WDM
driver and its XG soft-synthesizer engine.

## Reverse-engineering inputs

The original binaries and wave-table source banks are **not** committed to this
repository. Supply them locally in the repository root to run the emulator
harness. The files used for the analysis and their SHA-1 hashes are:

| File | SHA-1 |
|---|---|
| `sxgxgwdm.sys` | `363baa974141570d1199cb8c3d9d6c784d6c0ec8` |
| `sxgapi32.dll` | `33cb8524e7eb492cdabedfe934e119301bd0bcdc` |
| `sxgmacpl.cpl` | `68e9d96f89f230a44e2dbb45f80cc7087bc68035` |
| `sxgtkbar.exe` | `db2d57affa6ba53a6516259f74a0772fa883876e` |
| `sxgbin21.tbl` | `4b59d9a11a4caa2a9425b3c025541bbe3e6dd4b9` |
| `sxgbin41.tbl` | `fe6e1b39c808704fd1a59a6238807bc819d20a11` |
| `sxgwave2.tbl` | `08d2f3801b0305a3dad3910f635a2ca816b8be90` |
| `sxgwave4.tbl` | `22b0a62d13e013ef7f459b1255ffd079d7b3aac7` |
| `sxgmasys.tbl` | `4f1a80094fb96029c449b7f8255040de0c38a4ae` |

The reverse-engineered function map, entrypoint analysis, IOCTL/control-panel
mapping, ROM decryption, DSP analysis, and reconstruction roadmap are under
[`docs/`](docs/README.md).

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

The build produces `build/syxg50_clap.clap`, a CLAP synthesizer instrument with
MIDI input and stereo audio output. It uses the `extern/clap` submodule for the
CLAP headers. Supply the original `sxgbin41.tbl` and `sxgwave4.tbl` through
`SYXG50_DATA_DIR`, the current directory, or an ancestor of the plugin path:

```bash
SYXG50_DATA_DIR=/path/to/original/files savihost syxg50_clap.clap
```

`sxg_native_play` is the multiplatform realtime C++ playback CLI for the
portable engine:

```bash
# play a MIDI file
sxg_native_play --meta sxgbin41.tbl --wave sxgwave4.tbl song.mid
# live hardware MIDI input to desktop audio
sxg_native_play --meta sxgbin41.tbl --wave sxgwave4.tbl --midi-device 0
# list live MIDI inputs
sxg_native_play --list-midi
# press W to toggle WAV logging (default: song.native.wav or
# sxg_live.native.wav), Q/Esc to stop
```

`sxg_original_play` is the 32-bit C++ player that natively maps and executes
the original `sxgxgwdm.sys` image without Unicorn or Python:

```bash
cmake -S original -B build-win32 -A Win32
cmake --build build-win32 --config Release
build-win32/sxg_original_play.exe --meta sxgbin41.tbl --wave sxgwave4.tbl song.mid
build-win32/sxg_original_play.exe --list-midi
build-win32/sxg_original_play.exe --offline --wav out.wav song.mid
```

`--offline` renders as fast as possible and is byte-identical to
`tools/sxg_render.py` for the same settings and block size (validated on a full
`Grounseed_Ending_XG.mid` render). The 32-bit player keeps the realtime WAV
toggle (`W`) and live-MIDI/keyboard controls.

The detailed native completion ledger is in
[`docs/08-progress-ledger.md`](docs/08-progress-ledger.md).

The native engine's note-on pitch path ports the original sample-record
base-key/tone fields, `sub_345DA` pitch-fraction table, `sub_16CDE` rate
calculation, dynamic drum-kit lookup, default reverb state, and the original
`dword_47CC0`/`byte_511E0` envelope-rate release path. Remaining per-part
voice-template fields and the full XG SysEx parameter frontend still need
matching against the original driver for full native-engine parity. The native
players currently dispatch XG/GM/GS reset SysEx only; XG parameter SysEx writes
are classified but not applied.

`sxg_native_tool native-render` also drives the portable `NativeEngine` from an
SMF file:

```bash
sxg_native_tool native-render sxgbin41.tbl sxgwave4.tbl song.mid out.wav 44100
```

`tools/sxg_render.py` remains the reference playback path for full parity.

## Parity testing

The **reference driver path** was exercised against all 54 MIDI files in the
Yamaha `[Group1]Song Files_100 50 AWM` demo set with 30-second renders (all
completed successfully), plus 30-second renders of the additional XG test
sequences (Mario Party 3, Xgroove, area_y techno/trance, and djtBMX Hakai Shiri
no Densetsu). Rendering is deterministic for identical inputs and settings.
Those runs validate the reference emulator and original-driver renderer; they
are not a claim of full native-engine output parity. The native voice renderer
and `NativeEngine` have only been differential-tested on the scoped kernels and
single-voice/note paths listed in `docs/07-emulator-cli.md`.

No original binaries, wave-table source banks, or decrypted wave ROMs are
included in this repository.
