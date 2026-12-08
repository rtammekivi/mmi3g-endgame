/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

extern const char lit0879cec8[] __asm__("s_095ffc48");
int dist0879cec8(const CHBStringIterator *a, const CHBStringIterator *b) __asm__("FUN_08077994");
CHBString left0879cec8(CHBString *s, int n) __asm__("FUN_080793a8");

void f0879cec8(CHBString *self) __asm__("FUN_0879cec8");

void f0879cec8(CHBString *self)
{
    CHBString s(lit0879cec8);
    CHBStringIterator x = self->findLast(s);
    if (x != self->end()) {
        int n;
        {
            CHBStringIterator z = self->begin();
            n = dist0879cec8(&x, &z);
        }
        if (n > 0) {
            CHBString t = left0879cec8(self, n);
            *self = t;
        }
    }
}
