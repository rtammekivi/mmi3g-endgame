/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int DataBuf_Read(struct DataBuf *buf, short *out, int count)
{
    short *data;
    int rest;
    int i;

    if (buf == 0)
        return 3;
    if (buf->end == buf->pos)
        return 5;
    data = buf->data + buf->pos;
    if (buf->pos + count > buf->size) {
        rest = buf->size - buf->pos;
        for (i = rest - 1; i >= 0; i--)
            out[i] = data[i];
        data = buf->data;
        out += rest;
        for (i = count - rest - 1; i >= 0; i--)
            out[i] = data[i];
    } else {
        while (--count >= 0)
            out[count] = data[count];
    }
    return 0;
}
