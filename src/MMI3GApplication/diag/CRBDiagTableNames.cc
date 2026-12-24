/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZNK12CRBDiagTable10functionIdEPKc=0x093ad370 */
#include "CRBDiagTable.h"

int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");

extern const char textMap[] __asm__("s_09a25534");
extern const char textMapReverse[] __asm__("s_09a25538");
extern const char textMapUnsigned[] __asm__("s_09a25544");
extern const char textMapUnsignedReverse[] __asm__("s_09a25550");
extern const char textIsAvailable[] __asm__("s_09a25560");
extern const char textDenial[] __asm__("s_09a2556c");
extern const char textGet[] __asm__("s_09a25574");
extern const char textSetRow[] __asm__("s_09a25578");
extern const char textSetColumn[] __asm__("s_09a25580");
extern const char textSetPosition[] __asm__("s_09a2558c");
extern const char textGetFirst[] __asm__("s_09a25594");
extern const char textGetNext[] __asm__("s_09a255a0");
extern const char textIf[] __asm__("s_09a255a8");
extern const char textElseIf1[] __asm__("s_09a255ac");
extern const char textElseIf2[] __asm__("s_09a255b8");
extern const char textElseIf3[] __asm__("s_09a255c4");
extern const char textElseIf4[] __asm__("s_09a255d0");
extern const char textElseIf5[] __asm__("s_09a255dc");
extern const char textElse[] __asm__("s_09a255e8");
extern const char textGetBits[] __asm__("s_09a255f0");
extern const char textCheckParameters[] __asm__("s_09a25600");
extern const char textCheckText[] __asm__("s_09a2560c");

int CRBDiagTable::functionId(const char *name) const
{
    if (!compareTextIgnoreCase(textMap, name))
        return FunctionMap;
    if (!compareTextIgnoreCase(textMapReverse, name))
        return FunctionMapReverse;
    if (!compareTextIgnoreCase(textMapUnsigned, name))
        return FunctionMapUnsigned;
    if (!compareTextIgnoreCase(textMapUnsignedReverse, name))
        return FunctionMapUnsignedReverse;
    if (!compareTextIgnoreCase(textIsAvailable, name))
        return FunctionIsAvailable;
    if (!compareTextIgnoreCase(textDenial, name))
        return FunctionDenial;
    if (!compareTextIgnoreCase(textGet, name))
        return FunctionGet;
    if (!compareTextIgnoreCase(textSetRow, name))
        return FunctionSetRow;
    if (!compareTextIgnoreCase(textSetColumn, name))
        return FunctionSetColumn;
    if (!compareTextIgnoreCase(textSetPosition, name))
        return FunctionSetPosition;
    if (!compareTextIgnoreCase(textGetFirst, name))
        return FunctionGetFirst;
    if (!compareTextIgnoreCase(textGetNext, name))
        return FunctionGetNext;
    if (!compareTextIgnoreCase(textIf, name))
        return FunctionIf;
    if (!compareTextIgnoreCase(textElseIf1, name))
        return FunctionElseIf1;
    if (!compareTextIgnoreCase(textElseIf2, name))
        return FunctionElseIf2;
    if (!compareTextIgnoreCase(textElseIf3, name))
        return FunctionElseIf3;
    if (!compareTextIgnoreCase(textElseIf4, name))
        return FunctionElseIf4;
    if (!compareTextIgnoreCase(textElseIf5, name))
        return FunctionElseIf5;
    if (!compareTextIgnoreCase(textElse, name))
        return FunctionElse;
    if (!compareTextIgnoreCase(textGetBits, name))
        return FunctionGetBits;
    if (!compareTextIgnoreCase(textCheckParameters, name))
        return FunctionCheckParameters;
    if (!compareTextIgnoreCase(textCheckText, name))
        return FunctionCheckText;
    return NoFunction;
}
