#!/usr/bin/env python3
"""Print ndr's startup function (FUN_0804ba28) as C++, read from the firmware's code.

The function is one straight run of object creations: a symbolic trace of its SH-4 code (registers, frame stores,
calls) follows the non-null arm of every `new` test and both arms of the few real `if`s, and each call becomes a
statement. --trace prints the trace instead."""
import argparse
import copy
import os
import re
import struct
import subprocess
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.path.join(ROOT, "firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root/usr/bin/ndr")
START, END = 0x804ba28, 0x8052180
NEW = 0x8042dbc
FRAME = 0xae0
LENIENT = False


def v2o(d, addr):
    ph = struct.unpack_from("<I", d, 0x1C)[0]
    for i in range(struct.unpack_from("<H", d, 0x2C)[0]):
        t, off, va, _, fs, _, _, _ = struct.unpack_from("<8I", d, ph + 32 * i)
        if t == 1 and va <= addr < va + fs:
            return off + addr - va
    return None


FW = open(BIN, "rb").read()


def fwbytes(a, n):
    o = v2o(FW, a)
    return FW[o:o + n]


def cstr(a):
    b = fwbytes(a, 4096)
    return b[:b.index(b"\0")]


def disasm():
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(fwbytes(START, END - START))
        f.flush()
        out = subprocess.run(["sh4-unknown-linux-gnu-objdump", "-D", "-z", "-b", "binary", "-m", "sh4", "-EL",
                              "--adjust-vma=%#x" % START, f.name], capture_output=True, text=True, check=True).stdout
    code = {}
    for l in out.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\s+(?:[0-9a-f]{2} ){2}\s*(.*)$", l)
        if not m:
            continue
        a = int(m.group(1), 16)
        text = m.group(2).split("\t")
        op = text[0].strip()
        args = " ".join(x.strip() for x in text[1:])
        com = None
        if "!" in args:
            args, com = [s.strip() for s in args.split("!", 1)]
        ops = [s.strip() for s in re.split(r",(?![^()]*\))", args)] if args else []
        if com is not None and op in ("mov.l", "mov.w") and ops and ops[0].startswith("0x"):
            v = int(com, 16)
            if op == "mov.w":
                v = struct.unpack("<h", fwbytes(int(ops[0], 16), 2))[0]
            else:
                v = struct.unpack("<I", fwbytes(int(ops[0], 16), 4))[0]
            code[a] = ("movi", ["#%d" % v, ops[1]])
        else:
            code[a] = (op, ops)
    return code


class State:
    def __init__(self):
        self.r = {"r15": ("sp", 0)}
        self.f = {}
        self.mem = {}
        self.t = None

    def get(self, r):
        if r.startswith("#"):
            return ("c", int(r[1:]))
        return self.r.get(r, ("?", r))


def addv(x, y):
    if x[0] == "c" and y[0] == "c":
        return ("c", x[1] + y[1])
    if x[0] == "sp" and y[0] == "c":
        return ("sp", x[1] + y[1])
    if y[0] == "sp" and x[0] == "c":
        return ("sp", y[1] + x[1])
    if x[0] == "vptr" and y[0] == "c":
        return ("vptr", x[1], x[2] + y[1])
    if y[0] == "vptr" and x[0] == "c":
        return ("vptr", y[1], y[2] + x[1])
    return ("add", x, y)


def load(s, addr, size):
    if addr[0] == "sp":
        v = s.mem.get(addr[1])
        if v is not None and v[0] == size:
            return v[1]
        return ("?", "frame%+d" % addr[1])
    if addr[0] == "vptr":
        return ("vfn", addr[1], addr[2])
    if addr[0] == "c":
        return ("g", addr[1], size)
    if addr[0] in ("r", "ld", "g", "obj", "phi"):
        if size == "l":
            return ("vptr", addr, 0)
    return ("ld", addr, size)


def ea(s, operand):
    d = operand[1:]
    if d.startswith("("):
        o, b = [x.strip() for x in d[1:-1].split(",")]
        if o.startswith("r"):
            return addv(s.get(o), s.get(b))
        return addv(s.get(b), ("c", int(o)))
    return s.get(d)


class Tracer:
    def __init__(self):
        self.code = disasm()
        self.addrs = sorted(self.code)
        self.ncall = 0

    def next(self, a):
        return a + 2

    def step(self, s, a, ev):
        op, ops = self.code[a]
        if op == "movi":
            s.r[ops[1]] = ("c", int(ops[0][1:]))
        elif op == "mov" and ops[0].startswith("#"):
            s.r[ops[1]] = ("c", int(ops[0][1:]))
        elif op == "mov" and ops[0] == "r15" and ops[1] == "r14":
            s.r["r14"] = s.r["r15"]
        elif op == "mov":
            s.r[ops[1]] = s.get(ops[0])
        elif op == "add":
            s.r[ops[1]] = addv(s.get(ops[0]), s.get(ops[1]))
        elif op == "sub":
            x, y = s.get(ops[0]), s.get(ops[1])
            s.r[ops[1]] = ("sp", y[1] - x[1]) if y[0] == "sp" and x[0] == "c" else ("sub", y, x)
        elif op in ("mov.l", "mov.w", "mov.b") and ops[1].startswith("@-"):
            pass
        elif op in ("mov.l", "mov.w", "mov.b") and ops[1].startswith("@"):
            addr = ea(s, ops[1])
            v = s.get(ops[0])
            if addr[0] == "sp":
                s.mem[addr[1]] = (op[4], v)
                ev.append(("store", a, addr[1], op[4], v))
            else:
                ev.append(("gstore", a, addr, op[4], v))
        elif op in ("mov.l", "mov.w", "mov.b") and ops[0].startswith("@") and not ops[0].endswith("+"):
            s.r[ops[1]] = load(s, ea(s, ops[0]), op[4])
        elif op == "extu.b":
            s.r[ops[1]] = ("extub", s.get(ops[0]))
        elif op == "lds" and ops[1] == "fpul":
            s.r["fpul"] = s.get(ops[0])
        elif op == "float":
            s.f[ops[1]] = ("float", s.r.get("fpul"))
        elif op == "fmov" and ops[0].startswith("fr") and ops[1].startswith("fr"):
            s.f[ops[1]] = s.f.get(ops[0], ("?", ops[0]))
        elif op == "mova":
            s.r["r0"] = ("c", int(ops[0], 16))
        elif op in ("lds.l", "nop", "sts.l", "fmov", "fmov.s") or op == "mov.l" and ops[0].endswith("+"):
            pass
        elif op == "tst":
            x, y = s.get(ops[0]), s.get(ops[1])
            s.t = ("eq0", x) if ops[0] == ops[1] else ("tst", x, y)
        elif op == "cmp/eq":
            s.t = ("eq", s.get(ops[1]), s.get(ops[0]))
        elif LENIENT and ops:
            s.r[ops[-1]] = ("?", op)
        else:
            raise SystemExit("%x: unhandled %s %s" % (a, op, ops))

    def call(self, s, a, target, ev):
        self.ncall += 1
        k = self.ncall
        sp = s.r["r15"][1]
        stack = []
        for i in range(4):
            v = s.mem.get(sp + 4 * i)
            stack.append(v[1] if v and sp + 4 * i < -FRAME else None)
        for o in list(s.mem):
            if o < -FRAME:
                del s.mem[o]
        ev.append(("call", a, k, target, [s.get(r) for r in ("r4", "r5", "r6", "r7")], stack, s.f.get("fr5")))
        for r in ("r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7"):
            s.r.pop(r, None)
        s.r["r0"] = ("r", k)
        return k

    def walk(self, a, s, stop=()):
        ev = []
        seen = []
        news = set()
        while True:
            if a in stop:
                return ev, a, s, seen
            seen.append(a)
            op, ops = self.code[a]
            if op == "rts":
                self.step(s, a + 2, ev)
                return ev, None, s, seen
            if op in ("jsr", "bra", "bt.s", "bf.s", "braf"):
                tgt = s.get(ops[0].lstrip("@")) if op in ("jsr", "braf") else None
                cond = s.t
                self.step(s, a + 2, ev)
                if op == "jsr":
                    k = self.call(s, a, tgt, ev)
                    if tgt == ("c", NEW):
                        news.add(k)
                    a += 4
                    continue
                if op == "braf":
                    a = a + 4 + tgt[1]
                    continue
                if op == "bra":
                    a = int(ops[0], 16)
                    continue
                a = self.branch(s, a, op[:2], int(ops[0], 16), a + 4, cond, ev, news, seen, stop)
                if a is None:
                    return ev, None, s, seen
                continue
            if op in ("bt", "bf"):
                a = self.branch(s, a, op, int(ops[0], 16), a + 2, s.t, ev, news, seen, stop)
                if a is None:
                    return ev, None, s, seen
                continue
            self.step(s, a, ev)
            a += 2

    def branch(self, s, a, op, taken, fall, cond, ev, news, seen, stop):
        if cond[0] == "eq0" and cond[1][0] == "r" and cond[1][1] in news:
            return fall if op == "bt" else taken
        t_arm, f_arm = (taken, fall) if op == "bt" else (fall, taken)
        e1, end1, s1, seen1 = self.walk(t_arm, copy.deepcopy(s), stop)
        e2, end2, s2, seen2 = self.walk(f_arm, copy.deepcopy(s), set(seen1) | set(stop))
        if end2 in seen1:
            idx = seen1.index(end2)
            e1, _, s1, _ = self.walk(t_arm, copy.deepcopy(s), set(seen1[idx:idx + 1]) | set(stop))
        ev.append(("if", a, cond, e1, e2))
        seen.extend(seen1)
        seen.extend(seen2)
        if end2 is None:
            return None
        merge(s, cond, s1, s2)
        return end2


def merge(s, cond, s1, s2):
    s.r = {k: s1.r[k] if s1.r.get(k) == s2.r.get(k) else ("phi", cond, s1.r.get(k), s2.r.get(k))
           for k in set(s1.r) | set(s2.r)}
    s.mem = {k: s1.mem[k] if s1.mem.get(k) == s2.mem.get(k) else
             ("l", ("phi", cond, (s1.mem.get(k) or (0, None))[1], (s2.mem.get(k) or (0, None))[1]))
             for k in set(s1.mem) | set(s2.mem)}
    s.f = s2.f
    s.t = None


def fmt(v):
    if v is None:
        return "-"
    k = v[0]
    if k == "c":
        return "%#x" % v[1] if abs(v[1]) > 255 else str(v[1])
    if k == "r":
        return "t%d" % v[1]
    if k == "sp":
        return "fp%+#x" % (v[1] + FRAME)
    if k == "g":
        return "*%s%#x" % (v[2], v[1])
    if k == "vfn":
        return "%s->v%d" % (fmt(v[1]), v[2])
    if k == "float":
        return "(float)%s" % fmt(v[1])
    return "(" + " ".join(fmt(x) if isinstance(x, tuple) else str(x) for x in v) + ")"


def dump(ev, ind=""):
    for e in ev:
        if e[0] == "call":
            _, a, k, t, args, stack, f5 = e
            print("%s%x t%d = %s(%s)%s%s" % (ind, a, k, fmt(t), ", ".join(map(fmt, args)),
                                           " stack[%s]" % ", ".join(map(fmt, stack)) if any(stack) else "",
                                           " fr5=%s" % fmt(f5) if f5 else ""))
        elif e[0] == "store":
            print("%s%x   [fp%+#x].%s = %s" % (ind, e[1], e[2] + FRAME, e[3], fmt(e[4])))
        elif e[0] == "gstore":
            print("%s%x   [%s].%s = %s" % (ind, e[1], fmt(e[2]), e[3], fmt(e[4])))
        elif e[0] == "if":
            print("%s%x if %s" % (ind, e[1], fmt(e[2])))
            dump(e[3], ind + "    ")
            print("%s  else" % ind)
            dump(e[4], ind + "    ")



VT = {
    "CIOSObject": (None, {20: ("update", 2), 32: ("value", 1), 56: ("addListener", 2)}),
    "CContainer": ("CIOSObject", {120: ("addMember", 2), 124: ("addMember", 3), 128: ("member", 1)}),
    "CSeAct": ("CIOSObject", {120: ("setValid", 1)}),
    "CStartup": ("CIOSObject", {120: ("run", 0)}),
    "CRootControl": ("CContainer", {148: ("start", 0)}),
    "CTimeAccess": ("CContainer", {}),
    "CStorageQueue": ("CContainer", {}),
    "CStorage": ("CContainer", {160: ("loadPersistentValues", 0)}),
    "CInCh5": ("CSeAct", {124: ("threadInit", 0)}),
    "CDummyCh5": ("CContainer", {148: ("threadInit", 0), 164: ("setPollMs", 1)}),
    "CProcessCh5": ("CContainer", {}),
    "CProcessCh5_hfs": ("CContainer", {}),
    "CInGps": ("CSeAct", {124: ("threadInit", 0)}),
    "CProcessGPSbyNavLibs": ("CSeAct", {}),
    "CProcessGPS": ("CContainer", {}),
    "CProcessGPS_hfs": ("CContainer", {}),
    "CSensorReplay": ("CContainer", {}),
    "COutNotify": ("CContainer", {}),
    "COutBase": ("CContainer", {}),
    "COutDeadReckoning": ("CContainer", {}),
    "CDiagnosis": ("CSeAct", {124: ("setCh5Timeout", 1), 128: ("setGpsTimeout", 1)}),
    "CInLVM": ("CContainer", {148: ("threadInit", 0)}),
    "CServerSocketTask": ("CContainer", {148: ("threadInit", 0)}),
    "CValue": (None, {20: ("payload", 0), 48: ("setRaw", 2), 88: ("putInt", 1), 92: ("putUInt", 1),
                      108: ("setBytes", 2)}),
}
RET = {"value": "CValue", "member": "CIOSObject"}

CTORS = {
    0x8043894: ("CTimeAccess", "iss" + "ii"),
    0x804b92c: ("CStartup", "issi"),
    0x8088114: ("CSeAct", "isss"),
    0x8046460: ("CContainer", "iss"),
    0x8056828: ("CStorageQueue", "issii"),
    0x8056978: ("CStorage", "isss"),
    0x8060b6c: ("CInCh5", "issii"),
    0x80606dc: ("CDummyCh5", "issii"),
    0x805c56c: ("CProcessCh5", "iss"),
    0x805ace4: ("CProcessCh5_hfs", "iss"),
    0x80613dc: ("CInGps", "issii"),
    0x8058154: ("CProcessGPSbyNavLibs", "iss"),
    0x805a06c: ("CProcessGPS", "iss"),
    0x8058650: ("CProcessGPS_hfs", "iss"),
    0x80521c0: ("CSensorReplay", "iss"),
    0x805f284: ("COutNotify", "iss"),
    0x805f348: ("COutBase", "iss"),
    0x80637a4: ("COutDeadReckoning", "issii"),
    0x8067c7c: ("CDiagnosis", "is"),
    0x8055fbc: ("CInLVM", "issii"),
    0x8057cd4: ("CServerSocketTask", "issiii"),
}
CVAL = {0x8048434: ("CValue(%su)", "i"), 0x8048254: ("CValue(%s)", "s"), 0x8048894: ("CValue(%s, %s, %s)", "ibi")}
DTOR = 0x8046a20
SETTERS = {0x8046fa4: "assignInt(%s)", 0x8046ec4: "assign((unsigned char)%s)", 0x8046fdc: "assignUInt(%s)",
           0x8046f6c: "assign((unsigned short)%s)", 0x8046f34: "assign(%s)", 0x8046e8c: "assign(%s != 0)",
           0x8046efc: "assign(%sL)", 0x8047014: "assignFloat(%s)", 0x80470a4: "ushortValue()"}
CALLS = {
    0x8048abc: ("rootObject()", 0, "CContainer"),
    0x8049ea8: ("CNdrSystem::instance()", 0, "CContainer"),
    0x80893c4: ("CDebugService::instance()", 0, "CIOSObject"),
    0x804379c: ("getTimeMs()", 0, "int"),
    0x80442f4: ("CTrace::instance()", 0, "void"),
    0x80444b8: ("CTrace::point(%s, %s)", 2, "void"),
    0x80445b8: ("debugStd(%s)", 1, "void", "s"),
    0x8048b0c: ("CIOSRoot::objects()", 0, "CContainer"),
    0x8048f8c: ("dumpIds(%s, %s)", 2, "void"),
    0x8067594: ("%s->init()", 1, "void"),
}
GLOBALS = {0x809955c: "gDummyCh5", 0x8099560: "gDeadReckoning", 0x8099564: "gLvm", 0x8099578: "gIdFile",
           0x8099780: "gStorageDir", 0x8099790: "gBuildDate", 0x8099794: "gBuildTime"}
CLSNAMES = {"CInCh5": "inCh5", "CDummyCh5": "dummyCh5", "COutBase": "navCore", "CProcessCh5": "processCh5",
            "CProcessCh5_hfs": "processCh5Hfs", "CProcessGPS": "processGps", "CProcessGPS_hfs": "processGpsHfs",
            "CProcessGPSbyNavLibs": "navLibs", "CSensorReplay": "replay", "COutNotify": "notifyOut",
            "CTimeAccess": "timeAccess", "CStartup": "st", "CStorageQueue": "storageQueue", "CStorage": "storage",
            "CInGps": "inGps", "COutDeadReckoning": "deadReckoning", "CDiagnosis": "diagnosis", "CInLVM": "lvm",
            "CServerSocketTask": "server"}


def cquote(b):
    out = ""
    for c in b:
        ch = chr(c)
        if ch == "\n":
            out += "\\n"
        elif ch == "\t":
            out += "\\t"
        elif ch in "\"\\":
            out += "\\" + ch
        elif 32 <= c < 127:
            out += ch
        else:
            out += "\\%03o" % c
    return '"' + out + '"'


def isstr(a):
    return 0x808ad0c <= a < 0x8099000


class Emitter:
    def __init__(self, ev):
        self.ev = ev
        self.flat = []
        self.flatten(ev)
        self.pos = {id(e): i for i, e in enumerate(self.flat)}
        self.uses = {}
        self.defs = {}
        for i, e in enumerate(self.flat):
            if e[0] == "call":
                self.defs[e[2]] = i
                for v in list(e[4]) + [x for x in e[5] if x is not None] + [e[3], e[6]]:
                    self.collect(v, i)
            elif e[0] == "if":
                self.collect(e[2], i)
        self.nextnew = {}
        last = None
        for i in range(len(self.flat) - 1, -1, -1):
            self.nextnew[i] = last
            e = self.flat[i]
            if e[0] == "call" and e[3] == ("c", NEW):
                last = i
        self.inl = {}
        for i in range(len(self.flat) - 1, -1, -1):
            e = self.flat[i]
            if e[0] != "call":
                continue
            k = e[2]
            u = sorted(set(self.uses.get(k, [])))
            if len(u) != 1 or e[3] == ("c", NEW) or e[3][0] == "c" and e[3][1] in CTORS:
                continue
            j = u[0]
            if self.flat[j][0] not in ("call", "if"):
                continue
            ok = True
            for m in range(i + 1, j):
                f = self.flat[m]
                if f[0] in ("if", "endif"):
                    ok = False
                    break
                if f[0] != "call":
                    continue
                if f[3][0] == "c" and f[3][1] in CVAL and self.final(m) is None:
                    t = f[4][0]
                    if t in self.flat[j][4] or t in self.flat[j][5]:
                        continue
                if f[3][0] == "c" and f[3][1] in (0x8042a20, 0x80422b0):
                    continue
                if self.final(m) != j:
                    ok = False
                    break
            if ok:
                self.inl[i] = j
        self.vals = {}
        self.cls = {}
        self.temps = {}
        self.pre = []
        self.stores = []
        self.bufcalls = []
        self.nbuf = 0
        self.lines = []
        self.armstack = []
        self.open = []
        self.nlocal = 0
        self.locals = set()
        self.idsphi = None
        self.predecl = set()
        self.endif = {id(f[1]): i for i, f in enumerate(self.flat) if f[0] == "endif"}

    def final(self, m):
        seen = 0
        while m in self.inl:
            m = self.inl[m]
            seen += 1
        return m if seen else None

    def flatten(self, ev):
        for e in ev:
            self.flat.append(e)
            if e[0] == "if":
                self.flatten(e[3])
                self.flatten(e[4])
                self.flat.append(("endif", e))

    def collect(self, v, i):
        if not isinstance(v, tuple):
            return
        if v[0] == "r":
            self.uses.setdefault(v[1], []).append(i)
            return
        for x in v[1:]:
            self.collect(x, i)

    def val(self, v, kind="i"):
        k = v[0]
        if k == "c":
            n = v[1]
            if kind == "s":
                return cquote(cstr(n)) if n else "0"
            if kind == "f":
                return "%d.0f" % n
            return "%#x" % n if n > 255 else str(n)
        if k == "float":
            if v[1] == ("c", 0):
                return "zero"
            return self.val(v[1], "f")
        if k == "r":
            return self.vals.get(v[1], "t%d" % v[1])
        if k == "g":
            name = GLOBALS.get(v[1], "d_%08x" % v[1])
            return name if v[2] == "l" else name + "[0]"
        if k == "phi":
            if v == self.idsphi:
                return "ids"
            for c, arm in reversed(self.armstack):
                if c == v[1]:
                    return self.val(v[2 + arm], kind)
            for x in v[2:]:
                if x and x[0] == "r":
                    return self.val(x)
            return "/* %s */" % fmt(v)
        if k == "sub":
            return "%s - %s" % (self.val(v[1]), self.val(v[2]))
        if k == "sp":
            return self.temps.get(v[1], "fp%+#x" % (v[1] + FRAME))
        return "/* %s */" % fmt(v)

    def method(self, cls, off):
        c = cls
        while c:
            base, slots = VT[c]
            if off in slots:
                return slots[off]
            c = base
        raise SystemExit("no slot %d in %s" % (off, cls))

    def typeof(self, v):
        if v[0] == "phi":
            for c, arm in reversed(self.armstack):
                if c == v[1]:
                    return self.typeof(v[2 + arm])
        if v[0] == "r":
            return self.cls.get(v[1], "CIOSObject")
        if v[0] == "phi":
            for x in v[2:]:
                if x and x[0] == "r":
                    return self.typeof(x)
        return "CIOSObject"

    def stmt(self, s):
        if self.pre:
            self.lines.append(self.ind + "{")
            for p in self.pre:
                self.lines.append(self.ind + "    " + p)
            self.lines.append(self.ind + "    " + s)
            self.lines.append(self.ind + "}")
            self.pre = []
        else:
            self.lines.append(self.ind + s)

    def run(self):
        self.ind = "    "
        self.emit(self.ev)
        return self.lines

    def emit(self, ev):
        for e in ev:
            if e[0] == "store":
                if e[2] >= -FRAME:
                    self.stores.append(e)
            elif e[0] == "call":
                self.call(e)
            elif e[0] == "if":
                self.emit_if(e)
            i = self.pos[id(e)]
            while self.open and self.open[-1][1] <= i:
                self.open.pop()
                self.ind = self.ind[:-4]
                self.stmt("}")

    def emit_if(self, e):
        _, a, cond, then, other = e
        c = cond
        if c[0] == "eq":
            test = "%s != %s" % (self.val(c[1]), self.val(c[2]))
            then, other = other, then
        elif c[0] == "eq0" and c[1][0] == "phi" and c[1][1][0] == "eq0" and c[1][1][1][0] == "g" and \
                c[1][1][1][2] == "b":
            self.idsphi = c[1]
            g = c[1][1][1]
            name = GLOBALS.get(g[1], "d_%08x" % g[1])
            self.stmt("const char *ids = %s[0] != 0 ? %s : 0;" % (name, name))
            test = "ids == 0"
        elif c[0] == "eq0":
            test = "%s == 0" % self.val(c[1])
        else:
            test = "/* %s */" % fmt(c)
        if not real(then) and not real(other):
            return
        for arm in (then, other):
            for f in arm:
                if f[0] == "call" and f[3][0] == "c" and f[3][1] in CTORS:
                    obj = f[4][0][1]
                    end = self.endif[id(e)]
                    if any(u > end for u in self.uses.get(obj, [])):
                        cls = CTORS[f[3][1]][0]
                        name = CLSNAMES.get(cls, "o%x" % f[4][1][1])
                        self.stmt("%s *%s = 0;" % (cls, name))
                        self.predecl.add(obj)
        if not real(then):
            test = negate(test)
            then, other = other, []
        while len(real(then)) == 1 and real(then)[0][0] == "if" and not real(other):
            inner = real(then)[0]
            ic = inner[2]
            if ic[0] != "eq0" or [f for f in inner[3] if f[0] != "store"]:
                break
            self.armstack.append((cond, 1 if not e[3] else 0))
            test = "%s && %s" % (test, negate("%s == 0" % self.val(ic[1])))
            self.armstack.pop()
            then = inner[4]
            e = inner
            cond = ic
        self.stmt("if (%s) {" % test)
        old = self.ind
        self.ind += "    "
        flip = cond[0] == "eq" or not e[3]
        self.armstack.append((cond, 1 if flip else 0))
        self.emit(then)
        self.armstack.pop()
        self.ind = old
        if real(other):
            self.stmt("} else {")
            self.ind += "    "
            self.armstack.append((cond, 0 if flip else 1))
            self.emit(other)
            self.armstack.pop()
            self.ind = old
        self.stmt("}")

    def call(self, e):
        _, a, k, t, args, stack, f5 = e
        i = self.pos[id(e)]
        allargs = list(args) + [x for x in stack if x is not None]
        if t == ("c", NEW):
            return
        if t[0] == "c" and t[1] in CTORS:
            cls, kinds = CTORS[t[1]]
            obj = args[0][1]
            av = ", ".join(self.val(x, kd) for x, kd in zip(allargs[1:], kinds))
            name = CLSNAMES.get(cls)
            if cls == "CContainer" and args[2][0] == "c":
                nm = cstr(args[2][1]).decode()
                if nm.endswith("Container"):
                    name = nm[0].lower() + nm[1:]
                    if nm[:3].isupper():
                        name = nm[:3].lower() + nm[3:]
            uses = [u for u in self.uses.get(obj, []) if u > i]
            nn = self.nextnew.get(i)
            longlived = any(nn is not None and u > nn for u in uses)
            self.cls[obj] = cls
            if obj in self.predecl:
                self.vals[obj] = name
                self.stmt("%s = new %s(%s);" % (name, cls, av))
            elif longlived:
                if not name:
                    name = "o%x" % args[1][1]
                self.vals[obj] = name
                self.stmt("%s *%s = new %s(%s);" % (cls, name, cls, av))
            elif cls in ("CSeAct", "CContainer"):
                var = "p" if cls == "CSeAct" else "c"
                self.stmt("{")
                self.ind += "    "
                self.stmt("%s *%s = new %s(%s);" % (cls, var, cls, av))
                self.open.append((obj, max(uses or [i])))
                self.vals[obj] = var
            else:
                var = "p" if cls == "CSeAct" else "c" if cls == "CContainer" else None
                if var is None:
                    var = name or cls[1].lower() + cls[2:]
                    self.stmt("%s *%s = new %s(%s);" % (cls, var, cls, av))
                else:
                    self.stmt("%s = new %s(%s);" % (var, cls, av))
                self.vals[obj] = var
            self.stores = []
            return
        if t[0] == "c" and t[1] in CVAL:
            f, kinds = CVAL[t[1]]
            frame = args[0][1]
            parts = [self.val(x, kd) for x, kd in zip(args[1:], kinds)]
            if t[1] == 0x8048894:
                parts[1] = self.buffer(args[2], args[1][1])
            text = f % tuple(parts)
            for j in range(i + 1, len(self.flat)):
                g = self.flat[j]
                if g[0] != "call":
                    continue
                if g[3] == ("c", DTOR) and g[4][0] == ("sp", frame):
                    self.nlocal += 1
                    name = "s%d" % self.nlocal
                    self.stmt("CValue %s%s;" % (name, text[6:]))
                    self.temps[frame] = name
                    self.locals.add(frame)
                    return
                if ("sp", frame) in g[4]:
                    break
            self.temps[frame] = text
            return
        if t[0] == "c" and t[1] == DTOR:
            self.temps.pop(args[0][1], None)
            return
        if t[0] == "c" and t[1] in (0x8042a20, 0x80422b0):
            self.bufcalls.append(e)
            return
        expr, rtype = self.callexpr(e)
        if i in self.inl:
            self.vals[k] = expr
            self.cls[k] = rtype
            return
        if not self.uses.get(k):
            self.stmt(expr + ";")
            return
        name = "v%d" % k
        if t == ("c", 0x8048abc) and "root" not in self.vals.values():
            name = "root"
        elif t == ("c", 0x804379c) and "t0" not in self.vals.values():
            name = "t0"
        typ = {"CContainer": "CContainer *", "CIOSObject": "CIOSObject *", "int": "unsigned "}.get(rtype, rtype + " ")
        self.stmt("%s%s = %s;" % (typ, name, expr))
        self.vals[k] = name
        self.cls[k] = rtype

    def callexpr(self, e):
        _, a, k, t, args, stack, f5 = e
        allargs = list(args) + [x for x in stack if x is not None]
        if t[0] == "c" and t[1] in SETTERS:
            f = SETTERS[t[1]]
            n = f.count("%s")
            v = self.val(f5) if t[1] == 0x8047014 else self.val(args[1])
            return self.val(args[0]) + "." + (f % v if n else f), "CValue"
        if t[0] == "c" and t[1] in CALLS:
            f, n, rt = CALLS[t[1]][:3]
            kinds = CALLS[t[1]][3] if len(CALLS[t[1]]) > 3 else "i" * n
            return f % tuple(self.val(x, kd) for x, kd in zip(allargs[:n], kinds)), rt
        if t[0] == "c" and t[1] == 0x804443c:
            fmtstr = cstr(allargs[1][1])
            n = fmtstr.count(b"%")
            return "CTrace::log(%s)" % ", ".join([self.val(allargs[0]), self.val(allargs[1], "s")] +
                                                [self.val(x) for x in allargs[2:2 + n]]), "void"
        if t[0] == "vfn":
            obj = t[1]
            cls = self.typeof(obj)
            if cls == "CContainer" and t[2] == 148:
                cls = "CRootControl"
            m, n = self.method(cls, t[2])
            parts = []
            for j, x in enumerate(allargs[1:1 + n]):
                if x[0] == "sp":
                    size = None
                    if m == "setRaw":
                        size = allargs[1][1]
                    elif m == "setBytes":
                        size = allargs[2][1]
                    parts.append(self.temps.get(x[1]) or self.buffer(x, size))
                else:
                    parts.append(self.val(x))
            o = self.val(obj)
            if cls == "CRootControl":
                o = "((CRootControl *)%s)" % o
            sep = "." if cls == "CValue" else "->"
            return "%s%s%s(%s)" % (o, sep, m, ", ".join(parts)), RET.get(m, "int")
        return "/* call %s */" % fmt(t), "int"

    def buffer(self, x, n):
        base = x[1]
        calls = [c for c in self.bufcalls if c[4][0] == x]
        self.bufcalls = [c for c in self.bufcalls if c[4][0] != x]
        stores = [s for s in self.stores if base <= s[2] < base + (n or 0x10000)]
        self.stores = [s for s in self.stores if s not in stores]
        self.nbuf += 1
        name = "b%d" % self.nbuf
        data = bytearray(n)
        cleared = False
        copied = False
        for c in calls:
            if c[3][1] == 0x8042a20:
                cleared = True
            else:
                data[:] = fwbytes(c[4][1][1], n)
                copied = True
        words = False
        for s in stores:
            off = s[2] - base
            sz = {"l": 4, "w": 2, "b": 1}[s[3]]
            v = s[4]
            if v[0] == "c":
                data[off:off + sz] = (v[1] & (1 << 8 * sz) - 1).to_bytes(sz, "little")
            elif v[0] == "g":
                data[off:off + sz] = fwbytes(v[1], sz)
                words = True
            elif v[0] == "ld" and v[1][0] == "c":
                data[off:off + sz] = fwbytes(v[1][1], sz)
                words = True
            else:
                data[off:off + sz] = b"\x00" * sz
        if n == 1 and cleared and not stores:
            self.pre.append("Byte %s;" % name)
            self.pre.append("memset(&%s, 0, sizeof %s);" % (name, name))
            return "&" + name
        if words:
            text = bytes(data).rstrip(b"\0")
            self.pre.append("char %s[%d] = %s;" % (name, n, cquote(text)))
            return name
        last = max([i for i, c in enumerate(data) if c] or [0]) + 1
        if copied:
            elems = list(data[:last])
        else:
            L = last
            while L < n and 4 * (L - sum(1 for c in data[:L] if c)) < 3 * L:
                L += 1
            elems = list(data[:L])
        self.pre.append("unsigned char %s[%d] = {%s};" % (name, n, ", ".join(map(str, elems))))
        return name


def real(ev):
    return [f for f in ev if f[0] != "store"]


def negate(t):
    if t.endswith(" == 0"):
        return t[:-5] + " != 0"
    if t.endswith(" != 0"):
        return t[:-5] + " == 0"
    return "!(%s)" % t


def sink(ev):
    out = []
    i = 0
    while i < len(ev):
        e = ev[i]
        if e[0] == "if":
            e = ("if", e[1], e[2], sink(e[3]), sink(e[4]))
            while i + 1 < len(ev) and ev[i + 1][0] == "call" and has_phi(used(ev[i + 1]), e[2]):
                f = ev[i + 1]
                e[3].append(subst(f, e[2], 0))
                e[4].append(subst(f, e[2], 1))
                i += 1
        out.append(e)
        i += 1
    return out


def used(e):
    _, a, k, t, args, stack, f5 = e
    if t[0] == "c" and t[1] in CALLS:
        n = CALLS[t[1]][1]
    elif t[0] == "vfn":
        n = 1
    else:
        return []
    return [t] + list(args[:n]) + [x for x in stack if x is not None]


def has_phi(v, c):
    if isinstance(v, tuple):
        if len(v) > 1 and v[0] == "phi" and v[1] == c:
            return True
        return any(has_phi(x, c) for x in v)
    if isinstance(v, list):
        return any(has_phi(x, c) for x in v)
    return False


def subst(v, c, arm):
    if isinstance(v, tuple):
        if len(v) > 1 and v[0] == "phi" and v[1] == c:
            return subst(v[2 + arm], c, arm)
        return tuple(subst(x, c, arm) for x in v)
    if isinstance(v, list):
        return [subst(x, c, arm) for x in v]
    return v


def gen(ev):
    ev = sink(ev)
    lines = Emitter(ev).run()
    print("void startup()")
    print("{")
    print("    int zero = 0;")
    for l in lines:
        print(l)
    print("}")


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--trace", action="store_true")
    a = ap.parse_args()
    tr = Tracer()
    s = State()
    ev, _, _, _ = tr.walk(START, s)
    if a.trace:
        dump(ev)
        return
    gen(ev)


if __name__ == "__main__":
    main()
