#ifndef CRBDIAGMESSAGEINFO_H
#define CRBDIAGMESSAGEINFO_H

#pragma interface

#include "CRBDiagBlock.h"
#include "CPDiagnosis.h"

class CRBDiagBlockFactory;

class CRBDiagMessageInfo : public CRBDiagBlock {
public:
    enum {
        FunctionGetInfo,
        FunctionGetHeader,
        FunctionGetMessage,
        FunctionGetParams,
        FunctionSetInfo,
        FunctionSetHeader,
        FunctionSetMessage,
        FunctionSetParams,
        FunctionSetChannel,
        NoFunction = 0xffff
    };

    CRBDiagMessageInfo(CRBDiagBlockFactory *factory, const char *name, const char *processor);
    virtual int functionId(const char *name) const;
    virtual int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result);

    int setChannel(CDiagParameters *values) __asm__("FUN_093b1104");
    int setParams(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b1188");
    int getParams(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b11ac");
    int getMessage(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b11e8");
    int setHeader(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b1240");
    int getHeader(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b1284");
    int setInfo(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b12dc");
    int getInfo(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b1320");
    int setMessage(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b1378");

private:
    CRBDiagBlockFactory *m_factory;
    CRBDiagExecInfo m_execInfo;
    CDiagParameters m_values;
};

#endif
