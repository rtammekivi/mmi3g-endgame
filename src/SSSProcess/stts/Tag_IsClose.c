/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Tag_IsClose(const char *text)
{
    int i = 0;
    int ret = 0;

    while (text[i] == ' ' || text[i] == '\t' || text[i] == '\n')
        i++;
    if (text[i] != '>')
        ret = 1;
    return ret;
}

