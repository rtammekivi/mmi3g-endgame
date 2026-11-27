/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciReq {
    struct dl dl;
    char pad8[0x14];
    void (*cb)(void *ev);
    char pad20[0x18];
    unsigned char type;
    unsigned char flags;
};

struct dl *bt_hciReqFind(struct bt_hciReq *r, struct dl *list) __asm__("FUN_081ec3c4");
void bt_hciKick(void) __asm__("FUN_081ebc34");

void bt_hciReqDone(struct bt_hciReq *r) __asm__("FUN_081ec474");

void bt_hciReqDone(struct bt_hciReq *r)
{
    struct dl *p;

    dl_unlink(&r->dl);
    p = bt_hciReqFind(r, &bt_glob.hq[4]);
    if (p) {
        dl_unlink(p);
        dl_insertTail(&bt_glob.hq[1], p);
        bt_hciKick();
    }
    bt_glob.req = r;
    bt_glob.f30 = r->type;
    r->cb(&bt_glob.f30);
    bt_hciKick();
}
