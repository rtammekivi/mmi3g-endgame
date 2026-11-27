/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bt_buf.h"

void bt_bufInit(struct bt_buf *b, char *p, short size) __asm__("FUN_08212a9c");

void bt_bufInit(struct bt_buf *b, char *p, short size)
{
    b->begin = p;
    b->end = p + size;
    bt_bufReset(b);
}
