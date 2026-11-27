/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_nameReq {
    struct dl dl;
    unsigned char busy;
    char pad9[0xf];
    struct bt_lnk *lnk;
    void *cb;
    unsigned char addr[6];
    char pad26[0x12];
    unsigned char type;
    unsigned char flags;
};

struct bt_lnk *bt_lnkByAddr(unsigned char *addr) __asm__("FUN_081edfe8");
void bt_hciReqQueue(struct bt_nameReq *r) __asm__("FUN_081ec6f4");

int bt_nameRequest(struct bt_nameReq *r) __asm__("FUN_081f03f4");

int bt_nameRequest(struct bt_nameReq *r)
{
    int ret = 1;

    if (r && r->cb && !dl_contains(&bt_glob.hq[1], &r->dl) && !dl_contains(&bt_glob.hq[3], &r->dl)) {
        if (bt_glob.hciState > 1)
            ret = 22;
        else {
            r->busy = 17;
            r->type = 17;
            r->flags = 1;
            r->lnk = bt_lnkByAddr(r->addr);
            ret = 2;
            bt_hciReqQueue(r);
        }
    }
    return ret;
}
