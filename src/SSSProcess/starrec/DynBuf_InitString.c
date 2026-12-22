/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int DynBuf_InitString(char **data, int *size, int *used, int step, const char *caller)
{
    int err = 0;

    if (*data == 0 || *size == 0) {
        *size = 0;
        *used = 0;
        err = DynBuf_Extend((void **)data, size, used, 1, step, caller);
    }
    if (err == 0) {
        **data = 0;
        *used = 1;
    }
    return err;
}
