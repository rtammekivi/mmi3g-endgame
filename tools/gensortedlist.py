#!/usr/bin/env python3
"""Write the CHBSortedList<T, C>::find instances of an asm tree as C++: the comparator copy (copy constructor or an
empty comparator), the count, `operator[](0)` when the list is not empty and the lower-bound search. --skip names
functions to leave out (the ones clscheck.py reports as differing)."""
import argparse
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import liftstraight as ls

HEAD = ('/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing '
        '-fno-rerun-cse-after-loop */\n')


def norm(i):
    i = re.sub(r'0x[0-9a-f]+', 'X', i)
    i = re.sub(r'#-?\d+', '#N', i)
    return re.sub(r'@\(-?\d+,', '@(D,', i)


FIND_CTOR = ('mov.l r8,@-r15 ; mov r4,r8 ; mov.l r9,@-r15 ; mov.l r10,@-r15 ; mov r5,r10 ; mov.l r14,@-r15 ; '
             'mov r8,r5 ; sts.l pr,@-r15 ; mov.l X,r1 ; add #N,r15 ; mov r15,r14 ; add #N,r5 ; jsr @r1 ; '
             'mov r14,r4 ; mov.l @r8,r9 ; cmp/pl r9 ; bf.s X ; mov #N,r0 ; mov.l X,r0 ; mov r8,r4 ; jsr @r0 ; '
             'mov #N,r5 ; mov r0,r4 ; mov.l X,r0 ; mov r14,r7 ; mov r9,r5 ; jsr @r0 ; mov r10,r6 ; add #N,r14 ; '
             'mov r14,r15 ; lds.l @r15+,pr ; mov.l @r15+,r14 ; mov.l @r15+,r10 ; mov.l @r15+,r9 ; rts ; '
             'mov.l @r15+,r8')
FIND_EMPTY = ('mov.l r8,@-r15 ; mov #N,r0 ; mov.l r9,@-r15 ; mov r5,r9 ; mov.l r14,@-r15 ; sts.l pr,@-r15 ; '
              'mov.l @r4,r8 ; add #N,r15 ; cmp/pl r8 ; bf.s X ; mov r15,r14 ; mov.l X,r0 ; jsr @r0 ; mov #N,r5 ; '
              'mov r0,r4 ; mov.l X,r0 ; mov r14,r7 ; mov r8,r5 ; jsr @r0 ; mov r9,r6 ; add #N,r14 ; mov r14,r15 ; '
              'lds.l @r15+,pr ; mov.l @r15+,r14 ; mov.l @r15+,r9 ; rts ; mov.l @r15+,r8')


def callees(ins, pool):
    out = []
    for i in ins:
        m = re.match(r'mov\.l (0x[0-9a-f]+),r\d+$', i)
        if m:
            out.append(pool[int(m.group(1), 16)])
    return out


def find_ctor(n, ins, pool):
    ctor, at, lb = callees(ins, pool)
    off = int(re.match(r'add #(\d+),r5', ins[11]).group(1))
    t = n[4:]
    return ('struct E%(t)s;\n'
            'struct C%(t)s {\n    C%(t)s(const C%(t)s &compare);\n};\n'
            'struct S%(t)s {\n'
            '    const E%(t)s &at(int i) const __asm__("%(at)s");\n'
            '    int find(const E%(t)s &value) const __asm__("%(n)s");\n'
            '    int m_count;\n    char m_list[%(pad)d];\n    C%(t)s m_compare;\n};\n'
            'int lowerBound%(t)s(const E%(t)s *first, int n, const E%(t)s &value, const C%(t)s &compare) '
            '__asm__("%(lb)s");\n\n'
            'int S%(t)s::find(const E%(t)s &value) const\n{\n'
            '    C%(t)s compare(m_compare);\n    int n = m_count;\n'
            '    return lowerBound%(t)s(n > 0 ? &at(0) : 0, n, value, compare);\n}\n'
            % dict(t=t, at=at, n=n, pad=off - 4, lb=lb),
            '_ZN9C%sC1ERKS_=0x%s' % (t, ctor[-8:]))


def find_empty(n, ins, pool):
    at, lb = callees(ins, pool)
    t = n[4:]
    return ('struct E%(t)s;\n'
            'struct C%(t)s {\n};\n'
            'struct S%(t)s {\n'
            '    const E%(t)s &at(int i) const __asm__("%(at)s");\n'
            '    int find(const E%(t)s &value) const __asm__("%(n)s");\n'
            '    int m_count;\n    C%(t)s m_compare;\n};\n'
            'int lowerBound%(t)s(const E%(t)s *first, int n, const E%(t)s &value, const C%(t)s &compare) '
            '__asm__("%(lb)s");\n\n'
            'int S%(t)s::find(const E%(t)s &value) const\n{\n'
            '    C%(t)s compare(m_compare);\n    int n = m_count;\n'
            '    return lowerBound%(t)s(n > 0 ? &at(0) : 0, n, value, compare);\n}\n'
            % dict(t=t, at=at, n=n, lb=lb), None)


SHAPES = [(FIND_CTOR, find_ctor), (FIND_EMPTY, find_empty)]


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('asm')
    ap.add_argument('out')
    ap.add_argument('--skip', help='file of names to leave out')
    a = ap.parse_args()
    skip = set(open(a.skip).read().split()) if a.skip else set()
    shapes = [(tuple(s.split(' ; ')), f) for s, f in SHAPES]
    parts, syms = [], []
    for seg in sorted(os.listdir(a.asm)):
        d = os.path.join(a.asm, seg)
        if not os.path.isdir(d):
            continue
        for f in sorted(os.listdir(d)):
            if not f.startswith('FUN_'):
                continue
            for name, base, ins, data, pool in ls.functions(os.path.join(d, f)):
                if name in skip:
                    continue
                key = tuple(norm(i) for i in ins)
                for shape, emit in shapes:
                    if key == shape:
                        src, sym = emit(name, ins, pool)
                        parts.append(src)
                        if sym:
                            syms.append(sym)
    with open(a.out, 'w') as f:
        f.write(HEAD)
        if syms:
            f.write('/* asmtree-syms: %s */\n' % ' '.join(syms))
        f.write('\n' + '\n'.join(parts))
    print(a.out, len(parts))


if __name__ == '__main__':
    main()
