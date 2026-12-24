/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CRBDiagPass9onConnectEiiP15CDiagParameters=0x093b030c _ZN11CRBDiagPass10onDispatchERK15CRBDiagInputRefPP15CDiagParameters=0x093b00dc _ZN7CHBListIsE6appendERKs=0x08064768 _ZN7CHBListIsEixEi=0x0806b67c */
#include "CRBDiagPass.h"

extern const char textNoFunction[] __asm__("s_09a25b44");

int CRBDiagPass::onDispatch(const CRBDiagInputRef &input, CDiagParameters **result)
{
    switch (input->function()) {
    case FunctionPass: {
        CDiagParameters *values = input.m_input->values();
        return convert(input.m_input->execInfo(), values, result);
    }
    case FunctionSet:
        return set(input.m_input->values(), result);
    case FunctionSetAt: {
        int index = input.m_input->channel();
        return setAt(input.m_input->values(), index, result);
    }
    case FunctionGetFirst: {
        CDiagParameters *values = input.m_input->values();
        return getFirst(input.m_input->execInfo(), values, result);
    }
    case FunctionGetNext: {
        CDiagParameters *values = input.m_input->values();
        return getNext(input.m_input->execInfo(), values, result);
    }
    case FunctionGet:
        return get(result);
    case FunctionConnect:
        return connectValues(input.m_input->values(), result);
    case FunctionConnectValue:
        return connectParameters(input.m_input->values(), result);
    case FunctionClear:
        return clear((CRBDiagExecInfo *)input.m_input->values(), result);
    case FunctionCompare: {
        CDiagParameters *values = input.m_input->values();
        return compare(input.m_input->execInfo(), values, result);
    }
    case FunctionCopyToBuffer:
        return copyToBuffer(input.m_input->values(), result);
    case FunctionSimulatePass:
        return ResultNone;
    default:
        return error(2561, textNoFunction);
    }
}

void CRBDiagPass::onConnect(int function, int channel, CDiagParameters *values)
{
    if (!values)
        return;
    if (function == FunctionSetAt) {
        short position = values->int32(0);
        for (short i = m_ranges.count(); i <= channel; i++)
            m_ranges.append(-1);
        m_ranges[channel] = position;
    } else if ((unsigned short)function == FunctionConnect || (unsigned short)function == FunctionConnectValue)
        m_groupSize = values->int32(0);
}
