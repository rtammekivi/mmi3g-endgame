#ifndef CRBDIAGSERVICE_H
#define CRBDIAGSERVICE_H

#pragma interface

#include "CRBDiagBlock.h"

class CRBDiagService : public CRBDiagBlock {
public:
    enum {
        FunctionExecute,
        FunctionResponse,
        FunctionReady,
        FunctionDenial,
        FunctionSelectChannel,
        FirstExecute,
        FirstResponse = 15,
        FirstDenial = 25,
        NoFunction = 0xffff
    };

    CRBDiagService(CRBDiagBlockFactory *factory, int isAsync, const CDiagByteOrder &order, const char *name, const char *processor);
    virtual const char *functionName(int function) const;
    virtual int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result);
    virtual void onConnect(int function, int channel, CDiagParameters *values);
    virtual int functionId(const char *name) const;

    int execute(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093aeb88");
    int denial(CRBDiagExecInfo *execInfo, CDiagParameters *values, int code) __asm__("FUN_093aec28");
    int ready(CRBDiagExecInfo *execInfo, CDiagParameters *values) __asm__("FUN_093aed0c");
    int response(CRBDiagExecInfo *execInfo, CDiagParameters *values, int code) __asm__("FUN_093aedd8");

private:
    int m_isAsync;
    int m_hasResponse;
    int m_hasDenial;
    unsigned char m_responseCode;
    unsigned char m_denialCode;
    CDiagByteOrder m_order;
    CRBDiagBlockFactory *m_factory;
    CRBDiagExecInfo m_execInfo;
};

#endif
