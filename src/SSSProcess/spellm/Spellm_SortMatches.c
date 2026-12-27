/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

#define IS_BETTER(a, b) \
    (matches[b].score < matches[a].score \
     || (matches[a].score == matches[b].score && matches[a].score >= 0 \
         && (matches[a].f4 > matches[b].f4 \
             || (matches[a].f4 == matches[b].f4 \
                 && Spellm_IsLess(spellm, a, b, matches[a].f8 > matches[b].f8) != 0))))

void Spellm_SortMatches(struct Spellm *spellm)
{
    int second;
    int j;
    int *heap = spellm->f768;
    int first;
    int last = spellm->f44 + 1;
    int pos;
    int step;
    int i;
    struct SpellmMatch *matches;
    int a;
    int child;
    int other;
    int b;

    if (spellm->f752 != 0)
        return;
    spellm->f752 = 1;
    for (j = 0; j < spellm->f748; j++)
        spellm->f768[j] = spellm->f756[j];
    for (i = spellm->f44 - 1; i >= 0; i--) {
        heap[0] = last;
        pos = 0;
        step = 1;
        matches = spellm->f772;
        while (pos + step < spellm->f748) {
            child = pos + step;
            other = step + child;
            if (spellm != 0)
                first = heap[child];
            else
                first = heap[child];
            if (spellm != 0)
                second = heap[other];
            else
                second = heap[other];
            if (!IS_BETTER(first, second))
                child = other;
            a = heap[child];
            b = heap[pos];
            if (!IS_BETTER(a, b))
                break;
            heap[pos] = a;
            heap[child] = b;
            pos = child;
            step *= 2;
        }
        if (i > 0)
            spellm->f764[i] = heap[0];
        else
            spellm->f764[i] = heap[0];
    }
}
