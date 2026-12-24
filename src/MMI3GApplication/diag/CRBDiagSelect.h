#ifndef CRBDIAGSELECT_H
#define CRBDIAGSELECT_H

#pragma interface

#include "CRBDiagBlock.h"

class CRBDiagSelect : public CRBDiagBlock {
public:
    enum { FunctionSelectRange, FunctionSelectLength };

    CRBDiagSelect(int first, int second, int count, const int *positions, int period, const char *name, const char *processor);
    virtual int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result);

    int select(CDiagParameters *values, CDiagParameters **result, int isLength) __asm__("FUN_093af28c");

private:
    int isContinuous() const { return m_period == -1 || m_period == 1; }

    enum { FromInput = 0x80000000 };

    int m_first;
    int m_second;
    int m_count;
    int *m_positions;
    int m_period;
    short m_largest;
};

#endif
