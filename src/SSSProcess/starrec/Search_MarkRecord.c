/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

void Search_MarkRecord(struct Search *search, int index)
{
    int *p = search->records->records;
    int i;
    int n;

    for (i = 0; i < index; i++)
        p += *p + 1;
    n = *p++;
    while (n-- != 0)
        bitarray_set(search->bits, *p++);
    bitarray_set(search->used, index);
}

