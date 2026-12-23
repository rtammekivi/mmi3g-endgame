#!/usr/bin/env python3
"""tools/genfsmarms.py <out.cc> addr...|listfile: FSM triggers (trace, state assert, illegal-call check, run-once
loop) whose arms are read from the asm by a forward data-flow pass: each arm is a conjunction of atoms (calls, field
tests and compares) and a list of actions (calls, owner vcalls, field stores, trace lines). Keeps what matches;
ASM_DIR names the asm tree."""
import os
import re,sys
D=os.environ.get("ASM_DIR", "out/build-hnav/MMI3GApplication/asm/seg0") + "/"
def load(f):
    t=open(D+f+".S").read()
    return [(int(m.group(1),16),m.group(2).strip()) for m in re.finditer(r"\.short 0x[0-9a-f]+\t! ([0-9a-f]{8}) (.*)",t)]

def S(e):
    if e is None: return "_"
    if isinstance(e,int): return "#%d"%e
    if isinstance(e,str): return e
    k=e[0]
    if k=="ld": return "[%s%s]"%(S(e[1]),"+%d"%e[2] if e[2] else "")
    if k=="add": return "(%s+%d)"%(S(e[1]),e[2])
    if k=="sym": return e[1]
    return str(e)

def ADD(b,k):
    if isinstance(b,tuple) and b[0]=="add": return ("add",b[1],b[2]+k) if b[2]+k else b[1]
    if isinstance(b,int): return b+k
    return ("add",b,k) if k else b
def LD(b,k=0):
    if isinstance(b,tuple) and b[0]=="add": return ("ld",b[1],b[2]+k)
    return ("ld",b,k)

def sim(ins):
    """forward pass; returns list of (addr, kind, data) events with block-merged register states"""
    preds={}
    ev=[]
    regs={4:"this",5:"a1",6:"a2",7:"a3",15:"sp"}
    for r in (8,9,10,11,12,13,14): regs[r]="cs%d"%r
    cur=dict(regs)
    i=0
    def put(tgt,state):
        preds.setdefault(tgt,[]).append(dict(state))
    def ex(s,R):
        e=ex0(s,R)
        if e and e[0]=="cmp":
            R["T"]=e[1:]
        if e and e[0]=="st" and (e[1]=="sp" or isinstance(e[1],tuple) and e[1][0]=="add" and e[1][1]=="sp"):
            R[("m",e[1])]=e[2]
        return e
    def ML(R,b,k=0):
        v=R.get(("m",ADD(b,k)))
        return v if v is not None else LD(b,k)
    def ex0(s,R):
        m=re.match(r"mov\.([lw]) 0x[0-9a-f]+,r(\d+)\s*! (-?[0-9a-f]+)$",s)
        if m:
            v=m.group(3)
            R[int(m.group(2))]=int(v,16) if m.group(1)=="w" else (("sym",v.zfill(8)) if len(v)>=7 else int(v,16)); return None
        m=re.match(r"mov #(-?\d+),r(\d+)$",s)
        if m: R[int(m.group(2))]=int(m.group(1)); return None
        m=re.match(r"mova 0x([0-9a-f]+),r0$",s)
        if m: R[0]=("mova",int(m.group(1),16)); return None
        m=re.match(r"mov\.b @\(r0,r(\d+)\),r(\d+)$",s)
        if m and isinstance(R.get(0),tuple) and R[0][0]=="mova":
            R[int(m.group(2))]=("jt",R[0][1],R.get(int(m.group(1))),False); return None
        m=re.match(r"mov\.w @\(r0,r(\d+)\),r(\d+)$",s)
        if m and isinstance(R.get(0),tuple) and R[0][0]=="mova":
            x=R.get(int(m.group(1)))
            need(isinstance(x,tuple) and x[0]=="addr" and x[1]==x[2], "word table idx")
            R[int(m.group(2))]=("jt",R[0][1],x[1],"w"); return None
        m=re.match(r"extu\.b r(\d+),r(\d+)$",s)
        if m and isinstance(R.get(int(m.group(1))),tuple) and R[int(m.group(1))][0]=="jt":
            R[int(m.group(2))]=R[int(m.group(1))][:3]+(True,); return None
        m=re.match(r"mov r(\d+),r(\d+)$",s)
        if m: R[int(m.group(2))]=R.get(int(m.group(1))); return None
        m=re.match(r"mov\.l @\((\d+),r(\d+)\),r(\d+)$",s)
        if m: R[int(m.group(3))]=ML(R,R.get(int(m.group(2))),int(m.group(1))); return None
        m=re.match(r"mov\.l @r(\d+),r(\d+)$",s)
        if m: R[int(m.group(2))]=ML(R,R.get(int(m.group(1)))); return None
        m=re.match(r"mov\.l @\(r0,r(\d+)\),r(\d+)$",s)
        if m:
            b=R.get(int(m.group(1))); k=R.get(0)
            R[int(m.group(2))]=ML(R,b,k) if isinstance(k,int) else ML(R,k,b) if isinstance(b,int) else ("idx",b,k); return None
        m=re.match(r"mov\.l r(\d+),@\(r0,r(\d+)\)$",s)
        if m:
            b=R.get(int(m.group(2))); k=R.get(0)
            need(isinstance(k,int), "idx store")
            return ("st",ADD(b,k),R.get(int(m.group(1))))
        m=re.match(r"add #(-?\d+),r(\d+)$",s)
        if m:
            r=int(m.group(2)); R[r]=ADD(R.get(r),int(m.group(1))); return None
        m=re.match(r"add r(\d+),r(\d+)$",s)
        if m:
            r=int(m.group(2)); a=R.get(int(m.group(1)))
            b=R.get(r)
            R[r]=ADD(b,a) if isinstance(a,int) else ADD(a,b) if isinstance(b,int) else ("addr",b,a); return None
        m=re.match(r"sub r(\d+),r(\d+)$",s)
        if m:
            r=int(m.group(2)); a=R.get(int(m.group(1)))
            R[r]=ADD(R.get(r),-a) if isinstance(a,int) else ("?",s); return None
        m=re.match(r"shll2 r(\d+)$",s)
        if m: r=int(m.group(1)); R[r]=("shl2",R.get(r)); return None
        m=re.match(r"mov\.l r(\d+),@-r15$",s)
        if m: R[15]=ADD(R.get(15),-4); return ("push",R.get(int(m.group(1))))
        m=re.match(r"sts\.l pr,@-r15$",s)
        if m: R[15]=ADD(R.get(15),-4); return None
        m=re.match(r"mov\.l r(\d+),@\((\d+),r(\d+)\)$",s)
        if m: return ("st",ADD(R.get(int(m.group(3))),int(m.group(2))),R.get(int(m.group(1))))
        m=re.match(r"mov\.l r(\d+),@r(\d+)$",s)
        if m: return ("st",R.get(int(m.group(2))),R.get(int(m.group(1))))
        m=re.match(r"mov\.b r(\d+),@r(\d+)$",s)
        if m: return ("stb",R.get(int(m.group(2))),R.get(int(m.group(1))))
        m=re.match(r"(cmp/p[lz]) r(\d+)$",s)
        if m:
            v=R.get(int(m.group(2)))
            return ("cmp",m.group(1),0,v)
        m=re.match(r"(tst|cmp/\w+) (\S+),r(\d+)$",s)
        if m:
            a=m.group(2); a=int(a[1:]) if a.startswith("#") else R.get(int(a[1:]))
            return ("cmp",m.group(1),a,R.get(int(m.group(3))))
        m=re.match(r"\S+ (?:.*,)?r(\d+)$",s)
        if m: R[int(m.group(1))]=("?",s)
        return None
    while i<len(ins):
        a,s=ins[i]
        if a in preds:
            ps=preds[a]+([cur] if cur is not None else [])
            m={}
            for r in set().union(*ps):
                vs=[p.get(r) for p in ps]
                if all(v==vs[0] for v in vs): m[r]=vs[0]
                else: m[r]=("phi",a,r)
            cur=m
            ev.append((a,"label",None))
        if cur is None:
            cur={}
        m=re.match(r"jsr @r(\d+)$",s)
        if m:
            tgt=cur.get(int(m.group(1)))
            e=ex(ins[i+1][1],cur)
            if e: ev.append((ins[i+1][0],)+(e[0],e[1:]))
            ev.append((a,"call",(tgt,[cur.get(r) for r in (4,5,6,7)],cur.get(15))))
            for r in range(8): cur.pop(r,None)
            cur[0]=("ret",a)
            i+=2; continue
        m=re.match(r"(bt|bf|bra)(\.s)? 0x([0-9a-f]+)$",s)
        if m:
            t=int(m.group(3),16)
            ds=m.group(2) or m.group(1)=="bra"
            tc=cur.get("T")
            if ds:
                e=ex(ins[i+1][1],cur)
                if e: ev.append((ins[i+1][0],)+(e[0],e[1:]))
            ev.append((a,"br",(m.group(1),t,tc)))
            zero=None
            if m.group(1)!="bra":
                c=next((x for x in reversed(ev[:-1]) if x[1] in ("cmp","call","st","stb")),None)
                if c and c[1]=="cmp" and c[2][0]=="tst" and c[2][1]==c[2][2]:
                    zero=c[2][1]
            if zero is not None and m.group(1)=="bt":
                put(t,{r:(0 if v==zero else v) for r,v in cur.items()})
            else:
                put(t,cur)
            if zero is not None and m.group(1)=="bf":
                cur={r:(0 if v==zero else v) for r,v in cur.items()}
            if m.group(1)=="bra": cur=None
            i+=2 if ds else 1; continue
        m=re.match(r"braf r(\d+)$",s)
        if m:
            from classdb import fw, off
            v=cur.get(int(m.group(1)))
            need(isinstance(v,tuple) and v[0]=="jt", "braf")
            c=next(x for x in reversed(ev) if x[1]=="cmp")
            need(c[2][0]=="cmp/hi" and isinstance(c[2][1],int) and c[2][2]==v[2], "braf bound")
            n=c[2][1]+1
            o=off(v[1])
            if v[3]=="w":
                import struct
                tg=[a+4+x for x in struct.unpack("<%dh"%n,fw[o:o+2*n])]
            else:
                tg=[a+4+(b-256 if b>127 and not v[3] else b) for b in fw[o:o+n]]
            e=ex(ins[i+1][1],cur)
            if e: ev.append((ins[i+1][0],)+(e[0],e[1:]))
            ev.append((a,"switch",(v[2],tg)))
            for x in tg: put(x,cur)
            cur=None
            i+=2; continue
        if s=="rts":
            ev.append((a,"rts",None)); cur=None; i+=2; continue
        e=ex(s,cur)
        if e: ev.append((a,e[0],e[1:]))
        i+=1
    return ev



TRACE_CTOR, TRACE_DTOR, INFO, ENABLED = "08079758", "0807970c", "08079ddc", "080796b0"
ASSERT, ERRMSG, FMT_CTOR, FMT_CSTR, FMT_DTOR = "08084cfc", "0807eebc", "0806dd60", "0806da0e", "0806da00"
FLAGS = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
         "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n")
SYMS = ("/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c "
        "_ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */\n")
HEAD = FLAGS + SYMS + """#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

"""


class Fail(Exception):
    pass


def need(c, why):
    if not c:
        raise Fail(why)


def tgt(e):
    return e[1] if isinstance(e, tuple) and e[0] == "sym" else None


POOL = {}


def symname(v):
    return POOL.get(v) or ("FUN_" if int(v, 16) < 0x093caf60 else "d_") + v


class Gen:
    variants = (None,)
    var = None
    def __init__(self, a):
        self.a = a
        self.ins = load("FUN_" + a)
        for n in re.findall(r"\.u?a?long (\S+)\t", open(D + "FUN_" + a + ".S").read()):
            if not n.startswith("0x"):
                POOL[n.split("_")[-1].zfill(8)] = n
        self.ev = sim(self.ins)
        self.fields = {}
        self.syms = {}
        self.funcs = {}
        self.params = 0
        self.pptr = set()
        self.locals = {}
        self.localval = {}

    def sym(self, v):
        n = "k%s_%s" % (v, self.a)
        self.syms[v] = n
        return n

    def field(self, off, typ="int"):
        old = self.fields.get(off)
        need(old is None or old == typ, "field type clash %d" % off)
        self.fields[off] = typ
        return "m_%d" % off

    def expr(self, e, T=None):
        if isinstance(e, int):
            return str(e)
        if isinstance(e, str):
            m = re.match(r"a(\d)$", e)
            if m:
                self.params = max(self.params, int(m.group(1)))
                return "@%s@" % e
            if e == "this":
                return "(int)this"
            raise Fail("expr " + e)
        if e[0] == "sym":
            return "(int)" + self.sym(e[1])
        if e[0] == "ld" and e[1] == "this":
            return self.field(e[2])
        if e[0] == "ld" and e[1] == "sp" and e[2] >= 0 and e[2] % 4 == 0:
            return self.expr("a%d" % (4 + e[2] // 4))
        if e[0] == "ld" and isinstance(e[1], str) and re.match(r"a\d$", e[1]) and e[2] % 4 == 0:
            self.params = max(self.params, int(e[1][1]))
            self.pptr.add(e[1])
            return "%s[%d]" % (e[1], e[2] // 4)
        if e[0] == "add" and e[1] == "this":
            return "(int)((char *)this + %d)" % e[2]
        if T is not None and e == T:
            return "(int)&trace"
        if e[0] == "add" and isinstance(e[2], int) and not self.islocal(e, T) and e[1] != "sp":
            return "(%s + %d)" % (self.expr(e[1], T), e[2])
        if e in self.locals:
            return "(int)&" + self.locals[e]
        if e in self.localval:
            return self.expr(self.localval[e])
        raise Fail("expr %s" % S(e))

    def call(self, d, stk, T, ret=False):
        f, args, sp = d
        t = tgt(f)
        if t == INFO and args[0] == T:
            vals = [x for x in args[1:]]
            while vals and vals[-1] is None:
                vals.pop()
            need(all(v is not None for v in vals), "info gap")
            if stk:
                need(len(vals) == 3, "info stack")
                vals += stk
            return "trace.info(%s);" % ", ".join("(const char *)" + self.expr(v) if i == 0 else self.expr(v)
                                                   for i, v in enumerate(vals))
        vals = list(args)
        while vals and vals[-1] is None:
            vals.pop()
        if stk:
            need(len(vals) == 4, "stack arg")
            vals += stk
        need(all(v is not None for v in vals), "arg gap")
        ptys = ["const int &" if v in self.localval else "int" for v in vals]
        if t:
            need(vals, "no r4")
            n = "%s%s_%s" % ("f" if ret else "v", t, self.a)
            need(self.funcs.get(n, (0, 0, 0, ptys))[3] == ptys, "callee types")
            self.funcs[n] = (t, len(vals), ret, ptys)
            return "%s(%s)" % (n, ", ".join(self.expr(v, T) for v in vals))
        if isinstance(f, tuple) and f[0] == "ld" and isinstance(f[1], tuple) and f[1][0] == "ld" and f[1][2] == 0:
            o = f[1][1]
            need(vals and vals[0] == o, "vcall this")
            if isinstance(o, tuple) and o[0] == "ld" and o[1] == "this":
                on = self.field(o[2], "char *")
            elif o == "this":
                on = "(char *)this"
            else:
                raise Fail("vcall obj %s" % S(o))
            rest = [self.expr(v, T) for v in vals[1:]]
            ty = ("int" if ret else "void") + " (**)(char *%s)" % ("".join(", " + x for x in ptys[1:]))
            return "(*(%s)(*(char **)%s + %d))(%s)" % (ty, on, f[2], ", ".join([on] + rest))
        raise Fail("call %s" % S(f))

    def build(self):
        ev = [e for e in self.ev]
        i = 0
        def nxt(kinds=("call", "cmp", "br", "st", "stb")):
            nonlocal i
            while i < len(ev) and (ev[i][1] not in kinds or ev[i][1] == "st" and self.islocal(ev[i][2][0], "sp")):
                i += 1
            need(i < len(ev), "eof")
            e = ev[i]
            i += 1
            return e
        e = nxt()
        while e[1] == "st" and self.islocal(e[2][0], "sp"):
            e = nxt()
        need(e[1] == "call" and tgt(e[2][0]) == TRACE_CTOR, "ctor")
        T = e[2][1][0]
        ti = tgt(e[2][1][1])
        need(ti, "trace info")
        self.ti = ti
        e = nxt()
        need(e[1] == "call" and tgt(e[2][0]) == INFO and e[2][1][0] == T, "info0")
        self.info0 = [x for x in e[2][1][1:] if x is not None]
        need(all(tgt(x) for x in self.info0), "info0 args")
        e = nxt()
        need(e[1] == "cmp" and e[2][0] == "cmp/eq" and isinstance(e[2][1], int), "state cmp")
        st = e[2][2]
        need(isinstance(st, tuple) and st[0] == "ld" and st[1] == "this", "state field")
        self.stoff, self.stk = st[2], e[2][1]
        e = nxt()
        need(e[1] == "br" and e[2][0] == "bf", "state br")
        e = nxt()
        need(e[1] == "call" and tgt(e[2][0]) == ASSERT and isinstance(e[2][1][0], int), "assert")
        self.l1, self.file1 = e[2][1][0], tgt(e[2][1][1])
        e = nxt()
        need(e[1] == "br" and e[2][0] == "bra", "bra1")
        end = e[2][1]
        e = nxt()
        need(e[1] == "cmp" and e[2][0] == "tst" and e[2][1] == e[2][2], "busy tst")
        b = e[2][1]
        need(isinstance(b, tuple) and b[0] == "ld" and b[1] == "this", "busy field")
        self.boff = b[2]
        e = nxt()
        need(e[1] == "br" and e[2][0] == "bt", "busy br")
        e = nxt()
        need(e[1] == "call" and tgt(e[2][0]) == FMT_CTOR, "fmt")
        M = e[2][1][0]
        self.fmtargs = [x for x in e[2][1][1:] if x is not None]
        need(all(tgt(x) for x in self.fmtargs), "fmt args")
        e = nxt()
        need(e[1] == "call" and tgt(e[2][0]) == FMT_CSTR, "cstr")
        e = nxt()
        need(e[1] == "call" and tgt(e[2][0]) == ERRMSG, "err")
        self.l2, self.file2 = e[2][1][0], tgt(e[2][1][1])
        e = nxt()
        need(e[1] == "call" and tgt(e[2][0]) == FMT_DTOR, "fmt dtor")
        e = nxt()
        need(e[1] == "br" and e[2][0] == "bra" and e[2][1] == end, "bra2")
        k = i
        while k < len(ev) and ev[k][1] != "br" and not (ev[k][1] == "st" and ev[k][2][0] == ADD("this", self.boff)):
            k += 1
        need(k < len(ev) and ev[k][1] == "st" and ev[k][2][1] == 1, "busy store")
        del ev[k]
        j = next((k for k in range(i, len(ev)) if ev[k][1] == "call" and tgt(ev[k][2][0]) == ENABLED), None)
        need(j, "isEnabled")
        labels = [ev[k][0] for k in range(i, j) if ev[k][1] == "label"]
        join = labels[-1]
        body = [x for x in ev[i:j] if x[1] != "label"]
        used = set()
        for x in body:
            if x[1] == "call":
                used.update(ADD(x[2][2], 4 * k) for k in range(4))
                used.update(a for a in x[2][1] if a is not None)
        body = [x for x in body if not (x[1] == "st" and self.islocal(x[2][0], T) and x[2][0] not in used)]
        arms = []
        atoms, acts, pend, stores = [], [], [], []
        for x in body:
            if x[1] == "call":
                pend.append(x)
            elif x[1] == "st":
                if self.islocal(x[2][0], T):
                    pend.append(("lst", x[2]))
                else:
                    pend.append(x)
            elif x[1] == "cmp":
                atoms.append([x, pend])
                pend = []
            elif x[1] == "br":
                kind, t = x[2][:2]
                if kind == "bra":
                    need(t == join, "bra not join")
                    need(atoms, "arm without atoms")
                    arms.append((atoms, pend, stores))
                    atoms, pend, stores = [], [], []
                else:
                    need(atoms and len(atoms[-1]) == 2, "branch without cmp")
                    atoms[-1].append(kind)
                    atoms[-1].append(t)
            else:
                raise Fail("ev " + x[1])
        need(not atoms and not [p for p in pend], "trailing")
        e = ev[j]
        e2 = next(x for x in ev[j + 1:] if x[1] == "call")
        need(tgt(e2[2][0]) == INFO, "notproc")
        nm = e2[2][1][2]
        need(isinstance(nm, tuple) and nm[0] == "idx" and tgt(nm[1]) and nm[2] == ("shl2", ("ld", "this", self.stoff)), "names")
        self.notp, self.names = tgt(e2[2][1][1]), tgt(nm[1])
        self.T = T
        self.arms = []
        for atoms, acts, stores in arms:
            conds = []
            for at in atoms:
                need(len(at) == 4, "atom")
                (_, _, (op, a, b)), pre, kind, t = at
                need(t > 0, "t")
                if isinstance(b, tuple) and b[0] == "ret":
                    need(op == "tst" and a == b and len(pre) == 1 and pre[0][1] == "call" and pre[0][0] == b[1], "ret atom")
                    c = self.call(pre[0][2], None, T, True)
                    conds.append(c if kind == "bt" else "!" + c)
                    continue
                need(not pre, "pre")
                x = self.expr(b)
                if op == "tst":
                    need(a == b, "tst")
                    conds.append(x if kind == "bt" else "!" + x)
                elif op == "cmp/eq":
                    conds.append("%s %s %s" % (x, "==" if kind == "bf" else "!=", self.expr(a)))
                elif op in ("cmp/pl", "cmp/pz", "cmp/gt", "cmp/ge", "cmp/hi", "cmp/hs"):
                    rel = {"cmp/pl": ">", "cmp/pz": ">=", "cmp/gt": ">", "cmp/ge": ">=", "cmp/hi": ">", "cmp/hs": ">="}[op]
                    if kind == "bt":
                        rel = {">": "<=", ">=": "<"}[rel]
                    y = self.expr(a)
                    if op in ("cmp/hi", "cmp/hs"):
                        x, y = "(unsigned)" + x, "(unsigned)" + y
                    conds.append("%s %s %s" % (x, rel, y))
                else:
                    raise Fail("op " + op)
            lines = self.actions(acts, T)
            self.arms.append((conds, lines))
        self.field(self.stoff)
        self.field(self.boff)

    def actions(self, acts, T):
        lines = []
        stkarg = {}
        last = {}
        for k, x in enumerate(acts):
            if x[0] == "lst":
                last[x[1][0]] = k
            elif x[1] == "call":
                j = 0
                while ADD(x[2][2], 4 * j) in last:
                    stkarg[last.pop(ADD(x[2][2], 4 * j))] = (k, j)
                    j += 1
        sv = {}
        for k, x in enumerate(acts):
            if x[0] == "lst":
                adr, v = x[1]
                if k in stkarg:
                    c, j = stkarg[k]
                    sv.setdefault(c, {})[j] = v
                elif os.environ.get("FSM_LOCALS"):
                    nm2 = "t%d" % len(self.locals)
                    self.locals[adr] = nm2
                    lines.append("int %s = %s;" % (nm2, self.expr(v)))
                else:
                    self.localval[adr] = v
                continue
            if x[1] == "call":
                c = self.call(x[2], [sv[k][j] for j in sorted(sv[k])] if k in sv else None, T)
                lines.append(c if c.endswith(";") else c + ";")
            elif x[1] == "st":
                adr, v = x[2]
                need(isinstance(adr, tuple) and adr[0] == "add" and adr[1] == "this", "store adr")
                lines.append("%s = %s;" % (self.field(adr[2]), self.expr(v)))
        return lines

    def fielddecls(self):
        out = []
        pos = 0
        items = [(o, "    %s m_%d;" % (ty, o), 4) for o, ty in self.fields.items()]
        items += [(o, "    int m_%d[%d];" % (o, n), 4 * n) for o, n in getattr(self, "arrays", {}).items()]
        for off, decl, size in sorted(items):
            need(off >= pos, "overlap")
            if off > pos:
                out.append("    char m_p%d[%d];" % (pos, off - pos))
            out.append(decl)
            pos = off + size
        return out

    def islocal(self, adr, T):
        if adr == "sp" or adr == T:
            return True
        if isinstance(adr, tuple):
            if adr[0] == "add" and (adr[1] == "sp" or adr[1] == T):
                return True
            if adr[0] == "addr" and isinstance(adr[1], int) and self.islocal(adr[2], T):
                return True
        return False

    def emit(self):
        a = self.a
        out = []
        for v, n in sorted(self.syms.items()):
            out.append('extern const char %s[] __asm__("%s");' % (n, symname(v)))
        out.append('extern const CHBTraceInfo ti_%s __asm__("%s");' % (a, symname(self.ti)))
        out.append('extern const char *const names_%s[] __asm__("%s");' % (a, symname(self.names)))
        for v in [self.file1, self.file2, self.notp] + [tgt(x) for x in self.info0 + self.fmtargs]:
            out.append('extern const char c%s_%s[] __asm__("%s");' % (v, a, symname(v)))
        for n, (t, k, r, ptys) in sorted(self.funcs.items()):
            out.append('%s %s(%s) __asm__("FUN_%s");' % ("int" if r else "void", n, ", ".join(ptys), t))
        out.append("class F%s {\npublic:" % a)
        out += self.fielddecls()
        pd = ", ".join(("int *a%d" if "a%d" % (k + 1) in self.pptr else "int a%d") % (k + 1) for k in range(self.params))
        out.append('    void trigger(%s) __asm__("FUN_%s");\n};' % (pd, a))
        c = lambda v: "c%s_%s" % (v, a)
        L = ["void F%s::trigger(%s)\n{" % (a, pd),
             "    CHBTrace trace(&ti_%s);" % a,
             "    trace.info(%s);" % ", ".join(c(tgt(x)) for x in self.info0),
             "    if (m_%d == %d) {" % (self.stoff, self.stk),
             "        hbAssertFailed(%d, %s);" % (self.l1, c(self.file1)),
             "    } else if (m_%d) {" % self.boff,
             "        CHBFormatString msg(%s);" % ", ".join(c(tgt(x)) for x in self.fmtargs),
             "        hbErrorMsg(%d, %s, msg.c_str());" % (self.l2, c(self.file2)),
             "    } else {",
             "        bool done = false;",
             "        do {",
             "            m_%d = 1;" % self.boff,
             "            bool processed = true;"]
        for k, (conds, lines) in enumerate(self.arms):
            L.append("            %sif (%s) {" % ("} else " if k else "", " && ".join(conds)))
            L += ["                " + l for l in lines]
        L += ["            } else {", "                processed = false;", "            }"] if self.arms else ["            processed = false;"]
        L += [
              "            if (trace.isEnabled(8) && !processed)",
              "                trace.info(%s, names_%s[m_%d]);" % (c(self.notp), a, self.stoff),
              "            m_%d = 0;" % self.boff, "            done = true;", "        } while (!done);", "    }", "}", ""]
        txt = "\n".join(out + L) + "\n"
        for k in range(1, 10):
            txt = txt.replace("@a%d@" % k, "(int)a%d" % k if "a%d" % k in self.pptr else "a%d" % k)
        return txt


class GenEnter(Gen):
    method = "enter"
    """enter(state): trace the state name, per-state entry actions in a switch (TOP reports an error), then
    m_state = state when the initial substate is TOP, else enter the initial substate."""

    def build(self):
        ev = self.ev
        calls = [k for k, e in enumerate(ev) if e[1] == "call"]
        need(len(calls) >= 2, "calls")
        c0, c1 = ev[calls[0]][2], ev[calls[1]][2]
        need(tgt(c0[0]) == TRACE_CTOR, "ctor")
        T = c0[1][0]
        self.ti = tgt(c0[1][1])
        need(tgt(c1[0]) == INFO and c1[1][0] == T, "info")
        nm = c1[1][2]
        need(isinstance(nm, tuple) and nm[0] == "idx" and nm[2] == ("shl2", "a1") and tgt(nm[1]), "names")
        self.fmt, self.names = tgt(c1[1][1]), tgt(nm[1])
        need(c1[1][3] is None, "info args")
        tail = None
        for k in range(len(ev) - 1, calls[1], -1):
            e = ev[k]
            if e[1] == "cmp" and e[2][0] == "cmp/eq" and isinstance(e[2][1], int):
                x = e[2][2]
                if isinstance(x, tuple) and x[0] == "ld" and isinstance(x[1], tuple) and x[1][0] == "addr" \
                        and x[1][1] == ("shl2", "a1") and x[1][2] == "this":
                    tail = k
                    break
        need(tail, "tail")
        self.top, self.init = ev[tail][2][1], ev[tail][2][2][2]
        rest = [e for e in ev[tail + 1:] if e[1] in ("st", "call")]
        need(len(rest) >= 3 and rest[0][1] == "st" and rest[0][2][1] == "a1", "state store")
        sa = rest[0][2][0]
        need(isinstance(sa, tuple) and sa[0] == "add" and sa[1] == "this", "state adr")
        self.stoff = sa[2]
        need(rest[1][1] == "call" and tgt(rest[1][2][0]) == self.a and rest[1][2][1][0] == "this", "recurse")
        need(tgt(rest[2][2][0]) == TRACE_DTOR, "dtor")
        D = max(e[0] for e in ev[:tail] if e[1] == "label")
        blocks = self.cases(ev, calls[1] + 1, tail, D, T)
        self.blocks = []
        self.err = None
        for vals, acts in blocks:
            if len(acts) == 1 and acts[0][1] == "call" and tgt(acts[0][2][0]) == ERRMSG:
                a = acts[0][2][1]
                need(vals == [self.top] and isinstance(a[0], int), "err case")
                self.err = (a[0], tgt(a[1]), tgt(a[2]))
                self.blocks.append((vals, None))
            else:
                self.blocks.append((vals, self.actions(acts, T)))
        need(self.err, "no err")
        self.arrays = {self.init: self.top + 1}
        self.field(self.stoff)

    def cases(self, ev, lo, hi, D, T):
        cases = {}
        for k in range(lo, hi):
            e = ev[k]
            if e[1] == "switch":
                idx, tg = e[2]
                need(idx == "a1" or isinstance(idx, tuple) and idx[0] == "add" and idx[1] == "a1", "switch idx")
                bias = 0 if idx == "a1" else -idx[2]
                for n, x in enumerate(tg):
                    cases.setdefault(x, []).append(n + bias)
            elif e[1] == "br" and e[2][0] != "bra" and e[2][2] and (
                    e[2][2][0] == "cmp/eq" and e[2][2][2] == "a1" and isinstance(e[2][2][1], int)
                    or e[2][2][0] == "tst" and e[2][2][1] == e[2][2][2] == "a1"):
                b = e
                c = e[2][2]
                kind, x = b[2][:2]
                val = 0 if c[0] == "tst" else c[1]
                if kind == "bt":
                    cases.setdefault(x, []).append(val)
                else:
                    nxt = next(y[0] for y in ev[k + 1:] if y[0] > b[0])
                    cases.setdefault(nxt, []).append(val)
        starts = sorted(cases)
        blocks = []
        for n, s in enumerate(starts):
            if s >= D:
                continue
            k0 = next((k for k, e in enumerate(ev) if e[0] >= s and e[1] != "label"), None)
            need(k0 is not None, "case label")
            acts = []
            for k, e in enumerate(ev[k0:], k0):
                if e[0] >= D and e[1] != "st":
                    break
                if e[1] == "label" and e[0] > s:
                    nxt = next((y for y in ev[k:] if y[1] != "label"), None)
                    need(e[0] == D or not acts or e[0] not in cases or nxt is None or nxt[0] >= D, "fallthrough")
                    break
                if e[1] == "br" and e[2][0] == "bra":
                    break
                if e[1] in ("call", "st"):
                    if e[1] == "st" and self.islocal(e[2][0], T):
                        acts.append(("lst", e[2]))
                    else:
                        acts.append(e)
                elif e[1] in ("cmp", "br", "switch"):
                    raise Fail("block branch")
            if not acts:
                continue
            blocks.append((sorted(set(cases[s])), acts))
        return blocks

    def emit(self):
        a = self.a
        out = []
        for v, n in sorted(self.syms.items()):
            out.append('extern const char %s[] __asm__("%s");' % (n, symname(v)))
        out.append('extern const CHBTraceInfo ti_%s __asm__("%s");' % (a, symname(self.ti)))
        out.append('extern const char *const names_%s[] __asm__("%s");' % (a, symname(self.names)))
        for v in (self.fmt, self.err[1], self.err[2]):
            out.append('extern const char c%s_%s[] __asm__("%s");' % (v, a, symname(v)))
        for n, (t, k, r, ptys) in sorted(self.funcs.items()):
            out.append('%s %s(%s) __asm__("FUN_%s");' % ("int" if r else "void", n, ", ".join(ptys), t))
        out.append("class F%s {\npublic:" % a)
        out += self.fielddecls()
        out.append('    void %s(int a1) __asm__("FUN_%s");\n};' % (self.method, a))
        if self.method != "enter":
            return out
        c = lambda v: "c%s_%s" % (v, a)
        L = ["void F%s::enter(int a1)\n{" % a,
             "    CHBTrace trace(&ti_%s);" % a,
             "    trace.info(%s, names_%s[a1]);" % (c(self.fmt), a)]
        if len(self.blocks) == 1 and self.blocks[0][1] is None:
            L += ["    if (a1 == %d)" % self.top,
                  "        hbErrorMsg(%d, %s, %s);" % (self.err[0], c(self.err[1]), c(self.err[2]))]
        else:
            L.append("    switch (a1) {")
            for vals, lines in self.blocks:
                L += ["    case %d:" % v for v in vals]
                if lines is None:
                    L.append("        hbErrorMsg(%d, %s, %s);" % (self.err[0], c(self.err[1]), c(self.err[2])))
                else:
                    L += ["        " + l for l in lines]
                L.append("        break;")
            L.append("    }")
        L += ["    if (m_%d[a1] == %d)" % (self.init, self.top),
              "        m_%d = a1;" % self.stoff,
              "    else",
              "        enter(m_%d[a1]);" % self.init, "}", ""]
        txt = "\n".join(out + L) + "\n"
        for k in range(1, 10):
            txt = txt.replace("@a%d@" % k, "a%d" % k)
        return txt


class GenReset(GenEnter):
    method = "resetInitial"
    variants = ((True, True), (True, False), (False, True), (False, False))
    """resetInitial(state): recurse into the initial substate unless it is TOP, trace the state name, then a switch
    that restores m_initial[state] per state (TOP reports an error)."""

    def build(self):
        ev = self.ev
        calls = [k for k, e in enumerate(ev) if e[1] == "call"]
        need(len(calls) >= 3, "calls")
        c0 = ev[calls[0]][2]
        need(tgt(c0[0]) == TRACE_CTOR, "ctor")
        T = c0[1][0]
        self.ti = tgt(c0[1][1])
        k0 = next(k for k in range(calls[0], len(ev)) if ev[k][1] == "cmp")
        e = ev[k0]
        x = e[2][2]
        need(e[2][0] == "cmp/eq" and isinstance(e[2][1], int) and isinstance(x, tuple) and x[0] == "ld"
             and isinstance(x[1], tuple) and x[1][0] == "addr" and x[1][1] == ("shl2", "a1") and x[1][2] == "this", "init cmp")
        self.top, self.init = e[2][1], x[2]
        c1 = ev[calls[1]][2]
        need(tgt(c1[0]) == self.a and c1[1][1] == x, "recurse")
        c2 = ev[calls[2]][2]
        need(tgt(c2[0]) == INFO and c2[1][0] == T, "info")
        nm = c2[1][2]
        need(isinstance(nm, tuple) and nm[0] == "idx" and nm[2] == ("shl2", "a1") and tgt(nm[1]) and c2[1][3] is None, "names")
        self.fmt, self.names = tgt(c2[1][1]), tgt(nm[1])
        kd = max(k for k in calls if tgt(ev[k][2][0]) == TRACE_DTOR)
        D = max(e[0] for e in ev[:kd] if e[1] == "label")
        elem = ("add", x[1], self.init)
        self.blocks = []
        self.err = None
        for vals, acts in self.cases(ev, calls[2] + 1, kd, D, T):
            if len(acts) == 1 and acts[0][1] == "call" and tgt(acts[0][2][0]) == ERRMSG:
                a = acts[0][2][1]
                need(vals == [self.top] and isinstance(a[0], int), "err case")
                self.err = (a[0], tgt(a[1]), tgt(a[2]))
                self.blocks.append((vals, None))
                continue
            lines = []
            rest = []
            for y in acts:
                if y[0] != "lst" and y[1] == "st" and (y[2][0] == elem or len(vals) == 1 and y[2][0] == ADD("this", self.init + 4 * vals[0])):
                    need(isinstance(y[2][1], int), "init value")
                    lines += self.actions(rest, T)
                    rest = []
                    lines.append(("@IDX@", vals, "m_%d[%s] = %d;" % (self.init, "%s", y[2][1])))
                else:
                    rest.append(y)
            lines += self.actions(rest, T)
            self.blocks.append((vals, lines))
        need(self.err, "no err")
        self.arrays = {self.init: self.top + 1}

    def emit(self):
        a = self.a
        head = "\n".join(GenEnter.emit(self)) + "\n"
        c = lambda v: "c%s_%s" % (v, a)
        L = ["void F%s::resetInitial(int a1)\n{" % a,
             "    CHBTrace trace(&ti_%s);" % a,
             "    if (m_%d[a1] != %d)" % (self.init, self.top),
             "        resetInitial(m_%d[a1]);" % self.init,
             "    trace.info(%s, names_%s[a1]);" % (c(self.fmt), a),
             "    switch (a1) {"]
        for vals, lines in self.blocks:
            L += ["    case %d:" % v for v in vals]
            if lines is None:
                L.append("        hbErrorMsg(%d, %s, %s);" % (self.err[0], c(self.err[1]), c(self.err[2])))
            else:
                for l in lines:
                    if isinstance(l, tuple):
                        l = l[2] % ("a1" if self.var[0] or len(l[1]) > 1 else str(l[1][0]))
                    L.append("        " + l)
            L.append("        break;")
        L.append("    }")
        if self.var[1]:
            L.append('    __asm__ volatile ("" : : "r"(a1));')
        L += ["}", ""]
        return head + "\n".join(L) + "\n"


def main():
    import contextlib
    import io
    import clscheck
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    out = sys.argv[1]
    addrs = [x.replace("FUN_", "") for x in sys.argv[2:]]
    if len(addrs) == 1 and os.path.exists(addrs[0]):
        addrs = [x.replace("FUN_", "") for x in open(addrs[0]).read().split()]
    kind = {"enter": GenEnter, "reset": GenReset}.get(os.environ.get("FSM_KIND"), Gen)
    gens, why = {}, {}
    for a in addrs:
        try:
            g = kind(a)
            g.build()
            gens[a] = g
        except Fail as ex:
            why[a] = str(ex)
        except Exception as ex:
            why[a] = "exc " + repr(ex)
    for a, w in sorted(why.items()):
        print("unbuilt", a, w)
    good, left = {}, dict(gens)
    for var in kind.variants:
        items = []
        for a, g in sorted(left.items()):
            g.var = var
            try:
                items.append((a, g.emit()))
            except Fail as ex:
                pass
        open(out, "w").write(HEAD + "".join(b for _, b in items))
        if os.environ.get("KEEPBAD") or not items:
            return
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            ok = clscheck.check(out, None, True)
        bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", buf.getvalue()))
        if not ok and not bad:
            print(buf.getvalue()[:3000])
            sys.exit("compile failed")
        for a, b in items:
            if a not in bad:
                good[a] = b
                del left[a]
        open(os.path.join(os.environ.get("BAD_DIR", "out"), os.path.basename(out)[:-3] + "_bad.cc"), "w").write(
            HEAD + "".join(b for a, b in items if a in bad))
    open(out, "w").write(HEAD + "".join(good[a] for a in sorted(good)))
    print("built", len(gens), "kept", len(good), "dropped", sorted(left))


if __name__ == "__main__":
    main()
