/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct CHBString {
    CHBString &operator=(const CHBString &o) __asm__("FUN_080641d0");
    bool operator==(const CHBString &o) const __asm__("FUN_0806d7e8");
    int m_0;
};
void *cpy(void *, const void *, unsigned) __asm__("FUN_08049910");

struct S0907aaa4 {
    unsigned char m_0;
    CHBString m_4;
    CHBString m_8;
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    CHBString m_28;
    S0907aaa4 &operator=(const S0907aaa4 &o) __asm__("FUN_0907aaa4");
};
S0907aaa4 &S0907aaa4::operator=(const S0907aaa4 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
        m_28 = o.m_28;
    }
    return *this;
}

struct B09076380 {
    void operator=(const B09076380 &o) __asm__("FUN_09075d7c");
    char m_0[16];
};
struct S09076380 : B09076380 {
    int m_16;
    unsigned short m_20;
    int m_24;
    unsigned short m_28;
    CHBString m_32;
    CHBString m_36;
    CHBString m_40;
    unsigned char m_44;
    S09076380 &operator=(const S09076380 &o) __asm__("FUN_09076380");
};
S09076380 &S09076380::operator=(const S09076380 &o)
{
    if (&o != this) {
        B09076380::operator=(o);
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
        m_28 = o.m_28;
        m_32 = o.m_32;
        m_36 = o.m_36;
        m_40 = o.m_40;
        m_44 = o.m_44;
    }
    return *this;
}

struct S091a5de0 {
    int m_0;
    CHBString m_4;
    CHBString m_8;
    int m_12;
    int m_16;
    CHBString m_20;
    char m_24[8];
    unsigned char m_32;
    unsigned char m_33;
    unsigned char m_34;
    S091a5de0 &operator=(const S091a5de0 &o) __asm__("FUN_091a5de0");
};
S091a5de0 &S091a5de0::operator=(const S091a5de0 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
        cpy(m_24, o.m_24, 7);
        m_32 = o.m_32;
        m_33 = o.m_33;
        m_34 = o.m_34;
    }
    return *this;
}

struct S09075934 {
    int m_0;
    CHBString m_4;
    CHBString m_8;
    int m_12;
    unsigned short m_16;
    unsigned char m_18;
    unsigned char m_19;
    unsigned char m_20;
    unsigned char m_21;
    unsigned char m_22;
    S09075934 &operator=(const S09075934 &o) __asm__("FUN_09075934");
};
S09075934 &S09075934::operator=(const S09075934 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_18 = o.m_18;
        m_19 = o.m_19;
        m_20 = o.m_20;
        m_21 = o.m_21;
        m_22 = o.m_22;
    }
    return *this;
}

struct S09170fb0 {
    int m_0;
    unsigned char m_4;
    unsigned char m_5;
    CHBString m_8;
    int m_12;
    int m_16;
    int m_20;
    unsigned char m_24;
    unsigned char m_25;
    unsigned char m_26;
    unsigned char m_27;
    int m_28;
    S09170fb0 &operator=(const S09170fb0 &o) __asm__("FUN_09170fb0");
};
S09170fb0 &S09170fb0::operator=(const S09170fb0 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_5 = o.m_5;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
        m_25 = o.m_25;
        m_26 = o.m_26;
        m_27 = o.m_27;
        m_28 = o.m_28;
    }
    return *this;
}

struct S0913fa94 {
    CHBString m_0, m_4, m_8, m_12, m_16, m_20, m_24;
    bool operator==(const S0913fa94 &o) const __asm__("FUN_0913fa94");
};
bool S0913fa94::operator==(const S0913fa94 &o) const
{
    bool r = true;
    if (this != &o) {
        r = m_0 == o.m_0;
        if (r) {
            r = m_4 == o.m_4;
            if (r) {
                r = m_8 == o.m_8;
                if (r) {
                    r = m_12 == o.m_12;
                    if (r) {
                        r = m_16 == o.m_16;
                        if (r) {
                            r = m_20 == o.m_20;
                            if (r)
                                r = m_24 == o.m_24;
                        }
                    }
                }
            }
        }
    }
    return r;
}

struct T09073940 { int cmp(const T09073940 &o) const __asm__("FUN_0813706c"); int x; };
struct S09073940 {
    int a, b;
    unsigned c : 24;
    T09073940 m_12, m_16, m_20, m_24;
    bool operator==(const S09073940 &o) const __asm__("FUN_09073940");
};
bool S09073940::operator==(const S09073940 &o) const
{
    bool r = true;
    if (this != &o) {
        if (!(a == o.a && b == o.b && c == o.c && !m_12.cmp(o.m_12) && !m_16.cmp(o.m_16) && !m_20.cmp(o.m_20)
              && !m_24.cmp(o.m_24)))
            r = false;
    }
    return r;
}
