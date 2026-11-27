/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-optimize-sibling-calls */
#include "sppch.h"

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
extern struct dl sppch_pool __asm__("d_083d5568");
int sppch_l2Send(void *l, struct sppch_buf *b) __asm__("FUN_081f3ee8");

int sppch_send(unsigned char idx, const void *data, unsigned char len) __asm__("FUN_081e859c");

int sppch_send(unsigned char idx, const void *data, unsigned char len)
{
    struct sppch_buf *b;

    if (idx > 1)
        return 18;
    if (len > 50)
        len = 50;
    if (sppch.ch[idx].state <= 5)
        return 1;
    if (sppch_pool.next == &sppch_pool)
        return 11;
    b = (struct sppch_buf *)dl_removeHead(&sppch_pool);
    b->len = len;
    bt_memcpy(b->data, data, len);
    return sppch_l2Send(sppch.ch[idx].f124, b);
}
