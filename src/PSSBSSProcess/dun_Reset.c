/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "dun.h"

void dun_Reset(struct dun *self)
{
    void **p = self->slots;
    int i;

    self->codec = 0;
    self->ch.conn = 0;
    for (i = 6; i != -1; i--)
        *p++ = 0;
}
