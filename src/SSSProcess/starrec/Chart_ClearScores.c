/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

void Chart_ClearEntry(struct Chart *chart, struct ChartEntry *entry) __asm__("FUN_08113a18");
void Chart_ClearScores(struct Chart *chart) __asm__("FUN_08113a58");

static inline void Chart_ClearCell(struct Chart *chart, int from, int len)
{
    struct ChartBlock *block = chart->blocks[(chart->size - from) * (chart->size - from + 1) / 2 + len];
    struct ChartEntry *entry;
    int i;

    for (entry = block->entries, i = 0; block != 0; block = block->next, entry = block->entries, i = 0) {
        while (i < block->count) {
            i++;
            if (entry->key >= chart->info->f20[4] || entry->rule != 0) {
                entry->score = -4;
            } else if (entry->key > chart->info->lastSymbol) {
                Chart_ClearEntry(chart, entry);
            } else {
                Chart_ClearEntry(chart, (struct ChartEntry *)entry->f24);
                Chart_ClearEntry(chart, (struct ChartEntry *)entry->f28);
            }
            entry++;
        }
    }
}

void Chart_ClearScores(struct Chart *chart)
{
    int len;
    int from;

    for (len = chart->size; len > 0; len--)
        for (from = 0; from <= chart->size - len; from++)
            Chart_ClearCell(chart, from, len);
}
