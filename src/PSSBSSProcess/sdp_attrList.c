/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

int sdp_deLen(unsigned char *p, unsigned short *hl) __asm__("FUN_081fa344");
unsigned short bt_getBE16(unsigned char *p) __asm__("FUN_081ea024");
unsigned short sdp_attrMark(struct bt_sdpSrv *s, struct bt_sdpRec *r, unsigned short id) __asm__("FUN_081f9304");

int sdp_attrList(struct bt_sdpSrv *s, struct bt_sdpRec *r, unsigned char *p) __asm__("FUN_081f93ec");

int sdp_attrList(struct bt_sdpSrv *s, struct bt_sdpRec *r, unsigned char *p)
{
    unsigned int i;
    unsigned short hl;
    unsigned int n;
    unsigned int off;
    int total;
    unsigned char *e;
    unsigned int t;
    register unsigned int lo __asm__("r13");
    unsigned int hi;

    r->mask1e &= ~s->conn->mask;
    r->mask20 &= ~s->conn->mask;
    for (off = 0; off < r->nattr; off++)
        r->attrs[off].mask &= ~s->conn->mask;
    total = 0;
    off = 0;
    n = sdp_deLen(p, &hl);
    while (off < n) {
        e = p + hl + off;
        t = *e & 7;
        switch (t) {
        case 1:
            lo = bt_getBE16(e + 1);
            off += 3;
            total += sdp_attrMark(s, r, lo);
            break;
        case 2:
            lo = bt_getBE16(e + 1);
            hi = bt_getBE16(p + hl + off + 3);
            if (lo == 0)
                total += sdp_attrMark(s, r, 0);
            if (lo <= 2 && hi >= 2)
                total += sdp_attrMark(s, r, 2);
            for (i = 0; i < r->nattr; i++) { __asm__("" : : "r"(i));
                if (r->attrs[i].id >= lo && r->attrs[i].id <= hi)
                    total += sdp_attrMark(s, r, r->attrs[i].id); }
            off += 5;
            break;
        }
    }
    __asm__("" : : "r"(total));
    return total;
}
