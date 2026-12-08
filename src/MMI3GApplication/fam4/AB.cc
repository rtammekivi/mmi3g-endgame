/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:            _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct E { char d[8]; };
struct L { int c; int cap; E *d; E dflt; };
int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");
E *f0868ac7c(L *l, int i) __asm__("FUN_0868ac7c");
E *f0868ac7c(L *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

E *f0868accc(L *l, int i) __asm__("FUN_0868accc");
E *f0868accc(L *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}

E *f0869c638(L *l, int i) __asm__("FUN_0869c638");
E *f0869c638(L *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}

E *f0869c870(L *l, int i) __asm__("FUN_0869c870");
E *f0869c870(L *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

E *f086a16a4(L *l, int i) __asm__("FUN_086a16a4");
E *f086a16a4(L *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

E *f086a1cd8(L *l, int i) __asm__("FUN_086a1cd8");
E *f086a1cd8(L *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}

E *f086bcf28(L *l, int i) __asm__("FUN_086bcf28");
E *f086bcf28(L *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

E *f086bcf78(L *l, int i) __asm__("FUN_086bcf78");
E *f086bcf78(L *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}

E *f086ccab0(L *l, int i) __asm__("FUN_086ccab0");
E *f086ccab0(L *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}

E *f086f448c(L *l, int i) __asm__("FUN_086f448c");
E *f086f448c(L *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

E *f086f44c4(L *l, int i) __asm__("FUN_086f44c4");
E *f086f44c4(L *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}
