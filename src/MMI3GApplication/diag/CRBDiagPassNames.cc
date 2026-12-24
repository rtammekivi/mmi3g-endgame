/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CRBDiagPass9addOutputEi=0x093af53c _ZNK11CRBDiagPass10functionIdEPKc=0x093af558 _ZNK11CRBDiagPass12functionNameEi=0x093af654 */
#include "CRBDiagPass.h"

int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");

extern const char textPass[] __asm__("s_09a25ab4");
extern const char textSet[] __asm__("s_09a25abc");
extern const char textSetAt[] __asm__("s_09a25ac0");
extern const char textConnect[] __asm__("s_09a25ac8");
extern const char textConnectValue[] __asm__("s_09a25ad0");
extern const char textGetFirst[] __asm__("s_09a25adc");
extern const char textGetNext[] __asm__("s_09a25ae8");
extern const char textDenial[] __asm__("s_09a25af0");
extern const char textGet[] __asm__("s_09a25af8");
extern const char textClear[] __asm__("s_09a25afc");
extern const char textCompare[] __asm__("s_09a25b04");
extern const char textSimulatePass[] __asm__("s_09a25b10");
extern const char textCopyToBuffer[] __asm__("s_09a25b18");
extern const char textNoFunctionName[] __asm__("s_09a25b28");

void CRBDiagPass::addOutput(int output)
{
    if (output == FunctionDenial)
        m_hasDenial = 1;
}

int CRBDiagPass::functionId(const char *name) const
{
    if (!name)
        return NoFunction;
    if (!compareTextIgnoreCase(textPass, name))
        return FunctionPass;
    if (!compareTextIgnoreCase(textSet, name))
        return FunctionSet;
    if (!compareTextIgnoreCase(textSetAt, name))
        return FunctionSetAt;
    if (!compareTextIgnoreCase(textConnect, name))
        return FunctionConnect;
    if (!compareTextIgnoreCase(textConnectValue, name))
        return FunctionConnectValue;
    if (!compareTextIgnoreCase(textGetFirst, name))
        return FunctionGetFirst;
    if (!compareTextIgnoreCase(textGetNext, name))
        return FunctionGetNext;
    if (!compareTextIgnoreCase(textDenial, name))
        return FunctionDenial;
    if (!compareTextIgnoreCase(textGet, name))
        return FunctionGet;
    if (!compareTextIgnoreCase(textClear, name))
        return FunctionClear;
    if (!compareTextIgnoreCase(textCompare, name))
        return FunctionCompare;
    if (!compareTextIgnoreCase(textSimulatePass, name))
        return FunctionSimulatePass;
    if (!compareTextIgnoreCase(textCopyToBuffer, name))
        return FunctionCopyToBuffer;
    return NoFunction;
}

const char *CRBDiagPass::functionName(int function) const
{
    switch (function) {
    case FunctionPass:
        return textPass;
    case FunctionSet:
        return textSet;
    case FunctionSetAt:
        return textSetAt;
    case FunctionConnect:
        return textConnect;
    case FunctionConnectValue:
        return textConnectValue;
    case FunctionGetFirst:
        return textGetFirst;
    case FunctionGetNext:
        return textGetNext;
    case FunctionDenial:
        return textDenial;
    case FunctionGet:
        return textGet;
    case FunctionClear:
        return textClear;
    case FunctionCompare:
        return textCompare;
    case FunctionCopyToBuffer:
        return textCopyToBuffer;
    default:
        return textNoFunctionName;
    }
}
