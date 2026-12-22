/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmResStream_ReadInt(struct GdmResStream *stream)
{
    const unsigned char *p = stream->pos;
    int value = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];

    stream->pos = p + 4;
    stream->left -= 4;
    return value;
}
