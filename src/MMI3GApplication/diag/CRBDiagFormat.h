#ifndef CRBDIAGFORMAT_H
#define CRBDIAGFORMAT_H

#pragma interface

#include "CRBDiagBlock.h"

class CRBDiagFormat : public CRBDiagBlock {
public:
    enum {
        FunctionFormat,
        FunctionReformat,
        FunctionSetStartIndex,
        FunctionMakeTypeRight,
        FunctionFormatWithRest,
        NoFunction = 0xffff
    };

    enum { FromInput = -3 };

    enum {
        FormatInt8 = 7,
        FormatUInt8 = 8,
        FormatInt16 = 15,
        FormatUInt16 = 16,
        FormatUInt16Swapped = 17,
        FormatInt24 = 23,
        FormatUInt24 = 24,
        FormatUInt24Swapped = 25,
        FormatInt32 = 31,
        FormatUInt32 = 32,
        FormatUInt32Swapped = 33
    };

    CRBDiagFormat(int first, int count, const int *formats, const char *name, const char *processor);
    virtual int functionId(const char *name) const;
    virtual int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result);

    int readFormats(const CDiagParameters *values, short *first, short **formats) __asm__("FUN_093b5798");
    int setStartIndex(CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b584c");
    int makeTypeRight(const CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b5898");
    int format(const CDiagParameters *values, CDiagParameters **result, int withRest) __asm__("FUN_093b599c");
    void appendBytes(unsigned value, unsigned short count, int isBigEndian, CDiagParameters **result) __asm__("FUN_093b5fc0");
    int reformat(const CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093b6040");

private:
    int m_first;
    int m_count;
    int *m_formats;
    int m_startIndex;
};

#endif
