/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmResStream_FindBlock(struct GdmResStream *stream, int tag)
{
    int id;

    stream->pos = stream->start;
    id = GdmResStream_ReadInt(stream);
    while (id != 0) {
        if (id == tag) {
            stream->left = GdmResStream_ReadInt(stream);
            return stream->left;
        }
        stream->pos += GdmResStream_ReadInt(stream);
        id = GdmResStream_ReadInt(stream);
    }
    stream->left = 0;
    return 0;
}
