/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "bt_buf.h"

void bt_bufPeek(struct bt_buf *b, void **p, short *n) __asm__("FUN_08212b58");

void bt_bufPeek(struct bt_buf *b, void **p, short *n)
{
    *p = b->rd;
    *n = *n < (b->n > (unsigned short)(b->end - b->rd) ? (b->end - b->rd) : b->n)
        ? *n : (b->n > (unsigned short)(b->end - b->rd) ? (b->end - b->rd) : b->n);
}
