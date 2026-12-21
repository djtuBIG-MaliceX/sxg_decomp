#!/usr/bin/env python3
"""Minimal Windows MIDI-out CLI for an installed S-YXG50 WDM synthesizer.

This is a bridge/reference tool, not the portable reimplementation. It sends
SMF events (and SysEx) to a WinMM MIDI output device. On XP with the Yamaha WDM
driver installed, the S-YXG50 appears as a MIDI Out device named

    YAMAHA XG WDM SoftSynthesizer
    YAMAHA XGlite WDM SoftSynthesizer

and Windows routes its synthesized audio to the desktop audio device. For WAV
recording, use a loopback/Stereo Mix capture or the portable renderer once it is
implemented.

Requires Windows. Uses only ctypes + winmm (no third-party packages).
"""

from __future__ import annotations

import argparse
import ctypes
import ctypes.wintypes as wt
import sys
import time
from dataclasses import dataclass
from pathlib import Path

MHDR_DONE = 0x00000001
MHDR_PREPARED = 0x00000002
TIME_ONESHOT = 0


class MIDIOUTCAPSA(ctypes.Structure):
    _fields_ = [
        ("wMid", wt.WORD),
        ("wPid", wt.WORD),
        ("vDriverVersion", wt.UINT),
        ("szPname", wt.CHAR * 32),
        ("wTechnology", wt.WORD),
        ("wVoices", wt.WORD),
        ("wNotes", wt.WORD),
        ("wChannelMask", wt.WORD),
        ("dwSupport", wt.DWORD),
    ]


class MIDIHDR(ctypes.Structure):
    _fields_ = [
        ("lpData", ctypes.c_void_p),
        ("dwBufferLength", wt.DWORD),
        ("dwBytesRecorded", wt.DWORD),
        ("dwUser", ctypes.c_size_t),
        ("dwFlags", wt.DWORD),
        ("lpNext", ctypes.c_void_p),
        ("reserved", ctypes.c_size_t),
        ("dwOffset", wt.DWORD),
        ("dwReserved", ctypes.c_size_t * 8),
    ]


def _winmm():
    if sys.platform != "win32":
        raise RuntimeError("this bridge requires Windows (winmm)")
    m = ctypes.WinDLL("winmm")
    m.midiOutGetNumDevs.restype = wt.UINT
    m.midiOutGetDevCapsA.argtypes = [ctypes.c_size_t, ctypes.POINTER(MIDIOUTCAPSA), wt.UINT]
    m.midiOutOpen.argtypes = [ctypes.POINTER(ctypes.c_void_p), wt.UINT, ctypes.c_size_t, ctypes.c_size_t, wt.DWORD]
    m.midiOutClose.argtypes = [ctypes.c_void_p]
    m.midiOutShortMsg.argtypes = [ctypes.c_void_p, wt.DWORD]
    m.midiOutLongMsg.argtypes = [ctypes.c_void_p, ctypes.POINTER(MIDIHDR)]
    m.midiOutPrepareHeader.argtypes = [ctypes.c_void_p, ctypes.POINTER(MIDIHDR), wt.UINT]
    m.midiOutUnprepareHeader.argtypes = [ctypes.c_void_p, ctypes.POINTER(MIDIHDR), wt.UINT]
    m.midiOutReset.argtypes = [ctypes.c_void_p]
    m.timeBeginPeriod.argtypes = [wt.UINT]
    m.timeEndPeriod.argtypes = [wt.UINT]
    return m


def list_devices() -> list[tuple[int, str]]:
    winmm = _winmm()
    out = []
    for i in range(winmm.midiOutGetNumDevs()):
        caps = MIDIOUTCAPSA()
        rc = winmm.midiOutGetDevCapsA(i, ctypes.byref(caps), ctypes.sizeof(caps))
        if rc != 0:
            continue
        out.append((i, caps.szPname.split(b"\0", 1)[0].decode("mbcs", "replace")))
    return out


def choose_device(selector: str) -> tuple[int, str]:
    devices = list_devices()
    try:
        idx = int(selector, 10)
        for i, name in devices:
            if i == idx:
                return i, name
        raise ValueError(f"no MIDI output device at index {idx}")
    except ValueError as e:
        if "no MIDI output device" in str(e):
            raise
    needle = selector.lower()
    for i, name in devices:
        if needle in name.lower():
            return i, name
    raise ValueError(f"no MIDI output device matching {selector!r}; use --list")


# ---------------------------------------------------------------------------
# SMF parser

@dataclass
class Event:
    tick: int
    order: int
    track: int
    kind: str  # "midi", "sysex", "tempo", "meta"
    data: bytes
    tempo_us: int = 0


def _read_vlq(buf: bytes, pos: int) -> tuple[int, int]:
    value = 0
    for _ in range(4):
        if pos >= len(buf):
            raise ValueError("truncated variable-length quantity")
        b = buf[pos]
        pos += 1
        value = (value << 7) | (b & 0x7F)
        if not (b & 0x80):
            return value, pos
    raise ValueError("invalid variable-length quantity")


def parse_smf(data: bytes) -> tuple[list[Event], int, int]:
    if data[:4] != b"MThd":
        raise ValueError("not a Standard MIDI File (missing MThd)")
    hlen = int.from_bytes(data[4:8], "big")
    if hlen < 6:
        raise ValueError("bad MThd length")
    fmt = int.from_bytes(data[8:10], "big")
    ntrks = int.from_bytes(data[10:12], "big")
    division = int.from_bytes(data[12:14], "big")
    if division & 0x8000:
        raise ValueError("SMPTE time division is not supported")
    pos = 8 + hlen
    events: list[Event] = []
    order = 0
    for track in range(ntrks):
        if data[pos:pos + 4] != b"MTrk":
            raise ValueError(f"missing MTrk at track {track}")
        length = int.from_bytes(data[pos + 4:pos + 8], "big")
        end = pos + 8 + length
        p = pos + 8
        tick = 0
        running = None
        while p < end:
            delta, p = _read_vlq(data, p)
            tick += delta
            if p >= end:
                break
            status = data[p]
            if status & 0x80:
                p += 1
                if status < 0xF0:
                    running = status
            else:
                if running is None:
                    raise ValueError("running status without prior status")
                status = running
            if status == 0xFF:
                if p >= end:
                    raise ValueError("truncated meta event")
                meta_type = data[p]
                p += 1
                mlen, p = _read_vlq(data, p)
                payload = data[p:p + mlen]
                p += mlen
                if meta_type == 0x51 and len(payload) == 3:
                    tempo = int.from_bytes(payload, "big")
                    events.append(Event(tick, order, track, "tempo", payload, tempo))
                    order += 1
                elif meta_type == 0x2F:
                    pass
                else:
                    events.append(Event(tick, order, track, "meta", payload))
                    order += 1
            elif status in (0xF0, 0xF7):
                slen, p = _read_vlq(data, p)
                payload = data[p:p + slen]
                p += slen
                # Some writers (including AB_Legacy.MID) include the leading
                # F0 inside the SMF payload as well as in the status byte.
                if status == 0xF0:
                    msg = payload if payload.startswith(b"\xF0") else b"\xF0" + payload
                else:
                    msg = b"\xF7" + payload
                events.append(Event(tick, order, track, "sysex", msg))
                order += 1
            elif status >= 0xF1:
                raise ValueError(f"unsupported system message 0x{status:02X}")
            else:
                status_hi = status & 0xF0
                ndata = 1 if status_hi in (0xC0, 0xD0) else 2
                if p + ndata > end:
                    raise ValueError("truncated channel message")
                payload = data[p:p + ndata]
                p += ndata
                events.append(Event(tick, order, track, "midi", bytes([status]) + payload))
                order += 1
        pos = end
    events.sort(key=lambda e: (e.tick, e.order))
    return events, division, fmt


def timing_map(events: list[Event], division: int) -> list[tuple[int, int, float]]:
    """Return (tick, order, seconds) per event using the tempo map."""
    tempos = [(0, 500000)] + [(e.tick, e.tempo_us) for e in events if e.kind == "tempo"]
    tempos.sort()
    # collapse same-tick tempo changes (last wins)
    collapsed = []
    for t, us in tempos:
        if collapsed and collapsed[-1][0] == t:
            collapsed[-1] = (t, us)
        else:
            collapsed.append((t, us))
    result = []
    cur_tick = 0
    cur_sec = 0.0
    ti = 0
    tempo = collapsed[0][1]
    for e in events:
        # advance to event tick, passing tempo changes at intermediate ticks
        while ti + 1 < len(collapsed) and collapsed[ti + 1][0] <= e.tick:
            ntick, ntempo = collapsed[ti + 1]
            cur_sec += (ntick - cur_tick) * tempo / (division * 1_000_000.0)
            cur_tick = ntick
            tempo = ntempo
            ti += 1
        sec = cur_sec + (e.tick - cur_tick) * tempo / (division * 1_000_000.0)
        result.append((e.tick, e.order, sec))
    return result


# ---------------------------------------------------------------------------
# MIDI output

class MidiOut:
    def __init__(self, device_id: int):
        self.winmm = _winmm()
        self.h = ctypes.c_void_p()
        rc = self.winmm.midiOutOpen(ctypes.byref(self.h), device_id, 0, 0, 0)
        if rc != 0:
            raise RuntimeError(f"midiOutOpen failed: MMRESULT {rc}")
        self.winmm.timeBeginPeriod(1)
        self._period = True

    def short(self, status: int, data: bytes):
        msg = status
        if len(data) >= 1:
            msg |= data[0] << 8
        if len(data) >= 2:
            msg |= data[1] << 16
        rc = self.winmm.midiOutShortMsg(self.h, msg & 0xFFFFFFFF)
        if rc != 0:
            raise RuntimeError(f"midiOutShortMsg 0x{msg:06X} failed: {rc}")

    def sysex(self, payload: bytes, timeout: float = 2.0):
        buf = ctypes.create_string_buffer(payload, len(payload))
        hdr = MIDIHDR()
        hdr.lpData = ctypes.cast(buf, ctypes.c_void_p)
        hdr.dwBufferLength = len(payload)
        hdr.dwBytesRecorded = len(payload)
        rc = self.winmm.midiOutPrepareHeader(self.h, ctypes.byref(hdr), ctypes.sizeof(hdr))
        if rc != 0:
            raise RuntimeError(f"midiOutPrepareHeader failed: {rc}")
        try:
            rc = self.winmm.midiOutLongMsg(self.h, ctypes.byref(hdr))
            if rc != 0:
                raise RuntimeError(f"midiOutLongMsg failed: {rc}")
            deadline = time.perf_counter() + timeout
            while not (hdr.dwFlags & MHDR_DONE):
                if time.perf_counter() > deadline:
                    break
                time.sleep(0.001)
        finally:
            self.winmm.midiOutUnprepareHeader(self.h, ctypes.byref(hdr), ctypes.sizeof(hdr))

    def close(self):
        if self._period:
            self.winmm.timeEndPeriod(1)
            self._period = False
        try:
            self.winmm.midiOutReset(self.h)
            self.winmm.midiOutClose(self.h)
        except Exception:
            pass


def cmd_list(_args) -> int:
    for i, name in list_devices():
        print(f"{i}: {name}")
    return 0


def cmd_play(args) -> int:
    raw = Path(args.midi).read_bytes()
    events, division, fmt = parse_smf(raw)
    times = timing_map(events, division)
    playable = [(e, sec) for e, (_, _, sec) in zip(events, times) if e.kind in ("midi", "sysex")]
    print(f"SMF format {fmt}, {len(events)} events, {len(playable)} playable, division {division}, duration {playable[-1][1] if playable else 0:.3f}s")
    if args.dry_run:
        for e, sec in playable[:20]:
            print(f"  {sec:8.3f}s {e.kind:5s} {e.data.hex(' ')}")
        return 0
    dev_id, dev_name = choose_device(args.device)
    print(f"opening MIDI out {dev_id}: {dev_name}")
    out = MidiOut(dev_id)
    try:
        if args.reset:
            # GM On and All Notes Off on all channels is non-intrusive enough
            out.sysex(bytes.fromhex("F0 7E 7F 09 01 F7"))
            for ch in range(16):
                out.short(0xB0 | ch, bytes([123, 0]))
                out.short(0xB0 | ch, bytes([121, 0]))
        start = time.perf_counter()
        speed = max(args.speed, 0.01)
        for e, sec in playable:
            target = sec / speed
            now = time.perf_counter() - start
            delay = target - now
            if delay > 0:
                time.sleep(delay)
            if e.kind == "sysex":
                out.sysex(e.data)
            else:
                out.short(e.data[0], e.data[1:])
        if args.tail > 0:
            time.sleep(args.tail)
    finally:
        out.close()
    return 0


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    sub = ap.add_subparsers(dest="cmd", required=True)

    p = sub.add_parser("list", help="list WinMM MIDI output devices")
    p.set_defaults(func=cmd_list)

    p = sub.add_parser("play", help="play an SMF through a WinMM MIDI out device")
    p.add_argument("--midi", required=True, help="path to .mid file")
    p.add_argument("--device", default="YAMAHA XG WDM SoftSynthesizer",
                   help="device index or name substring")
    p.add_argument("--speed", type=float, default=1.0, help="playback speed multiplier")
    p.add_argument("--tail", type=float, default=0.5, help="seconds to wait after last event")
    p.add_argument("--reset", action="store_true", help="send GM On / All Notes Off before playing")
    p.add_argument("--dry-run", action="store_true", help="parse/print events without opening a device")
    p.set_defaults(func=cmd_play)

    args = ap.parse_args(argv)
    return args.func(args)


if __name__ == "__main__":
    raise SystemExit(main())
