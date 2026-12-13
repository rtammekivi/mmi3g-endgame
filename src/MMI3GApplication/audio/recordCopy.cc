/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12T12_09061ae4C1Ev=0x085cfef0 _ZN13T116_09061ae4C1Ev=0x0855e078 _ZTV13T132_09061ae4=0x09a31388 _ZN9S09061ae4C1ERKS_=0x09063204 */

struct T12_09061ae4 {
    T12_09061ae4();
    T12_09061ae4 &operator=(const T12_09061ae4 &o) __asm__("FUN_085655c4");
    bool operator==(const T12_09061ae4 &o) const __asm__("FUN_085d004c");
    char m_0[104];
};
struct T116_09061ae4 {
    T116_09061ae4();
    T116_09061ae4 &operator=(const T116_09061ae4 &o) __asm__("FUN_0906176c");
    bool operator==(const T116_09061ae4 &o) const __asm__("FUN_09061802");
    char m_0[16];
};
struct T132_09061ae4 {
    T132_09061ae4() {}
    virtual ~T132_09061ae4();
    T132_09061ae4 &operator=(const T132_09061ae4 &o) __asm__("FUN_080641d0");
};
struct S09061ae4 {
    S09061ae4(const S09061ae4 &o);
    S09061ae4 &operator=(const S09061ae4 &o) __asm__("FUN_09061ae4");
    bool operator==(const S09061ae4 &o) const __asm__("FUN_090618a8");
    int m_0;
    long long m_4;
    T12_09061ae4 m_12;
    T116_09061ae4 m_116;
    T132_09061ae4 m_132;
};

S09061ae4::S09061ae4(const S09061ae4 &o)
{
    m_0 = o.m_0;
    m_4 = o.m_4;
    m_132 = o.m_132;
    m_12 = o.m_12;
    m_116 = o.m_116;
}

S09061ae4 &S09061ae4::operator=(const S09061ae4 &o)
{
    m_0 = o.m_0;
    m_4 = o.m_4;
    m_12 = o.m_12;
    m_116 = o.m_116;
    m_132 = o.m_132;
    return *this;
}

bool S09061ae4::operator==(const S09061ae4 &o) const
{
    return m_0 == o.m_0 && m_4 == o.m_4 && m_12 == o.m_12 && m_116 == o.m_116;
}
