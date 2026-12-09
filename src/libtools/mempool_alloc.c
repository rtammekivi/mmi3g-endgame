#include <stddef.h>

void *internStarRec_PAL_malloc(unsigned int size);
void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void internStarRec_PAL_free(void *ptr);
void *StarRec_PAL_memset(void *ptr, int value, unsigned int size);
unsigned int StarRec_PAL_strlen(const char *s);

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

typedef struct SPChunk {
    struct SPChunk *next;
    int size;
    char *buf;
} SPChunk;

typedef struct StringPool {
    SPChunk *chunks;
    int size;
    int left;
    char *cur;
} StringPool;

int mp_grow(MemPool *p);

void mempool_freepool(MemPool *p)
{
    MPChunk *c;
    MPChunk *next;

    for (c = p->chunks; c != NULL; c = next) {
        next = c->next;
        internStarRec_PAL_free(c);
    }
    internStarRec_PAL_free(p->name);
    internStarRec_PAL_free(p);
}

void *mempool_malloc(MemPool *p)
{
    void *cell;

    if (p->free == NULL && !mp_grow(p))
        return NULL;
    cell = p->free;
    p->free = *(void **)cell;
    return cell;
}

void *mempool_calloc(MemPool *p)
{
    void *cell = mempool_malloc(p);

    if (cell != NULL)
        StarRec_PAL_memset(cell, 0, p->size);
    return cell;
}

void mempool_free(MemPool *p, void *cell)
{
    *(void **)cell = p->free;
    p->free = cell;
}

static SPChunk *sp_chunk_new(int size)
{
    SPChunk *c;

    c = internStarRec_PAL_calloc(12, 1);
    if (c != NULL) {
        if (size > 0)
            c->size = size;
        else
            c->size = 0x400;
        c->buf = internStarRec_PAL_malloc(c->size);
        if (c->buf == NULL)
            internStarRec_PAL_free(c);
    }
    return c;
}

void stringpool_free(StringPool *sp)
{
    SPChunk *c;
    SPChunk *next;

    if (sp != NULL) {
        for (c = sp->chunks; c != NULL; c = next) {
            next = c->next;
            internStarRec_PAL_free(c->buf);
            internStarRec_PAL_free(c);
        }
        internStarRec_PAL_free(sp);
    }
}

StringPool *stringpool_newEx(int chunk, int size)
{
    StringPool *sp;
    SPChunk *c;

    sp = internStarRec_PAL_calloc(16, 1);
    if (sp != NULL) {
        if (size > 0)
            sp->size = size;
        else
            sp->size = 0x400;
        if (chunk > 0) {
            c = sp_chunk_new(chunk);
            if (c == NULL) {
                internStarRec_PAL_free(sp);
                return NULL;
            }
            c->next = sp->chunks;
            sp->left = c->size;
            sp->chunks = c;
            sp->cur = c->buf;
        }
    }
    return sp;
}

StringPool *stringpool_new(void)
{
    return stringpool_newEx(0, 0);
}

char *stringpool_add_count(StringPool *sp, const char *str, int n)
{
    char *dst;
    char *end;
    int size;
    SPChunk *c;

    if (sp->left < n + 1) {
        size = sp->size;
        if (n >= size)
            size = n + 1;
        c = sp_chunk_new(size);
        if (c == NULL)
            return NULL;
        c->next = sp->chunks;
        sp->left = c->size;
        sp->chunks = c;
        sp->cur = c->buf;
    }
    dst = sp->cur;
    StarRec_PAL_strcpy(dst, str);
    end = sp->cur + n;
    *end = 0;
    sp->cur = end + 1;
    sp->left = sp->left - n - 1;
    return dst;
}

char *stringpool_add(StringPool *sp, const char *str)
{
    return stringpool_add_count(sp, str, StarRec_PAL_strlen(str));
}

char *stringpool_add_no_copy(StringPool *sp, int n)
{
    char *dst;
    char *end;
    int size;
    SPChunk *c;

    if (sp->left < n + 1) {
        size = sp->size;
        if (n >= size)
            size = n + 1;
        c = sp_chunk_new(size);
        if (c == NULL)
            return NULL;
        c->next = sp->chunks;
        sp->left = c->size;
        sp->chunks = c;
        sp->cur = c->buf;
    }
    dst = sp->cur;
    end = dst + n;
    *end = 0;
    sp->cur = end + 1;
    sp->left = sp->left - n - 1;
    *dst = 0;
    return dst;
}
