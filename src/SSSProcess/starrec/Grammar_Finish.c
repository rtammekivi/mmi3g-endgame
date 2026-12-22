/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

int Grammar_Finish(struct GrammarList *list)
{
    struct Grammar *grammar = list->head;

    list->count++;
    if (grammar->f16 != 0) {
        bitarray_set(grammar->flags, 1);
        bitarray_set(grammar->flags, 3);
        return 0xce81;
    }
    if (grammar->f20 != 0) {
        bitarray_set(grammar->flags, 1);
        bitarray_set(grammar->flags, 4);
        return 0xce82;
    }
    bitarray_set(grammar->flags, 0);
    return 0;
}
