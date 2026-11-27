/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdp.h"

struct bt_sdpSrv *bt_lnkAt(unsigned int i) __asm__("FUN_081ef41c");

struct bt_sdpSrv *bt_lnkByCid(unsigned short cid, unsigned char alt) __asm__("FUN_081fa2e4");

struct bt_sdpSrv *bt_lnkByCid(unsigned short cid, unsigned char alt)
{
    unsigned int i;
    struct bt_sdpSrv *l;
    unsigned short v;

    for (i = 0; (l = bt_lnkAt(i)) != 0; i++) {
        if (!alt) {
            if (l->conn)
                v = l->conn->cid;
            else
                v = 0;
        } else
            v = l->cid9c;
        if (v == cid)
            return l;
    }
    return 0;
}
