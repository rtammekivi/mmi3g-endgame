/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CRBDiagIOSub10onDispatchERK15CRBDiagInputRefPP15CDiagParameters=0x093b4d2c */
#include "CRBDiagIOSub.h"

extern const char textNoFunction[] __asm__("s_09a26728");

int CRBDiagIOSub::onDispatch(const CRBDiagInputRef &input, CDiagParameters **result)
{
    switch (input->function()) {
    case FunctionGet: {
        CRBDiagExecInfo *execInfo = input.m_input->execInfo();
        CDiagParameters *values = input.m_input->values();
        return get(execInfo, values, result, 0);
    }
    case FunctionGetWithParams: {
        CRBDiagExecInfo *execInfo = input.m_input->execInfo();
        CDiagParameters *values = input.m_input->values();
        return get(execInfo, values, result, 1);
    }
    case FunctionSet: {
        CDiagParameters *values = input.m_input->values();
        return set(input.m_input->execInfo(), values, 1);
    }
    case FunctionSet2: {
        CDiagParameters *values = input.m_input->values();
        return set(input.m_input->execInfo(), values, 0);
    }
    case FunctionClear: {
        CDiagParameters *values = input.m_input->values();
        return clear(input.m_input->execInfo(), values);
    }
    case FunctionMode:
        return setMode(input.m_input->values());
    case FunctionNotify: {
        CRBDiagExecInfo *execInfo = input.m_input->execInfo();
        CDiagParameters *values = input.m_input->values();
        return notify(execInfo, values, 0, 0);
    }
    case FunctionNotifyMultible: {
        CRBDiagExecInfo *execInfo = input.m_input->execInfo();
        CDiagParameters *values = input.m_input->values();
        return notify(execInfo, values, 0, 1);
    }
    case FunctionNotifyGet: {
        CRBDiagExecInfo *execInfo = input.m_input->execInfo();
        CDiagParameters *values = input.m_input->values();
        return notify(execInfo, values, 1, 0);
    }
    case FunctionClearNotify: {
        CDiagParameters *values = input.m_input->values();
        return clearNotify(input.m_input->execInfo(), values);
    }
    case FunctionSendTrigger: {
        CDiagParameters *values = input.m_input->values();
        return sendTrigger(input.m_input->execInfo(), values);
    }
    case FunctionFileOpen: {
        CDiagParameters *values = input.m_input->values();
        return openFile(input.m_input->execInfo(), values);
    }
    case FunctionFileClose: {
        CDiagParameters *values = input.m_input->values();
        return closeFile(input.m_input->execInfo(), values);
    }
    case FunctionFileWrite: {
        CDiagParameters *values = input.m_input->values();
        return writeFile(input.m_input->execInfo(), values);
    }
    case FunctionFileRead: {
        CDiagParameters *values = input.m_input->values();
        return readFile(input.m_input->execInfo(), values, result);
    }
    case FunctionFileSize: {
        CDiagParameters *values = input.m_input->values();
        return fileSize(input.m_input->execInfo(), values, result);
    }
    case FunctionAppend:
        return append(input.m_input->values());
    case FunctionGetEntry:
        return getEntry(input.m_input->values());
    case FunctionActivateDTC: {
        CDiagParameters *values = input.m_input->values();
        return activateErrorCode(input.m_input->execInfo(), values);
    }
    case FunctionDeactivateDTC: {
        CDiagParameters *values = input.m_input->values();
        return deactivateErrorCode(input.m_input->execInfo(), values);
    }
    case FunctionInitArray:
        return initArray(input.m_input->values());
    case FunctionSetIndex:
        return setIndex(input.m_input->values());
    case FunctionGetIndex:
        return getIndex(input.m_input->values(), result);
    case FunctionStore: {
        CDiagParameters *values = input.m_input->values();
        return store(input.m_input->execInfo(), values);
    }
    case FunctionLoad: {
        CDiagParameters *values = input.m_input->values();
        return load(input.m_input->execInfo(), values);
    }
    case FunctionDelete: {
        CDiagParameters *values = input.m_input->values();
        return remove(input.m_input->execInfo(), values);
    }
    case FunctionSeek: {
        CDiagParameters *values = input.m_input->values();
        return seek(input.m_input->execInfo(), values);
    }
    case FunctionStart: {
        CDiagParameters *values = input.m_input->values();
        return start(input.m_input->execInfo(), values);
    }
    case FunctionStop: {
        CDiagParameters *values = input.m_input->values();
        return stop(input.m_input->execInfo(), values);
    }
    case FunctionLock:
        return lock();
    default:
        diagError(1809, textNoFunction);
        return ResultError;
    }
}
