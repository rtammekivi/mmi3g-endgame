#ifndef CRBDIAGCALCULATE_H
#define CRBDIAGCALCULATE_H

#pragma interface

#include "CRBDiagBlock.h"

class CRBDiagCalculate : public CRBDiagBlock {
public:
    enum {
        FunctionGet,
        FunctionSet,
        FunctionSetSecond,
        FunctionAdd,
        FunctionSub,
        FunctionSubReverse,
        FunctionMul,
        FunctionDiv,
        FunctionDivReverse,
        FunctionScale,
        FunctionNot,
        FunctionAnd,
        FunctionOr,
        FunctionXor,
        FunctionNand,
        FunctionNor,
        FunctionNxor,
        FunctionRotateLeft8,
        FunctionRotateRight8,
        FunctionRotateLeft16,
        FunctionRotateRight16,
        FunctionRotateLeft32,
        FunctionRotateRight32,
        FunctionShiftLeft,
        FunctionShiftRight,
        FunctionRandom,
        NoFunction = 0xffff
    };

    CRBDiagCalculate(int value, int second, int third, int fourth, short function, const char *name, const char *processor);
    CRBDiagCalculate(int value, short function, const char *name, const char *processor);
    virtual const char *functionName(int function) const;
    virtual int functionId(const char *name) const;
    virtual int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result);

    int get(CDiagParameters **result) __asm__("FUN_093ac1a8");
    int random(CDiagParameters **result) __asm__("FUN_093ac1e0");
    int setValue(int function, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093ac284");
    int calculate(int function, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093ac300");

private:
    unsigned rotateLeft(unsigned value, unsigned char count, unsigned char width) const __asm__("FUN_093ac224");
    unsigned rotateRight(unsigned value, unsigned char count, unsigned char width) const __asm__("FUN_093ac252");

    unsigned m_value;
    unsigned m_second;
    int m_hasSecond;
    unsigned m_fromLow;
    unsigned m_fromHigh;
    int m_toLow;
    int m_toHigh;
    short m_width;
};

#endif
