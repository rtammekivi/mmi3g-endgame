/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer */
template <int N> struct E { char d[N]; };
template <int N> struct L { int c; int cap; E<N> *d; E<N> dflt; };
extern "C" {
int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");
E<328> *FUN_08c84334(L<328> *l, int i) { if (hbListCheckIndex(l, i, 872)) return &l->d[i]; return &l->dflt; }
E<36> *FUN_08c84368(L<36> *l, int i) { if (hbListCheckIndex(l, i, 872)) return &l->d[i]; return &l->dflt; }
E<4> *FUN_08c84da8(L<4> *l, int i) { if (hbListCheckIndex(l, i, 851)) return &l->d[i]; return &l->dflt; }
E<8> *FUN_08c84ebc(L<8> *l, int i) { if (hbListCheckIndex(l, i, 872)) return &l->d[i]; return &l->dflt; }
E<20> *FUN_08c8d774(L<20> *l, int i) { if (hbListCheckIndex(l, i, 872)) return &l->d[i]; return &l->dflt; }
E<8> *FUN_08c8fbb0(L<8> *l, int i) { if (hbListCheckIndex(l, i, 851)) return &l->d[i]; return &l->dflt; }
E<28> *FUN_08c91274(L<28> *l, int i) { if (hbListCheckIndex(l, i, 851)) return &l->d[i]; return &l->dflt; }
E<92> *FUN_08c9216c(L<92> *l, int i) { if (hbListCheckIndex(l, i, 851)) return &l->d[i]; return &l->dflt; }
E<28> *FUN_08c99300(L<28> *l, int i) { if (hbListCheckIndex(l, i, 851)) return &l->d[i]; return &l->dflt; }
E<8> *FUN_08c9da88(L<8> *l, int i) { if (hbListCheckIndex(l, i, 872)) return &l->d[i]; return &l->dflt; }
}
