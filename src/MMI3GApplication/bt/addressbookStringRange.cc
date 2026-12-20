/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERK17CHBStringIteratorS2_=0x080784b0 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

struct SPos {
    const char *p;
    ~SPos() {}
    int operator!=(const SPos &o) const { return p != o.p; }
};

SPos findText(const CHBString &s, const CHBString &t) __asm__("FUN_0806a134");
SPos textEnd(const CHBString &s) __asm__("FUN_0806a164");

struct SStringRange {
    CHBStringIterator from;
    CHBStringIterator to;
    CHBString text() const __asm__("FUN_0887d1cc");
    int foundIn(const CHBString &s) const __asm__("FUN_0887d1f4");
};

CHBString SStringRange::text() const
{
    return CHBString(from, to);
}

int SStringRange::foundIn(const CHBString &s) const
{
    SPos at = findText(s, text());
    return at != textEnd(s);
}
