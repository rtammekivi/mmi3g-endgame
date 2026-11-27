/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_serverValid(struct obex *o) __asm__("FUN_081e5eec");
struct obex_req *obex_serverCurReq(struct obex *o) __asm__("FUN_081e4f20");

int obex_serverRemoveReq(struct obex *o, struct obex_req *r) __asm__("FUN_081e4f6c");

int obex_serverRemoveReq(struct obex *o, struct obex_req *r)
{
    unsigned char i;

    obex_lock();
    if (o == 0 || r == 0 || obex_serverValid(o) == 0) {
        obex_unlock();
        return 18;
    }
    if (obex_serverCurReq(o) == r) {
        obex_unlock();
        return 11;
    }
    for (i = 0; i < 1; i++) {
        if ((struct obex_req *)(&o->f298)[i] == r) {
            (&o->f298)[i] = 0;
            r->f8 = -1;
            obex_unlock();
            return 0;
        }
    }
    obex_unlock();
    return 1;
}
