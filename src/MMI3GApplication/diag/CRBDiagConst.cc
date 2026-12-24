/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CRBDiagConst10onDispatchERK15CRBDiagInputRefPP15CDiagParameters=0x093a91ec _ZNK12CRBDiagConst10functionIdEPKc=0x093a8fa8 */
#include "CRBDiagConst.h"

int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");

extern const char sourceFile[] __asm__("s_09a24a90");
extern const char textGet[] __asm__("s_09a24aa0");
extern const char textIsEqual[] __asm__("s_09a24aa4");
extern const char textIsNotEqual[] __asm__("s_09a24aac");
extern const char textIsLess[] __asm__("s_09a24ab8");
extern const char textIsGreater[] __asm__("s_09a24ac0");
extern const char textIsLessEqual[] __asm__("s_09a24ac8");
extern const char textIsGreaterEqual[] __asm__("s_09a24ad0");
extern const char textNoParameters[] __asm__("s_09a24aec");
extern const char textNoFunction[] __asm__("s_09a24b10");
extern const char textUnknownFunction[] __asm__("s_09a24b34");

int CRBDiagConst::functionId(const char *name) const
{
    if (!name)
        hbAssertFailed(38, sourceFile);
    else {
    if (!compareTextIgnoreCase(textGet, name))
        return FunctionGet;
    if (!compareTextIgnoreCase(textIsEqual, name))
        return FunctionIsEqual;
    if (!compareTextIgnoreCase(textIsNotEqual, name))
        return FunctionIsNotEqual;
    if (!compareTextIgnoreCase(textIsLess, name))
        return FunctionIsLess;
    if (!compareTextIgnoreCase(textIsGreater, name))
        return FunctionIsGreater;
    if (!compareTextIgnoreCase(textIsLessEqual, name))
        return FunctionIsLessEqual;
    if (!compareTextIgnoreCase(textIsGreaterEqual, name))
        return FunctionIsGreaterEqual;
    }
    return NoFunction;
}

int CRBDiagConst::compare(int function, CDiagParameters *values, CDiagParameters **result)
{
    if (!values || !values->valueCount())
        return error(1026, textNoParameters);
    unsigned value = values->int32(0);
    switch (function) {
    case FunctionIsEqual:
        if (value != m_value)
            return ResultNone;
        break;
    case FunctionIsNotEqual:
        if (value == m_value)
            return ResultNone;
        break;
    case FunctionIsLess:
        if (value >= m_value)
            return ResultNone;
        break;
    case FunctionIsGreater:
        if (value <= m_value)
            return ResultNone;
        break;
    case FunctionIsLessEqual:
        if (value > m_value)
            return ResultNone;
        break;
    case FunctionIsGreaterEqual:
        if (value < m_value)
            return ResultNone;
        break;
    default:
        return error(1027, textNoFunction);
    }
    *result = values->clone();
    return ResultOutput;
}

int CRBDiagConst::onDispatch(const CRBDiagInputRef &input, CDiagParameters **result)
{
    switch (input->function()) {
    case FunctionGet:
        return get(result);
    case FunctionIsEqual:
        return compare(FunctionIsEqual, input->values(), result);
    case FunctionIsNotEqual:
        return compare(FunctionIsNotEqual, input->values(), result);
    case FunctionIsLess:
        return compare(FunctionIsLess, input->values(), result);
    case FunctionIsGreater:
        return compare(FunctionIsGreater, input->values(), result);
    case FunctionIsLessEqual:
        return compare(FunctionIsLessEqual, input->values(), result);
    case FunctionIsGreaterEqual:
        return compare(FunctionIsGreaterEqual, input->values(), result);
    default:
        return error(1025, textUnknownFunction);
    }
}
