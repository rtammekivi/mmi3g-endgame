/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

void Spellm_SortUnits(struct Spellm *spellm, unsigned int *units, int lo, int hi, int forward) __asm__("FUN_080cd3f4");

#define UNIT_GREATER(result, a, b) \
    do { \
        int back = forward == 0; \
        int ia = spellm->starts[((a) & 0xffffff) + back]; \
        int ib = spellm->starts[((b) & 0xffffff) + back]; \
        unsigned int *p = spellm->symbols + ia; \
        unsigned int *q = spellm->symbols + ib; \
        int m = (a) >> 24; \
        int n = (b) >> 24; \
        for (;;) { \
            if (m == 0) { \
                result = 0; \
                break; \
            } \
            if (n == 0) { \
                result = 1; \
                break; \
            } \
            { \
                unsigned int c = p[-back]; \
                unsigned int d = q[-back]; \
                if (c != d) { \
                    result = c > d; \
                    break; \
                } \
            } \
            if (forward) { \
                p++; \
                q++; \
            } else { \
                p--; \
                q--; \
            } \
            m--; \
            n--; \
        } \
    } while (0)

void Spellm_SortUnits(struct Spellm *spellm, unsigned int *units, int lo, int hi, int forward)
{
    unsigned int pivot, t;
    int i, j, greater, from, to;

    while (lo < hi) {
        i = lo;
        j = hi;
        pivot = units[(hi + lo) >> 1];
        do {
            for (;;) {
                UNIT_GREATER(greater, pivot, units[i]);
                if (!greater)
                    break;
                i++;
            }
            for (;;) {
                UNIT_GREATER(greater, units[j], pivot);
                if (!greater)
                    break;
                j--;
            }
            if (i <= j) {
                t = units[i];
                units[i] = units[j];
                units[j] = t;
                i++;
                j--;
            }
        } while (i <= j);
        if (j - lo > hi - i) {
            from = i;
            to = hi;
            hi = j;
        } else {
            from = lo;
            to = j;
            lo = i;
        }
        Spellm_SortUnits(spellm, units, from, to, forward);
    }
}
