/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btport.h"

int btport_send(struct btport *p, void *buf, unsigned short len) __asm__("FUN_0820b9f0");

int btport_send(struct btport *p, void *buf, unsigned short len)
{
    int ret = 0;

    if (p == 0)
        return 3;
    if (buf == 0 && len != 0)
        return 3;
    if (p->state != 5)
        ret = 5;
    else if (buf != 0) {
        p->tx.len = len;
        p->tx.buf = buf;
        if (bt_chWrite(&p->ch, &p->tx) != 2)
            ret = 5;
    }
    return ret;
}
