/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Tag_IsQuoteClose(const char *text)
{
    int ret = 0;
    int i;

    if (*text == '"') {
        i = 1;
        while (text[i] == ' ' || text[i] == '\t' || text[i] == '\n')
            i++;
        if (text[i] != '>')
            ret = 1;
    } else {
        ret = 1;
    }
    return ret;
}

