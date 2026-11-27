/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DPoolLink {
    struct DPoolLink *next;
    struct DPoolLink *prev;
};

struct DPoolElem {
    struct DPoolElem *next;
};

struct DPool {
    struct DPoolElem *free;
    unsigned int used;
    unsigned int size;
    struct DPoolLink blocks;
    unsigned int total;
    unsigned int initial;
    unsigned int max;
    unsigned int grow;
};

void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

int DPool_Grow(struct DPool *pool) __asm__("FUN_0815d1ac");
int DPool_Init(struct DPool *pool, unsigned int initial, unsigned int max, unsigned int grow, unsigned int size) __asm__("FUN_0815d24c");
void DPool_Destroy(struct DPool *pool) __asm__("FUN_0815d29c");
void *DPoolGet(struct DPool *pool) __asm__("FUN_0815d2dc");

int DPool_Grow(struct DPool *pool)
{
    int ret = 0;
    unsigned int n;
    unsigned int bytes;
    unsigned int i;
    struct DPoolLink *blk;
    struct DPoolLink *pos;
    struct DPoolElem *e;

    if (pool->total > pool->max)
        ret = 5;
    else {
        if (pool->total == 0)
            n = pool->initial;
        else {
            n = pool->total >> 1;
            if (n < pool->grow)
                n = pool->grow;
        }
        bytes = n * (pool->size + 4) + 8;
        blk = internStarRec_PAL_malloc(bytes);
        if (blk == 0)
            ret = 5;
        else {
            StarRec_PAL_memset(blk, 0, bytes);
            pos = pool->blocks.prev;
            blk->prev = pos;
            blk->next = pos->next;
            pos->next->prev = blk;
            pos->next = blk;
            e = (struct DPoolElem *)(blk + 1);
            bytes = pool->size + 4;
            for (i = 0; i < n; i++) {
                e->next = pool->free;
                pool->free = e;
                e = (struct DPoolElem *)((char *)e + bytes);
            }
            pool->total += n;
        }
    }
    return ret;
}

int DPool_Init(struct DPool *pool, unsigned int initial, unsigned int max, unsigned int grow, unsigned int size)
{
    StarRec_PAL_memset(pool, 0, sizeof(*pool));
    pool->blocks.prev = &pool->blocks;
    pool->blocks.next = &pool->blocks;
    pool->initial = initial;
    pool->max = max;
    pool->grow = grow;
    pool->size = size;
    return DPool_Grow(pool);
}

void DPool_Destroy(struct DPool *pool)
{
    struct DPoolLink *b;

    while (pool->blocks.next != &pool->blocks) {
        b = pool->blocks.next;
        b->prev->next = b->next;
        b->next->prev = b->prev;
        b->next = b;
        b->prev = b;
        internStarRec_PAL_free(b);
    }
    pool->total = 0;
    pool->free = 0;
}

void *DPoolGet(struct DPool *pool)
{
    struct DPoolElem *e;

    if (pool->free == 0 && DPool_Grow(pool) != 0)
        return 0;
    e = pool->free;
    pool->free = e->next;
    pool->used++;
    *(unsigned int *)e = (unsigned int)pool;
    return e + 1;
}
