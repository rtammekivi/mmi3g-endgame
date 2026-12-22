/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

struct ChartEntry *Chart_NextEntry(struct Chart *chart)
{
    struct ChartEntry *entry;

    while (chart->iterBlock != 0) {
        entry = &chart->iterBlock->entries[chart->iterPos];
        while (chart->iterPos < chart->iterBlock->count) {
            chart->iterPos++;
            if (entry->score >= 0 && entry->rule != 0 && (*entry->rule & 0xff0fffff) == chart->iterKey)
                return entry;
            entry++;
        }
        chart->iterPos = 0;
        chart->iterBlock = chart->iterBlock->next;
    }
    return 0;
}
