/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");
struct E08152fac { char d[32]; };
struct L08152fac { int c; int cap; E08152fac *d; E08152fac dflt; };
E08152fac *f08152fac(L08152fac *l, int i) __asm__("FUN_08152fac");
E08152fac *f08152fac(L08152fac *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

struct E081838a4 { char d[8]; };
struct L081838a4 { int c; int cap; E081838a4 *d; E081838a4 dflt; };
E081838a4 *f081838a4(L081838a4 *l, int i) __asm__("FUN_081838a4");
E081838a4 *f081838a4(L081838a4 *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}

struct E0830a518 { char d[8]; };
struct L0830a518 { int c; int cap; E0830a518 *d; E0830a518 dflt; };
E0830a518 *f0830a518(L0830a518 *l, int i) __asm__("FUN_0830a518");
E0830a518 *f0830a518(L0830a518 *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}
