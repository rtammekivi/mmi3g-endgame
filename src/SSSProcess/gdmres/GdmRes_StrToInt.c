/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_StrToInt(const unichar *s)
{
    int value = 0;
    int neg = 0;

    if (s != 0) {
        if (*s == '-') {
            s++;
            neg = 1;
        }
        while (*s >= '0' && *s <= '9') {
            value = value * 10 + *s - '0';
            s++;
        }
    }
    return neg ? -value : value;
}
