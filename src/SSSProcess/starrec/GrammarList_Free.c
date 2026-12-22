/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

void GrammarList_Free(struct GrammarList **plist)
{
    struct GrammarList *list = *plist;
    struct Grammar *grammar;
    struct Grammar *next;
    int i;

    if (list != 0) {
        grammar = list->head;
        while (grammar != 0) {
            next = grammar->next;
            TextNode_FreeList(&grammar->texts);
            bitarray_free(grammar->flags);
            internStarRec_PAL_free(grammar);
            grammar = next;
        }
        list->head = 0;
        if (list->names != 0) {
            for (i = 0; i < list->nnames; i++) {
                internStarRec_PAL_free(list->names[i]);
                list->names[i] = 0;
            }
            internStarRec_PAL_free(list->names);
            list->names = 0;
        }
        internStarRec_PAL_free(list);
        list = 0;
        *plist = list;
    }
}
