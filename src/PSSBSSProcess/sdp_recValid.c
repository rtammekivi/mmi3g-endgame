/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int sdp_deCheck(unsigned char *p, unsigned short len, int depth) __asm__("FUN_081fa3d0");

int sdp_recValid(struct bt_sdpRec *r) __asm__("FUN_081fa184");

int sdp_recValid(struct bt_sdpRec *r)
{
    unsigned char i;
    unsigned int last;

    if (r->nattr == 0)
        return 0;
    if (r->attrs[0].id != 1)
        return 0;
    last = 0;
    for (i = 0; i < r->nattr; i++) {
        if (r->attrs[i].id == 2)
            return 0;
        if (r->attrs[i].id <= last)
            return 0;
        last = r->attrs[i].id;
        if (!sdp_deCheck(r->attrs[i].val, r->attrs[i].len, 4))
            return 0;
    }
    return 1;
}

