/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

struct Word {
    int f0[2];
    int symbol;
    int f12[4];
};

struct WordList {
    int count;
    int f4;
    struct Word *words;
};

void Chart_SetSymbols(struct Chart *chart, struct WordList *list) __asm__("FUN_0811436c");

void Chart_SetSymbols(struct Chart *chart, struct WordList *list)
{
    int first = chart->info->firstSymbol;
    int i;

    bitarray_clearall(chart->symbols);
    for (i = 0; i < list->count; i++)
        bitarray_set(chart->symbols, list->words[i].symbol - first);
}
