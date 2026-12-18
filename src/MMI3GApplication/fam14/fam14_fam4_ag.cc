/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:        _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");
struct E080c10d0 { char d[56]; };
struct L080c10d0 { int c; int cap; E080c10d0 *d; E080c10d0 dflt; };
E080c10d0 *f080c10d0(L080c10d0 *l, int i) __asm__("FUN_080c10d0");
E080c10d0 *f080c10d0(L080c10d0 *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}

struct E081311ac { char d[12]; };
struct L081311ac { int c; int cap; E081311ac *d; E081311ac dflt; };
E081311ac *f081311ac(L081311ac *l, int i) __asm__("FUN_081311ac");
E081311ac *f081311ac(L081311ac *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

struct E0813136c { char d[104]; };
struct L0813136c { int c; int cap; E0813136c *d; E0813136c dflt; };
E0813136c *f0813136c(L0813136c *l, int i) __asm__("FUN_0813136c");
E0813136c *f0813136c(L0813136c *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

struct E08132350 { char d[68]; };
struct L08132350 { int c; int cap; E08132350 *d; E08132350 dflt; };
E08132350 *f08132350(L08132350 *l, int i) __asm__("FUN_08132350");
E08132350 *f08132350(L08132350 *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

struct E081329d0 { char d[72]; };
struct L081329d0 { int c; int cap; E081329d0 *d; E081329d0 dflt; };
E081329d0 *f081329d0(L081329d0 *l, int i) __asm__("FUN_081329d0");
E081329d0 *f081329d0(L081329d0 *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

struct E08153114 { char d[48]; };
struct L08153114 { int c; int cap; E08153114 *d; E08153114 dflt; };
E08153114 *f08153114(L08153114 *l, int i) __asm__("FUN_08153114");
E08153114 *f08153114(L08153114 *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

struct E0830a300 { char d[12]; };
struct L0830a300 { int c; int cap; E0830a300 *d; E0830a300 dflt; };
E0830a300 *f0830a300(L0830a300 *l, int i) __asm__("FUN_0830a300");
E0830a300 *f0830a300(L0830a300 *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}
