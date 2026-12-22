/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int Rps_IsSpace(unsigned char c)
{
    int space = 0;
    int high;

    if (c != 0) {
        high = c & 0x80;
        if (high == 0) {
            if (_Ctype[c] & 0x144)
                space = 1;
        }
    }
    return space;
}
