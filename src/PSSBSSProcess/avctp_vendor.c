/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

extern const unsigned char avctp_btsig[3] __asm__("d_08390c4c");

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_putBE16(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
int avct_send2(struct avct_chan *c, struct avct_pkt *b) __asm__("FUN_0821b348");
unsigned char *avctp_txBuf(struct avctp *c, int rsp);

int avctp_vendor(struct avctp *c, struct avctp_req *r, unsigned char pdu, unsigned char arg, unsigned char type) __asm__("FUN_0821ff54");

int avctp_vendor(struct avctp *c, struct avctp_req *r, unsigned char pdu, unsigned char arg, unsigned char type)
{
    int ret = 18;
    struct avct_pkt *p = &c->vpkt;
    unsigned char *buf;

    if (c == 0)
        return 18;
    if (r == 0)
        return 18;
    if (r->len != 0 && r->data == 0)
        return 18;
    if (c->busy == 0) {
        buf = avctp_txBuf(c, 1);
        if (buf == 0)
            return 13;
        p->f9 = pdu;
        p->fa = 9;
        p->fb = 0;
        p->fc = 0;
        p->len = 7;
        bt_memcpy(p->data, avctp_btsig, 3);
        switch (pdu) {
        case 9:
        case 12:
        case 13:
        case 15:
            if (r->cont != 0)
                p->data[3] = r->cpdu;
            else
                p->data[3] = r->pdu;
            if (r->len > 0x1f9) {
                if (r->cont != 0) {
                    p->data[4] = 2;
                } else {
                    p->data[4] = 1;
                    r->cont = 1;
                    r->cpdu = r->pdu;
                }
                r->sent = 0x1f9;
                bt_putBE16(&p->data[5], 0x1f9);
            } else {
                if (r->cont != 0) {
                    p->data[4] = 3;
                    r->cont = 0;
                } else {
                    p->data[4] = 0;
                }
                r->sent = r->len;
                bt_putBE16(&p->data[5], r->len);
            }
            break;
        case 10:
            p->data[3] = r->pdu;
            p->data[4] = 0;
            r->len = 1;
            *r->data = arg;
            r->sent = 1;
            bt_putBE16(&p->data[5], 1);
            break;
        default:
            return ret;
        }
        bt_memcpy(buf, r->data, r->sent);
        p->f14 = r->sent;
        p->f18 = (int)buf;
        p->f8 = type;
        ret = avct_send2(&c->ch, p);
        if (ret == 2)
            c->busy = 1;
    } else {
        ret = 11;
    }
    return ret;
}
