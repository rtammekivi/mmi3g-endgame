/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Tag_SkipSpace(const char **pos)
{
    int i = 0;

    while ((*pos)[i] == ' ' || (*pos)[i] == '\t' || (*pos)[i] == '\n')
        i++;
    *pos += i;
    return 0;
}

