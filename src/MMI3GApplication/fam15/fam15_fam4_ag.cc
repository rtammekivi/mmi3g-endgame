/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");
struct E08d97ed0 { char d[20]; };
struct L08d97ed0 { int c; int cap; E08d97ed0 *d; E08d97ed0 dflt; };
E08d97ed0 *f08d97ed0(L08d97ed0 *l, int i) __asm__("FUN_08d97ed0");
E08d97ed0 *f08d97ed0(L08d97ed0 *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}

struct E092a36cc { char d[24]; };
struct L092a36cc { int c; int cap; E092a36cc *d; E092a36cc dflt; };
E092a36cc *f092a36cc(L092a36cc *l, int i) __asm__("FUN_092a36cc");
E092a36cc *f092a36cc(L092a36cc *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}
