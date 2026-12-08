/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN3StrC1ERKS_=0x08078b38 _ZN7S0907c2C1ERKS_=0x0907c294 */
struct Str {
    int p;
    Str(const Str &);
};
struct S0907c2 {
    Str s;
    char c4, c5, c6, c7, c8, c9, c10, c11;
    short w12;
    S0907c2(const S0907c2 &o);
};
S0907c2::S0907c2(const S0907c2 &o) : s(o.s), c4(o.c4), c5(o.c5), c6(o.c6), c7(o.c7), c8(o.c8), c9(o.c9), c10(o.c10), c11(o.c11), w12(o.w12) {}
