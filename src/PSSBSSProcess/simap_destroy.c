/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "simap.h"

unsigned int simap_queueRemove(void *q) __asm__("FUN_08225b38");
int simap_destroy(struct simap **pp) __asm__("FUN_082113e0");

int simap_destroy(struct simap **pp)
{
    int ret = 0;

    if (*pp == 0)
        return 3;
    switch (simap_queueRemove((*pp)->f10)) {
    case 0:
    case 13:
        (*pp)->used = 0;
        *pp = 0;
        simap_count--;
        break;
    case 11:
        ret = 2;
        break;
    default:
        ret = 5;
        break;
    }
    return ret;
}
