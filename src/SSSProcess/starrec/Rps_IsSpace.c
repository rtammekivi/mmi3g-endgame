/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int Rps_IsSpace(char c)
{
    int space = 0;
    int high;
    unsigned char u = c;

    if (u != 0) {
        high = u & 0x80;
        if (high == 0) {
            if (_Ctype[u] & 0x144)
                space = 1;
        }
    }
    return space;
}
