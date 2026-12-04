/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-skip-blocks */
#include "btstack.h"
#include "btch.h"
#include "byteorder.h"

struct bt_msc {
    unsigned char b[5];
    char pad5;
    unsigned short w;
};

struct bt_muxTx *dl_pop(struct dl *h) __asm__("FUN_081ea14a");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
int bt_muxSend(unsigned char m, int x, struct bt_muxTx *t) __asm__("FUN_081f6a28");
void bt_timerStart(void *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");

int bt_chSendMsc(struct bt_ch *c, struct bt_msc *p, unsigned char type) __asm__("FUN_081f45f8");

int bt_chSendMsc(struct bt_ch *c, struct bt_msc *p, unsigned char type)
{
    struct dl *q = &bt_glob.mux[c->f51].txFree;
    struct bt_muxTx *t;
    int len;
    int ret;

    if (q->next == q)
        return 12;
    t = dl_pop(q);
    len = 1;
    if (p) {
        len = 8;
        t->buf[3] = p->b[0];
        t->buf[4] = p->b[1];
        t->buf[5] = p->b[2];
        t->buf[6] = p->b[3];
        t->buf[7] = p->b[4];
        le16_put(t->buf + 8, p->w);
    }
    t->len = len + 2;
    t->buf[0] = type | 0x91;
    c->f78 = type | 0x91;
    t->buf[1] = len * 2 | 1;
    t->buf[2] = c->f53 << 2 | 3;
    t->f10 = 0;
    ret = bt_muxSend(c->f51, 0, t);
    if (ret != 2)
        dl_append(&bt_glob.mux[c->f51].txFree, &t->dl);
    else if (type == 2) {
        bt_timerStart(bt_glob.dlc[c->f51][c->f52].ch->tmr, 20000, 1);
        bt_glob.dlc[c->f51][c->f52].flags |= 2;
    }
    return ret;
}
