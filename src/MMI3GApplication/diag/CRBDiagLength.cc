/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZNK13CRBDiagLength10functionIdEPKc=0x093b1678 _ZNK13CRBDiagLength12functionNameEi=0x093b16ec _ZN13CRBDiagLength10onDispatchERK15CRBDiagInputRefPP15CDiagParameters=0x093b1968 _ZNK15CDiagParameters4sizeEv=0x08fd6558 */
#include "CRBDiagLength.h"

int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");

extern const char textGetByteSize[] __asm__("s_09a25e04");
extern const char textGetNumOfParams[] __asm__("s_09a25e10");
extern const char textCheckByteSize[] __asm__("s_09a25e20");
extern const char textCheckNumOfParams[] __asm__("s_09a25e30");
extern const char textDenial[] __asm__("s_09a25e44");
extern const char textNoFunctionName[] __asm__("s_09a25e4c");
extern const char textNoFunction[] __asm__("s_09a25e60");

int CRBDiagLength::functionId(const char *name) const
{
    if (!compareTextIgnoreCase(textGetByteSize, name))
        return FunctionGetByteSize;
    if (!compareTextIgnoreCase(textGetNumOfParams, name))
        return FunctionGetNumOfParams;
    if (!compareTextIgnoreCase(textCheckByteSize, name))
        return FunctionCheckByteSize;
    if (!compareTextIgnoreCase(textCheckNumOfParams, name))
        return FunctionCheckNumOfParams;
    if (!compareTextIgnoreCase(textDenial, name))
        return FunctionDenial;
    return NoFunction;
}

const char *CRBDiagLength::functionName(int function) const
{
    switch (function) {
    case FunctionGetByteSize:
        return textGetByteSize;
    case FunctionGetNumOfParams:
        return textGetNumOfParams;
    case FunctionCheckByteSize:
        return textCheckByteSize;
    case FunctionCheckNumOfParams:
        return textCheckNumOfParams;
    case FunctionDenial:
        return textDenial;
    default:
        return textNoFunctionName;
    }
}

int CRBDiagLength::getByteSize(CDiagParameters *values, CDiagParameters **result)
{
    *result = createParameters(0, 0);
    if (!values)
        (*result)->append(0);
    else
        (*result)->append((unsigned)values->size());
    return ResultOutput;
}

int CRBDiagLength::getNumOfParams(CDiagParameters *values, CDiagParameters **result)
{
    *result = createParameters(0, 0);
    if (!values)
        (*result)->append(0);
    else
        (*result)->append(values->count());
    return ResultOutput;
}

int CRBDiagLength::getNumOfValues(CDiagParameters *values, CDiagParameters **result)
{
    *result = createParameters(0, 0);
    if (!values)
        (*result)->append(0);
    else
        (*result)->append(values->valueCount());
    return ResultOutput;
}

int CRBDiagLength::checkNumOfParams(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    int count = 0;
    *result = createParameters(0, 0);
    if (values) {
        count = values->valueCount();
        *result = values->clone();
    }
    if (m_length == count)
        return ResultOutput;
    sendOutput(FunctionDenial, m_factory, execInfo, *result);
    return ResultNone;
}

int CRBDiagLength::checkByteSize(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    unsigned short size = 0;
    if (values) {
        size = values->size();
        *result = values->clone();
    } else
        *result = createParameters(0, 0);
    if (m_length == size)
        return ResultOutput;
    sendOutput(FunctionDenial, m_factory, execInfo, *result);
    return ResultNone;
}

int CRBDiagLength::onDispatch(const CRBDiagInputRef &input, CDiagParameters **result)
{
    switch (input.m_input->function()) {
    case FunctionGetByteSize:
        return getByteSize(input.m_input->values(), result);
    case FunctionGetNumOfParams:
        return getNumOfParams(input.m_input->values(), result);
    case FunctionGetNumOfValues:
        return getNumOfValues(input.m_input->values(), result);
    case FunctionCheckByteSize: {
        CDiagParameters *values = input.m_input->values();
        return checkByteSize(input.m_input->execInfo(), values, result);
    }
    case FunctionCheckNumOfParams: {
        CDiagParameters *values = input.m_input->values();
        return checkNumOfParams(input.m_input->execInfo(), values, result);
    }
    case FunctionDenial:
        return denial(input.m_input->values(), result);
    default:
        return error(2049, textNoFunction);
    }
}
