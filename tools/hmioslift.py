#!/usr/bin/env python3
"""Lift small -Os functions of the MMI3GApplication asm tree with tools/oslift.py's symbolic lifter and keep those that
compile to the original bytes (relocations resolved) under one of the HMI flag sets: hmioslift.py <asm> <outdir>
[--range lo-hi] [--max-ins N] [--variants N]. Run in nix develop. Matches are added to <outdir>/<set>.c, one
`split` source per flag set."""
import argparse
import concurrent.futures as cf
import copy
import itertools
import multiprocessing as mp
import glob
import os
import re
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import o0lift
import oslift
import liftstraight as ls

oslift.DATA = (0x093caf60, 0x0a000000)
BASE = '-Os -fno-strict-aliasing'
SETS = {
    'nosib': '-gcc=3.4 %s -fdelayed-branch -fno-optimize-sibling-calls' % BASE,
    'sib': '-gcc=3.4 %s -fdelayed-branch' % BASE,
    'nosib_nofp': '-gcc=3.4 %s -fdelayed-branch -fno-optimize-sibling-calls -fomit-frame-pointer' % BASE,
    'nofp': '-gcc=3.4 %s -fdelayed-branch -fomit-frame-pointer' % BASE,
    'nd': '-gcc=3.4 %s -fno-delayed-branch' % BASE,
    'nd_nosib': '-gcc=3.4 %s -fno-delayed-branch -fno-optimize-sibling-calls' % BASE,
    'nosib_cse': '-gcc=3.4 %s -fdelayed-branch -fno-optimize-sibling-calls -fno-rerun-cse-after-loop' % BASE,
    'g33': '-gcc=3.3 %s -fdelayed-branch' % BASE,
    'g33_nosib': '-gcc=3.3 %s -fdelayed-branch -fno-optimize-sibling-calls' % BASE,
    'g33_nd': '-gcc=3.3 %s -fno-delayed-branch' % BASE,
}
DELAYED = ('rts', 'jsr', 'jmp', 'bra', 'bt.s', 'bf.s')
FILES = {}
MAXV = 48
MAXCALLS = 8


def parse(a):
    if a not in FILES:
        raise FileNotFoundError(a)
    return _parse(FILES[a])


def _parse(path):
    t = open(path).read()
    ins = []
    for m in re.finditer(r'\.short 0x([0-9a-f]+)\t! ([0-9a-f]{8}) (.*)', t):
        txt = m.group(3).strip()
        val = None
        mm = re.search(r' ! ([0-9a-f]+)$', txt)
        if mm:
            val = int(mm.group(1), 16)
            txt = txt[:mm.start()]
        p = txt.split(None, 1)
        ins.append((int(m.group(2), 16), p[0], p[1].split(',') if len(p) > 1 else [], val))
    pool = {}
    for m in re.finditer(r'\.u?a?long (\S+)\t! ([0-9a-f]{8})', t):
        v = m.group(1)
        if re.fullmatch(r'0x[0-9a-f]+', v) and oslift.DATA[0] <= int(v, 16) < oslift.DATA[1]:
            v = 'd_%08x' % int(v, 16)
        pool[int(m.group(2), 16)] = v
    return ins, pool


o0lift.parse = parse


FARGS = ('fr5', 'fr4', 'fr7', 'fr6', 'fr9', 'fr8', 'fr11', 'fr10')
FOPS = {'fadd': '+', 'fsub': '-', 'fmul': '*', 'fdiv': '/'}


class HLift(oslift.Lift):
    vreg = True

    def ptrok(self, i, used):
        a = 'a%d' % i
        for m in re.finditer(r'\b%s\b' % a, used):
            post = used[m.end():].lstrip()
            pre = used[:m.start()].rstrip()
            if re.match(r'(<|>)(?![<>])', post) or re.search(r'(?<![<>-])(<|>)=?$', pre) or pre.endswith('(unsigned)'):
                return False
        return oslift.Lift.ptrok(self, i, used)

    def __init__(self, a, arity, rettype):
        oslift.Lift.__init__(self, a, arity, rettype)
        if rettype == 'float':
            self.retreg = 'fr0'
        self.fread = set()
        for i, r in enumerate(FARGS):
            self.regs[r] = oslift.X('fa%d' % i)

    def rd(self, r):
        if r in FARGS and r not in self.written:
            self.fread.add(FARGS.index(r))
        return oslift.Lift.rd(self, r)

    def faddr(self, op):
        m = re.match(r'@(r\d+)\+$', op)
        if m:
            b = self.rd(m.group(1))
            self.wr(m.group(1), self.add(b, 4))
            return b
        return self.addr(op)

    def step(self, mn, ops, v, ad):
        m = re.match(r'@(?:\((\d+),)?\(?r15\)?$', ops[0]) if mn in ('mov.w', 'mov.b', 'mov.l') and len(ops) == 2 else None
        if m and not self.frame and not self.r14set:
            d = int(m.group(1) or 0) - 4 * self.nsaved
            if d < 0 or d % 4:
                raise oslift.Skip('stack')
            k = 4 + d // 4
            self.read.add(k)
            if mn != 'mov.l':
                self.stype = dict(getattr(self, 'stype', {}))
                self.stype[k] = {'w': 'short', 'b': 'char'}[mn[-1]]
            self.wr(ops[1], oslift.X('a%d' % k))
            return
        if mn in ('mov.w', 'mov.b', 'mov.l') and len(ops) == 2 and ops[0] == '@(r0,r14)' and \
                self.regs.get('r0') is not None and self.regs['r0'].kval is not None:
            d = self.regs['r0'].kval - self.frame - 4 * self.nsaved
            if d < 0 or d % 4:
                raise oslift.Skip('stack')
            k = 4 + d // 4
            self.read.add(k)
            self.stype = dict(getattr(self, 'stype', {}))
            self.stype[k] = {'w': 'short', 'b': 'char', 'l': 'int'}[mn[-1]]
            self.wr(ops[1], oslift.X('a%d' % k))
            return
        if mn == 'lds.l' and ops == ['@r1+', 'fpscr'] or mn == 'lds.l' and ops[1] == 'fpscr':
            r = ops[0][1:-1]
            self.wr(r, self.add(self.rd(r), 4))
            return
        if mn == 'mova':
            mv = oslift.X('mova')
            mv.mova = int(ops[0], 16)
            self.wr('r0', mv)
            return
        if mn in ('fmov', 'fmov.s') and re.match(r'@r\d+\+?$', ops[0]) and \
                getattr(self.regs.get(ops[0].strip('@+')), 'mova', None) is not None:
            r = ops[0].strip('@+')
            a = self.regs[r].mova
            w = self.pool.get(a)
            if w is None or not re.fullmatch(r'0x[0-9a-f]+', w):
                raise oslift.Skip('fpool')
            f = struct.unpack('<f', struct.pack('<I', int(w, 16)))[0]
            if f != f or f in (float('inf'), float('-inf')):
                raise oslift.Skip('fpool')
            lit = '%.9g' % f
            if '.' not in lit and 'e' not in lit:
                lit += '.0'
            self.wr(ops[1], oslift.X('%sf' % lit))
            if ops[0].endswith('+'):
                nx = oslift.X('mova')
                nx.mova = a + 4
                self.wr(r, nx)
            return
        if mn in ('fmov', 'fmov.s'):
            s, d = ops
            if s.startswith('fr') and d.startswith('fr'):
                self.wr(d, self.rd(s))
            elif s.startswith('@'):
                if s.startswith('@-') or 'r15' in s or 'r14' in s:
                    raise oslift.Skip('stack')
                a = self.faddr(s)
                b, k = (a.base, a.k) if a.base is not None else (a, 0)
                self.wr(d, oslift.X('F(%s, %d, float)' % (b.s, k), mem=True))
            elif d.startswith('@') and s.startswith('fr'):
                if d.startswith('@-') or 'r15' in d or 'r14' in d:
                    raise oslift.Skip('stack')
                val = self.rd(s)
                a = self.addr(d)
                b, k = (a.base, a.k) if a.base is not None else (a, 0)
                for r, x in list(self.regs.items()):
                    if x.mem and x is not val:
                        self.flush()
                        break
                self.lines.append('F(%s, %d, float) = %s;' % (b.s, k, val.s))
            else:
                raise oslift.Skip('fmov')
            return
        if mn in ('fldi0', 'fldi1'):
            self.wr(ops[0], oslift.X('%s.0f' % mn[-1]))
            return
        if mn in FOPS:
            x, y = self.rd(ops[1]), self.rd(ops[0])
            self.wr(ops[1], oslift.X('(%s %s %s)' % (x.s, FOPS[mn], y.s), mem=x.mem or y.mem))
            return
        if mn in ('fneg', 'fabs'):
            x = self.rd(ops[0])
            self.wr(ops[0], oslift.X('-%s' % x.s if mn == 'fneg' else '__builtin_fabsf(%s)' % x.s, mem=x.mem))
            return
        if mn in ('fcmp/gt', 'fcmp/eq'):
            x, y = self.rd(ops[1]), self.rd(ops[0])
            self.T = '(%s %s %s)' % (x.s, '>' if mn == 'fcmp/gt' else '==', y.s)
            return
        if mn == 'lds' and ops[1] == 'fpul':
            self.wr('fpul', self.rd(ops[0]))
            return
        if mn == 'float':
            self.wr(ops[1], oslift.X('(float)%s' % self.rd('fpul').s, mem=self.rd('fpul').mem))
            return
        if mn == 'ftrc':
            x = self.rd(ops[0])
            self.wr('fpul', oslift.X('(int)%s' % x.s, mem=x.mem))
            return
        if mn == 'sts' and ops[0] == 'fpul':
            self.wr(ops[1], self.rd('fpul'))
            return
        if mn in ('muls.w', 'mulu.w'):
            ty = 'short' if mn == 'muls.w' else 'unsigned short'
            self.macl = oslift.X('((%s)%s * (%s)%s)' % (ty, self.rd(ops[1]).s, ty, self.rd(ops[0]).s), mem=True)
            return
        if mn == 'swap.b':
            x = self.rd(ops[0])
            sw = getattr(x, 'sw', None)
            if sw and sw[0] == 'w':
                e = oslift.X('({ unsigned __r; __asm__("swap.b %%0, %%0;" "swap.w %%0, %%0;" "swap.b %%0, %%0;" : "=r"(__r) '
                             ': "0"(%s)); __r; })' % sw[1].s, mem=True)
            else:
                e = oslift.X('({ unsigned short __r; __asm__("swap.b %%0, %%0;" : "=r"(__r) : "0"(%s)); __r; })' % x.s,
                             mem=True)
                e.sw = ('b', x)
            self.wr(ops[1], e)
            return
        if mn == 'swap.w':
            x = self.rd(ops[0])
            sw = getattr(x, 'sw', None)
            if not sw or sw[0] != 'b':
                raise oslift.Skip('swap.w')
            e = oslift.X('0', mem=True)
            e.sw = ('w', sw[1])
            self.wr(ops[1], e)
            return
        if mn.startswith('f') or any(o in ('fpul', 'fpscr') or o.startswith('dr') or o.startswith('xd') for o in ops):
            raise oslift.Skip('insn %s' % mn)
        return oslift.Lift.step(self, mn, ops, v, ad)

    def ftemps(self, body):
        m = re.search(r'\n    int (t\d+(?:, t\d+)*);\n', body)
        if not m:
            return body
        ts = m.group(1).split(', ')
        fl = set()
        while True:
            n = len(fl)
            for t in ts:
                for e in re.findall(r'\b%s = (.*);' % t, body):
                    if re.search(r'\bfa\d|float\)|\d\.0f|__builtin_fabsf', e) or any(re.search(r'\b%s\b' % f, e) for f in fl):
                        if not e.startswith('(int)'):
                            fl.add(t)
            if len(fl) == n:
                break
        if not fl:
            return body
        ints = [t for t in ts if t not in fl]
        decl = ('    int %s;\n' % ', '.join(ints) if ints else '') + '    float %s;\n' % ', '.join(t for t in ts if t in fl)
        return body[:m.start() + 1] + decl + body[m.end():]

    def r0read(self, ad):
        k = next(i for i, x in enumerate(self.ins) if x[0] == ad) + 2
        for _, mn, ops, _ in self.ins[k:]:
            ops = o0lift.fix_ops(ops)
            if mn in ('jsr', 'jmp', 'rts') or mn in oslift.BR:
                return mn in ('jsr', 'jmp') and ops[0] == '@r0'
            src = ops[:-1] if mn in ('mov', 'mov.l', 'mov.w', 'mov.b', 'movt', 'sts', 'mova') else ops
            if any(re.search(r'\br0\b', o) for o in src):
                return True
            if ops and ops[-1] == 'r0':
                return False
        return False

    def call(self, fn, tail, ad):
        k = self.callidx[ad]
        reg = next(ops[0][1:] for a_, mn, ops, _ in self.ins if a_ == ad)
        if tail or not self.vreg or reg == 'r0' or (reg not in ('r1', 'r2', 'r3') and self.r0read(ad)):
            return oslift.Lift.call(self, fn, tail, ad)
        if fn.s.startswith('FUN_') or fn.s.startswith('&'):
            name = fn.s.lstrip('&') + '_v'
            self.vdecl = getattr(self, 'vdecl', set()) | {name[:-2]}
        else:
            name = '((void (*)())%s)' % fn.s
        if k >= len(self.arity):
            raise oslift.Skip('arity')
        n = self.arity[k]
        if n == 'n':
            n = max([int(r[1]) - 3 for r in self.argw] or [0])
        self.argw = set()
        self.ncall += 1
        if self.outargs:
            if sorted(self.outargs) != list(range(0, 4 * len(self.outargs), 4)):
                raise oslift.Skip('outargs')
            n = 4
        args = [self.rd('r%d' % (4 + i)).s for i in range(n)]
        if self.outargs:
            args += [self.outargs[d] for d in sorted(self.outargs)]
            self.outargs = None
        self.flush()
        self.lines.append('%s(%s);' % (name, ', '.join(args)))
        for r in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7'):
            self.regs.pop(r, None)
            self.written.add(r)

    def text(self, name, nparam, label=None):
        c = self.__dict__.setdefault('_tc', {})
        if 'body' not in c:
            c['body'] = self.ftemps(oslift.Lift.text(self, 'NAME__', 0)[1])
            c['vused'] = self.vused
        self.vused = c['vused']
        ptr = getattr(self, 'ptrp', False)
        st = getattr(self, 'stype', {})
        ps = ', '.join(('%s a%%d' % st[i] if i in st else 'void *a%d' if ptr and self.ptrok(i, c['body']) else 'int a%d') % i
                       for i in range(nparam))
        nf = max(self.fread) + 1 if self.fread else 0
        ps = ', '.join([x for x in (ps, ', '.join('float fa%d' % i for i in range(nf))) if x])
        t = c['body'].replace('NAME__(void)', 'NAME__(%s)' % (ps or 'void'))
        t = t.replace('NAME__', name)
        head = t.split('\n', 1)[0]
        return head + (' __asm__("%s");' % label if label else ';'), t

    def decls(self):
        self.text('f', 0)
        out = ['void %s_v() __asm__("%s");' % (f, f) for f in sorted(self.vused)]
        for d in sorted(self.decl):
            if d.startswith('fn:'):
                out.append('int %s();' % d[3:])
            elif d.startswith('ext:'):
                out.append('extern char %s[];' % d[4:])
        body = self.text('f', 0)[1]
        for f in sorted(set(re.findall(r'\b(FUN_[0-9a-f]{8})\b(?![(_"])', body))):
            out.append('int %s();' % f)
        out += ['void %s_v() __asm__("%s");' % (f, f) for f in sorted(getattr(self, 'vdecl', ()))]
        return sorted(set(out))


def variants(a, maxv):
    ins, pool = parse(a)
    calls = []
    regs = {}
    for _, mn, ops, v in ins:
        ops = o0lift.fix_ops(ops)
        if mn == 'mov.l' and ops[0].startswith('0x'):
            regs[ops[1]] = pool.get(int(ops[0], 16), '')
        if mn in ('jsr', 'jmp'):
            fn = regs.get(ops[0][1:], '')
            calls.append(oslift.nparams(fn[4:]) if fn.startswith('FUN_') else None)
    if len(calls) > MAXCALLS:
        return
    wide = 3 if len(calls) <= 2 else 2 if len(calls) <= 4 else 1
    order = [(sorted(range(5), key=lambda k: (abs(k - h), k)) if h is not None else ['n', 0, 1, 2, 3, 4])[:wide]
             for h in calls]
    order2 = [(sorted(range(5), key=lambda k: (abs(k - h), k)) if h is not None else ['n', 0, 1, 2, 3, 4])
              for h in calls]
    seen = set()
    nout = 0
    tries = 0
    at_ = dict((x[0], k) for k, x in enumerate(ins))
    br = [(k, at_.get(int(o0lift.fix_ops(ops)[0], 16))) for k, (_, mn, ops, _) in enumerate(ins)
          if mn in oslift.BR and re.fullmatch(r'0x[0-9a-f]+', o0lift.fix_ops(ops)[0])]
    dws = [False, True] if any(t is not None and t <= k for k, t in br) else [False]
    lzs = [False, True] if any(ins[k][1] != 'bra' for k, _ in br) else [False]
    big = [False, True] if any(mn == 'add' and o0lift.fix_ops(ops)[0].startswith('#') and
                               abs(int(o0lift.fix_ops(ops)[0][1:])) > 60 for _, mn, ops, _ in ins) else [False]
    vrs = (True, False) if calls else (True,)
    rts = ('int', 'void', 'float') if any('fr0' in o0lift.fix_ops(ops)[-1:] for _, mn, ops, _ in ins) else ('int', 'void')
    for ords in (order, order2):
        for ar in itertools.product(*ords):
            for vr, rt, org, lazy, dw, at in itertools.product(vrs, rts, (False, True), lzs, dws, big):
                tries += 1
                if tries > 400:
                    return
                try:
                    L = HLift(a, ar, rt)
                    L.vreg = vr
                    L.origin = org
                    L.lazy, L.dowhile, L.loadorder, L.addrtemp = lazy, dw, lazy, at
                    n = L.run()
                except (oslift.Skip, KeyError, ValueError, IndexError, StopIteration) as e:
                    oslift.WHY[a] = '%s: %s' % (type(e).__name__, e)
                    if not isinstance(e, oslift.Skip) or not re.match(r'arity|undef r[0-7]$|no r0|outargs', str(e)):
                        return
                    continue
                for pp, vc, ho in itertools.product((True, False), (False, True), (False, True)):
                    if not calls and vc:
                        continue
                    L2 = copy.copy(L)
                    L2.vcall, L2.hoist, L2.ptrp = vc, ho, pp
                    t = L2.text('f', 4)
                    if t in seen:
                        continue
                    seen.add(t)
                    for np_ in range(n, max(n, 4) + 1):
                        yield L2, np_
                        nout += 1
                        if nout >= maxv:
                            return


def nodelay(ins):
    slots = [ins[k + 1][1] for k in range(len(ins) - 1) if ins[k][1] in DELAYED]
    return bool(slots) and all(s == 'nop' for s in slots)


def sets_for(ins):
    leaf = not any(mn in ('jsr', 'jmp') for _, mn, _, _ in ins)
    if nodelay(ins):
        return ['nd', 'g33_nd'] if leaf else ['nd_nosib', 'nd', 'g33_nd']
    if leaf:
        return ['nosib', 'nosib_nofp', 'nosib_cse', 'g33']
    return ['nosib', 'sib', 'nosib_nofp', 'nofp', 'nosib_cse', 'g33', 'g33_nosib']


def compile_chunk(items, flags, tmp, tag):
    """items: (label, decls, text) -> {label: bytes}; drops items GCC rejects."""
    fl = flags.split()
    g = os.environ['GCC_3_4_4' if fl[0] == '-gcc=3.4' else 'GCC_3_3_5'] + '/gcc'
    fl = fl[1:]
    src = os.path.join(tmp, tag + '.c')
    while True:
        lines = ['#define F(p, o, t) (*(t *)((char *)(p) + (o)))']
        owner = []
        for k, (lab, decl, text) in enumerate(items):
            body = ' '.join(decl) + ' ' + ' '.join(text.split('\n'))
            lines.append(body)
            owner.append(k)
        open(src, 'w').write('\n'.join(lines) + '\n')
        s, o = src[:-2] + '.s', src[:-2] + '.o'
        r = subprocess.run([g + '/xgcc', '-B' + g + '/', '-m4', '-ml', '-fno-leading-underscore', '-w'] + fl +
                           ['-ffunction-sections', '-S', '-o', s, src], capture_output=True, text=True)
        if not r.returncode:
            break
        bad = {int(x) - 2 for x in re.findall(r'\.c:(\d+): (?!warning)', r.stderr)}
        bad = {owner[b] for b in bad if 0 <= b < len(owner)}
        if not bad:
            sys.stderr.write(r.stderr[:2000])
            return {}
        items = [it for k, it in enumerate(items) if k not in bad]
        if not items:
            return {}
    subprocess.run([os.environ['BINUTILS_2_16_1'] + '/gas/as-new', '-little', '--isa=sh4', '-o', o, s], check=True)
    subprocess.run(['sh4-unknown-linux-gnu-objcopy', '--redefine-sym', '__fpscr_values=d_09a61230', o], check=True)
    return ls.sections(o, OBJDUMP)


def fixdecl(d):
    return d


def render(v, name, label):
    decl, p, t = v
    return decl, p.replace('NAME__', name).replace('LABEL__', label), t.replace('NAME__', name)


def lift_one(ad):
    try:
        out = []
        for L, n in variants(ad, MAXV):
            p, t = L.text('NAME__', n, 'LABEL__')
            out.append((L.decls(), p, t))
        ins, _ = parse(ad)
        return ad, out, sets_for(ins), oslift.WHY.get(ad)
    except Exception as e:
        return ad, [], [], 'exc %s' % e


def main():
    global OBJDUMP
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('asm')
    ap.add_argument('outdir')
    ap.add_argument('--range', default='0-ffffffff')
    ap.add_argument('--max-ins', type=int, default=150)
    ap.add_argument('--variants', type=int, default=48)
    ap.add_argument('--max-calls', type=int, default=8)
    ap.add_argument('--objdump', default='sh4-unknown-linux-gnu-objdump')
    ap.add_argument('--chunk', type=int, default=3000)
    ap.add_argument('--jobs', type=int, default=12)
    ap.add_argument('--only')
    ap.add_argument('--misses')
    ap.add_argument('--diff')
    a = ap.parse_args()
    OBJDUMP = a.objdump
    lo, hi = (int(x, 16) for x in a.range.split('-'))
    only = set(open(a.only).read().split()) if a.only else None
    for f in glob.glob(os.path.join(a.asm, '*', 'FUN_*.S')):
        FILES[os.path.basename(f)[4:12]] = f
    want = {}
    for f in sorted(f for ad, f in FILES.items() if lo <= int(ad, 16) < hi and (only is None or 'FUN_' + ad in only)):
        for name, base, ins, data, pool in ls.functions(f):
            ad = name[4:]
            if ad in FILES and len(ins) <= a.max_ins:
                want[ad] = data
    global MAXV, MAXCALLS
    MAXV = a.variants
    MAXCALLS = a.max_calls
    cands = {}
    sets = {}
    with mp.get_context('fork').Pool(a.jobs) as pool:
        for ad, vs, st, why in pool.imap_unordered(lift_one, sorted(want), chunksize=8):
            if why:
                oslift.WHY[ad] = why
            if vs:
                cands[ad] = vs
                sets[ad] = st
    print('%d in range, %d with a lift' % (len(want), len(cands)), file=sys.stderr)
    found = {}
    with tempfile.TemporaryDirectory(dir='out') as tmp, cf.ThreadPoolExecutor(a.jobs) as pool:
        nv = max([len(v) for v in cands.values()] or [0])
        for v in range(nv):
            jobs = []
            for st in SETS:
                todo = [ad for ad in cands if ad not in found and st in sets[ad] and len(cands[ad]) > v]
                step = max(50, min(a.chunk, -(-len(todo) // a.jobs)))
                for k in range(0, len(todo), step):
                    items = []
                    meta = {}
                    for ad in todo[k:k + step]:
                        lab = 'FUN_%s__%d' % (ad, v)
                        decl, p, t = render(cands[ad][v], 'f_%s_%d' % (ad, v), lab)
                        items.append((lab, decl, p + '\n' + t))
                        meta[lab] = ad
                    jobs.append((st, meta, pool.submit(compile_chunk, items, SETS[st], tmp, '%s_%d_%d' % (st, v, k))))
            for st, meta, fut in jobs:
                got = fut.result()
                for lab, ad in meta.items():
                    if ad not in found and ls.same(got.get(lab), want[ad]):
                        found[ad] = (st, cands[ad][v])
            print('v%d: %d found' % (v, len(found)), file=sys.stderr)
    byset = {}
    for ad, (st, v) in sorted(found.items()):
        decl, p, t = render(v, 'f_' + ad, 'FUN_' + ad)
        byset.setdefault(st, []).append((decl, p, t))
    os.makedirs(a.outdir, exist_ok=True)
    for st, fs in byset.items():
        path = os.path.join(a.outdir, st + '.c')
        old = open(path).read() if os.path.exists(path) else ''
        decls = set()
        body = []
        if old:
            head, _, rest = old.partition('\n\n')
            decls.update(head.split('\n')[2:])
            body.append(rest.rstrip('\n'))
        for decl, p, t in fs:
            decls.update(decl)
            body.append(p + '\n' + t.rstrip('\n'))
        txt = '/* asmtree-cflags: %s */\n#define F(p, o, t) (*(t *)((char *)(p) + (o)))\n' % SETS[st]
        txt += '\n'.join(sorted(decls)) + '\n\n' + '\n\n'.join(body) + '\n'
        open(path, 'w').write(txt)
        print('%s %d' % (path, len(fs)))
    if a.misses:
        with open(a.misses, 'w') as f:
            for ad in sorted(want):
                if ad not in found:
                    f.write('%s %s\n' % (ad, oslift.WHY.get(ad, 'differs' if ad in cands else 'no lift')))
    if a.diff:
        os.makedirs(a.diff, exist_ok=True)
        for ad in cands:
            if ad not in found:
                decl, p, t = render(cands[ad][0], 'f_' + ad, 'FUN_' + ad)
                open('%s/%s.c' % (a.diff, ad), 'w').write('/* cflags: %s */\n#define F(p, o, t) (*(t *)((char *)(p) + (o)))\n%s\n%s\n%s' % (SETS[sets[ad][0]], '\n'.join(decl), p, t))
    print('%d candidates, %d lifted, %d match' % (len(want), len(cands), len(found)), file=sys.stderr)


if __name__ == '__main__':
    main()
