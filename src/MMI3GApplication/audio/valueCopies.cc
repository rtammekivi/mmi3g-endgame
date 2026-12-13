/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9T090e896cC1ERKS_=0x090e8930 _ZN9S090e896cC1ERKS_=0x090e896c _ZN9T090e9e28C1ERKS_=0x090e9e14 _ZN9S090e9e28C1ERKS_=0x090e9e28 */

struct T090e896c {
    T090e896c(const T090e896c &o);
    int m_0;
};

struct S090e896c {
    S090e896c(const S090e896c &o);
    long long m_0;
    T090e896c m_8;
};

S090e896c::S090e896c(const S090e896c &o) : m_0(o.m_0), m_8(o.m_8)
{
}

struct T090e9e28 {
    T090e9e28(const T090e9e28 &o);
    int m_0;
};

struct S090e9e28 {
    S090e9e28(const S090e9e28 &o);
    long long m_0;
    T090e9e28 m_8;
};

S090e9e28::S090e9e28(const S090e9e28 &o) : m_0(o.m_0), m_8(o.m_8)
{
}

struct S0907c398 {
    int compare(const S0907c398 &o) const __asm__("FUN_0907c398");
    int m_0;
    unsigned char m_4;
};

int S0907c398::compare(const S0907c398 &o) const
{
    if (m_4 > o.m_4)
        return 1;
    if (m_4 < o.m_4)
        return -1;
    return 0;
}

struct W090737f4 {
    W090737f4 &operator=(const W090737f4 &o) __asm__("FUN_080641d0");
    int m_0;
};

struct S090737f4 {
    S090737f4 &operator=(const S090737f4 &o) __asm__("FUN_090737f4");
    short m_0;
    W090737f4 m_4;
};

S090737f4 &S090737f4::operator=(const S090737f4 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
    }
    return *this;
}

struct W09075d7c {
    W09075d7c &operator=(const W09075d7c &o) __asm__("FUN_080641d0");
    int m_0;
};

struct S09075d7c {
    void assign(const S09075d7c &o) __asm__("FUN_09075d7c");
    short m_0;
    char m_2;
    short m_4;
    W09075d7c m_8;
    W09075d7c m_12;
};

void S09075d7c::assign(const S09075d7c &o)
{
    m_0 = o.m_0;
    m_2 = o.m_2;
    m_4 = o.m_4;
    m_8 = o.m_8;
    m_12 = o.m_12;
}
