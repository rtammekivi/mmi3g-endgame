#!/usr/bin/env python3
"""Lift GCC 3.4 -O0 functions (frame pointer, every value through a frame slot) from the asm tree to C one statement at a
time. Run in nix develop.
  o0lift.py <addr>...                          print the lifted source of each function
  o0lift.py --region <lo> <hi> <prefix> <dir>  lift every asm function in [lo, hi], try the option variants, write each
                                               run of matching functions to <dir>/<prefix>_<ordinal>.c and print the
                                               cobjects lines; --report lists the rest with their first difference
GEN_ASM is the asm tree (default out/build-hnav/SSSProcess/asm/seg0/)."""
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ASM = os.environ.get('GEN_ASM', 'out/build-hnav/SSSProcess/asm/seg0/')


class Skip(Exception):
    pass


def parse(a):
    t = open(ASM + 'FUN_%s.S' % a).read()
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
        pool[int(m.group(2), 16)] = m.group(1)
    return ins, pool


def fix_ops(ops):
    out = []
    i = 0
    while i < len(ops):
        o = ops[i]
        if o.startswith('@(') and not o.endswith(')'):
            o = o + ',' + ops[i + 1]
            i += 1
        out.append(o)
        i += 1
    return out


class E:
    seq = 0

    def __init__(self, s, kind='v', off=None, t='int', base=None):
        E.seq += 1
        self.n = E.seq
        self.n0 = self.n
        self.base = base
        self.s = s
        self.kind = kind
        self.off = off
        self.t = t

    def __repr__(self):
        return self.s


def num(v):
    return E(str(v), 'k', v)


TYPES = {'l': 'int', 'w': 'short', 'b': 'char', 'W': 'unsigned short', 'B': 'unsigned char'}
SIZES = {'l': 4, 'w': 2, 'b': 1, 'W': 2, 'B': 1}


class Lifter:
    def __init__(self, a, opts=None):
        self.a = a
        self.opts = opts or {}
        self.ins, self.pool = parse(a)
        self.ins = [(ad, mn, fix_ops(ops), v) for ad, mn, ops, v in self.ins]
        self.slots = {}
        self.addr_taken = set()
        self.externs = {}
        self.funcs = set()
        self.lines = []
        self.labels = set()
        self.cursw = []
        self.notemp = set()
        self.rtypes = {}
        self.unread = set()
        self.structs = {}
        self.strinit = {}
        self.rodata = []

    def sym(self, val, ad):
        if val is None:
            raise Skip('pool')
        return val

    def prologue(self):
        ins = self.ins
        i = 0
        self.saved = []
        while ins[i][1] == 'mov.l' and ins[i][2][1] == '@-r15' and re.match(r'r(8|9|1[0-3])$', ins[i][2][0]):
            self.saved.append(ins[i][2][0])
            i += 1
        if ins[i][1:3] != ('mov.l', ['r14', '@-r15']):
            raise Skip('no r14 push')
        i += 1
        if ins[i][1:3] != ('sts.l', ['pr', '@-r15']):
            raise Skip('no pr push')
        i += 1
        self.frame = 0
        if ins[i][1] == 'add' and ins[i][2][1] == 'r15':
            self.frame = -int(ins[i][2][0][1:])
            i += 1
        elif ins[i][1] == 'mov.w' and ins[i + 1][1:3] == ('sub', [ins[i][2][1], 'r15']):
            self.frame = ins[i][3]
            i += 2
        if ins[i][1:3] != ('mov', ['r15', 'r14']):
            raise Skip('no fp')
        i += 1
        self.params = []
        while i < len(ins) and ins[i][1].startswith('mov.') and re.match(r'r[4-7]$', ins[i][2][0]) and \
                re.match(r'@(\(\d+,)?r14\)?$', ins[i][2][1]):
            k = self.slot_of(ins[i][2][1])
            w = ins[i][1][-1]
            reg = int(ins[i][2][0][1:])
            self.params.append((reg, k, w))
            i += 1
        regs = [r for r, k, w in self.params]
        if regs != list(range(4, 4 + len(regs))):
            raise Skip('param order')
        return i

    def trampolines(self, body):
        at = {x[0]: k for k, x in enumerate(body)}
        out = []
        for ad, mn, ops, v in body:
            if mn in ('bt', 'bf') and int(ops[0], 16) in at:
                k = at[int(ops[0], 16)]
                if body[k][1] == 'bra' and k + 1 < len(body) and body[k + 1][1] == 'nop' and k > 0 and (
                        self.opts.get('tramp') == 'all' or
                        body[k - 1][1] in ('bt', 'bf') and int(body[k - 1][2][0], 16) == body[k + 2][0]):
                    ops = [body[k][2][0]]
            out.append((ad, mn, ops, v))
        return out

    def bigslot(self, two):
        (a1, m1, o1, v1), (a2, m2, o2, v2) = two
        if m2 != 'add' or o2[0] != 'r14':
            return None, None
        if m1 == 'mov.w' and o1[1] == o2[1]:
            return v1, o1[1]
        if m1 == 'mov' and o1[0].startswith('#') and o1[1] == o2[1]:
            return int(o1[0][1:]), o1[1]
        return None, None

    def slot_of(self, op):
        m = re.match(r'@\((\d+),r14\)$', op)
        if m:
            return int(m.group(1))
        if op == '@r14':
            return 0
        return None

    def epilogue(self):
        ins = self.ins
        j = len(ins) - 1
        while ins[j][1] != 'rts':
            j -= 1
        pops = [('mov.l', ['@r15+', r]) for r in reversed(self.saved)]
        n = 3 + len(pops)
        tail = [x[1:3] for x in ins[j - n:j + 2]]
        want = [('mov', ['r14', 'r15']), ('lds.l', ['@r15+', 'pr']), ('mov.l', ['@r15+', 'r14'])] + pops + \
            [('rts', []), ('nop', [])]
        e = j - n
        if tail != want:
            raise Skip('epilogue')
        if self.frame and ins[e - 1][1:3] == ('add', ['#%d' % self.frame, 'r14']):
            e -= 1
        elif self.frame and ins[e - 1][1] == 'add' and ins[e - 2][1] == 'mov.w' and ins[e - 2][3] == self.frame \
                and ins[e - 1][2] == [ins[e - 2][2][1], 'r14']:
            e -= 2
        elif self.frame:
            raise Skip('frame restore')
        self.epi = ins[e][0]
        return e

    def var(self, k, w):
        self.slots.setdefault(k, set()).add(w)
        return 'v%d' % k

    def run(self):
        start = self.prologue()
        end = self.epilogue()
        body = self.ins[start:end]
        self.retslot = None
        self.rmin = None
        if body and body[-1][1] == 'mov.l' and body[-1][2][1] == 'r0' and self.slot_of(body[-1][2][0]) is not None \
                and self.opts.get('retslot', True):
            self.retslot = self.slot_of(body[-1][2][0])
            self.epi = body[-1][0]
            body = body[:-1]
        elif len(body) >= 3 and self.opts.get('retslot', True) and body[-1][1] == 'mov.l' and body[-1][2][1] == 'r0':
            k, ad_ = self.bigslot(body[-3:-1])
            m = re.match(r'@\((\d+),(r\d+)\)$', body[-1][2][0])
            if k is not None and m and m.group(2) == ad_:
                self.retslot = k + int(m.group(1))
                self.epi = body[-3][0]
                body = body[:-3]
        if self.opts.get('tramp', True):
            body = self.trampolines(body)
        for ad, mn, ops, v in body:
            if mn in ('bt', 'bf', 'bra', 'bt.s', 'bf.s'):
                self.labels.add(int(ops[0], 16))
        self.regs = {'r14': E('fp', 'frame', 0)}
        for reg, k, w in self.params:
            self.var(k, w)
        self.T = None
        self.ret_void = True
        i = 0
        n = len(body)
        self.body = body
        while i < n:
            ad, mn, ops, v = body[i]
            if ad in self.labels:
                self.lines.append(('L', ad))
                self.regs = {'r14': E('fp', 'frame', 0)}
                self.unread = set()
                self.T = None
            i = self.step(i)
        if self.retslot is not None:
            self.ret_void = False
        elif 'r0' in self.regs and body and body[-1][2] and body[-1][2][-1] == 'r0' and \
                not body[-1][1].startswith(('cmp', 'tst', 'jsr')):
            self.lines.append('return %s;' % self.val(self.rd('r0')))
            self.ret_void = False
        return self.emit()

    def rd(self, r):
        if r not in self.regs:
            raise Skip('undef %s' % r)
        e = self.regs[r]
        self.rmin = e.n0 if self.rmin is None else min(self.rmin, e.n0)
        self.unread.discard(r)
        if e.kind == 'call':
            e.used = True
        return e

    def val(self, e):
        if e.kind == 'frame':
            self.addr_taken.add(e.off)
            return '(int)&v%d' % e.off
        if e.kind == 'sum':
            if e.base.kind == 'frame':
                self.addr_taken.add(e.base.off)
                return '(int)&v%d[%d]' % (e.base.off, e.off)
            return '(%s + %d)' % (self.val(e.base), e.off)
        return e.s

    def field(self, w, addr):
        t = TYPES[w]
        if addr.kind == 'sum':
            base, off = addr.base, addr.off
        else:
            base, off = addr, 0
        if off == 0:
            return '*(%s *)%s' % (t, self.ptr(base))
        if off < 0:
            return '*(%s *)((char *)%s - %d)' % (t, self.ptr(base), -off)
        st = 'o%d_%s' % (off, w)
        self.structs[st] = (off, t)
        return '((struct %s *)%s)->f' % (st, self.ptr(base))

    def ptr(self, base):
        s = self.val(base)
        return s if re.match(r'^[\w]+$', s) or s.startswith('(') else '(%s)' % s

    def load(self, w, addr, signed=True):
        t = TYPES[w]
        if addr.kind == 'frame':
            return E(self.var(addr.off, w), 'v', t=t)
        return E(self.field(w, addr), 'v', t=t)

    def target(self, w, addr, e):
        if getattr(e, 'iscall', False) and addr.kind not in ('frame', 'sp', 'sum') and addr.n < e.n:
            self.structs['o0_' + w] = (0, TYPES[w])
            return '((struct o0_%s *)%s)->f' % (w, self.ptr(addr))
        return self.field(w, addr)

    def store(self, w, addr, e):
        if getattr(e, 'iscall', False) and w != 'l' and e.fn:
            self.rtypes[e.fn] = TYPES[w.upper() if self.opts.get('urt', True) else w]
        if getattr(e, 'iscall', False) and addr.kind not in ('frame', 'sp'):
            b_ = addr.base if addr.kind == 'sum' else addr
            if b_.n < e.n and addr.kind != 'sum':
                self.lines.append('%s = %s;' % (self.target(w, addr, e), self.val(e)))
                return
        if e.kind == 'sum' and e.off in (1, -1) and addr.kind != 'sp' and self.opts.get('postinc', True):
            lv = self.var(addr.off, w) if addr.kind == 'frame' else self.field(w, addr)
            keep = [r for r, x in self.regs.items() if x is e.base]
            if e.base.s == lv and keep:
                pe = E('%s%s' % (lv if re.match(r'^\w+$', lv) else '(%s)' % lv, '++' if e.off > 0 else '--'), t=e.base.t)
                for r in keep:
                    self.regs[r] = pe
                return
        if addr.kind == 'sp':
            if w != 'l':
                raise Skip('narrow stack arg')
            self.outargs[addr.off] = self.val(e)
        elif addr.kind == 'frame' and addr.off == self.retslot:
            self.lines.append(('ret', self.val(e)))
        elif addr.kind == 'frame':
            self.lines.append('%s = %s;' % (self.var(addr.off, w), self.val(e)))
            self.last_store = (len(self.lines), E.seq, e)
        else:
            b_ = addr.base if addr.kind == 'sum' else addr
            ls = getattr(self, 'last_store', None)
            if ls and ls[0] == len(self.lines) and e.kind == 'k' and ls[2].kind == 'k' and ls[2].off == e.off and \
                    b_.n0 < ls[1] and self.opts.get('chain', True):
                self.lines[-1] = '%s = (%s);' % (self.field(w, addr), self.lines[-1][:-1])
                return
            self.lines.append('%s = %s;' % (self.field(w, addr), self.val(e)))

    def addr(self, op, w=None):
        m = re.match(r'@\((\d+),(r\d+)\)$', op)
        if m:
            base = self.rd(m.group(2)) if m.group(2) != 'r14' else E('fp', 'frame', 0)
            if base.kind == 'sum' and base.off < 0 < int(m.group(1)) and base.base.kind not in ('frame', 'sp') and \
                    self.opts.get('negbase', True):
                base = E('(%s - %d)' % (self.val(base.base), -base.off))
            elif base.kind == 'sum' and base.off > 0 and base.base.kind not in ('frame', 'sp') and self.opts.get('sumbase'):
                base = E('(%s + %d)' % (self.val(base.base), base.off))
            return self.addk(base, int(m.group(1)))
        m = re.match(r'@(r\d+)$', op)
        if m:
            if m.group(1) == 'r14':
                return E('fp', 'frame', 0)
            e = self.rd(m.group(1))
            if w == 'l' and e.kind == 'sum' and 0 < e.off <= 60 and e.off % 4 == 0 and e.base.kind != 'frame' \
                    and self.opts.get('intadd', True):
                return E('(%s + %d)' % (self.val(e.base), e.off))
            return e
        m = re.match(r'@\(r0,(r\d+)\)$', op)
        if m:
            b = self.rd(m.group(1)) if m.group(1) != 'r14' else E('fp', 'frame', 0)
            r0 = self.rd('r0')
            if r0.kind == 'k':
                return self.addk(b, r0.off)
            if b.kind == 'frame':
                raise Skip('frame index')
            return E('(%s + %s)' % (self.val(r0), self.val(b)))
        raise Skip('addr %s' % op)

    def setr(self, r, e):
        if r in ('r15', 'r14'):
            raise Skip('sp write')
        if self.rmin is not None:
            e.n0 = min(e.n0, self.rmin)
        self.regs[r] = e
        self.unread.add(r)

    def callargs(self):
        n = max([int(r[1:]) - 3 for r in self.unread if r in ('r4', 'r5', 'r6', 'r7')] or [0])
        return [self.val(self.rd('r%d' % (4 + k))) for k in range(n)]

    def rosym(self, e):
        m = re.match(r'^\(int\)s_([0-9a-f]{8})$', e.s)
        if m:
            return int(m.group(1), 16)
        if e.kind == 'k' and 0x08110000 <= e.off < 0x08180000:
            return e.off
        return None

    def strcopy(self, i):
        m = re.match(r'@(?:\((\d+),)?(r\d+)\)?$', self.body[i][2][0])
        if not m or m.group(2) not in self.regs or self.rosym(self.regs[m.group(2)]) is None:
            return None
        src = self.rosym(self.regs[m.group(2)])
        st = {'r14': ('d', 0)}
        for r, e in self.regs.items():
            if e.kind == 'frame':
                st[r] = ('d', e.off)
            elif self.rosym(e) == src:
                st[r] = ('s', 0)
        copies = []
        j = i
        while j < len(self.body):
            ad, mn, ops, v = self.body[j]
            if j > i and ad in self.labels:
                break
            mm = re.match(r'@(?:\((\d+),)?(r\d+)\)?$', ops[0]) if ops else None
            md = re.match(r'@(?:\((\d+),)?(r\d+)\)?$', ops[1]) if len(ops) > 1 else None
            if mn in ('mov.l', 'mov.w', 'mov.b') and mm and st.get(mm.group(2), ('',))[0] == 's':
                st[ops[1]] = ('v', st[mm.group(2)][1] + int(mm.group(1) or 0), SIZES[mn[-1]])
            elif mn in ('mov.l', 'mov.w', 'mov.b') and md and st.get(md.group(2), ('',))[0] == 'd' and \
                    st.get(ops[0], ('',))[0] == 'v' and st[ops[0]][2] == SIZES[mn[-1]]:
                copies.append((st[md.group(2)][1] + int(md.group(1) or 0), st[ops[0]][1], st[ops[0]][2]))
                last = j + 1
            elif mn == 'mov' and ops[0] in st and st[ops[0]][0] in 'sd':
                st[ops[1]] = st[ops[0]]
            elif mn == 'add' and ops[0].startswith('#') and ops[1] in st and st[ops[1]][0] in 'sd':
                st[ops[1]] = (st[ops[1]][0], st[ops[1]][1] + int(ops[0][1:]))
            else:
                break
            j += 1
        if not copies:
            return None
        j = last
        delta = copies[0][0] - copies[0][1]
        n = max(c[1] + c[2] for c in copies)
        cover = set()
        for d_, s_, z in copies:
            if d_ - s_ != delta:
                return None
            cover |= set(range(s_, s_ + z))
        import funcheck
        b = funcheck.binary('SSSProcess')
        fo = b.off(src)
        data = b.data[fo:fo + n]
        if cover != set(range(n)) or len(copies) < 1 or not data.endswith(b'\0') or b'\0' in data[:-1] or \
                any(c < 32 or c > 126 for c in data[:-1]) or delta < 0:
            return None
        txt = data[:-1].decode().replace('\\', '\\\\').replace('"', '\\"')
        self.strinit[delta] = (n, txt)
        self.rodata.append((src, n))
        self.lines.append(('init', delta))
        for r in list(self.regs):
            if r != 'r14' and r in st:
                self.regs.pop(r)
                self.unread.discard(r)
        return j

    def order(self, *es):
        return sorted(es, key=lambda e: e.n0 if self.opts.get('order0', True) else e.n)

    def step(self, i):
        ad, mn, ops, v = self.body[i]
        self.rmin = None
        R = self.regs
        g = lambda r: self.val(self.rd(r))
        if mn.startswith('mov.') and ops[0].startswith('@') and self.opts.get('strinit', True):
            j = self.strcopy(i)
            if j is not None:
                return j
        if mn == 'mov' and ops[0].startswith('#'):
            self.setr(ops[1], num(int(ops[0][1:])))
        elif mn == 'mov' and ops[0] == 'r14':
            self.setr(ops[1], E('fp', 'frame', 0))
        elif mn == 'mov':
            self.setr(ops[1], self.rd(ops[0]))
        elif mn in ('mov.l', 'mov.w') and ops[0].startswith('0x'):
            if mn == 'mov.w':
                vv = v if v < 0x8000 else v - 0x10000
                self.setr(ops[1], num(vv))
            else:
                pa = int(ops[0], 16)
                s = self.pool.get(pa)
                if s is None:
                    raise Skip('pool %x' % pa)
                if s.startswith('0x'):
                    vv = int(s, 16)
                    self.setr(ops[1], num(vv if vv < 0x80000000 else vv - 0x100000000))
                elif s.startswith('FUN_'):
                    self.funcs.add(s)
                    self.setr(ops[1], E(s, 'fn'))
                else:
                    self.externs[s] = 1
                    self.setr(ops[1], E('(int)%s' % s, 'v'))
        elif mn.startswith('mov.') and ops[0].startswith('@') and not ops[0].endswith('+'):
            w = mn[-1]
            if ops[0].startswith('@-'):
                raise Skip('predec')
            a_ = self.addr(ops[0], w)
            nx = self.body[i + 1] if i + 1 < len(self.body) else None
            if w in 'bw' and nx and nx[1] == 'extu.' + w and nx[2] == [ops[1], ops[1]] and nx[0] not in self.labels:
                self.setr(ops[1], self.load(w.upper(), a_))
                return i + 2
            self.setr(ops[1], self.load(w, a_))
        elif mn.startswith('mov.') and ops[1].startswith('@') and not ops[1].startswith('@-'):
            w = mn[-1]
            nx = self.body[i + 1] if i + 1 < len(self.body) else None
            base = re.sub(r'^@\((?:\d+,)?(r\d+)\)$|^@(r\d+)$', r'\1\2', ops[1])
            if nx and nx[1] == mn and nx[2][0] == ops[1] and nx[0] not in self.labels and base not in ('r14', 'r0') \
                    and nx[2][1] != base and self.opts.get('chain', True):
                val = self.rd(ops[0])
                a_ = self.addr(ops[1], w)
                self.setr(nx[2][1], E('(%s = %s)' % (self.target(w, a_, val), self.val(val))))
                return i + 2
            if nx and nx[1].startswith('mov.') and nx[2][0] == ops[0] and nx[2][1].startswith('@') and \
                    not nx[2][1].startswith('@-') and nx[0] not in self.labels and self.opts.get('chain', True):
                val = self.rd(ops[0])
                a1 = self.addr(ops[1], w)
                if a1.kind in ('frame', 'sum', 'v') and not (a1.kind == 'frame' and a1.off == self.retslot) and \
                        not getattr(val, 'iscall', False):
                    lhs = self.var(a1.off, w) if a1.kind == 'frame' else self.field(w, a1)
                    self.store(nx[1][-1], self.addr(nx[2][1], nx[1][-1]), E('(%s = %s)' % (lhs, self.val(val))))
                    return i + 2
                self.store(w, a1, val)
                return i + 1
            self.store(w, self.addr(ops[1], w), self.rd(ops[0]))
        elif mn == 'add' and ops[1] == 'r15' and ops[0].startswith('#-'):
            self.outargs = {}
            self.regs['r15'] = E('sp', 'sp', 0)
        elif mn == 'add' and ops[1] == 'r15' and ops[0].startswith('#'):
            self.regs.pop('r15', None)
        elif mn == 'add' and ops[0].startswith('#'):
            b = self.rd(ops[1])
            if b.kind == 'frame' and b.off and self.opts.get('fadd', True) and b.off < 64:
                self.addr_taken.add(b.off)
                self.setr(ops[1], E('((int)&v%d + %s)' % (b.off, ops[0][1:])))
            else:
                self.setr(ops[1], self.addk(b, int(ops[0][1:])))
        elif mn == 'add' and ops[0] == ops[1]:
            x = self.rd(ops[0])
            e_ = E('(%s * 2)' % self.val(x))
            e_.scale = (2, x)
            self.setr(ops[1], e_)
        elif mn == 'add':
            x, y = self.rd(ops[1]), self.rd(ops[0])
            if x.kind == 'k':
                self.setr(ops[1], self.addk(y, x.off))
            elif y.kind == 'k':
                self.setr(ops[1], self.addk(x, y.off))
            else:
                x, y = self.order(x, y)
                sc = [e for e in (x, y) if getattr(e, 'scale', None)]
                if len(sc) == 1 and self.opts.get('ptrarith', True) and sc[0].scale[0] > 0:
                    b_ = x if y is sc[0] else y
                    k_, idx = sc[0].scale
                    el = abs(k_)
                    tn = {4: 'int', 2: 'short', 1: 'char'}.get(el)
                    if tn is None:
                        tn = 'struct s%d' % el
                        self.structs['s%d' % el] = ('arr', el)
                    self.setr(ops[1], E('(int)((%s *)%s %s %s)' % (tn, self.ptr(b_), '-' if k_ < 0 else '+', self.val(idx))))
                elif self.opts.get('padd'):
                    self.setr(ops[1], E('(int)((char *)%s + %s)' % (self.ptr(x), self.val(y))))
                else:
                    self.setr(ops[1], E('(%s + %s)' % (self.val(x), self.val(y))))
        elif mn == 'sub':
            x = self.rd(ops[1])
            if x.kind == 'k' and x.off == 0:
                self.setr(ops[1], E('(%s * -1)' % g(ops[0])))
            else:
                self.setr(ops[1], E('(%s - %s)' % (self.val(x), g(ops[0]))))
        elif mn in ('and', 'or', 'xor'):
            op = {'and': '&', 'or': '|', 'xor': '^'}[mn]
            if ops[0].startswith('#'):
                self.setr(ops[1], E('(%s %s %d)' % (g(ops[1]), op, int(ops[0][1:]))))
            else:
                x, y = self.order(self.rd(ops[1]), self.rd(ops[0]))
                self.setr(ops[1], E('(%s %s %s)' % (self.val(x), op, self.val(y))))
        elif mn in ('shll', 'shll2', 'shll8', 'shll16', 'shar', 'shlr', 'shlr2', 'shlr8', 'shlr16'):
            n = {'shll': 1, 'shll2': 2, 'shll8': 8, 'shll16': 16, 'shar': 1, 'shlr': 1, 'shlr2': 2, 'shlr8': 8,
                 'shlr16': 16}[mn]
            x = g(ops[0])
            if mn.startswith('shll'):
                e_ = E('(%s << %d)' % (x, n))
                e_.scale = (1 << n, self.regs[ops[0]])
                self.setr(ops[0], e_)
            elif mn == 'shar':
                self.setr(ops[0], E('(%s >> %d)' % (x, n)))
            else:
                self.setr(ops[0], E('(int)((unsigned)%s >> %d)' % (x, n)))
        elif mn in ('shad', 'shld'):
            c = self.rd(ops[0])
            x = g(ops[1])
            if c.kind == 'k' and c.off < 0:
                if mn == 'shad':
                    self.setr(ops[1], E('(%s >> %d)' % (x, -c.off)))
                else:
                    self.setr(ops[1], E('(int)((unsigned)%s >> %d)' % (x, -c.off)))
            elif c.kind == 'k':
                self.setr(ops[1], E('(%s * %d)' % (x, 1 << c.off) if self.opts.get('shmul', True) else '(%s << %d)' % (x, c.off)))
            else:
                if c.s.startswith('(-'):
                    raise Skip('var shift right')
                self.setr(ops[1], E('(%s << %s)' % (x, c.s)))
        elif mn == 'neg':
            x = self.rd(ops[0])
            self.setr(ops[1], E('(-%s)' % self.val(x)))
        elif mn == 'not':
            self.setr(ops[1], E('(~%s)' % g(ops[0])))
        elif mn in ('extu.b', 'extu.w', 'exts.b', 'exts.w'):
            t = {'extu.b': 'unsigned char', 'extu.w': 'unsigned short', 'exts.b': 'signed char', 'exts.w': 'short'}[mn]
            self.setr(ops[1], E('(int)(%s)%s' % (t, g(ops[0]))))
        elif mn == 'mul.l':
            x, y = self.order(self.rd(ops[1]), self.rd(ops[0]))
            self.macl = E('(%s * %s)' % (self.val(x), self.val(y)))
            k_ = [e for e in (x, y) if e.kind == 'k']
            if len(k_) == 1:
                self.macl.scale = (k_[0].off, x if y is k_[0] else y)
        elif mn == 'sts' and ops[0] == 'macl':
            self.setr(ops[1], self.macl)
        elif mn == 'tst':
            if ops[0].startswith('#'):
                self.T = ('(%s & %d) == 0' % (g(ops[1]), int(ops[0][1:])), '(%s & %d) != 0' % (g(ops[1]), int(ops[0][1:])))
            elif ops[0] == ops[1]:
                x = g(ops[0])
                self.T = ('%s == 0' % x, '%s != 0' % x)
            else:
                x = '(%s & %s)' % (g(ops[1]), g(ops[0]))
                self.T = ('%s == 0' % x, '%s != 0' % x)
        elif mn.startswith('cmp/'):
            c = mn[4:]
            if c in ('pz', 'pl'):
                x = g(ops[0])
                self.T = (('%s >= 0' % x, '%s < 0' % x) if c == 'pz' else ('%s > 0' % x, '%s <= 0' % x))
            else:
                if ops[0].startswith('#'):
                    m_, n_ = str(int(ops[0][1:])), g(ops[1])
                else:
                    m_, n_ = g(ops[0]), g(ops[1])
                if c in ('hi', 'hs'):
                    m_, n_ = '(unsigned)%s' % m_, '(unsigned)%s' % n_
                op, nop = {'eq': ('==', '!='), 'gt': ('>', '<='), 'ge': ('>=', '<'), 'hi': ('>', '<='),
                           'hs': ('>=', '<')}[c]
                self.T = ('%s %s %s' % (n_, op, m_), '%s %s %s' % (n_, nop, m_))
        elif mn == 'movt':
            if not self.T:
                raise Skip('movt')
            self.setr(ops[0], E('(%s)' % self.T[0]))
        elif mn in ('bt', 'bf'):
            if not self.T:
                raise Skip('branch without T')
            tgt = int(ops[0], 16)
            cond = self.T[0] if mn == 'bt' else self.T[1]
            nxt = self.body[i + 1] if i + 1 < len(self.body) else None
            if nxt and nxt[1] == 'bra' and i + 3 <= len(self.body) and self.body[i + 2][1] == 'nop' and \
                    (i + 3 < len(self.body) and self.body[i + 3][0] == tgt) and nxt[0] not in self.labels:
                cond = self.T[1] if mn == 'bt' else self.T[0]
                if self.opts.get('relax') and int(nxt[2][0], 16) != self.epi:
                    self.lines.append(('cj', cond, self.T[0] if mn == 'bt' else self.T[1], int(nxt[2][0], 16)))
                    self.T = None
                    return i + 3
                gt = self.goto(int(nxt[2][0], 16))
                self.lines.append(('fj', cond, gt))
                self.T = None
                return i + 3
            self.lines.append(('cj', cond, self.T[1] if mn == 'bt' else self.T[0], tgt))
            self.T = None
        elif mn == 'bra':
            tgt = int(ops[0], 16)
            if self.body[i + 1][1] != 'nop':
                raise Skip('bra slot')
            if not (tgt == self.epi and self.lines and isinstance(self.lines[-1], tuple) and self.lines[-1][0] == 'ret'):
                self.lines.append(self.goto(tgt, 'r0' in self.regs))
            self.regs = {'r14': E('fp', 'frame', 0)}
            return i + 2
        elif mn == 'jsr':
            f = self.rd(ops[0].lstrip('@'))
            if self.body[i + 1][1] != 'nop':
                raise Skip('jsr slot')
            if f.kind != 'fn':
                fs = '((int (*)())%s)' % self.val(f)
            else:
                fs = f.s
            args = self.callargs()
            if getattr(self, 'outargs', None):
                if len(args) != 4 or sorted(self.outargs) != list(range(0, 4 * len(self.outargs), 4)):
                    raise Skip('stack args')
                args += [self.outargs[k] for k in sorted(self.outargs)]
                self.outargs = {}
            call = '%s(%s)' % (fs, ', '.join(args))
            self.unread = set()
            for r in ('r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7', 'r0'):
                if r in self.regs and self.regs[r].kind == 'sp':
                    continue
                self.regs.pop(r, None)
            if self.r0_used(i + 2):
                ce = E(call, 'v')
                ce.fn = f.s if f.kind == 'fn' else None
                ce.iscall = True
                self.regs['r0'] = ce
            else:
                self.lines.append(call + ';')
            return i + 2
        elif mn == 'nop':
            pass
        else:
            raise Skip('insn %s %s' % (mn, ops))
        return i + 1

    def r0_used(self, j):
        while j < len(self.body):
            ad, mn, ops, v = self.body[j]
            if ad in self.labels:
                return False
            reads = ops[:-1] if mn.startswith('mov') or mn in ('add', 'sub', 'and', 'or', 'xor') else ops
            if mn.startswith('mov') and ops[-1].startswith('@'):
                reads = ops
            if any('r0' == re.sub(r'[@()+\-]', '', o).split(',')[-1] or re.search(r'\br0\b', o) for o in reads):
                return True
            if mn in ('add', 'sub', 'and', 'or', 'xor', 'cmp/eq', 'tst') and ops[-1] == 'r0':
                return True
            if ops and ops[-1] == 'r0':
                return False
            if mn in ('jsr', 'bra', 'bt', 'bf'):
                return False
            j += 1
        return False

    def addk(self, b, k):
        if b.kind == 'sp':
            return E('sp', 'sp', b.off + k)
        if b.kind == 'frame':
            return E('fp', 'frame', b.off + k)
        if b.kind == 'k':
            return num(b.off + k)
        if b.kind == 'sum':
            if b.off + k == 0:
                return b.base
            return E('', 'sum', b.off + k, base=b.base)
        if k == 0:
            return b
        return E('', 'sum', k, base=b)

    def goto(self, tgt, ret=False):
        if tgt == self.epi:
            if ret:
                self.ret_void = False
                return 'return %s;' % self.val(self.regs['r0'])
            return 'return;'
        return ('g', tgt)

    def ternary(self, items):
        def refs(v, skip):
            return sum(len(re.findall(r'\b%s\b' % v, repr(x))) for k, x in enumerate(items) if k not in skip)

        def labref(l, skip):
            return any(self.tgt(x) == l for k, x in enumerate(items) if k not in skip)
        i = 0
        while i + 6 < len(items):
            w = items[i:i + 8]
            m0 = re.match(r'^(v\d+) = (.*);$', w[0][1]) if w[0][0] == 's' else None
            k = 1 if m0 else 0
            if m0 and w[1][0] != 'cj':
                m0, k = None, 0
            w = items[i + k:i + k + 7]
            if len(w) < 7 or w[0][0] != 'cj' or [x[0] for x in w[1:]] != ['s', 'g', 'L', 's', 'L', 's']:
                i += 1
                continue
            mt = re.match(r'^(v\d+) = (.*);$', w[1][1])
            me = re.match(r'^(v\d+) = (.*);$', w[4][1])
            if not (mt and me and mt.group(1) == me.group(1) and w[3][1] == w[0][3] and w[5][1] == w[2][1]):
                i += 1
                continue
            vt = mt.group(1)
            last = w[6][1]
            span = set(range(i, i + k + 7))
            if not last.endswith(' = %s;' % vt) or refs(vt, span) or labref(w[3][1], span) or labref(w[5][1], span):
                i += 1
                continue
            lhs = last[:-len(' = %s;' % vt)]
            if m0:
                va = m0.group(1)
                if len(re.findall(r'\b%s\b' % va, lhs)) != 1 or refs(va, span):
                    i += 1
                    continue
                lhs = re.sub(r'\b%s\b' % va, '(%s)' % m0.group(2) if not re.match(r'^\w+$', m0.group(2)) else m0.group(2), lhs)
                self.notemp.add(int(va[1:]))
            self.notemp.add(int(vt[1:]))
            items[i:i + k + 7] = [('s', '%s = %s ? %s : %s;' % (lhs, w[0][2], mt.group(2), me.group(2)))]
            i += 1
        return items

    def switches(self, items):
        items = [('cj', x[1], '!(%s)' % x[1], x[2][1], 'fj') if x[0] == 'fj' and isinstance(x[2], tuple) else x for x in items]
        items = self.switches1(items)
        return [('fj', x[1], ('g', x[3])) if x[0] == 'cj' and len(x) == 5 else x for x in items]

    def switches1(self, items):
        V = r'v\d+'
        i = 0
        while i < len(items):
            it = items[i]
            if it[0] != 'cj':
                i += 1
                continue
            m = re.match(r'^\(?(?:\(unsigned\))?(v\d+)\)? (==|!=|>|<=|>=|<) (?:\(unsigned\))?(-?\d+)$', it[1])
            if not m:
                i += 1
                continue
            vt = m.group(1)
            vb = None
            j = i
            while j < len(items):
                x = items[j]
                if x[0] == 'cj':
                    names = set(re.findall(V, x[1]))
                    if not names <= {vt, vb} or re.search(r'\bv\d+\s*[-+*]', x[1]):
                        break
                elif x[0] == 's' and vb is None and re.match(r'^(v\d+) = \(1 << %s\);$' % vt, x[1]):
                    vb = re.match(r'^(v\d+)', x[1]).group(1)
                elif x[0] not in ('g', 'L'):
                    break
                j += 1
            disp = items[i:j]
            while disp and disp[-1][0] == 'L':
                disp.pop()
            if not disp or sum(1 for x in disp if x[0] == 'cj') < 2:
                i += 1
                continue
            fall = None
            if disp[-1][0] != 'g':
                nx_ = items[i + len(disp)] if i + len(disp) < len(items) else None
                if not nx_ or nx_[0] != 'L':
                    i += 1
                    continue
                fall = nx_[1]
                disp = disp + [('g', fall)]
            labels = {x[1]: k for k, x in enumerate(disp) if x[0] == 'L'}
            consts = [int(c) for x in disp if x[0] == 'cj' for c in re.findall(r'(?<![\w&])(-?\d+)\)?$', x[1])]
            if not consts:
                i += 1
                continue

            def run(val):
                env = {vt: val}
                if vb:
                    env[vb] = (1 << val) if 0 <= val < 32 else 0
                k = 0
                for _ in range(200):
                    x = disp[k]
                    if x[0] == 'cj':
                        c = re.sub(r'\(unsigned\)(v\d+|-?\d+)', r'((\1) & 0xffffffff)', x[1])
                        c = c.replace('&&', ' and ').replace('||', ' or ')
                        if eval(c, {}, env):
                            if x[3] in labels:
                                k = labels[x[3]]
                                continue
                            return x[3]
                    elif x[0] == 'g':
                        if x[1] in labels:
                            k = labels[x[1]]
                            continue
                        return x[1]
                    k += 1
                raise Skip('switch loop')
            if vb:
                bm = re.match(r'^\(?\(unsigned\)(v\d+)\)? > \(unsigned\)(\d+)$', disp[0][1])
                if not bm:
                    i += 1
                    continue
                rng = range(0, int(bm.group(2)) + 1)
            else:
                rng = range(min(consts) - 1, max(consts) + 2)
            dflt = run(max(consts) + 1000)
            if run(min(consts) - 1000) != dflt:
                raise Skip('switch default')
            cases = {}
            for val in rng:
                t = run(val)
                if t != dflt:
                    cases.setdefault(t, []).append(val)
            k_after = i + len(disp) - (1 if fall is not None else 0)
            rest = items[k_after:]
            addrs = [x[1] for x in rest if x[0] == 'L']
            body_labels = set(cases)
            if not body_labels <= set(addrs):
                raise Skip('switch labels')
            last_case = max(body_labels)
            end, has_default = dflt, False
            if dflt in addrs and self.opts.get('swend', True):
                kd = rest.index(('L', dflt))
                beyond = [self.tgt(x) for x in rest[:kd] if self.tgt(x) is not None and self.tgt(x) > dflt and
                          ('L', self.tgt(x)) in rest]
                if beyond:
                    end, has_default = min(beyond), True
            elif dflt in addrs and dflt <= max(addrs) and any(x[0] == 'g' and x[1] > max(body_labels | {dflt}) for x in rest):
                end = min(x[1] for x in rest if x[0] == 'g' and x[1] > max(body_labels | {dflt}) and ('L', x[1]) in rest)
                has_default = True
            if ('L', end) not in rest:
                raise Skip('switch end')
            ke = rest.index(('L', end))
            body = rest[:ke]
            first = min(k for k, x in enumerate(body) if x[0] == 'L' and (x[1] in body_labels or (has_default and x[1] == dflt)))
            if any(x[0] not in ('L',) for x in body[:first]):
                raise Skip('switch prebody')
            expr = vt
            start = i
            if i > 0 and items[i - 1][0] == 's' and items[i - 1][1].startswith(vt + ' = ') and \
                    not any(vt in str(x) for x in body + items[k_after + ke:]):
                expr = items[i - 1][1][len(vt) + 3:-1]
                start = i - 1
                self.notemp.add(int(vt[1:]))
            if vb:
                self.notemp.add(int(vb[1:]))
            if any(x[0] == 'cj' and '(unsigned)' in x[1] for x in disp) and not vb:
                expr = '(unsigned)%s' % expr
            sw = ('switch', expr, cases, dflt if has_default else None, end, self.switches1(body))
            items[start:k_after + ke] = [sw]
            i = start + 1
        return items

    def build(self, items, end=None, exit=None):
        items = list(items)
        changed = True
        while changed:
            changed = False
            for i in range(len(items) - 1):
                a_, b_ = items[i], items[i + 1]
                if a_[0] == 'cj' and b_[0] == 'cj' and a_[3] == b_[3]:
                    items[i:i + 2] = [('cj', '(%s) || (%s)' % (a_[1], b_[1]), '(%s) && (%s)' % (a_[2], b_[2]), a_[3])]
                    changed = True
                    break
                if a_[0] == 'cj' and b_[0] == 'cj' and i + 2 < len(items) and items[i + 2] == ('L', a_[3]) and \
                        not any(x[0] in ('g', 'fj', 'cj') and self.tgt(x) == a_[3] for k, x in enumerate(items) if k != i):
                    items[i:i + 3] = [('cj', '(%s) && (%s)' % (a_[2], b_[1]), '(%s) || (%s)' % (a_[1], b_[2]), b_[3])]
                    changed = True
                    break
        i = 0
        while i < len(items):
            it = items[i]
            if it[0] == 'cj' and it[3] < self.addr_of(items, i):
                j = next((k for k in range(i) if items[k] == ('L', it[3])), None)
                if j is not None:
                    items[j:i + 1] = [('do', items[j:i], it[1])]
                    i = j
            i += 1
        out = []
        i = 0
        while i < len(items):
            it = items[i]
            if it[0] == 'cj':
                tgt = it[3]
                j = next((k for k in range(i + 1, len(items)) if items[k] == ('L', tgt)), None)
                if j is None and self.opts.get('thread', True) and (
                        tgt == exit or (items[-1][0] == 'g' and items[-1][1] == tgt and len(items) - 1 > i)):
                    self.syn = getattr(self, 'syn', 1 << 41) + 1
                    if tgt == exit:
                        items.append(('L', self.syn))
                    else:
                        items.insert(len(items) - 1, ('L', self.syn))
                    for m in range(i, len(items)):
                        if items[m][0] == 'cj' and items[m][3] == tgt:
                            items[m] = items[m][:3] + (self.syn,)
                    it = items[i]
                    tgt = self.syn
                    j = next(k for k in range(i + 1, len(items)) if items[k] == ('L', tgt))
                if j is None and tgt == end:
                    out.append(('if', it[2], self.build(items[i + 1:], end), None))
                    break
                if j is None:
                    raise Skip('cross')
                region = items[i + 1:j]
                if region and region[-1][0] == 'g' and region[-1][1] > tgt:
                    y = region[-1][1]
                    k = next((m for m in range(j + 1, len(items)) if items[m] == ('L', y)), None)
                    if k is not None:
                        out.append(('if', it[2], self.build(region[:-1], tgt, y), self.build(items[j:k], y)))
                        i = k
                        continue
                out.append(('if', it[2], self.build(region, tgt, exit if j == len(items) - 1 else None), None))
                i = j
                continue
            if it[0] == 'switch':
                body = [('s', 'break;') if x[0] == 'g' and x[1] == it[4] else x for x in it[5]]
                body = [('fj', x[1], 'break;') if x[0] == 'fj' and isinstance(x[2], tuple) and x[2][1] == it[4] else x
                        for x in body]
                out.append(('switch', it[1], it[2], it[3], it[4], self.build(body, it[4])))
            elif it[0] == 'do':
                out.append(('do', self.build(it[1]), it[2]))
            else:
                out.append(it)
            i += 1
        return out

    def truthval(self, items):
        out = []
        i = 0
        while i < len(items):
            it = items[i]
            if it[0] == 'ret' and it[1] == '0' and i + 1 < len(items) and items[i + 1][0] == 'if' and \
                    items[i + 1][3] is None and items[i + 1][2] == [('ret', '1')]:
                out.append(('ret', items[i + 1][1]))
                i += 2
                continue
            if it[0] == 'if':
                it = ('if', it[1], self.truthval(it[2]), self.truthval(it[3]) if it[3] is not None else None)
            elif it[0] == 'do':
                it = ('do', self.truthval(it[1]), it[2])
            elif it[0] == 'switch':
                it = it[:5] + (self.truthval(it[5]),)
            out.append(it)
            i += 1
        return out

    def tgt(self, x):
        if x[0] == 'g':
            return x[1]
        if x[0] == 'cj':
            return x[3]
        if x[0] == 'fj' and isinstance(x[2], tuple):
            return x[2][1]
        return None

    def addr_of(self, items, i):
        for k in range(i, -1, -1):
            if items[k][0] == 'L':
                return 1 << 40
        return 1 << 40

    def refs(self, items, acc):
        for it in items:
            if it[0] == 'g':
                acc.add(it[1])
            elif it[0] == 'fj' and it[2][0] == 'g':
                acc.add(it[2][1])
            elif it[0] == 'if':
                self.refs(it[2], acc)
                if it[3]:
                    self.refs(it[3], acc)
            elif it[0] == 'do':
                self.refs(it[1], acc)
            elif it[0] == 'switch':
                self.refs(it[5], acc)
            elif it[0] == 'block':
                self.refs(it[1], acc)
        return acc

    def render(self, items, ind, used):
        p = '    ' * ind
        out = []
        for it in items:
            k = it[0]
            if k == 's':
                out.append(p + it[1])
            elif k == 'L':
                if it[1] in used:
                    out.append('L%x:' % it[1])
                sw = self.cursw[-1] if self.cursw else None
                if sw and it[1] in sw[2]:
                    for v_ in sw[2][it[1]]:
                        out.append(p[:-4] + 'case %d:' % v_)
                if sw and it[1] == sw[3]:
                    out.append(p[:-4] + 'default:')
            elif k == 'switch':
                out.append(p + 'switch (%s) {' % it[1])
                self.cursw.append(it)
                out += self.render(it[5], ind + 1, used)
                self.cursw.pop()
                out.append(p + '}')
            elif k == 'g':
                out.append(p + self.gtxt(it))
            elif k == 'fj':
                out.append(p + 'if (%s) %s' % (it[1], self.gtxt(it[2])))
            elif k == 'if':
                out.append(p + 'if (%s) {' % it[1])
                out += self.render(it[2], ind + 1, used)
                if it[3] is not None:
                    out.append(p + '} else {')
                    out += self.render(it[3], ind + 1, used)
                out.append(p + '}')
            elif k == 'do':
                out.append(p + 'do {')
                out += self.render(it[1], ind + 1, used)
                out.append(p + '} while (%s);' % it[2])
            elif k == 'ret':
                out.append(p + 'return %s;' % it[1])
            elif k == 'cj':
                out.append(p + 'if (%s) goto L%x;' % (it[1], it[3]))
            elif k == 'init':
                raise Skip('late init')
            elif k == 'block':
                out.append(p + '{')
                out += [p + '    ' + d for d in self.inner]
                out += self.render(it[1], ind + 1, used)
                out.append(p + '}')
        fixed = []
        for k, l in enumerate(out):
            fixed.append(l)
            if l.endswith(':') and not l.startswith(' ') and (k + 1 == len(out) or out[k + 1].strip() == '}' or
                                                              out[k + 1].strip().startswith('} ')):
                fixed.append(p + ';')
        return fixed

    def gtxt(self, g):
        if isinstance(g, str):
            return g
        return 'goto L%x;' % g[1]

    def pads(self, a, b):
        out = []
        while a < b:
            if a % 2 and b - a >= 1:
                out.append('char pad%d;' % a)
                a += 1
            elif a % 4 and b - a >= 2:
                out.append('short pad%d;' % a)
                a += 2
            elif b - a >= 4 and a % 4 == 0:
                n = (b - a) // 4 * 4
                out.append(('int pad%d;' % a) if n == 4 else ('char pad%d[%d];' % (a, n)))
                a += n
            elif b - a >= 2:
                out.append('short pad%d;' % a)
                a += 2
            else:
                out.append('char pad%d;' % a)
                a += 1
        return out

    def emit(self):
        items = [l if isinstance(l, tuple) else ('s', l) for l in self.lines] + [('L', self.epi)]
        self.topinit = set()
        for it in items:
            if it[0] != 'init':
                break
            self.topinit.add(it[1])
        items = [it for it in items if not (it[0] == 'init' and it[1] in self.topinit)]
        if self.opts.get('ternary', True):
            items = self.ternary(items)
        items = self.switches(items)
        tree = self.build(items)
        tree = self.truthval(tree)
        self.blockk = None
        t = next((k for k, it in enumerate(tree) if it[0] == 'init'), None)
        if t is not None:
            n = t
            while n < len(tree) and tree[n][0] == 'init':
                self.topinit.add(tree[n][1])
                n += 1
            self.blockk = tree[t][1]
            tree = tree[:t] + [('block', tree[n:])]
        if 'init' in repr([x for x in tree if x[0] != 'block']) or ("('init'," in repr(tree[-1:]) and t is None):
            raise Skip('late init')
        used = self.refs(tree, set())
        nparams = len(self.params)
        pslots = {k for r, k, w in self.params}
        decl = []
        offs = sorted(self.slots)
        top = self.frame
        if self.retslot is not None:
            self.notemp.add(self.retslot)
        allk = sorted(set(offs) | self.addr_taken | self.notemp | self.topinit)
        sbase = top + 8 + 4 * len(self.saved)
        stack = [k for k in allk if k >= sbase]
        allk = [k for k in allk if k < sbase]
        sparams = []
        if stack:
            if len(self.params) != 4 or any((k - sbase) % 4 for k in stack):
                raise Skip('stack params')
            for k in range(sbase, max(stack) + 4, 4):
                ws = self.slots.get(k, {'l'})
                if len(ws) != 1:
                    raise Skip('stack param type')
                sparams.append('%s v%d' % (TYPES[list(ws)[0]], k))
        self.ptypes = {}
        cover = 0
        for r, k, w in self.params:
            cover = max(cover, k + SIZES[w])
        for idx, k in enumerate(allk):
            nxt = next((x for x in allk if x > k), top)
            ws = set(self.slots.get(k, set()))
            for a_, b_ in (('w', 'W'), ('b', 'B')):
                if a_ in ws and b_ in ws:
                    ws.discard(a_)
            if k in pslots:
                self.ptypes[k] = TYPES[list(ws)[0]] if len(ws) == 1 else None
                continue
            if k in self.notemp:
                cover = max(cover, k + 4)
                continue
            if k in self.topinit:
                if k > (cover + 3) // 4 * 4 and self.opts.get('pad', True):
                    decl += self.pads(cover, k)
                n_, txt = self.strinit[k]
                decl.append('char v%d[%d] = "%s";' % (k, n_, txt))
                cover = k + n_
                continue
            al = {1: 1, 2: 2}.get(SIZES[list(ws)[0]], 4) if len(ws) == 1 else 4
            c2 = (cover + al - 1) // al * al
            if k > c2 and self.opts.get('pad', True):
                decl += self.pads(cover, k)
            if not ws:
                sz = nxt - k
                decl.append({4: 'int v%d;', 2: 'short v%d;', 1: 'char v%d;'}.get(sz, 'char v%%d[%d];' % sz) % k)
                cover = k + sz
            elif len(ws) == 1:
                decl.append('%s v%d;' % (TYPES[list(ws)[0]], k))
                cover = k + SIZES[list(ws)[0]]
            else:
                raise Skip('mixed slot %d' % k)
        if top > (cover + 3) // 4 * 4 and self.opts.get('pad', True):
            decl += self.pads(cover, top)
        if self.blockk is not None:
            kof = lambda d: int(re.search(r'\b(?:v|pad)(\d+)\b', d).group(1))
            self.inner = [d for d in decl if kof(d) >= self.blockk]
            decl = [d for d in decl if kof(d) < self.blockk]
        lines = self.render(tree, 1, used)
        params = ', '.join(['%s v%d' % (self.ptypes.get(k) or TYPES[w], k) for r, k, w in self.params] + sparams) or 'void'
        rt = 'void' if self.ret_void else 'int'
        name = 'FUN_%s' % self.a
        out = []
        for st, (off, t) in sorted(self.structs.items()):
            if off == 'arr':
                out.append('struct %s { char b[%d]; };' % (st, t))
                continue
            out.append(('struct %s { char p[%d]; %s f; };' % (st, off, t)) if off else ('struct %s { %s f; };' % (st, t)))
        text = '\n'.join(lines)
        for s in sorted(self.externs):
            if s in text or any(s in d for d in decl):
                out.append('extern char %s[];' % s)
        for f in sorted(self.funcs):
            if f != name:
                out.append('%s %s();' % (self.rtypes.get(f, 'int'), f))
        out.append('%s f_%s(%s) __asm__("%s");' % (rt, self.a, params, name))
        out.append('%s f_%s(%s)\n{' % (rt, self.a, params))
        for d in decl:
            out.append('    ' + d)
        out += lines
        out.append('}')
        return '\n'.join(out) + '\n'


VARIANTS = [{}, {'retslot': False}, {'padd': True}, {'ptrarith': False}, {'shmul': False}, {'urt': False},
            {'retslot': False, 'padd': True}, {'order0': False}, {'intadd': False}, {'chain': False}, {'fadd': False}, {'swend': False}, {'relax': True}, {'sumbase': True},
            {'relax': True, 'tramp': False}, {'thread': False}, {'relax': True, 'thread': False},
            {'tramp': 'all'}, {'tramp': 'all', 'relax': True}]
HEAD = '/* cflags: -gcc=3.4 -O0 */\n'
PROTO = ('struct ', 'extern ', 'int FUN_', 'short FUN_', 'unsigned short FUN_', 'char FUN_', 'unsigned char FUN_')


def lift(a, work):
    import funcheck
    seen = set()
    first = None
    for k, opts in enumerate(VARIANTS):
        try:
            L = Lifter(a, opts)
            src = L.run()
            ro = L.rodata
            if any(ro[k + 1][0] != (ro[k][0] + ro[k][1] + 3) & ~3 for k in range(len(ro) - 1)):
                raise Skip('rodata gap')
        except Skip as e:
            first = first or 'skip ' + str(e)
            continue
        except Exception as e:
            first = first or 'error %s %s' % (type(e).__name__, e)
            continue
        if src in seen:
            continue
        seen.add(src)
        p = '%s/o0_%s%s.c' % (work, a, '_%d' % k if k else '')
        open(p, 'w').write(HEAD + src)
        x = funcheck.check(p, quiet=True)
        if x is None:
            res = 'cc-error'
        else:
            dd, size, want, okl = x.get('FUN_' + a, (999, 0, 0, False))
            if dd == 0 and okl:
                return 'ok', (src, size, want, ro[0][0] if ro else None)
            res = 'differ %d' % dd
        if first is None:
            first = res
    return first, None


def region(lo, hi, prefix, outdir, work, report):
    import funcheck
    b = funcheck.binary('SSSProcess')
    os.makedirs(work, exist_ok=True)
    starts = b.starts
    mod = [x for x in starts if lo <= x <= hi]
    ordinal = {x: k + 1 for k, x in enumerate(mod)}
    idx = {x: i for i, x in enumerate(starts)}
    ok = {}
    for x in mod:
        a = '%08x' % x
        f = ASM + 'FUN_%s.S' % a
        if not os.path.exists(f) or '@function' not in open(f).read():
            continue
        res, got = lift(a, work)
        if got:
            ok[x] = got
        elif report:
            print('%s %s' % (a, res), file=sys.stderr)
    runs, cur = [], []
    for x in sorted(ok):
        if cur and idx[x] == idx[cur[-1]] + 1 and ok[cur[-1]][1] == ok[cur[-1]][2] and ok[x][3] is None and \
                ok[cur[-1]][3] is None:
            cur.append(x)
        else:
            if cur:
                runs.append(cur)
            cur = [x]
    if cur:
        runs.append(cur)
    os.makedirs(outdir, exist_ok=True)
    for run in runs:
        head, body = [], []
        for x in run:
            src = ok[x][0].replace('f_%08x' % x, '%s_%03d' % (prefix, ordinal[x]))
            for l in src.split('\n'):
                if l.startswith(PROTO) and l.endswith(';') and '__asm__' not in l:
                    if l not in head:
                        head.append(l)
                else:
                    body.append(l)
        last = run[-1]
        src, size, want, ro = ok[last]
        fo = b.off(last) + size
        nopad = size + 2 == want and b.data[fo:fo + 2] == b'\0\0'
        text = '/* asmtree-cflags: -gcc=3.4 -O0%s */\n' % (' -nopad' if nopad else '')
        text += ''.join(l + '\n' for l in head) + '\n'
        out = []
        for l in body:
            if l.endswith('");') and '__asm__' in l:
                out += ['', l, '']
            else:
                out.append(l)
        text += re.sub(r'\n{3,}', '\n\n', '\n'.join(out)).strip('\n') + '\n'
        path = os.path.join(outdir, '%s_%03d.c' % (prefix, ordinal[run[0]]))
        if os.path.exists(path):
            sys.exit('%s exists' % path)
        open(path, 'w').write(text)
        print('%08x %s%s' % (run[0], path, ' .rodata=%08x' % ro if ro else ''))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--region', nargs=4, metavar=('LO', 'HI', 'PREFIX', 'DIR'))
    ap.add_argument('--work', default='out/o0lift')
    ap.add_argument('--report', action='store_true')
    ap.add_argument('--opts', default='')
    ap.add_argument('addr', nargs='*')
    a = ap.parse_args()
    if a.region:
        lo, hi, prefix, outdir = a.region
        region(int(lo, 16), int(hi, 16), prefix, outdir, a.work, a.report)
        return
    opts = dict((k, {'1': True, '0': False}.get(v, v)) for k, v in (o.split('=') for o in a.opts.split(',') if o))
    for x in a.addr:
        try:
            print(Lifter(x, opts).run())
        except Skip as e:
            print('skip %s: %s' % (x, e), file=sys.stderr)


if __name__ == '__main__':
    main()
