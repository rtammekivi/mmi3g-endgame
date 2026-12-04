/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_l2pkt *bt_l2pktGet(int a) __asm__("FUN_08229894");

struct bt_l2pkt *bt_l2pktGet(int a)
{
    unsigned int i = 0;
    register struct dl *q __asm__("r1") = &bt_glob.sigq;
    struct dl *n = q->next;
    struct bt_l2pkt *ret;

    if (n == q)
        ret = 0;
    else {
        if (a == 0) {
            do {
                if (++i > 2)
                    goto take;
                n = n->next;
            } while (n != q);
            ret = 0;
            goto out;
        }
take:
        n = dl_removeHead(&bt_glob.sigq);
        ((struct bt_l2pkt *)n)->data = (unsigned char *)n + 0x3c;
        ((struct bt_l2pkt *)n)->len = ((struct bt_l2pkt *)n)->hlen = ((struct bt_l2pkt *)n)->extra = 0;
        ((struct bt_l2pkt *)n)->flags = 2;
        ret = (struct bt_l2pkt *)n;
    }
out:
    return ret;
}
