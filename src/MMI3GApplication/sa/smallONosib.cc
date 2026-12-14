/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const char empty0907d1f8[] __asm__("d_0998dea8");
void base0907d1f8(char *) __asm__("FUN_0907ce6c");
struct Str0907d1f8 {
    Str0907d1f8(const char *s) __asm__("FUN_08078040");
    int m_0;
};
void str0907d1f8(char *, const char *) __asm__("FUN_08078040");
struct S0907d1f8 {
    char m_0[8];
    int m_8;
    unsigned char m_12, m_13;
    int m_16;
};
void f0907d1f8(S0907d1f8 *self) __asm__("FUN_0907d1f8");
void f0907d1f8(S0907d1f8 *self)
{
    base0907d1f8((char *)self);
    self->m_8 = 0;
    self->m_12 = 0;
    self->m_13 = 0;
    self->m_16 = 0;
    str0907d1f8((char *)self + 20, empty0907d1f8);
    str0907d1f8((char *)self + 24, empty0907d1f8);
    str0907d1f8((char *)self + 28, empty0907d1f8);
    str0907d1f8((char *)self + 32, empty0907d1f8);
}

extern const CHBTraceInfo ti09076f6c __asm__("d_09d7e310");
extern const char fmt09076f6c[] __asm__("s_0998d270");
struct S09076f6c {
    int m_0;
    const char *m_4;
    unsigned short m_8;
    unsigned char m_10;
    void dump() __asm__("FUN_09076f6c");
};
void S09076f6c::dump()
{
    CHBTrace t(&ti09076f6c);
    if (t.isEnabled(64))
        t.debug(fmt09076f6c, m_0, m_4 + 17, m_8, m_10);
}

int chk0905e6bc(char *, int) __asm__("FUN_0806ee98");
void a0905e6bc(char *, int *, int, int) __asm__("FUN_0806f254");
void b0905e6bc(char *, int *) __asm__("FUN_0905e66c");
int f0905e6bc(char *self, int *a, int b, int c) __asm__("FUN_0905e6bc");
int f0905e6bc(char *self, int *a, int b, int c)
{
    int r = 0;
    if (chk0905e6bc(self, b)) {
        a[1] = c;
        b0905e6bc(self, a);
    } else {
        a0905e6bc(self, a, c, b);
        r = 1;
    }
    return r;
}
