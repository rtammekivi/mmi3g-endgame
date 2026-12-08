/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */

struct S08377814 {
    int m_0;
    int m_4;
    int m_8;
    short m_12;
};

void init08377814(S08377814 *p) __asm__("FUN_08377814");

void init08377814(S08377814 *p)
{
    p->m_0 = 0x3ff;
    p->m_4 = 0;
    p->m_8 = 0;
    p->m_12 = 0;
}

struct ShortBuf {
    short *m_0;
    unsigned m_4;
};

void set08368b44(ShortBuf *b, unsigned i, short v) __asm__("FUN_08368b44");
short get08368cbc(ShortBuf *b, unsigned i) __asm__("FUN_08368cbc");

void set08368b44(ShortBuf *b, const unsigned i, short v)
{
    if (b->m_0 && i < b->m_4)
        b->m_0[i] = v;
}

short get08368cbc(ShortBuf *b, const unsigned i)
{
    short r = 0x7fff;
    if (b->m_0 && i < b->m_4)
        r = b->m_0[i];
    return r;
}

int test08378ca4(void *self, const unsigned *p) __asm__("FUN_08378ca4");

int test08378ca4(void *self, const unsigned *p)
{
    switch (*p) {
    case 1: case 6: case 7: case 8:
        return 1;
    default:
        return 0;
    }
}
