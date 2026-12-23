/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

struct ScoreRange {
    int from;
    int to;
    int f8[4];
    int score;
};

struct ScoreRanges {
    int count;
    int size;
    struct ScoreRange *ranges;
};

struct ScoreTable {
    int f0[4];
    int *left;
    int total;
    int size;
    int f28[20];
    int error;
};

#define LEFT(chart, from, to) \
    ((chart)->left[((chart)->size - (from)) * ((chart)->size - (from) - 1) / 2 + ((chart)->size - (to))])

extern int chart_once __asm__("d_0817fe70");

void Chart_InitScores(struct ScoreTable *chart, const struct ScoreRanges *ranges) __asm__("FUN_081134c0");

void Chart_InitScores(struct ScoreTable *chart, const struct ScoreRanges *ranges)
{
    int n;
    int i;
    int j;
    int k;
    int length;
    int best;

    chart->size = ranges->size;
    n = chart->size * (chart->size + 1) / 2;
    chart->left = internStarRec_PAL_calloc(4, n);
    if (chart->left == 0) {
        CHART_FAIL(chart, chart_once);
        return;
    }
    for (j = 0; j < n; j++)
        chart->left[j] = 0x7fffffff;
    for (j = 0; j < ranges->count; j++) {
        int *left = &LEFT(chart, ranges->ranges[j].from, ranges->ranges[j].to);

        if (*left > ranges->ranges[j].score)
            *left = ranges->ranges[j].score;
    }
    for (length = 2; length <= chart->size; length++) {
        for (i = 0; (j = i + length) <= chart->size; i++) {
            best = LEFT(chart, i, j);
            for (k = i + 1; k < j; k++)
                if (LEFT(chart, i, k) + LEFT(chart, k, j) < best)
                    best = LEFT(chart, i, k) + LEFT(chart, k, j);
            LEFT(chart, i, j) = best;
        }
    }
    chart->total = LEFT(chart, 0, chart->size);
}
