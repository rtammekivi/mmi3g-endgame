/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

int Grammar_Add(struct GrammarList *list, int source)
{
    struct Grammar *grammar;
    int used = 0;

    if (list->count > 31)
        return 0xce86;
    list->source = source;
    grammar = internStarRec_PAL_calloc(sizeof(*grammar), 1);
    if (grammar == 0)
        return 0xce10;
    grammar->flags = bitarray_new(list->nflags + 5);
    if (grammar->flags == 0) {
        internStarRec_PAL_free(grammar);
        return 0xce10;
    }
    grammar->f16 = used;
    grammar->f20 = used;
    grammar->maxScore = 2500000;
    grammar->maxTotal = 2500000;
    grammar->f36 = -1;
    grammar->next = list->head;
    list->head = grammar;
    return 0;
}
