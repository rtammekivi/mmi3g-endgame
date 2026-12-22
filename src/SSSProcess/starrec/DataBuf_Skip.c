/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int DataBuf_Skip(struct DataBuf *buf, int count)
{
    if (buf == 0)
        return 3;
    if (buf->pos + count > buf->size)
        buf->pos += count - buf->size;
    else
        buf->pos += count;
    return 0;
}
