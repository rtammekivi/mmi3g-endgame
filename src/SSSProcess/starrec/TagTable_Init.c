/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

extern int chart_once __asm__("d_0817fe68");

struct TagTable {
    int f0[20];
    int *first;
    int *last;
    int count;
    int f92[4];
    int error;
    int f112;
    void *tagPool;
};

void TagTable_Init(struct TagTable *table, int size) __asm__("FUN_08110f94");

extern char s_0817cf8c[];

void TagTable_Init(struct TagTable *table, int size)
{
    table->first = internStarRec_PAL_calloc(4, size + 1);
    table->last = internStarRec_PAL_calloc(4, size + 1);
    table->tagPool = mempool_newpool(sizeof(struct Tag), 20, 1, s_0817cf8c);
    if (table->first != 0 && table->last != 0 && table->tagPool != 0)
        table->count = 0;
    else
        CHART_FAIL(table, chart_once);
}
