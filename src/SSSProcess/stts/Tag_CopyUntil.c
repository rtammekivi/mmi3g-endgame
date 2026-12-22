/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Tag_CopyUntil(const char *end, char *value, const char **pos)
{
    int ret;
    const char *found;
    const char *p;

    *value = 0;
    found = StarRec_PAL_strstr(*pos, end);
    if (found == 0) {
        ret = 1;
    } else {
        p = *pos;
        while (p != found)
            *value++ = *p++;
        *value = 0;
        ret = 0;
        *pos = found + StarRec_PAL_strlen(end);
    }
    return ret;
}

