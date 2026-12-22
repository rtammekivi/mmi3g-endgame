#ifndef CORIONPARTLAYOUT_H
#define CORIONPARTLAYOUT_H

#pragma interface

#include "COrionContainerObject.h"

inline UInt32 greatestCommonDivisor(UInt32 a, UInt32 b)
{
    if (a == 0)
        return b;
    if (b == 0)
        return a;
    while (true) {
        UInt32 rest = a % b;
        a = b;
        if (rest == 0)
            break;
        b = rest;
    }
    return a;
}

inline UInt16 leastCommonMultiple(UInt32 a, UInt32 b)
{
    return a * b / greatestCommonDivisor(a, b);
}

inline int isUsed(const UInt8 *usedBits, UInt32 position)
{
    UInt32 index = position >> 3;
    UInt32 shift = position & 7;
    return (usedBits[index] >> shift) & 1;
}

#endif
