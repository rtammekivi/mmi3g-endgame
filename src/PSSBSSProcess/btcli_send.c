/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcli.h"

int btcli_send(struct btcli *c, void *buf, unsigned short len) __asm__("FUN_0820cc5c");

int btcli_send(struct btcli *c, void *buf, unsigned short len)
{
    int ret = 0;

    if (c == 0)
        return 3;
    if (buf == 0)
        return 3;
    c->tx.buf = buf;
    c->tx.len = len;
    if (c->state != 4 || bt_chWrite(&c->ch, &c->tx) != 2)
        ret = 5;
    return ret;
}
