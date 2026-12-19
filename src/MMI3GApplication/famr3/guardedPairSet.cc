struct Guard {
    Guard(int h);
    ~Guard();
    char d[8];
};
struct M { void set(const int &a, const int &b) __asm__("FUN_08663be4"); char d[28]; };
struct T {
    char pad[0x140];
    M m140;
    M m15c;
    char pad2[0x210 - 0x178];
    M m210;
    M m22c;
    char pad3[0x650 - 0x248];
    int h;
    void set2(int a, int b, int c) __asm__("FUN_08663f1c");
    void set1(int a, int b, int c) __asm__("FUN_08664058");
};
void T::set2(int a, int b, int c)
{
    Guard g(h);
    m210.set(a, b);
    m22c.set(a, c);
}
void T::set1(int a, int b, int c)
{
    Guard g(h);
    m140.set(a, b);
    m15c.set(a, c);
}
/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN5GuardC1Ei=0x086eb0e4 _ZN5GuardD1Ev=0x086eb108 */
