/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

struct SymbolList {
    int id;
    int count;
    unsigned int symbols[1];
};

struct RuleInfo {
    int f0[8];
    int nrules;
    int f36[5];
    struct SymbolList *rules;
};

extern int d_0817fe64;

int Chart_HasSymbols(struct Chart *chart, struct SymbolList *list) __asm__("FUN_081142f4");
void Chart_AddRule(struct Chart *chart, int a, int b, struct SymbolList *rule, unsigned int *symbol, int from,
                   struct ChartEntry *left, int score) __asm__("FUN_0810f2d4");
void Chart_PredictRules(struct Chart *chart, int a, int b, struct ChartEntry *left) __asm__("FUN_0810f638");

void Chart_PredictRules(struct Chart *chart, int a, int b, struct ChartEntry *left)
{
    char text[32];
    int found = 0;
    struct SymbolList *rule = ((struct RuleInfo *)chart->info)->rules;
    int i;

    if (left->rule != 0) {
        do {
            if (chart->error == 0)
                chart->error = 2;
        } while (d_0817fe64);
        return;
    }
    for (i = 0; i < ((struct RuleInfo *)chart->info)->nrules; i++) {
        if (bitarray_tst(chart->used, rule->id) != 0) {
            if ((rule->symbols[0] & 0xff0fffff) == (unsigned int)left->key) {
                if (Chart_HasSymbols(chart, rule) != 0) {
                    if ((rule->symbols[0] & 0xf00000) == 0x100000) {
                        do {
                            Chart_AddRule(chart, a, b, rule, &rule->symbols[0], 0, left, -3);
                            if (chart->error != 0)
                                return;
                        } while (d_0817fe64);
                    }
                    do {
                        Chart_AddRule(chart, a, b, rule, &rule->symbols[1], 0, left, -3);
                        if (chart->error != 0)
                            return;
                    } while (d_0817fe64);
                }
                found = 1;
            } else if (found) {
                return;
            }
        }
        rule = (struct SymbolList *)&rule->symbols[rule->count];
    }
}
