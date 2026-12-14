/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct S0907ac68 {
    int a;
    int b;
    int c;
    unsigned char d;
    int e;
    int f;
    int g;
    bool operator==(const S0907ac68 &o) const __asm__("FUN_0907ac68");
};
bool S0907ac68::operator==(const S0907ac68 &o) const
{
    if (a == o.a && b == o.b && c == o.c && d == o.d && e == o.e && f == o.f && g == o.g)
        return true;
    else
        return false;
}

struct S0907ace0 {
    int a;
    int b;
    int c;
    unsigned char d;
    int e;
    int f;
    int g;
    int h;
    bool operator==(const S0907ace0 &o) const __asm__("FUN_0907ace0");
};
bool S0907ace0::operator==(const S0907ace0 &o) const
{
    if (a == o.a && b == o.b && c == o.c && d == o.d && e == o.e && f == o.f && g == o.g && h == o.h)
        return true;
    else
        return false;
}

struct S09076842 {
    int a;
    unsigned short b;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    bool operator==(const S09076842 &o) const __asm__("FUN_09076842");
};
bool S09076842::operator==(const S09076842 &o) const
{
    if (a == o.a && b == o.b && m_8 == o.m_8 && m_12 == o.m_12 && m_16 == o.m_16 && m_20 == o.m_20 && m_24 == o.m_24 && m_28 == o.m_28 && m_32 == o.m_32 && m_36 == o.m_36)
        return true;
    else
        return false;
}
