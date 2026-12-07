/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct T3 {
    short m_0;
    short m_2;
    short m_4;
};

struct K0836a740 {
    char m_pad[16];
    unsigned short m_10;
    T3 m_12;
};

int eq0836a704(const T3 *a, const T3 *b) __asm__("FUN_0836a704");

int f0836a740(K0836a740 *self, const unsigned char *b, const T3 *c) __asm__("FUN_0836a740");

int f0836a740(K0836a740 *self, const unsigned char *b, const T3 *c)
{
    int r = 0;
    if (*b == self->m_10) {
        if (eq0836a704(c, &self->m_12))
            r = 1;
    }
    return r;
}
