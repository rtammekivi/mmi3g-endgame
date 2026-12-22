/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int DataBuf_Alloc(int size, struct DataBuf **out)
{
    char name[] = "DataBufAlloc";
    struct DataBuf *buf;
    int err = 0;

    buf = internStarRec_PAL_calloc(1, sizeof(struct DataBuf));
    if (buf != 0) {
        buf->data = internStarRec_PAL_calloc(size, sizeof(short));
        buf->size = size;
        buf->end = 0;
        buf->pos = 0;
    }
    if (buf == 0 || buf->data == 0) {
        DataBuf_Free(&buf);
        err = 1;
    }
    *out = buf;
    return err;
}
