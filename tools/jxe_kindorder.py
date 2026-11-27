"""jar2jxe (tools/jar2jxe.py) with the kind-run stream of chosen classes written in a given order: the firmware's
romizer build listed the stream's slots in another order than the emulated build, which writes them in index order
through j9vmall23 0x10015E20(state, kind, index) after 0x10015F84 starts a class, once per pass over the jar."""
import struct
import sys

import jar2jxe
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2

WRITER = 0x10015E20 - 0x10000000
BEGIN = 0x10015F84 - 0x10000000
FINISHED = "JVMJ2JX031I "
PROCESSING = "JVMJ2JX029I processing: "


def stream(rom, o):
    off = struct.unpack_from("<i", rom, o + 76)[0]
    if not off:
        return None
    p = o + 76 + off
    seq = []
    while rom[p] != 0xFF:
        kb, n = rom[p], rom[p + 1]
        p += 2
        for _ in range(n):
            if kb & 1:
                seq.append((kb + 1, rom[p]))
                p += 1
            else:
                seq.append((kb, struct.unpack_from("<H", rom, p)[0]))
                p += 2
    return seq


def streams(rom, classes):
    return {n: stream(rom, o) for n, (o, _) in classes.items()}


class Console:
    def __init__(self, out, quiet):
        self.out, self.quiet, self.buf, self.cls, self.phase = out, quiet, "", None, 0

    def write(self, s):
        self.buf += s
        while "\n" in self.buf:
            line, self.buf = self.buf.split("\n", 1)
            if line.startswith(PROCESSING):
                self.cls = line[len(PROCESSING):].strip()[:-6]
            elif line.startswith(FINISHED):
                self.phase += 1
            elif not self.quiet or "E " in line[:12]:
                self.out.write(line + "\n")

    def flush(self):
        self.out.flush()


def run(argv, mounts, order, quiet=True, build=None):
    """order: class name -> (calls the romizer makes, calls to make instead)"""
    con = Console(sys.stdout, quiet)
    st = {"cls": None, "n": 0, "phase": None, "k": 0, "names": [], "done": set(), "bad": set()}
    go = jar2jxe.Emu.run

    def begin(uc, addr, size, emu):
        if con.phase != st["phase"]:
            st.update(phase=con.phase, k=0)
        if con.phase == 0:
            st["names"].append(con.cls)
        st["cls"] = st["names"][st["k"]] if st["k"] < len(st["names"]) else None
        st["k"] += 1
        st["n"] = 0

    def write(uc, addr, size, emu):
        cls = st["cls"]
        want = order.get(cls)
        if not want or cls in st["bad"]:
            return
        have, new = want
        j = st["n"]
        st["n"] += 1
        if j >= len(have) or (uc.reg_read(UC_ARM_REG_R1), uc.reg_read(UC_ARM_REG_R2)) != have[j]:
            st["bad"].add(cls)
            return
        uc.reg_write(UC_ARM_REG_R1, new[j][0])
        uc.reg_write(UC_ARM_REG_R2, new[j][1])
        if j == len(have) - 1 and con.phase:
            st["done"].add(cls)

    def run_hooked(self):
        if not getattr(self, "kind_hooks", False):
            self.kind_hooks = True
            base = self.modules["j9vmall23"][1]
            self.uc.hook_add(UC_HOOK_CODE, begin, self, begin=base + BEGIN, end=base + BEGIN)
            self.uc.hook_add(UC_HOOK_CODE, write, self, begin=base + WRITER, end=base + WRITER)
        return go(self)

    saved = sys.stdout
    jar2jxe.Emu.run = run_hooked
    sys.stdout = con
    try:
        argv = ["-verbose" if a == "-q" else a for a in argv]
        rc = jar2jxe.run(argv, mounts, build=build)
    finally:
        sys.stdout = saved
        jar2jxe.Emu.run = go
    return rc, st["done"] - st["bad"], st["bad"]
