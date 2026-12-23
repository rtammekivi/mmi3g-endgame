#include "sse.h"

typedef struct {
    char pad0[44];
    void *table;
} Reader;

typedef struct {
    char pad0[8];
    void *f8;
    char pad1[12];
    void *f24;
    char pad2[4];
    void *f32;
} View;

extern void table_free(SseMem *const m, void *p);
extern void pool_free(SseMem *m, void *p);

int release_reader(SseMem *const m, Reader **const p, View **const q)
{
    if (p != 0 && *p != 0) {
        Reader *const o = *p;

        table_free(m, &o->table);
        pool_free(m, o);
        *p = 0;
    }
    if (q != 0 && *q != 0) {
        View *const o = *q;

        pool_free(m, o->f8);
        pool_free(m, o->f24);
        pool_free(m, o->f32);
        pool_free(m, o);
        *q = 0;
    }
    return 0;
}
