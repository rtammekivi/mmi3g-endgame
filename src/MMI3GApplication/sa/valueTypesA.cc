/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct S09182582 {
    long long m_0;
    int m_8;
    bool operator==(const S09182582 &o) const __asm__("FUN_09182582");
};
bool S09182582::operator==(const S09182582 &o) const
{
    bool r = true;
    if (this != &o) {
        r = m_0 == o.m_0;
        if (r)
            r = m_8 == o.m_8;
    }
    return r;
}
struct S091825fa {
    long long m_0;
    int m_8;
    bool operator==(const S091825fa &o) const __asm__("FUN_091825fa");
};
bool S091825fa::operator==(const S091825fa &o) const
{
    bool r = true;
    if (this != &o) {
        r = m_0 == o.m_0;
        if (r)
            r = m_8 == o.m_8;
    }
    return r;
}

struct S091825cc {
    int a, b, c;
    S091825cc &operator=(const S091825cc &o) __asm__("FUN_091825cc");
};
S091825cc &S091825cc::operator=(const S091825cc &o)
{
    if (&o != this) {
        int x = o.a; int y = o.b; a = x; int z = o.c; b = y; c = z;
    }
    return *this;
}
