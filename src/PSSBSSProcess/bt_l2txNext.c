/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_lnk *bt_lnkByHandle(unsigned short h) __asm__("FUN_081ee118");
struct bt_l2pkt *bt_l2txNext(unsigned short h) __asm__("FUN_08228370");

struct bt_l2pkt *bt_l2txNext(unsigned short h)
{
    struct bt_l2pkt *p = 0;
    struct bt_lnk *l;
    struct dl *q;
    register struct dl *n __asm__ ("r3");
    unsigned char *b;
    unsigned int len;
    int off;
    unsigned char e;
    unsigned short cid;

    l = bt_lnkByHandle(h & 0xfff);
    if (l)
        q = &l->q8c;
    else if (h == 0x8f00)
        q = &bt_glob.bcLnk.q8c;
    else
        return 0;
    for (n = q->next; n != q; n = n->next) {
        p = (struct bt_l2pkt *)n;
        dl_unlink(n);
        break;
    }
    if (p) {
        const int off2 = 0x15 - p->extra;
        len = p->len + p->extra + p->hlen;
        off = off2;
        if (p->flags & 0x10)
            len += 2;
        p->f20[off] = len;
        p->f20[off + 1] = len >> 8;
        p->f20[off + 2] = p->n;
        p->f20[off + 3] = p->n >> 8;
        p->extra += 4;
    }
    return p;
}
