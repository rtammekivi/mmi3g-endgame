"""Generate the traced DSI handlers `trace; if (chk(self, p + 20)) return; code = *(short *)(p + 22); if (code == 1000) { name; info; assert m_56; call(m_56, args) } else if ...`: genhandler1000.py <out.cc> <address file or comma list>; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
OPT = {"reread": "2", "pin": "", "nolive": "", "slocal": "", "pinp": "", "sfirst": "", "pins": "", "xs": (0, 0, 0)}
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int chkH(char *self, char *p) __asm__("FUN_086fd83c");
int nameH(char *self) __asm__("FUN_086fcfd8");

struct SubH {
    char m_pad[56];
    char *m_56;
};

"""


def why(x=''):
    if os.environ.get('GEN_WHY'):
        print('  fail at line', sys._getframe(1).f_lineno, x)
    return None


def sym(a):
    a = int(a, 16)
    return a


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = []
    for l in t.split("\n"):
        m = re.match(r"\t\.short 0x[0-9a-f]+\t! ([0-9a-f]+) (.*)", l)
        if m:
            ins.append((int(m.group(1), 16), m.group(2)))
    names = {}
    for l in t.split("\n"):
        m = re.match(r"\t\.(?:ualong|long) (\S+)\t! ([0-9a-f]+)", l)
        if m:
            names[int(m.group(2), 16)] = m.group(1)
    return ins, names


def poolsym(txt, names):
    m = re.search(r"mov\.l 0x([0-9a-f]+),r\d+ ! ([0-9a-f]+)", txt)
    return m


def build(a):
    ins, names = parse(a)
    n = len(ins)
    txt = [x[1] for x in ins]

    def lit(s):
        m = re.match(r"mov\.l 0x([0-9a-f]+),r(\d+) ! ([0-9a-f]+)$", s)
        if not m:
            return None
        nm = names.get(int(m.group(1), 16))
        return (nm, int(m.group(2)), int(m.group(3), 16))

    def wlit(s):
        m = re.match(r"mov\.w 0x([0-9a-f]+),r(\d+) ! ([0-9a-f]+)$", s)
        return (int(m.group(2)), int(m.group(3), 16)) if m else None

    if txt[:2] != ["mov.l r8,@-r15", "mov r4,r8"]:
        return why()
    pro = []
    k = 0
    while k < n and not txt[k].startswith("jsr"):
        pro.append(txt[k])
        k += 1
    pm = [lit(s) for s in pro]
    pm = [x for x in pm if x]
    if len(pm) != 2 or pm[0][2] != 0x8079758:
        return why()
    traceinfo = pm[1][0]
    first = next(i for i in range(n) if (lit(txt[i]) or (0, 0, 0))[2] == 0x86fcfd8)
    jj = first
    while jj > first - 10:
        w = wlit(txt[jj])
        if w and w[0] == 1:
            break
        jj -= 1
    first = jj
    regs0 = {4: ("A", "self", 0), 5: ("A", "p", 0), "q": 1}
    i = 0
    while i < first:
        s = txt[i]
        i += 1
        if s.startswith("jsr"):
            step(regs0, txt[i])
            i += 1
            for kk in range(8):
                regs0.pop(kk, None)
            continue
        step(regs0, s)
    regs0 = {kk: v for kk, v in regs0.items() if isinstance(kk, int) and kk >= 8 and kk != 14 and kk != 15 and (v[0] == "A")}
    cases = []
    i = first
    while i < n:
        l = lit(txt[i])
        if l and l[2] == 0x86fcfd8 and any(t.startswith("jsr") for t in txt[i + 1:i + 3]):
            j = i
            code = None
            while j > i - 10:
                w = wlit(txt[j])
                if w and w[0] == 1:
                    code = w[1]
                    break
                j -= 1
            fmt = None
            q = i + 2
            while q < n:
                l2 = lit(txt[q])
                if l2 and l2[1] == 5 and l2[0] and l2[0].startswith("s_"):
                    fmt = l2[0]
                    break
                q += 1
            while q < n and not (lit(txt[q]) and lit(txt[q])[2] == 0x8084cfc):
                q += 1
            if q >= n:
                return why()
            ln = None
            w = wlit(txt[q + 1])
            q2 = q
            line = None
            for t2 in txt[q:q + 4]:
                m = re.match(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)$", t2)
                if m:
                    line = int(m.group(1), 16)
                mm = re.match(r"mov #(\d+),r4$", t2)
                if mm:
                    line = int(mm.group(1))
                if re.match(r"mov r\d+,r4$", t2) and code is not None:
                    line = code
            if line is None:
                return why(txt[q:q + 4])
            fl = None
            for t2 in txt[q:q + 4]:
                x = lit(t2)
                if x and x[1] == 5:
                    fl = x[0]
            q += 1
            while q < n and not txt[q].startswith("jsr"):
                q += 1
            q += 2
            st = j
            while q < n and not txt[q].startswith("jsr"):
                q += 1
            call = txt[st:q + 2]
            cases.append(dict(code=code, fmt=fmt, line=line, file=fl, call=call, jsr=txt[q]))
        i += 1
    if not cases or any(c["code"] is None or not c["fmt"] for c in cases):
        return why()
    return dict(a=a, trace=traceinfo, regs0=regs0, cases=cases, names=names)


def arg_exprs(call, regs0, names, jsr):
    r = dict(regs0)
    m = re.match(r"jsr @r(\d+)", jsr)
    jr = int(m.group(1))
    pending = False
    done = False
    n = len(call)
    idx = 0
    out = None
    while idx < n:
        s = call[idx]
        idx += 1
        if s.startswith("jsr"):
            if idx == n - 1:
                callee = r.get(int(re.match(r"jsr @r(\d+)", s).group(1)))
                s2 = call[idx]
                idx += 1
                if not step(r, s2):
                    return why(s2)
                if not (isinstance(callee, tuple) and callee[0] == "FUN"):
                    return why("callee")
                if r.get(4) != "M56":
                    return why("r4")
                st = r.get("stk", {})
                return callee[1], [r.get(k) for k in (5, 6, 7)] + [st[o] for o in sorted(st)]
            if idx < n:
                if not step(r, call[idx]):
                    return why(call[idx])
                idx += 1
            for kk in range(8):
                r.pop(kk, None)
            r.pop("stk", None)
            continue
        if not step(r, s):
            return why(s)
    return why("end")


def A(v):
    return isinstance(v, tuple) and v[0] == "A"


def step(r, s):
    x = re.match(r"add #(-?\d+),r15$", s)
    if x:
        return True
    x = re.match(r"mov\.l r(\d+),@(?:\((\d+),)?r15\)?$", s)
    if x:
        r.setdefault("stk", {})[int(x.group(2) or 0)] = r.get(int(x.group(1)), "?")
        return True
    if re.match(r"(tst|cmp/\w+|bt|bf|bt\.s|bf\.s|bra|nop)\b", s):
        return True
    x = re.match(r"mov\.l 0x([0-9a-f]+),r(\d+) ! ([0-9a-f]+)$", s)
    if x:
        r[int(x.group(2))] = ("FUN", int(x.group(3), 16))
        return True
    x = re.match(r"mov\.w 0x([0-9a-f]+),r(\d+) ! ([0-9a-f]+)$", s)
    if x:
        r[int(x.group(2))] = ("C", int(x.group(3), 16))
        return True
    x = re.match(r"mov r(\d+),r(\d+)$", s)
    if x:
        r[int(x.group(2))] = r.get(int(x.group(1)), "?")
        return True
    x = re.match(r"mov #(-?\d+),r(\d+)$", s)
    if x:
        r[int(x.group(2))] = ("C", int(x.group(1)))
        return True
    x = re.match(r"add #(-?\d+),r(\d+)$", s)
    if x:
        v = r.get(int(x.group(2)))
        if isinstance(v, tuple) and v[0] == "C":
            r[int(x.group(2))] = ("C", v[1] + int(x.group(1)))
            return True
        if A(v):
            if v == ("A", "p", 0) and int(x.group(1)) == 20 and "q" in r:
                r[int(x.group(2))] = ("A", "q", 0)
            else:
                r[int(x.group(2))] = ("A", v[1], v[2] + int(x.group(1)))
            return True
        return False
    x = re.match(r"add r(\d+),r(\d+)$", s)
    if x:
        a1 = r.get(int(x.group(1)))
        v = r.get(int(x.group(2)))
        if isinstance(a1, tuple) and a1[0] == "C" and A(v):
            r[int(x.group(2))] = ("A", v[1], v[2] + a1[1])
            return True
        if isinstance(v, tuple) and v[0] == "C" and A(a1):
            r[int(x.group(2))] = ("A", a1[1], a1[2] + v[1])
            return True
        if isinstance(v, tuple) and v[0] == "C" and isinstance(a1, tuple) and a1[0] == "C":
            r[int(x.group(2))] = ("C", v[1] + a1[1])
            return True
        return False
    x = re.match(r"mov\.l @(?:\((\d+),)?r(\d+)\)?,r(\d+)$", s)
    if x:
        v = r.get(int(x.group(2)))
        d = int(x.group(1) or 0)
        if A(v) and v[1] == "self" and v[2] + d == 180:
            r[int(x.group(3))] = "M56"
        elif A(v):
            r[int(x.group(3))] = ("L", "int", v[1], v[2] + d)
        else:
            return False
        return True
    x = re.match(r"mov\.([lwb]) @\(r0,r(\d+)\),r(\d+)$", s)
    if x:
        v = r.get(int(x.group(2)))
        c0 = r.get(0)
        if A(v) and isinstance(c0, tuple) and c0[0] == "C":
            r[int(x.group(3))] = ("L", {"l": "int", "w": "short", "b": "char"}[x.group(1)], v[1], v[2] + c0[1])
            return True
        return False
    x = re.match(r"mov\.([wb]) @r(\d+),r(\d+)$", s)
    if x:
        v = r.get(int(x.group(2)))
        if A(v):
            r[int(x.group(3))] = ("L", "short" if x.group(1) == "w" else "char", v[1], v[2])
            return True
        return False
    x = re.match(r"ext([us])\.([wb]) r(\d+),r(\d+)$", s)
    if x:
        v = r.get(int(x.group(3)))
        if isinstance(v, tuple) and v[0] == "L":
            tn = ("unsigned " if x.group(1) == "u" else "") + ("short" if x.group(2) == "w" else "char")
            if x.group(1) == "s" and x.group(2) == "b":
                tn = "signed char"
            r[int(x.group(4))] = ("L", tn, v[2], v[3])
            return True
        return False
    return False


def gen(a, idx):
    b = build(a)
    if not b:
        return why()
    s = ""
    ext = ""
    body = ""
    fnames = {}
    for ci, c in enumerate(b["cases"]):
        res = arg_exprs(c["call"], b["regs0"], b["names"], c["jsr"])
        if not res:
            return why()
        callee, args = res
        ps = []
        es = []
        for v in args:
            if v is None:
                break
            if A(v):
                ps.append("char *")
                es.append(v[1] if v[2] == 0 else "%s + %d" % (v[1], v[2]))
            elif isinstance(v, tuple) and v[0] == "L":
                ps.append(v[1])
                es.append("*(%s *)(%s + %d)" % (v[1], v[2], v[3]))
            elif isinstance(v, tuple) and v[0] == "C":
                ps.append("int")
                es.append(str(v[1]))
            else:
                break
        c["proto"] = ("int" if c["jsr"] == "jsr @r0" else "void") + " g%s_%d(char *o%s) __asm__(\"FUN_%08x\");" % (a, ci, "".join(", %s" % t for t in ps), callee)
        c["callx"] = "g%s_%d(s->m_56%s);" % (a, ci, "".join(", %s" % e for e in es))
        c["n"] = ci
    t = []
    t.append("extern const CHBTraceInfo t%s __asm__(\"%s\");" % (a, b["trace"]))
    files = sorted(set(c["file"] for c in b["cases"]))
    t.append("extern const char file%s[] __asm__(\"%s\");" % (a, files[0]))
    if len(files) > 1:
        return why()
    for c in b["cases"]:
        t.append("extern const char fmt%s_%d[] __asm__(\"%s\");" % (a, c["n"], c["fmt"]))
    for c in b["cases"]:
        t.append(c["proto"])
    t.append("")
    t.append("void f%s(char *self, char *p) __asm__(\"FUN_%s\");" % (a, a))
    pr = next((kk for kk, v in b["regs0"].items() if v == ("A", "p", 0)), None)
    if OPT["pinp"] and pr is not None:
        t.append("void f%s(char *self, char *p0)" % a)
        t.append("{")
        t.append("    register char *p __asm__(\"r%d\") = p0;" % pr)
    else:
        t.append("void f%s(char *self, char *p)" % a)
        t.append("{")
    t.append("    CHBTrace trace(&t%s);" % a)
    if not OPT["slocal"] and OPT["sfirst"] and not OPT["pins"]:
        t.append("    SubH *s;")
    hasq = any(v == ("A", "q", 0) for v in b["regs0"].values())
    if hasq:
        t.append("    char *q = p + 20;")
    t.append("    if (chkH(self, %s))" % ("q" if hasq else "p + 20"))
    t.append("        return;")
    for nm, k in zip(("self", "p", "q"), OPT["xs"]):
        if nm == "q" and not hasq:
            continue
        for _ in range(k):
            t.append("    __asm__ volatile(\"\" : : \"r\"(%s));" % nm)
    if OPT["pin"]:
        t.append("    register int code __asm__(\"r5\") = *(short *)(p + 22);")
        t.append("    __asm__(\"\" : \"+r\"(code));")
    elif not OPT["reread"]:
        t.append("    short code = *(short *)(p + 22);")
    if OPT["pins"]:
        sr = re.search(r"add #124,r(\d+)", " ".join(b["cases"][0]["call"])).group(1)
        t.append("    register SubH *s __asm__(\"r%s\");" % sr)
    elif not OPT["slocal"] and not OPT["sfirst"]:
        t.append("    SubH *s;")
    for ci, c in enumerate(b["cases"]):
        t.append("    %sif (%s == %d) {" % ("" if ci == 0 else "} else ", ("*(short *)(p + 22)" if (ci == 0 or OPT["reread"] != "2" or not hasq) else "*(short *)(q + 2)") if OPT["reread"] else "code", c["code"]))
        t.append("        int n = nameH(self);")
        t.append("        %ss = (SubH *)(self + 124);" % ("SubH *" if OPT["slocal"] else ""))
        t.append("        trace.info(fmt%s_%d, n);" % (a, c["n"]))
        t.append("        if (!s->m_56)")
        t.append("            hbAssertFailed(%d, file%s);" % (c["line"], a))
        t.append("        " + c["callx"])
    t.append("    }")
    if not OPT["nolive"]:
        t.append("    __asm__ volatile(\"\" : : \"r\"(p));")
    t.append("}")
    t.append("")
    return "\n".join(t)


if __name__ == "__main__":
    out = sys.argv[1]
    addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
    kept = []
    for a in addrs:
        a = a.lstrip("0") if False else a
        g = None
        r = False
        if os.environ.get("GEN_XSEARCH"):
            import itertools
            for xs, sl in itertools.product(itertools.product(range(4), repeat=3), ("", "1")):
                OPT.update(reread="2", slocal=sl, pinp="", sfirst="", pins="", xs=xs)
                try:
                    g = gen(a, 0)
                except Exception:
                    g = None
                if not g:
                    break
                tmp = out + ".tmp.cc"
                open(tmp, "w").write(HEAD + g)
                buf = io.StringIO()
                with contextlib.redirect_stdout(buf):
                    r = clscheck.check(tmp, None, True)
                if r:
                    print(a, "xs", xs)
                    break
            if r:
                print(a, "OK")
                kept.append(g)
            else:
                print(a, "FAIL")
            continue
        for rr in ("2", "1", ""):
            for sl, pn in (("", ""), ("1", ""), ("", "1"), ("1", "1"), ("", "f"), ("", "s")):
                OPT.update(reread=rr, slocal=sl, pinp="" if pn in "fs" else pn, sfirst="1" if pn == "f" else "", pins="1" if pn == "s" else "")
                try:
                    g = gen(a, 0)
                except Exception as e:
                    print(a, "error", e)
                    g = None
                if not g:
                    continue
                tmp = out + ".tmp.cc"
                open(tmp, "w").write(HEAD + g)
                buf = io.StringIO()
                with contextlib.redirect_stdout(buf):
                    r = clscheck.check(tmp, None, True)
                if not r:
                    open("/tmp/av32_f_%s_%s_%s%s.cc" % (a, rr or "0", sl or "0", pn or "0"), "w").write(HEAD + g)
                if r:
                    break
            if r or not g:
                break
        if not g:
            print(a, "unsupported")
            continue
        print(a, "OK" if r else "FAIL")
        if r:
            kept.append(g)
    if kept:
        open(out, "w").write(HEAD + "\n".join(kept))
    if os.path.exists(out + ".tmp.cc"):
        os.remove(out + ".tmp.cc")
