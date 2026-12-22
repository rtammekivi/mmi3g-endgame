/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void escapeVoiceName(CHBString &name) __asm__("FUN_085cbafc");

extern const char sBackslash[] __asm__("s_0958ad20");
extern const char sQuote[] __asm__("s_0958ad24");

void escapeVoiceName(CHBString &name)
{
    CHBStringIterator it;
    it = name.begin();
    while (it != name.end()) {
        it = name.find(CHBString(sBackslash), it);
        if (it != name.end()) {
            name.insert(it, CHBString(sBackslash));
            it.advance(it, 2);
        }
    }
    it = name.begin();
    while (it != name.end()) {
        it = name.find(CHBString(sQuote), it);
        if (it != name.end()) {
            name.insert(it, CHBString(sBackslash));
            it.advance(it, 2);
        }
    }
}
