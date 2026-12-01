/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btport.h"

int btport_create(struct btport **pp, void (*cb)(void), void *ctx) __asm__("FUN_0820b774");

int btport_create(struct btport **pp, void (*cb)(void), void *ctx)
{
    int ret = 0;
    struct btport *p;

    if (pp == 0)
        return 3;
    if (cb == 0)
        return 3;
    if (*pp != 0)
        return 3;
    *pp = internStarRec_PAL_malloc(sizeof(struct btport));
    if (*pp == 0)
        ret = 4;
    else {
        (*pp)->f4 = 0;
        (*pp)->event = btport_event;
        (*pp)->f0 = 0;
        (*pp)->cb = cb;
        (*pp)->ctx = ctx;
        (*pp)->state = 0;
        (*pp)->link = 0;
        (*pp)->opened = 0;
        (*pp)->fe4 = 0;
    }
    return ret;
}
