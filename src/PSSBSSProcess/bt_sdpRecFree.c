/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

struct bt_sdpSrv *bt_lnkAt(unsigned int i) __asm__("FUN_081ef41c");
struct bt_sdpAttr *bt_sdpAttrByMask(struct bt_sdpRec *r, unsigned short m) __asm__("FUN_081f9550");

void bt_sdpRecFree(struct bt_sdpRec *r) __asm__("FUN_081fa058");

void bt_sdpRecFree(struct bt_sdpRec *r)
{
    unsigned int i;
    struct bt_sdpSrv *s;
    unsigned short m;

    for (i = 0; (s = bt_lnkAt(i)) != 0; i++) {
        if (s->conn == 0)
            continue;
        m = s->conn->mask;
        if ((r->mask & m) || (r->mask1e & m) || (r->mask20 & m) || bt_sdpAttrByMask(r, m))
            s->conn->cont = 0;
    }
}
