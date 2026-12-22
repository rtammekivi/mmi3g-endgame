/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

extern char s_0817956c[];

void StarRec_GetParam(const char *text, const char *name, const char *end, char *out)
{
    int n = 0;
    const char *stop = 0;
    const char *p = StarRec_PAL_strstr(text, name);

    if (p != 0) {
        p += StarRec_PAL_strlen(name);
        stop = p + StarRec_PAL_strcspn(p, end);
    }
    if (p != 0 && stop != 0) {
        if (stop - p > 255)
            stop = p + 255;
        for (; p < stop; n++)
            out[n] = *p++;
    }
    StarRec_PAL_strcpy(out + n, s_0817956c);
}
