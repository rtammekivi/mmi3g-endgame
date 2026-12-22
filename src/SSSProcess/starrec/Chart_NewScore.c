/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

extern int chart_once __asm__("d_0817fe78");

struct ScoreEntry *Chart_NewScore(struct Chart *chart, int from, int to) __asm__("FUN_08113de8");

struct ScoreEntry *Chart_NewScore(struct Chart *chart, int from, int to)
{
    struct ScoreEntry *entry = mempool_calloc(chart->scorePool);
    const int *weight;
    int score;
    int i;

    if (entry == 0) {
        CHART_FAIL(chart, chart_once);
        return 0;
    }
    entry->from = from;
    entry->to = to;
    weight = &((int *)chart->f84)[from];
    score = *weight++;
    for (i = from + 1; i < to; i++)
        score = (score * *weight++ + 500) / 1000;
    entry->score = score;
    return entry;
}
