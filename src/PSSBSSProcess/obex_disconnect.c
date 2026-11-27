/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_disconnectReq(void *a) __asm__("FUN_081e6c50");
void obex_closed(struct obex *o) __asm__("FUN_081e4b40");

int obex_disconnect(void *a, struct obex *o) __asm__("FUN_081e5c78");

int obex_disconnect(void *a, struct obex *o)
{
    int ret = 4;

    obex_lock();
    if (a == 0 || o == 0) {
        obex_unlock();
        return 18;
    }
    if (o->ch.lower == 0) {
        obex_unlock();
        return 4;
    }
    if (o->f16 == 4)
        ret = obex_disconnectReq(a);
    if (o->f16 == 0 && (o->f17 & 1))
        ret = o->ch.lower->ops->close(o->ch.lower->ctx);
    if (ret == 2 || ret == 0) {
        o->f16 = 0;
        o->f17 = 2;
    }
    if (ret == 0) {
        o->f17 = ret;
        obex_closed(o);
    }
    obex_unlock();
    return ret;
}
