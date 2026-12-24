#ifndef CRBDIAGFORMAT_H
#define CRBDIAGFORMAT_H

#pragma interface

#include "CRBDiagBlock.h"

class CRBDiagFormat : public CRBDiagBlock {
public:
    CRBDiagFormat(int function, int count, const int *values, const char *name, const char *processor);

private:
    int m_function;
    int m_count;
    int *m_values;
    int m_52;
};

#endif
