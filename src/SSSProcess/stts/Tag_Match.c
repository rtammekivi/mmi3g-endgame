/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Tag_Match(const char *tag, const char **pos)
{
    int i = 0;
    int ret = 1;

    while ((*pos)[i] != 0 && (*pos)[i] == tag[i])
        i++;
    if (tag[i] == 0) {
        ret = 0;
        *pos += i;
    }
    return ret;
}

