/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

struct bt_sdpSrv *bt_lnkAt(unsigned int i) __asm__("FUN_081ef41c");

struct bt_sdpConn *bt_sdpConnAlloc(void) __asm__("FUN_081f9e50");

struct bt_sdpConn *bt_sdpConnAlloc(void)
{
    unsigned int i;
    struct bt_sdpConn *c = 0;
    struct bt_sdpSrv *l, *found;

    for (i = 0; i < 7; i++) {
        if (bt_glob.sdpConn[i].used == 0) {
            c = &bt_glob.sdpConn[i];
            c->busy = 0;
            goto done;
        }
    }
    found = 0;
    for (i = 0; (l = bt_lnkAt(i)) != 0; i++) {
        if (l->conn != 0 && l->state == 3 && l->f43 == 3) {
            found = l;
            if (l->conn->cont == 0) {
                c = l->conn;
                l->conn = 0;
                goto done;
            }
        }
    }
    if (found != 0) {
        c = found->conn;
        found->conn = 0;
    }
done:
    if (c != 0) {
        c->used = 1;
        c->cont = 0;
    }
    return c;
}
