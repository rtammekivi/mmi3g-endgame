/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");
struct E08da7a3c { char d[8]; };
struct L08da7a3c { int c; int cap; E08da7a3c *d; E08da7a3c dflt; };
E08da7a3c *f08da7a3c(L08da7a3c *l, int i) __asm__("FUN_08da7a3c");
E08da7a3c *f08da7a3c(L08da7a3c *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}
