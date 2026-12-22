/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

int Chart_GetRest(struct Chart *chart, int from, int to, int score)
{
    int n = chart->u.score.size;

    return chart->u.score.total - (chart->u.score.left[(n - from) * (n - from - 1) / 2 + (n - to)] - score);
}
