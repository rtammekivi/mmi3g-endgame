#include "sse.h"

typedef struct {
    void *f0;
    short f4;
    short f6;
} Buf;

int clear_vec2(Buf *b)
{
    int ret = 0;

    if (b == 0)
        ret = 0x101;
    else {
        void *p = b->f0;

        b->f6 = ret;
        if (p != 0)
            StarRec_PAL_memset(p, 0, b->f4 << 4);
    }
    return ret;
}
