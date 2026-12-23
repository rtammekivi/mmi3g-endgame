#ifndef CRBDIAGCONST_H
#define CRBDIAGCONST_H

#pragma interface

#include "CRBDiagBlock.h"

class CRBDiagConst : public CRBDiagBlock {
public:
    CRBDiagConst(int value, int function, const char *name, const char *processor);

private:
    int m_value;
    int m_function;
};

#endif
