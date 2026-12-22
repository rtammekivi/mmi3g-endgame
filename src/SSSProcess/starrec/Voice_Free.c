/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

int Voice_Free(struct Voice **voice)
{
    struct Voice *p = *voice;

    if (p == 0)
        return 0;
    LIST_FREE(p->f0);
    LIST_FREE(p->f4);
    LIST_FREE(p->f8);
    LIST_FREE(*voice);
    return 0;
}

