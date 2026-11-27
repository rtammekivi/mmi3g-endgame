/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bt_buf.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

short bt_bufWrite(struct bt_buf *b, const char *src, short n) __asm__("FUN_08212ab8");
short bt_bufRead(struct bt_buf *b, char *dst, short n) __asm__("FUN_08212b0a");

short bt_bufWrite(struct bt_buf *b, const char *src, short n)
{
    short i;

    n = MIN(n, (b->end - b->begin) - b->n);
    b->n += n;
    for (i = n; i-- != 0;) {
        *b->wr++ = *src++;
        if (b->wr >= b->end)
            b->wr = b->begin;
    }
    return n;
}

short bt_bufRead(struct bt_buf *b, char *dst, short n)
{
    short i = 0;

    n = MIN(n, b->n);
    while (i < n) {
        *dst++ = *b->rd++;
        i++;
        if (b->rd >= b->end)
            b->rd = b->begin;
    }
    b->n -= i;
    return i;
}
