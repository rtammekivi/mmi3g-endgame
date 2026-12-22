/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

int Triples_Append(struct Triples *triples, int a, int b, int c)
{
    int i = triples->count;

    if (i >= triples->cap)
        return 0xa982;
    triples->a[i] = a;
    triples->b[i] = b;
    triples->c[i] = c;
    triples->count++;
    return 0;
}

