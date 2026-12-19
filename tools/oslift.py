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
import copy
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
DATA = (0x0817f4d0, 0x08180fd8)
BR = ('bt', 'bf', 'bt.s', 'bf.s', 'bra')
DS = ('bt.s', 'bf.s', 'bra')


class Skip(Exception):
    pass


SEQ = itertools.count()


class X:
    def __init__(self, s, base=None, k=0, mem=False, kval=None):
        self.s, self.base, self.k, self.mem, self.kval = s, base, k, mem, kval
        self.seq = next(SEQ)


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
        self.fps = 0
        self.decl = set()
        self.T = None
        self.ncall = 0
        self.edge = {}
        self.at = {}
        self.curblk = 0
        self.origin = False
        self.loops = True
        self.argw = set()
        self.frame = 0
        self.outargs = None
        self.r14set = False
        self.nsaved = sum(1 for _, mn, ops, _ in self.ins if mn == 'sts.l' or (mn == 'mov.l' and len(ops) > 1 and
                                                                             ops[1] == '@-r15'))

    def rd(self, r):
        if r not in self.regs:
            raise Skip('undef ' + r)
        if r in ('r4', 'r5', 'r6', 'r7') and r not in self.written:
            self.read.add(int(r[1]) - 4)
        return self.regs[r]

    def wr(self, r, x):
        if r in ('r14', 'r15'):
            raise Skip('fp write')
        if x.kval is not None and not hasattr(x, 'org'):
            x.org = (self.curblk, len(self.lines))
        if x.mem:
            for y in self.regs.values():
                if y.mem and y.s in x.s:
                    x.seq = min(x.seq, y.seq)
        self.regs[r] = x
        self.written.add(r)
        if r in ('r4', 'r5', 'r6', 'r7'):
            self.argw.add(r)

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
        self.flushed = {}
        for r, x in sorted(self.regs.items(), key=lambda z: (z[1].seq if getattr(self, 'loadorder', False) else 0)):
            if x.mem and r != 'T':
                self.temps += 1
                t = 't%d' % self.temps
                self.decl.add(t)
                self.flushed[x.s] = t
                self.lines.append('%s = %s;' % (t, x.s))
                for r2, x2 in list(self.regs.items()):
                    if x2 is x:
                        self.regs[r2] = X(t)

    def call(self, fn, tail, ad):
        if fn.s.startswith('FUN_') or fn.s.startswith('&'):
            name = fn.s.lstrip('&')
        else:
            name = '((int (*)())%s)' % fn.s
        if self.callidx[ad] >= len(self.arity):
            raise Skip('arity')
        n = self.arity[self.callidx[ad]]
        if n == 'n':
            n = max([int(r[1]) - 3 for r in self.argw] or [0])
        self.argw = set()
        self.ncall += 1
        if self.outargs:
            if sorted(self.outargs) != list(range(0, 4 * len(self.outargs), 4)):
                raise Skip('outargs')
            n = 4
        args = [self.rd('r%d' % (4 + i)).s for i in range(n)]
        if self.outargs:
            args += [self.outargs[d] for d in sorted(self.outargs)]
            self.outargs = None
        if name.startswith('FUN_'):
            self.decl.add('fn:' + name)
        c = '%s(%s)' % (name, ', '.join(args))
        if not tail and self.nosib(ad) and not name.startswith('(('):
            self.fps += 1
            self.decl.add('fp%d' % self.fps)
            c = '(fp%d = %s)(%s)' % (self.fps, name, ', '.join(args))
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
        for r in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7', 'T'):
            self.regs.pop(r, None)
            self.written.add(r)
        self.T = None
        self.regs['r0'] = X(t)

    def nosib(self, ad):
        k = next(i for i, x in enumerate(self.ins) if x[0] == ad) + 2
        while k < len(self.ins) and self.isnop(k):
            k += 1
        return k < len(self.ins) and self.ins[k][1] == 'rts'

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
                if s.startswith('0x') and DATA[0] <= int(s, 16) < DATA[1]:
                    s = 'd_%08x' % int(s, 16)
                    self.decl.add('ext:' + s)
                    self.wr(ops[1], X('(int)%s' % s))
                elif s.startswith('0x'):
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
        elif mn == 'mov.l' and re.match(r'@\((\d+),r14\)$', ops[0]) and \
                int(ops[0][2:].split(',')[0]) >= self.frame + 4 * self.nsaved:
            k = 4 + (int(ops[0][2:].split(',')[0]) - self.frame - 4 * self.nsaved) // 4
            self.read.add(k)
            self.wr(ops[1], X('a%d' % k))
        elif mn.startswith('mov.') and len(ops) == 2 and (ops[1] == '@r15' or re.match(r'@\((\d+),r15\)$', ops[1])):
            if mn != 'mov.l' or self.outargs is None:
                raise Skip('stack')
            d = int(ops[1][2:].split(',')[0]) if ops[1] != '@r15' else 0
            self.outargs[d] = R(ops[0]).s
        elif mn.startswith('mov.') and ops[0].startswith('@') and not ops[0].endswith('+'):
            if ops[0].startswith('@-'):
                raise Skip('predec')
            if 'r15' in ops[0] or ('r14' in ops[0] and not self.frame):
                raise Skip('stack')
            a = self.addr(ops[0])
            self.wr(ops[1], X(self.lval(mn[-1], a), mem=True))
        elif mn.startswith('mov.') and ops[1].startswith('@') and not ops[1].startswith('@-'):
            if 'r15' in ops[1] or ('r14' in ops[1] and not self.frame):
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
            if ops[1] == 'r15' and int(ops[0][1:]) < 0 and not self.r14set and not self.frame:
                self.frame = -int(ops[0][1:])
                self.regs['r14'] = X('(int)fr')
                return
            if ops[1] == 'r15' and self.r14set:
                self.outargs = {}
                return
            if ops[1] == 'r14' and self.frame and int(ops[0][1:]) == self.frame:
                return
            if ops[1] in ('r15', 'r14'):
                raise Skip('frame')
            if getattr(self, 'addrtemp', False) and abs(int(ops[0][1:])) > 60 and R(ops[1]).kval is None:
                self.temps += 1
                t = 't%d' % self.temps
                self.decl.add(t)
                self.lines.append('%s = %s;' % (t, self.add(R(ops[1]), int(ops[0][1:])).s))
                self.wr(ops[1], X(t))
                return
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
        elif mn == 'dt':
            x = self.add(R(ops[0]), -1)
            self.wr(ops[0], x)
            self.T = '(%s == 0)' % x.s
        elif mn in ('shld', 'shad'):
            c, x = R(ops[0]), R(ops[1])
            u = '(unsigned)' if mn == 'shld' else ''
            if c.kval is not None:
                e = '(%s << %d)' % (x.s, c.kval) if c.kval >= 0 else '(%s%s >> %d)' % (u, x.s, -c.kval)
            elif c.s.startswith('-'):
                e = '(%s%s >> %s)' % (u, x.s, c.s[1:])
            else:
                e = '(%s << %s)' % (x.s, c.s)
            self.wr(ops[1], X(e, mem=x.mem or c.mem))
        elif mn == 'negc':
            if self.T is None:
                raise Skip('negc')
            x = R(ops[0])
            e = '!%s' % self.T if x.kval == -1 else '(-%s - %s)' % (x.s, self.T)
            self.wr(ops[1], X(e, mem=True))
        elif mn == 'subc' and ops[0] == ops[1]:
            if self.T is None:
                raise Skip('subc')
            self.wr(ops[1], X('-%s' % self.T, mem=True))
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
                if at[t] <= k and not self.loops:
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
        self.callidx = {ad: i for i, ad in enumerate(ad for ad, mn, _, _ in ins if mn in ('jsr', 'jmp'))}
        succ = {}
        for n, (st, en) in enumerate(self.blocks):
            ss = []
            last = None
            for k in range(st, en):
                if ins[k][1] in BR or ins[k][1] in ('rts', 'jmp'):
                    last = k
                    break
            if last is None:
                ss.append(n + 1)
            elif ins[last][1] in BR:
                ss.append(bid[at[int(ins[last][2][0], 16)]])
                if ins[last][1] != 'bra':
                    ss.append(n + 1)
            succ[n] = [x for x in ss if x < len(self.blocks)]
        order, seen = [], set()

        def dfs(n):
            seen.add(n)
            for m in succ[n]:
                if m not in seen:
                    dfs(m)
            order.append(n)
        dfs(0)
        order.reverse()
        if len(order) != len(self.blocks):
            raise Skip('dead block')
        rpo = {n: i for i, n in enumerate(order)}
        hdr = set(m for n in succ for m in succ[n] if rpo[m] <= rpo[n])
        preds = {n: [] for n in range(len(self.blocks))}
        self.lhdr = {}
        self.out = [None] * len(self.blocks)
        self.ncall = 0

        npred = {}
        for n_ in succ:
            for m_ in succ[n_]:
                npred[m_] = npred.get(m_, 0) + 1

        def edge(n, e, tg):
            if not (getattr(self, 'lazy', False) and npred.get(tg) == 1 and rpo[tg] > rpo[n]):
                self.flush()
            if rpo[tg] <= rpo[n]:
                asg = []
                for r, t in sorted(self.lhdr[tg].items()):
                    if r not in self.regs:
                        continue
                    if self.regs[r].s != t:
                        asg.append((t, self.regs[r].s))
                for k2, (t, x) in enumerate(asg):
                    if any(re.search(r'\b%s\b' % t0, x) for t0, _ in asg[:k2]):
                        raise Skip('parallel')
                self.edge.setdefault((n, e), []).extend('%s = %s;' % x for x in asg)
            else:
                preds[tg].append((n, e, dict(self.regs), self.T))

        for n in order:
            st, en = self.blocks[n]
            self.curblk = n
            self.lines = []
            if n != 0:
                ps = preds[n]
                self.regs = self.merge(ps)
                self.T = ps[0][3] if all(p[3] == ps[0][3] for p in ps) else None
                if self.T is None and 'T' in self.regs:
                    self.T = self.regs['T'].s
            if n in hdr:
                if n == 0:
                    raise Skip('loop at entry')
                self.T = None
                lv = {}
                if not self.needs_t(n):
                    self.regs.pop('T', None)
                for r, x in sorted(self.regs.items()):
                    if r in ('r14', 'r15'):
                        continue
                    self.temps += 1
                    t = 't%d' % self.temps
                    self.decl.add(t)
                    for (pb, e, regs, _) in preds[n]:
                        self.edge.setdefault((pb, e), []).append('%s = %s;' % (t, regs[r].s))
                    lv[r] = t
                    self.regs[r] = X(t)
                self.lhdr[n] = lv
                if 'T' in lv:
                    self.T = lv['T']
            k = st
            term = None
            while k < en:
                ad, mn, ops, v = ins[k]
                if self.isnop(k):
                    if mn == 'mov' and ops == ['r15', 'r14']:
                        self.r14set = True
                    k += 1
                    continue
                if mn in ('jsr', 'jmp', 'rts') or mn in BR:
                    if mn in DS or mn in ('jsr', 'jmp', 'rts'):
                        if k + 1 < len(ins) and not self.isnop(k + 1):
                            d = ins[k + 1]
                            self.step(d[1], d[2], d[3], d[0])
                            if self.T is not None and mn not in ('jsr', 'jmp'):
                                self.regs['T'] = X(self.T)
                    if mn == 'jsr':
                        self.call(self.rd(ops[0][1:]), False, ad)
                        k += 2
                        continue
                    if mn == 'rts':
                        if self.rettype != 'void':
                            rr = getattr(self, 'retreg', 'r0')
                            if rr not in self.written:
                                raise Skip('no r0')
                            self.lines.append('return %s;' % self.rd(rr).s)
                        else:
                            self.lines.append('return;')
                        term = 'ret'
                    elif mn == 'jmp':
                        self.call(self.rd(ops[0][1:]), True, ad)
                        if self.rettype == 'void':
                            self.lines.append('return;')
                        term = 'ret'
                    else:
                        tg = bid[at[int(ops[0], 16)]]
                        if mn == 'bra':
                            edge(n, 0, tg)
                            term = ('goto', tg)
                        else:
                            if self.T is None:
                                raise Skip('no T')
                            c = self.T if mn.startswith('bt') else '!' + self.T
                            if getattr(self, 'dowhile', False) and rpo[tg] <= rpo[n]:
                                c = self.backjump(tg, mn)
                            else:
                                edge(n, 1, tg)
                            term = ('cj', c, tg)
                    break
                self.step(mn, ops, v, ad)
                if self.T is not None:
                    self.regs['T'] = X(self.T)
                k += 1
            if term is None or term[0] == 'cj':
                if n + 1 >= len(self.blocks):
                    raise Skip('fall off')
                edge(n, 0, n + 1)
            self.out[n] = [self.lines, term]
        if self.ncall != len(self.arity):
            raise Skip('arity')
        return max(self.read) + 1 if self.read else 0

    def backjump(self, tg, mn):
        asg = [(t, self.regs[r].s) for r, t in sorted(self.lhdr[tg].items())
               if r in self.regs and r != 'T' and self.regs[r].s != t]
        c = self.T
        if asg:
            self.regs.pop('T', None)
            self.flush()
            for x, t in sorted(self.flushed.items(), key=lambda z: -len(z[0])):
                c = c.replace(x, t)
            if 'F(' in c or any(re.search(r'\b%s\b' % t, c) for t, _ in asg):
                self.temps += 1
                tc = 't%d' % self.temps
                self.decl.add(tc)
                self.lines.append('%s = %s;' % (tc, c))
                c = tc
            self.T = c
            for k2, (t, x) in enumerate(asg):
                if any(re.search(r'\b%s\b' % t0, x) for t0, _ in asg[:k2]):
                    raise Skip('parallel')
            self.lines += ['%s = %s;' % a for a in asg]
            m = dict((x, t) for t, x in asg)
            for r, v in list(self.regs.items()):
                if v.s in m:
                    self.regs[r] = X(m[v.s])
                elif any(re.search(r'\b%s\b' % t, v.s) for t, _ in asg):
                    raise Skip('dowhile live')
            self.regs['T'] = X(c)
        return c if mn.startswith('bt') else '!' + c

    def needs_t(self, n):
        st, en = self.blocks[n]
        for k in range(st, en):
            mn = self.ins[k][1]
            if mn in ('bt', 'bf', 'bt.s', 'bf.s', 'movt', 'negc', 'subc'):
                return True
            if mn == 'tst' or mn == 'dt' or mn.startswith('cmp/') or mn in ('jsr', 'jmp', 'rts', 'bra'):
                return False
        return False

    def merge(self, ps):
        regs = {}
        if not self.needs_t(self.curblk):
            for p in ps:
                p[2].pop('T', None)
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
            for (pb, e, _, _), x in zip(ps, xs):
                if self.origin and getattr(x, 'org', None) and x.org[0] != pb:
                    self.at.setdefault(x.org, []).append('%s = %s;' % (t, x.s))
                    continue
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
            lines = list(lines)
            for (b, pos), al in sorted(self.at.items(), reverse=True):
                if b == n:
                    lines[pos:pos] = al
            out += ['    ' + l for l in lines]
            if term == 'ret':
                continue
            if term and term[0] == 'goto':
                out += ['    ' + l for l in self.edge.get((n, 0), [])]
                out.append('    goto L%d;' % term[1])
                continue
            if term and term[0] == 'cj':
                ea = self.edge.get((n, 1), [])
                if ea and getattr(self, 'hoist', False):
                    out += ['    ' + l for l in ea]
                    ea = []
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

    def ptrok(self, i, used):
        a = 'a%d' % i
        for m in re.finditer(r'\b%s\b' % a, used):
            pre = used[:m.start()].rstrip()[-2:]
            post = used[m.end():].lstrip()[:2]
            if (pre and pre[-1] in '*&|^~/%-') or pre in ('<<', '>>') or (post and post[0] in '*&|^/%') or post in ('<<', '>>'):
                return False
            if re.match(r'\+ \(?a\d\b', used[m.end():].lstrip()) or re.search(r'\ba\d\)? \+ $', used[:m.start()]):
                return False
        return True

    def text(self, name, nparam, label=None):
        lines = self.body()
        used = '\n'.join(lines)
        params = ', '.join(('void *a%d' if getattr(self, 'ptrp', False) and self.ptrok(i, used) else 'int a%d') % i
                           for i in range(nparam)) or 'void'
        head = '%s %s(%s)' % (self.rettype, name, params)
        if lines and lines[-1].strip() == 'return;':
            lines.pop()
        if lines and lines[-1].endswith(':'):
            lines.append('    ;')
        call = re.compile(r'FUN_[0-9a-f]{8}(_v)?\)?\(|\(\*\)\(\)')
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
        self.vused = set()
        if getattr(self, 'vcall', False):
            for k, l in enumerate(lines):
                m = re.match(r'(\s*)(FUN_[0-9a-f]{8})\((.*)\);$', l)
                if m:
                    self.vused.add(m.group(2))
                    lines[k] = '%s%s_v(%s);' % m.groups()
                m = re.match(r'(\s*)(\(fp\d+ = FUN_[0-9a-f]{8}\))\((.*)\);$', l)
                if m:
                    lines[k] = '%s((void (*)())%s)(%s);' % m.groups()
        lines = [l for l in lines if not (l.rstrip().endswith(';') and ' = ' not in l and not call.search(l) and
                                          not re.match(r'\s*(return|goto|;)', l))]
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
        body = ['    int fr[%d];' % (self.frame // 4)] if self.frame else []
        body += ['    int %s;' % ', '.join(temps)] if temps else []
        fps = sorted(d for d in self.decl if re.match(r'fp\d+$', d))
        body += ['    int %s;' % ', '.join('(*%s)()' % f for f in fps)] if fps else []
        proto = head + (' __asm__("%s");' % label if label else ';')
        return proto, head + '\n{\n' + '\n'.join(body + lines) + '\n}\n'

    def decls(self):
        self.text('f', 0)
        out = ['void %s_v() __asm__("%s");' % (f, f) for f in sorted(self.vused)]
        for d in sorted(self.decl):
            if d.startswith('fn:'):
                out.append('int %s();' % d[3:])
            elif d.startswith('ext:'):
                out.append('extern char %s[];' % d[4:])
        return out


WHY = {}


def nparams(a):
    if a < '0804b2ac':
        return None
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
    if len(calls) > 12:
        return
    order = [list(dict.fromkeys([h, 'n'])) if h is not None else ['n'] for h in calls]
    if len(calls) <= 3:
        ars = list(itertools.product(*order))
    else:
        base = [o[0] for o in order]
        ars = [tuple(base), tuple('n' for _ in calls)]
        for i, o in enumerate(order):
            for alt in o[1:3]:
                ars.append(tuple(base[:i] + [alt] + base[i + 1:]))
        ars = list(dict.fromkeys(ars))
    seen = set()
    big = [False, True] if any(mn == 'add' and o0lift.fix_ops(ops)[0].startswith('#') and
                               abs(int(o0lift.fix_ops(ops)[0][1:])) > 60 for _, mn, ops, _ in ins) else [False]
    at_ = dict((x[0], k) for k, x in enumerate(ins))
    br = [(k, at_.get(int(o0lift.fix_ops(ops)[0], 16))) for k, (_, mn, ops, _) in enumerate(ins) if mn in BR]
    dws = [False, True] if any(t is not None and t <= k for k, t in br) else [False]
    lzs = [False, True] if any(ins[k][1] != 'bra' for k, _ in br) else [False]
    for ar in ars:
        for rt, org, lazy, dw, at in itertools.product(('void', 'int'), (False, True), lzs, dws, big):
            try:
                L = Lift(a, ar, rt)
                L.origin, L.lazy, L.dowhile, L.loadorder, L.addrtemp = org, lazy, dw, lazy, at
                n = L.run()
            except (Skip, KeyError, ValueError, IndexError) as e:
                WHY[a] = '%s: %s' % (type(e).__name__, e)
                continue
            for vc, ho, pp in itertools.product((False, True), (False, True), (False, True)):
                L2 = copy.copy(L)
                L2.vcall, L2.hoist, L2.ptrp = vc, ho, pp
                t = L2.text('f', n)
                if t in seen:
                    continue
                seen.add(t)
                yield L2, n


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--topic', action='append', default=[])
    ap.add_argument('--print', action='store_true')
    ap.add_argument('--diff')
    ap.add_argument('dir')
    ap.add_argument('addr', nargs='*')
    a = ap.parse_args()
    addrs = a.addr
    found = {}
    first = {}
    best = {}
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
            if ad not in best or diff + (0 if okl else 1000) < best[ad][0]:
                best[ad] = (diff + (0 if okl else 1000), name)
            src[name] = src[name][:3] + (size, want)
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
        if vs:
            first[ad] = vs[0]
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
            print('miss %s %s%s' % (ad, WHY.get(ad, 'differs'), ' best %d' % best[ad][0] if ad in best else ''),
                  file=sys.stderr)
            if a.diff and ad in first:
                L, n = src[best[ad][1]][:2] if ad in best else first[ad]
                p, t = L.text('f_' + ad, n, 'FUN_' + ad)
                os.makedirs(a.diff, exist_ok=True)
                open('%s/%s.c' % (a.diff, ad), 'w').write(HEAD + '\n'.join(L.decls()) + '\n' + p + '\n' + t)
    if a.print:
        for ad in sorted(found):
            L, n = found[ad][:2]
            p, t = L.text('f_' + ad, n, 'FUN_' + ad)
            print('// ' + ad + '\n' + '\n'.join(L.decls()) + '\n' + p + '\n' + t)
    for l in write(found, a.dir, dict(t.split('=') for t in a.topic)):
        print(l)


def write(found, outdir, topics):
    os.makedirs(outdir, exist_ok=True)
    b = funcheck.binary('SSSProcess')
    starts = b.starts
    idx = {s_: i for i, s_ in enumerate(starts)}
    cob = sorted((int(l.split()[0], 16), os.path.basename(l.split()[1])[:-2])
                 for l in open('layout/SSSProcess.cobjects') if l[:1] != '#' and l.strip())

    cob = sorted(cob + [(int(k, 16), v) for k, v in topics.items()])

    def topic(ad):
        k = bisect.bisect_right([c[0] for c in cob], int(ad, 16)) - 1
        return cob[k][1].split('_')[0]
    runs, cur = [], []
    for ad in sorted(found):
        if cur and idx[int(cur[-1], 16)] == idx[int(ad, 16)] - 1 and topic(ad) == topic(cur[-1]) and \
                found[cur[-1]][3] == found[cur[-1]][4]:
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
        size, want = found[run[-1]][3:5]
        fo = b.off(int(run[-1], 16)) + size
        nopad = ' -nopad' if size + 2 == want and b.data[fo:fo + 2] == b'\0\0' else ''
        txt = '/* asmtree-cflags: %s%s */\n#define F(p, o, t) (*(t *)((char *)(p) + (o)))\n' % (FLAGS, nopad)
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
