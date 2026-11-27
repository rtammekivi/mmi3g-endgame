/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_serverValid(struct obex *o) __asm__("FUN_081e5eec");
int obex_serverSend(struct obex *o) __asm__("FUN_081e5e3c");

int obex_serverPut(struct obex *o) __asm__("FUN_081e4ce0");

int obex_serverPut(struct obex *o)
{
    int ret;
    unsigned char b;

    obex_lock();
    if (o == 0 || obex_serverValid(o) == 0)
        ret = 18;
    else {
        b = o->f22c;
        if (b == 0) {
            if (obex_serverSend(o) != 0) {
                o->f230 = (void (*)(unsigned char *))(int)b;
                ret = 0;
            } else
                ret = 1;
        } else
            ret = 11;
    }
    obex_unlock();
    return ret;
}
