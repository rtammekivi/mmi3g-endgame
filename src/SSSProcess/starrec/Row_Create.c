/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

struct Row *Row_Create(int cap, int grow, int width, struct Row *next)
{
    struct Row *row;

    row = internStarRec_PAL_calloc(1, sizeof(struct Row));
    if (row != 0) {
        row->data = internStarRec_PAL_calloc(cap * width, sizeof(int));
        row->cap = cap;
        row->grow = grow;
        row->width = width;
        row->next = next;
        if (row->data == 0)
            Row_Free(&row);
    }
    return row;
}

