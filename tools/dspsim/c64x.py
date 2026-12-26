import re
import struct
import subprocess

M32 = 0xffffffff


def sx(v, n=32):
    v &= (1 << n) - 1
    return v - (1 << n) if v >> (n - 1) else v


class Halt(Exception):
    pass


def records(path):
    d = open(path, "rb").read()
    shoff = struct.unpack_from("<I", d, 0x20)[0]
    shnum = struct.unpack_from("<H", d, 0x30)[0]
    o, size = max((struct.unpack_from("<4x4x4x4xII", d, shoff + 40 * i) for i in range(shnum)), key=lambda s: s[1])
    end = o + size
    while o < end:
        a, n = struct.unpack_from("<II", d, o)
        yield a, d[o + 8:o + 8 + n]
        o += 8 + n


class Decoder:
    LINE = re.compile(r"^\s*([0-9a-f]+):\s+([0-9a-f]{8})\s+(.*)$")

    def __init__(self, objdump, tmp):
        self.objdump, self.tmp, self.insn = objdump, tmp, {}

    def add(self, mem, start, end):
        start, end = start & ~31, (end + 31) & ~31
        path = self.tmp + "/part.bin"
        with open(path, "wb") as f:
            f.write(mem.raw(start, end - start))
        out = subprocess.run([self.objdump, "-D", "-z", "-b", "binary", "-m", "tic6x", "-EL",
                              "--adjust-vma=0x%x" % start, path], capture_output=True, text=True, check=True).stdout
        for line in out.splitlines():
            m = self.LINE.match(line)
            if m:
                self.insn[int(m[1], 16)] = self.parse(m[3], int(m[2], 16))

    @staticmethod
    def parse(text, word):
        text = text.split("<")[0].strip()
        if text.startswith("||"):
            text = text[2:].strip()
        cond = None
        m = re.match(r"\[(!?)([ab]\d+)\]\s*(.*)", text)
        if m:
            cond = (m[2], m[1] == "!")
            text = m[3]
        part = text.split(None, 1)
        op = part[0] if part else "?"
        rest = part[1] if len(part) > 1 else ""
        if rest.startswith("."):
            unit = rest.split(None, 1)
            rest = unit[1] if len(unit) > 1 else ""
        return op, [x.strip() for x in rest.split(",")] if rest else [], cond, word & 1


class Memory:
    LINE = 128

    def __init__(self, on_read, on_write):
        self.ram, self.cache, self.dirty = {}, {}, set()
        self.on_read, self.on_write = on_read, on_write

    def page(self, a):
        p = self.ram.get(a >> 12)
        if p is None:
            p = self.ram[a >> 12] = bytearray(4096)
        return p

    def raw(self, a, n):
        out = bytearray()
        while n:
            k = min(n, 4096 - (a & 4095))
            out += self.page(a)[a & 4095:(a & 4095) + k]
            a, n = a + k, n - k
        return bytes(out)

    def poke(self, a, data):
        i = 0
        while i < len(data):
            k = min(len(data) - i, 4096 - (a & 4095))
            self.page(a)[a & 4095:(a & 4095) + k] = data[i:i + k]
            a, i = a + k, i + k

    def line(self, a):
        base = a & ~(self.LINE - 1)
        if base not in self.cache:
            self.cache[base] = bytearray(self.raw(base, self.LINE))
        return self.cache[base]

    def read(self, a, n):
        if a % n:
            raise Halt("unaligned read %08x" % a)
        if a < 0x80000000:
            return self.on_read(a, n)
        k = a & (self.LINE - 1)
        return int.from_bytes(self.line(a)[k:k + n], "little")

    def write(self, a, n, v):
        if a % n:
            raise Halt("unaligned write %08x" % a)
        v &= (1 << 8 * n) - 1
        if a < 0x80000000:
            return self.on_write(a, n, v)
        k = a & (self.LINE - 1)
        self.line(a)[k:k + n] = v.to_bytes(n, "little")
        self.dirty.add(a & ~(self.LINE - 1))

    def span(self, a, n):
        return range(a & ~(self.LINE - 1), a + n, self.LINE)

    def writeback(self, a, n):
        for b in self.span(a, n):
            if b in self.dirty:
                self.poke(b, self.cache[b])
                self.dirty.discard(b)

    def invalidate(self, a, n):
        for b in self.span(a, n):
            if b in self.dirty:
                raise Halt("invalidate loses a write at %08x" % b)
            self.cache.pop(b, None)


class Cpu:
    WIDTH = {"ldw": 4, "ldh": 2, "ldhu": 2, "ldb": 1, "ldbu": 1, "stw": 4, "sth": 2, "stb": 1}

    def __init__(self, mem, dec):
        self.mem, self.dec = mem, dec
        self.r = {s + str(i): 0 for s in "ab" for i in range(32)}
        self.r["csr"] = 0
        self.cycle, self.hooks, self.poll = 0, {}, None
        self.hazards, self.count = set(), 0
        self.checked = (0, 0)

    def nested(self, addr, args):
        saved = {k: v for k, v in self.r.items() if k != "csr"}
        ret = self.invoke(addr, args)
        self.r.update(saved)
        return ret

    def interrupt(self, addr, args, gie=0):
        saved = dict(self.r)
        self.r["csr"] = saved["csr"] & ~1 | gie
        for k in list(self.r):
            if k not in ("csr", "b15", "b14"):
                self.r[k] = 0x5a5a5a5a
        self.r["b15"] = (saved["b15"] - 256) & ~7
        self.invoke(addr, args)
        self.r.update(saved)

    def invoke(self, addr, args, limit=2000000):
        r = self.r
        for n, v in zip(["a4", "b4", "a6", "b6"], args):
            r[n] = v & M32
        r["b3"] = 0xdeadbee0
        keep = {k: r[k] for k in ["a%d" % i for i in range(10, 16)] + ["b%d" % i for i in range(10, 16)]}
        self.run(addr, limit)
        for k, v in keep.items():
            if r[k] != v:
                raise Halt("%08x did not preserve %s" % (addr, k))
        return r["a4"]

    def get(self, x, seen):
        m = re.match(r"^-?(0x[0-9a-f]+|\d+)$", x)
        if m:
            return int(x, 0) & M32
        seen.add(x)
        return self.r[x]

    def run(self, pc, limit):
        r, pending, branch = self.r, [], None
        steps = 0
        while True:
            if pc == 0xdeadbee0:
                if pending:
                    for _, reg, v in sorted(pending, key=lambda p: p[0]):
                        r[reg] = v
                return
            if branch is None and pc in self.hooks:
                for _, reg, v in sorted(pending, key=lambda p: p[0]):
                    r[reg] = v
                pending = []
                ret = self.hooks[pc](self)
                if ret is not None:
                    r["a4"] = ret & M32
                pc = r["b3"]
                continue
            if branch is None and self.poll and r["csr"] & 1:
                event = self.poll(self)
                if event:
                    for _, reg, v in sorted(pending, key=lambda p: p[0]):
                        r[reg] = v
                    pending = []
                    event()
                    continue
            steps += 1
            if steps > limit:
                raise Halt("runs forever near %08x" % pc)
            packet, at = [], pc
            while True:
                if at not in self.dec.insn:
                    raise Halt("no code decoded at %08x" % at)
                ins = self.dec.insn[at]
                packet.append((at, ins))
                at += 4
                if not ins[3]:
                    break
            t, wait, writes, stores, seen = self.cycle, 1, [], [], set()
            for a, (op, arg, cond, _) in packet:
                self.count += 1
                if cond:
                    seen.add(cond[0])
                    if (r[cond[0]] != 0) == cond[1]:
                        if op == "bnop":
                            wait = max(wait, 1 + int(arg[-1]))
                        continue
                get = lambda x: self.get(x, seen)
                w = self.execute(op, arg, get, a, writes, stores)
                if w is not None:
                    if w[0] == "wait":
                        wait = max(wait, w[1])
                    else:
                        if branch is not None:
                            raise Halt("branch in a delay slot at %08x" % a)
                        nb = (t + 6, w[1])
                        wait = max(wait, w[2])
                        writes.append(("branch", nb))
            for due, reg, _ in pending:
                if due > t and reg in seen and self.checked[0] <= packet[0][0] < self.checked[1]:
                    self.hazards.add((packet[0][0], reg))
            for w in writes:
                if w[0] == "branch":
                    branch = w[1]
                else:
                    pending.append((t + w[0], w[1], w[2] & M32))
            for ad, n, v in stores:
                self.mem.write(ad, n, v)
            pc = at
            end = t + wait
            if branch and branch[0] <= end:
                end = branch[0]
                pc = branch[1]
                branch = None
            self.cycle = end
            still = []
            for p in sorted(pending, key=lambda p: p[0]):
                if p[0] <= end:
                    r[p[1]] = p[2]
                else:
                    still.append(p)
            pending = still

    def address(self, text, scale, get, writes):
        m = re.match(r"^\*(\+\+|--|\+|-)?([ab]\d+)(\+\+|--)?(?:([\(\[])([^\)\]]+)[\)\]])?$", text)
        if not m:
            raise Halt("address " + text)
        pre, base, post, kind, off = m.groups()
        o = get(off) if off else 0
        o = sx(o) * (scale if kind == "[" else 1)
        b = get(base)
        if post:
            writes.append((1, base, b + (o if post == "++" else -o)))
            return b
        if pre == "++" or pre == "--":
            b = (b + (o if pre == "++" else -o)) & M32
            writes.append((1, base, b))
            return b
        return (b + (-o if pre == "-" else o)) & M32

    def execute(self, op, arg, get, pc, writes, stores):
        def out(reg, v, delay=1):
            writes.append((delay, reg, v))

        if op == "nop":
            return "wait", int(arg[0]) if arg else 1
        if op in ("b", "bnop"):
            t = arg[0]
            t = int(t, 16) if re.match(r"^(0x)?[0-9a-f]{8}$", t) and not re.match(r"^[ab]\d+$", t) else get(t)
            return "branch", t, 1 + (int(arg[1]) if op == "bnop" else 0)
        if op == "addkpc":
            out(arg[1], int(arg[0], 16))
            return "wait", 1 + int(arg[2])
        if op == "mvk":
            out(arg[1], get(arg[0]))
        elif op == "mvkh":
            out(arg[1], (get(arg[0]) & 0xffff0000) | (self.r[arg[1]] & 0xffff))
        elif op == "mvc":
            out(arg[1], get(arg[0]))
        elif op in ("ldw", "ldhu", "ldbu", "ldh", "ldb"):
            n = self.WIDTH[op]
            v = self.mem.read(self.address(arg[0], n, get, writes), n)
            out(arg[1], v if op[-1] == "u" or n == 4 else sx(v, 8 * n), 5)
        elif op in ("lddw", "ldndw"):
            a = self.address(arg[0], 8, get, writes)
            hi, lo = arg[1].split(":")
            out(lo, self.mem.read(a, 4), 5)
            out(hi, self.mem.read(a + 4, 4), 5)
        elif op in ("stw", "sth", "stb"):
            n = self.WIDTH[op]
            v = get(arg[0])
            stores.append((self.address(arg[1], n, get, writes), n, v))
        elif op in ("stdw", "stndw"):
            hi, lo = arg[0].split(":")
            a = self.address(arg[1], 8, get, writes)
            stores += [(a, 4, get(lo)), (a + 4, 4, get(hi))]
        elif op == "addk":
            out(arg[1], get(arg[1]) + get(arg[0]))
        elif op == "extu":
            out(arg[3], (get(arg[0]) << int(arg[1]) & M32) >> int(arg[2]))
        elif op == "clr":
            lo, hi = int(arg[1]), int(arg[2])
            out(arg[3], get(arg[0]) & ~(((1 << (hi - lo + 1)) - 1) << lo))
        elif op == "set":
            lo, hi = int(arg[1]), int(arg[2])
            out(arg[3], get(arg[0]) | (((1 << (hi - lo + 1)) - 1) << lo))
        elif len(arg) == 3:
            x, y = get(arg[0]), get(arg[1])
            f = {
                "add": lambda: x + y, "sub": lambda: x - y, "and": lambda: x & y, "or": lambda: x | y,
                "xor": lambda: x ^ y, "andn": lambda: x & ~y, "shl": lambda: x << (y & 63), "shru": lambda: x >> (y & 63),
                "shr": lambda: sx(x) >> (y & 63), "addaw": lambda: x + 4 * y, "addah": lambda: x + 2 * y,
                "addad": lambda: x + 8 * y, "subaw": lambda: x - 4 * y, "subah": lambda: x - 2 * y,
                "cmpeq": lambda: int(x == y), "cmpltu": lambda: int(x < y), "cmpgtu": lambda: int(x > y),
                "cmplt": lambda: int(sx(x) < sx(y)), "cmpgt": lambda: int(sx(x) > sx(y)),
                "pack2": lambda: x << 16 | y & 0xffff,
            }.get(op)
            if not f:
                raise Halt("%08x: %s %s" % (pc, op, arg))
            out(arg[2], f())
        else:
            raise Halt("%08x: %s %s" % (pc, op, arg))
        return None
