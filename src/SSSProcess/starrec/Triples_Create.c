/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

struct Triples *Triples_Create(int cap, int id, struct Triples *next)
{
    struct Triples *triples;

    triples = internStarRec_PAL_calloc(1, sizeof(struct Triples));
    if (triples != 0) {
        triples->a = internStarRec_PAL_calloc(cap, sizeof(int));
        triples->b = internStarRec_PAL_calloc(cap, sizeof(int));
        triples->c = internStarRec_PAL_calloc(cap, sizeof(int));
        triples->cap = cap;
        triples->id = id;
        triples->next = next;
        if (triples->a == 0 || triples->b == 0 || triples->c == 0)
            Triples_Free(&triples);
    }
    return triples;
}

