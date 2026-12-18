/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

extern const unsigned char avctp_btsig[3] __asm__("d_08390c4c");

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_putBE16(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
int avct_send(struct avct_chan *c, struct avct_pkt *b) __asm__("FUN_0821b2cc");
unsigned char avctp_allocLabel(struct avctp *c) __asm__("FUN_0821f7e4");
unsigned char *avctp_txBuf(struct avctp *c, int rsp);

int avctp_cmd(struct avctp *c, struct avctp_req *r) __asm__("FUN_082216f8");
int avctp_abortContinue(struct avctp *c, unsigned char pdu) __asm__("FUN_0822183c");
int avctp_continue(struct avctp *c, unsigned char pdu) __asm__("FUN_08221878");

int avctp_cmd(struct avctp *c, struct avctp_req *r)
{
    int ret;
    struct avct_pkt *p = &c->cpkt;
    unsigned char *buf;

    if (c == 0)
        return 18;
    if (r == 0)
        return 18;
    if (r->len != 0 && r->data == 0)
        return 18;
    if (r->len > AVCTP_TXBUF)
        return 18;
    if (c->cbusy == 0) {
        buf = avctp_txBuf(c, 0);
        if (buf == 0)
            return 13;
        switch (r->pdu) {
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x15:
        case 0x16:
        case 0x20:
        case 0x30:
            p->f9 = 1;
            break;
        case 0x14:
        case 0x17:
        case 0x18:
        case 0x40:
        case 0x41:
            p->f9 = 0;
            break;
        case 0x31:
            p->f9 = 3;
            break;
        default:
            ret = 18;
            goto out;
        }
        p->fa = 9;
        p->fb = 0;
        p->fc = 0;
        p->len = 7;
        bt_memcpy(p->data, avctp_btsig, 3);
        p->data[3] = r->pdu;
        p->data[4] = 0;
        r->cont = 0;
        bt_putBE16(&p->data[5], r->len);
        bt_memcpy(buf, r->data, r->len);
        p->f14 = r->len;
        p->f18 = (int)buf;
        p->f8 = avctp_allocLabel(c);
        ret = avct_send(&c->ch, p);
        if (ret == 2)
            c->cbusy = 1;
    } else {
        ret = 11;
    }
out:
    return ret;
}

int avctp_abortContinue(struct avctp *c, unsigned char pdu)
{
    struct avctp_req *r = &c->req;

    if (c == 0)
        return 18;
    r->pdu = 0x41;
    *r->data = pdu;
    r->len = 1;
    return avctp_cmd(c, r);
}

int avctp_continue(struct avctp *c, unsigned char pdu)
{
    struct avctp_req *r = &c->req;

    if (c == 0)
        return 18;
    r->pdu = 0x40;
    *r->data = pdu;
    r->len = 1;
    return avctp_cmd(c, r);
}
