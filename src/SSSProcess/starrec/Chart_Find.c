/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

struct ChartEntry *Chart_Find(struct Chart *chart, int from, int to, int f4, int *rule, int f24, int f28)
{
    struct ChartBlock *block = chart->blocks[(chart->size - from) * (chart->size - from + 1) / 2 + to - from];
    struct ChartEntry *entry = block->entries;
    int i = 0;

    while (block != 0) {
        while (i < block->count) {
            i++;
            if (entry->f4 == f4 && entry->f24 == f24 && entry->f28 == f28 && entry->rule == rule)
                return entry;
            entry++;
        }
        block = block->next;
        i = 0;
        entry = block->entries;
    }
    return 0;
}
