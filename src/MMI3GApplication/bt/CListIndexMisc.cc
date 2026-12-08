/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
template <int N> struct E { char d[N]; };
template <int N> struct L { int c; int cap; E<N> *d; E<N> dflt; };
int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");
E<8> *idx0883446c(L<8> *l, int i) __asm__("FUN_0883446c");

E<8> *idx0883446c(L<8> *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

E<4> *idx084ab134(L<4> *l, int i) __asm__("FUN_084ab134");

E<4> *idx084ab134(L<4> *l, int i)
{
    if (hbListCheckIndex(l, i, 872))
        return &l->d[i];
    return &l->dflt;
}

E<4> *idx0897fa0c(L<4> *l, int i) __asm__("FUN_0897fa0c");
E<4> *idx0897fa0c(L<4> *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}
E<4> *idx0897fc68(L<4> *l, int i) __asm__("FUN_0897fc68");
E<4> *idx0897fc68(L<4> *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}
E<20> *idx08818e78(L<20> *l, int i) __asm__("FUN_08818e78");
E<20> *idx08818e78(L<20> *l, int i)
{
    if (hbListCheckIndex(l, i, 851))
        return &l->d[i];
    return &l->dflt;
}
