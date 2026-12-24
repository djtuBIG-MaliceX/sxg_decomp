#!/usr/bin/env python3
"""Decode S-YXG50 sxgwave2/4.tbl wave ROMs from sxgbin21/41.tbl metadata.

Supported inputs:
  * original encrypted sxgwaveN.tbl (two-stage obfuscation)
  * the driver's stage-1 buffer (after sub_15E2A, before per-sample XOR)
  * already-plain wave data (mixed signed 8-bit and signed 16-bit LE regions)

Python 3.9+; no external dependencies.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_METADATA = {
    "2MB": ("sxgbin21.tbl", "sxgwave2.tbl"),
    "4MB": ("sxgbin41.tbl", "sxgwave4.tbl"),
}


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def stage1_transform(data: bytes) -> bytes:
    """Inverse of the whole-file transform in sub_15E2A (command 30)."""
    out = bytearray(len(data))
    key = 0x5D
    ctr = 0
    for i, b in enumerate(data):
        t = b ^ key ^ (ctr & 0xFF)
        key = (~key) & 0xFF
        out[i] = (((t << 4) | (t >> 4)) & 0xFF) ^ 0x5C
        ctr = (ctr + 1) & 0xFF
    return bytes(out)


def stage1_inverse(data: bytes) -> bytes:
    """Re-apply the original obfuscation (for tests/round-trips)."""
    out = bytearray(len(data))
    key = 0x5D
    ctr = 0
    for i, plain in enumerate(data):
        v = plain ^ 0x5C
        t = ((v << 4) | (v >> 4)) & 0xFF
        out[i] = t ^ key ^ (ctr & 0xFF)
        key = (~key) & 0xFF
        ctr = (ctr + 1) & 0xFF
    return bytes(out)



SGP2_HEADER = b"UTG VPRM"


def is_sgp2_metadata(data: bytes) -> bool:
    return len(data) >= 0x40 and data[:8] == SGP2_HEADER


def sgp2_stage1_decrypt(data: bytes) -> bytes:
    """First transform (sub_1004C900): flip-byte XOR and nibble rotate."""
    out = bytearray(len(data))
    flip = 0x5B
    for i, b in enumerate(data):
        t = b ^ flip ^ (i & 0xFF)
        out[i] = ((t << 4) | (t >> 4)) & 0xFF
        flip = (~flip) & 0xFF
    return bytes(out)


def sgp2_decrypt_plain(data: bytes) -> bytes:
    """Plain PCM: pair-swap the stage-1 output (matches sxgdat6l.dec)."""
    s1 = bytearray(sgp2_stage1_decrypt(data))
    for i in range(0, len(s1) - 1, 2):
        s1[i], s1[i + 1] = s1[i + 1], s1[i]
    return bytes(s1)


def parse_sgp2_metadata(data: bytes) -> dict:
    if not is_sgp2_metadata(data):
        raise ValueError("not an SGP2 UTG VPRM metadata file")
    offsets = list(struct.unpack_from("<10I", data, 0x18))
    present = [o != 0xFFFFFFFF for o in offsets]
    sizes = [0] * 10
    for i, start in enumerate(offsets):
        if not present[i]:
            continue
        end = len(data)
        for j in range(i + 1, 10):
            if present[j] and offsets[j] > start:
                end = offsets[j]
                break
        if start < 0x40 or end < start or end > len(data):
            raise ValueError("SGP2 section out of range")
        sizes[i] = end - start
    voices = 0
    if present[2]:
        first = struct.unpack_from("<I", data, offsets[2])[0]
        voices = (first - offsets[2]) // 4
    params = 0
    if present[3]:
        first = struct.unpack_from("<I", data, offsets[3])[0]
        params = (first - offsets[3]) // 4
    samples = []
    if present[6]:
        sec = data[offsets[6] : offsets[6] + sizes[6]]
        for i in range(len(sec) // 20):
            r = sec[i * 20 : i * 20 + 20]
            anchor_words, attack, loop = struct.unpack_from("<III", r, 8)
            anchor = anchor_words * 4
            start = anchor - 2 * attack
            end = anchor + 2 * loop
            samples.append(
                {
                    "index": i,
                    "anchor": anchor,
                    "attack_frames": attack,
                    "loop_frames": loop,
                    "start": start,
                    "end": end,
                    "flags": r[6],
                    "pitch_offset_byte": r[3],
                    "raw": r.hex(),
                }
            )
    drums = sizes[8] // 24 if present[8] else 0
    return {
        "format": "sgp2-utg-vprm",
        "magic": data[:23].split(b"\0", 1)[0].decode("ascii", "replace"),
        "offsets": offsets,
        "sizes": sizes,
        "present": present,
        "voices": voices,
        "params": params,
        "samples": samples,
        "drums": drums,
    }


def sgp2_smoothness(data: bytes, meta: dict) -> float:
    total = 0
    count = 0
    for rec in meta["samples"][:64]:
        s, e = rec["start"], rec["end"]
        if s < 0 or e > len(data) or e - s < 4:
            continue
        n = min((e - s) // 2, 256)
        for i in range(1, n):
            prev = struct.unpack_from("<h", data, s + (i - 1) * 2)[0]
            cur = struct.unpack_from("<h", data, s + i * 2)[0]
            total += abs(cur - prev)
            count += 1
    return total / count if count else 1e9


def decode_sgp2(data: bytes, meta: dict, fmt: str) -> tuple[bytes, str]:
    if fmt == "plain":
        return data, "sgp2-plain"
    if fmt in ("sgp2-runtime", "runtime"):
        return bytes(b ^ 0x5A for b in data), "sgp2-runtime"
    if fmt == "stage1":
        out = bytearray(data)
        for i in range(0, len(out) - 1, 2):
            out[i], out[i + 1] = out[i + 1], out[i]
        return bytes(out), "sgp2-stage1"
    if fmt in ("encrypted", "sgp2"):
        return sgp2_decrypt_plain(data), "sgp2-encrypted"
    if fmt != "auto":
        raise ValueError(f"unknown SGP2 format: {fmt}")
    candidates = {
        "sgp2-plain": data,
        "sgp2-runtime": bytes(b ^ 0x5A for b in data),
        "sgp2-encrypted": sgp2_decrypt_plain(data),
    }
    scored = sorted((sgp2_smoothness(dec, meta), name, dec) for name, dec in candidates.items())
    _, name, dec = scored[0]
    return dec, name


def parse_metadata(meta: bytes) -> dict:
    if len(meta) < 0x64:
        raise ValueError("metadata file shorter than 100-byte header")
    magic = meta[0:16].split(b"\0", 1)[0].decode("ascii", "replace")
    wave_name = meta[0x10:0x20].split(b"\0", 1)[0].decode("ascii", "replace")
    sizes = list(struct.unpack_from("<17I", meta, 0x20))
    sections = []
    off = 0x64
    for i, size in enumerate(sizes):
        sections.append({"index": i, "offset": off, "size": size})
        off += size
    if off != len(meta):
        # tolerate trailing data but report it
        trailing = len(meta) - off
    else:
        trailing = 0

    sec16 = meta[sections[16]["offset"] : sections[16]["offset"] + sections[16]["size"]]
    records = []
    for idx in range(len(sec16) // 16):
        r = sec16[idx * 16 : (idx + 1) * 16]
        a = (r[3] << 16) | (r[4] << 8) | r[5]
        b = (r[6] << 16) | (r[7] << 8) | r[8]
        c = (r[9] << 16) | (r[10] << 8) | r[11]
        flags = r[12]
        lo = r[14]
        hi = r[15] & 0x7F
        is_8bit = bool(flags & 0x80)
        scale = 1 if is_8bit else 2
        start = c - scale * a
        end = c + scale * b
        records.append(
            {
                "index": idx,
                "flags0": r[0],
                "byte1": r[1],
                "byte2": r[2],
                "a_before": a,
                "b_after": b,
                "anchor": c,
                "scale": scale,
                "start": start,
                "end": end,
                "length": end - start,
                "flags12": flags,
                "bit_depth": 8 if is_8bit else 16,
                "key_low": lo,
                "key_high": hi,
                "raw": r.hex(),
            }
        )
    return {
        "magic": magic,
        "wave_name": wave_name,
        "sizes": sizes,
        "sections": sections,
        "trailing_bytes": trailing,
        "records": records,
    }


def ror8(x: int, n: int) -> int:
    n &= 7
    return ((x >> n) | (x << (8 - n))) & 0xFF


def decode_sxgmasys(data: bytes) -> tuple[bytes, int, list[str]]:
    """Decode sxgmasys.tbl: XOR + rotate-right; byte 44 is restored."""
    if len(data) < 108:
        raise ValueError("sxgmasys.tbl must be 108 bytes")
    payload = bytearray(data[16:108])
    key = 0xEB if (payload[44] & 0x10) else 0xAC
    rot = 5 if key == 0xEB else 1
    for i in range(92):
        payload[i] ^= key
    tmp44 = payload[44]
    for i in range(92):
        payload[i] = ror8(payload[i], rot)
    payload[44] = tmp44
    strings = []
    i = 0
    while i < len(payload):
        if 32 <= payload[i] < 127:
            j = i
            while j < len(payload) and 32 <= payload[j] < 127:
                j += 1
            if j - i >= 4:
                strings.append(payload[i:j].decode("ascii", "replace"))
            i = j
        else:
            i += 1
    return bytes(data[:16]) + bytes(payload), key, strings


def union_ranges(ranges: list[tuple[int, int]]) -> list[tuple[int, int]]:
    ranges = sorted((s, e) for s, e in ranges if e > s)
    out: list[list[int]] = []
    for s, e in ranges:
        if not out or s > out[-1][1]:
            out.append([s, e])
        elif e > out[-1][1]:
            out[-1][1] = e
    return [(s, e) for s, e in out]


def sample_ranges(meta: dict, bit_depth: int | None = None, wave_size: int | None = None):
    ranges = []
    for r in meta["records"]:
        if bit_depth is not None and r["bit_depth"] != bit_depth:
            continue
        s, e = r["start"], r["end"]
        if s < 0 or e < s:
            continue
        if wave_size is not None:
            if s >= wave_size:
                continue
            e = min(e, wave_size)
        if e > s:
            ranges.append((s, e))
    return union_ranges(ranges)


def xor_ranges(data: bytes, ranges: list[tuple[int, int]], value: int) -> bytes:
    out = bytearray(data)
    for s, e in ranges:
        for i in range(s, e):
            out[i] ^= value
    return bytes(out)


def smoothness_score(data: bytes, meta: dict) -> float:
    """Lower is more PCM-like. Used only by --format auto."""
    samples = []
    for depth in (8, 16):
        ranges = sample_ranges(meta, depth, len(data))
        total_len = sum(e - s for s, e in ranges)
        if total_len < 32:
            continue
        # sample a bounded set of bytes from the beginning of each range
        vals = []
        for s, e in ranges[:64]:
            take = min(e - s, 4096)
            if depth == 8:
                vals.extend((b - 256 if b >= 128 else b) for b in data[s : s + take])
            else:
                take &= ~1
                for i in range(0, take, 2):
                    v = struct.unpack_from("<h", data, s + i)[0]
                    vals.append(v >> 8)  # scale 16-bit into 8-bit-ish units
        if len(vals) >= 2:
            diffs = sum(abs(vals[i + 1] - vals[i]) for i in range(len(vals) - 1))
            samples.append(diffs / (len(vals) - 1))
    return min(samples) if samples else 1e9


def decode(data: bytes, meta: dict, fmt: str) -> tuple[bytes, str]:
    """Return (decoded, effective_format).

    The mode-1/mode-2 voice paths convert the stage-1 bytes to signed PCM by
    XORing every sample byte with 0xDC: 8-bit samples use byte^0xDC, while
    16-bit samples use ((word^0x5CDC)-0x8000), which is the signed 16-bit value
    of word^0xDCDC (both bytes XORed with 0xDC).  Thus the union of both 8-bit
    and 16-bit sample regions receives the same byte-wise 0xDC XOR.
    """
    all_ranges = sample_ranges(meta, None, len(data))
    plain_candidate = xor_ranges(data, all_ranges, 0xDC)
    if fmt == "plain":
        return data, "plain"
    if fmt == "stage1":
        return plain_candidate, "stage1"
    if fmt == "encrypted":
        return xor_ranges(stage1_transform(data), all_ranges, 0xDC), "encrypted"
    if fmt != "auto":
        raise ValueError(f"unknown format: {fmt}")

    candidates = {
        "plain": data,
        "stage1": plain_candidate,
        "encrypted": xor_ranges(stage1_transform(data), all_ranges, 0xDC),
    }
    scored = sorted((smoothness_score(dec, meta), name, dec) for name, dec in candidates.items())
    best_score, best_name, best = scored[0]
    return best, best_name


def find_wave_file(meta_path: Path, meta: dict, explicit: str | None) -> Path:
    if explicit:
        return Path(explicit)
    name = meta["wave_name"]
    candidates = [meta_path.parent / name, meta_path.parent / name.lower(), ROOT / name.lower()]
    for p in candidates:
        if p.exists():
            return p
    raise FileNotFoundError(f"cannot find wave file {name!r} next to {meta_path}")


def cmd_info(args) -> int:
    raw_meta = Path(args.meta).read_bytes()
    if is_sgp2_metadata(raw_meta):
        meta = parse_sgp2_metadata(raw_meta)
        print(f"metadata: {args.meta}")
        print("  format: sgp2-utg-vprm")
        print(f"  magic: {meta['magic']!r}")
        print(f"  bank_map: {meta['sizes'][0]} bytes (128x128)")
        print(f"  voices: {meta['voices']}, params: {meta['params']}")
        print(f"  samples: {len(meta['samples'])} (16-bit PCM geometry)")
        print(f"  drum_setup: {meta['drums']} entries")
        print(f"  sections: {meta['sizes']}")
        return 0
    meta = parse_metadata(raw_meta)
    recs = meta["records"]
    by_depth = {8: 0, 16: 0}
    for r in recs:
        by_depth[r["bit_depth"]] += 1
    print(f"metadata: {args.meta}")
    print(f"  magic: {meta['magic']!r}")
    print(f"  wave: {meta['wave_name']}")
    print(f"  records: {len(recs)} (8-bit {by_depth[8]}, 16-bit {by_depth[16]})")
    print(f"  sections: {len(meta['sections'])}, sizes: {meta['sizes']}")
    return 0


def cmd_decrypt(args) -> int:
    meta_path = Path(args.meta)
    meta_bytes = meta_path.read_bytes()
    if is_sgp2_metadata(meta_bytes):
        meta = parse_sgp2_metadata(meta_bytes)
        wave_path = find_wave_file(meta_path, {"wave_name": "sxgdat6l.tbl"}, args.wave)
        raw = wave_path.read_bytes()
        decoded, effective = decode_sgp2(raw, meta, args.format)
        out_path = Path(args.out) if args.out else Path("decrypted") / wave_path.name
        out_path.parent.mkdir(parents=True, exist_ok=True)
        out_path.write_bytes(decoded)
        print(f"input format: {effective}")
        print(f"wave in:  {wave_path} ({len(raw)} bytes, sha256 {sha256(raw)})")
        print(f"wave out: {out_path} ({len(decoded)} bytes, sha256 {sha256(decoded)})")
        print(f"metadata: {meta_path} ({len(meta_bytes)} bytes, sha256 {sha256(meta_bytes)})")
        print(f"records:  {len(meta['samples'])} (16-bit PCM)")
        if args.manifest:
            manifest = {
                "metadata_file": meta_path.name,
                "metadata_sha256": sha256(meta_bytes),
                "wave_input": wave_path.name,
                "wave_input_sha256": sha256(raw),
                "wave_output": out_path.name,
                "wave_output_sha256": sha256(decoded),
                "input_format": effective,
                "output_layout": "SGP2 two-stage decode: flip/rotate stage then adjacent-pair swap; signed 16-bit LE PCM (runtime buffer XORs 0x5A, removed by the sample reader)",
                "samples": meta["samples"],
            }
            Path(args.manifest).write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
        return 0
    meta = parse_metadata(meta_bytes)
    wave_path = find_wave_file(meta_path, meta, args.wave)
    raw = wave_path.read_bytes()
    decoded, effective = decode(raw, meta, args.format)
    out_path = Path(args.out) if args.out else Path("decrypted") / wave_path.name
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_bytes(decoded)

    print(f"input format: {effective}")
    print(f"wave in:  {wave_path} ({len(raw)} bytes, sha256 {sha256(raw)})")
    print(f"wave out: {out_path} ({len(decoded)} bytes, sha256 {sha256(decoded)})")
    print(f"metadata: {meta_path} ({len(meta_bytes)} bytes, sha256 {sha256(meta_bytes)})")
    print(f"records:  {len(meta['records'])} (8-bit {sum(1 for r in meta['records'] if r['bit_depth'] == 8)}, 16-bit {sum(1 for r in meta['records'] if r['bit_depth'] == 16)})")
    if args.manifest:
        manifest = {
            "metadata_file": meta_path.name,
            "metadata_sha256": sha256(meta_bytes),
            "wave_input": wave_path.name,
            "wave_input_sha256": sha256(raw),
            "wave_output": out_path.name,
            "wave_output_sha256": sha256(decoded),
            "input_format": effective,
            "output_layout": "stage1 whole-file transform; all sample regions [anchor-scale*A, anchor+scale*B) XOR 0xDC per byte (signed 8-bit PCM; signed 16-bit LE PCM for 16-bit records because the engine uses ((word^0x5CDC)-0x8000) == signed16(word^0xDCDC))",
            "records": meta["records"],
        }
        Path(args.manifest).write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    return 0


def cmd_sys(args) -> int:
    src = Path(args.input)
    raw = src.read_bytes()
    decoded, key, strings = decode_sxgmasys(raw)
    if args.out:
        out = Path(args.out)
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_bytes(decoded)
        print(f"wrote {out} ({len(decoded)} bytes, sha256 {sha256(decoded)})")
    print(f"input: {src} ({len(raw)} bytes, sha256 {sha256(raw)})")
    print(f"payload key: 0x{key:02X}, rotation: {5 if key == 0xEB else 1}")
    print("ASCII strings:", strings)
    print(f"payload[44]=0x{decoded[16 + 44]:02X}, payload[68]=0x{decoded[16 + 68]:02X}, "
          f"payload[76]=0x{decoded[16 + 76]:02X}, payload[84]=0x{decoded[16 + 84]:02X}")
    return 0


def cmd_roundtrip(args) -> int:
    meta = parse_metadata(Path(args.meta).read_bytes())
    wave = Path(args.wave).read_bytes()
    stage1 = stage1_transform(wave)
    if stage1_inverse(stage1) != wave:
        print("stage1 inverse mismatch", file=sys.stderr)
        return 1
    ranges = sample_ranges(meta, None, len(wave))
    plain = xor_ranges(stage1, ranges, 0xDC)
    re_enc = xor_ranges(plain, ranges, 0xDC)
    if re_enc != stage1:
        print("sample-region roundtrip mismatch", file=sys.stderr)
        return 1
    print("roundtrip OK")
    return 0


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    sub = ap.add_subparsers(dest="cmd", required=True)

    p = sub.add_parser("info", help="summarize metadata")
    p.add_argument("--meta", default=str(ROOT / "sxgbin21.tbl"))
    p.set_defaults(func=cmd_info)

    p = sub.add_parser("decrypt", help="decode wave ROM to plain sample data")
    p.add_argument("--meta", default=str(ROOT / "sxgbin21.tbl"))
    p.add_argument("--wave", default=None, help="encrypted wave file (default: name from metadata)")
    p.add_argument("--set", choices=sorted(DEFAULT_METADATA), default=None,
                   help="select 2MB or 4MB table pair from repository root")
    p.add_argument("--format", choices=["auto", "encrypted", "stage1", "plain", "sgp2-runtime"], default="auto")
    p.add_argument("--out", default=None)
    p.add_argument("--manifest", default=None)
    p.set_defaults(func=cmd_decrypt)

    p = sub.add_parser("roundtrip", help="verify stage1 + sample-region XOR round-trip")
    p.add_argument("--meta", default=str(ROOT / "sxgbin21.tbl"))
    p.add_argument("--wave", default=str(ROOT / "sxgwave2.tbl"))
    p.set_defaults(func=cmd_roundtrip)

    p = sub.add_parser("sys", help="decode sxgmasys.tbl")
    p.add_argument("--input", default=str(ROOT / "sxgmasys.tbl"))
    p.add_argument("--out", default=None)
    p.set_defaults(func=cmd_sys)

    args = ap.parse_args(argv)
    if getattr(args, "set", None):
        meta_name, wave_name = DEFAULT_METADATA[args.set]
        args.meta = str(ROOT / meta_name)
        if getattr(args, "wave", None) is None:
            args.wave = str(ROOT / wave_name)
    return args.func(args)


if __name__ == "__main__":
    raise SystemExit(main())
