/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

struct SearchInput {
    int nrules;
    int f4[9];
    int nsymbols;
};

extern int d_0817fe64;

void Chart_Start(struct Chart *chart, struct SearchInput *input, int a, int b, int c, int d) __asm__("FUN_0810f468");

void Chart_Start(struct Chart *chart, struct SearchInput *input, int a, int b, int c, int d)
{
    if (chart->info != 0) {
        do {
            if (chart->error == 0)
                chart->error = 3;
        } while (d_0817fe64);
        return;
    }
    chart->info = (struct GrammarInfo *)input;
    chart->used = bitarray_new(input->nsymbols);
    if (chart->used == 0) {
        CHART_FAIL(chart, d_0817fe64);
        return;
    }
    chart->active = bitarray_new(input->nrules);
    if (chart->active == 0) {
        CHART_FAIL(chart, d_0817fe64);
        return;
    }
    chart->f136[0] = a;
    chart->f136[1] = b;
    chart->f136[2] = c;
    chart->f136[3] = d;
    do {
        Chart_InitSymbols(chart);
        if (chart->error != 0)
            return;
    } while (d_0817fe64);
}
