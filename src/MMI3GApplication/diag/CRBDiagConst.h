#ifndef CRBDIAGCONST_H
#define CRBDIAGCONST_H

#pragma interface

#include "CRBDiagBlock.h"

class CRBDiagConst : public CRBDiagBlock {
public:
    enum { FunctionGet, FunctionIsEqual, FunctionIsNotEqual, FunctionIsLess, FunctionIsGreater, FunctionIsLessEqual, FunctionIsGreaterEqual, NoFunction = 0xffff };

    CRBDiagConst(int value, int width, const char *name, const char *processor);
    virtual int functionId(const char *name) const;
    virtual int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result);

    int get(CDiagParameters **result) __asm__("FUN_093a90c4");
    int compare(int function, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093a9100");

private:
    unsigned m_value;
    int m_width;
};

#endif
