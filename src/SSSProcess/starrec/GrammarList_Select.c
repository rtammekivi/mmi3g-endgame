/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

int Grammar_Clear(struct Grammar *grammar) __asm__("FUN_08110540");
int GrammarList_Select(struct GrammarList *list, int which, int skip, int margin, int limit, int recheck)
    __asm__("FUN_08110578");

#define NO_SCORE 2500000

static inline int GetMargin(struct Grammar *h, struct Grammar *g, int i, int j)
{
    int diff = h->f44[1 + j] - h->f44[0] + g->f44[1 + i] - g->f44[0];
    int sum = h->f44[0] + h->f44[1 + j] + g->f44[0] + g->f44[1 + i];

    return diff * 400 / sum * 10;
}

int GrammarList_Select(struct GrammarList *list, int which, int skip, int margin, int limit, int recheck)
{
    struct Grammar *h;
    struct Grammar *g;
    int i;
    int n = list->count;
    int bestId;
    int j;
    int count;
    int first;
    unsigned int mask;
    int ret = 0;

    if (recheck != 0) {
        mask = 1 << (n - 1);
        first = 1;
        for (g = list->head; g != 0; g = g->next, first = 0) {
            int a;
            int b;

            if (skip != 0)
                continue;
            if (!first && bitarray_tst(g->flags, which + 5))
                break;
            if (!bitarray_tst(g->flags, 2)) {
                if (bitarray_tst(g->flags, which + 5))
                    break;
                if (bitarray_tst(g->flags, 1))
                    continue;
            }
            a = g->maxScore / 2;
            b = g->f44[0] / 2;
            if ((a - b) * 400 / (a + b) * 10 < margin) {
                if (first)
                    ret = 0xce84;
                bitarray_set(g->flags, 1);
                bitarray_set(g->flags, 2);
                for (h = list->head; h != 0; h = h->next)
                    h->id &= ~mask;
            }
            mask >>= 1;
        }
        return ret;
    }
    h = list->head;
    for (i = n - 1; i >= 0; i--) {
        if (h->maxTotal < h->f44[0] && h->maxTotal < h->maxScore)
            bitarray_set(h->flags, 1);
        h = h->next;
    }
    h = list->head;
    for (i = n - 1; i >= 0; i--) {
        if (!bitarray_tst(h->flags, 1) && h->f44[0] != NO_SCORE) {
            mask = 1 << (n - 1);
            g = list->head;
            for (j = n - 1; j >= 0; j--) {
                if (!bitarray_tst(g->flags, 1) && g->f44[0] != NO_SCORE) {
                    if (i == j || GetMargin(h, g, i, j) < limit)
                        h->id |= mask;
                }
                g = g->next;
                mask >>= 1;
            }
        }
        h = h->next;
    }
    i = 0;
    g = list->head;
    h = g;
    bestId = 0;
    Grammar_Clear(g);
    mask = 1 << (list->count - 1);
    while (g != 0) {
        if (!bitarray_tst(g->flags, 0) && !bitarray_tst(g->flags, 1)) {
            n = Grammar_Enable(g, h, h->id, mask);
            if (i < n) {
                i = n;
                bestId = h->id;
            }
        }
        g = g->next;
        h = h->next;
        mask >>= 1;
    }
    if (i > 0) {
        g = list->head;
        n = Grammar_Clear(g);
        count = Grammar_Enable(g, g, bestId, 1 << (list->count - 1));
        list->f28[0] = count--;
        n--;
        while (g != 0) {
            if (bitarray_tst(g->flags, 0)) {
                list->f28[1 + count] = n;
                count--;
            }
            g = g->next;
            n--;
        }
    } else {
        list->f28[0] = 0;
    }
    return 0;
}
