/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmResBits_Get(struct GdmResBits *bits, unsigned int bit)
{
    unsigned int *data;

    if (bits == 0 || bit > bits->size)
        return 0;
    data = (unsigned int *)(bits + 1);
    return (data[bit >> 5] >> (bit & 31)) & 1;
}
