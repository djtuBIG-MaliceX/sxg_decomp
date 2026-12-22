#!/usr/bin/env python3
"""User-mode harness for executing the original 32-bit S-YXG50 synth engine.

This is an exploratory/validation tool: it maps ``sxgxgwdm.sys`` into a
Unicorn x86-32 address space, stubs the NT/PortCls imports, and lets us call
the driver's internal command dispatcher directly without Windows XP.

The long-term target is a portable reimplementation; this harness is used to
run the reference engine and capture PCM for comparison.
"""

from __future__ import annotations

import argparse
import ctypes
import pathlib
import struct
import sys
from dataclasses import dataclass

import pefile
from unicorn import (
    UC_ARCH_X86,
    UC_MODE_32,
    UC_HOOK_CODE,
    UC_HOOK_MEM_INVALID,
    UC_MEM_READ_UNMAPPED,
    UC_MEM_WRITE_UNMAPPED,
    UC_MEM_FETCH_UNMAPPED,
    Uc,
    UcError,
)
from unicorn.x86_const import (
    UC_X86_REG_EAX,
    UC_X86_REG_EBX,
    UC_X86_REG_ECX,
    UC_X86_REG_EDX,
    UC_X86_REG_ESI,
    UC_X86_REG_EDI,
    UC_X86_REG_EBP,
    UC_X86_REG_ESP,
    UC_X86_REG_EIP,
    UC_X86_REG_EFLAGS,
)

ROOT = pathlib.Path(__file__).resolve().parent.parent
DRIVER_PATH = ROOT / "sxgxgwdm.sys"
IMAGE_BASE = 0x10000
STACK_BASE = 0x10000000
STACK_SIZE = 0x200000
STACK_TOP = STACK_BASE + STACK_SIZE - 0x1000
HEAP_BASE = 0x20000000
HEAP_SIZE = 0x4000000  # 64 MB
STUB_BASE = 0x30000000
STUB_SIZE = 0x10000
SENTINEL = 0x3000F000
PAGE_ZERO = 0x0


class EmuError(RuntimeError):
    pass


@dataclass
class ImportStub:
    name: str
    address: int


class SxgEmulator:
    def __init__(self, driver_path: pathlib.Path = DRIVER_PATH, trace: bool = False):
        self.driver_path = pathlib.Path(driver_path)
        self.trace = trace
        self.pe = pefile.PE(str(self.driver_path), fast_load=False)
        self.uc = Uc(UC_ARCH_X86, UC_MODE_32)
        self.heap_next = HEAP_BASE
        self.heap_blocks: dict[int, bytearray] = {}
        self.alloc_log: list[tuple[int, int, int]] = []
        self.perf_counter = 0x100000
        self.filetick = 133000000000000000
        self.stubs: dict[int, ImportStub] = {}
        self._api_names: dict[str, int] = {}
        self._call_depth = 0
        self._last_eip = 0
        self._setup_memory()
        self._setup_imports()
        self._setup_hooks()

    # ---- memory helpers -------------------------------------------------

    def _setup_memory(self) -> None:
        image_size = (self.pe.OPTIONAL_HEADER.SizeOfImage + 0xFFF) & ~0xFFF
        self.uc.mem_map(IMAGE_BASE, image_size)
        img = self.pe.get_memory_mapped_image()
        self.uc.mem_write(IMAGE_BASE, img)
        self.uc.mem_map(PAGE_ZERO, 0x1000)
        self.uc.mem_map(STACK_BASE, STACK_SIZE)
        self.uc.mem_map(HEAP_BASE, HEAP_SIZE)
        self.uc.mem_map(STUB_BASE, STUB_SIZE)
        # ret instruction at each stub; the code hook normally intercepts.
        self.uc.mem_write(STUB_BASE, b"\xC3" * STUB_SIZE)

    def _stub_for(self, name: str) -> int:
        if name in self._api_names:
            return self._api_names[name]
        idx = len(self._api_names)
        addr = STUB_BASE + 0x100 + idx * 0x10
        self._api_names[name] = addr
        self.stubs[addr] = ImportStub(name, addr)
        return addr

    def _setup_imports(self) -> None:
        for entry in self.pe.DIRECTORY_ENTRY_IMPORT:
            dll = entry.dll.decode("ascii", "replace")
            for imp in entry.imports:
                name = imp.name.decode("ascii", "replace") if imp.name else f"{dll}_ord_{imp.ordinal}"
                addr = self._stub_for(name)
                self.write_u32(imp.address, addr)

    def _setup_hooks(self) -> None:
        self.uc.hook_add(
            UC_HOOK_CODE,
            self._hook_code,
            begin=STUB_BASE,
            end=STUB_BASE + STUB_SIZE - 1,
        )
        self.uc.hook_add(UC_HOOK_MEM_INVALID, self._hook_mem_invalid)

    def _hook_mem_invalid(self, uc, access, address, size, value, user_data):
        eip = uc.reg_read(UC_X86_REG_EIP)
        esp = uc.reg_read(UC_X86_REG_ESP)
        print(
            f"[emu] invalid memory access: access={access} addr=0x{address:08X} "
            f"size={size} value=0x{value:X} eip=0x{eip:08X} esp=0x{esp:08X}",
            file=sys.stderr,
        )
        return False

    def read_u8(self, addr: int) -> int:
        return self.uc.mem_read(addr, 1)[0]

    def write_u8(self, addr: int, value: int) -> None:
        self.uc.mem_write(addr, bytes([value & 0xFF]))

    def read_u16(self, addr: int) -> int:
        return struct.unpack("<H", self.uc.mem_read(addr, 2))[0]

    def write_u16(self, addr: int, value: int) -> None:
        self.uc.mem_write(addr, struct.pack("<H", value & 0xFFFF))

    def read_u32(self, addr: int) -> int:
        return struct.unpack("<I", self.uc.mem_read(addr, 4))[0]

    def write_u32(self, addr: int, value: int) -> None:
        self.uc.mem_write(addr, struct.pack("<I", value & 0xFFFFFFFF))

    def read_bytes(self, addr: int, size: int) -> bytes:
        return bytes(self.uc.mem_read(addr, size))

    def write_bytes(self, addr: int, data: bytes) -> None:
        self.uc.mem_write(addr, data)

    def alloc(self, size: int, tag: int = 0) -> int:
        if size <= 0:
            return 0
        size = (size + 15) & ~15
        ptr = self.heap_next
        if ptr + size > HEAP_BASE + HEAP_SIZE:
            raise EmuError("emulated pool exhausted")
        self.heap_next += size
        self.heap_blocks[ptr] = bytearray(size)
        self.alloc_log.append((ptr, size, tag))
        # Pool is zeroed for determinism in this harness.
        self.write_bytes(ptr, b"\0" * size)
        return ptr

    def alloc_bytes(self, data: bytes, tag: int = 0) -> int:
        ptr = self.alloc(len(data), tag)
        self.write_bytes(ptr, data)
        return ptr

    # ---- API stubs ------------------------------------------------------

    def _ret_api(self, ret: int, eax: int = 0, edx: int = 0, pop: int = 0) -> None:
        self.uc.reg_write(UC_X86_REG_EAX, eax & 0xFFFFFFFF)
        self.uc.reg_write(UC_X86_REG_EDX, edx & 0xFFFFFFFF)
        self.uc.reg_write(UC_X86_REG_ESP, self.uc.reg_read(UC_X86_REG_ESP) + 4 + pop)
        self.uc.reg_write(UC_X86_REG_EIP, ret)

    def _hook_code(self, uc, address: int, size: int, user_data) -> None:
        stub = self.stubs.get(address)
        if stub is None:
            return
        esp = uc.reg_read(UC_X86_REG_ESP)
        ret = self.read_u32(esp)
        name = stub.name
        if self.trace:
            args = [self.read_u32(esp + 4 + 4 * i) for i in range(6)]
            print(f"[emu] api {name}({', '.join(hex(x) for x in args)}) ret=0x{ret:08X}", file=sys.stderr)

        if name == "ExAllocatePoolWithTag":
            pool_type = self.read_u32(esp + 4)
            nbytes = self.read_u32(esp + 8)
            tag = self.read_u32(esp + 12)
            ptr = self.alloc(nbytes, tag)
            self._ret_api(ret, eax=ptr, pop=12)
        elif name == "ExFreePool":
            self._ret_api(ret, pop=4)
        elif name == "KeQueryPerformanceCounter":
            out = self.read_u32(esp + 4)
            self.perf_counter += 1000
            val = self.perf_counter
            if out:
                self.write_u32(out, val & 0xFFFFFFFF)
                self.write_u32(out + 4, val >> 32)
            self._ret_api(ret, eax=val & 0xFFFFFFFF, edx=val >> 32, pop=4)
        elif name == "KeQuerySystemTime":
            out = self.read_u32(esp + 4)
            self.filetick += 10000
            if out:
                self.write_u32(out, self.filetick & 0xFFFFFFFF)
                self.write_u32(out + 4, self.filetick >> 32)
            self._ret_api(ret, pop=4)
        elif name == "RtlExtendedLargeIntegerDivide":
            low = self.read_u32(esp + 4)
            high = self.read_u32(esp + 8)
            divisor = self.read_u32(esp + 12)
            rem_ptr = self.read_u32(esp + 16)
            dividend = (high << 32) | low
            if divisor == 0:
                q = r = 0
            else:
                q, r = divmod(dividend, divisor)
            if rem_ptr:
                self.write_u32(rem_ptr, r & 0xFFFFFFFF)
            self._ret_api(ret, eax=q & 0xFFFFFFFF, edx=(q >> 32) & 0xFFFFFFFF, pop=16)
        elif name == "RtlExtendedIntegerMultiply":
            low = self.read_u32(esp + 4)
            high = self.read_u32(esp + 8)
            mul = self.read_u32(esp + 12)
            val = ((high << 32) | low) * ctypes.c_int32(mul).value
            val &= 0xFFFFFFFFFFFFFFFF
            self._ret_api(ret, eax=val & 0xFFFFFFFF, edx=(val >> 32) & 0xFFFFFFFF, pop=12)
        elif name == "memmove":
            dst = self.read_u32(esp + 4)
            src = self.read_u32(esp + 8)
            count = self.read_u32(esp + 12)
            data = self.read_bytes(src, count)
            self.write_bytes(dst, data)
            self._ret_api(ret, eax=dst, pop=0)
        elif name in ("KeSaveFloatingPointState", "KeInitializeSpinLock", "ExFreePool"):
            self._ret_api(ret, pop=4)
        elif name == "KeRestoreFloatingPointState":
            self._ret_api(ret, pop=4)
        elif name == "KfAcquireSpinLock":
            self._ret_api(ret, eax=0, pop=4)
        elif name == "KfReleaseSpinLock":
            self._ret_api(ret, pop=8)
        elif name == "KefAcquireSpinLockAtDpcLevel":
            self._ret_api(ret, pop=4)
        elif name == "KefReleaseSpinLockFromDpcLevel":
            self._ret_api(ret, pop=4)
        elif name == "InterlockedIncrement":
            ptr = self.read_u32(esp + 4)
            v = (self.read_u32(ptr) + 1) & 0xFFFFFFFF
            self.write_u32(ptr, v)
            self._ret_api(ret, eax=v, pop=4)
        elif name == "InterlockedDecrement":
            ptr = self.read_u32(esp + 4)
            v = (self.read_u32(ptr) - 1) & 0xFFFFFFFF
            self.write_u32(ptr, v)
            self._ret_api(ret, eax=v, pop=4)
        elif name == "_allmul":
            a = self.read_u32(esp + 4) | (self.read_u32(esp + 8) << 32)
            b = self.read_u32(esp + 12) | (self.read_u32(esp + 16) << 32)
            v = (a * b) & 0xFFFFFFFFFFFFFFFF
            self._ret_api(ret, eax=v & 0xFFFFFFFF, edx=(v >> 32) & 0xFFFFFFFF, pop=16)
        elif name == "_alldiv":
            a = self.read_u32(esp + 4) | (self.read_u32(esp + 8) << 32)
            b = self.read_u32(esp + 12) | (self.read_u32(esp + 16) << 32)
            if a & (1 << 63):
                a -= 1 << 64
            if b & (1 << 63):
                b -= 1 << 64
            if b == 0:
                v = 0
            else:
                v = abs(a) // abs(b)
                if (a < 0) ^ (b < 0):
                    v = -v
            v &= 0xFFFFFFFFFFFFFFFF
            self._ret_api(ret, eax=v & 0xFFFFFFFF, edx=(v >> 32) & 0xFFFFFFFF, pop=16)
        else:
            if self.trace:
                print(f"[emu] UNIMPLEMENTED API {name}", file=sys.stderr)
            # Best-effort default: return 0 with one stack argument popped.
            self._ret_api(ret, eax=0, pop=4)

    # ---- calling helper -------------------------------------------------

    def call(self, va: int, args: tuple[int, ...] = (), count: int = 0, timeout: int = 0) -> int:
        esp = STACK_TOP - 4 * (len(args) + 1)
        self.write_u32(esp, SENTINEL)
        for i, arg in enumerate(args):
            self.write_u32(esp + 4 + 4 * i, arg & 0xFFFFFFFF)
        self.uc.reg_write(UC_X86_REG_ESP, esp)
        self.uc.reg_write(UC_X86_REG_EBP, 0)
        self.uc.reg_write(UC_X86_REG_EIP, va)
        try:
            self.uc.emu_start(va, SENTINEL, timeout=timeout, count=count)
        except UcError as exc:
            eip = self.uc.reg_read(UC_X86_REG_EIP)
            esp_now = self.uc.reg_read(UC_X86_REG_ESP)
            raise EmuError(f"emulation stopped at 0x{eip:08X} (esp=0x{esp_now:08X}): {exc}") from exc
        return self.uc.reg_read(UC_X86_REG_EAX)

    def cmd(self, command: int, arg1: int = 0, arg2: int = 0) -> int:
        return self.call(0x15EE8, (command, arg1, arg2))

    def cmd17(self, sub: int, arg: int = 0) -> int:
        return self.cmd(17, sub, arg)

    # ---- engine setup ---------------------------------------------------

    def install_hooks_for_engine(self) -> None:
        """Patch/override CPU detection so mode 1 (x87) is selected."""
        # Hook sub_1618F and sub_1876C by replacing their first byte with a
        # stub jump is not necessary: we implement them in a code hook below.
        self.uc.hook_add(
            UC_HOOK_CODE,
            self._hook_engine_override,
            begin=0x1618F,
            end=0x16219,
        )

    def _hook_engine_override(self, uc, address: int, size: int, user_data) -> None:
        if address != 0x1618F:
            return
        esp = uc.reg_read(UC_X86_REG_ESP)
        ret = self.read_u32(esp)
        a1 = self.read_u32(esp + 4)
        a2 = self.read_u32(esp + 8)
        # Match sub_1618F's observable behavior for a mode-1 x87 CPU.
        if a2 != 0:
            self.write_u32(0x57394, 0)  # timing helper disabled
            self.write_u32(0x57238, 1)  # mode 1: x87
            self.write_u32(0x5739C, 0)
            result = 1
        elif a1 == 1:
            result = 1
            self.write_u32(0x57238, 1)
        else:
            result = 0
        self._ret_api(ret, eax=result, pop=8)

    def init_engine(self) -> int:
        return self.cmd(2)

    # ---- engine data / commands ----------------------------------------

    def load_metadata(self, set_size: str = "2") -> int:
        name = "sxgbin21.tbl" if set_size == "2" else "sxgbin41.tbl"
        data = (ROOT / name).read_bytes()
        ptr = self.alloc_bytes(data, 0x6D6457)
        self.metadata_ptr = ptr
        return self.cmd17(0x14, ptr)

    def load_wave_rom(self, set_size: str = "2") -> int:
        name = "sxgwave2.tbl" if set_size == "2" else "sxgwave4.tbl"
        data = (ROOT / name).read_bytes()
        ptr = self.alloc_bytes(data, 0x6D6457)
        self.wave_source_ptr = ptr
        return self.cmd(30, ptr, len(data))

    def reset_synth(self) -> list[int]:
        return [self.cmd17(sub, 0) for sub in (0x20, 0x40, 0x50, 0x05)]

    def push_short(self, status: int, d1: int = 0, d2: int = 0) -> int:
        packed = (status & 0xFF) | ((d1 & 0xFF) << 8) | ((d2 & 0xFF) << 16)
        return self.cmd17(0x60, packed)

    def push_long(self, data: bytes) -> int:
        # Reuse a scratch area; sub_303BB copies all bytes into the engine ring.
        if not hasattr(self, "_long_buf"):
            self._long_buf = self.alloc(0x10000, 0x6D6457)
            self._long_hdr = self.alloc(8, 0x6D6457)
        if len(data) > 0x10000:
            raise EmuError("SysEx message too long for scratch buffer")
        self.write_bytes(self._long_buf, data)
        self.write_u32(self._long_hdr, self._long_buf)
        self.write_u32(self._long_hdr + 4, len(data))
        return self.cmd17(0x61, self._long_hdr)

    def drain(self) -> int:
        return self.cmd17(0x00, 0)

    def send_short(self, status: int, d1: int = 0, d2: int = 0) -> list[int]:
        return [self.push_short(status, d1, d2), self.drain()]

    def send_long(self, data: bytes) -> list[int]:
        return [self.push_long(data), self.drain()]

    def render_into(self, buf: int, frames: int, zero: bool = True) -> int:
        if zero:
            self.write_bytes(buf, b"\0" * (frames * 4))
        # The normal driver API ticks command 17/0 before each render so
        # pending work-item state transitions (including NRPN decay) run.
        self.drain()
        return self.cmd(7, buf, frames)

    def render(self, frames: int) -> tuple[int, int, bytes]:
        buf = self.alloc(frames * 4, 0x6D6457)
        result = self.render_into(buf, frames)
        return result, buf, self.read_bytes(buf, frames * 4)


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--trace", action="store_true")
    ap.add_argument("--probe", action="store_true", help="only initialize and print status")
    args = ap.parse_args(argv)

    emu = SxgEmulator(trace=args.trace)
    emu.install_hooks_for_engine()
    try:
        result = emu.init_engine()
        print(f"command 2 (engine init) returned {result}")
        engine = emu.read_u32(0x57390)
        print(f"engine pointer: 0x{engine:08X}")
        print(f"allocated blocks: {len(emu.alloc_log)}")
        if args.probe:
            print(f"version: 0x{emu.cmd(0):X}")
            return 0 if result == 0 and engine else 1
    except EmuError as exc:
        print(f"emulator error: {exc}", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
