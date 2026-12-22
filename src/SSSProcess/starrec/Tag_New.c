/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

extern int chart_once __asm__("d_0817fe68");

struct Tag *Tag_New(struct Chart *chart, int type, int f4, int f8)
{
    struct Tag *tag = mempool_calloc(chart->tagPool);

    if (tag == 0)
        CHART_FAIL(chart, chart_once);
    else {
        tag->type = type;
        tag->f4 = f4;
        tag->f8 = f8;
        tag->f20 = -1;
    }
    return tag;
}
