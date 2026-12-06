/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

class Names {
public:
    CHBString get0881f7d8() const __asm__("FUN_0881f7d8");
    CHBString get0881f7fc() const __asm__("FUN_0881f7fc");
    CHBString get0881f840() const __asm__("FUN_0881f840");
    CHBString get0881f864() const __asm__("FUN_0881f864");
    CHBString get0881f888() const __asm__("FUN_0881f888");
    CHBString get0881f8ac() const __asm__("FUN_0881f8ac");
};

CHBString Names::get0881f7d8() const
{
    return *(const CHBString *)((const char *)this + 12);
}

CHBString Names::get0881f7fc() const
{
    return *(const CHBString *)((const char *)this + 44);
}

CHBString Names::get0881f840() const
{
    return *(const CHBString *)((const char *)this + 24);
}

CHBString Names::get0881f864() const
{
    return *(const CHBString *)((const char *)this + 28);
}

CHBString Names::get0881f888() const
{
    return *(const CHBString *)((const char *)this + 32);
}

CHBString Names::get0881f8ac() const
{
    return *(const CHBString *)((const char *)this + 40);
}
