/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

char *StarRec_PAL_strncpy(char *dst, const char *src, int n) __asm__("FUN_08048c40");

int avrcp_copyText(const char *src, short len, unsigned short charset, char **out) __asm__("FUN_0820a38c");

int avrcp_copyText(const char *src, short len, unsigned short charset, char **out)
{
    int ret = 0;

    if (src == 0)
        ret = 11;
    else if (out == 0)
        ret = 11;
    if (ret == 0) {
        if (charset == 106) {
            if (*out == 0)
                *out = internStarRec_PAL_calloc(len + 1, 1);
            StarRec_PAL_strncpy(*out, src, len);
        } else
            ret = 16;
    }
    return ret;
}
