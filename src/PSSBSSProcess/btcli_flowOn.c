/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcli.h"

int btcli_flowOn(struct btcli *c) __asm__("FUN_0820ccb0");

int btcli_flowOn(struct btcli *c)
{
    int ret = 0;

    if (c == 0)
        return 3;
    if (bt_chFlow(&c->ch, 1) != 0)
        ret = 5;
    return ret;
}
