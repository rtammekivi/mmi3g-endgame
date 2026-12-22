/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

int *Tag_GetSymbols(struct Chart *chart, struct Tag *tag, int *symbols)
{
    int *next = symbols;
    int first;
    int last;
    const int *ids;

    if (tag->type == 3) {
        *symbols = tag->u.range;
        return symbols + 1;
    }
    if (tag->type == 0) {
        ids = chart->symbolIds;
        first = (tag->u.range & 0xff00) >> 8;
        last = tag->u.range & 255;
        ids += first;
        for (; first < last; first++)
            *next++ = *ids++;
        return next;
    }
    if (tag->type == 1) {
        unsigned char start = tag->u.range >> 8;

        last = tag->u.range & 255;
        for (first = start; first < last; first++)
            *next++ = first;
        return next;
    }
    return 0;
}
