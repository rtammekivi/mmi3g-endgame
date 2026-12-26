#!/usr/bin/env python3
import os
import random
import struct
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from c64x import Cpu, Decoder, Halt, Memory, records

OBJ, CTL, STATE = 0x80817788, 0x8001be00, 0x8001be80
MAGIC = 0x31434950
SCHED, SUBMIT, COMPLETE, QUEUE = 0x8079694c, 0x807c6068, 0x807c6254, 0x807b46c0
DONE_ISR, ABORT_ISR, TIMER, KICK = 0x807967b4, 0x8079682c, 0x80796720, 0x807968a4
QUEUE_SITE = 0x807b3c30
MS = 500000
SIZE = 576000
CODE = [(0x80796720, 0x80797258), (0x807b3c20, 0x807b3c40), (0x807c5e20, 0x807c5e80), (0x807c6068, 0x807c6348),
        (0x807c3dec, 0x807c3e98), (0x807d8200, 0x807d8280), (0x807d8660, 0x807d86e0), (0x807d88a0, 0x807d8920), (0x807d8be0, 0x807d8c20),
        (0x807d8de0, 0x807d8ee0), (0x807d9400, 0x807d94a0), (0x807d9760, 0x807d97a0), (0x807d9ac0, 0x807d9ae0),
        (0x807d03d0, 0x807d0414), (0x8097aca0, 0x8097ad00)]
VRAM = [0xdc000000, 0xdc090000, 0xdc120000]
VSTATUS = 0xdc1b0000


class Rig:
    def __init__(self, image, objdump, tmp, seed, real_sched, faults, stock):
        self.rnd = random.Random(seed)
        self.real, self.faults, self.stock = real_sched, faults, stock
        self.mem = Memory(self.reg_read, self.reg_write)
        top = 0
        for a, d in records(image):
            self.mem.poke(a, d)
            if a == CTL:
                top = a + len(d)
        dec = Decoder(objdump, tmp)
        for a, b in CODE:
            dec.add(self.mem, a, b)
        dec.add(self.mem, 0x8001bf00, top)
        self.cpu = c = Cpu(self.mem, dec)
        c.checked = (0x8001bf00, top)
        c.r["b15"], c.r["csr"] = 0x80f80000, 1
        for i in range(16):
            self.mem.poke(0x8081d098 + 4 * i, struct.pack("<I", 1 << i))
        self.regs = {}
        self.vram = bytearray(VSTATUS + 64 - VRAM[0])
        self.stock_got = b""
        self.beat_ms = 0
        self.engine = None
        self.is_, self.timer = 0, None
        self.log = dict(sent=0, stock=0, kicks=0, lost=0, stuck=0, aborts=0, preempted=0, torn=0)
        self.queued, self.stock_job = [], None
        self.stock_wait = 0
        self.pending_queue = []
        self.set(2093, 8)
        h = c.hooks
        h[0x807c36d8] = lambda c: self.mem.invalidate(c.r["a4"], c.r["b4"])
        h[0x807c38c8] = lambda c: self.mem.writeback(c.r["a4"], c.r["b4"])
        h[0x807cf800] = lambda c: self.now()
        h[0x807cf89c] = lambda c: self.arm(None)
        h[0x807cf908] = lambda c: self.arm(c.r["a4"] & 0xffff)
        h[0x807d8960] = self.fail
        h[0x807d0318] = lambda c: 0
        h[0x807d0380] = lambda c: 0
        for a in (0x807d2830, 0x807d2808, 0x807c0cd4):
            h[a] = lambda c: 0
        h[QUEUE] = self.on_queue
        if not real_sched:
            h[SCHED] = self.model_sched
        c.poll = self.poll

    def fail(self, c):
        raise Halt("firmware assert, called from %08x" % c.r["b3"])

    def now(self):
        return self.cpu.cycle // MS

    def arm(self, ms):
        self.timer = None if ms is None else self.cpu.cycle + ms * MS

    def word(self, i):
        return self.mem.read(OBJ + 4 * i, 4)

    def set(self, i, v):
        self.mem.write(OBJ + 4 * i, 4, v)

    def reg_read(self, a, n):
        self.engine_step()
        if a & ~0x3f == 0x01c00000:
            o = a & 0x3f
            if o == 8:
                return self.is_
            if o == 0x18:
                v = self.regs.get(o, 0) & ~7
                return v | (self.engine["start"] if self.engine else 0) if n == 4 else v & 0xffff
            if o == 0x24:
                return self.regs.get(o, 0)
            return self.regs.get(o, 0)
        return self.regs.get(a, 0)

    def reg_write(self, a, n, v):
        self.engine_step()
        if a & ~0x3f != 0x01c00000:
            self.regs[a] = v
            return
        o = a & 0x3f
        if o == 8:
            self.is_ &= ~v
        elif o == 0x18:
            if self.engine and not (self.engine["stuck"] and v & 7 == 0):
                raise Halt("PCIMC written during a transfer (%s)" % self.engine["who"])
            self.engine = None
            self.regs[o] = v
            if v & 7:
                self.begin(v)
        else:
            if self.engine and o in (0x10, 0x14):
                raise Halt("address changed during a transfer")
            self.regs[o] = v

    def begin(self, v):
        dsp, pci, n = self.regs[0x10], self.regs[0x14], v >> 16
        if (dsp & 0xffffff) + n > 0x1000000:
            raise Halt("transfer wraps at 16 MB")
        kind = self.rnd.random()
        fault = None
        if self.faults:
            fault = "stuck" if kind < .004 else "lost" if kind < .008 else "abort" if kind < .012 else None
        self.engine = dict(start=v & 7, dsp=dsp, pci=pci, n=n, data=self.mem.raw(dsp, n), stuck=fault == "stuck",
                           fault=fault, end=self.cpu.cycle + int(n / 93e6 * 500e6) + 500,
                           who="stock" if self.word(2066) else "picture")
        if (self.engine["who"] == "picture") != (VRAM[0] <= pci < VSTATUS + 64):
            raise Halt("a transfer of the wrong owner")

    def engine_step(self):
        e = self.engine
        if not e or e["stuck"] or self.cpu.cycle < e["end"]:
            return
        self.engine = None
        if e["fault"] == "abort":
            self.regs[0x24] = e["n"] // 2
            self.is_ |= 4
            self.log["aborts"] += 1
            return
        self.regs[0x24] = 0
        if self.mem.raw(e["dsp"], e["n"]) != e["data"]:
            self.log["torn"] += 1
        if e["who"] == "stock":
            self.stock_got = e["data"]
        else:
            at = e["pci"] - VRAM[0]
            self.vram[at:at + e["n"]] = e["data"]
        if e["fault"] == "lost":
            self.log["lost"] += 1
        else:
            self.is_ |= 0x40

    def model_sched(self, c):
        flag = c.r["b4"]
        self.arm(None)
        self.set(2069, 0)
        if self.word(2066):
            if c.nested(COMPLETE, []) == 1:
                if self.stock_got != self.stock_job[0]:
                    raise Halt("stock transfer lost data")
                self.log["stock"] += 1
            self.set(2066, 0)
        if not flag and c.r["csr"] & 1:
            for _ in range(3):
                c.cycle += self.rnd.randrange(3000)
                event = self.poll(c)
                if event:
                    event()
        key = c.r["csr"]
        c.r["csr"] &= ~1
        if self.stock and self.cpu.cycle >= self.stock_wait and self.rnd.random() < .6:
            n = self.rnd.randrange(1, 16000) * 4
            src = 0x81a00000 + self.rnd.randrange(1000) * 128
            data = self.rnd.randbytes(n)
            self.mem.poke(src, data)
            self.stock_job = (data, 0x0d000000)
            self.set(2066, 1)
            c.nested(SUBMIT, [src, 0x0d000000, n, 1])
            self.arm(100)
            self.stock_wait = self.cpu.cycle + self.rnd.randrange(3 * MS)
        else:
            self.arm(8)
        self.set(2069, 1)
        c.r["csr"] = key
        return 0

    def on_queue(self, c):
        self.queued.append(c.r["b4"])
        return 0

    def poll(self, c):
        self.engine_step()
        hit = self.is_ & self.regs.get(0xc, 0)
        if hit & 0x40:
            return lambda: c.interrupt(DONE_ISR, [OBJ])
        if hit & 4:
            return lambda: c.interrupt(ABORT_ISR, [OBJ])
        if self.timer is not None and c.cycle >= self.timer:
            self.timer = None
            return lambda: c.interrupt(TIMER, [OBJ])
        if self.pending_queue and self.pending_queue[0][0] <= c.cycle:
            _, codec, desc = self.pending_queue.pop(0)
            self.log["preempted"] += c.r["b3"] != 0
            return lambda: c.interrupt(QUEUE_SITE, [codec, desc], 1)
        return None

    def idle(self, until):
        c = self.cpu
        while True:
            event = self.poll(c)
            if event:
                event()
                continue
            times = [until]
            if self.engine and not self.engine["stuck"]:
                times.append(self.engine["end"])
            if self.timer is not None:
                times.append(self.timer)
            if self.pending_queue:
                times.append(self.pending_queue[0][0])
            t = min(times)
            if t > c.cycle:
                c.cycle = t
            elif t == until or c.cycle >= until:
                return


def host_status(rig):
    return struct.unpack_from("<8I", rig.vram, VSTATUS - VRAM[0])


def look(rig, pics, seen, checked):
    st = host_status(rig)
    if st[0] == seen:
        return seen, checked
    if st[3] > rig.beat_ms + 201:
        raise Halt("picture %d started %d ms after the host died" % (st[0], st[3] - rig.beat_ms))
    at = VRAM[st[1]] - VRAM[0]
    if bytes(rig.vram[at:at + SIZE]) not in pics.values():
        raise Halt("picture %d did not arrive intact" % st[0])
    return st[0], checked + 1


def scenario(image, objdump, tmp, seed, pictures, real, faults, stock, host="on"):
    rig = Rig(image, objdump, tmp, seed, real, faults, stock)
    rnd, c, mem = random.Random(seed + 1), rig.cpu, rig.mem
    pool = [0x80fc0000 + i * 0x90000 for i in range(6)]
    beat, pics, seen, checked = 1, {}, 0, 0
    if host != "never":
        mem.poke(CTL, struct.pack("<6I", MAGIC, beat, *VRAM, VSTATUS))
    c.interrupt(TIMER, [OBJ]) if rig.word(2069) else c.interrupt(KICK, [OBJ], 1)
    for n in range(pictures):
        frame = pool[n % 6]
        mem.poke(frame, rnd.randbytes(64) * (SIZE // 64))
        for _ in range(4):
            mem.write(frame + rnd.randrange(SIZE // 4) * 4, 4, rnd.getrandbits(32))
        want = bytearray(mem.raw(frame, SIZE))
        for b in mem.span(frame, SIZE):
            if b in mem.dirty:
                k = b - frame
                lo, hi = max(k, 0), min(k + 128, SIZE)
                want[lo:hi] = mem.cache[b][lo - k:hi - k]
        pics[n] = bytes(want)
        desc = 0x81800000 + (n % 6) * 128
        for i, off in enumerate((0, 384000, 480000)):
            mem.write(desc + 52 + 4 * i, 4, frame + off)
        rig.pending_queue.append((c.cycle + rnd.randrange(MS), 0x81900000, desc))
        gap = rnd.choice([33, 33, 33, 40, 12, 10]) * MS
        end = c.cycle + gap
        while c.cycle < end:
            rig.idle(min(end, c.cycle + rnd.randrange(1, 3 * MS)))
            c.interrupt(KICK, [OBJ], 1)
            rig.log["kicks"] += 1
            if host == "on" or host == "dies" and n < pictures // 2:
                beat += 1
                rig.beat_ms = rig.now()
                mem.poke(CTL + 4, struct.pack("<I", beat))
            seen, checked = look(rig, pics, seen, checked)
        for old in [k for k in pics if k < n - 8]:
            del pics[old]
    for _ in range(60):
        rig.idle(c.cycle + 5 * MS)
        seen, checked = look(rig, pics, seen, checked)
    mem.writeback(STATE, 128)
    st = struct.unpack("<8I", mem.raw(STATE, 32))
    if len(rig.queued) != pictures:
        raise Halt("video port got %d of %d pictures" % (len(rig.queued), pictures))
    if host != "never" and (not checked or stock and not rig.log["stock"]):
        raise Halt("nothing was sent: %s %s" % (st, rig.log))
    if host == "never" and (checked or st[2]):
        raise Halt("pictures sent without a host")
    if host == "dies" and seen == pictures:
        raise Halt("nothing stopped when the host died")
    if host == "on" and not faults and (seen != st[2] or st[2] + st[3] != pictures):
        raise Halt("%d sent, last seen %d: %s" % (st[2], seen, st))
    if c.hazards:
        raise Halt("not interrupt safe: %s" % sorted("%08x %s" % h for h in c.hazards))
    print("seed %d %s%s%s host %s: %d pictures, checked %d, state %s, %s" %
          (seed, "real scheduler" if real else "model", ", faults" if faults else "", ", other transfers" if stock else "",
           host, pictures, checked, dict(zip("pictures sent skipped dropped failed running longest_ms".split(), st[1:])),
           rig.log))
    return st, checked


def main():
    image, objdump = sys.argv[1:3]
    first = int(sys.argv[3]) if len(sys.argv) > 3 else 1
    with tempfile.TemporaryDirectory() as tmp:
        scenario(image, objdump, tmp, first, 12, True, False, False)
        scenario(image, objdump, tmp, first, 12, True, False, False, "never")
        scenario(image, objdump, tmp, first, 30, False, False, True)
        scenario(image, objdump, tmp, first, 24, False, False, True, "dies")
        scenario(image, objdump, tmp, first, 40, False, True, True)


main()
