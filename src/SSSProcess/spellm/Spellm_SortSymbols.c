/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

#define MATCH_ALL 1000000

void Spellm_SortSymbols(struct Spellm *spellm, int from, int to, int *items, int *tmp) __asm__("FUN_080cd6cc");

void Spellm_SortSymbols(struct Spellm *spellm, int from, int to, int *items, int *tmp)
{
    int pass;
    unsigned char *best;
    int open;
    int common = MATCH_ALL;
    int first;
    int last;
    int complete = 0;
    int start;
    int i;
    int j;
    int split;

    if (from >= to)
        return;
    for (pass = 0; pass < 2; pass++) {
        best = 0;
        open = 1;
        start = from;
        for (i = from; i <= to; i++) {
            int prev = i - (i != from);
            int num = items[i] >> 24;
            int numPrev = items[prev] >> 24;
            const unsigned int *text = spellm->symbols + spellm->starts[items[i] & 0xffffff];
            const unsigned int *textPrev = spellm->symbols + spellm->starts[items[prev] & 0xffffff];
            unsigned char *row = (unsigned char *)spellm->f836 + (items[i] & 0xffffff) * spellm->f820[0];
            const unsigned int *a;
            const unsigned int *b;
            int n;

            if (best == 0)
                best = row;
            j = 0;
            b = textPrev;
            a = text;
            for (;;) {
                unsigned int ca = j < num ? *a : 0;
                unsigned int cb = j < numPrev ? *b : 0;

                if (ca != cb) {
                    n = j;
                    break;
                }
                if (ca == 0) {
                    n = MATCH_ALL;
                    break;
                }
                a++;
                b++;
                j++;
            }
            if (n < common)
                common = n;
            if (n == common && n < MATCH_ALL) {
                if (open) {
                    last = i - 1;
                    open = 0;
                    first = start;
                }
                start = i;
            }
            if (!complete || num == common) {
                for (j = 0; j < spellm->f820[0]; j++) {
                    if (row[j] > best[j])
                        break;
                    if (row[j] < best[j] || j == spellm->f820[0] - 1) {
                        best = row;
                        complete = num == common;
                        open = 1;
                    }
                }
            }
        }
    }
    if (open) {
        last = to;
        first = start;
    }
    if (common == MATCH_ALL)
        return;
    for (i = from; i <= to; i++)
        tmp[i] = items[i];
    j = from;
    for (i = first; i <= last; i++)
        items[j++] = tmp[i];
    for (i = from; i < first; i++)
        items[j++] = tmp[i];
    for (i = last + 1; i <= to; i++)
        items[j++] = tmp[i];
    split = last + from - first;
    Spellm_SortSymbols(spellm, from, split, items, tmp);
    Spellm_SortSymbols(spellm, split + 1, to, items, tmp);
}
