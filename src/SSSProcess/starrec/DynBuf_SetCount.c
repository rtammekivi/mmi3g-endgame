/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int DynBuf_SetCount(void **data, int *size, int *count, int itemSize, int n, int spare, const char *caller)
{
    void *p;
    int bytes;
    int ret = 0;

    if (data == 0)
        ret = 0xd3c1;
    else if (*data == 0) {
        *size = 0;
        *count = 0;
        bytes = itemSize * (spare + n);
        p = internStarRec_PAL_malloc(bytes);
        if (p == 0)
            ret = 0xd310;
        else {
            *data = p;
            *size = bytes;
            *count = n;
        }
    } else if (n * itemSize > *size) {
        bytes = itemSize * (spare + n);
        p = internStarRec_PAL_realloc(*data, bytes);
        if (p == 0)
            ret = 0xd310;
        else {
            *data = p;
            *size = bytes;
            *count = n;
        }
    } else
        *count = n;
    return ret;
}
