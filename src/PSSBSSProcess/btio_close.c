/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

int btio_close(struct bt_ioh *h) __asm__("FUN_0820de68");

int btio_close(struct bt_ioh *h)
{
    struct btio_slot *s = h->handler;

    if (s >= btio_slots && s < btio_slots + 3) {
        if (s->dev != 0 && (s->dev->flags & 1)) {
            btio_devRelease(s->dev);
            s->dev = 0;
        }
        s->used = 0;
        h_free(h);
    }
    return 0;
}
