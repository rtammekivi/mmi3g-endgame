/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct S0918ec7c {
    long long m_0;
    int m_1;
    void init() __asm__("FUN_0918ec7c");
};

void S0918ec7c::init()
{
    m_0 = 0;
    m_1 = 0;
}

struct S0918ecf4 {
    long long m_0;
    long long m_1;
    int m_2;
    int m_3;
    void init() __asm__("FUN_0918ecf4");
};

void S0918ecf4::init()
{
    m_0 = 0;
    m_1 = 0;
    m_2 = 0;
    m_3 = 0;
}

struct S0918ed9a {
    long long m_0;
    long long m_1;
    void init() __asm__("FUN_0918ed9a");
};

void S0918ed9a::init()
{
    m_0 = 0;
    m_1 = 0;
}

struct S0918ef60 {
    long long m_0;
    int m_1;
    int m_2;
    void init() __asm__("FUN_0918ef60");
};

void S0918ef60::init()
{
    m_0 = 0;
    m_1 = 0;
    m_2 = 0;
}

struct S0918ecc4 {
    long long m_0;
    int m_1;
    bool operator==(const S0918ecc4 &o) const __asm__("FUN_0918ecc4");
};

bool S0918ecc4::operator==(const S0918ecc4 &o) const
{
    bool r = true;
    if (this != &o) {
        r = m_0 == o.m_0;
        if (r) {
            r = m_1 == o.m_1;
        }
    }
    return r;
}

struct S0918ed4e {
    long long m_0;
    long long m_1;
    int m_2;
    int m_3;
    bool operator==(const S0918ed4e &o) const __asm__("FUN_0918ed4e");
};

bool S0918ed4e::operator==(const S0918ed4e &o) const
{
    bool r = true;
    if (this != &o) {
        r = m_0 == o.m_0;
        if (r) {
            r = m_1 == o.m_1;
            if (r) {
                r = m_2 == o.m_2;
                if (r) {
                    r = m_3 == o.m_3;
                }
            }
        }
    }
    return r;
}

struct S0918ede6 {
    long long m_0;
    long long m_1;
    bool operator==(const S0918ede6 &o) const __asm__("FUN_0918ede6");
};

bool S0918ede6::operator==(const S0918ede6 &o) const
{
    bool r = true;
    if (this != &o) {
        r = m_0 == o.m_0;
        if (r) {
            r = m_1 == o.m_1;
        }
    }
    return r;
}

struct S0918efae {
    long long m_0;
    int m_1;
    int m_2;
    bool operator==(const S0918efae &o) const __asm__("FUN_0918efae");
};

bool S0918efae::operator==(const S0918efae &o) const
{
    bool r = true;
    if (this != &o) {
        r = m_0 == o.m_0;
        if (r) {
            r = m_1 == o.m_1;
            if (r) {
                r = m_2 == o.m_2;
            }
        }
    }
    return r;
}

struct S0918ec96 {
    long long a;
    int b;
    S0918ec96 &operator=(const S0918ec96 &o) __asm__("FUN_0918ec96");
};
S0918ec96 &S0918ec96::operator=(const S0918ec96 &o)
{
    if (&o != this) {
        a = o.a;
        b = o.b;
    }
    return *this;
}
struct S0918ef7c {
    long long a;
    int b, c;
    S0918ef7c &operator=(const S0918ef7c &o) __asm__("FUN_0918ef7c");
};
S0918ef7c &S0918ef7c::operator=(const S0918ef7c &o)
{
    if (&o != this) {
        a = o.a;
        b = o.b;
        c = o.c;
    }
    return *this;
}

struct B0918ee58 {
    int assign(const B0918ee58 &o) __asm__("FUN_087740e0");
    char m_0[28];
};
struct S0918ee58 : B0918ee58 {
    int m_28;
    S0918ee58 &operator=(const S0918ee58 &o) __asm__("FUN_0918ee58");
};
S0918ee58 &S0918ee58::operator=(const S0918ee58 &o)
{
    if (&o != this) {
        assign(o);
        m_28 = o.m_28;
    }
    return *this;
}

struct B0918eee0 {
    int assign(const B0918eee0 &o) __asm__("FUN_087740e0");
    char m_0[28];
};
struct S0918eee0 : B0918eee0 {
    int m_28;
    S0918eee0 &operator=(const S0918eee0 &o) __asm__("FUN_0918eee0");
};
S0918eee0 &S0918eee0::operator=(const S0918eee0 &o)
{
    if (&o != this) {
        assign(o);
        m_28 = o.m_28;
    }
    return *this;
}

struct B0918ee88 {
    bool eq(const B0918ee88 &o) const __asm__("FUN_09077900");
    char m_0[28];
};
struct S0918ee88 : B0918ee88 {
    int m_28;
    bool operator==(const S0918ee88 &o) const __asm__("FUN_0918ee88");
};
bool S0918ee88::operator==(const S0918ee88 &o) const
{
    bool r = true;
    if (this != &o) {
        r = eq(o);
        if (r)
            r = m_28 == o.m_28;
    }
    return r;
}

struct B0918ef28 {
    bool eq(const B0918ef28 &o) const __asm__("FUN_09077900");
    char m_0[28];
};
struct S0918ef28 : B0918ef28 {
    int m_28;
    bool operator==(const S0918ef28 &o) const __asm__("FUN_0918ef28");
};
bool S0918ef28::operator==(const S0918ef28 &o) const
{
    bool r = true;
    if (this != &o) {
        r = eq(o);
        if (r)
            r = m_28 == o.m_28;
    }
    return r;
}

struct S09193f84 {
    int m_0, m_4;
    char m_8;
    void copy(const S09193f84 &o) __asm__("FUN_09193f84");
};
void S09193f84::copy(const S09193f84 &o)
{
    m_0 = o.m_0;
    m_4 = o.m_4;
    m_8 = o.m_8;
}

struct S091945ba {
    unsigned short m_0;
    unsigned char m_2, m_3;
    bool operator==(const S091945ba &o) const __asm__("FUN_091945ba");
};
bool S091945ba::operator==(const S091945ba &o) const
{
    bool r = true;
    if (this != &o) {
        r = m_0 == o.m_0;
        if (r) {
            r = m_2 == o.m_2;
            if (r)
                r = m_3 == o.m_3;
        }
    }
    return r;
}
