#!/usr/bin/env python3
"""Offline/desktop CLI for the S-YXG50 emulated sound engine.

Runs the original 32-bit synth engine under Unicorn (see ``sxg_emu.py``),
feeds it MIDI file events, and writes stereo 16-bit WAV output. This is the
working reference path while the portable reconstruction is in progress.
"""

from __future__ import annotations

import argparse
import configparser
import pathlib
import struct
import sys
import tempfile
import time
import wave

from sxg_emu import EmuError, SxgEmulator
from sxg_midi_cli import parse_smf, timing_map

ROOT = pathlib.Path(__file__).resolve().parent.parent

XG_RESET = bytes.fromhex("F0 43 10 4C 00 00 7E 00 F7")
GM_RESET = bytes.fromhex("F0 7E 7F 09 01 F7")


def configure_engine(
    emu: SxgEmulator,
    *,
    rate: int = 44100,
    set_size: str = "4",
    poly: int = 512,
    cpuload: int = 90,
    reverb: bool = True,
    chorus: bool = True,
    variation: bool = True,
) -> None:
    if rate not in (11025, 22050, 44100):
        raise ValueError(f"unsupported sample rate {rate}")
    if set_size not in ("2", "4"):
        raise ValueError(f"unsupported waveset {set_size}")
    poly = max(24, min(512, poly))
    cpuload = max(40, min(90, cpuload))

    rc = emu.init_engine()
    if rc != 0:
        raise EmuError(f"engine init failed: {rc}")

    for what, rc in (
        ("metadata", emu.load_metadata(set_size)),
        ("wave ROM", emu.load_wave_rom(set_size)),
    ):
        if rc != 0:
            raise EmuError(f"{what} load failed: {rc}")

    emu.reset_synth()
    if rate != 22050:
        rc = emu.cmd(5, rate, 0)
        if rc != 0:
            raise EmuError(f"sample-rate setup failed: {rc}")

    # sub_15BD3 / recMessage configuration path.
    effects_on = reverb or chorus or variation
    emu.cmd(4, 0x398, 1 if effects_on else 0)
    emu.cmd(14, 0x1A, 1 if reverb else 0)
    emu.cmd(14, 0x1B, 1 if chorus else 0)
    emu.cmd(14, 0x1C, 1 if variation else 0)
    emu.cmd(4, 5, cpuload)
    emu.cmd17(0x30, poly)
    # Apply pending polyphony/config state before the first render.
    emu.drain()


def event_to_engine(emu: SxgEmulator, ev) -> None:
    if ev.kind == "midi":
        data = ev.data
        status = data[0]
        d1 = data[1] if len(data) > 1 else 0
        d2 = data[2] if len(data) > 2 else 0
        rc = emu.push_short(status, d1, d2)
        if rc != 0:
            raise EmuError(f"MIDI push failed: {rc}")
    elif ev.kind == "sysex":
        rc = emu.push_long(ev.data)
        if rc != 0:
            raise EmuError(f"SysEx push failed: {rc}")


def render_midi(
    midi_path: pathlib.Path,
    out_path: pathlib.Path,
    *,
    rate: int = 44100,
    set_size: str = "4",
    poly: int = 512,
    cpuload: int = 90,
    reverb: bool = True,
    chorus: bool = True,
    variation: bool = True,
    tail: float = 2.0,
    duration: float | None = None,
    block_frames: int = 256,
    reset: str = "none",
    progress: bool = True,
) -> dict:
    raw = midi_path.read_bytes()
    events, division, fmt = parse_smf(raw)
    times = timing_map(events, division)
    if len(times) != len(events):
        raise RuntimeError("timing map length mismatch")

    last_sec = max((t[2] for t in times), default=0.0)
    total_sec = last_sec + max(0.0, tail)
    if duration is not None:
        total_sec = min(total_sec, max(0.0, duration))
    total_frames = max(1, int(round(total_sec * rate)))

    emu = SxgEmulator(trace=False)
    emu.install_hooks_for_engine()
    configure_engine(
        emu,
        rate=rate,
        set_size=set_size,
        poly=poly,
        cpuload=cpuload,
        reverb=reverb,
        chorus=chorus,
        variation=variation,
    )

    if reset == "xg":
        emu.push_long(XG_RESET)
        emu.drain()
    elif reset == "gm":
        emu.push_long(GM_RESET)
        emu.drain()

    # Preallocate the reusable output block.
    block_frames = max(32, min(block_frames, 2048))
    out_buf = emu.alloc(block_frames * 4, 0x6D6457)

    out_path.parent.mkdir(parents=True, exist_ok=True)
    start = time.perf_counter()
    written = 0
    event_index = 0
    nonzero_samples = 0
    peak = 0

    with wave.open(str(out_path), "wb") as wav:
        wav.setnchannels(2)
        wav.setsampwidth(2)
        wav.setframerate(rate)

        while written < total_frames:
            n = min(block_frames, total_frames - written)
            block_end = written + n
            block_end_sec = block_end / rate

            pushed = False
            while event_index < len(events) and times[event_index][2] < block_end_sec:
                event_to_engine(emu, events[event_index])
                event_index += 1
                pushed = True
            if pushed:
                emu.drain()

            # sub_17E79 returns a ring/refill status flag, not an error code.
            emu.render_into(out_buf, n)
            pcm = emu.read_bytes(out_buf, n * 4)
            wav.writeframesraw(pcm)
            written = block_end

            # cheap stats on the raw little-endian stereo bytes
            if pcm:
                samples = struct.unpack("<%dh" % (len(pcm) // 2), pcm)
                block_peak = max(max(samples), -min(samples))
                if block_peak > peak:
                    peak = block_peak
                if block_peak:
                    nonzero_samples += sum(1 for x in samples if x)

            if progress and (written % (rate // 2) < n or written >= total_frames):
                elapsed = time.perf_counter() - start
                print(
                    f"\rrendered {written / rate:6.1f}s / {total_sec:6.1f}s "
                    f"({elapsed:5.1f}s elapsed, peak {peak})",
                    end="",
                    file=sys.stderr,
                    flush=True,
                )

    if progress:
        print(file=sys.stderr)

    return {
        "format": fmt,
        "division": division,
        "events": len(events),
        "events_sent": event_index,
        "duration": total_frames / rate,
        "frames": total_frames,
        "rate": rate,
        "peak": peak,
        "nonzero_samples": nonzero_samples,
        "allocations": len(emu.alloc_log),
        "elapsed": time.perf_counter() - start,
        "out": str(out_path),
    }


def play_wav(path: pathlib.Path) -> None:
    import winsound

    winsound.PlaySound(str(path), winsound.SND_FILENAME)


DEFAULTS = {
    "rate": 44100,
    "set_size": "4",
    "poly": 512,
    "cpuload": 90,
    "reverb": True,
    "chorus": True,
    "variation": True,
    "tail": 2.0,
    "duration": None,
    "block": 256,
    "reset": "none",
}


def _parse_bool(value) -> bool:
    if isinstance(value, bool):
        return value
    text = str(value).strip().lower()
    if text in ("1", "true", "yes", "on"):
        return True
    if text in ("0", "false", "no", "off"):
        return False
    raise ValueError(f"invalid boolean value: {value!r}")


def _load_ini_config(path: pathlib.Path) -> dict[str, str]:
    cp = configparser.ConfigParser(interpolation=None)
    with path.open("r", encoding="utf-8") as fh:
        cp.read_file(fh)
    for section in ("syxg50", "sxg50", "engine", "default"):
        if cp.has_section(section):
            return {k.lower(): v for k, v in cp.items(section)}
    if cp.sections():
        section = cp.sections()[0]
        return {k.lower(): v for k, v in cp.items(section)}
    return {}


def _resolve_options(args) -> dict:
    cfg_path = args.config
    if cfg_path is None:
        candidates = [pathlib.Path.cwd() / "config.ini", ROOT / "config.ini"]
        cfg_path = next((p for p in candidates if p.exists()), None)
    if cfg_path is not None and not pathlib.Path(cfg_path).exists():
        raise ValueError(f"config file not found: {cfg_path}")
    cfg = _load_ini_config(pathlib.Path(cfg_path)) if cfg_path else {}

    def pick(cli_value, keys, default):
        if cli_value is not None:
            return cli_value
        for key in keys:
            if key in cfg:
                return cfg[key]
        return default

    opts = {}
    rate = pick(args.rate, ("sample_rate", "rate", "fs"), DEFAULTS["rate"])
    try:
        rate = int(rate)
    except (TypeError, ValueError) as exc:
        raise ValueError(f"invalid sample rate: {rate!r}") from exc
    if rate in (0, 1, 2) and "fs" in cfg and args.rate is None and rate not in (11025, 22050, 44100):
        rate = {0: 11025, 1: 22050, 2: 44100}[rate]
    if rate not in (11025, 22050, 44100):
        raise ValueError(f"unsupported sample rate: {rate}")
    opts["rate"] = rate

    set_size = str(pick(args.set_size, ("waveset", "set_size", "set"), DEFAULTS["set_size"])).strip().lower()
    set_size = {"0": "2", "2mb": "2", "2": "2", "1": "4", "4mb": "4", "4": "4"}.get(set_size)
    if set_size is None:
        raise ValueError(f"invalid waveset: {pick(args.set_size, ('waveset', 'set_size', 'set'), DEFAULTS['set_size'])!r}")
    opts["set_size"] = set_size

    try:
        opts["poly"] = int(pick(args.poly, ("polyphony", "poly"), DEFAULTS["poly"]))
        opts["cpuload"] = int(pick(args.cpuload, ("cpu_limit", "cpuload"), DEFAULTS["cpuload"]))
        opts["block"] = int(pick(args.block, ("block_frames", "block"), DEFAULTS["block"]))
    except (TypeError, ValueError) as exc:
        raise ValueError(f"invalid numeric config value: {exc}") from exc

    for key in ("reverb", "chorus", "variation"):
        opts[key] = _parse_bool(pick(getattr(args, key), (key,), DEFAULTS[key]))

    tail = pick(args.tail, ("tail",), DEFAULTS["tail"])
    try:
        opts["tail"] = float(tail)
    except (TypeError, ValueError) as exc:
        raise ValueError(f"invalid tail: {tail!r}") from exc

    dur = pick(args.duration, ("duration",), DEFAULTS["duration"])
    if dur is None:
        opts["duration"] = None
    else:
        try:
            opts["duration"] = float(dur)
        except (TypeError, ValueError) as exc:
            raise ValueError(f"invalid duration: {dur!r}") from exc

    reset = str(pick(args.reset, ("reset",), DEFAULTS["reset"])).strip().lower()
    if reset not in ("none", "xg", "gm"):
        raise ValueError(f"invalid reset mode: {reset!r}")
    opts["reset"] = reset
    return opts


def build_parser() -> argparse.ArgumentParser:
    ap = argparse.ArgumentParser(description=__doc__)
    sub = ap.add_subparsers(dest="command", required=True)

    for name in ("render", "play"):
        p = sub.add_parser(name)
        p.add_argument("--midi", required=True, type=pathlib.Path)
        p.add_argument("--out", type=pathlib.Path, default=None)
        p.add_argument("--config", type=pathlib.Path, default=None,
                       help="INI file (default: ./config.ini or repository config.ini)")
        p.add_argument("--rate", type=int, default=None)
        p.add_argument("--set", dest="set_size", default=None)
        p.add_argument("--poly", type=int, default=None)
        p.add_argument("--cpuload", type=int, default=None)
        p.add_argument("--reverb", action=argparse.BooleanOptionalAction, default=None)
        p.add_argument("--chorus", action=argparse.BooleanOptionalAction, default=None)
        p.add_argument("--variation", action=argparse.BooleanOptionalAction, default=None)
        p.add_argument("--tail", type=float, default=None)
        p.add_argument("--duration", type=float, default=None)
        p.add_argument("--block", type=int, default=None)
        p.add_argument("--reset", default=None)
        p.add_argument("--quiet", action="store_true")
    return ap


def main(argv=None) -> int:
    ap = build_parser()
    args = ap.parse_args(argv)
    if args.command == "render":
        if args.out is None:
            ap.error("render requires --out FILE.wav")
        out = args.out
        tmp = None
    else:
        if args.out is not None:
            out = args.out
            tmp = None
        else:
            fd, tmpname = tempfile.mkstemp(suffix=".wav")
            import os

            os.close(fd)
            out = pathlib.Path(tmpname)
            tmp = out

    try:
        opts = _resolve_options(args)
        stats = render_midi(
            args.midi,
            out,
            rate=opts["rate"],
            set_size=opts["set_size"],
            poly=opts["poly"],
            cpuload=opts["cpuload"],
            reverb=opts["reverb"],
            chorus=opts["chorus"],
            variation=opts["variation"],
            tail=opts["tail"],
            duration=opts["duration"],
            block_frames=opts["block"],
            reset=opts["reset"],
            progress=not args.quiet,
        )
        if not args.quiet:
            print(
                f"wrote {out}: {stats['duration']:.2f}s, {stats['rate']} Hz, "
                f"{stats['events_sent']}/{stats['events']} events, "
                f"peak={stats['peak']}, render={stats['elapsed']:.1f}s"
            )
        if args.command == "play":
            play_wav(out)
            if tmp is not None:
                try:
                    tmp.unlink()
                except OSError:
                    pass
    except (EmuError, ValueError, OSError, RuntimeError) as exc:
        print(f"error: {exc}", file=sys.stderr)
        if args.command == "play" and tmp is not None:
            try:
                tmp.unlink()
            except OSError:
                pass
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
