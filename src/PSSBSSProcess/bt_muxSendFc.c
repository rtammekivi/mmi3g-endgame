/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_muxTx *dl_pop(struct dl *h) __asm__("FUN_081ea14a");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
int bt_muxSend(unsigned char m, int x, struct bt_muxTx *t) __asm__("FUN_081f6a28");

int bt_muxSendFc(unsigned char m, int cmd, unsigned char type) __asm__("FUN_081f44c8");

int bt_muxSendFc(unsigned char m, int cmd, unsigned char type)
{
    struct bt_muxTx *t;
    int ret;

    {
        struct dl *q = &bt_glob.mux[m].txFree;

        if (q->next == q)
            return 12;
        t = dl_pop(q);
    }
    t->len = 2;
    if (cmd)
        t->buf[0] = type | 0xa1;
    else
        t->buf[0] = type | 0x61;
    t->buf[1] = 1;
    t->f10 = 0;
    ret = bt_muxSend(m, 0, t);
    if (ret != 2)
        dl_append(&bt_glob.mux[m].txFree, &t->dl);
    return ret;
}
