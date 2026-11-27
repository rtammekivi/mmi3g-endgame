/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "muxchan.h"

int MuxChan_HasTxData(struct MuxChan *c) __asm__("FUN_0815d98c");

int MuxChan_HasTxData(struct MuxChan *c)
{
    int ret;

    if (c->tx.empty == 0)
        ret = 1;
    else if (c->txcur != 0)
        ret = 1;
    else if (c->txbufs.next == (struct MuxBuf *)&c->txbufs)
        ret = 0;
    else
        ret = 1;
    return ret;
}
