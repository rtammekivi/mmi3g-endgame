/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int sdp_deLen(unsigned char *p, unsigned short *hl) __asm__("FUN_081fa344");
int bt_sdpWalk(unsigned char *p, void *ctx, unsigned short a, unsigned short depth) __asm__("FUN_081f8e9c");

int bt_sdpRecMatch(struct bt_sdpRec *r, unsigned char *p) __asm__("FUN_081f8f64");

int bt_sdpRecMatch(struct bt_sdpRec *r, unsigned char *p)
{
    unsigned short hl;
    int n = sdp_deLen(p, &hl);
    unsigned char i;

    for (i = 0; i < r->nattr; i++)
        if (bt_sdpWalk(r->attrs[i].val, p + hl, n, 0))
            return 1;
    return 0;
}
