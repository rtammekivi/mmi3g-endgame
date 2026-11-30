/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

int DmlMgrDeviceList_WriteString(const char *s, void *fp)
{
    int ret = 0;
    unsigned int len;

    if (s == 0)
        ret = 3;
    else if (fp == 0)
        ret = 3;
    else {
        len = StarRec_PAL_strlen(s);
        if (StarRec_PAL_fwrite(&len, 4, 1, fp) != 1)
            ret = 1;
        if (ret != 1) {
            if (len != StarRec_PAL_fwrite(s, 1, len, fp))
                ret = 1;
        }
    }
    return ret;
}
