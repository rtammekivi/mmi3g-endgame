/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

extern char s_0817cf74[], s_0817cf7c[];

struct Chart *Chart_Create(int count) __asm__("FUN_0810f8b8");

struct Chart *Chart_Create(int count)
{
    struct Chart *chart = internStarRec_PAL_calloc(sizeof(struct Chart), 1);

    if (chart == 0)
        return 0;
    Agenda_Init(chart);
    if (chart->error != 0) {
        Search_Free(chart);
        return 0;
    }
    chart->scorePool = mempool_newpool(20, 5, 1, s_0817cf74);
    chart->valuePool = mempool_newpool(40, 20, 1, s_0817cf7c);
    chart->results = internStarRec_PAL_calloc(count, 4);
    if (chart->scorePool != 0 && chart->valuePool != 0 && chart->results != 0)
        chart->nresults = count;
    else {
        Search_Free(chart);
        chart = 0;
    }
    return chart;
}
