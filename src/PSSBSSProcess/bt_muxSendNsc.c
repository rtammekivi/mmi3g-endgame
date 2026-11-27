/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_muxTx *dl_pop(struct dl *h) __asm__("FUN_081ea14a");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
int bt_muxSend(unsigned char m, int x, struct bt_muxTx *t) __asm__("FUN_081f6a28");

int bt_muxSendNsc(unsigned char m, unsigned char type) __asm__("FUN_081f4564");

int bt_muxSendNsc(unsigned char m, unsigned char type)
{
    struct bt_muxTx *t;
    struct dl *q;
    int ret = 12;

    if (type & 2) {
        q = &bt_glob.mux[m].txFree;
        if (q->next == q)
            goto out;
        t = dl_pop(q);
        t->len = 3;
        t->buf[0] = 17;
        t->buf[1] = 3;
        t->buf[2] = type;
        t->f10 = 0;
        ret = bt_muxSend(m, 0, t);
        if (ret != 2)
            dl_append(q, &t->dl);
    }
out:
    return ret;
}
