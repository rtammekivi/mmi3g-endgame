/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
void *opnew(unsigned) __asm__("FUN_0807e738");
extern const char s0856efb0[] __asm__("s_09563910");
void g0856efb0(void *, char *, int, int, int, int, int, const CHBString *, int) __asm__("FUN_0856f618");
extern const char sa085c9ddc[] __asm__("s_0958a89c");
extern const char sb085c9ddc[] __asm__("s_0958a8ac");
extern const char sc085c9ddc[] __asm__("s_0958a8b0");
extern char vt085c9ddc[] __asm__("d_0958a860");
void g085c9ddc(char *, const CHBString &, const CHBString &, const CHBString &, int) __asm__("FUN_08c79710");
extern const char s086ef0d0[] __asm__("s_095cff8c");
extern char vt086ef0d0[] __asm__("d_095cfddc");
void g1086ef0d0(char *) __asm__("FUN_0808581c");
void g2086ef0d0(char *, char *, const CHBString &) __asm__("FUN_086ed008");
char *f0856efb0(int, char *a) __asm__("FUN_0856efb0");
char *f0856efb0(int, char *a)
{
    CHBString s(s0856efb0);
    char *p = (char *)opnew(0x338);
    if (p)
        g0856efb0(p, a, 0, 1, 0, 0, 1, &s, 20);
    return p ? p + 8 : 0;
}

void f085c9ddc(char *self) __asm__("FUN_085c9ddc");
void f085c9ddc(char *self)
{
    g085c9ddc(self, CHBString(sa085c9ddc), CHBString(sb085c9ddc), CHBString(sc085c9ddc), 1);
    *(int *)self = (int)vt085c9ddc;
}

void f086ef0d0(char *self, int a) __asm__("FUN_086ef0d0");
void f086ef0d0(char *self, int a)
{
    g1086ef0d0(self);
    *(int *)(self + 16) = a;
    *(int *)self = (int)vt086ef0d0;
    {
        char *o = self + 20;
        CHBString s(s086ef0d0);
        g2086ef0d0(o, self, s);
    }
    *(int *)(self + 36) = 0;
    *(int *)(self + 40) = -1;
    *(char *)(self + 44) = 0;
}
