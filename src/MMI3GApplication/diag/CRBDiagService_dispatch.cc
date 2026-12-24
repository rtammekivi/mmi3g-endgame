/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CRBDiagService10onDispatchERK15CRBDiagInputRefPP15CDiagParameters=0x093aef08 */
#include "CRBDiagService.h"

int isNumbered(unsigned char id, int first, unsigned char *number) __asm__("FUN_08fd422c");

extern const char textNoFunction[] __asm__("s_09a259ac");

int CRBDiagService::onDispatch(const CRBDiagInputRef &input, CDiagParameters **result)
{
    unsigned char number = 0;
    switch (input.m_input->function()) {
    case FunctionExecute: {
        CDiagParameters *values = input.m_input->values();
        return execute(input.m_input->execInfo(), values, result);
    }
    case FunctionResponse: {
        CDiagParameters *values = input.m_input->values();
        return response(input.m_input->execInfo(), values, CRBDiagExecInfo::NoFunction);
    }
    case FunctionReady: {
        CDiagParameters *values = input.m_input->values();
        return ready(input.m_input->execInfo(), values);
    }
    case FunctionDenial: {
        CDiagParameters *values = input.m_input->values();
        return denial(input.m_input->execInfo(), values, CRBDiagExecInfo::NoFunction);
    }
    default:
        if (isNumbered(input.m_input->functionId(), FirstExecute, &number) == 1) {
            CDiagParameters *values = input.m_input->values();
            return execute(input.m_input->execInfo(), values, result);
        }
        if (isNumbered(input.m_input->functionId(), FirstResponse, &number) == 1) {
            CDiagParameters *values = input.m_input->values();
            return response(input.m_input->execInfo(), values, number);
        }
        if (isNumbered(input.m_input->functionId(), FirstDenial, &number) == 1) {
            CDiagParameters *values = input.m_input->values();
            return denial(input.m_input->execInfo(), values, number);
        }
        return error(3329, textNoFunction);
    }
}
