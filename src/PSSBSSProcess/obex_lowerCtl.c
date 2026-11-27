/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_lowerCtl(struct obex *o, void *arg) __asm__("FUN_081e5d4c");

int obex_lowerCtl(struct obex *o, void *arg)
{
    int ret = 0;
    struct obex_lower *l;

    obex_lock();
    if (o == 0 || arg == 0)
        ;
    else {
        l = o->ch.lower;
        if (l != 0 && l->ops->ctl != 0)
            ret = l->ops->ctl(l->ctx, arg);
    }
    obex_unlock();
    return ret;
}
