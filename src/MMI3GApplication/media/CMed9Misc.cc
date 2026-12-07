/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void c087942aca(char *o, unsigned ev, char *p) __asm__("FUN_08465b40");
void c087942acb(char *o, unsigned ev, char *p) __asm__("FUN_0844cc74");
void c087942acc(char *o, unsigned ev, char *p) __asm__("FUN_0918d6a4");
struct S087942ac;
void f087942ac(S087942ac *self) __asm__("FUN_087942ac");

struct B087942ac {
    char m_0[4];
};
struct S087942ac {
    char m_0[64];
    char m_64[8];
    char *m_72;
    char *m_76;
    char *m_80;
};
static inline char *at087942ac(S087942ac *s, int off)
{
    return s ? (char *)s + off : 0;
}

void f087942ac(S087942ac *self)
{
    c087942aca(self->m_72, 0x80000001, at087942ac(self, 4));
    c087942acb(self->m_80, 0xc0000000, at087942ac(self, 24));
    c087942acb(self->m_80, 0xc0000004, at087942ac(self, 24));
    c087942acc(self->m_76, 0xc0000000, at087942ac(self, 48));
}

struct S0879e0d0 {
    char m_0[60];
    char *m_60;
};
void a0879e0d0(char *o, unsigned ev, char *p) __asm__("FUN_0918d6a4");
void b0879e0d0(char *o, int v) __asm__("FUN_0918d734");
void c0879e0d0(char *o, char *p) __asm__("FUN_0918d6cc");
void d0879e0d0(S0879e0d0 *o) __asm__("FUN_0879dfb0");
void e0879e0d0(S0879e0d0 *o) __asm__("FUN_0879dcb8");
void f0879e0d0(S0879e0d0 *self, int ev) __asm__("FUN_0879e0d0");

void f0879e0d0(S0879e0d0 *self, int ev)
{
    if (ev == 1) {
        char *s = (char *)self + 32;
        a0879e0d0(self->m_60, 0xc0000000, s);
        a0879e0d0(self->m_60, 0xc0000002, s);
        a0879e0d0(self->m_60, 0xc0000004, s);
        b0879e0d0(self->m_60, 1);
        d0879e0d0(self);
        e0879e0d0(self);
    } else {
        char *p = self ? (char *)self + 32 : 0;
        c0879e0d0(self->m_60, p);
        b0879e0d0(self->m_60, ev);
    }
}
