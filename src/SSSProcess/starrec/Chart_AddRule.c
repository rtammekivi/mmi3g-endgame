/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

struct RuleSymbols {
    int id;
    unsigned int count;
    unsigned int symbols[1];
};

struct RuleEntry {
    unsigned int *symbol;
    struct RuleSymbols *rule;
    int key;
    int f12[2];
    int weight;
    struct RuleEntry *left;
    struct RuleEntry *right;
    int score;
};

extern int chartRetry __asm__("d_0817fe64");

void Chart_Insert(struct Chart *chart, int rest, struct RuleEntry *entry, int from, int to) __asm__("FUN_081131f8");
void Chart_AddRule(struct Chart *chart, int from, int to, struct RuleSymbols *rule, unsigned int *symbol,
                   struct RuleEntry *left, struct RuleEntry *right, int score) __asm__("FUN_0810f2d4");

void Chart_AddRule(struct Chart *chart, int from, int to, struct RuleSymbols *rule, unsigned int *symbol,
                   struct RuleEntry *left, struct RuleEntry *right, int score)
{
    char text[32];
    struct RuleEntry *entry;
    int leftWeight;
    int rest;

    if (symbol != 0) {
        while ((unsigned int)(symbol - &rule->count) <= rule->count && ((*symbol >> 22) & 1) != 0)
            symbol++;
        if (symbol != 0) {
            if ((unsigned int)(symbol - &rule->count) > rule->count)
                symbol = 0;
        }
    }
    if (Chart_Find(chart, from, to, (int)rule, (int *)symbol, (int)left, (int)right) != 0)
        return;
    do {
        entry = (struct RuleEntry *)Chart_AddEntry(chart, from, to);
        if (chart->error != 0)
            return;
    } while (chartRetry);
    entry->symbol = symbol;
    entry->score = score;
    entry->rule = rule;
    entry->left = left;
    entry->right = right;
    entry->key = rule->id;
    leftWeight = entry->left != 0 ? entry->left->weight : 1000;
    entry->weight = ((entry->right != 0 ? leftWeight * entry->right->weight : leftWeight * 1000) + 500) / 1000;
    rest = 0;
    if (entry->left != 0)
        rest = entry->left->score;
    if (entry->right != 0)
        rest += entry->right->score;
    Chart_Insert(chart, Chart_GetRest(chart, from, to, rest), entry, from, to);
}
