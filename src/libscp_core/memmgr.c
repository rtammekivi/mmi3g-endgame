#include "scp.h"
#include "gcf.h"

void *StarRec_PAL_memmove(void *dst, const void *src, unsigned int size);

typedef struct MemPool {
    int first;
    char *base;
    unsigned int room;
    struct MemPool *next;
    int size;
    int grow;
    int gc;
} MemPool;

void *MemMgr_Init(int size, int grow)
{
    MemPool *p;
    MemPool *ret = NULL;

    if (size <= 27 || grow < 0) {
    } else {
        p = internStarRec_PAL_calloc(size, 1);
        if (p != NULL) {
            p->base = (char *)p + 28;
            p->size = size;
            p->room = size - 28;
            p->grow = grow;
            p->first = 0;
            p->next = NULL;
            p->gc = 0;
            ret = p;
        }
    }
    return ret;
}

void MemMgr_Shutdown(void *mem)
{
    MemPool *p = mem;
    MemPool *n = NULL;
    MemPool *c;

    if (p != NULL) {
        c = p->next;
        p->next = n;
        while (c != NULL) {
            n = c->next;
            internStarRec_PAL_free(c);
            c = n;
        }
        internStarRec_PAL_free(p);
        p = NULL;
    }
}

void *MemMgr_Malloc(void *p, unsigned int size, void **ref)
{
    return NULL;
}

void *MemMgr_Calloc(void *mem, unsigned int size, void **ref)
{
    void *p;

    if (mem == NULL)
        return NULL;
    p = MemMgr_Malloc(mem, size, ref);
    if (p != NULL)
        StarRec_PAL_memset(p, 0, size);
    return p;
}

void MemMgr_Free__(void *p, void *ref)
{
}

int MemMgr_SetGC(void *mem, int dec)
{
    MemPool *p = mem;
    volatile MemPool *v = mem;
    int ret = -1;

    if (p != NULL) {
        if (dec != 0) {
            if (p->gc <= 0)
                return v->gc;
            p->gc = p->gc - 1;
        } else {
            p->gc = p->gc + 1;
        }
        ret = v->gc;
    }
    return ret;
}

int MemMgr_GetGC(void *mem)
{
    MemPool *p = mem;
    int ret = -1;

    if (p != NULL)
        ret = p->gc;
    return ret;
}

int MemMgr_GC(void *p)
{
    return 0;
}
