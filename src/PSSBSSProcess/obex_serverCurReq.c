/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

struct obex_req *obex_serverCurReq(struct obex *o) __asm__("FUN_081e4f20");

struct obex_req *obex_serverCurReq(struct obex *o)
{
    obex_lock();
    if (o->f294 != -1) {
        obex_unlock();
        return (struct obex_req *)(&o->f298)[o->f294];
    }
    obex_unlock();
    return 0;
}
