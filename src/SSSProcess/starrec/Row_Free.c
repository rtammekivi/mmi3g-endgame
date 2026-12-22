/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

struct Row *Row_Free(struct Row **row)
{
    struct Row *next = 0;
    struct Row *p = *row;

    if (p != 0) {
        next = p->next;
        internStarRec_PAL_free(p->data);
        internStarRec_PAL_free(p);
        *row = 0;
    }
    return next;
}

