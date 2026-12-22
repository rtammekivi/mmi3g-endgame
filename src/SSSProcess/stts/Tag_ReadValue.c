/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Tag_ReadValue(char *value, const char **pos)
{
    int ret = 0;
    const char *p = *pos;
    int done = 0;

    *value = 0;
    while (*p != 0) {
        while (*p != '"' && *p != '\\' && *p != 0)
            *value++ = *p++;
        if (*p == '"') {
            if (Tag_IsQuoteClose(p) == 0) {
                *value = 0;
                p++;
                done = 1;
            } else {
                *value++ = *p++;
            }
        } else if (*p == '\\') {
            if (p[1] == '\\') {
                p++;
                *value++ = *p++;
            } else if (p[1] == '"') {
                if (Tag_IsQuoteClose(p + 1) == 0) {
                    *value++ = *p++;
                } else {
                    *value++ = *p++;
                    *value++ = *p++;
                }
            } else {
                *value++ = *p++;
            }
        } else {
            ret = 1;
        }
        if (done)
            break;
    }
    if (!done && *p == 0)
        ret = 1;
    else
        *pos = p;
    return ret;
}
