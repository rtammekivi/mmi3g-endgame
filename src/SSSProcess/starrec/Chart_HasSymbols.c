/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

struct SymbolList {
    int f0;
    int count;
    unsigned int symbols[1];
};

int Chart_HasSymbols(struct Chart *chart, struct SymbolList *list) __asm__("FUN_081142f4");

int Chart_HasSymbols(struct Chart *chart, struct SymbolList *list)
{
    char text[32];
    int first = chart->info->firstSymbol;
    int n = list->count;
    const unsigned int *symbol = list->symbols;
    int i = 0;
    int id;

    for (; i < n; symbol++, i++) {
        if (((*symbol >> 22) & 1) != 0)
            continue;
        id = *symbol & 0xff0fffff;
        if (id >= chart->info->firstSymbol && bitarray_tst(chart->symbols, id - first) == 0)
            return 0;
    }
    return 1;
}
