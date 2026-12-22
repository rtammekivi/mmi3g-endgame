/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const char emptyText[] __asm__("s_095e5d6c");
extern const char loadingText[] __asm__("s_095e5d70");
extern const char clearText[] __asm__("s_095e5d78");
extern const char unreadableText[] __asm__("s_095e5d80");
extern const char regionText[] __asm__("s_095e5d88");
extern const char noContentText[] __asm__("s_095e5d90");
extern const char premasteredText[] __asm__("s_095e5d98");
extern const char lastClearText[] __asm__("s_095e5d9c");

class CMediaList {
private:
    CHBString flagNames(unsigned flags) __asm__("FUN_0876d8c8");
};

CHBString CMediaList::flagNames(const unsigned flags)
{
    CHBString names(emptyText);
    if (flags >> 1 & 1)
        names.append(loadingText);
    else
        names.append(clearText);
    if (flags >> 2 & 1)
        names.append(unreadableText);
    else
        names.append(clearText);
    if (flags >> 3 & 1)
        names.append(regionText);
    else
        names.append(clearText);
    if (flags >> 4 & 1)
        names.append(noContentText);
    else
        names.append(clearText);
    if (flags >> 5 & 1)
        names.append(premasteredText);
    else
        names.append(lastClearText);
    return names;
}
