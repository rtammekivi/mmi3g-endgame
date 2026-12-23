/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZNK12CRBDiagTimer10functionIdEPKc=0x093ad020 _ZNK12CRBDiagTimer12functionNameEi=0x093ad074 */
#include "CRBDiagTimer.h"

int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");

extern const char textStart[] __asm__("s_09a254b0");
extern const char textStop[] __asm__("s_09a254b8");
extern const char textExpired[] __asm__("s_09a254c0");
extern const char textNoFunction[] __asm__("s_09a254c8");

int CRBDiagTimer::functionId(const char *name) const
{
    if (!compareTextIgnoreCase(textStart, name))
        return FunctionStart;
    if (!compareTextIgnoreCase(textStop, name))
        return FunctionStop;
    if (!compareTextIgnoreCase(textExpired, name))
        return FunctionExpired;
    return NoFunction;
}

const char *CRBDiagTimer::functionName(int function) const
{
    switch (function) {
    case FunctionStart:
        return textStart;
    case FunctionStop:
        return textStop;
    case FunctionExpired:
        return textExpired;
    default:
        return textNoFunction;
    }
}
