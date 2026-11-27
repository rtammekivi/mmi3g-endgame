/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciReq {
    struct dl dl;
    char pad8[0x31];
    unsigned char flags;
};

struct dl *bt_hciReqFind(struct bt_hciReq *r, struct dl *list) __asm__("FUN_081ec3c4");
void bt_hciKick(void) __asm__("FUN_081ebc34");

void bt_hciReqQueue(struct bt_hciReq *r) __asm__("FUN_081ec6f4");

void bt_hciReqQueue(struct bt_hciReq *r)
{
    if ((r->flags & 1) && (bt_hciReqFind(r, &bt_glob.hq[1]) || bt_hciReqFind(r, &bt_glob.hq[3]))) {
        dl_insertTail(&bt_glob.hq[3], &r->dl);
        return;
    }
    dl_insertTail(&bt_glob.hq[1], &r->dl);
    bt_hciKick();
}
