/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int ShiftStream_Process(struct ShiftStream *stream)
{
    int ret = -2;
    int err;
    int i;
    int shift;
    int flags;
    short *in;
    short *out;

    if (stream != 0 && stream->state != 0 && stream->in != 0) {
        in = stream->in;
        out = stream->state->samples;
        shift = stream->state->shift;
        for (i = 0; i < 240; i++)
            *out++ = *in++ >> shift;
        err = ShiftStream_Run(stream);
        if (err == -1) {
            flags = ShiftStream_GetFlags(stream);
            if (flags != 0) {
                if (flags & 31)
                    err = 0;
                if (flags & 32)
                    err = 0;
                if (flags & 64)
                    err = 0;
            }
        }
        ret = err;
    }
    return ret;
}
