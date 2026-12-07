/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
template <int N> struct E { char d[N]; };
template <int N> struct L { int c; int cap; E<N> *d; E<N> dflt; };
extern "C" {
int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");
E<4> *FUN_089ba9e0(L<4> *l, int i) { if (hbListCheckIndex(l, i, 851)) return &l->d[i]; return &l->dflt; }
E<4> *FUN_0860de48(L<4> *l, int i) { if (hbListCheckIndex(l, i, 872)) return &l->d[i]; return &l->dflt; }
}
