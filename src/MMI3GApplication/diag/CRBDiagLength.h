#ifndef CRBDIAGLENGTH_H
#define CRBDIAGLENGTH_H

#pragma interface

#include "CRBDiagBlock.h"

class CRBDiagBlockFactory;

class CRBDiagLength : public CRBDiagBlock {
public:
    enum {
        FunctionGetByteSize,
        FunctionGetNumOfParams,
        FunctionGetNumOfValues,
        FunctionCheckByteSize,
        FunctionCheckNumOfParams,
        FunctionDenial,
        NoFunction = 0xffff
    };

    CRBDiagLength(int length, CRBDiagBlockFactory *factory, const char *name, const char *processor);
    virtual const char *functionName(int function) const;
    virtual int functionId(const char *name) const;
    virtual int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result);

    int denial(CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b1748");
    int getByteSize(CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b1780");
    int getNumOfParams(CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b17d4");
    int getNumOfValues(CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b1828");
    int checkNumOfParams(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
        __asm__("FUN_093b187c");
    int checkByteSize(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b18f0");

private:
    CRBDiagBlockFactory *m_factory;
    int m_length;
};

#endif
