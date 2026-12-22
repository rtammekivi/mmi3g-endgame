/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SaipEventLists_DupString(void *event, char **out, const char *str)
{
    int ret = 1;
    char *buf = 0;
    unsigned int len;

    if (out == 0 || str == 0 || event == 0)
        ret = 3;
    else {
        len = StarRec_PAL_strlen(str);
        if (len == 0)
            ret = 3;
        else {
            buf = internStarRec_PAL_calloc(len + 1, 1);
            if (buf == 0)
                ret = 2;
            else if (StarRec_PAL_memcpy(buf, str, len) == 0)
                ret = 3;
            else
                *out = buf;
        }
        if (ret != 1 && buf == 0)
            internStarRec_PAL_free(buf);
    }
    return ret;
}
