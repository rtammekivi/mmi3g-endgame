/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "muxchan.h"

void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");

int MuxRing_Write(struct MuxRing *r, const unsigned char *src, unsigned int n)
{
    unsigned int len = 0;
    unsigned int avail;
    const unsigned char *p = src;

    if (n != 0) {
        if (n > r->size - r->count)
            len = r->size - r->count;
        else
            len = n;
        avail = r->end - r->wr;
        if (len <= avail) {
            StarRec_PAL_memcpy(r->wr, p, len);
            r->wr = r->wr + len;
        } else {
            StarRec_PAL_memcpy(r->wr, p, avail);
            StarRec_PAL_memcpy(r->start, p + avail, len - avail);
            r->wr = r->start + len - avail;
        }
        if (r->wr >= r->end)
            r->wr = r->start;
        r->count += len;
        r->empty = 0;
        if (r->count == r->size)
            r->f28 = 1;
    }
    return len;
}
