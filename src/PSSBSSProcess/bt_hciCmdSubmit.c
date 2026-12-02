/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciCmdReq {
    struct dl dl;
    unsigned char busy;
    char pad9[0x13];
    void *cb;
    unsigned short op;
    unsigned char len;
    char pad23;
    unsigned char *param;
    char pad28[0x10];
    unsigned char type;
    unsigned char flags;
};

int dl_contains(struct dl *h, struct dl *n) __asm__("FUN_081ea17e");
void bt_hciReqConn(struct bt_hciCmdReq *r) __asm__("FUN_081ec810");
struct dl *bt_hciReqFind(struct bt_hciCmdReq *r, struct dl *list) __asm__("FUN_081ec3c4");
void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_hciCmdSubmit(struct bt_hciCmdReq *r) __asm__("FUN_081f10d8");

int bt_hciCmdSubmit(struct bt_hciCmdReq *r)
{
    int ret = 1;
    unsigned char len;

    if (r == 0 || r->cb == 0)
        goto out;
    if (dl_contains(&bt_glob.hq[1], &r->dl) || dl_contains(&bt_glob.hq[3], &r->dl) || dl_contains(&bt_glob.hq[4], &r->dl))
        goto out;
    if (bt_glob.hciState > 1) {
        ret = 22;
        goto out;
    }
    len = r->len;
    if (len > 248 || (len != 0 && r->param == 0)) {
        ret = 18;
        goto out;
    }
    ret = 2;
    bt_hciReqConn(r);
    r->busy = 26;
    r->type = 23;
    if ((r->flags & 2) && (bt_hciReqFind(r, &bt_glob.hq[1]) || bt_hciReqFind(r, &bt_glob.hq[3]))) {
        dl_insertTail(&bt_glob.hq[4], &r->dl);
        goto out;
    }
    dl_insertTail(&bt_glob.hq[1], &r->dl);
    bt_hciKick();
out:
    return ret;
}
