/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZNK18CRBDiagMessageInfo10functionIdEPKc=0x093b0fb4 _ZN18CRBDiagMessageInfo10onDispatchERK15CRBDiagInputRefPP15CDiagParameters=0x093b13b8 _ZN15CDiagParametersD1Ev=0x086f1f08 */
#include "CRBDiagMessageInfo.h"

int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");

extern const char sourceFile[] __asm__("s_09a25d08");
extern const char textGetInfo[] __asm__("s_09a25d1c");
extern const char textGetHeader[] __asm__("s_09a25d24");
extern const char textGetMessage[] __asm__("s_09a25d30");
extern const char textGetParams[] __asm__("s_09a25d3c");
extern const char textSetInfo[] __asm__("s_09a25d48");
extern const char textSetHeader[] __asm__("s_09a25d50");
extern const char textSetMessage[] __asm__("s_09a25d5c");
extern const char textSetParams[] __asm__("s_09a25d68");
extern const char textSetChannel[] __asm__("s_09a25d74");
extern const char textNoFunction[] __asm__("s_09a25d94");

int CRBDiagMessageInfo::functionId(const char *name) const
{
    if (!name)
        hbAssertFailed(37, sourceFile);
    else {
        if (!compareTextIgnoreCase(textGetInfo, name))
            return FunctionGetInfo;
        if (!compareTextIgnoreCase(textGetHeader, name))
            return FunctionGetHeader;
        if (!compareTextIgnoreCase(textGetMessage, name))
            return FunctionGetMessage;
        if (!compareTextIgnoreCase(textGetParams, name))
            return FunctionGetParams;
        if (!compareTextIgnoreCase(textSetInfo, name))
            return FunctionSetInfo;
        if (!compareTextIgnoreCase(textSetHeader, name))
            return FunctionSetHeader;
        if (!compareTextIgnoreCase(textSetMessage, name))
            return FunctionSetMessage;
        if (!compareTextIgnoreCase(textSetParams, name))
            return FunctionSetParams;
        if (!compareTextIgnoreCase(textSetChannel, name))
            return FunctionSetChannel;
    }
    return NoFunction;
}

int CRBDiagMessageInfo::setChannel(CDiagParameters *values)
{
    if (values)
        m_execInfo.setChannel(values->uint8(0));
    return ResultOutput;
}

int CRBDiagMessageInfo::getMessage(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    *result = createParameters(0, 0);
    if (*result)
        **result = m_values;
    sendOutput(FunctionGetMessage, m_factory, &m_execInfo, *result);
    return ResultNone;
}

int CRBDiagMessageInfo::getHeader(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    *result = createParameters(0, 0);
    if (*result)
        **result = m_execInfo.head();
    return ResultOutput;
}

int CRBDiagMessageInfo::getInfo(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    *result = createParameters(0, 0);
    if (*result)
        **result = m_execInfo.tail();
    return ResultOutput;
}

int CRBDiagMessageInfo::onDispatch(const CRBDiagInputRef &input, CDiagParameters **result)
{
    switch (input.m_input->function()) {
    case FunctionGetInfo: {
        CDiagParameters *values = input.m_input->values();
        return getInfo(input.m_input->execInfo(), values, result);
    }
    case FunctionGetHeader: {
        CDiagParameters *values = input.m_input->values();
        return getHeader(input.m_input->execInfo(), values, result);
    }
    case FunctionGetMessage: {
        CDiagParameters *values = input.m_input->values();
        return getMessage(input.m_input->execInfo(), values, result);
    }
    case FunctionGetParams: {
        CDiagParameters *values = input.m_input->values();
        return getParams(input.m_input->execInfo(), values, result);
    }
    case FunctionSetInfo: {
        CDiagParameters *values = input.m_input->values();
        return setInfo(input.m_input->execInfo(), values, result);
    }
    case FunctionSetHeader: {
        CDiagParameters *values = input.m_input->values();
        return setHeader(input.m_input->execInfo(), values, result);
    }
    case FunctionSetMessage: {
        CDiagParameters *values = input.m_input->values();
        return setMessage(input.m_input->execInfo(), values, result);
    }
    case FunctionSetParams: {
        CDiagParameters *values = input.m_input->values();
        return setParams(input.m_input->execInfo(), values, result);
    }
    case FunctionSetChannel:
        return setChannel(input.m_input->values());
    default:
        return error(4097, textNoFunction);
    }
}
