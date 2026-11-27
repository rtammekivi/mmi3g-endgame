/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sbc.h"

void sbc_flush(struct sbc *s, struct sbc_buf *b) __asm__("FUN_08215be8");

void sbc_flush(struct sbc *s, struct sbc_buf *b)
{
    bt_memset(b->data, 0, s->frameLen);
    b->len = s->frameLen;
    sbc_reset(s);
}
