/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZNK12CRBDiagIOSub10functionIdEPKc=0x093b3a48 _ZNK12CRBDiagIOSub12functionNameEi=0x093b3c9c */
#include "CRBDiagIOSub.h"

int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");

extern const char textGet[] __asm__("s_09a26560");
extern const char textGetWithParams[] __asm__("s_09a26564");
extern const char textSet[] __asm__("s_09a26574");
extern const char textSet2[] __asm__("s_09a26578");
extern const char textClear[] __asm__("s_09a26580");
extern const char textMode[] __asm__("s_09a26588");
extern const char textAppend[] __asm__("s_09a26590");
extern const char textGetEntry[] __asm__("s_09a26598");
extern const char textNotify[] __asm__("s_09a265a4");
extern const char textNotifyMultible[] __asm__("s_09a265ac");
extern const char textNotifyGet[] __asm__("s_09a265bc");
extern const char textClearNotify[] __asm__("s_09a265c8");
extern const char textSendTrigger[] __asm__("s_09a265d4");
extern const char textFileSize[] __asm__("s_09a265e0");
extern const char textFileOpen[] __asm__("s_09a265ec");
extern const char textFileClose[] __asm__("s_09a265f8");
extern const char textFileRead[] __asm__("s_09a26604");
extern const char textFileWrite[] __asm__("s_09a26610");
extern const char textActivateDTC[] __asm__("s_09a2661c");
extern const char textDeactivateDTC[] __asm__("s_09a26628");
extern const char textLock[] __asm__("s_09a26638");
extern const char textStatus[] __asm__("s_09a26640");
extern const char textDenial[] __asm__("s_09a26648");
extern const char textGetIndex[] __asm__("s_09a26650");
extern const char textSetIndex[] __asm__("s_09a2665c");
extern const char textInitArray[] __asm__("s_09a26668");
extern const char textStore[] __asm__("s_09a26674");
extern const char textLoad[] __asm__("s_09a2667c");
extern const char textGetNotify[] __asm__("s_09a26684");
extern const char textGetId[] __asm__("s_09a26690");
extern const char textDelete[] __asm__("s_09a26698");
extern const char textSeek[] __asm__("s_09a266a0");
extern const char textStart[] __asm__("s_09a266a8");
extern const char textStop[] __asm__("s_09a266b0");
extern const char textNoFunction[] __asm__("s_09a266b8");

int CRBDiagIOSub::functionId(const char *name) const
{
    if (!name)
        return NoFunction;
    if (!compareTextIgnoreCase(textGet, name))
        return FunctionGet;
    if (!compareTextIgnoreCase(textGetWithParams, name))
        return FunctionGetWithParams;
    if (!compareTextIgnoreCase(textSet, name))
        return FunctionSet;
    if (!compareTextIgnoreCase(textSet2, name))
        return FunctionSet2;
    if (!compareTextIgnoreCase(textClear, name))
        return FunctionClear;
    if (!compareTextIgnoreCase(textMode, name))
        return FunctionMode;
    if (!compareTextIgnoreCase(textAppend, name))
        return FunctionAppend;
    if (!compareTextIgnoreCase(textGetEntry, name))
        return FunctionGetEntry;
    if (!compareTextIgnoreCase(textNotify, name))
        return FunctionNotify;
    if (!compareTextIgnoreCase(textNotifyMultible, name))
        return FunctionNotifyMultible;
    if (!compareTextIgnoreCase(textNotifyGet, name))
        return FunctionNotifyGet;
    if (!compareTextIgnoreCase(textClearNotify, name))
        return FunctionClearNotify;
    if (!compareTextIgnoreCase(textSendTrigger, name))
        return FunctionSendTrigger;
    if (!compareTextIgnoreCase(textFileSize, name))
        return FunctionFileSize;
    if (!compareTextIgnoreCase(textFileOpen, name))
        return FunctionFileOpen;
    if (!compareTextIgnoreCase(textFileClose, name))
        return FunctionFileClose;
    if (!compareTextIgnoreCase(textFileRead, name))
        return FunctionFileRead;
    if (!compareTextIgnoreCase(textFileWrite, name))
        return FunctionFileWrite;
    if (!compareTextIgnoreCase(textActivateDTC, name))
        return FunctionActivateDTC;
    if (!compareTextIgnoreCase(textDeactivateDTC, name))
        return FunctionDeactivateDTC;
    if (!compareTextIgnoreCase(textLock, name))
        return FunctionLock;
    if (!compareTextIgnoreCase(textStatus, name))
        return FunctionStatus;
    if (!compareTextIgnoreCase(textDenial, name))
        return FunctionDenial;
    if (!compareTextIgnoreCase(textGetIndex, name))
        return FunctionGetIndex;
    if (!compareTextIgnoreCase(textSetIndex, name))
        return FunctionSetIndex;
    if (!compareTextIgnoreCase(textInitArray, name))
        return FunctionInitArray;
    if (!compareTextIgnoreCase(textStore, name))
        return FunctionStore;
    if (!compareTextIgnoreCase(textLoad, name))
        return FunctionLoad;
    if (!compareTextIgnoreCase(textGetNotify, name))
        return FunctionGetNotify;
    if (!compareTextIgnoreCase(textGetId, name))
        return FunctionGetId;
    if (!compareTextIgnoreCase(textDelete, name))
        return FunctionDelete;
    if (!compareTextIgnoreCase(textSeek, name))
        return FunctionSeek;
    if (!compareTextIgnoreCase(textStart, name))
        return FunctionStart;
    if (!compareTextIgnoreCase(textStop, name))
        return FunctionStop;
    return NoFunction;
}

const char *CRBDiagIOSub::functionName(int function) const
{
    switch (function) {
    case FunctionGet:
        return textGet;
    case FunctionGetWithParams:
        return textGetWithParams;
    case FunctionSet:
        return textSet;
    case FunctionSet2:
        return textSet2;
    case FunctionClear:
        return textClear;
    case FunctionMode:
        return textMode;
    case FunctionAppend:
        return textAppend;
    case FunctionGetEntry:
        return textGetEntry;
    case FunctionNotify:
        return textNotify;
    case FunctionNotifyMultible:
        return textNotifyMultible;
    case FunctionNotifyGet:
        return textNotifyGet;
    case FunctionClearNotify:
        return textClearNotify;
    case FunctionSendTrigger:
        return textSendTrigger;
    case FunctionFileSize:
        return textFileSize;
    case FunctionFileOpen:
        return textFileOpen;
    case FunctionFileClose:
        return textFileClose;
    case FunctionFileRead:
        return textFileRead;
    case FunctionFileWrite:
        return textFileWrite;
    case FunctionActivateDTC:
        return textActivateDTC;
    case FunctionLock:
        return textLock;
    case FunctionStatus:
        return textStatus;
    case FunctionDenial:
        return textDenial;
    case FunctionGetIndex:
        return textGetIndex;
    case FunctionSetIndex:
        return textSetIndex;
    case FunctionInitArray:
        return textInitArray;
    case FunctionStore:
        return textStore;
    case FunctionLoad:
        return textLoad;
    case FunctionGetNotify:
        return textGetNotify;
    case FunctionGetId:
        return textGetId;
    case FunctionDelete:
        return textDelete;
    case FunctionSeek:
        return textSeek;
    case FunctionStart:
        return textStart;
    case FunctionStop:
        return textStop;
    default:
        return textNoFunction;
    }
}
