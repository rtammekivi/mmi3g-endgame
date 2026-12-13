/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9B09076200C2Ev=0x09075e78 _ZN9S09076200C1Ev=0x09076200 */

struct B09076200 {
    B09076200();
    char m_0[16];
};

struct S09076200 : B09076200 {
    S09076200();
    int m_16;
    unsigned short m_20;
    int m_24;
};

S09076200::S09076200() : m_16(0), m_20(0), m_24(0)
{
}

struct B0907b46c {
    bool operator==(const B0907b46c &o) const __asm__("FUN_0806d7e8");
    int m_0;
};

struct S0907b46c : B0907b46c {
    bool operator==(const S0907b46c &o) const __asm__("FUN_0907b46c");
    char m_4;
};

bool S0907b46c::operator==(const S0907b46c &o) const
{
    if (this == &o)
        return true;
    bool r = B0907b46c::operator==(o);
    if (r)
        r = m_4 == o.m_4;
    return r;
}

struct S0907b588 : B0907b46c {
    bool operator==(const S0907b588 &o) const __asm__("FUN_0907b588");
    unsigned short m_4;
};

bool S0907b588::operator==(const S0907b588 &o) const
{
    if (this == &o)
        return true;
    bool r = B0907b46c::operator==(o);
    if (r)
        r = m_4 == o.m_4;
    return r;
}
