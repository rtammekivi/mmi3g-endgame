#ifndef DIAGCONVERT_H
#define DIAGCONVERT_H

#include "CDiagParameters.h"

enum EDiagWidth {
    DIAG_WIDTH_INT8 = 7,
    DIAG_WIDTH_UINT8 = 8,
    DIAG_WIDTH_INT16 = 15,
    DIAG_WIDTH_UINT16 = 16,
    DIAG_WIDTH_INT32 = 31,
    DIAG_WIDTH_UINT32 = 32
};

enum EDiagValueType {
    DIAG_VALUE_CHAR = 1,
    DIAG_VALUE_UCHAR = 2,
    DIAG_VALUE_SHORT = 4,
    DIAG_VALUE_USHORT = 5,
    DIAG_VALUE_LONG = 6,
    DIAG_VALUE_ULONG = 7,
    DIAG_VALUE_UCHARARRAY = 11,
    DIAG_VALUE_STRING = 13,
    DIAG_VALUE_STREAM = 14,
    DIAG_VALUE_ANY = 15,
    DIAG_VALUE_BLOCK = 16
};

int diagCopyBytes(unsigned char **bytes, const CDiagParameters *parameters, CDiagByteOrder order)
    __asm__("FUN_08fd3c74");
void diagAppend(unsigned value, int width, CDiagParameters **parameters) __asm__("FUN_08fd3cdc");
void diagConvert(const CDiagParameters *parameters, unsigned type, CDiagParameter **result)
    __asm__("FUN_08fd3dbc");
void diagUnpack(const CDiagParameters *from, unsigned type, CDiagParameters **to) __asm__("FUN_08fd4904");

#endif
