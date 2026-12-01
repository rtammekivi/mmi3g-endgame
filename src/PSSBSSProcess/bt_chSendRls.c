/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-skip-blocks */
#include "btstack.h"
#include "btch.h"

struct bt_muxTx *dl_pop(struct dl *h) __asm__("FUN_081ea14a");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
int bt_muxSend(unsigned char m, int x, struct bt_muxTx *t) __asm__("FUN_081f6a28");
void bt_timerStart(void *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");

int bt_chSendRls(struct bt_ch *c, unsigned char st, unsigned char type) __asm__("FUN_081f4768");

int bt_chSendRls(struct bt_ch *c, unsigned char st, unsigned char type)
{
    struct dl *q = &bt_glob.mux[c->f51].txFree;
    struct bt_muxTx *t;
    int ret;
    unsigned char v;
    unsigned char *b;

    if (q->next == q)
        return 12;
    t = dl_pop(q);
    t->len = 4;
    t->buf[0] = type | 0x51;
    c->f78 = type | 0x51;
    t->buf[1] = 5;
    t->buf[2] = c->f53 << 2 | 3;
    b = t->buf + 3;
    v = 0;
    if (st & 14)
        v = st & 14 | 1;
    *b = v;
    t->f10 = 0;
    ret = bt_muxSend(c->f51, 0, t);
    if (ret != 2) {
        dl_append(&bt_glob.mux[c->f51].txFree, &t->dl);
        return ret;
    }
    if (type == 2) {
        bt_timerStart(bt_glob.dlc[c->f51][c->f52].ch->tmr, 20000, 1);
        bt_glob.dlc[c->f51][c->f52].flags |= 2;
    }
    return ret;
}
