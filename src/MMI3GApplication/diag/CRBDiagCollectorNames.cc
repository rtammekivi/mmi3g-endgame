/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZNK16CRBDiagCollector10functionIdEPKc=0x093aaa2c */
#include "CRBDiagCollector.h"

int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");

extern const char textCollectEvents[] __asm__("s_09a24fb0");
extern const char textCollect[] __asm__("s_09a24fc0");
extern const char textFlush[] __asm__("s_09a24fc8");
extern const char textGetValue[] __asm__("s_09a24fd0");
extern const char textSetValue[] __asm__("s_09a24fdc");
extern const char textDenial[] __asm__("s_09a24fe8");
extern const char textNotComplete[] __asm__("s_09a24ff0");

int CRBDiagCollector::functionId(const char *name) const
{
    if (!compareTextIgnoreCase(textCollectEvents, name))
        return FunctionCollectEvents;
    if (!compareTextIgnoreCase(textCollect, name))
        return FunctionCollect;
    if (!compareTextIgnoreCase(textFlush, name))
        return FunctionFlush;
    if (!compareTextIgnoreCase(textGetValue, name))
        return FunctionGetValue;
    if (!compareTextIgnoreCase(textSetValue, name))
        return FunctionSetValue;
    if (!compareTextIgnoreCase(textDenial, name))
        return FunctionDenial;
    if (!compareTextIgnoreCase(textNotComplete, name))
        return FunctionNotComplete;
    return FunctionCollectEvents;
}
