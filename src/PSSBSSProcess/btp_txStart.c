/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"

int btp_txState(void *t, void *a) __asm__("FUN_0821cab8");
unsigned short bt_linkMtu(unsigned short h) __asm__("FUN_082279c0");
int btp_send(struct btp_conn *c, void *b) __asm__("FUN_0821444c");
int btp_txStart(struct btp_conn *c, struct btp_pkt *p) __asm__("FUN_08214490");

int btp_txStart(struct btp_conn *c, struct btp_pkt *p)
{
    unsigned short rem = p->total - p->f4c;
    register unsigned char *frag asm("r11") = (unsigned char *)p->data + p->f4c;
    unsigned char hl;
    unsigned short mtu, n, len;
    unsigned char k;
    int ret;

    p->f1e = 1;
    hl = btp_txState(c->fa0, p->f3c) + 1;
    p->hl = hl;
    mtu = bt_linkMtu(c->sub.mtu) - hl;
    len = p->len;
    if (len > mtu) {
        if (p->frags & 64)
            p->f4e = 0;
        if ((p->frags & 15) > 1) {
            p->chunk = mtu < rem ? mtu : rem;
        } else {
            p->chunk = p->len - p->f4e;
            c->fa8 += c->ff0;
        }
    } else {
        p->chunk = n = mtu < rem ? mtu : rem;
        k = n / len;
        if (k == 0)
            return 1;
        c->fa8 += c->ff0 * k;
        p->chunk = k * p->len;
        p->frags = k;
    }
    p->frag = frag;
    p->hl = hl;
    ret = btp_send(c, p->f10);
    if (ret == 2) {
        c->fa4++;
        p->f20 = 1;
        p->f4c += p->chunk;
        p->f4e += p->chunk;
    }
    return ret;
}
