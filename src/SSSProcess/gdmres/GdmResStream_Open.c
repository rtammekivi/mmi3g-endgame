/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int StarRec_Crc32Calc(const void *data, unsigned int size);
unsigned int StarRec_Crc32Update(unsigned int crc, const void *data, unsigned int size);

static inline int GdmResStream_CheckBlocks(struct GdmResStream *stream, const unsigned char *const data, const int size,
                                           unsigned int crc)
{
    unsigned int count = 0;
    int id;
    int len;

    stream->pos = stream->start;
    id = GdmResStream_ReadInt(stream);
    while (id != 0) {
        len = GdmResStream_ReadInt(stream);
        if (id == 0x24242424 || id == 0x56455220 || id == 0x43464720 || id == 0x53595343 || id == 0x454e5452 ||
            id == 0x53544142 || id == 0x564d4150 || id == 0x434f4445)
            count++;
        else if (count <= 6)
            return 4;
        stream->pos += len;
        if (stream->pos > data + size)
            return 4;
        id = GdmResStream_ReadInt(stream);
    }
    if (stream->pos != data + size)
        return 4;
    if (StarRec_Crc32Update(StarRec_Crc32Calc(data, 24), data + 28, size - 28) == crc)
        return 0;
    return 4;
}

int GdmResStream_Open(struct GdmResStream *stream, const void *data, int tag, int version)
{
    int size;
    unsigned int crc;
    int ret;
    unsigned int info;

    stream->pos = (unsigned char *)data;
    stream->left = -1;
    if (data == 0)
        return 4;
    if (GdmResStream_ReadInt(stream) != 0x42535452)
        return 4;
    if (GdmResStream_ReadInt(stream) != tag)
        return 4;
    if (GdmResStream_ReadInt(stream) > version)
        return 4;
    stream->start = stream->pos;
    if (GdmResStream_ReadInt(stream) != 0x24242424)
        return 4;
    if (GdmResStream_ReadInt(stream) <= 11)
        return 4;
    size = GdmResStream_ReadInt(stream);
    crc = GdmResStream_ReadInt(stream);
    info = GdmResStream_ReadInt(stream);
    if ((unsigned char)(info >> 16) != 1 || (unsigned char)(info >> 8) != 0)
        return 4;
    ret = GdmResStream_CheckBlocks(stream, data, size, crc);
    stream->pos = stream->start;
    stream->left = 0;
    return ret;
}
