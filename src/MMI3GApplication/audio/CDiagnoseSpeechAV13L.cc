/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CHBString.h"

struct S0860cd3c {
    int m_0;
    int m_4;
    int m_8;
    char m_c[12];
};

extern const char s0860cd3c[] __asm__("s_095a5a54");
void a08640f04(char *p, const CHBString &a, const CHBString &b, const CHBString &c, const CHBString &d, const CHBString &e,
               const CHBString &f, const CHBString &g, int h, int i) __asm__("FUN_08640f04");
void f0860cd3c(S0860cd3c *self) __asm__("FUN_0860cd3c");

void f0860cd3c(S0860cd3c *self)
{
    self->m_0 = 0;
    self->m_4 = 0;
    self->m_8 = 0;
    a08640f04(self->m_c, CHBString(s0860cd3c), CHBString(s0860cd3c), CHBString(s0860cd3c), CHBString(s0860cd3c),
              CHBString(s0860cd3c), CHBString(s0860cd3c), CHBString(s0860cd3c), -1, -1);
}
