/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __divdi3_i4=0x0804ab70 __sdivsi3_i4=0x08048e3c */
#include "kdvWay.h"

static inline bool isShort(int value)
{
    return (short)value == value;
}

static inline bool isUnsignedShort(int value)
{
    return (unsigned short)value == value;
}

int scale(int value, int numerator, int denominator)
{
    int result = 0;
    if (value) {
        if (!isShort(value) || !isUnsignedShort(numerator)) {
            long long product = value;
            product = product * numerator;
            product = product / denominator;
            result = product;
        } else {
            result = value * numerator / denominator;
        }
    }
    return result;
}
