/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_connCreate(struct a2dp_conn **out, void (*cb)(struct a2dp_connEvent *ev, void *ctx), void *ctx) __asm__("FUN_08202df0");

int a2dp_connCreate(struct a2dp_conn **out, void (*cb)(struct a2dp_connEvent *ev, void *ctx), void *ctx)
{
    int ret = 0;

    if (out == 0) {
        ret = 11;
    } else if (*out != 0) {
        ret = 11;
    } else if (cb == 0) {
        ret = 11;
    } else {
        *out = internStarRec_PAL_malloc(sizeof(struct a2dp_conn));
        if (*out == 0) {
            ret = 13;
        } else {
            (*out)->state = 0;
            (*out)->cb = cb;
            (*out)->ev.f4 = 0;
            (*out)->ev.b1 = 21;
            (*out)->ev.type = -1;
            (*out)->f184 = 0;
            (*out)->buf = 0;
            (*out)->cfg = 0;
            (*out)->ctx = ctx;
            (*out)->addr[0] = 0;
            (*out)->sep[0].delay = 0;
            (*out)->sep[0].f12 = 0;
            (*out)->sep[0].f10 = 0;
            (*out)->sep[1].f12 = 0;
            (*out)->sep[1].delay = 0;
            (*out)->sep[1].f10 = 0;
            (*out)->started = 0;
            (*out)->encoder = 0;
            (*out)->decoder = 0;
            (*out)->pendingStart = 0;
            (*out)->nsent = 0;
            (*out)->f314 = 0;
            (*out)->nrelease = 0;
            (*out)->ndisconnect = 0;
            (*out)->nreject = 0;
            (*out)->nconnect = 0;
            (*out)->ncmds = 0;
            (*out)->nmediaMsg = 0;
            (*out)->nmediaCmd = 0;
            (*out)->f30c = 0;
            (*out)->f310 = 0;
            (*out)->nsignalMsg = 0;
            (*out)->nmediaClose = 0;
            (*out)->nmediaOpen = 0;
            (*out)->nmediaDisconnect = 0;
        }
    }
    return ret;
}
