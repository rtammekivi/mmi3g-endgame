#include "sse.h"

typedef struct {
    char pad0[48];
    MStream s;
} Reader;

extern int mstream_read32(MStream *s, void *dst);

int reader_magic(Reader *const r, const int version)
{
    MStream *const s = &r->s;
    unsigned magic, v;
    int ret;

    ret = 0;
    if (mstream_read32(s, &magic) != 1)
        ret = 0x309;
    else if ((magic & 0xffffff00) == 0x0a0d0a00 && magic == (magic & 0xffffff00)) {
        if (mstream_read32(s, &v) != 1)
            ret = 0x309;
        else if (version != v)
            ret = 0x308;
    } else
        ret = 0x30c;
    return ret;
}
