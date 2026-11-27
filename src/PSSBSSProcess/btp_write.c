/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"

int btp_txState(void *t, int a) __asm__("FUN_0821cab8");
unsigned short bt_linkMtu(unsigned short h) __asm__("FUN_082279c0");
int btp_txStart(struct btp_conn *c, struct btp_pkt *p) __asm__("FUN_08214490");
int btp_write(struct btp_conn *c, struct btp_pkt *p, unsigned char *h) __asm__("FUN_082145e8");

int btp_write(struct btp_conn *c, struct btp_pkt *p, unsigned char *h)
{
    int ret;
    unsigned short mtu, len;

    if (c == 0)
        return 18;
    if (p == 0)
        return 18;
    if (h == 0)
        return 18;
    if (c->sub.state != 3) {
        ret = 17;
    } else {
        if (btp_txState(c->fa0, 0) != 12)
            return 18;
        c->ff0 = h[4] * h[5];
        if (dl_contains(&c->txq, &p->link) != 0) {
            ret = 5;
        } else {
            mtu = bt_linkMtu(c->sub.mtu) - 13;
            len = p->len;
            if (len > mtu) {
                p->frags = len / mtu - 64;
                if (len % mtu != 0)
                    p->frags = len / mtu - 63;
                }
            p->f4c = 0;
            if (c->txq.next == &c->txq) {
                ret = btp_txStart(c, p);
                if (ret == 2)
                    dl_insertTail(&c->txq, &p->link);
            } else {
                dl_insertTail(&c->txq, &p->link);
                ret = 2;
            }
        }
    }
    return ret;
}
