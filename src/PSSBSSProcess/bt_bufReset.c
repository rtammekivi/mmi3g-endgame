/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "bt_buf.h"

void bt_bufReset(struct bt_buf *b)
{
    b->rd = b->begin;
    b->wr = b->begin;
    b->n = 0;
}
