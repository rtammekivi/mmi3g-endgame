/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

void Block_FreeAll(struct Block **list)
{
    struct Block *p = *list;
    struct Block *next;

    while (p != 0) {
        next = p->next;
        Block_Free(&p);
        p = next;
    }
    *list = 0;
}

