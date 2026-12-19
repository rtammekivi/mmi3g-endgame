struct R {
    R(const char *s);
    R(const R &o);
    ~R();
    bool isEmpty() const __asm__("FUN_08609c70");
    char d[12];
};
R operator+(const R &a, const R &b);
R &operator<<(const R &a, int v) __asm__("FUN_086e3d10");
R &operator<<(const R &a, unsigned int v) __asm__("FUN_086e3a00");
R &operator<<(const R &a, const R &b) __asm__("FUN_08609df0");
void afail(int line, const char *file) __asm__("FUN_08084cfc");
struct Guard {
    Guard(int h);
    ~Guard();
    char d[8];
};
struct H { char pad[8]; int h; char pad2[20]; int m32; unsigned int m36; int m40; };
extern const char sep[] __asm__("d_095bdab0");
extern const char file[] __asm__("s_095bdb30");
extern const char endae0[] __asm__("s_095bdae0");
extern const char endab4[] __asm__("s_095bdab4");
extern const char endac0[] __asm__("s_095bdac0");
extern const char endad4[] __asm__("s_095bdad4");
extern const char endb50[] __asm__("s_095bdb50");
struct T1 {
    char pad[16];
    R m16;
    int m28;
    char pad2[124 - 32];
    H m124;
    R name0() __asm__("FUN_08686a60");
    R name1() __asm__("FUN_08686b78");
    R name2() __asm__("FUN_08686c90");
};
struct T2 {
    char pad[40];
    R m40;
    char pad2[124 - 52];
    H m124;
    R name0() __asm__("FUN_0868715c");
    R name1() __asm__("FUN_086872a4");
    R name2() __asm__("FUN_086873ec");
    R name3() __asm__("FUN_08687534");
    R name4() __asm__("FUN_0868767c");
};
R T1::name0()
{
    Guard g(m124.h);
    if (!m28)
        return m16 + R(sep) + R(endae0);
    return m16 + R(sep) << m28 << R(sep) << R(endae0);
}
R T1::name1()
{
    Guard g(m124.h);
    if (!m28)
        return m16 + R(sep) + R(endab4);
    return m16 + R(sep) << m28 << R(sep) << R(endab4);
}
R T1::name2()
{
    Guard g(m124.h);
    if (!m28)
        return m16 + R(sep) + R(endac0);
    return m16 + R(sep) << m28 << R(sep) << R(endac0);
}
R T2::name0()
{
    Guard g(m124.h);
    if (m40.isEmpty())
        afail(0x28a, file);
    if (m124.m32 && !m124.m40)
        return m40 + R(sep) << m124.m36 << R(sep) << R(endae0);
    return m40 + R(sep) + R(endae0);
}
R T2::name1()
{
    Guard g(m124.h);
    if (m40.isEmpty())
        afail(0x29a, file);
    if (m124.m32 && !m124.m40)
        return m40 + R(sep) << m124.m36 << R(sep) << R(endab4);
    return m40 + R(sep) + R(endab4);
}
R T2::name2()
{
    Guard g(m124.h);
    if (m40.isEmpty())
        afail(0x2aa, file);
    if (m124.m32 && !m124.m40)
        return m40 + R(sep) << m124.m36 << R(sep) << R(endad4);
    return m40 + R(sep) + R(endad4);
}
R T2::name3()
{
    Guard g(m124.h);
    if (m40.isEmpty())
        afail(0x2ba, file);
    if (m124.m32 && !m124.m40)
        return m40 + R(sep) << m124.m36 << R(sep) << R(endb50);
    return m40 + R(sep) + R(endb50);
}
R T2::name4()
{
    Guard g(m124.h);
    if (m40.isEmpty())
        afail(0x2ca, file);
    if (m124.m32 && !m124.m40)
        return m40 + R(sep) << m124.m36 << R(sep) << R(endac0);
    return m40 + R(sep) + R(endac0);
}
/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN1RC1ERKS_=0x08609b84 _ZN1RD1Ev=0x08609ae0 _ZN1RC1EPKc=0x08609af8 _ZplRK1RS1_=0x08609c98 _ZN5GuardC1Ei=0x086eb0e4 _ZN5GuardD1Ev=0x086eb108 */
