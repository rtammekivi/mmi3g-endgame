#!/usr/bin/env python3
"""View constructors on the 08c60388 base: genviewlistctor.py <out.cc> <candidates> [exclude]. Reads the list member
constructors, the header constants and the vptr from the asm, writes the class and keeps what matches. Run in nix develop."""
import re, sys, os, io, contextlib
sys.path.insert(0, 'tools')
import clscheck
SEG = os.environ.get('GEN_ASM', 'out/build-hnav/MMI3GApplication/asm/seg0/')
cand = open(sys.argv[2]).read().split()
done = set(open(sys.argv[3]).read().split()) if len(sys.argv) > 3 else set()
def lines(a):
    t = open(SEG + 'FUN_%s.S' % a).read()
    return [m.group(1).strip() for m in re.finditer(r"\.short 0x[0-9a-f]+\t! [0-9a-f]{8} (.*)", t)]
def gen(a):
    L = lines(a)
    regs = {}
    lists = []
    last_off = None
    st = {}
    vt = None
    phase = 0
    prev = None
    for i in L:
        m = re.match(r'mov\.[lw] 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$', i)
        if m:
            regs[int(m.group(1))] = int(m.group(2), 16)
            if int(m.group(1)) == 1 and phase == 1 and i.startswith('mov.w'):
                last_off = int(m.group(2), 16)
        m2 = re.match(r'mov #(-?\d+),r(\d+)$', i)
        if m2:
            regs[int(m2.group(2))] = int(m2.group(1))
        if i == 'mov.l r1,@r8' and phase == 0:
            vt = regs[1]; phase = 1
        elif i.startswith('jsr @r') and phase == 1:
            r = int(i[6:])
            lists.append((last_off, regs.get(r)))
        elif i.startswith('mov.w 0x') and i.endswith('! e8') and phase == 1:
            phase = 2
        if phase == 2:
            if i == 'mov.w r1,@r2': st['m24'] = regs[1]
            elif i == 'mov.b r1,@r9': st['m424'] = regs[1]
            elif i == 'mov.b r1,@(r0,r8)': st['m425'] = regs[1]
            elif i == 'mov.l r1,@(28,r8)': st['m28'] = regs[1]
        prev = i
    if vt is None or not lists or len(st) != 4 or any(o is None or c is None for o, c in lists):
        return None
    body = []
    syms = ['_ZN3VB%sC2EPv=0x08c60388' % a, '_ZTV2V%s=0x%08x' % (a, vt - 8), '_ZN2V%sC1Ev=0x%s' % (a, a)]
    decl = []
    mem = []
    pos = 0x1b8
    for k, (off, c) in enumerate(lists):
        if off != pos:
            return None
        nxt = lists[k + 1][0] if k + 1 < len(lists) else off + 16
        if nxt <= off:
            return None
        n = 'L%s_%d' % (a, k)
        decl.append('struct %s {\n    %s();\n    char b[%d];\n};' % (n, n, nxt - off))
        syms.append('_ZN%d%sC1Ev=0x%08x' % (len(n), n, c))
        mem.append('    %s l%d;\n' % (n, k))
        pos = nxt
    src = """%s
struct VB%s {
    VB%s(void *p);
    virtual ~VB%s();
    char pad0[12];
    int m16;
    int m20;
    short m24;
    short pad1;
    int m28;
    char pad2[200];
    int m232;
    char pad3[140];
    LI li[4];
    unsigned char m424;
    unsigned char m425;
    char pad4[2];
    int m428;
    char pad5[8];
};
struct V%s : VB%s {
    V%s();
    virtual void key();
%s};
V%s::V%s() : VB%s(vmk(vctx()))
{
    m16 = 1;
    m232 = 1;
    m20 = 0;
    m24 = %d;
    m424 = %d;
    ((char *)this)[0x1a9] = %d;
    m428 = 1;
    m28 = %d;
    li[0].init(m424, 0);
    li[1].init(m424, 0);
    li[2].init(1, 0);
    li[3].init(1, 0);
}
""" % ('\n'.join(decl), a, a, a, a, a, a, ''.join(mem), a, a, a, st['m24'], st['m424'], st['m425'], st['m28'])
    return src, syms
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: %s */
struct LI {
    void init(int n, int z) __asm__("FUN_0809b69c");
    char b[12];
};
void *vctx() __asm__("FUN_08c59114");
void *vmk(void *c) __asm__("FUN_08c594e0");
"""
good = {}
for a in cand:
    if a in done:
        continue
    t = open(SEG + 'FUN_%s.S' % a).read()
    if 'FUN_08c60388' not in t or 'FUN_0809b69c' not in t:
        continue
    g = gen(a)
    if g:
        good[a] = g
print(len(good), 'generated')
out = sys.argv[1]
for rnd in range(3):
    syms = ' '.join(s for a in sorted(good) for s in good[a][1])
    open(out, 'w').write(HEAD % syms + '\n'.join(good[a][0] for a in sorted(good)))
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        ok = clscheck.check(out, None, True)
    t = buf.getvalue()
    if 'error' in t:
        print(t[:3000]); sys.exit(1)
    bad = set(re.findall(r'differs: FUN_([0-9a-f]{8})', t))
    if not bad:
        break
    for a in bad:
        del good[a]
syms = ' '.join(s for a in sorted(good) for s in good[a][1])
open(out, 'w').write(HEAD % syms + '\n'.join(good[a][0] for a in sorted(good)))
print('kept', len(good), ' '.join(sorted(good)))
