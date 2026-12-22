/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

void Triples_Free(struct Triples **triples)
{
    struct Triples *p = *triples;

    if (p != 0) {
        internStarRec_PAL_free(p->a);
        internStarRec_PAL_free(p->b);
        internStarRec_PAL_free(p->c);
        internStarRec_PAL_free(p);
        *triples = 0;
    }
}

