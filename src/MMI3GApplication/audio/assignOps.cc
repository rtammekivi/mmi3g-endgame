/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9S09063320C1ERKS_=0x09063288 _ZN9S09063320D1Ev=0x08562ab4 _ZN9S0906b168C1ERKS_=0x0906b0d0 _ZN9S0906b168D1Ev=0x085ad970 */

struct CHBString {
    CHBString &operator=(const CHBString &o) __asm__("FUN_080641d0");
    int m_0;
};

struct S09061b94 {
    S09061b94 &operator=(const S09061b94 &o) __asm__("FUN_09061b94");
    int m_0;
    CHBString m_4;
};

S09061b94 &S09061b94::operator=(const S09061b94 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
    }
    return *this;
}

struct B09061c0c {
    B09061c0c &operator=(const B09061c0c &o) __asm__("FUN_09061834");
    char m_0[8];
};

struct S09061c0c : B09061c0c {
    S09061c0c &operator=(const S09061c0c &o) __asm__("FUN_09061c0c");
    short m_8;
    int m_12;
};

S09061c0c &S09061c0c::operator=(const S09061c0c &o)
{
    if (&o != this) {
        B09061c0c::operator=(o);
        m_8 = o.m_8;
        m_12 = o.m_12;
    }
    return *this;
}

struct S09063320 {
    S09063320(const S09063320 &o);
    ~S09063320();
    void swap(S09063320 &o) __asm__("FUN_09062e7c");
    S09063320 &operator=(const S09063320 &o) __asm__("FUN_09063320");
    char m_0[148];
};

S09063320 &S09063320::operator=(const S09063320 &o)
{
    if (this != &o) {
        S09063320 tmp(o);
        swap(tmp);
    }
    return *this;
}

struct S0906b168 {
    S0906b168(const S0906b168 &o);
    ~S0906b168();
    void swap(S0906b168 &o) __asm__("FUN_0906aba8");
    S0906b168 &operator=(const S0906b168 &o) __asm__("FUN_0906b168");
    char m_0[196];
};

S0906b168 &S0906b168::operator=(const S0906b168 &o)
{
    if (this != &o) {
        S0906b168 tmp(o);
        swap(tmp);
    }
    return *this;
}
