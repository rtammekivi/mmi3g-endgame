#!/usr/bin/env python3
"""Write the MMI3GApplication proxy get/create factory pairs (`if (c) assert; type = typeOf(id); look the proxy up
in the registry; new + construct + register if missing, else re-init`) as C:
genproxyfactory.py <asm/seg0> <out.cc> get:create... The pairs share one proxy type and size."""
import os
import re
import sys

D = sys.argv[1]
def info(a):
    t=open(os.path.join(D, 'FUN_%s.S' % a)).read()
    ins=re.findall(r'! [0-9a-f]{8} (.*)',t)
    words=[i for i in ins if re.match(r'mov\.[wl] \S+,r4 !',i)]
    ws=[x for x in (re.search(r'! (\w+)',w).group(1) for w in words) if int(x,16)<0x100000]
    pool=re.findall(r'\.(?:u)?a?long (\S+)\t',t)
    return ws,pool
pairs=[x.split(':') for x in sys.argv[3:]]
out=['''/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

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
for g,c in pairs:
    ws,pool=info(g)
    src=[p for p in pool if p.startswith('s_')][0]
    getb=pool[pool.index('FUN_0804d424')+1]
    ctor=[p for p in pool[pool.index('FUN_0807e738')+1:] if p.startswith('FUN_')][0]
    line=int(ws[0],16); size=int(ws[1],16)
    ws2,pool2=info(c)
    line2=int(ws2[0],16); size2=int(ws2[1],16)
    src2=[p for p in pool2 if p.startswith('s_')][0]
    assert size2==size, (g,c)
    out.append('''
extern const char pfSrc_{g}[] __asm__("{src}");
int pfGetB_{g}(void) __asm__("{getb}");
void pfCtor_{g}(void *p, int a, int b, int c) __asm__("{ctor}");

void *pfGet_{g}(int a, int b, int c) __asm__("FUN_{g}");
void *pfGet_{g}(int a, int b, int c)
{{
    if (c)
        hbAssertFailed({line:#x}, pfSrc_{g});
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_{g}());
    pfUseD(pfGetB_{g}());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {{
        r = pfNewObj({size:#x});
        if (r)
            pfCtor_{g}(r, t, 0, b);
        pfRegH(o, t, r, a);
    }} else
        pfInitI(r, b);
    return r;
}}

{decl2}void *pfCreate_{c}(int a, int b, int c) __asm__("FUN_{c}");
void *pfCreate_{c}(int a, int b, int c)
{{
    if (c)
        hbAssertFailed({line2:#x}, pfSrc2_{c});
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_{g}());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {{
        r = pfGet_{g}((int)pfKey, b, c);
    }} else {{
        int key = (t << 8) | a;
        pfUseD(pfGetB_{g}());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {{
            r = pfNewObj({size:#x});
            if (r)
                pfCtor_{g}(r, t, a, b);
            pfRegK(o, key, r);
        }} else
            pfInitI(r, b);
    }}
    return r;
}}
'''.format(g=g,c=c,src=src,getb=getb,ctor=ctor,line=line,size=size,line2=line2,decl2=('extern const char pfSrc2_%s[] __asm__("%s");\n' % (c, src2)) if src2 else ''))
open(sys.argv[2], 'w').write(''.join(out))
