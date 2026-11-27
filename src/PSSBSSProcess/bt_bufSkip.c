/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "bt_buf.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

void bt_bufSkip(struct bt_buf *b, short n) __asm__("FUN_08212ba2");

void bt_bufSkip(struct bt_buf *b, short n)
{
    short over;

    n = MIN(n, b->n);
    b->rd += n;
    b->n -= n;
    over = b->rd - b->end;
    if (over >= 0)
        b->rd = b->begin + over;
}
