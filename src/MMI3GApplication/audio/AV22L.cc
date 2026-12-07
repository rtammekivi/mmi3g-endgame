/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
struct StrA {
    char *p;
    StrA &operator=(const StrA &s) __asm__("FUN_080641d0");
};
struct S0907c604 {
    int m0, m4, m8;
    char c12, c13;
    int m16;
    StrA s20, s24, s28, s32;
    int base(const S0907c604 &o) __asm__("FUN_0907c5a4");
    S0907c604 &operator=(const S0907c604 &o) __asm__("FUN_0907c604");
};
S0907c604 &S0907c604::operator=(const S0907c604 &o)
{
    if (&o != this) {
        base(o);
        m8 = o.m8;
        c12 = o.c12;
        c13 = o.c13;
        m16 = o.m16;
        s20 = o.s20;
        s24 = o.s24;
        s28 = o.s28;
        s32 = o.s32;
    }
    return *this;
}
