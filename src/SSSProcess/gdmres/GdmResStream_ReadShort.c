/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmResStream_ReadShort(struct GdmResStream *stream)
{
    const unsigned char *p = stream->pos;
    int value = (p[0] << 8) | p[1];

    stream->pos = p + 2;
    stream->left -= 2;
    return value;
}
