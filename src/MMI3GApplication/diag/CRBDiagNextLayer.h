#ifndef CRBDIAGNEXTLAYER_H
#define CRBDIAGNEXTLAYER_H

#pragma interface

#include "CRBDiagAsyncSection.h"
#include "CRBDiagBlockFactory.h"

class CDiagNextLayer {
public:
    unsigned char receive(CDiagDataBlocks *blocks, const CRBDiagServiceKey &key, int code) __asm__("FUN_08fdaefc");
};

class CRBDiagNextLayer : public CRBDiagBlock, public CRBDiagLowerLayer, public CRBDiagAsyncSection {
public:
    enum {
        FunctionPass,
        FunctionPassRes,
        FunctionResponse,
        FunctionReady,
        FunctionDenial,
        FunctionError,
        FirstPass,
        FirstPassRes = 16,
        FirstReady = 26,
        FirstDenial = 36,
        FirstResponse = 46,
        NoFunction = 0xffff
    };

    CRBDiagNextLayer(CDiagNextLayer *next, CRBDiagBlockFactory *factory, const char *name, const char *processor);
    virtual ~CRBDiagNextLayer();
    virtual const char *functionName(int function) const;
    virtual int functionId(const char *name) const;
    virtual int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result);
    virtual int submitResponse(CRBDiagExecInfo *execInfo, CDiagParameters *values, int code);
    virtual int submitReady(CRBDiagExecInfo *execInfo, CDiagParameters *values, int code);
    virtual int submitDenial(CRBDiagExecInfo *execInfo, CDiagParameters *values, int code);
    virtual int submitError(CRBDiagExecInfo *execInfo);

    int pass(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result, int hasResult,
             unsigned short code) __asm__("FUN_093b0c54");

private:
    CDiagNextLayer *m_next;
};

#endif
