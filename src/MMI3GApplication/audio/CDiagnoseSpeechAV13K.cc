/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN1XC1Ev=0x08085636 _ZN1XD1Ev=0x0808588c */
#include "CHBString.h"

struct X {
    X();
    ~X();
    char m_[16];
};

void a08630940(char *s) __asm__("FUN_08630940");
int b0869ef60(X *x, CHBString *s) __asm__("FUN_0869ef60");
void c08630d2c(char *s, X *x, int *v) __asm__("FUN_08630d2c");
void f0860c734(char *self) __asm__("FUN_0860c734");

void f0860c734(char *self)
{
    char *s = self + 40;
    a08630940(s);
    X x;
    CHBString str;
    int v = b0869ef60(&x, &str);
    c08630d2c(s, &x, &v);
}

struct Ev {
    char *m_0;
};
void a086a54e4(char *p) __asm__("FUN_086a54e4");
CHBString get086a843c(char *p) __asm__("FUN_086a843c");
void set086300b0(char *s, CHBString *str) __asm__("FUN_086300b0");
void f0860a740(char *self, Ev *ev) __asm__("FUN_0860a740");

void f0860a740(char *self, Ev *ev)
{
    if (*(int *)(ev->m_0 + 12))
        a086a54e4(self + 0x468);
    char *s = self + 40;
    CHBString str = get086a843c(self + 0x468);
    set086300b0(s, &str);
}
