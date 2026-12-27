#include "gf.h"

int hgfTargetAge(HGFTarget *t)
{
    int order[3];
    int used[3];
    int i, j;

    if (t->counter == -1) {
        for (i = 0; i < 3; i++)
            used[i] = 0;
        for (i = 0; i < 3; i++) {
            unsigned best = -1;
            int bi = -1;

            for (j = 0; j < 3; j++) {
                unsigned a = t->slots[j].age;

                if (!used[j] && a < best) {
                    best = a;
                    bi = j;
                }
            }
            used[bi] = 1;
            order[i] = bi;
        }
        for (i = 0; i < 3; i++)
            t->slots[order[i]].age = i;
        t->counter = 3;
    }
    return t->counter++;
}
