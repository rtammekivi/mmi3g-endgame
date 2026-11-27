/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sbc.h"

int sbc_cfgValid(struct sbc *s) __asm__("FUN_08215408");

int sbc_cfgValid(struct sbc *s)
{
    int ret = 0;

    if (s->mode > 3)
        return ret;
    if (s->freq > 4)
        return ret;
    if (s->alloc > 1)
        return ret;
    switch (s->blocks) {
    case 4:
    case 8:
    case 12:
    case 16:
        break;
    default:
        return ret;
    }
    if (s->subbands != 4 && s->subbands != 8)
        return ret;
    ret = 1;
    return ret;
}
