/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacEndian.h"

int xacGetVectorSize(const short *vector) __asm__("FUN_08273360");

int xacGetVectorSize(const short *vector)
{
    int start;
    unsigned short head;
    if (!vector)
        return -1;
    start = (int)vector;
    head = XAC_BE16(*vector++);
    if (!(head & 0xc000)) {
        if (head)
            return 0;
        if ((short)XAC_BE16(vector[5]) < 0)
            return 18;
        return 14;
    }
    if ((short)head < 0) {
        do
            ;
        while ((short)XAC_BE16(*vector++) < 0);
    }
    return (short)((char *)vector - start);
}
