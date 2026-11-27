/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btport.h"

int btport_flowOn(struct btport *p) __asm__("FUN_0820ba50");

int btport_flowOn(struct btport *p)
{
    int ret = 0;

    if (p == 0)
        return 3;
    if (bt_chFlow(&p->ch, 1) != 0)
        ret = 5;
    return ret;
}
