#include <stddef.h>

void *internStarRec_PAL_malloc(unsigned int size);

typedef struct MPChunk {
    struct MPChunk *next;
} MPChunk;

typedef struct MemPool {
    MPChunk *chunks;
    unsigned int size;
    int count;
    void *free;
    char *name;
} MemPool;

static void mp_link(MemPool *p, MPChunk *c)
{
    char *first = (char *)c + 4;
    char *cell = first;
    int n = p->count;
    int i;

    if (n != 1) {
        i = n - 1;
        do {
            *(char **)cell = cell + p->size;
            cell += p->size;
        } while (--i != 0);
    }
    *(void **)cell = p->free;
    p->free = first;
}

int mp_grow(MemPool *p)
{
    MPChunk *c;

    c = internStarRec_PAL_malloc(p->size * p->count + 4);
    if (c == NULL)
        return 0;
    c->next = p->chunks;
    p->chunks = c;
    mp_link(p, c);
    return 1;
}

void mempool_clear(MemPool *p)
{
    MPChunk *c;

    p->free = NULL;
    for (c = p->chunks; c != NULL; c = c->next)
        mp_link(p, c);
}
