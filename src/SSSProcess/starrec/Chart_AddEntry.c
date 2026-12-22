/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

extern int chart_once __asm__("d_0817fe74");

static inline struct ChartBlock *Chart_NewBlock(struct Chart *chart)
{
    struct ChartBlock *block = mempool_calloc(chart->blockPool);

    if (block == 0)
        CHART_FAIL(chart, chart_once);
    return block;
}

struct ChartEntry *Chart_AddEntry(struct Chart *chart, int from, int to)
{
    struct ChartBlock **link = &chart->blocks[(chart->size - from) * (chart->size - from + 1) / 2 + to - from];
    struct ChartBlock *block;

    while (*link != 0) {
        block = *link;
        if (block->count != 8)
            return &block->entries[block->count++];
        link = &block->next;
    }
    do {
        block = *link = Chart_NewBlock(chart);
        if (chart->error != 0)
            return 0;
    } while (chart_once);
    block->count++;
    return &block->entries[0];
}
