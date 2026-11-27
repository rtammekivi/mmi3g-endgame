/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_sdpAttr *bt_sdpAttrByMask(struct bt_sdpRec *r, unsigned short m) __asm__("FUN_081f9550");

struct bt_sdpAttr *bt_sdpAttrByMask(struct bt_sdpRec *r, unsigned short m)
{
    unsigned char i;

    for (i = 0; i < r->nattr; i++)
        if (r->attrs[i].mask & m)
            return &r->attrs[i];
    return 0;
}
