/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

struct SpellmNode {
    int from;
    int unit;
    int cost;
    int f12;
    int f16;
    int next;
};

struct SpellmScores {
    unsigned short *rows;
    int f4;
    unsigned short *best;
};

int Spellm_ScoreRow(struct Spellm *spellm, struct SpellmScores *scores, int row, int symbol)
    __asm__("FUN_080d2e8c");

#define MIN(a, b) ((a) < (b) ? (a) : (b))

int Spellm_ScoreRow(struct Spellm *spellm, struct SpellmScores *scores, int row, int symbol)
{
    unsigned short *cur;
    unsigned short *prev;
    int num = spellm->rules.num;
    int numSymbols = *(int *)&spellm->r73[3];
    unsigned char *table = spellm->f96;
    int stride = spellm->f100[0];
    int last = numSymbols - 1;
    struct SpellmRules *rules = &spellm->rules;
    int final = rules->f4;
    struct SpellmNode *nodes = (struct SpellmNode *)rules->list;
    unsigned char *costs;
    unsigned short c;
    unsigned short skip;
    unsigned short stay;
    unsigned short best;
    int unit;
    int i;
    int j;

    cur = scores->rows + row * (num + 1);
    if (symbol < 0 || symbol >= last) {
        costs = table + stride * numSymbols;
        for (i = num; i >= 0; i--) {
            unit = i != 0 ? nodes[i - 1].unit : 1;
            if (unit == final) {
                cur[i] = 0;
            } else {
                best = 15001;
                for (j = i + 1; j <= num; j++) {
                    if (nodes[j - 1].from == unit) {
                        best = MIN(best, (unsigned short)(cur[j] + costs[nodes[j - 1].cost + 1]));
                    }
                }
                cur[i] = best;
            }
        }
        scores->best[row] = 0;
    } else {
        scores->best[row] = 15001;
        prev = scores->rows + (row - 1) * (num + 1);
        costs = table + stride * symbol;
        for (i = num; i >= 0; i--) {
            int index = i != 0 ? nodes[i - 1].cost : last * 3 + 3;
            c = prev[i] + costs[index + 2];
            skip = 15001;
            stay = 15001;
            int j;
            for (j = i != 0 ? nodes[i - 1].f16 : spellm->f196; j >= 0; j = nodes[j].next) {
                int t = prev[j + 1] + costs[nodes[j].cost];
                if (t > skip)
                    t = skip;
                skip = t;
                int u = cur[j + 1] + costs[nodes[j].cost + 1];
                if (u > stay)
                    u = stay;
                stay = u;
            }
            cur[i] = MIN(MIN(skip, stay), c);
            if (cur[i] < scores->best[row])
                scores->best[row] = cur[i];
        }
    }
    return 0;
}
