/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct S087a4b6a {
    char m_0[8];
    short m_8;
    char m_a[6];
    int m_16;
};
void f087a4b6a(S087a4b6a *self) __asm__("FUN_087a4b6a");

void f087a4b6a(S087a4b6a *self)
{
    short f = self->m_8;
    if ((f >> 1) & 1)
        self->m_8 |= 4;
    else
        self->m_8 = 4;
    self->m_16 = 1;
}

struct S087a4bda {
    char m_0[8];
    unsigned short m_8;
    short m_a;
    char m_c[4];
    int m_16;
};
void f087a4bda(S087a4bda *self) __asm__("FUN_087a4bda");

void f087a4bda(S087a4bda *self)
{
    unsigned short f = self->m_8;
    if ((f >> 1) & 1)
        self->m_a |= 4;
    else
        self->m_a = 4;
    self->m_16 = 1;
}
