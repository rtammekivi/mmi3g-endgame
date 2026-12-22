/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

extern int chart_once __asm__("d_0817fe7c");

void Chart_InitSymbols(struct Chart *chart)
{
    chart->symbols = bitarray_new(chart->info->nsymbols);
    if (chart->symbols == 0)
        CHART_FAIL(chart, chart_once);
}
