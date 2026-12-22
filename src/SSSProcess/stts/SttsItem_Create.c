/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int SttsItem_Create(struct SttsItem **item, void *owner, int id)
{
    int ret = 0;
    struct SttsItem *p;

    if (item == 0 || owner == 0) {
        ret = 1;
    } else {
        p = internStarRec_PAL_calloc(1, sizeof(struct SttsItem));
        if (p == 0 || dynstring_init(&p->name) != 0 || dynstring_init(&p->value) != 0) {
            ret = 1;
        } else {
            p->owner = owner;
            p->id = id;
            *item = p;
        }
        if (ret != 0)
            SttsItem_Free(item);
    }
    return ret;
}

