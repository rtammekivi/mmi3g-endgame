/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

int Grammar_RemoveFirst(struct GrammarList *list)
{
    struct Grammar *grammar = list->head;

    if (grammar != 0) {
        list->head = grammar->next;
        TextNode_FreeList(&grammar->texts);
        bitarray_free(grammar->flags);
        internStarRec_PAL_free(grammar);
    }
}
