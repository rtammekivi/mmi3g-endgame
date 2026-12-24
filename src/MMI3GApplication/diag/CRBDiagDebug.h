#ifndef CRBDIAGDEBUG_H
#define CRBDIAGDEBUG_H

#pragma interface

#include "CRBDiagBlock.h"

class CRBDiagBlockFactory;

class CRBDiagDebug : public CRBDiagBlock {
public:
    enum {
        FunctionDump,
        FunctionGet,
        FunctionOutput,
        FunctionSetParams,
        FunctionGetInfo,
        FunctionSetTimeInfo,
        NoFunction = 0xffff
    };

    enum { InfoLevels = 1, InfoFallback, InfoStart, InfoErrorText };

    virtual int functionId(const char *name) const;
    virtual int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result);

    int get(CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b6814");
    int dump(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b6854");
    int setParams(CDiagParameters *values) __asm__("FUN_093b6988");
    int getInfo(CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b69e0");
    int setTimeInfo() __asm__("FUN_093b6aa4");

private:
    CRBDiagBlockFactory *m_factory;
    int m_isPrinting;
    int m_hasOutput;
};

#endif
