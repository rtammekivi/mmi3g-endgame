/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "simap.h"

void simap_nop(void) __asm__("FUN_08211248");

void simap_nop(void)
{
}

int simap_notify(struct simap *p)
{
    int ret = 1;

    if (p->cb != 0)
        ret = p->cb(&p->f474, p->arg);
    return ret;
}
