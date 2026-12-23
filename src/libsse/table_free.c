#include "sse.h"

typedef struct {
    char pad0[80];
    void *entry[40];
} Table;

extern void pool_free(SseMem *m, void *p);

void table_free(SseMem *const m, Table **const p)
{
    if (p != 0 && *p != 0) {
        Table *const o = *p;
        int i;

        for (i = 0; i < 40; i++)
            if (o->entry[i] != 0)
                pool_free(m, o->entry[i]);
        pool_free(m, o);
        *p = 0;
    }
}
