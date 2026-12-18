#!/usr/bin/env python3
"""Lift HMI asm functions with branches to C++ one instruction at a time: registers become int variables, the T bit
a variable, branches gotos, calls through declared functions. Functions that set up a stack frame or use
instructions outside the handled set are skipped. Like liftstraight.py, each function is compiled with and without
a return value and kept only when it gives the original bytes; matches go to <outdir>/goto.cc (and goto_nosib.cc)."""
import argparse
import os
import re
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import liftstraight  # noqa: E402
from liftstraight import VARIANTS, flags_for, functions, same, sections, use_c, use_nodelay  # noqa: E402

REG = r"r(\d+)"
DELAYED = ("bra", "bt.s", "bf.s", "jsr", "jmp", "rts", "bsr", "braf", "bsrf")
SIZES = {"l": "int", "w": "short", "b": "signed char"}


class Bail(Exception):
    pass


class Lifter:
    def __init__(self, base, ins, data, pool, ret, allargs=False):
        self.allargs = allargs
        self.ret = ret
        self.frame = False
        self.locals = 0
        self.saved = None
        self.stackargs = 0
        self.out = {}
        self.outvars = set()
        self.defined = set() if allargs == "min" else {4, 5, 6, 7}
        self.base = base
        self.ins = ins
        self.data = data
        self.pool = pool
        self.syms = set()
        self.funcs = set()
        self.used = set()
        self.calls = False

    def lit(self, a, n):
        off = a - self.base
        if off < 0 or off + n > len(self.data):
            raise Bail()
        if a in self.pool and n == 4:
            self.syms.add(self.pool[a])
            return "(int)R_%s" % self.pool[a]
        v = int.from_bytes(self.data[off:off + n], "little", signed=True)
        if n == 4 and 0x093caf60 <= (v & 0xffffffff) < 0x0a000000:
            self.syms.add("d_%08x" % (v & 0xffffffff))
            return "(int)R_d_%08x" % (v & 0xffffffff)
        return str(v) if v > -2 ** 31 else "(int)0x%x" % (v & 0xffffffff)

    def r(self, n):
        n = int(n)
        if n in (14, 15):
            raise Bail()
        self.used.add(n)
        return "r%d" % n

    def mem(self, text):
        m = re.fullmatch(r"@r14|@\((\d+),r14\)", text)
        if m and self.locals:
            d = int(m.group(1) or 0)
            if d >= self.locals:
                return self.stackarg(d - self.locals)
            return "(int)fr + %d" % d
        if text == "@(r0,r14)" and self.locals:
            return "(int)fr + %s" % self.r(0)
        m = re.fullmatch(r"@\((\d+),r14\)", text)
        if m and self.saved is not None:
            return self.stackarg(int(m.group(1)))
        m = re.fullmatch(r"@r(\d+)", text)
        if m:
            return self.r(m.group(1))
        m = re.fullmatch(r"@\((-?\d+),r(\d+)\)", text)
        if m:
            return "%s + %s" % (self.r(m.group(2)), m.group(1))
        m = re.fullmatch(r"@\(r0,r(\d+)\)", text)
        if m:
            return "%s + r0" % self.r(m.group(1))
        raise Bail()

    def stackarg(self, d):
        d -= self.saved
        if d < 0 or d % 4:
            raise Bail()
        self.stackargs = max(self.stackargs, d // 4 + 1)
        return "(int)&s%d" % (d // 4)

    def call(self, target, tail, k, reg=None):
        m = re.fullmatch(r"\(int\)R_(FUN_[0-9a-f]{8})", target)
        sym = m.group(1) if m else None
        if re.fullmatch(r"\d+", target) and 0x08048000 <= int(target) < 0x093caf60:
            sym = "FUN_%08x" % int(target)
        self.calls = True
        n = 0
        while n < 4 and (self.allargs is True or 4 + n in self.defined):
            n += 1
        args = ", ".join("r%d" % (4 + j) for j in range(n))
        self.used.update(range(4, 4 + n))
        if self.out:
            if sorted(self.out) != list(range(0, 4 * len(self.out), 4)):
                raise Bail()
            self.used.update((4, 5, 6, 7))
            n = 4 + len(self.out)
            args = ", ".join(["r4", "r5", "r6", "r7"] + ["o%d" % d for d in sorted(self.out)])
            self.outvars.update(self.out)
            self.out = {}
        self.defined = set()
        used = (self.ret if tail else self.r0_used(k + 2) or reg == 0)
        rtype = "int" if used else "void"
        if sym:
            fn = "C%d%s_%s" % (n, "" if used else "v", sym)
            self.funcs.add((rtype, fn, sym, n))
            e = "%s(%s)" % (fn, args)
        else:
            e = "((%s (*)(%s))%s)(%s)" % (rtype, ", ".join(["int"] * n) or "void", target, args)
        if tail:
            return ("return %s;" % e) if used else "%s; return;" % e
        self.defined.add(0)
        return ("r0 = %s;" % e) if used else "%s;" % e

    def r0_used(self, k):
        for j, i in enumerate(self.ins[k:], k):
            op = i.split(" ")[0]
            if op == "rts":
                return self.ret
            if op == "jsr" and i != "jsr @r0" and j + 1 < len(self.ins):
                slot = self.ins[j + 1]
                return bool(re.search(r"\br0\b", slot.split(" ", 1)[1].rsplit(",", 1)[0])) if " " in slot else False
            if op in DELAYED or op in ("bt", "bf"):
                return True
            ops = i.split(" ", 1)[1].split(",") if " " in i else []
            src = ",".join(ops[:-1]) if len(ops) > 1 else ""
            if "r0" in re.findall(r"r\d+", src) or "@r0" in i or ",r0)" in i or "(r0," in i:
                return True
            if ops and ops[-1] == "r0":
                if op in ("add", "sub", "and", "or", "xor", "cmp/eq", "cmp/hs", "cmp/ge", "cmp/hi", "cmp/gt", "tst",
                          "shll", "shlr", "shal", "shar", "dt", "cmp/pl", "cmp/pz") or op.startswith(("shl", "sha")):
                    return True
                return False
        return True

    def one(self, i, a):
        self._cur = i
        m = re.fullmatch(r"mov\.l r(\d+),@(?:r15|\((\d+),r15\))", i)
        if m and self.frame:
            d = int(m.group(2) or 0)
            self.out[d] = True
            return "o%d = %s;" % (d, "(int)fr" if m.group(1) == "14" and self.locals else self.r(m.group(1)))
        if i == "nop":
            return ""
        m = re.fullmatch(r"sh([la])d r(\d+),r(\d+)", i)
        if m:
            x = self.r(m.group(3))
            cast = "(unsigned)" if m.group(1) == "l" else ""
            return "%s = %s%s << %s;" % (x, cast, x, self.r(m.group(2)))
        m = re.fullmatch(r"mov #(-?\d+),r(\d+)", i)
        if m:
            return "%s = %s;" % (self.r(m.group(2)), m.group(1))
        m = re.fullmatch(r"mov r14,r(\d+)", i)
        if m and self.locals:
            return "%s = (int)fr;" % self.r(m.group(1))
        m = re.fullmatch(r"add r14,r(\d+)", i)
        if m and self.locals:
            return "%s += (int)fr;" % self.r(m.group(1))
        m = re.fullmatch(r"mov r(\d+),r(\d+)", i)
        if m:
            return "%s = %s;" % (self.r(m.group(2)), self.r(m.group(1)))
        m = re.fullmatch(r"mov\.([lw]) 0x([0-9a-f]+),r(\d+)", i)
        if m:
            return "%s = %s;" % (self.r(m.group(3)), self.lit(int(m.group(2), 16), 4 if m.group(1) == "l" else 2))
        m = re.fullmatch(r"mov\.([lwb]) (@[^,]+(?:,r\d+\))?),r(\d+)", i)
        if m and not m.group(2).endswith("+"):
            return "%s = *(%s *)(%s);" % (self.r(m.group(3)), SIZES[m.group(1)], self.mem(m.group(2)))
        m = re.fullmatch(r"mov\.([lwb]) r(\d+),(@.+)", i)
        if m and not m.group(3).startswith("@-"):
            return "*(%s *)(%s) = %s;" % (SIZES[m.group(1)], self.mem(m.group(3)), self.r(m.group(2)))
        m = re.fullmatch(r"add #(-?\d+),r(\d+)", i)
        if m:
            return "%s += %s;" % (self.r(m.group(2)), m.group(1))
        m = re.fullmatch(r"(add|sub|and|or|xor) r(\d+),r(\d+)", i)
        if m:
            op = {"add": "+", "sub": "-", "and": "&", "or": "|", "xor": "^"}[m.group(1)]
            return "%s %s= %s;" % (self.r(m.group(3)), op, self.r(m.group(2)))
        m = re.fullmatch(r"(and|or|xor) #(\d+),r0", i)
        if m:
            op = {"and": "&", "or": "|", "xor": "^"}[m.group(1)]
            return "%s %s= %s;" % (self.r(0), op, m.group(2))
        m = re.fullmatch(r"(neg|not) r(\d+),r(\d+)", i)
        if m:
            return "%s = %s%s;" % (self.r(m.group(3)), "-" if m.group(1) == "neg" else "~", self.r(m.group(2)))
        m = re.fullmatch(r"ext([us])\.([bw]) r(\d+),r(\d+)", i)
        if m:
            t = ("unsigned " if m.group(1) == "u" else "signed ") + ("char" if m.group(2) == "b" else "short")
            return "%s = (%s)%s;" % (self.r(m.group(4)), t, self.r(m.group(3)))
        m = re.fullmatch(r"(shll|shal|shlr|shar)(2|8|16)? r(\d+)", i)
        if m:
            n = m.group(2) or "1"
            x = self.r(m.group(3))
            if m.group(1) in ("shll", "shal"):
                return "%s <<= %s;" % (x, n)
            if m.group(1) == "shlr":
                return "%s = (unsigned)%s >> %s;" % (x, x, n)
            return "%s >>= %s;" % (x, n)
        m = re.fullmatch(r"mul\.l r(\d+),r(\d+)", i)
        if m:
            self.used.add("macl")
            return "macl = %s * %s;" % (self.r(m.group(1)), self.r(m.group(2)))
        m = re.fullmatch(r"sts macl,r(\d+)", i)
        if m:
            return "%s = macl;" % self.r(m.group(1))
        m = re.fullmatch(r"cmp/(eq|hs|ge|hi|gt) r(\d+),r(\d+)", i)
        if m:
            x, y = self.r(m.group(3)), self.r(m.group(2))
            if m.group(1) in ("hs", "hi"):
                x, y = "(unsigned)" + x, "(unsigned)" + y
            op = {"eq": "==", "hs": ">=", "ge": ">=", "hi": ">", "gt": ">"}[m.group(1)]
            return "t = %s %s %s;" % (x, op, y)
        m = re.fullmatch(r"cmp/(pl|pz) r(\d+)", i)
        if m:
            return "t = %s %s 0;" % (self.r(m.group(2)), ">" if m.group(1) == "pl" else ">=")
        m = re.fullmatch(r"cmp/eq #(-?\d+),r0", i)
        if m:
            return "t = %s == %s;" % (self.r(0), m.group(1))
        m = re.fullmatch(r"tst r(\d+),r(\d+)", i)
        if m:
            return "t = (%s & %s) == 0;" % (self.r(m.group(2)), self.r(m.group(1)))
        m = re.fullmatch(r"tst #(\d+),r0", i)
        if m:
            return "t = (%s & %s) == 0;" % (self.r(0), m.group(1))
        m = re.fullmatch(r"mov\.([lwb]) @r(\d+)\+,r(\d+)", i)
        if m and m.group(2) != m.group(3):
            p = self.r(m.group(2))
            return "%s = *(%s *)(%s); %s += %d;" % (self.r(m.group(3)), SIZES[m.group(1)], p, p,
                                                   {"l": 4, "w": 2, "b": 1}[m.group(1)])
        m = re.fullmatch(r"negc r(\d+),r(\d+)", i)
        if m:
            return "%s = -%s - t;" % (self.r(m.group(2)), self.r(m.group(1)))
        m = re.fullmatch(r"subc r(\d+),r\1", i)
        if m:
            return "%s = -t;" % self.r(m.group(1))
        m = re.fullmatch(r"movt r(\d+)", i)
        if m:
            return "%s = t;" % self.r(m.group(1))
        m = re.fullmatch(r"dt r(\d+)", i)
        if m:
            x = self.r(m.group(1))
            return "%s -= 1; t = %s == 0;" % (x, x)
        raise Bail()

    def emit(self, i, a):
        s = self.one(i, a)
        m = re.match(r"r(\d+) ", s)
        if m:
            self.defined.add(int(m.group(1)))
        return s

    def run(self):
        ins = self.ins
        addrs = [self.base + 2 * k for k in range(len(ins))]
        skip = set()
        if "mov r15,r14" in ins:
            self.saved = 4 * sum(1 for i in ins[:ins.index("mov r15,r14")]
                                 if re.fullmatch(r"mov\.l r(8|9|1[0-4]),@-r15", i) or i == "sts.l pr,@-r15")
            for k, i in enumerate(ins[:ins.index("mov r15,r14")]):
                m = re.fullmatch(r"add #-(\d+),r15", i)
                if m:
                    self.locals += int(m.group(1))
                    skip.add(k)
                m = re.fullmatch(r"sub r(\d+),r15", i)
                if m:
                    ld = [j for j in range(k) if re.fullmatch(r"mov\.w 0x[0-9a-f]+,r%s" % m.group(1), ins[j])]
                    if not ld:
                        raise Bail()
                    self.locals = int(self.lit(int(ins[ld[-1]].split()[1].split(",")[0], 16), 2))
                    skip.update((k, ld[-1]))
            if self.locals % 4 or self.locals < 0:
                raise Bail()
            for k, i in enumerate(ins[:-1]):
                big = re.fullmatch(r"add r(\d+),r14", i)
                if self.locals and not big and re.fullmatch(r"add #\d+,r14", i):
                    run, tot, j, seen = [], 0, k, set()
                    while j < len(ins) and j not in seen:
                        seen.add(j)
                        if re.fullmatch(r"add #\d+,r14", ins[j]):
                            run.append(j)
                            tot += int(ins[j][5:].split(",")[0])
                        elif ins[j] == "mov r14,r15":
                            break
                        elif re.search(r"\br14\b", ins[j]):
                            tot = -1
                            break
                        if j and ins[j - 1].startswith("bra "):
                            j = (int(ins[j - 1].split()[1], 16) - self.base) // 2
                        else:
                            j += 1
                    if tot == self.locals:
                        skip.update(run)
                    continue
                if big:
                    nxt = [x for x in ins[k + 1:] if re.search(r"\br14\b", x)]
                    if not nxt or nxt[0] != "mov r14,r15":
                        continue
                    if big:
                        ld = [j for j in range(k) if re.fullmatch(r"mov\.w 0x[0-9a-f]+,r%s" % big.group(1), ins[j])]
                        if not ld or self.lit(int(ins[ld[-1]].split()[1].split(",")[0], 16), 2) != str(self.locals):
                            continue
                        skip.add(ld[-1])
                    skip.add(k)
        for k, i in enumerate(ins):
            m = re.fullmatch(r"mov\.l r(\d+),@-r15", i)
            if (m and 8 <= int(m.group(1)) <= 14) or i in ("sts.l pr,@-r15", "mov r15,r14", "mov r14,r15",
                                                             "lds.l @r15+,pr"):
                skip.add(k)
            m = re.fullmatch(r"mov\.l @r15\+,r(\d+)", i)
            if m and 8 <= int(m.group(1)) <= 14:
                skip.add(k)
            if self.frame and re.fullmatch(r"add #\d+,r15", i):
                skip.add(k)
            if re.fullmatch(r"add #-\d+,r15", i) and k not in skip:
                self.frame = True
                skip.add(k)
        targets = set()
        for i in ins:
            m = re.fullmatch(r"(bt|bf|bt\.s|bf\.s|bra) 0x([0-9a-f]+)", i)
            if m:
                targets.add(int(m.group(2), 16))
        for t in targets:
            if t not in addrs:
                raise Bail()
        out = []
        k = 0
        while k < len(ins):
            i, a = ins[k], addrs[k]
            if a in targets:
                out.append("L%x:;" % a)
            op = i.split(" ")[0]
            if op in DELAYED:
                if k + 1 >= len(ins):
                    raise Bail()
                if addrs[k + 1] in targets:
                    raise Bail()
                slot = "" if k + 1 in skip else self.emit(ins[k + 1], addrs[k + 1])
                if op in ("bt.s", "bf.s"):
                    tgt = int(i.split()[1], 16)
                    if re.search(r"\bt = ", slot):
                        out.append("{ int c = t; %s if (%sc) goto L%x; }" % (slot, "" if op == "bt.s" else "!", tgt))
                    else:
                        out.append("%s if (%st) goto L%x;" % (slot, "" if op == "bt.s" else "!", tgt))
                elif op == "bra":
                    out.append("%s goto L%x;" % (slot, int(i.split()[1], 16)))
                elif op == "rts":
                    out.append("%s return RET;" % slot)
                elif op in ("jsr", "jmp"):
                    m = re.fullmatch(r"(?:jsr|jmp) @r(\d+)", i)
                    if not m:
                        raise Bail()
                    tgt = self.target(out, int(m.group(1)), k)
                    out.append("%s %s" % (slot, self.call(tgt, op == "jmp", k, int(m.group(1)))))
                else:
                    raise Bail()
                k += 2
                continue
            if k not in skip:
                m = re.fullmatch(r"(bt|bf) 0x([0-9a-f]+)", i)
                if m:
                    out.append("if (%st) goto L%s;" % ("" if m.group(1) == "bt" else "!", m.group(2)))
                else:
                    out.append(self.emit(i, a))
            k += 1
        if not out or not out[-1].rstrip().endswith(";") or not re.search(r"(return [^;]*;|goto L[0-9a-f]+;)$", out[-1]):
            raise Bail()
        self.body = out
        return True

    def target(self, out, reg, k):
        """The call target: a register loaded from the pool right before stays symbolic in the source."""
        for j in range(k - 1, -1, -1):
            m = re.fullmatch(r"mov\.l 0x([0-9a-f]+),r(\d+)", self.ins[j])
            if m and int(m.group(2)) == reg:
                v = self.lit(int(m.group(1), 16), 4)
                if re.fullmatch(r"\(int\)R_FUN_[0-9a-f]{8}|\d+", v):
                    return v
                break
            if re.search(r",r%d$" % reg, self.ins[j]) or self.ins[j].split(" ")[0] in DELAYED[:3] + ("bt", "bf"):
                break
        return self.r(reg)

    def source(self, name):
        ret = self.ret
        regs = sorted(set(r for r in self.used if isinstance(r, int)) | {0})
        params = ["int r%d" % n for n in (4, 5, 6, 7)]
        locs = ["r%d" % n for n in regs if n not in (4, 5, 6, 7)] + ["t"]
        if self.locals:
            locs.append("fr[%d]" % (self.locals // 4))
        if "macl" in self.used:
            locs.append("macl")
        locs += ["o%d" % d for d in sorted(self.outvars)]
        body = " ".join(self.body).replace("return RET;", "return r0;" if ret else "return;")
        if self.stackargs:
            params += ["int s%d" % j for j in range(self.stackargs)]
        while not self.stackargs and params and not re.search(r"\b%s\b" % params[-1].split()[1], body):
            params.pop()
        decl = "".join('extern char R_%s[] __asm__("%s"); ' % (y, y) for y in sorted(self.syms) if "R_%s" % y in body)
        decl += "".join('%s %s(%s) __asm__("%s"); ' % (rtype, fn, ", ".join(["int"] * n) or "void", sym)
                        for rtype, fn, sym, n in sorted(self.funcs))
        return "%s%s %s(%s) { int %s; %s }" % (decl, "int" if ret else "void", name, ", ".join(params),
                                                ", ".join(locs), body)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("asm")
    ap.add_argument("outdir")
    ap.add_argument("--exclude", help="file of names to skip")
    ap.add_argument("--cc", required=True, help="GCC 3.4.4 build directory")
    ap.add_argument("--as", dest="asm_bin", required=True)
    ap.add_argument("--objdump", default="sh4-unknown-linux-gnu-objdump")
    ap.add_argument("--misses", help="write the candidates that did not match here")
    ap.add_argument("--nodelay", action="store_true", help="functions built with -fno-delayed-branch")
    ap.add_argument("--c", metavar="FLAGS", help="emit C (.c, no wrapper) and compile with these flags and --cc")
    ap.add_argument("--gcc", default="2.95", help="-gcc= value written to the output header")
    ap.add_argument("--range", default="0-ffffffff", help="lo-hi hex address range of candidates")
    ap.add_argument("--extra", default="", help="flags added to every variant")
    ap.add_argument("--prefix", action="store_true", help="accept code that matches the start of the section, as clscheck.py")
    args = ap.parse_args()
    lo, hi = (int(x, 16) for x in args.range.split("-"))
    if args.nodelay:
        use_nodelay()
    if args.c:
        use_c(args.gcc, args.c)
    if args.extra:
        for k in VARIANTS:
            VARIANTS[k] += " " + args.extra
    skip = set(open(args.exclude).read().split()) if args.exclude else set()
    for f in os.listdir(args.outdir):
        if f.endswith((".cc", ".c")):
            skip.update(re.findall(r" (FUN_[0-9a-f]{8})\([^)]*\) \{", open(os.path.join(args.outdir, f)).read()))
    cands = {}
    for seg in sorted(os.listdir(args.asm)):
        d = os.path.join(args.asm, seg)
        if not os.path.isdir(d):
            continue
        for f in sorted(os.listdir(d)):
            for name, base, ins, data, pool in functions(os.path.join(d, f)):
                if name in skip or not (lo <= int(name[4:], 16) < hi):
                    continue
                try:
                    srcs = []
                    for ret, allargs in ((True, False), (False, False), (True, True), (False, True), (True, "min"), (False, "min")):
                        lf = Lifter(base, ins, data, pool, ret, allargs)
                        lf.run()
                        srcs.append(lf.source(name))
                except Bail:
                    continue
                cands[name] = (data, srcs)
    found, misses = {}, {}
    with tempfile.TemporaryDirectory() as tmp:
        for suffix, v in [(x, y) for x in VARIANTS for y in range(6)]:
            todo = [(n, c) for n, c in cands.items() if n not in found]
            for k in range(0, len(todo), 4000):
                chunk = todo[k:k + 4000]
                src = os.path.join(tmp, "v%s%d_%d%s" % (suffix, v, k, ".c" if liftstraight.CMODE else ".cc"))
                s, o = os.path.splitext(src)[0] + ".s", os.path.splitext(src)[0] + ".o"
                while True:
                    with open(src, "w") as f:
                        f.write("\n".join(c[1][v] for _, c in chunk) + "\n" if liftstraight.CMODE else 'extern "C" {\n' + "\n".join(c[1][v] for _, c in chunk) + "\n}\n")
                    res = subprocess.run([args.cc + "/xgcc", "-B" + args.cc + "/", "-m4", "-ml",
                                          "-fno-leading-underscore", "-w"] + VARIANTS[suffix].split()
                                         + ["-ffunction-sections", "-S", "-o", s, src], capture_output=True, text=True)
                    if not res.returncode:
                        break
                    bad = {int(x) - (1 if liftstraight.CMODE else 2) for x in re.findall(r"\.cc?:(\d+): (?!warning|\(Each|for each)", res.stderr)}
                    if not bad:
                        raise SystemExit(res.stderr[:2000])
                    chunk = [c for j, c in enumerate(chunk) if j not in bad]
                subprocess.run([args.asm_bin, "-little", "--isa=sh4", "-o", o, s], check=True)
                got = sections(o, args.objdump)
                for n, c in chunk:
                    g = got.get(n)
                    if same(g, c[0]) or args.prefix and g and c[0].startswith(g):
                        found[n] = ("goto" + suffix, c[1][v])
                    elif v == 0 and not suffix:
                        misses[n] = (c[1][0], got.get(n), c[0])
    if args.misses:
        with open(args.misses, "w") as f:
            for n, (src, got, want) in sorted(misses.items()):
                if n not in found:
                    f.write("%s\n  got  %s\n  want %s\n" % (src, got.hex() if got else "-", want.hex()))
    byfile = {}
    for n, (kind, src) in found.items():
        byfile.setdefault(kind, []).append(src)
    for kind, funcs in sorted(byfile.items()):
        path = os.path.join(args.outdir, kind + (".c" if liftstraight.CMODE else ".cc"))
        old = (open(path).read().splitlines()[1:] if liftstraight.CMODE else open(path).read().splitlines()[2:-1]) if os.path.exists(path) else []
        lines = sorted(set(old) | set(funcs), key=lambda l: re.findall(r" (FUN_[0-9a-f]{8})\(", l)[-1])
        with open(path, "w") as f:
            flags = flags_for(kind)
            if liftstraight.CMODE:
                f.write("/* asmtree-cflags: -gcc=%s %s */\n" % (liftstraight.CMODE, flags) + "\n".join(lines) + "\n")
            else:
                f.write("/* asmtree-cflags: -gcc=3.4 %s */\n" % flags + 'extern "C" {\n' + "\n".join(lines) + "\n}\n")
        print(path, len(funcs))
    print("%d candidates, %d match" % (len(cands), len(found)))


if __name__ == "__main__":
    main()
