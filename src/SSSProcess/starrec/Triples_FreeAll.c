/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

void Triples_FreeAll(struct Triples **list)
{
    struct Triples *p = *list;
    struct Triples *next;

    while (p != 0) {
        next = p->next;
        Triples_Free(&p);
        p = next;
    }
    *list = 0;
}

