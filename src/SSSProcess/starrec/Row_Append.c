/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

int Row_Append(struct Row *row, const int *item)
{
    int err = 0;
    int cap;
    int *data;

    if (row->count >= row->cap) {
        if (row->grow == 0) {
            err = 0xa982;
        } else {
            cap = row->cap + row->grow;
            data = internStarRec_PAL_realloc(row->data, cap * row->width * sizeof(int));
            if (data == 0) {
                err = 16;
            } else {
                row->cap = cap;
                row->data = data;
            }
        }
    }
    if (err == 0) {
        StarRec_PAL_memcpy(row->data + row->count * row->width, item, row->width * sizeof(int));
        row->count++;
    }
    return err;
}

