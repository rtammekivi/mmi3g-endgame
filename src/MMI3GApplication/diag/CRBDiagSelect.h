#ifndef CRBDIAGSELECT_H
#define CRBDIAGSELECT_H

#pragma interface

#include "CRBDiagBlock.h"

class CRBDiagSelect : public CRBDiagBlock {
public:
    CRBDiagSelect(int first, int second, int count, const int *values, int target, const char *name, const char *processor);

private:
    int m_first;
    int m_second;
    int m_count;
    int *m_values;
    int m_target;
    short m_largest;
};

#endif
