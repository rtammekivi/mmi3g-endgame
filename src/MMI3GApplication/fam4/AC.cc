/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");
struct E086c9dd4 { char d[32]; };
struct L086c9dd4 { int c; int cap; E086c9dd4 *d; E086c9dd4 dflt; };
E086c9dd4 *f086c9dd4(L086c9dd4 *l, int i) __asm__("FUN_086c9dd4");
E086c9dd4 *f086c9dd4(L086c9dd4 *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}

struct E086ec64c { char d[16]; };
struct L086ec64c { int c; int cap; E086ec64c *d; E086ec64c dflt; };
E086ec64c *f086ec64c(L086ec64c *l, int i) __asm__("FUN_086ec64c");
E086ec64c *f086ec64c(L086ec64c *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

struct E086ec69c { char d[16]; };
struct L086ec69c { int c; int cap; E086ec69c *d; E086ec69c dflt; };
E086ec69c *f086ec69c(L086ec69c *l, int i) __asm__("FUN_086ec69c");
E086ec69c *f086ec69c(L086ec69c *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}

struct E086f6208 { char d[16]; };
struct L086f6208 { int c; int cap; E086f6208 *d; E086f6208 dflt; };
E086f6208 *f086f6208(L086f6208 *l, int i) __asm__("FUN_086f6208");
E086f6208 *f086f6208(L086f6208 *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}
