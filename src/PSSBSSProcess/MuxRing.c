/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "muxchan.h"

int MuxRing_Alloc(struct MuxRing *r, unsigned int size)
{
    int ret = 1;
    unsigned int n;

    StarRec_PAL_memset(r, 0, sizeof(*r));
    n = size + 1;
    r->buf = internStarRec_PAL_malloc(n);
    if (r->buf == 0)
        ret = 0;
    else {
        StarRec_PAL_memset(r->buf, 0, n);
        r->size = size;
        r->count = 0;
        r->start = r->buf;
        r->end = r->buf + n;
        r->rd = r->buf;
        r->wr = r->buf;
        r->empty = 1;
        r->f28 = 0;
    }
    return ret;
}

void MuxRing_Free(struct MuxRing *r)
{
    if (r->buf != 0) {
        internStarRec_PAL_free(r->buf);
        r->buf = 0;
    }
}

void MuxRing_Reset(struct MuxRing *r)
{
    r->rd = r->start;
    r->wr = r->start;
    r->count = 0;
    r->empty = 1;
    r->f28 = 0;
}
