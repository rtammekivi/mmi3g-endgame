/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

struct ChartEntry *Chart_NextBest(struct Chart *chart)
{
    struct ChartEntry *entry;

    while (chart->bestBlock != 0) {
        entry = &chart->bestBlock->entries[chart->bestPos];
        while (chart->bestPos < chart->bestBlock->count) {
            chart->bestPos++;
            if (entry->score >= 0) {
                if (entry->rule == 0 && entry->key == chart->bestKey)
                    return entry;
                if (entry->rule == 0 && entry->key == 0 && entry->f4 == 0)
                    return entry;
            }
            entry++;
        }
        chart->bestPos = 0;
        chart->bestBlock = chart->bestBlock->next;
    }
    return 0;
}
