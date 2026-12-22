/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

void Row_FreeAll(struct Row **list)
{
    struct Row *p = *list;
    struct Row *next;

    while (p != 0) {
        next = p->next;
        Row_Free(&p);
        p = next;
    }
    *list = 0;
}

