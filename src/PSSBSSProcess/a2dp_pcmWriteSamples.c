/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

struct a2dp_buf *a2dp_q0Get(struct a2dp_conn *c, int wait) __asm__("FUN_0820899c");
void a2dp_q1Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_08208b04");

void a2dp_pcmWriteSamples(struct a2dp_conn *c, const void *src, unsigned int n, int flags) __asm__("FUN_08208bf0");

void a2dp_pcmWriteSamples(struct a2dp_conn *c, const void *src, unsigned int n, int flags)
{
    struct a2dp_buf *b;

    if (c == 0)
        return;
    if (src == 0)
        return;
    if (n == 0)
        return;
    if (flags != 0)
        return;
    b = a2dp_q0Get(c, 0);
    if (b == 0)
        return;
    b->len = n * 2;
    StarRec_PAL_memcpy(b->data, src, b->len);
    a2dp_q1Put(c, b);
}
