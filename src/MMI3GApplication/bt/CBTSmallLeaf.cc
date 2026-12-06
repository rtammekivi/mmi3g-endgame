/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

unsigned char hexValue(int self, int c) __asm__("FUN_084bbc6a");
unsigned char hexValue(int, int c)
{
    if ((unsigned)(c - 48) <= 9)
        return c - 48;
    if ((unsigned)(c - 65) <= 5)
        return c - 65 + 10;
    if ((unsigned)(c - 97) <= 5)
        return c - 97 + 10;
    return 0;
}

struct Quad {
    char m_a;
    char m_b;
    char m_c;
    short m_d;
    short m_e;
    Quad &operator=(const Quad &o) __asm__("FUN_0848c366");
};

Quad &Quad::operator=(const Quad &o)
{
    if (&o != this) {
        m_a = o.m_a;
        m_b = o.m_b;
        m_c = o.m_c;
        m_d = o.m_d;
        m_e = o.m_e;
    }
    return *this;
}
