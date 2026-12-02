/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

void be16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
void bt_putBE32(unsigned char *p, unsigned int v) __asm__("FUN_081ea0ec");
struct bt_sdpAttr *bt_sdpAttrByMask(struct bt_sdpRec *r, unsigned short m) __asm__("FUN_081f9550");
void bt_memcpy(void *d, const void *s, unsigned short n) __asm__("FUN_081d5c38");
int sdp_deLen(unsigned char *p, unsigned short *hl) __asm__("FUN_081fa344");

unsigned short sdps_attrCopy(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned short off, unsigned short len) __asm__("FUN_081f9594");

unsigned short sdps_attrCopy(struct bt_sdpSrv *s, struct bt_sdpFrame *f, unsigned short off, unsigned short len)
{
    struct bt_sdpConn *c;
    struct bt_sdpRec *r;
    unsigned short n;
    int t;

    while (off < len) {
        switch (s->conn->st) {
        case 0:
            s->conn->hdr[0] = 0x36;
            be16_put(&s->conn->hdr[1], s->conn->len - 3);
            s->conn->hoff = 0;
            s->conn->hlen = 3;
            s->conn->st = 2;
            break;
        case 1:
            s->conn->hdr[0] = 9;
            s->conn->hoff = 0;
            c = s->conn;
            r = c->rec;
            if (r->mask1e & c->mask) {
                be16_put(&c->hdr[1], 0);
                s->conn->hdr[3] = 10;
                bt_putBE32(&s->conn->hdr[4], s->conn->rec->handle);
                s->conn->hlen = 8;
                s->conn->st = 3;
                s->conn->rec->mask1e &= ~s->conn->mask;
            } else if (r->attrs->mask & c->mask) {
                c->attr = bt_sdpAttrByMask(r, c->mask);
                be16_put(&s->conn->hdr[1], s->conn->attr->id);
                s->conn->hlen = 3;
                s->conn->st = 4;
                s->conn->rec->attrs->mask &= ~s->conn->mask;
            } else if (r->mask20 & c->mask) {
                be16_put(&c->hdr[1], 2);
                s->conn->hdr[3] = 10;
                bt_putBE32(&s->conn->hdr[4], s->conn->rec->time);
                s->conn->hlen = 8;
                s->conn->st = 3;
                s->conn->rec->mask20 &= ~s->conn->mask;
            } else {
                c->attr = bt_sdpAttrByMask(r, c->mask);
                be16_put(&s->conn->hdr[1], s->conn->attr->id);
                s->conn->hlen = 3;
                s->conn->st = 4;
            }
            break;
        case 2:
        case 3:
        case 4:
            t = len - off;
            if (t > s->conn->hlen)
                t = s->conn->hlen;
            n = t;
            bt_memcpy(f->data + off, &s->conn->hdr[s->conn->hoff], n);
            off += n;
            s->conn->hlen -= n;
            s->conn->hoff += n;
            if (s->conn->hlen == 0) {
                if (s->conn->st <= 3)
                    s->conn->st = 1;
                else {
                    s->conn->st = 5;
                    s->conn->vlen = 0;
                }
            }
            break;
        case 5:
            if (s->conn->vlen == 0) {
                s->conn->vlen = sdp_deLen(s->conn->attr->val, &s->conn->voff);
                s->conn->vlen += s->conn->voff;
                s->conn->voff = 0;
            }
            t = len - off;
            if (t > s->conn->vlen)
                t = s->conn->vlen;
            n = t;
            bt_memcpy(f->data + off, s->conn->attr->val + s->conn->voff, n);
            off += n;
            s->conn->vlen -= n;
            s->conn->voff += n;
            if (s->conn->vlen == 0) {
                s->conn->attr->mask &= ~s->conn->mask;
                s->conn->st = 1;
            }
            break;
        }
    }
    return off;
}
