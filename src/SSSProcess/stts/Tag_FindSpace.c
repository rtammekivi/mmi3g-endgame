/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

static inline int Tag_NotBlank(char c)
{
    return c != ' ' && c != '\t';
}

int Tag_FindSpace(const char *text, int *size)
{
    int n = 0;
    int ret = 0;

    if (text == 0 || size == 0) {
        ret = 1;
    } else {
        *size = 0;
        while (Tag_NotBlank(text[n]) && text[n] != '\n' && text[n] != 0)
            n++;
        if (text[n] == 0)
            ret = 1;
        *size = n;
    }
    return ret;
}
