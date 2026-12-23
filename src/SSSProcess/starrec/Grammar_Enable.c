/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

int Grammar_Enable(struct Grammar *grammar, struct Grammar *base, int id, unsigned int mask)
{
    int n = 0;

    while (grammar != 0) {
        if (grammar->id == id && (mask & id) != 0) {
            bitarray_set(grammar->flags, 0);
            n++;
        }
        grammar = grammar->next;
        mask >>= 1;
    }
    return n;
}
