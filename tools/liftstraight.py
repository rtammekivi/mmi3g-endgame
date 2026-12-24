#!/usr/bin/env python3
"""Lift branch-free HMI asm functions (frame pointer, optional literal pool right after the code) to C++ by symbolic
execution: register moves, adds, constants, loads, stores, stack arguments and calls through registers. Each function is compiled with
and without a return value and kept only when one of them gives the original bytes; matches are added to
<outdir>/fields.cc and <outdir>/calls.cc for 'split' lines in a cobjects list."""
import argparse
import os
import re
import subprocess
import tempfile

FLAGS = "-Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing"
VARIANTS = {"": FLAGS, "_nosib": FLAGS + " -fno-optimize-sibling-calls", "_nofp": FLAGS + " -fomit-frame-pointer",
            "_nosib_nofp": FLAGS + " -fno-optimize-sibling-calls -fomit-frame-pointer"}


NODELAY = False
CMODE = None


def use_c(gcc, flags):
    global CMODE
    CMODE = gcc
    VARIANTS.clear()
    VARIANTS[""] = flags
    VARIANTS["_nofp"] = flags + " -fomit-frame-pointer"
    if not gcc.endswith("2.95"):
        VARIANTS["_nosib"] = flags + " -fno-optimize-sibling-calls"
        VARIANTS["_nosib_nofp"] = flags + " -fno-optimize-sibling-calls -fomit-frame-pointer"


def use_nodelay():
    global FLAGS, NODELAY
    NODELAY = True
    FLAGS = FLAGS.replace("-fdelayed-branch", "-fno-delayed-branch")
    for k in VARIANTS:
        VARIANTS[k] = VARIANTS[k].replace("-fdelayed-branch", "-fno-delayed-branch")


def flags_for(kind):
    return VARIANTS[max((s for s in VARIANTS if kind.endswith(s)), key=len)]


ARGS = {"r4": "a", "r5": "b", "r6": "c", "r7": "d"}
TYPES = {"l": "int", "w": "short", "b": "signed char"}
UTYPES = {"w": "unsigned short", "b": "unsigned char"}
MEM = r"@r(\d+)|@\((-?\d+),r(\d+)\)|@\(r0,r(\d+)\)"


class Bail(Exception):
    pass


ADDR_NAME = re.compile(r"^(?:\.text\.)?(?:FUN|d|s)_([0-9a-f]{8})$")


def sections_of(path):
    secs = []
    for l in open(path).read().split("\n"):
        if l.startswith("\t.section"):
            secs.append({"addr": int(l.split()[1][2:10], 16), "labels": [], "lines": [], "func": False})
        elif not secs or not l.strip():
            continue
        elif l.endswith(":") and not l.startswith("\t"):
            secs[-1]["labels"].append((l[:-1], len(secs[-1]["lines"])))
        elif l.startswith("\t.type") and l.endswith("@function"):
            secs[-1]["func"] = True
        elif not l.startswith("\t.global"):
            secs[-1]["lines"].append(l)
    return secs


def functions(path):
    """(name, instructions, expected bytes, pool) per code section with a FUN_ label at its start and only pool
    data after it up to the next code section."""
    secs = sections_of(path)
    for k, sec in enumerate(secs):
        if not sec["func"] or len(sec["labels"]) != 1 or sec["labels"][0][1] != 0:
            continue
        name = sec["labels"][0][0]
        if not re.fullmatch(r"FUN_[0-9a-f]{8}", name):
            continue
        ins, data = [], b""
        ok = True
        for l in sec["lines"]:
            if not l.startswith("\t.short"):
                ok = False
                break
            ins.append(re.sub(r"\s+", " ", l.split("! ", 1)[1].split(" ", 1)[1].split(" !")[0]).strip())
            data += int(l.split()[1], 16).to_bytes(2, "little")
        if not ok:
            continue
        pool = {}
        end = sec["addr"] + len(data)
        for nxt in secs[k + 1:]:
            if nxt["func"]:
                break
            if nxt["addr"] != end:
                ok = False
                break
            if all(re.fullmatch(r"\t\.byte 0x00(,0x00)*(\t!.*)?", l) for l in nxt["lines"]):
                break
            for l in nxt["lines"]:
                p = l.split("!", 1)[0].split()
                a = sec["addr"] + len(data)
                if p[0] == ".byte":
                    data += bytes(int(x, 16) for x in p[1].split(","))
                elif p[0] == ".short":
                    data += int(p[1], 16).to_bytes(2, "little")
                elif p[0] in (".ualong", ".long"):
                    m = ADDR_NAME.match(p[1])
                    if m:
                        pool[a] = p[1]
                        data += int(m.group(1), 16).to_bytes(4, "little")
                    elif re.fullmatch(r"0x[0-9a-f]+", p[1]):
                        data += int(p[1], 16).to_bytes(4, "little")
                    else:
                        ok = False
                else:
                    ok = False
            end = sec["addr"] + len(data)
        if ok:
            yield name, sec["addr"], ins, data, pool


class Lifter:
    def __init__(self, ins, base, data, pool):
        self.ins = ins
        self.base = base
        self.data = data
        self.pool = pool
        self.syms = set()
        self.callinfo = {}
        self.frame = 0
        self.out = {}
        self.regs = dict(ARGS)
        self.stmts = []
        self.temps = {}
        self.n = 0
        self.calls = False
        self.pushed = 0

    def temp(self, ctype, expr):
        self.n += 1
        name = "t%d" % self.n
        self.temps[name] = [ctype, expr]
        self.stmts.append(name)
        return name

    def get(self, r):
        v = self.regs.get("r" + r if not r.startswith("r") else r)
        if v is None:
            raise Bail()
        return v

    def addr(self, m):
        if m.group(1) is not None:
            return self.get(m.group(1))
        if m.group(3) is not None:
            return "(%s + %s)" % (self.get(m.group(3)), m.group(2))
        return "(%s + %s)" % (self.get(m.group(4)), self.get("r0"))

    def call(self, target):
        args = []
        for r in ("r4", "r5", "r6", "r7"):
            if self.regs.get(r) is None:
                break
            args.append(self.regs[r])
        if any(self.regs.get(r) is not None for r in ("r4", "r5", "r6", "r7")[len(args):]):
            raise Bail()
        if self.out:
            if len(args) != 4 or sorted(self.out) != list(range(0, 4 * len(self.out), 4)):
                raise Bail()
            args += [self.out[d] for d in sorted(self.out)]
            self.out = {}
        m = re.fullmatch(r"\(int\)R_(FUN_[0-9a-f]{8})", target)
        sym = m.group(1) if m else None
        if re.fullmatch(r"\d+", target) and 0x08048000 <= int(target) < 0x093caf60:
            sym = "FUN_%08x" % int(target)
        t = self.temp("int", None)
        self.callinfo[t] = (sym, target, args)
        for r in ("r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7"):
            self.regs.pop(r, None)
        self.regs["r0"] = t
        self.calls = True

    def run(self):
        ins = list(self.ins)
        k = 0
        while k < len(ins):
            if ins[k] == "rts" or ins[k].startswith(("jsr ", "jmp ")):
                if k + 1 == len(ins) or ins[k + 1].startswith(("jsr", "jmp", "rts", "b")):
                    raise Bail()
                if NODELAY:
                    if ins[k + 1] != "nop":
                        raise Bail()
                    del ins[k + 1]
                else:
                    ins[k], ins[k + 1] = ins[k + 1], ins[k]
                    k += 1
            k += 1
        body = []
        for i in ins:
            m = re.fullmatch(r"mov\.l r(\d+),@-r15", i)
            if m and 8 <= int(m.group(1)) <= 14 or i == "sts.l pr,@-r15":
                self.pushed += 4
                continue
            m = re.fullmatch(r"add #-(\d+),r15", i)
            if m and not self.frame:
                self.frame = int(m.group(1))
                continue
            if i in ("mov r15,r14", "mov r14,r15", "lds.l @r15+,pr", "rts"):
                if i == "rts":
                    body.append("<rts>")
                continue
            m = re.fullmatch(r"mov\.l @r15\+,r(\d+)", i)
            if m and 8 <= int(m.group(1)) <= 14:
                continue
            body.append(i)
        if body.count("<rts>") + sum(b.startswith("jmp ") for b in body) != 1:
            raise Bail()
        for i in body:
            self.step(i)
            if i == "<rts>" or i.startswith("jmp "):
                break
        if self.out:
            raise Bail()
        return self.regs.get("r0")

    def step(self, i):
        regs = self.regs
        if i in ("<rts>", "nop"):
            return
        m = re.fullmatch(r"mov #(-?\d+),r(\d+)", i)
        if m:
            regs["r" + m.group(2)] = m.group(1)
            return
        m = re.fullmatch(r"mov r(\d+),r(\d+)", i)
        if m:
            regs["r" + m.group(2)] = self.get(m.group(1))
            return
        m = re.fullmatch(r"add #(-?\d+),r(\d+)", i)
        if m:
            regs["r" + m.group(2)] = "(%s + %s)" % (self.get(m.group(2)), m.group(1))
            return
        m = re.fullmatch(r"add r(\d+),r(\d+)", i)
        if m:
            regs["r" + m.group(2)] = "(%s + %s)" % (self.get(m.group(2)), self.get(m.group(1)))
            return
        m = re.fullmatch(r"mov\.([lw]) 0x([0-9a-f]+),r(\d+)", i)
        if m:
            a = int(m.group(2), 16)
            off = a - self.base
            n = 4 if m.group(1) == "l" else 2
            if off < 0 or off + n > len(self.data):
                raise Bail()
            if a in self.pool:
                self.syms.add(self.pool[a])
                regs["r" + m.group(3)] = "(int)R_%s" % self.pool[a]
            else:
                v = int.from_bytes(self.data[off:off + n], "little", signed=True)
                if n == 4 and 0x093caf60 <= v < 0x0a000000:
                    self.syms.add("d_%08x" % v)
                    regs["r" + m.group(3)] = "(int)R_d_%08x" % v
                else:
                    regs["r" + m.group(3)] = str(v) if -2 ** 31 < v else "(int)0x%x" % (v & 0xffffffff)
            return
        m = re.fullmatch(r"mov\.l @\((\d+),r14\),r(\d+)", i)
        if m:
            idx = (int(m.group(1)) - self.pushed) // 4
            if idx < 0 or (int(m.group(1)) - self.pushed) % 4:
                raise Bail()
            regs["r" + m.group(2)] = "s%d" % idx
            self.stack = max(getattr(self, "stack", 0), idx + 1)
            return
        m = re.fullmatch(r"mov\.([lwb]) (%s),r(\d+)" % MEM, i)
        if m:
            sz = m.group(1)
            if "r15" in m.group(2) or "r14" in m.group(2):
                raise Bail()
            a = self.addr(re.fullmatch(MEM, m.group(2)))
            regs["r" + m.group(7)] = self.temp(TYPES[sz], "*(%s *)%s" % (TYPES[sz], a))
            return
        m = re.fullmatch(r"extu\.([wb]) r(\d+),r(\d+)", i)
        if m:
            v = self.get(m.group(2))
            t = self.temps.get(v)
            if t and m.group(2) == m.group(3) and t[0] == TYPES[m.group(1)]:
                t[0] = UTYPES[m.group(1)]
                t[1] = t[1].replace("(%s *)" % TYPES[m.group(1)], "(%s *)" % UTYPES[m.group(1)])
            else:
                regs["r" + m.group(3)] = "(%s)%s" % (UTYPES[m.group(1)], v)
            return
        m = re.fullmatch(r"mov\.l r(\d+),@(?:r15|\((\d+),r15\))", i)
        if m and self.frame:
            self.out[int(m.group(2) or 0)] = self.get(m.group(1))
            return
        m = re.fullmatch(r"mov\.([lwb]) r(\d+),(%s)" % MEM, i)
        if m:
            sz = m.group(1)
            if "r15" in m.group(3) or "r14" in m.group(3):
                raise Bail()
            a = self.addr(re.fullmatch(MEM, m.group(3)))
            self.stmts.append("*(%s *)%s = %s;" % (TYPES[sz], a, self.get(m.group(2))))
            return
        m = re.fullmatch(r"(jsr|jmp) @r(\d+)", i)
        if m:
            self.call(self.get(m.group(2)))
            return
        raise Bail()

    def swapped(self):
        st = self.stmts
        for i in range(len(st) - 1):
            if all(x not in self.callinfo and x not in self.temps for x in st[i:i + 2]):
                yield st[:i] + [st[i + 1], st[i]] + st[i + 2:]

    def source(self, name, ret, stmts=None):
        if stmts is not None:
            keep = self.stmts
            self.stmts = stmts
            try:
                return self.source(name, ret)
            finally:
                self.stmts = keep

        def expr(s):
            if s in self.callinfo:
                return " ".join([self.callinfo[s][1]] + self.callinfo[s][2])
            return self.temps[s][1] if s in self.temps else s

        rest = [expr(s) for s in self.stmts] + [ret or ""]
        funcs = set()
        out = []
        top = []
        for k, s in enumerate(self.stmts):
            if s in self.callinfo:
                sym, target, args = self.callinfo[s]
                used = any(re.search(r"\b%s\b" % s, e) for e in rest[k + 1:])
                rtype = "int" if used else "void"
                if sym:
                    fn = "%s%d_%s" % ("F" if used else "V", len(args), sym)
                    funcs.add((rtype, fn, sym, len(args)))
                else:
                    fn = "((%s (*)(%s))%s)" % (rtype, ", ".join(["int"] * len(args)) or "void", target)
                call = "%s(%s);" % (fn, ", ".join(args))
                if CMODE and used:
                    top.append("int %s;" % s)
                    out.append("%s = %s" % (s, call))
                else:
                    out.append("int %s = %s" % (s, call) if used else call)
            elif s in self.temps:
                ctype, e = self.temps[s]
                if CMODE:
                    top.append("%s %s;" % (ctype, s))
                    out.append("%s = %s;" % (s, e))
                else:
                    out.append("%s %s = %s;" % (ctype, s, e))
            else:
                out.append(s)
        params = ["int a", "int b", "int c", "int d"] + ["int s%d" % j for j in range(getattr(self, "stack", 0))]
        if not getattr(self, "stack", 0):
            used = " ".join(rest)
            while params and not re.search(r"\b%s\b" % params[-1].split()[1], used):
                params.pop()
        if ret is not None:
            out.append("return %s;" % ret)
        out = top + out
        text = " ".join(out)
        decl = "".join('extern char R_%s[] __asm__("%s"); ' % (y, y) for y in sorted(self.syms)
                       if "R_%s" % y in text)
        decl += "".join('%s %s(%s) __asm__("%s"); ' % (rtype, fn, ", ".join(["int"] * n) or "void", sym)
                        for rtype, fn, sym, n in sorted(funcs))
        return "%s%s %s(%s) { %s }" % (decl, "int" if ret is not None else "void", name, ", ".join(params),
                                        " ".join(out))


def same(got, want):
    """The compiled bytes are the original's, or all but a trailing halfword after the literal pool that starts the
    next function."""
    return got is not None and (got == want or len(want) - len(got) == 2 and want.startswith(got) and (len(got) % 4 == 0 or want.endswith(b"\0\0")))


def got():
    from classdb import ROOT, word
    a = next(int(line.split()[3], 16) for line in open(os.path.join(ROOT, "layout/MMI3GApplication.hnav.link"))
             if line.startswith("# linker _DYNAMIC "))
    while word(a) != 3:
        a += 8
    return word(a + 4)


def sections(obj, objdump):
    res = subprocess.run([objdump, "-s", "-r", obj], capture_output=True, text=True)
    if res.returncode:
        raise SystemExit(res.stderr[:2000])
    dump = res.stdout
    data, relocs, cur, rcur = {}, {}, None, None
    for line in dump.split("\n"):
        m = re.match(r"Contents of section \.(?:text\.)?(FUN_\w+):", line)
        r = re.match(r"RELOCATION RECORDS FOR \[\.(?:text\.)?(FUN_\w+)\]:", line)
        if m:
            cur, rcur = m.group(1), None
            data[cur] = bytearray()
        elif r:
            rcur, cur = r.group(1), None
            relocs[rcur] = []
        elif line.startswith(("Contents", "RELOCATION")):
            cur = rcur = None
        elif cur and line.startswith(" "):
            data[cur] += bytes.fromhex("".join(line[1:].split("  ")[0].split()[1:]))
        elif rcur and re.match(r"[0-9a-f]{8} ", line):
            relocs[rcur].append(line.split())
    out = {}
    for name, b in data.items():
        for off, kind, val in relocs.get(name, []):
            sym, _, add = val.partition("+")
            m = ADDR_NAME.match(sym)
            o = int(off, 16)
            here = ADDR_NAME.match(name)
            if sym == "_GLOBAL_OFFSET_TABLE_" and kind == "R_SH_GOTPC" and here:
                target = got()
            elif m and (kind == "R_SH_DIR32" or here and kind in ("R_SH_PLT32", "R_SH_REL32", "R_SH_GOTOFF")):
                target = int(m.group(1), 16)
            else:
                b = None
                break
            if kind == "R_SH_GOTOFF":
                target -= got()
            elif kind != "R_SH_DIR32":
                target -= int(here.group(1), 16) + o
            v = target + (int(add, 16) if add else 0) + int.from_bytes(b[o:o + 4], "little")
            b[o:o + 4] = (v & 0xffffffff).to_bytes(4, "little")
        if b is not None:
            out[name] = bytes(b)
    return out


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
    ap.add_argument("--swaps", action="store_true", help="also try every adjacent pair of stores swapped")
    ap.add_argument("--extra", default="", help="flags added to every variant")
    ap.add_argument("--only", help="file of names to lift (default: all)")
    ap.add_argument("--prefix", action="store_true", help="accept code that matches the start of the section, as clscheck.py")
    args = ap.parse_args()
    if args.extra:
        for k in VARIANTS:
            VARIANTS[k] += " " + args.extra
    only = set(open(args.only).read().split()) if args.only else None
    lo, hi = (int(x, 16) for x in args.range.split("-"))
    if args.nodelay:
        use_nodelay()
    if args.c:
        use_c(args.gcc, args.c)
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
                if name in skip or not (lo <= int(name[4:], 16) < hi) or only is not None and name not in only:
                    continue
                try:
                    lf = Lifter(ins, base, data, pool)
                    r0 = lf.run()
                except Bail:
                    continue
                srcs = [lf.source(name, r0)] if r0 is not None else []
                srcs.append(lf.source(name, None))
                if args.swaps:
                    for st in lf.swapped():
                        if r0 is not None:
                            srcs.append(lf.source(name, r0, st))
                        srcs.append(lf.source(name, None, st))
                cands[name] = (data, srcs, "calls" if lf.calls else "fields")
    found = {}
    misses = {}
    with tempfile.TemporaryDirectory() as tmp:
        nv = max([len(c[1]) for c in cands.values()] or [0])
        for suffix, v in [(x, y) for x in VARIANTS for y in range(nv)]:
            todo = [(n, c) for n, c in cands.items() if n not in found and len(c[1]) > v]
            for k in range(0, len(todo), 4000):
                chunk = todo[k:k + 4000]
                src = os.path.join(tmp, "v%s%d_%d%s" % (suffix, v, k, ".c" if CMODE else ".cc"))
                with open(src, "w") as f:
                    f.write("\n".join(c[1][v] for _, c in chunk) + "\n" if CMODE else 'extern "C" {\n' + "\n".join(c[1][v] for _, c in chunk) + "\n}\n")
                s, o = os.path.splitext(src)[0] + ".s", os.path.splitext(src)[0] + ".o"
                while True:
                    res = subprocess.run([args.cc + "/xgcc", "-B" + args.cc + "/", "-m4", "-ml", "-fno-leading-underscore",
                                          "-w"] + VARIANTS[suffix].split() + ["-ffunction-sections", "-S", "-o", s, src],
                                         capture_output=True, text=True)
                    if not res.returncode:
                        break
                    bad = {int(x) - (1 if CMODE else 2) for x in re.findall(r"\.cc?:(\d+): (?!warning|\(Each|for each)", res.stderr)}
                    if not bad or not CMODE:
                        raise SystemExit(res.stderr[:2000])
                    chunk = [c for j, c in enumerate(chunk) if j not in bad]
                    with open(src, "w") as f:
                        f.write("\n".join(c[1][v] for _, c in chunk) + "\n")
                subprocess.run([args.asm_bin, "-little", "--isa=sh4", "-o", o, s], check=True)
                got = sections(o, args.objdump)
                for n, c in chunk:
                    g = got.get(n)
                    if same(g, c[0]) or args.prefix and g and c[0].startswith(g):
                        found[n] = (c[2] + suffix, c[1][v])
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
        path = os.path.join(args.outdir, kind + (".c" if CMODE else ".cc"))
        old = (open(path).read().splitlines()[1:] if CMODE else open(path).read().splitlines()[2:-1]) if os.path.exists(path) else []
        lines = sorted(set(old) | set(funcs), key=lambda l: re.findall(r" (FUN_[0-9a-f]{8})\(", l)[-1])
        with open(path, "w") as f:
            flags = flags_for(kind)
            if CMODE:
                f.write("/* asmtree-cflags: -gcc=%s %s */\n" % (CMODE, flags) + "\n".join(lines) + "\n")
            else:
                f.write("/* asmtree-cflags: -gcc=3.4 %s */\n" % flags + 'extern "C" {\n' + "\n".join(lines) + "\n}\n")
        print(path, len(funcs))
    print("%d candidates, %d match" % (len(cands), len(found)))


if __name__ == "__main__":
    main()
