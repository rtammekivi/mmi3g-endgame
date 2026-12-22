/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c */
#include "diagScale.h"



int diagScale(int value, int fromLow, int fromHigh, int toLow, int toHigh)
{
    int isFlat = fromHigh == fromLow || toLow == toHigh;
    if (isFlat)
        return toLow;
    int product = (value - fromLow) * (toHigh - toLow);
    int range = fromHigh - fromLow;
    int quotient = product / range;
    int rest = product % range;
    int result = quotient + (rest >= range / 2);
    return result + toLow;
}

unsigned diagScale(unsigned value, unsigned fromLow, unsigned fromHigh, unsigned toLow, unsigned toHigh)
{
    int isFlat = fromHigh == fromLow || toLow == toHigh;
    if (isFlat)
        return toLow;
    unsigned product = (value - fromLow) * (toHigh - toLow);
    unsigned range = fromHigh - fromLow;
    unsigned quotient = product / range;
    unsigned rest = product % range;
    unsigned result = quotient + (rest >= range / 2);
    return result + toLow;
}
