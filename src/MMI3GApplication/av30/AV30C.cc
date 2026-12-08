/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN1WC1ERK9CHBString=0x08609b1c _ZN1WC1EPKc=0x08609af8 _ZN1WD1Ev=0x08609ae0 */
#include "CHBString.h"

struct W {
    W(const CHBString &s);
    W(const char *s);
    ~W();
    W &operator=(const W &w) __asm__("FUN_08609dd0");
    W conv() __asm__("FUN_086e34c8");
    int eq(const W &w) __asm__("FUN_086e3630");
    char m_[12];
};

extern const char sa0860b178[] __asm__("s_095a5a90");
extern const char sb0860b178[] __asm__("s_095a5a98");

int f0860b178(CHBString *self) __asm__("FUN_0860b178");
int f0860b178(CHBString *self)
{
    if (self->length() > 3u) {
        W w(self->mid(5));
        w = w.conv();
        return w.eq(W(sa0860b178)) || w.eq(W(sb0860b178));
    }
    return 0;
}
