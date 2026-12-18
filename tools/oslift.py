#!/usr/bin/env python3
"""Lift small GCC 3.4 -Os functions (forward branches only, at most three calls) of the SSSProcess asm tree to C by
symbolic execution of the registers: one goto-linked block per basic block, a variable per register that differs at a
join. Compiles every call arity and return type variant and writes each run of adjacent matches to one source:
oslift.py [--topic ADDR=NAME]... [--print] <dir> <addr>... Run in nix develop. A function is named after the
`Name:`/`Name(),` prefix of its trace strings, else <topic>_<index in layout/SSSProcess.bodies>; the topic is the
--topic name or the prefix of the layout/SSSProcess.cobjects source at or below it. Prints the cobjects lines;
unmatched functions go to stderr with the reason."""
import argparse
import bisect
import glob
import itertools
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import accessorgen
ASM = accessorgen.ASM
import funcheck
import o0lift

FLAGS = accessorgen.FLAGS
HEAD = accessorgen.HEAD
NOP = re.compile(r'^(mov\.l r(8|9|1[0-4]),@-r15|sts\.l pr,@-r15|mov r15,r14|mov r14,r15|lds\.l @r15\+,pr|'
                 r'mov\.l @r15\+,r(8|9|1[0-4])|nop)$')
TY = {'l': 'int', 'w': 'short', 'b': 'char'}
BR = ('bt', 'bf', 'bt.s', 'bf.s', 'bra')
DS = ('bt.s', 'bf.s', 'bra')


class Skip(Exception):
    pass


class X:
    def __init__(self, s, base=None, k=0, mem=False, kval=None):
        self.s, self.base, self.k, self.mem, self.kval = s, base, k, mem, kval


def K(v):
    return X(str(v), kval=v)


class Lift:
    def __init__(self, a, arity, rettype):
        self.a = a
        ins, self.pool = o0lift.parse(a)
        self.ins = [(ad, mn, o0lift.fix_ops(ops), v) for ad, mn, ops, v in ins]
        self.arity = list(arity)
        self.rettype = rettype
        self.regs = {'r%d' % (4 + i): X('a%d' % i) for i in range(4)}
        self.read = set()
        self.written = set()
        self.lines = []
        self.temps = 0
        self.decl = set()
        self.T = None
        self.ncall = 0
        self.edge = {}

    def rd(self, r):
        if r not in self.regs:
            raise Skip('undef ' + r)
        if r in ('r4', 'r5', 'r6', 'r7') and r not in self.written:
            self.read.add(int(r[1]) - 4)
        return self.regs[r]

    def wr(self, r, x):
        if r in ('r14', 'r15'):
            raise Skip('fp write')
        self.regs[r] = x
        self.written.add(r)

    def add(self, x, k):
        if x.kval is not None:
            return K(x.kval + k)
        b, kk = (x.base, x.k + k) if x.base is not None else (x, k)
        if kk == 0:
            return b
        return X('(%s %s %d)' % (b.s, '+' if kk > 0 else '-', abs(kk)), base=b, k=kk, mem=b.mem)

    def addr(self, op):
        m = re.match(r'@\((\d+),(r\d+)\)$', op)
        if m:
            return self.add(self.rd(m.group(2)), int(m.group(1)))
        m = re.match(r'@(r\d+)$', op)
        if m:
            return self.rd(m.group(1))
        m = re.match(r'@\(r0,(r\d+)\)$', op)
        if m:
            b, i = self.rd(m.group(1)), self.rd('r0')
            if i.kval is not None:
                return self.add(b, i.kval)
            return X('(%s + %s)' % (b.s, i.s), mem=b.mem or i.mem)
        raise Skip('addr ' + op)

    def lval(self, w, a):
        b, k = (a.base, a.k) if a.base is not None else (a, 0)
        return 'F(%s, %d, %s)' % (b.s, k, TY[w])

    def flush(self):
        for r, x in list(self.regs.items()):
            if x.mem:
                self.temps += 1
                t = 't%d' % self.temps
                self.decl.add(t)
                self.lines.append('%s = %s;' % (t, x.s))
                for r2, x2 in list(self.regs.items()):
                    if x2 is x:
                        self.regs[r2] = X(t)

    def call(self, fn, tail):
        if fn.s.startswith('FUN_') or fn.s.startswith('&'):
            name = fn.s.lstrip('&')
        else:
            name = '((int (*)())%s)' % fn.s
        if self.ncall >= len(self.arity):
            raise Skip('arity')
        n = self.arity[self.ncall]
        self.ncall += 1
        args = [self.rd('r%d' % (4 + i)).s for i in range(n)]
        if name.startswith('FUN_'):
            self.decl.add('fn:' + name)
        c = '%s(%s)' % (name, ', '.join(args))
        if tail:
            if self.rettype == 'void':
                self.lines.append('%s;' % c)
            else:
                self.lines.append('return %s;' % c)
            return
        self.flush()
        self.temps += 1
        t = 't%d' % self.temps
        self.decl.add(t)
        self.lines.append('%s = %s;' % (t, c))
        for r in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7'):
            self.regs.pop(r, None)
            self.written.add(r)
        self.regs['r0'] = X(t)

    def step(self, mn, ops, v, ad):
        R = self.rd
        if mn == 'mov' and ops[0].startswith('#'):
            self.wr(ops[1], K(int(ops[0][1:])))
        elif mn == 'mov':
            self.wr(ops[1], R(ops[0]))
        elif mn in ('mov.l', 'mov.w') and ops[0].startswith('0x'):
            if mn == 'mov.w':
                self.wr(ops[1], K(v if v < 0x8000 else v - 0x10000))
            else:
                s = self.pool.get(int(ops[0], 16))
                if s is None:
                    raise Skip('pool')
                if s.startswith('0x'):
                    vv = int(s, 16)
                    self.wr(ops[1], K(vv if vv < 0x80000000 else vv - 0x100000000))
                elif s.startswith('FUN_'):
                    self.wr(ops[1], X(s))
                else:
                    self.decl.add('ext:' + s)
                    self.wr(ops[1], X('(int)%s' % s))
        elif mn.startswith('mov.') and re.match(r'@r\d+\+$', ops[0]) and ops[0] != '@r15+':
            b = R(ops[0][1:-1])
            self.wr(ops[1], X(self.lval(mn[-1], b), mem=True))
            if ops[1] != ops[0][1:-1]:
                self.wr(ops[0][1:-1], self.add(b, {'l': 4, 'w': 2, 'b': 1}[mn[-1]]))
        elif mn.startswith('mov.') and ops[0].startswith('@') and not ops[0].endswith('+'):
            if ops[0].startswith('@-'):
                raise Skip('predec')
            if 'r15' in ops[0] or 'r14' in ops[0]:
                raise Skip('stack')
            a = self.addr(ops[0])
            self.wr(ops[1], X(self.lval(mn[-1], a), mem=True))
        elif mn.startswith('mov.') and ops[1].startswith('@') and not ops[1].startswith('@-'):
            if 'r15' in ops[1] or 'r14' in ops[1]:
                raise Skip('stack')
            val = R(ops[0])
            a = self.addr(ops[1])
            lv = self.lval(mn[-1], a)
            for r, x in list(self.regs.items()):
                if x.mem and x is not val:
                    self.flush()
                    break
            self.lines.append('%s = %s;' % (lv, val.s))
        elif mn == 'add' and ops[0].startswith('#'):
            if ops[1] == 'r15':
                raise Skip('frame')
            self.wr(ops[1], self.add(R(ops[1]), int(ops[0][1:])))
        elif mn in ('add', 'sub', 'and', 'or', 'xor') and not ops[0].startswith('#'):
            x, y = R(ops[1]), R(ops[0])
            if mn == 'add' and y.kval is not None:
                self.wr(ops[1], self.add(x, y.kval))
            elif mn == 'add' and x.kval is not None:
                self.wr(ops[1], self.add(y, x.kval))
            else:
                op = {'add': '+', 'sub': '-', 'and': '&', 'or': '|', 'xor': '^'}[mn]
                self.wr(ops[1], X('(%s %s %s)' % (x.s, op, y.s), mem=x.mem or y.mem))
        elif mn in ('and', 'or', 'xor'):
            x = R(ops[1])
            op = {'and': '&', 'or': '|', 'xor': '^'}[mn]
            self.wr(ops[1], X('(%s %s %s)' % (x.s, op, ops[0][1:]), mem=x.mem))
        elif re.match(r'sh(ll|lr|ar)(2|8|16)?$', mn):
            x = R(ops[0])
            n = int(mn[4:] or 1)
            if mn.startswith('shll'):
                e = '(%s << %d)' % (x.s, n)
            elif mn.startswith('shlr'):
                e = '((unsigned)%s >> %d)' % (x.s, n)
            else:
                e = '(%s >> %d)' % (x.s, n)
            self.wr(ops[0], X(e, mem=x.mem))
        elif mn in ('extu.b', 'extu.w', 'exts.b', 'exts.w'):
            x = R(ops[0])
            t = {'extu.b': 'unsigned char', 'extu.w': 'unsigned short', 'exts.b': 'signed char', 'exts.w': 'short'}[mn]
            self.wr(ops[1], X('(%s)%s' % (t, x.s), mem=x.mem))
        elif mn in ('neg', 'not'):
            x = R(ops[0])
            self.wr(ops[1], X('%s%s' % ('-' if mn == 'neg' else '~', x.s), mem=x.mem))
        elif mn == 'tst':
            x, y = R(ops[1]), R(ops[0])
            self.T = '(%s == 0)' % x.s if ops[0] == ops[1] else '((%s & %s) == 0)' % (x.s, y.s)
        elif mn.startswith('cmp/'):
            c = mn[4:]
            if c in ('pl', 'pz'):
                self.T = '(%s %s 0)' % (R(ops[0]).s, '>' if c == 'pl' else '>=')
            else:
                y = K(int(ops[0][1:])) if ops[0].startswith('#') else R(ops[0])
                x = R(ops[1])
                op = {'eq': '==', 'gt': '>', 'ge': '>=', 'hi': '>', 'hs': '>='}[c]
                u = '(unsigned)' if c in ('hi', 'hs') else ''
                self.T = '(%s%s %s %s%s)' % (u, x.s, op, u, y.s)
        elif mn == 'movt':
            if self.T is None:
                raise Skip('movt')
            self.wr(ops[0], X(self.T, mem=True))
        elif mn == 'mul.l':
            self.macl = X('(%s * %s)' % (R(ops[1]).s, R(ops[0]).s), mem=True)
        elif mn == 'sts' and ops[0] == 'macl':
            self.wr(ops[1], self.macl)
        else:
            raise Skip('insn %s' % mn)

    def isnop(self, k):
        d = self.ins[k]
        return NOP.match((d[1] + ' ' + ','.join(d[2])).strip())

    def run(self):
        ins = self.ins
        at = {x[0]: k for k, x in enumerate(ins)}
        lead = {0}
        for k, (ad, mn, ops, v) in enumerate(ins):
            if mn in BR:
                t = int(ops[0], 16)
                if t not in at:
                    raise Skip('branch out')
                if at[t] <= k:
                    raise Skip('loop')
                lead.add(at[t])
                lead.add(k + (2 if mn in DS else 1))
            elif mn in ('rts', 'jmp'):
                lead.add(k + 2)
        lead = sorted(x for x in lead if x < len(ins))
        self.blocks = []
        bid = {}
        for n, st in enumerate(lead):
            en = lead[n + 1] if n + 1 < len(lead) else len(ins)
            bid[st] = n
            self.blocks.append([st, en])
        preds = {n: [] for n in range(len(lead))}
        self.out = []
        self.targets = set()
        self.ncall = 0
        for n, (st, en) in enumerate(self.blocks):
            if n == 0:
                pass
            else:
                ps = preds[n]
                if not ps:
                    raise Skip('dead block')
                self.regs = self.merge(ps)
                if len(ps) > 1 or ps[0][0] != n - 1:
                    self.T = None
            self.lines = []
            k = st
            term = None
            while k < en:
                ad, mn, ops, v = ins[k]
                if self.isnop(k):
                    k += 1
                    continue
                if mn in ('jsr', 'jmp', 'rts') or mn in BR:
                    if mn in DS or mn in ('jsr', 'jmp', 'rts'):
                        if k + 1 < len(ins) and not self.isnop(k + 1):
                            d = ins[k + 1]
                            self.step(d[1], d[2], d[3], d[0])
                    if mn == 'jsr':
                        self.call(self.rd(ops[0][1:]), False)
                        k += 2
                        continue
                    if mn == 'rts':
                        if self.rettype != 'void':
                            if 'r0' not in self.written:
                                raise Skip('no r0')
                            self.lines.append('return %s;' % self.rd('r0').s)
                        else:
                            self.lines.append('return;')
                        term = 'ret'
                    elif mn == 'jmp':
                        self.call(self.rd(ops[0][1:]), True)
                        if self.rettype == 'void':
                            self.lines.append('return;')
                        term = 'ret'
                    else:
                        tg = bid[at[int(ops[0], 16)]]
                        self.flush()
                        if mn == 'bra':
                            preds[tg].append((n, 0, dict(self.regs)))
                            term = ('goto', tg)
                        else:
                            if self.T is None:
                                raise Skip('no T')
                            c = self.T if mn.startswith('bt') else '!' + self.T
                            preds[tg].append((n, 1, dict(self.regs)))
                            term = ('cj', c, tg)
                    break
                self.step(mn, ops, v, ad)
                k += 1
            if term is None or term[0] == 'cj':
                self.flush()
                if n + 1 >= len(self.blocks):
                    raise Skip('fall off')
                preds[n + 1].append((n, 0, dict(self.regs)))
            self.out.append([self.lines, term])
        if self.ncall != len(self.arity):
            raise Skip('arity')
        return max(self.read) + 1 if self.read else 0

    def merge(self, ps):
        regs = {}
        for r in ps[0][2]:
            xs = [p[2].get(r) for p in ps]
            if any(x is None for x in xs):
                continue
            if all(x.s == xs[0].s for x in xs):
                regs[r] = xs[0]
                continue
            self.temps += 1
            t = 't%d' % self.temps
            self.decl.add(t)
            for (pb, e, _), x in zip(ps, xs):
                self.edge.setdefault((pb, e), []).append('%s = %s;' % (t, x.s))
            regs[r] = X(t)
        return regs

    def body(self):
        out = []
        tg = set()
        for n, (lines, term) in enumerate(self.out):
            if term and term != 'ret':
                tg.add(term[-1])
        for n, (lines, term) in enumerate(self.out):
            if n in tg:
                out.append('L%d:' % n)
            out += ['    ' + l for l in lines]
            if term == 'ret':
                continue
            if term and term[0] == 'goto':
                out += ['    ' + l for l in self.edge.get((n, 0), [])]
                out.append('    goto L%d;' % term[1])
                continue
            if term and term[0] == 'cj':
                ea = self.edge.get((n, 1), [])
                if ea:
                    out.append('    if (%s) {' % term[1])
                    out += ['        ' + l for l in ea]
                    out.append('        goto L%d;' % term[2])
                    out.append('    }')
                else:
                    out.append('    if (%s)' % term[1])
                    out.append('        goto L%d;' % term[2])
            out += ['    ' + l for l in self.edge.get((n, 0), [])]
        return out

    def text(self, name, nparam, label=None):
        params = ', '.join('int a%d' % i for i in range(nparam)) or 'void'
        head = '%s %s(%s)' % (self.rettype, name, params)
        lines = self.body()
        if lines and lines[-1].strip() == 'return;':
            lines.pop()
        call = re.compile(r'FUN_[0-9a-f]{8}\(|\(\*\)\(\)')
        while True:
            used = '\n'.join(lines)
            drop = None
            for t in sorted(d for d in self.decl if re.match(r't\d+$', d)):
                occ = len(re.findall(r'\b%s\b' % t, used))
                lhs = [l for l in lines if re.match(r'\s*%s = ' % t, l)]
                if occ and occ == len(lhs):
                    drop = t
                    break
            if drop is None:
                break
            nl = []
            for l in lines:
                m = re.match(r'(\s*)%s = (.*);$' % drop, l)
                if m and call.search(m.group(2)):
                    nl.append(m.group(1) + m.group(2) + ';')
                elif not m:
                    nl.append(l)
            lines = nl
        lines = [l for l in lines if not (l.rstrip().endswith(';') and ' = ' not in l and not call.search(l) and
                                          not re.match(r'\s*(return|goto)\b', l))]
        nl = []
        for k, l in enumerate(lines):
            if l.strip() == '}' and k >= 2 and lines[k - 2].rstrip().endswith('{') and lines[k - 2].strip().startswith('if'):
                nl[-2] = nl[-2][:-2]
                continue
            nl.append(l)
        lines = nl
        used = '\n'.join(lines)
        temps = sorted((d for d in self.decl if re.match(r't\d+$', d)), key=lambda t: int(t[1:]))
        for t in list(temps):
            if len(re.findall(r'\b%s\b' % t, used)) == 1:
                lines = [re.sub(r'^(\s*)%s = (.*)$' % t, r'\1\2', l) for l in lines]
                temps.remove(t)
            elif len(re.findall(r'\b%s\b' % t, used)) == 0:
                temps.remove(t)
        body = ['    int %s;' % ', '.join(temps)] if temps else []
        proto = head + (' __asm__("%s");' % label if label else ';')
        return proto, head + '\n{\n' + '\n'.join(body + lines) + '\n}\n'

    def decls(self):
        out = []
        for d in sorted(self.decl):
            if d.startswith('fn:'):
                out.append('int %s();' % d[3:])
            elif d.startswith('ext:'):
                out.append('extern char %s[];' % d[4:])
        return out


WHY = {}


def nparams(a):
    try:
        ins, _ = o0lift.parse(a)
    except FileNotFoundError:
        return None
    seen, n = set(), 0
    for _, mn, ops, _ in ins:
        ops = o0lift.fix_ops(ops)
        if mn in ('jsr', 'jmp', 'rts', 'bt', 'bf', 'bt.s', 'bf.s', 'bra'):
            break
        for k, o in enumerate(ops):
            for r in re.findall(r'\br([4-7])\b', o):
                if r in seen:
                    continue
                seen.add(r)
                if k < len(ops) - 1 or o.startswith('@') or mn in ('add', 'sub', 'and', 'or', 'xor', 'tst') or \
                        mn.startswith('cmp'):
                    n = max(n, int(r) - 3)
    return n


def variants(a):
    ins, pool = o0lift.parse(a)
    calls = []
    regs = {}
    for _, mn, ops, v in ins:
        ops = o0lift.fix_ops(ops)
        if mn == 'mov.l' and ops[0].startswith('0x'):
            regs[ops[1]] = pool.get(int(ops[0], 16), '')
        if mn in ('jsr', 'jmp'):
            fn = regs.get(ops[0][1:], '')
            calls.append(nparams(fn[4:]) if fn.startswith('FUN_') else None)
    if len(calls) > 3:
        return
    order = [sorted(range(5), key=lambda k: (abs(k - h) if h is not None else 0, k)) for h in calls]
    for ar in itertools.product(*order):
        for rt in ('void', 'int'):
            try:
                L = Lift(a, ar, rt)
                n = L.run()
            except (Skip, KeyError, ValueError, IndexError) as e:
                WHY[a] = '%s: %s' % (type(e).__name__, e)
                continue
            for np_ in range(n, 5):
                yield L, np_


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--topic', action='append', default=[])
    ap.add_argument('--print', action='store_true')
    ap.add_argument('dir')
    ap.add_argument('addr', nargs='*')
    a = ap.parse_args()
    addrs = a.addr
    found = {}
    chunk, src = [], {}
    k = 0

    def check(items):
        path = 'out/oslift_%d.c' % os.getpid()
        decl = sorted(set(d for L, _, _ in items for d in L.decls()))
        with open(path, 'w') as f:
            f.write(HEAD + '\n'.join(decl) + '\n')
            for L, n, lab in items:
                p, t = L.text('f_' + lab, n, lab)
                f.write(p + '\n' + t)
        res = funcheck.check(path, quiet=True)
        if res is None:
            if len(items) > 1:
                check(items[:len(items) // 2])
                check(items[len(items) // 2:])
            return
        for name, (diff, size, want, okl) in res.items():
            ad = name[4:12]
            if diff == 0 and okl and (ad not in found or src[name][2] < found[ad][2]):
                found[ad] = src[name]

    def flush():
        if chunk:
            check(list(chunk))
        chunk.clear()

    for ad in addrs:
        try:
            vs = list(variants(ad))
        except FileNotFoundError:
            continue
        for L, n in vs:
            k += 1
            lab = 'FUN_%s__%d' % (ad, k)
            src[lab] = (L, n, k)
            chunk.append((L, n, lab))
            if len(chunk) >= 400:
                flush()
    flush()
    for ad in addrs:
        if ad not in found:
            print('miss %s %s' % (ad, WHY.get(ad, 'differs')), file=sys.stderr)
    if a.print:
        for ad in sorted(found):
            L, n = found[ad][:2]
            p, t = L.text('f_' + ad, n, 'FUN_' + ad)
            print('// ' + ad + '\n' + '\n'.join(L.decls()) + '\n' + p + '\n' + t)
    for l in write(found, a.dir, dict(t.split('=') for t in a.topic)):
        print(l)


def write(found, outdir, topics):
    starts = funcheck.binary('SSSProcess').starts
    idx = {s_: i for i, s_ in enumerate(starts)}
    cob = sorted((int(l.split()[0], 16), os.path.basename(l.split()[1])[:-2])
                 for l in open('layout/SSSProcess.cobjects') if l[:1] != '#' and l.strip())

    cob = sorted(cob + [(int(k, 16), v) for k, v in topics.items()])

    def topic(ad):
        k = bisect.bisect_right([c[0] for c in cob], int(ad, 16)) - 1
        return cob[k][1].split('_')[0]
    runs, cur = [], []
    for ad in sorted(found):
        if cur and idx[int(cur[-1], 16)] == idx[int(ad, 16)] - 1 and topic(ad) == topic(cur[-1]):
            cur.append(ad)
        else:
            if cur:
                runs.append(cur)
            cur = [ad]
    if cur:
        runs.append(cur)
    used = set(os.path.basename(f)[:-2] for f in glob.glob('src/*/*.c') + glob.glob('src/*/*/*.c'))
    strs = {}
    for f in glob.glob(ASM + 'data_*.S'):
        lab = None
        for l in open(f):
            m = re.match(r's_([0-9a-f]{8}):', l)
            if m:
                lab = m.group(1)
                continue
            m = re.match(r'\t\.ascii "(.*)"', l)
            if m and lab:
                strs['s_' + lab] = m.group(1)
            lab = None
    names = {}
    for ad in found:
        _, pool = o0lift.parse(ad)
        cand = [m.group(1) for v in pool.values() for m in [re.match(r'([A-Za-z]\w*_\w+)(\(\))?\s*[:,]', strs.get(v, ''))]
                if m]
        n = cand[0] if cand and len(set(cand)) == 1 else '%s_%d' % (topic(ad), idx[int(ad, 16)])
        names[ad] = n
    for ad in found:
        if list(names.values()).count(names[ad]) > 1 or names[ad] in used:
            names[ad] = '%s_%d' % (topic(ad), idx[int(ad, 16)])
    out = []
    for run in runs:
        if names[run[0]] in used:
            raise SystemExit('name taken: ' + names[run[0]])
        decl = sorted(set(d for ad in run for d in found[ad][0].decls() if d.split()[-1].rstrip('();[]') not in
                          ['FUN_' + x for x in run]))
        txt = '/* asmtree-cflags: %s */\n#define F(p, o, t) (*(t *)((char *)(p) + (o)))\n' % FLAGS
        if decl:
            txt += '\n' + '\n'.join(decl) + '\n'
        texts = [found[ad][0].text(names[ad], found[ad][1], 'FUN_' + ad) for ad in run]
        inner = any(re.search(r'\bFUN_%s\(' % x, t) for _, t in texts for x in run)
        if inner:
            txt += '\n' + '\n'.join(p for p, _ in texts) + '\n'
        for p, t in texts:
            for x in run:
                t = re.sub(r'\bFUN_%s\(' % x, names[x] + '(', t)
            txt += '\n' + t if inner else '\n' + p + '\n\n' + t
        path = os.path.join(outdir, names[run[0]] + '.c')
        open(path, 'w').write(txt)
        out.append('%s %s' % (run[0], path))
    return out


if __name__ == '__main__':
    main()
