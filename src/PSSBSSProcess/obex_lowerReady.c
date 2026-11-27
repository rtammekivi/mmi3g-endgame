/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_lowerReady(struct obex_lower *l) __asm__("FUN_081e5ed0");

int obex_lowerReady(struct obex_lower *l)
{
    int ret = 0;

    if (l)
        ret = *l->state == 6;
    return ret;
}
