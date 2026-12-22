/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  */
#include "diagNames.h"

extern const char sText[] __asm__("d_0996f2ec");
extern const char sUnknown[] __asm__("s_0996f2f0");
extern const char sGet[] __asm__("d_0996f2f8");
extern const char sSet[] __asm__("d_0996f2fc");
extern const char sSize[] __asm__("s_0996f300");
extern const char sRead[] __asm__("s_0996f308");
extern const char sWrite[] __asm__("s_0996f310");
extern const char sOpen[] __asm__("s_0996f318");
extern const char sClose[] __asm__("s_0996f320");
extern const char sNotify[] __asm__("s_0996f328");
extern const char sClearNotify[] __asm__("s_0996f330");
extern const char sCreate[] __asm__("s_0996f33c");
extern const char sAppend[] __asm__("s_0996f344");
extern const char sGetFirst[] __asm__("s_0996f34c");
extern const char sGetNext[] __asm__("s_0996f358");
extern const char sStore[] __asm__("s_0996f360");
extern const char sLoad[] __asm__("s_0996f368");
extern const char sRestore[] __asm__("s_0996f370");
extern const char sActivateDTC[] __asm__("s_0996f378");
extern const char sDeactivateDTC[] __asm__("s_0996f384");
extern const char sSeek[] __asm__("s_0996f394");
extern const char sUnknownCommand[] __asm__("s_0996f39c");
extern const char sUlong[] __asm__("s_0996f3ac");
extern const char sBool[] __asm__("s_0996f3b4");
extern const char sChar[] __asm__("s_0996f3bc");
extern const char sUchar[] __asm__("s_0996f3c4");
extern const char sUshort[] __asm__("s_0996f3cc");
extern const char sLong[] __asm__("s_0996f3d4");
extern const char sContainer[] __asm__("s_0996f3dc");
extern const char sDouble[] __asm__("s_0996f3e8");
extern const char sFloat[] __asm__("s_0996f3f0");
extern const char sUchararray[] __asm__("s_0996f3f8");
extern const char sStream[] __asm__("s_0996f404");
extern const char sString[] __asm__("s_0996f40c");
extern const char sInvalid[] __asm__("s_0996f414");
extern const char sIosError[] __asm__("s_0996f41c");
extern const char sValue[] __asm__("s_0996f428");
extern const char sShort[] __asm__("s_0996f430");
extern const char sUnknownType[] __asm__("s_0996f438");

const char *diagOperationName(unsigned operation)
{
    if (diagTraceMode == DIAG_TRACE_SHORT)
        return sText;
    switch (operation) {
    case 0:
        return sUnknown;
    case 2:
        return sGet;
    case 1:
        return sSet;
    case 5:
        return sSize;
    case 6:
        return sRead;
    case 7:
        return sWrite;
    case 8:
        return sOpen;
    case 9:
        return sClose;
    case 10:
        return sNotify;
    case 11:
        return sClearNotify;
    case 12:
        return sCreate;
    case 13:
        return sAppend;
    case 14:
        return sGetFirst;
    case 15:
        return sGetNext;
    case 16:
        return sStore;
    case 17:
        return sLoad;
    case 18:
        return sRestore;
    case 19:
        return sActivateDTC;
    case 20:
        return sDeactivateDTC;
    case 26:
        return sSeek;
    default:
        return sUnknownCommand;
    }
}

const char *diagTypeName(unsigned type)
{
    if (diagTraceMode == DIAG_TRACE_SHORT)
        return sText;
    switch (type) {
    case 0:
        return sValue;
    case 1:
        return sChar;
    case 2:
        return sUchar;
    case 3:
        return sBool;
    case 4:
        return sShort;
    case 5:
        return sUshort;
    case 6:
        return sLong;
    case 7:
        return sUlong;
    case 8:
        return sFloat;
    case 9:
        return sDouble;
    case 11:
        return sUchararray;
    case 12:
        return sContainer;
    case 13:
        return sString;
    case 14:
        return sStream;
    case -2:
        return sInvalid;
    case -1:
        return sIosError;
    default:
        return sUnknownType;
    }
}
