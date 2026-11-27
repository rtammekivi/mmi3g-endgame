/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btport.h"

int btport_getInfo(struct btport *p, void **out) __asm__("FUN_0820ba80");

int btport_getInfo(struct btport *p, void **out)
{
    int ret = 0;

    if (p == 0)
        return 3;
    if (out == 0)
        return 3;
    if (*out != 0)
        return 3;
    *out = bt_chInfo(&p->ch);
    if (*out == 0)
        ret = 5;
    return ret;
}
