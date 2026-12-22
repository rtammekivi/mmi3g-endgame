/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int DataBuf_Write(struct DataBuf *buf, const short *in, int count) __asm__("FUN_0810ce2e");

int DataBuf_Write(struct DataBuf *buf, const short *in, int count)
{
    int end;
    int pos;
    int rest;
    int i;
    short *out;

    if (buf == 0)
        return 3;
    end = buf->end;
    pos = buf->pos;
    if (end >= pos) {
        end += count;
        end -= buf->size;
    } else
        end += count;
    if (end > pos)
        return 4;
    out = buf->data + buf->end;
    if (buf->end + count > buf->size) {
        rest = buf->size - buf->end;
        for (i = rest - 1; i >= 0; i--)
            out[i] = in[i];
        out = buf->data;
        in += rest;
        for (i = count - rest - 1; i >= 0; i--)
            out[i] = in[i];
        count -= buf->size;
    } else {
        for (i = count - 1; i >= 0; i--)
            out[i] = in[i];
    }
    buf->end += count;
    return 0;
}
