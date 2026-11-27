/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_muxSend(unsigned char m, int x, struct bt_muxTx *t) __asm__("FUN_081f6a28");

int bt_muxSendCtl(unsigned char m, unsigned char n, unsigned char type) __asm__("FUN_081f443c");

int bt_muxSendCtl(unsigned char m, unsigned char n, unsigned char type)
{
    struct bt_muxTx *t;
    int ret;

    t = &bt_glob.mux[m].tx;

    t->len = n + 2;
    t->buf[0] = type | 33;
    t->buf[1] = n * 2 | 1;
    t->f10 = 0;
    ret = bt_muxSend(m, 0, t);
    if (ret == 2) {
        if (type == 2)
            bt_glob.mux[m].flags |= 16;
        else
            bt_glob.mux[m].flags |= 32;
    }
    return ret;
}
