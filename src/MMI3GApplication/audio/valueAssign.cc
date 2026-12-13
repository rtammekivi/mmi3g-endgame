/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CValueStringaSERKS_=0x080641d0 _ZN9S0907578caSERKS_=0x0907578c _ZN9S0907bb20aSERKS_=0x0907bb20 _ZN9S0907a8e8aSERKS_=0x0907a8e8 _ZN9S0907c07caSERKS_=0x0907c07c _ZN9S090765f8aSERKS_=0x090765f8 _ZN9X0907d3f4aSERKS_=0x0907c604 _ZN9S0907d3f4aSERKS_=0x0907d3f4 _ZN9B09076178aSERKS_=0x09075d7c _ZN9S09076178aSERKS_=0x09076178 _ZN9T09076e98C1ERKS_=0x08078b38 _ZN9S09076e98C1ERKS_=0x09076e98 _ZN9T09105118C1ERKS_=0x09105104 _ZN9S09105118C1ERKS_=0x09105118 _ZN9Y090791fcaSERKS_=0x08444368 _ZN9Z09075624aSERKS_=0x080d6bd4 _ZN9S09076ed4aSERKS_=0x09076ed4 _ZN9S09075340aSERKS_=0x09075340 _ZN9S090791fcaSERKS_=0x090791fc _ZN9S0907547caSERKS_=0x0907547c _ZN9S09075624aSERKS_=0x09075624 */

struct CValueString {
    CValueString &operator=(const CValueString &o);
    int m_0;
};

struct S0907578c {
    S0907578c &operator=(const S0907578c &o);
    int m_0;
    int m_4;
    CValueString m_8;
    int m_12;
    int m_16;
};

S0907578c &S0907578c::operator=(const S0907578c &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16 = o.m_16;
    }
    return *this;
}

struct S0907bb20 {
    S0907bb20 &operator=(const S0907bb20 &o);
    CValueString m_0;
    CValueString m_4;
    int m_8;
};

S0907bb20 &S0907bb20::operator=(const S0907bb20 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
    }
    return *this;
}

struct S0907a8e8 {
    S0907a8e8 &operator=(const S0907a8e8 &o);
    char m_0;
    CValueString m_4;
    CValueString m_8;
};

S0907a8e8 &S0907a8e8::operator=(const S0907a8e8 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
    }
    return *this;
}

struct S0907c07c {
    S0907c07c &operator=(const S0907c07c &o);
    int m_0;
    int m_4;
    CValueString m_8;
    char m_12;
};

S0907c07c &S0907c07c::operator=(const S0907c07c &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
    }
    return *this;
}

struct S090765f8 {
    S090765f8 &operator=(const S090765f8 &o);
    short m_0;
    char m_2;
    int m_4;
    short m_8;
    CValueString m_12;
};

S090765f8 &S090765f8::operator=(const S090765f8 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_2 = o.m_2;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
    }
    return *this;
}

struct X0907d3f4 {
    X0907d3f4 &operator=(const X0907d3f4 &o);
    char m_0[36];
};

struct S0907d3f4 {
    S0907d3f4 &operator=(const S0907d3f4 &o);
    int m_0;
    int m_4;
    X0907d3f4 m_8;
    X0907d3f4 m_44;
};

S0907d3f4 &S0907d3f4::operator=(const S0907d3f4 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_44 = o.m_44;
    }
    return *this;
}

struct B09076178 {
    void operator=(const B09076178 &o);
    char m_0[16];
};

struct S09076178 : B09076178 {
    S09076178 &operator=(const S09076178 &o);
    int m_16;
    short m_20;
    int m_24;
};

S09076178 &S09076178::operator=(const S09076178 &o)
{
    if (&o != this) {
        B09076178::operator=(o);
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
    }
    return *this;
}

struct T09076e98 {
    T09076e98(const T09076e98 &o);
    int m_0;
};

struct S09076e98 {
    S09076e98(const S09076e98 &o);
    int m_0;
    T09076e98 m_4;
    short m_8;
    char m_10;
};

S09076e98::S09076e98(const S09076e98 &o) : m_0(o.m_0), m_4(o.m_4), m_8(o.m_8), m_10(o.m_10)
{
}

struct T09105118 {
    T09105118(const T09105118 &o);
    int m_0;
};

struct S09105118 {
    S09105118(const S09105118 &o);
    long long m_0;
    char m_8[4];
    T09105118 m_12;
    struct { short v; } m_16;
    char m_18[2];
    struct { short v; } m_20;
};

S09105118::S09105118(const S09105118 &o) : m_0(o.m_0), m_12(o.m_12), m_16(o.m_16), m_20(o.m_20)
{
}

struct D091ad84c {
    void setFirst(const int &v) { m_0 = v; }
    void setSecond(const int &v) { m_24 = v; }
    int m_0;
    char m_4[20];
    int m_24;
};
struct M091ad84c {
    char m_0[56];
    D091ad84c m_data;
};
struct C091ad84c {
    M091ad84c *create(int kind) __asm__("FUN_091acf04");
    void send(M091ad84c *m) __asm__("FUN_08093164");
    void f(const int &first, int second) __asm__("FUN_091ad84c");
};

void C091ad84c::f(const int &first, int second)
{
    M091ad84c *m = create(39);
    m->m_data.setFirst(first);
    m->m_data.setSecond(second);
    send(m);
}

struct S09078d34 {
    bool operator==(const S09078d34 &o) const __asm__("FUN_09078d34");
    long long m_0;
    int m_8;
    char m_12[24];
    int m_36;
};

bool S09078d34::operator==(const S09078d34 &o) const
{
    bool result = false;
    if (this == &o || (m_0 == o.m_0 && m_8 == o.m_8 && m_36 == o.m_36))
        result = true;
    return result;
}

struct Y090791fc {
    Y090791fc &operator=(const Y090791fc &o);
    char m_0[16];
};

struct Z09075624 {
    Z09075624 &operator=(const Z09075624 &o);
    int m_0;
};

struct S09076ed4 {
    S09076ed4 &operator=(const S09076ed4 &o);
    int m_0;
    CValueString m_4;
    short m_8;
    char m_10;
};

S09076ed4 &S09076ed4::operator=(const S09076ed4 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_10 = o.m_10;
    }
    return *this;
}

struct S09075340 {
    S09075340 &operator=(const S09075340 &o);
    CValueString m_0;
    int m_4;
    int m_8;
    CValueString m_12;
    CValueString m_16;
};

S09075340 &S09075340::operator=(const S09075340 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16 = o.m_16;
    }
    return *this;
}

struct S090791fc {
    S090791fc &operator=(const S090791fc &o);
    long long m_0;
    int m_8;
    int m_12;
    CValueString m_16;
    Y090791fc m_20;
    int m_36;
};

S090791fc &S090791fc::operator=(const S090791fc &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_36 = o.m_36;
    }
    return *this;
}

struct S0907547c {
    S0907547c &operator=(const S0907547c &o);
    CValueString m_0;
    CValueString m_4;
    CValueString m_8;
    int m_12;
    int m_16;
    int m_20;
};

S0907547c &S0907547c::operator=(const S0907547c &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
    }
    return *this;
}

struct S09075624 {
    S09075624 &operator=(const S09075624 &o);
    CValueString m_0;
    CValueString m_4;
    CValueString m_8;
    Z09075624 m_12;
};

S09075624 &S09075624::operator=(const S09075624 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
    }
    return *this;
}
