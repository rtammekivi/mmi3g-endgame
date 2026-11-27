/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btport.h"

int btport_ctlOn(struct btport *p) __asm__("FUN_0820b918");
int btport_ctlOff(struct btport *p) __asm__("FUN_0820b948");

int btport_ctlOn(struct btport *p)
{
    int ret = 0;

    if (p == 0)
        return 3;
    if (bt_chSendCtl(&p->ch, 1) != 2)
        ret = 5;
    return ret;
}

int btport_ctlOff(struct btport *p)
{
    int ret = 0;

    if (p == 0)
        return 3;
    if (bt_chSendCtl(&p->ch, 0) != 2)
        ret = 5;
    return ret;
}
