/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_serverValid(struct obex *o) __asm__("FUN_081e5eec");

int obex_serverAddReq(struct obex *o, struct obex_req *r) __asm__("FUN_081e4e8c");
int obex_serverAddReq(struct obex *o, struct obex_req *r)
{
    unsigned char i;

    obex_lock();
    if (o == 0 || r == 0 || obex_serverValid(o) == 0) {
        obex_unlock();
        return 18;
    }
    if ((unsigned)r->f4 > 16) {
        obex_unlock();
        return 1;
    }
    for (i = 0; i < 1; i++) {
        if ((&o->f298)[i] == 0) {
            r->f8 = -1;
            (&o->f298)[i] = (int)r;
            obex_unlock();
            return 0;
        }
    }
    obex_unlock();
    return 1;
}
