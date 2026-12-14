/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct S0907cba8 { int v; S0907cba8 &operator=(const S0907cba8 &s) __asm__("FUN_080641d0"); };
struct B0907cba8 {
    B0907cba8 &operator=(const B0907cba8 &o) __asm__("FUN_0907c56c");
    char m_0[16];
};
struct C0907cba8 {
    C0907cba8 &operator=(const C0907cba8 &o)
    {
        if (&o != this) {
            m_0 = o.m_0;
            m_1 = o.m_1;
        }
        return *this;
    }
    char m_0;
    char m_1;
};
struct T0907cba8 : B0907cba8 {
    T0907cba8 &operator=(const T0907cba8 &o) __asm__("FUN_0907cba8");
    S0907cba8 m_16;
    int m_20;
    char m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    char m_68;
    char m_69;
    C0907cba8 m_70;
    C0907cba8 m_72;
    S0907cba8 m_76;
};
T0907cba8 &T0907cba8::operator=(const T0907cba8 &o)
{
    if (&o != this) {
        B0907cba8::operator=(o);
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
        m_28 = o.m_28;
        m_32 = o.m_32;
        m_36 = o.m_36;
        m_40 = o.m_40;
        m_44 = o.m_44;
        m_48 = o.m_48;
        m_52 = o.m_52;
        m_56 = o.m_56;
        m_60 = o.m_60;
        m_64 = o.m_64;
        m_68 = o.m_68;
        m_69 = o.m_69;
        m_70 = o.m_70;
        m_72 = o.m_72;
        m_76 = o.m_76;
    }
    return *this;
}

struct S09186db4 { int v; S09186db4 &operator=(const S09186db4 &s) __asm__("FUN_080641d0"); };
typedef long long P09186db4;
struct T09186db4 {
    P09186db4 m_0;
    S09186db4 m_8;
    int m_12;
    S09186db4 m_16;
    P09186db4 m_20;
    P09186db4 m_28;
    S09186db4 m_36;
    S09186db4 m_40;
    S09186db4 m_44;
    S09186db4 m_48;
    S09186db4 m_52;
    S09186db4 m_56;
    S09186db4 m_60;
    P09186db4 m_64;
    P09186db4 m_72;
    P09186db4 m_80;
    int m_88;
    T09186db4 &operator=(const T09186db4 &o) __asm__("FUN_09186db4");
};
T09186db4 &T09186db4::operator=(const T09186db4 &o)
{
    m_0 = o.m_0;
    m_8 = o.m_8;
    m_12 = o.m_12;
    m_16 = o.m_16;
    m_20 = o.m_20;
    m_28 = o.m_28;
    m_36 = o.m_36;
    m_40 = o.m_40;
    m_44 = o.m_44;
    m_48 = o.m_48;
    m_52 = o.m_52;
    m_56 = o.m_56;
    m_60 = o.m_60;
    m_64 = o.m_64;
    m_72 = o.m_72;
    m_80 = o.m_80;
    m_88 = o.m_88;
    return *this;
}
