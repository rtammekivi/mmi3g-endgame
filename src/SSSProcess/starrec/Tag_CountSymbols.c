/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

int Tag_CountSymbols(struct Tag *tag)
{
    int n;

    if (tag->type == 3)
        n = 1;
    else if (tag->type > 1)
        n = 0;
    else
        n = (tag->u.range & 255) - ((tag->u.range & 0xff00) >> 8);
    return n;
}
