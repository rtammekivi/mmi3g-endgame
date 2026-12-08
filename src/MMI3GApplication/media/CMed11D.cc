/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct HbStr0879cd70 : CHBString {
    CHBString &erase(CHBStringIterator &at, int n) __asm__("FUN_08078860");
};

struct StrReplace0879cd70 {
    void replaceIn(const CHBString &with, CHBString &text) const __asm__("FUN_0879cd70");

    CHBString m_find;
};

void StrReplace0879cd70::replaceIn(const CHBString &with, CHBString &text) const
{
    CHBStringIterator at = text.find(m_find);
    if (text.end() != at) {
        ((HbStr0879cd70 &)text).erase(at, m_find.length());
        text.insert(at, with);
    }
}
