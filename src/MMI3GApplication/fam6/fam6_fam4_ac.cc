/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");
struct E0896b49c { char d[16]; };
struct L0896b49c { int c; int cap; E0896b49c *d; E0896b49c dflt; };
E0896b49c *f0896b49c(L0896b49c *l, int i) __asm__("FUN_0896b49c");
E0896b49c *f0896b49c(L0896b49c *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}
