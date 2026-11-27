/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_hciReq {
    struct dl dl;
    char pad8[0x14];
    void (*cb)(void *ev);
    unsigned short op;
    char pad22[2];
    unsigned char *param;
    char pad28[4];
    int done;
    char pad30[8];
    unsigned char type;
};

struct bt_sco *bt_scoByHandle(int h) __asm__("FUN_081f1f08");

int bt_scoReqFail(struct bt_sco *s, struct bt_hciReq *r) __asm__("FUN_081f1f3c");

int bt_scoReqFail(struct bt_sco *s, struct bt_hciReq *r)
{
    if (r->op == 0x40f && s == bt_scoByHandle(le16_get(r->param) & 0xfff)) {
        r->done = 1;
        bt_glob.f31 = 2;
        bt_glob.req = r;
        bt_glob.f30 = r->type;
        r->cb(&bt_glob.f30);
        return 1;
    }
    return 0;
}
