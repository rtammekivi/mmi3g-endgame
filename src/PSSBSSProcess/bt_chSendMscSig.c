/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

struct bt_muxTx *dl_pop(struct dl *h) __asm__("FUN_081ea14a");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
int bt_muxSend(unsigned char m, int x, struct bt_muxTx *t) __asm__("FUN_081f6a28");
void bt_timerStart(void *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");

int bt_chSendMscSig(struct bt_ch *c, unsigned char sig, unsigned char brk, unsigned char type) __asm__("FUN_081f489c");

int bt_chSendMscSig(struct bt_ch *c, unsigned char sig, unsigned char brk, unsigned char type)
{
    struct dl *q = &bt_glob.mux[c->f51].txFree;
    struct bt_muxTx *t;
    int len;
    int ret;

    if (q->next == q)
        return 12;
    t = dl_pop(q);
    if (brk) {
        len = 3;
        t->buf[3] = sig & 0xce;
        t->buf[4] = brk << 4 | 3;
    } else {
        len = 2;
        t->buf[3] = sig & 0xce | 1;
    }
    t->len = len + 2;
    t->buf[0] = type | 0xe1;
    c->f78 = type | 0xe1;
    t->buf[1] = len * 2 | 1;
    t->buf[2] = c->f53 << 2 | 3;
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
