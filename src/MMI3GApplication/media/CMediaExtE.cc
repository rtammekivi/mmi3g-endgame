/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern char hbEmpty085d4334[] __asm__("d_09a31390");
void f085d4334(char **self) __asm__("FUN_085d4334");

void f085d4334(char **self)
{
    self[2] = hbEmpty085d4334;
    self[3] = hbEmpty085d4334;
    self[4] = hbEmpty085d4334;
    self[5] = hbEmpty085d4334;
    self[6] = hbEmpty085d4334;
    self[7] = hbEmpty085d4334;
    self[8] = hbEmpty085d4334;
    self[9] = hbEmpty085d4334;
    self[10] = hbEmpty085d4334;
}

struct S085d74c4 {
    int m_0;
    int m_4;
    short m_8;
};

int sub080641d0(S085d74c4 *d, const S085d74c4 *s) __asm__("FUN_080641d0");
S085d74c4 *f085d74c4(S085d74c4 *d, const S085d74c4 *s) __asm__("FUN_085d74c4");

S085d74c4 *f085d74c4(S085d74c4 *d, const S085d74c4 *s)
{
    sub080641d0(d, s);
    d->m_4 = s->m_4;
    d->m_8 = s->m_8;
    return d;
}

extern const unsigned char flag085d15b8 __asm__("d_0958bde0");
extern char vt085d15b8[] __asm__("d_0958bc88");
void base085d15b8(void *p, int a, int b) __asm__("FUN_08f83fc4");
void f085d15b8(char *self, int a, int b) __asm__("FUN_085d15b8");

void f085d15b8(char *self, int a, int b)
{
    base085d15b8(self, flag085d15b8, a);
    *(char **)self = vt085d15b8;
    *(int *)(self + 64 + 8) = b;
}
