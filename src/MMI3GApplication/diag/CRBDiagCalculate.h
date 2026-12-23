#ifndef CRBDIAGCALCULATE_H
#define CRBDIAGCALCULATE_H

#pragma interface

#include "CRBDiagBlock.h"

class CRBDiagCalculate : public CRBDiagBlock {
public:
    CRBDiagCalculate(int value, int second, int third, int fourth, short function, const char *name, const char *processor);
    CRBDiagCalculate(int value, short function, const char *name, const char *processor);

private:
    int m_value;
    int m_result;
    int m_48;
    int m_first;
    int m_second;
    int m_third;
    int m_fourth;
    short m_function;
};

#endif
