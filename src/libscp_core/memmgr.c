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
            p->room = size - 28;
            p->size = size;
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

typedef struct MemBlock {
    unsigned int next;
    unsigned int size;
    void **ref;
} MemBlock;

static inline char *sMemMgr_Find(MemPool *p, unsigned int need, unsigned int *gap, unsigned int *off)
{
    char *cand = NULL;
    char *ret = NULL;
    int go = 1;
    unsigned int best = 0x7fffffff;
    unsigned int cur, end, g, n;
    MemBlock *b;

    if (p == NULL)
        return (char *)p;
    if (p->first == 0) {
        if (p->room >= need) {
            *gap = p->room;
            ret = p->base;
        }
    } else {
        *gap = (unsigned int)-1;
        cur = p->first;
        end = p->room + *off;
        b = (MemBlock *)((char *)p + cur);
        g = cur - *off;
        if (g >= need) {
            *gap = g;
            cand = p->base;
            if (g == need)
                go = 0;
            else
                best = g - need;
        }
        while (go == 1) {
            n = b->next;
            if (n == 0) {
                g = end;
                go = 0;
            } else {
                g = n;
            }
            g = g - (cur + b->size) - 12;
            if (g == need || (g > need && best > g - need)) {
                cur = cur + b->size + 12;
                *off = cur;
                *gap = g;
                cand = (char *)b + b->size + 12;
                if (g == need)
                    go = 0;
                else
                    best = g - need;
            }
            if (go == 1) {
                cur = b->next;
                b = (MemBlock *)((char *)p + cur);
            }
        }
        ret = cand;
    }
    return ret;
}

static inline void sMemMgr_Link(MemPool *p, unsigned int *off, MemBlock *b)
{
    int go = 1;
    unsigned int n;
    MemBlock *c;

    if (p == NULL || b == NULL)
        return;
    n = p->first;
    if (n == 0) {
        p->first = *off;
    } else {
        c = (MemBlock *)((char *)p + n);
        if (c != NULL) {
            if (n > *off) {
                b->next = n;
                p->first = *off;
            } else {
                do {
                    n = c->next;
                    if (n > *off) {
                        b->next = n;
                        go = 0;
                        c->next = *off;
                    } else if (n == 0) {
                        c->next = *off;
                        go = 0;
                    } else {
                        c = (MemBlock *)((char *)p + n);
                    }
                } while (go == 1);
            }
        }
    }
}

void *MemMgr_Malloc(void *mem, unsigned int size, void **ref)
{
    int searching = 1;
    unsigned int gap = 0;
    int bestd = 0x7fffffff;
    unsigned int off = 0;
    unsigned int boff = 0;
    MemPool *bp = NULL;
    MemBlock *blk = NULL;
    unsigned int need, n;
    MemPool *q;
    MemPool *nx;
    char *c;

    if (mem == NULL)
        return NULL;
    need = (size + 11) / 4 * 4 + 4;
    off = 28;
    q = mem;
    do {
        c = sMemMgr_Find(q, need, &gap, &off);
        if (c != NULL && bestd > (int)(gap - need)) {
            bestd = gap - need;
            if (bestd == 0)
                searching = 0;
            bp = q;
            boff = off;
            ((MemBlock *)c)->next = 0;
            ((MemBlock *)c)->size = need - 12;
            blk = (MemBlock *)c;
            if (ref != NULL)
                *ref = c + 12;
            blk->ref = ref;
        }
        nx = q->next;
        if (nx != NULL && searching == 1) {
            q = nx;
            off = 16;
        } else {
            searching = 0;
        }
    } while (q != NULL && searching == 1);
    if (blk == NULL) {
        if (((MemPool *)mem)->grow != 0) {
            if (need + 16 > (unsigned int)((MemPool *)mem)->grow)
                n = need + 16;
            else
                n = ((MemPool *)mem)->grow;
            bp = internStarRec_PAL_calloc(n, 1);
            if (bp != NULL) {
                bp->room = n - 16;
                if (q != NULL) {
                    bp->base = (char *)bp + 16;
                    bp->next = NULL;
                    bp->first = 0;
                    blk = (MemBlock *)bp->base;
                    blk->size = need - 12;
                    if (ref != NULL)
                        *ref = (char *)blk + 12;
                    blk->ref = ref;
                    q->next = bp;
                    boff = 16;
                }
            }
        }
        if (blk == NULL)
            return NULL;
    }
    sMemMgr_Link(bp, &boff, blk);
    return (char *)blk + 12;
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

void MemMgr_Free__(void *mem, void *ptr)
{
    register void **ref __asm__ ("r11") = ptr;
    MemPool *p;
    MemPool *prev = NULL;
    int go = 1;
    int found = 0;
    register MemBlock *pb __asm__ ("r10");
    register MemBlock *b __asm__ ("r2");
    char *c;

    if (mem == NULL || ref == NULL)
        return;
    if (*ref == NULL)
        return;
    p = mem;
    if (p != NULL) {
        while (p != NULL && !found) {
            if (p->first != 0) {
                b = (MemBlock *)((char *)p + p->first);
                c = (char *)b + 12;
                if (c == *ref) {
                    p->first = b->next;
                    found = 1;
                    StarRec_PAL_memset(b, 0, b->size + 12);
                    go = 0;
                } else {
                    c = (char *)b;
                    pb = b;
                    if (b->next == 0) {
                        c += 12;
                        go = 0;
                    } else {
                        c = (char *)(b->next + (unsigned int)p + 12);
                    }
                    while (go == 1) {
                        if (c == *ref) {
                            c = (char *)p + pb->next;
                            pb->next = ((MemBlock *)c)->next;
                            StarRec_PAL_memset(c, 0, ((MemBlock *)c)->size + 12);
                            go = 0;
                            found = 1;
                        } else {
                            c = (char *)p + pb->next;
                            pb = (MemBlock *)c;
                            if (pb->next == 0) {
                                go = 0;
                                found = 0;
                            } else {
                                c = (char *)p + pb->next + 12;
                            }
                        }
                    }
                }
            }
            if (!found) {
                prev = p;
                go = 1;
                p = p->next;
            }
        }
        if (p != NULL && prev != NULL) {
            if (p->first == 0 && p != mem) {
                prev->next = p->next;
                internStarRec_PAL_free(p);
            }
        }
    }
    if (found == 1)
        *ref = NULL;
    __asm__ ("" : : "r" (found));
}

int MemMgr_SetGC(void *mem, int dec)
{
    MemPool *p = mem;
    int ret = -1;

    if (p != NULL) {
        if (dec != 0) {
            if (p->gc > 0)
                p->gc = p->gc - 1;
        } else {
            p->gc = p->gc + 1;
        }
        ret = p->gc;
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

static inline int sMemMgr_Compact(MemPool *p, unsigned int hdr)
{
    int go = 1;
    unsigned int off;
    unsigned int gap;
    MemBlock *b;
    MemBlock *nb;

    if (p == NULL)
        return 0;
    if (p->first != 0) {
        off = p->first;
        if (off != hdr) {
            b = (MemBlock *)((char *)p + p->first);
            p->first = hdr;
            StarRec_PAL_memmove((char *)p + hdr, b, b->size + 12);
            off = hdr;
            b = (MemBlock *)((char *)p + p->first);
            *b->ref = (char *)b + 12;
        }
        b = (MemBlock *)((char *)p + p->first);
        do {
            if (b->next != 0) {
                off += b->size;
                gap = b->next - off - 12;
                if (gap == 0) {
                    off = b->next;
                } else {
                    nb = (MemBlock *)((char *)p + b->next);
                    b->next -= gap;
                    off = b->next;
                    StarRec_PAL_memmove((char *)b + b->size + 12, nb, nb->size + 12);
                    b = (MemBlock *)((char *)p + b->next);
                    *b->ref = (char *)b + 12;
                }
            } else {
                go = 0;
            }
            b = (MemBlock *)((char *)p + off);
        } while (go == 1);
    }
    return 1;
}

static inline void sMemMgr_Merge(MemPool *p, MemPool *q, unsigned int hdr)
{
    MemBlock *last = NULL;
    char *nb = NULL;
    char *dst = NULL;
    unsigned int off = 0;
    MemBlock *src = NULL;
    int go = 1;
    unsigned int room;
    unsigned int end;
    int c;


    if (p == NULL || q == NULL)
        return;
    end = hdr + p->room;
    room = end - hdr;
    if (p->first != 0) {
        off = p->first;
        for (;;) {
            last = (MemBlock *)((char *)p + off);
            dst = (char *)last + last->size + 12;
            if (last->next == 0)
                break;
            off = last->next;
        }
        room = end - (off + last->size) - 12;
    }
    while (go == 1) {
        if (q->first != 0)
            src = (MemBlock *)((char *)q + q->first);
        else
            go = 0;
        if (src == NULL || last == NULL) {
        } else {
            if (c = room >= src->size + 12, c & go) {
                if (p->first == 0) {
                    q->first = src->next;
                    room = end - (hdr + src->size) - 12;
                    StarRec_PAL_memmove(dst, src, src->size + 12);
                    nb = (char *)p + hdr;
                    p->first = hdr;
                } else {
                    q->first = src->next;
                    src->next = 0;
                    room = end - (last->size + off + src->size) - 24;
                    StarRec_PAL_memmove(dst, src, src->size + 12);
                    last->next = last->size + off + 12;
                }
                if (nb == NULL || last == NULL) {
                } else {

                    off = last->next;
                    last = (MemBlock *)nb;
                    nb += 12;
                    *last->ref = nb;
                    nb += last->size;
                    dst = nb;
                }
            } else {
                go = 0;
            }
        }
    }
}

int MemMgr_GC(void *mem)
{
    int go = 1;
    int go2 = 1;
    MemPool *p;
    register MemPool *q __asm__ ("r13");
    MemPool *cur;
    MemBlock *b;
    int ret = 0;
    unsigned int hdr;
    int c, c2, c3;

    if (mem != NULL && ((MemPool *)mem)->gc == 0) {
        p = mem;
        do {
            if (p->first != 0) {
                b = (MemBlock *)(p->first + (unsigned int)p);
                while (c = b->next != 0, c & go) {
                    if (b->ref == NULL) {
                        ret = -1;
                        go = 0;
                    } else {
                        b = (MemBlock *)((char *)p + b->next);
                    }
                }
                if (b->ref == NULL) {
                    go = 0;
                    ret = -1;
                }
            }
            if (go == 1)
                p = p->next;
        } while (c2 = p != NULL, c2 & go);
        if (ret != -1) {
            go = 1;
            hdr = 28;
            p = mem;
            while (c3 = p != NULL, c3 & go) {
                cur = p;
                q = p->next;
                if (!sMemMgr_Compact(p, hdr)) {
                    go = 0;
                } else if (q == NULL) {
                    go = 0;
                } else {
                    while (q != NULL && go2) {
                        sMemMgr_Merge(p, q, hdr);
                        if (q->first == 0) {
                            cur->next = q->next;
                            internStarRec_PAL_free(q);
                            q = cur->next;
                        } else {
                            go2 = 0;
                        }
                    }
                    p = p->next;
                    hdr = 16;
                }
            }
            ret = 1;
        }
    }
    return ret > 0;
}
