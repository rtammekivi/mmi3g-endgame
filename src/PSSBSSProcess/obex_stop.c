/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_close(struct obex *o) __asm__("FUN_081e5da8");

int obex_stop(struct obex *o) __asm__("FUN_081e323c");

int obex_stop(struct obex *o)
{
    int ret;
    unsigned char busy;

    obex_lock();
    if (o == 0 || obex_valid(o) == 0)
        ret = 18;
    else {
        busy = o->f2a4;
        if (busy == 0) {
            if (obex_close(o) != 0) {
                o->f2a8 = (void *)(unsigned)busy;
                ret = 0;
            } else
                ret = 1;
        } else
            ret = 11;
    }
    obex_unlock();
    return ret;
}
