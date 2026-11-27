/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"
#include "byteorder.h"

struct avdt_rx {
    unsigned char f0[4];
    void *data;
    unsigned char f8[6];
    unsigned char more;
    unsigned char ff;
    unsigned short len;
    unsigned char f12[6];
    unsigned char *p;
};

void avdt_rxParse(struct avdt_conn *c, struct avdt_rx *r, int rsp) __asm__("FUN_0821d958");

void avdt_rxParse(struct avdt_conn *c, struct avdt_rx *r, int rsp)
{
    struct avdt_cev ev;
    unsigned short left = r->len;
    unsigned short n;
    int done;
    unsigned char i;

    c->rp = r->p;
    ev.c = c;
    ev.data = r->data;
    ev.f14 = 0;
    while (left != 0) {
        n = (unsigned short)(c->need - c->have) < left ? (unsigned short)(c->need - c->have) : left;
        i = c->have;
        while (n != 0) {
            c->buf[i] = *c->rp++;
            left--;
            c->have++;
            n--;
            i++;
        }
        if (c->have != c->need)
            continue;
        switch (c->state) {
        case 0:
            c->need = c->buf[1];
            c->tlv.cat = c->buf[0];
            c->state++;
            break;
        case 1:
            switch (c->tlv.cat) {
            case 7:
                c->tlv.f4 = c->buf[1];
                c->tlv.f5 = c->need - 2;
                c->tlv.f8 = &c->buf[2];
                done = 1;
                break;
            case 4:
                c->tlv.fc = le16_get(c->buf);
                c->tlv.fe = c->need - 2;
                c->tlv.f10 = &c->buf[2];
                done = 1;
                break;
            default:
                done = 0;
                break;
            }
            c->state = 0;
            c->need = 2;
            if (done) {
                ev.p = &c->tlv;
                ev.len = sizeof(c->tlv);
                ev.type = rsp ? 8 : 6;
                c->cb(c, &ev);
            }
            break;
        }
        c->have = 0;
    }
    if (r->more == 0) {
        ev.type = rsp ? 9 : 7;
        ev.len = 0;
        c->cb(c, &ev);
    }
}
