/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int DynBuf_Extend(void **data, int *size, int *used, int n, int step, const char *caller)
{
    int err = 0;

    if (n > step)
        step = n;
    if (data == 0) {
        err = 0xd3c1;
    } else if (*data == 0) {
        int newSize;
        void *p;
        *size = 0;
        *used = 0;
        newSize = *size + step;
        p = internStarRec_PAL_malloc(newSize);
        if (p == 0) {
            err = 0xd310;
        } else {
            *size = newSize;
            *data = p;
            *used += n;
        }
    } else if (*used + n > *size) {
        int ns = *size + step;
        void *q = internStarRec_PAL_realloc(*data, ns);
        if (q == 0) {
            err = 0xd310;
        } else {
            *size = ns;
            *data = q;
            *used += n;
        }
    } else {
        *used += n;
    }
    return err;
}
