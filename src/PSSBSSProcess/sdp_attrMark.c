/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

int sdp_deLen(unsigned char *p, unsigned short *hl) __asm__("FUN_081fa344");

unsigned short sdp_attrMark(struct bt_sdpSrv *s, struct bt_sdpRec *r, unsigned short id) __asm__("FUN_081f9304");

unsigned short sdp_attrMark(struct bt_sdpSrv *s, struct bt_sdpRec *r, unsigned short id)
{
    unsigned char i;
    volatile unsigned short l[2];

    l[1] = 0;
    for (i = 0; i < r->nattr; i++) {
        if (id == 0 && !(r->mask1e & s->conn->mask)) {
            r->mask1e |= s->conn->mask;
            l[1] = 8;
            break;
        }
        if (id == 2 && !(r->mask20 & s->conn->mask)) {
            r->mask20 |= s->conn->mask;
            l[1] = 8;
            break;
        }
        if (r->attrs[i].id == id && !(r->attrs[i].mask & s->conn->mask)) {
            r->attrs[i].mask |= s->conn->mask;
            l[1] = sdp_deLen(r->attrs[i].val, (unsigned short *)&l[0]);
            l[1] += l[0] + 3;
            break;
        }
    }
    return l[1];
}
