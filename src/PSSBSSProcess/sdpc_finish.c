/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

void sdpc_next(struct bt_sdpSrv *s) __asm__("FUN_081f8848");

void sdpc_finish(struct bt_sdpSrv *s, unsigned char type) __asm__("FUN_081f88e4");

void sdpc_finish(struct bt_sdpSrv *s, unsigned char type)
{
    bt_glob.sdpEv.type = type;
    bt_glob.sdpEv.req = s->cur;
    s->cur = 0;
    if (bt_glob.sdpEv.req != 0 && bt_glob.sdpEv.req->cb != 0)
        bt_glob.sdpEv.req->cb(&bt_glob.sdpEv);
    if (s->cur == 0)
        sdpc_next(s);
}
