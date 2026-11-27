/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "muxchan.h"

void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");

int MuxRing_Read(struct MuxRing *r, unsigned char *dst, unsigned int n)
{
    unsigned int len;
    unsigned int avail;

    if (n == 0)
        return 0;
    if (n > r->count)
        len = r->count;
    else
        len = n;
    avail = r->end - r->rd;
    if (len <= avail) {
        StarRec_PAL_memcpy(dst, r->rd, len);
        r->rd = r->rd + len;
    } else {
        StarRec_PAL_memcpy(dst, r->rd, avail);
        StarRec_PAL_memcpy(dst + avail, r->start, len - avail);
        r->rd = r->start + len - avail;
    }
    if (r->rd >= r->end)
        r->rd = r->start;
    r->count -= len;
    r->f28 = 0;
    if (r->count == 0)
        r->empty = 1;
    return len;
}
