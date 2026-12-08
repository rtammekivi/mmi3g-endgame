/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");
struct E088cf6f0 { char d[20]; };
struct L088cf6f0 { int c; int cap; E088cf6f0 *d; E088cf6f0 dflt; };
E088cf6f0 *f088cf6f0(L088cf6f0 *l, int i) __asm__("FUN_088cf6f0");
E088cf6f0 *f088cf6f0(L088cf6f0 *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

struct E08963310 { char d[44]; };
struct L08963310 { int c; int cap; E08963310 *d; E08963310 dflt; };
E08963310 *f08963310(L08963310 *l, int i) __asm__("FUN_08963310");
E08963310 *f08963310(L08963310 *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}
