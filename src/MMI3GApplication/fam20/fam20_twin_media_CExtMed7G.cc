/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc _ZN9CHBStringD1Ev=0x08077774 _ZN9ExtMed7E9C1Ev=0x0839b20c */
#include "CHBString.h"

extern "C" void *memset(void *, int, unsigned);

extern char buf0876e3c8[] __asm__("d_09a398e0");
int conv0876e3c8(const CHBString *s, char *buf, int cap, int flags) __asm__("FUN_08c7ac14");

class ExtMed7Conv {
public:
    const char *f0876e3c8(const CHBString *s) __asm__("FUN_0876e3c8");
    int fa876e3c8(const CHBString *s) __asm__("FUN_a876e3c8");
};

const char *ExtMed7Conv::f0876e3c8(const CHBString *s)
{
    memset(buf0876e3c8, 0, 600);
    if (conv0876e3c8(s, buf0876e3c8, 600, 63))
        return buf0876e3c8;
    return s->c_str();
}
