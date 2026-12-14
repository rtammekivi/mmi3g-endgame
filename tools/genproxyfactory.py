#!/usr/bin/env python3
"""Write the MMI3GApplication proxy get/create factory pairs (`if (c) assert; type = typeOf(id); look the proxy up
in the registry; new + construct + register if missing, else re-init`) as C:
genproxyfactory.py <asm/seg0> <out.cc> get:create[:typed]...
A get written `=addr` is defined elsewhere (only declared here), a create of `-` is left out. The optional third function
is the create that takes the type as its first parameter. The type id is a getter or a constant."""
import os
import re
import sys

D = sys.argv[1]


def info(a):
    t = open(os.path.join(D, 'FUN_%s.S' % a)).read()
    ins = re.findall(r'! [0-9a-f]{8} (.*)', t)
    pool = re.findall(r'\.(?:u)?a?long (\S+)\t', t)
    r = {'pool': pool}
    for i in ins:
        m = re.match(r'mov\.[wl] \S+,r4 ! (\w+)', i)
        if m:
            r['line'] = int(m.group(1), 16)
            break
    for k, i in enumerate(ins):
        if re.match(r'mov\.l \S+,r0 ! 807e738$', i):
            for j in ins[k:k + 4]:
                m = re.match(r'mov\.[wl] \S+,r4 ! (\w+)', j) or re.match(r'mov #(\d+),r4', j)
                if m:
                    r['size'] = int(m.group(1), 16 if j.startswith('mov.') else 10)
            break
    src = [p for p in pool if p.startswith('s_') or p.startswith('d_09')]
    r['src'] = src[0] if src else None
    if 'FUN_0807e738' in pool:
        r['ctor'] = [p for p in pool[pool.index('FUN_0807e738') + 1:] if p.startswith('FUN_')][0]
    if 'FUN_0804d424' in pool:
        nxt = pool[pool.index('FUN_0804d424') + 1]
        if nxt == 'FUN_08074ca0':
            m = [re.match(r'mov\.w \S+,r5 ! (\w+)', i) for i in ins]
            r['getb'] = int([x for x in m if x][0].group(1), 16)
        else:
            r['getb'] = nxt
    return r


out = ['''/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *pfNewObj(int size) __asm__("FUN_0807e738");
int pfGetA(void) __asm__("FUN_0804d424");
int pfGetC(int a, int b) __asm__("FUN_08074ca0");
int pfUseD(int a) __asm__("FUN_08074ad4");
char *pfGetE(void) __asm__("FUN_08182a38");
char *pfLookF(char *a, int b, int c) __asm__("FUN_0808dd9c");
char *pfLookK(char *a, int b) __asm__("FUN_0808e6f4");
void pfRegH(char *a, int b, void *c, int d) __asm__("FUN_08066678");
void pfRegK(char *a, int b, void *c) __asm__("FUN_08067824");
void pfInitI(void *p, int a) __asm__("FUN_08c6ecd0");
int pfPred(void) __asm__("FUN_08556770");
void pfKey() __asm__("FUN_0808b008");
''']
srcs = set()


def srcdecl(name):
    if name in srcs:
        return ''
    srcs.add(name)
    return 'extern const char pfSrc_%s[] __asm__("%s");\n' % (name, name)


for spec in sys.argv[3:]:
    parts = spec.split(':')
    g, c = parts[0], parts[1]
    ty = parts[2] if len(parts) > 2 else None
    ext = g.startswith('=')
    first = [x for x in (g, c, ty) if x and x != '-' and not x.startswith('=')]
    base = info(first[0])
    key = first[0]
    size = base['size']
    ctor = base['ctor']
    getb = base['getb']
    if isinstance(getb, int):
        gb = '%#x' % getb
        hdr = ''
    else:
        gb = 'pfGetB_%s()' % key
        hdr = 'int pfGetB_{k}(void) __asm__("{b}");\n'.format(k=key, b=getb)
    gname = 'pfGet_%s' % g.lstrip('=')
    hdr += 'void pfCtor_{k}(void *p, int a, int b, int c) __asm__("{ct}");\n'.format(k=key, ct=ctor)
    out.append('\n' + hdr)
    if ext:
        out.append('void *{n}(int a, int b, int c) __asm__("FUN_{g}");\n'.format(n=gname, g=g[1:]))
    else:
        i = info(g)
        assert i['size'] == size, spec
        out.append('''
{sd}void *{n}(int a, int b, int c) __asm__("FUN_{g}");
void *{n}(int a, int b, int c)
{{
    if (c)
        hbAssertFailed({line:#x}, pfSrc_{s});
    int x = pfGetA();
    unsigned char t = pfGetC(x, {gb});
    pfUseD({gb});
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {{
        r = pfNewObj({size:#x});
        if (r)
            pfCtor_{k}(r, t, 0, b);
        pfRegH(o, t, r, a);
    }} else
        pfInitI(r, b);
    return r;
}}
'''.format(sd=srcdecl(i['src']), n=gname, g=g, line=i['line'], s=i['src'], gb=gb, size=size, k=key))
    if c != '-':
        i = info(c)
        assert i['size'] == size, spec
        out.append('''
{sd}void *pfCreate_{c}(int a, int b, int c) __asm__("FUN_{c}");
void *pfCreate_{c}(int a, int b, int c)
{{
    if (c)
        hbAssertFailed({line:#x}, pfSrc_{s});
    int x = pfGetA();
    unsigned char t = pfGetC(x, {gb});
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {{
        r = {n}((int)pfKey, b, c);
    }} else {{
        int key = (t << 8) | a;
        pfUseD({gb});
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {{
            r = pfNewObj({size:#x});
            if (r)
                pfCtor_{k}(r, t, a, b);
            pfRegK(o, key, r);
        }} else
            pfInitI(r, b);
    }}
    return r;
}}
'''.format(sd=srcdecl(i['src']), c=c, line=i['line'], s=i['src'], gb=gb, size=size, k=key, n=gname))
    if ty:
        i = info(ty)
        assert i['size'] == size, spec
        out.append('''
{sd}void *pfCreateT_{c}(int t, int a, int b, int c) __asm__("FUN_{c}");
void *pfCreateT_{c}(int t, int a, int b, int c)
{{
    if (c)
        hbAssertFailed({line:#x}, pfSrc_{s});
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {{
        r = {n}((int)pfKey, b, c);
    }} else {{
        int key = (t << 8) | a;
        pfUseD(t);
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {{
            r = pfNewObj({size:#x});
            if (r)
                pfCtor_{k}(r, t, a, b);
            pfRegK(o, key, r);
        }} else
            pfInitI(r, b);
    }}
    return r;
}}
'''.format(sd=srcdecl(i['src']), c=ty, line=i['line'], s=i['src'], size=size, k=key, n=gname))
open(sys.argv[2], 'w').write(''.join(out))
