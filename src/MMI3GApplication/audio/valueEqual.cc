/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct S0907ac02 {
    bool operator==(const S0907ac02 &o) const __asm__("FUN_0907ac02");
    int m_0;
    int m_4;
    int m_8;
    unsigned char m_12;
    int m_16;
};

bool S0907ac02::operator==(const S0907ac02 &o) const
{
    if (m_0 == o.m_0 && m_4 == o.m_4 && m_8 == o.m_8 && m_12 == o.m_12 && m_16 == o.m_16)
        return true;
    else
        return false;
}

struct S0907b03a {
    bool operator==(const S0907b03a &o) const __asm__("FUN_0907b03a");
    unsigned short b() const { return m_2; }
    unsigned short c() const { return m_4; }
    short m_0;
    unsigned short m_2;
    unsigned short m_4;
    unsigned char m_6;
};

bool S0907b03a::operator==(const S0907b03a &o) const
{
    if (m_0 == o.m_0 && b() == o.b() && c() == o.c() && m_6 == o.m_6)
        return true;
    else
        return false;
}

struct S0836a704 {
    bool operator==(const S0836a704 &o) const __asm__("FUN_0836a704");
    unsigned short a() const { return m_0; }
    unsigned short b() const { return m_2; }
    unsigned short c() const { return m_4; }
    unsigned short m_0;
    unsigned short m_2;
    unsigned short m_4;
};

bool S0836a704::operator==(const S0836a704 &o) const
{
    return a() == o.a() && b() == o.b() && c() == o.c();
}
