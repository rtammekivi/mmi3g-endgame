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
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");

void bt_hciReqDoneAll(struct bt_hciReq *r) __asm__("FUN_081ec764");

void bt_hciReqDoneAll(struct bt_hciReq *r)
{
    struct bt_hciReq *p;

    bt_glob.f30 = r->type;
    if (r->flags & 1) {
        while ((p = (struct bt_hciReq *)bt_hciReqFind(r, &bt_glob.hq[3])) != 0) {
            dl_unlink(&p->dl);
            if (p != r)
                memcpy(&p->pad20, &r->pad20, 24);
            bt_glob.req = p;
            p->cb(&bt_glob.f30);
        }
    } else {
        if (dl_contains(&bt_glob.hq[3], &r->dl))
            dl_unlink(&r->dl);
        bt_glob.req = r;
        r->cb(&bt_glob.f30);
    }
    bt_hciKick();
}
