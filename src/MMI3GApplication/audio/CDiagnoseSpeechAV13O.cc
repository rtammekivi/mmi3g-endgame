/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9R08609e5cC1EPKv=0x08609b84 */
#include "CHBString.h"

struct R08609e5c {
    R08609e5c(const void *p);
    ~R08609e5c();
    int fn() __asm__("FUN_08078b58");
    int m_;
};
R08609e5c f08609e5c(const void *p) __asm__("FUN_08609e5c");

R08609e5c f08609e5c(const void *p)
{
    R08609e5c r(p);
    r.fn();
    return r;
}

int g086e3444(CHBString *s, CHBStringIterator *it, CHBString *t) __asm__("FUN_086e3444");
int f08609b40(CHBString *self, const CHBString &s) __asm__("FUN_08609b40");

int f08609b40(CHBString *self, const CHBString &s)
{
    CHBStringIterator it = self->findLast(s);
    return g086e3444(self, &it, self);
}
