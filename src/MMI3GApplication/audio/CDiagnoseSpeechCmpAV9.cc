/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN1WC1Ev=0x08609af8 _ZN1WD1Ev=0x08609ae0 */
#include "CHBString.h"

struct W {
    W();
    ~W();
    const CHBString &get() __asm__("FUN_08609d1c");
    char m_[12];
};

bool eq08609d2c(const CHBString *s) __asm__("FUN_08609d2c");
bool ne08609d74(const CHBString *s) __asm__("FUN_08609d74");

bool eq08609d2c(const CHBString *s)
{
    W w;
    return *s == w.get();
}

bool ne08609d74(const CHBString *s)
{
    W w;
    return *s != w.get();
}
