/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */
struct CHBString {
    CHBString &operator=(const CHBString &o) __asm__("FUN_080641d0");
    int m_0;
};
struct S09073b14 {
    int m_0, m_4;
    unsigned char m_8, m_9, m_10;
    CHBString m_12, m_16, m_20, m_24;
    S09073b14 &operator=(const S09073b14 &o) __asm__("FUN_09073b14");
};
S09073b14 &S09073b14::operator=(const S09073b14 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_9 = o.m_9;
        m_10 = o.m_10;
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
    }
    return *this;
}
struct S0907a6d8 {
    unsigned char m_0, m_1;
    CHBString m_4, m_8;
    int m_12;
    unsigned char m_16;
    S0907a6d8 &operator=(const S0907a6d8 &o) __asm__("FUN_0907a6d8");
};
S0907a6d8 &S0907a6d8::operator=(const S0907a6d8 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_1 = o.m_1;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16 = o.m_16;
    }
    return *this;
}
struct L0907d60c {
    int assign(const L0907d60c &o) __asm__("FUN_0808ab5c");
    int m_0;
};
struct Sub0907d60c {
    unsigned char a, b, c;
    Sub0907d60c &operator=(const Sub0907d60c &o)
    {
        if (&o != this) {
            a = o.a;
            b = o.b;
            c = o.c;
        }
        return *this;
    }
};
struct S0907d60c {
    int m_0;
    Sub0907d60c m_4;
    int m_8, m_12;
    L0907d60c m_16;
    S0907d60c &operator=(const S0907d60c &o) __asm__("FUN_0907d60c");
};
S0907d60c &S0907d60c::operator=(const S0907d60c &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16.assign(o.m_16);
    }
    return *this;
}

struct S09144454 {
    int a;
    float b, c;
    int d;
    S09144454 &operator=(const S09144454 &o) __asm__("FUN_09144454");
    bool operator==(const S09144454 &o) const __asm__("FUN_09144494");
};
S09144454 &S09144454::operator=(const S09144454 &o)
{
    if (&o != this) {
        a = o.a;
        b = o.b;
        c = o.c;
        d = o.d;
    }
    return *this;
}
bool S09144454::operator==(const S09144454 &o) const
{
    bool r = true;
    if (this != &o) {
        r = a == o.a;
        if (r) {
            r = b == o.b;
            if (r) {
                r = c == o.c;
                if (r)
                    r = d == o.d;
            }
        }
    }
    return r;
}

struct S0907b8f4 {
    unsigned char m_0;
    int m_4, m_8;
    CHBString m_12, m_16;
    unsigned char m_20;
    int m_24, m_28;
    S0907b8f4 &operator=(const S0907b8f4 &o) __asm__("FUN_0907b8f4");
};
S0907b8f4 &S0907b8f4::operator=(const S0907b8f4 &o)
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

struct S09154af6 {
    unsigned char a, b, c, d;
    int e;
    bool operator==(const S09154af6 &o) const __asm__("FUN_09154af6");
};
bool S09154af6::operator==(const S09154af6 &o) const
{
    bool r = true;
    if (this != &o) {
        r = a == o.a;
        if (r) {
            r = b == o.b;
            if (r) {
                r = c == o.c;
                if (r) {
                    r = d == o.d;
                    if (r)
                        r = e == o.e;
                }
            }
        }
    }
    return r;
}

struct S09074d2e {
    unsigned short a, b;
    unsigned char c;
    unsigned short d;
    unsigned char e;
    bool operator==(const S09074d2e &o) const __asm__("FUN_09074d2e");
};
bool S09074d2e::operator==(const S09074d2e &o) const
{
    bool r = true;
    if (this != &o) {
        r = a == o.a;
        if (r) {
            r = b == o.b;
            if (r) {
                r = c == o.c;
                if (r) {
                    r = d == o.d;
                    if (r)
                        r = e == o.e;
                }
            }
        }
    }
    return r;
}

void *cpy091a5f58(void *, const void *, unsigned) __asm__("FUN_08049910");
struct S091a5f58 {
    int m_0;
    CHBString m_4, m_8;
    int m_12, m_16;
    char m_20[8];
    char m_28[8];
    S091a5f58 &operator=(const S091a5f58 &o) __asm__("FUN_091a5f58");
};
S091a5f58 &S091a5f58::operator=(const S091a5f58 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16 = o.m_16;
        cpy091a5f58(m_20, o.m_20, 7);
        cpy091a5f58(m_28, o.m_28, 7);
    }
    return *this;
}

struct T09144260 {
    int assign(const T09144260 &o) __asm__("FUN_09144184");
    char m_0[32];
};
struct S09144260 {
    int m_0, m_4, m_8, m_12, m_16, m_20, m_24, m_28;
    T09144260 m_32, m_64;
    int m_96, m_100;
    S09144260 &operator=(const S09144260 &o) __asm__("FUN_09144260");
};
S09144260 &S09144260::operator=(const S09144260 &o)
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
        m_32.assign(o.m_32);
        m_64.assign(o.m_64);
        m_96 = o.m_96;
        m_100 = o.m_100;
    }
    return *this;
}

struct S0913f9b8 {
    CHBString m_0, m_4, m_8, m_12, m_16, m_20, m_24;
    S0913f9b8 &operator=(const S0913f9b8 &o) __asm__("FUN_0913f9b8");
};
S0913f9b8 &S0913f9b8::operator=(const S0913f9b8 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
    }
    return *this;
}
