/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

struct Block *Block_Free(struct Block **block)
{
    struct Block *next = 0;
    struct Block *p = *block;

    if (p != 0) {
        next = p->next;
        internStarRec_PAL_free(p->sizes);
        internStarRec_PAL_free(p->keys);
        internStarRec_PAL_free(p->values);
        internStarRec_PAL_free(p);
        *block = 0;
    }
    return next;
}

