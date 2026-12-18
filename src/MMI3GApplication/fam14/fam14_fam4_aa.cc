/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct E { char d[4]; };
struct L { int c; int cap; E *d; E dflt; };
int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");
E *f08132b20(L *l, int i) __asm__("FUN_08132b20");
E *f08132b20(L *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

E *f0813cdb4(L *l, int i) __asm__("FUN_0813cdb4");
E *f0813cdb4(L *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}
