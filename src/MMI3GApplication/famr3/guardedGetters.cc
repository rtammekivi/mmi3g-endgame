struct R {
    R(const R &o);
    ~R();
    char d[12];
};
struct Guard {
    Guard(int h);
    ~Guard();
    char d[8];
};
struct H { char pad[8]; int h; };
struct T {
    char pad[52];
    R m52;
    R m64;
    char pad3[124 - 76];
    H m124;
    R get() __asm__("FUN_086877c4");
    R get2() __asm__("FUN_0868780c");
};
R T::get()
{
    Guard g(m124.h);
    return m52;
}
R T::get2()
{
    Guard g(m124.h);
    return m64;
}
/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN1RC1ERKS_=0x08609b84 _ZN1RD1Ev=0x08609ae0 _ZN5GuardC1Ei=0x086eb0e4 _ZN5GuardD1Ev=0x086eb108 */
