/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"
#include "byteorder.h"

struct bt_muxTx *dl_pop(struct dl *h) __asm__("FUN_081ea14a");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
int bt_muxSend(unsigned char m, int x, struct bt_muxTx *t) __asm__("FUN_081f6a28");
void bt_timerStart(void *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");

int bt_chSendPn(struct bt_ch *c, unsigned char type) __asm__("FUN_081f49d8");

int bt_chSendPn(struct bt_ch *c, unsigned char type)
{
    struct dl *q = &bt_glob.mux[c->f51].txFree;
    struct bt_muxTx *t;
    int ret;

    if (q->next == q)
        return 12;
    t = dl_pop(q);
    t->len = 10;
    bt_memset(t->buf, 0, 10);
    t->buf[0] = type | 0x81;
    c->f78 = type | 0x81;
    t->buf[1] = 0x11;
    t->buf[2] = c->f53;
    if (type == 2) {
        if (bt_glob.dlc[c->f51][c->f52].flags & 0x20)
            t->buf[3] = 0xf0;
    } else if ((c->f54 & 2) && (bt_glob.mux[c->f51].flags & 0x80))
        t->buf[3] = 0xe0;
    if (t->buf[3]) {
        t->buf[9] = c->f7f > 7 ? 7 : c->f7f;
        c->f7e = t->buf[9];
        c->f7a = c->f7f - c->f7e;
    }
    t->buf[4] = c->f0e;
    le16_put(t->buf + 6, c->mtu);
    t->f10 = 0;
    ret = bt_muxSend(c->f51, 0, t);
    if (ret != 2)
        dl_append(&bt_glob.mux[c->f51].txFree, &t->dl);
    else if (type == 2) {
        bt_timerStart(c->tmr, 20000, 1);
        bt_glob.dlc[c->f51][c->f52].flags |= 2;
    }
    return ret;
}
