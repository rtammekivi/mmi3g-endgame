/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN1WC1ERK9CHBString=0x08609b1c _ZN1WD1Ev=0x08609ae0 */
#include "CHBString.h"

struct W {
    W(const CHBString &s);
    ~W();
    W &operator=(const W &w) __asm__("FUN_08609dd0");
    CHBString m_s;
    char m_[8];
};

W f08609c98(const CHBString &a, const CHBString &b) __asm__("FUN_08609c98");

W f08609c98(const CHBString &a, const CHBString &b)
{
    return W(a + b);
}

W make08609bb0(char *self, char *x, int n) __asm__("FUN_08609bb0");
int len08609b70(char *p) __asm__("FUN_08609b70");
W f08609c34(char *self, char *x) __asm__("FUN_08609c34");

W f08609c34(char *self, char *x)
{
    return make08609bb0(self, x, len08609b70(self));
}

W &f08609df0(W &w, const CHBString &b) __asm__("FUN_08609df0");

W &f08609df0(W &w, const CHBString &b)
{
    w = W(w.m_s + b);
    return w;
}
