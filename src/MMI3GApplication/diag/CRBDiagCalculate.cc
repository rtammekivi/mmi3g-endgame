/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZNK16CRBDiagCalculate10functionIdEPKc=0x093abea4 _ZNK16CRBDiagCalculate12functionNameEi=0x093ac06c _ZN16CRBDiagCalculate10onDispatchERK15CRBDiagInputRefPP15CDiagParameters=0x093ac548 __udivsi3_i4=0x0804a33c */
#include "CRBDiagCalculate.h"
#include "diagConvert.h"
#include "diagScale.h"

int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");

extern const char textGet[] __asm__("s_09a250c0");
extern const char textSetSecond[] __asm__("s_09a250c4");
extern const char textSet[] __asm__("s_09a250cc");
extern const char textAdd[] __asm__("s_09a250d0");
extern const char textSubReverse[] __asm__("s_09a250d4");
extern const char textSub[] __asm__("s_09a250dc");
extern const char textDivReverse[] __asm__("s_09a250e0");
extern const char textDiv[] __asm__("s_09a250e8");
extern const char textMul[] __asm__("s_09a250ec");
extern const char textScale[] __asm__("s_09a250f0");
extern const char textNot[] __asm__("s_09a250f8");
extern const char textAnd[] __asm__("s_09a250fc");
extern const char textOr[] __asm__("s_09a25100");
extern const char textXor[] __asm__("s_09a25104");
extern const char textNand[] __asm__("s_09a25108");
extern const char textNor[] __asm__("s_09a25110");
extern const char textNxor[] __asm__("s_09a25114");
extern const char textRotateLeft8[] __asm__("s_09a2511c");
extern const char textRotateRight8[] __asm__("s_09a25128");
extern const char textRotateLeft16[] __asm__("s_09a25138");
extern const char textRotateRight16[] __asm__("s_09a25148");
extern const char textRotateLeft32[] __asm__("s_09a25158");
extern const char textRotateRight32[] __asm__("s_09a25168");
extern const char textShiftLeft[] __asm__("s_09a25178");
extern const char textShiftRight[] __asm__("s_09a25184");
extern const char textRandom[] __asm__("s_09a25190");
extern const char textNoFunctionName[] __asm__("s_09a25198");
extern const char textSetNoInput[] __asm__("s_09a251ac");
extern const char textCalculateNoInput[] __asm__("s_09a251d8");
extern const char textDivThroughZero[] __asm__("s_09a25208");
extern const char textDivReverseThroughZero[] __asm__("s_09a2523c");
extern const char textCalculateNoFunction[] __asm__("s_09a25270");

int CRBDiagCalculate::functionId(const char *name) const
{
    if (!compareTextIgnoreCase(textGet, name))
        return FunctionGet;
    if (!compareTextIgnoreCase(textSetSecond, name))
        return FunctionSetSecond;
    if (!compareTextIgnoreCase(textSet, name))
        return FunctionSet;
    if (!compareTextIgnoreCase(textAdd, name))
        return FunctionAdd;
    if (!compareTextIgnoreCase(textSubReverse, name))
        return FunctionSubReverse;
    if (!compareTextIgnoreCase(textSub, name))
        return FunctionSub;
    if (!compareTextIgnoreCase(textDivReverse, name))
        return FunctionDivReverse;
    if (!compareTextIgnoreCase(textDiv, name))
        return FunctionDiv;
    if (!compareTextIgnoreCase(textMul, name))
        return FunctionMul;
    if (!compareTextIgnoreCase(textScale, name))
        return FunctionScale;
    if (!compareTextIgnoreCase(textNot, name))
        return FunctionNot;
    if (!compareTextIgnoreCase(textAnd, name))
        return FunctionAnd;
    if (!compareTextIgnoreCase(textOr, name))
        return FunctionOr;
    if (!compareTextIgnoreCase(textXor, name))
        return FunctionXor;
    if (!compareTextIgnoreCase(textNand, name))
        return FunctionNand;
    if (!compareTextIgnoreCase(textNor, name))
        return FunctionNor;
    if (!compareTextIgnoreCase(textNxor, name))
        return FunctionNxor;
    if (!compareTextIgnoreCase(textRotateLeft8, name))
        return FunctionRotateLeft8;
    if (!compareTextIgnoreCase(textRotateRight8, name))
        return FunctionRotateRight8;
    if (!compareTextIgnoreCase(textRotateLeft16, name))
        return FunctionRotateLeft16;
    if (!compareTextIgnoreCase(textRotateRight16, name))
        return FunctionRotateRight16;
    if (!compareTextIgnoreCase(textRotateLeft32, name))
        return FunctionRotateLeft32;
    if (!compareTextIgnoreCase(textRotateRight32, name))
        return FunctionRotateRight32;
    if (!compareTextIgnoreCase(textShiftLeft, name))
        return FunctionShiftLeft;
    if (!compareTextIgnoreCase(textShiftRight, name))
        return FunctionShiftRight;
    if (!compareTextIgnoreCase(textRandom, name))
        return FunctionRandom;
    return NoFunction;
}

const char *CRBDiagCalculate::functionName(int function) const
{
    switch (function) {
    case FunctionGet:
        return textGet;
    case FunctionSet:
        return textSet;
    case FunctionSetSecond:
        return textSetSecond;
    case FunctionAdd:
        return textAdd;
    case FunctionSub:
        return textSub;
    case FunctionSubReverse:
        return textSubReverse;
    case FunctionDiv:
        return textDiv;
    case FunctionMul:
        return textMul;
    case FunctionScale:
        return textScale;
    case FunctionNot:
        return textNot;
    case FunctionAnd:
        return textAnd;
    case FunctionOr:
        return textOr;
    case FunctionXor:
        return textXor;
    case FunctionNand:
        return textNand;
    case FunctionNor:
        return textNor;
    case FunctionNxor:
        return textNxor;
    case FunctionRotateLeft8:
        return textRotateLeft8;
    case FunctionRotateRight8:
        return textRotateRight8;
    case FunctionRotateLeft16:
        return textRotateLeft16;
    case FunctionRotateRight16:
        return textRotateRight16;
    case FunctionRotateLeft32:
        return textRotateLeft32;
    case FunctionRotateRight32:
        return textRotateRight32;
    case FunctionShiftLeft:
        return textShiftLeft;
    case FunctionShiftRight:
        return textShiftRight;
    case FunctionRandom:
        return textRandom;
    default:
        return textNoFunctionName;
    }
}

unsigned CRBDiagCalculate::rotateLeft(unsigned value, unsigned char count, unsigned char width) const
{
    unsigned mask = 0;
    for (unsigned short i = 0; i < width; i++)
        mask = (mask << 1) + 1;
    return ((value << count) & mask) | (value >> (width - count));
}

unsigned CRBDiagCalculate::rotateRight(unsigned value, unsigned char count, unsigned char width) const
{
    unsigned mask = 0;
    for (unsigned short i = 0; i < width; i++)
        mask = (mask << 1) + 1;
    return ((value << (width - count)) & mask) | (value >> count);
}

int CRBDiagCalculate::setValue(int function, CDiagParameters *values, CDiagParameters **result)
{
    if (!values)
        return error(257, textSetNoInput);
    int value = values->int32(0);
    switch (function) {
    case FunctionSet:
        m_value = value;
        break;
    case FunctionSetSecond:
        m_second = value;
        m_hasSecond = 1;
        break;
    }
    *result = createParameters(0, 0);
    return ResultOutput;
}

int CRBDiagCalculate::calculate(int function, CDiagParameters *values, CDiagParameters **result)
{
    unsigned value;
    unsigned output;
    if (m_hasSecond)
        value = m_second;
    else if (values)
        value = values->int32(0);
    else
        return error(258, textCalculateNoInput);
    *result = createParameters(0, 0);
    switch (function) {
    case FunctionAdd:
        output = m_value + value;
        break;
    case FunctionSub:
        output = value - m_value;
        break;
    case FunctionSubReverse:
        output = m_value - value;
        break;
    case FunctionDiv:
        if (!m_value)
            return error(259, textDivThroughZero);
        output = value / m_value;
        break;
    case FunctionDivReverse:
        if (!value)
            return error(260, textDivReverseThroughZero);
        output = m_value / value;
        break;
    case FunctionMul:
        output = value * m_value;
        break;
    case FunctionScale:
        if (value > m_fromHigh)
            value = m_fromHigh;
        if (value < m_fromLow)
            value = m_fromLow;
        output = diagScale((int)value, (int)m_fromLow, (int)m_fromHigh, m_toLow, m_toHigh);
        break;
    case FunctionNot:
        output = ~value;
        break;
    case FunctionAnd:
        output = m_value & value;
        break;
    case FunctionOr:
        output = m_value | value;
        break;
    case FunctionXor:
        output = value ^ m_value;
        break;
    case FunctionNand:
        output = ~(m_value & value);
        break;
    case FunctionNor:
        output = ~(m_value | value);
        break;
    case FunctionNxor:
        output = ~(value ^ m_value);
        break;
    case FunctionShiftLeft:
        output = value << m_value;
        break;
    case FunctionShiftRight:
        output = value >> m_value;
        break;
    case FunctionRotateLeft8:
        output = rotateLeft(value, m_value, 8);
        break;
    case FunctionRotateRight8:
        output = rotateRight(value, m_value, 8);
        break;
    case FunctionRotateLeft16:
        output = rotateLeft(value, m_value, 16);
        break;
    case FunctionRotateRight16:
        output = rotateRight(value, m_value, 16);
        break;
    case FunctionRotateLeft32:
        output = rotateLeft(value, m_value, 32);
        break;
    case FunctionRotateRight32:
        output = rotateRight(value, m_value, 32);
        break;
    default:
        return error(261, textCalculateNoFunction);
    }
    diagAppend(output, m_width, result);
    return ResultOutput;
}

int CRBDiagCalculate::onDispatch(const CRBDiagInputRef &input, CDiagParameters **result)
{
    switch (input->function()) {
    case FunctionGet:
        return get(result);
    case FunctionRandom:
        return random(result);
    case FunctionSet:
    case FunctionSetSecond: {
        CDiagParameters *values = input->values();
        return setValue(input->function(), values, result);
    }
    default: {
        CDiagParameters *values = input->values();
        return calculate(input->function(), values, result);
    }
    }
}
