/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct CHBString {
    CHBString &operator=(const CHBString &o) __asm__("FUN_080641d0");
    bool operator==(const CHBString &o) const __asm__("FUN_0806d7e8");
    int m_0;
};
struct T09144314 {
    bool operator==(const T09144314 &o) const __asm__("FUN_091441b8");
    char m_0[32];
};

struct S09074c28 {
    unsigned char a;
    int b;
    int c;
    int d;
    int e;
    unsigned char f;
    unsigned char g;
    unsigned char h;
    unsigned short i;
    bool operator==(const S09074c28 &o) const __asm__("FUN_09074c28");
};
bool S09074c28::operator==(const S09074c28 &o) const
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
                    if (r) {
                        r = e == o.e;
                        if (r) {
                            r = f == o.f;
                            if (r) {
                                r = g == o.g;
                                if (r) {
                                    r = h == o.h;
                                    if (r) {
                                        r = i == o.i;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return r;
}

struct S09144314 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    T09144314 m_32;
    T09144314 m_64;
    int m_96;
    int m_100;
    bool operator==(const S09144314 &o) const __asm__("FUN_09144314");
};
bool S09144314::operator==(const S09144314 &o) const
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
                            if (r) {
                                r = m_24 == o.m_24;
                                if (r) {
                                    r = m_28 == o.m_28;
                                    if (r) {
                                        r = m_32 == o.m_32;
                                        if (r) {
                                            r = m_64 == o.m_64;
                                            if (r) {
                                                r = m_96 == o.m_96;
                                                if (r) {
                                                    r = m_100 == o.m_100;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return r;
}

struct S0915fc2c {
    unsigned char a;
    unsigned char b;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    bool operator==(const S0915fc2c &o) const __asm__("FUN_0915fc2c");
};
bool S0915fc2c::operator==(const S0915fc2c &o) const
{
    bool r = true;
    if (this != &o) {
        r = a == o.a;
        if (r) {
            r = b == o.b;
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
                                if (r) {
                                    r = m_24 == o.m_24;
                                    if (r) {
                                        r = m_28 == o.m_28;
                                        if (r) {
                                            r = m_32 == o.m_32;
                                            if (r) {
                                                r = m_36 == o.m_36;
                                                if (r) {
                                                    r = m_40 == o.m_40;
                                                    if (r) {
                                                        r = m_44 == o.m_44;
                                                        if (r) {
                                                            r = m_48 == o.m_48;
                                                            if (r) {
                                                                r = m_52 == o.m_52;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return r;
}

struct S09171068 {
    int a;
    char b;
    char c;
    CHBString s;
    int d;
    int e;
    int f;
    char g;
    char h;
    char i;
    char j;
    int k;
    bool operator==(const S09171068 &o) const __asm__("FUN_09171068");
};
bool S09171068::operator==(const S09171068 &o) const
{
    bool r = true;
    if (this != &o) {
        r = a == o.a;
        if (r) {
            r = b == o.b;
            if (r) {
                r = c == o.c;
                if (r) {
                    r = s == o.s;
                    if (r) {
                        r = d == o.d;
                        if (r) {
                            r = e == o.e;
                            if (r) {
                                r = f == o.f;
                                if (r) {
                                    r = g == o.g;
                                    if (r) {
                                        r = h == o.h;
                                        if (r) {
                                            r = i == o.i;
                                            if (r) {
                                                r = j == o.j;
                                                if (r) {
                                                    r = k == o.k;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return r;
}

struct S09074df0 {
    unsigned char m_0;
    unsigned char m_1;
    int m_4;
    unsigned char m_8;
    unsigned char m_9;
    int m_12;
    unsigned char m_16;
    unsigned char m_17;
    int m_20;
    unsigned char m_24;
    unsigned char m_25;
    int m_28;
    unsigned char m_32;
    unsigned char m_33;
    int m_36;
    bool operator==(const S09074df0 &o) const __asm__("FUN_09074df0");
};
bool S09074df0::operator==(const S09074df0 &o) const
{
    bool r = true;
    if (this != &o) {
        r = m_0 == o.m_0;
        if (r) {
            r = m_1 == o.m_1;
            if (r) {
                r = m_4 == o.m_4;
                if (r) {
                    r = m_8 == o.m_8;
                    if (r) {
                        r = m_9 == o.m_9;
                        if (r) {
                            r = m_12 == o.m_12;
                            if (r) {
                                r = m_16 == o.m_16;
                                if (r) {
                                    r = m_17 == o.m_17;
                                    if (r) {
                                        r = m_20 == o.m_20;
                                        if (r) {
                                            r = m_24 == o.m_24;
                                            if (r) {
                                                r = m_25 == o.m_25;
                                                if (r) {
                                                    r = m_28 == o.m_28;
                                                    if (r) {
                                                        r = m_32 == o.m_32;
                                                        if (r) {
                                                            r = m_33 == o.m_33;
                                                            if (r) {
                                                                r = m_36 == o.m_36;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return r;
}

struct T09073bfc { int cmp(const T09073bfc &o) const __asm__("FUN_0813706c"); int x; };
struct L09073bfc { bool eq(const L09073bfc &o) const __asm__("FUN_08089808"); int x; };
struct S09073bfc {
    unsigned char a;
    int b;
    T09073bfc m_8, m_12, m_16, m_20, m_24, m_28, m_32, m_36, m_40;
    L09073bfc m_44;
    bool operator==(const S09073bfc &o) const __asm__("FUN_09073bfc");
};
bool S09073bfc::operator==(const S09073bfc &o) const
{
    bool r = true;
    if (this != &o) {
        if (!(b == o.b && a == o.a && !m_8.cmp(o.m_8) && !m_12.cmp(o.m_12) && !m_16.cmp(o.m_16) && !m_20.cmp(o.m_20)
              && !m_24.cmp(o.m_24) && !m_28.cmp(o.m_28) && !m_32.cmp(o.m_32) && !m_36.cmp(o.m_36)
              && !m_40.cmp(o.m_40) && m_44.eq(o.m_44) == 1))
            r = false;
    }
    return r;
}

struct L09073eb0 { int assign(const L09073eb0 &o) __asm__("FUN_08086194"); int x; };
struct S09073eb0 {
    unsigned char a;
    int b;
    CHBString m_8, m_12, m_16, m_20, m_24, m_28, m_32, m_36, m_40;
    L09073eb0 m_44;
    S09073eb0 &operator=(const S09073eb0 &o) __asm__("FUN_09073eb0");
};
S09073eb0 &S09073eb0::operator=(const S09073eb0 &o)
{
    if (&o != this) {
        b = o.b;
        a = o.a;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
        m_28 = o.m_28;
        m_32 = o.m_32;
        m_36 = o.m_36;
        m_40 = o.m_40;
        m_44.assign(o.m_44);
    }
    return *this;
}
