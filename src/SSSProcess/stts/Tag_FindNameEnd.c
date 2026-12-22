/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Tag_FindNameEnd(const char *text, int *size)
{
    int i = 0;
    int ret = 0;

    if (text == 0 || size == 0) {
        ret = 1;
    } else {
        *size = 0;
        while (text[i] != ' ' && text[i] != '\t' && text[i] != '\n' && text[i] != 0 && text[i] != '=')
            i++;
        if (text[i] == 0)
            ret = 1;
        *size = i;
    }
    return ret;
}

