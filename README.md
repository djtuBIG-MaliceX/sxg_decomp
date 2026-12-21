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
The native engine still needs MIDI-to-voice dispatch and CLI/plugin integration.

```bash
cmake -S native -B build
cmake --build build --config Release
```

`tools/sxg_render.py` is the current working playback path.

## Parity testing

The reference emulator was exercised against the 54 MIDI files in the Yamaha
`[Group1]Song Files_100 50 AWM` demo set with 30-second renders, plus the
additional XG test sequences (Mario Party 3, Xgroove, area_y techno/trance,
and djtBMX Hakai Shiri no Densetsu). Rendering is deterministic for identical
inputs and settings.

No original binaries, wave-table source banks, or decrypted wave ROMs are
included in this repository.
