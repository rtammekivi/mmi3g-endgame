/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

void Chart_StartBest(struct Chart *chart, int from, int to, int key)
{
    chart->bestBlock = chart->blocks[(chart->size - from) * (chart->size - from + 1) / 2 + to - from];
    chart->bestPos = 0;
    chart->bestKey = key & 0xff0fffff;
}
