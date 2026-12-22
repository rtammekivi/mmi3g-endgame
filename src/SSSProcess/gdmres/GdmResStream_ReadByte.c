/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

unsigned char GdmResStream_ReadByte(struct GdmResStream *stream)
{
    stream->left--;
    return *stream->pos++;
}
