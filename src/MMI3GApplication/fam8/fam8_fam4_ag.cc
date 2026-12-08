/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");
struct E0856cd44 { char d[28]; };
struct L0856cd44 { int c; int cap; E0856cd44 *d; E0856cd44 dflt; };
E0856cd44 *f0856cd44(L0856cd44 *l, int i) __asm__("FUN_0856cd44");
E0856cd44 *f0856cd44(L0856cd44 *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}
