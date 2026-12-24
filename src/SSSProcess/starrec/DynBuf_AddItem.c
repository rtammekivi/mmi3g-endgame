/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int DynBuf_AddItem(void **data, int *size, int *count, int itemSize, int step, const char *caller)
{
    void *p;
    int n;
    int ret = 0xd3c0;

    if (data != 0) {
        if (*data == 0) {
            *size = 0;
            *count = 0;
            n = *size + itemSize * step;
            p = internStarRec_PAL_malloc(n);
            if (p != 0) {
                ret = 0;
                *size = n;
                *data = p;
                (*count)++;
            } else
                ret = 0xd310;
        } else if (*count * itemSize >= *size) {
            n = *size + itemSize * step;
            p = internStarRec_PAL_realloc(*data, n);
            if (p != 0) {
                ret = 0;
                *size = n;
                *data = p;
                (*count)++;
            } else
                ret = 0xd310;
        } else {
            ret = 0;
            (*count)++;
        }
    }
    return ret;
}
