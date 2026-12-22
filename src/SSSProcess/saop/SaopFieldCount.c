/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopFieldCount(const char *str, int len, unsigned int *count)
{
    int ret = 0;
    unsigned int i;

    if (str == 0 || count == 0)
        ret = 1;
    else {
        if (len != 0)
            *count += 1;
        for (i = 0; i < len; i++) {
            if (*str == ',')
                *count += 1;
            str++;
        }
    }
    return ret;
}
