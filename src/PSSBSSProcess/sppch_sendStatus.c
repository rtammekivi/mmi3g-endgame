/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-optimize-sibling-calls */
#include "sppch.h"

#include "byteorder.h"

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int sppch_l2Send(void *l, struct sppch_buf *b) __asm__("FUN_081f3ee8");
extern struct dl sppch_pool __asm__("d_083d5568");
extern const char sppch_statusMsg[12] __asm__("d_08386d20");

int sppch_sendStatus(unsigned char idx) __asm__("FUN_081e862c");

int sppch_sendStatus(unsigned char idx)
{
    unsigned int v;
    struct sppch_buf *b;

    v = be16_get(sppch.f14) & 31;
    if (sppch_pool.next == &sppch_pool)
        return 11;
    b = (struct sppch_buf *)dl_removeHead(&sppch_pool);
    sppch.ch[idx].f12 = 0;
    bt_memcpy(b->data, sppch_statusMsg, 12);
    b->data[8] = v / 10 + 48;
    b->data[9] = v % 10 + 48;
    b->len = 11;
    return sppch_l2Send(sppch.ch[idx].f124, b);
}
