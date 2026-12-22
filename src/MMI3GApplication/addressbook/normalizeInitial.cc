/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: .text.FUN_08889160=0x08889160 _ZGVZ16normalizeInitialR9CHBStringE6sharpS=0x09cff85c _ZN9CHBStringD1Ev=0x08077774 _ZZ16normalizeInitialR9CHBStringE6sharpS=0x09cff864 __tcf_0=0x08889160 atexit=0x0804bfac */
#include "CADBSpellerBase.h"

CHBString characterString(const wchar_t *characters, int count) __asm__("FUN_08c7ac6c");
extern const wchar_t sharpSCharacter[] __asm__("d_09684ecc");
void replaceAll(CHBString &text, const CHBString &pattern, const CHBString &prefix) __asm__("FUN_0888917c");
CHBString characterFrom(const CHBString &s, const CHBStringIterator &at, unsigned n) __asm__("FUN_080790b8");
CHBString &removeCharacters(CHBString &s, CHBStringIterator &at, unsigned n) __asm__("FUN_08078860");

void replaceAll(CHBString &text, const CHBString &pattern, const CHBString &prefix)
{
    CHBStringIterator at = text.find(pattern);
    while (at != text.end()) {
        text.insert(at, prefix);
        at.advance(at, prefix.length() + 1);
        at = text.find(pattern, at);
    }
}

void normalizeInitial(CHBString &text)
{
    static const CHBString sharpS = characterString(sharpSCharacter, 1);
    CHBString upper;
    CHBStringIterator at = text.begin();
    while (at != text.end()) {
        upper = characterFrom(text, at, 1);
        if (upper != sharpS) {
            toLowerCase(upper);
            removeCharacters(text, at, 1);
            text.insert(at, upper);
        }
        at++;
    }
}
