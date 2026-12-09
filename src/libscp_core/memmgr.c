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
    unsigned int cur, end, g;
    MemBlock *b;
    register unsigned int o __asm__("r7");

    if (p == NULL) {
        ret = (char *)p;
    } else if (p->first == 0) {
        g = p->room;
        if (g >= need) {
            *gap = g;
            ret = p->base;
        }
    } else {
        *gap = (unsigned int)-1;
        o = *off;
        end = p->room + o;
        b = (MemBlock *)((char *)p + p->first);
        g = p->first - o;
        cur = p->first;
        if (g >= need) {
            *gap = g;
            cand = p->base;
            if (g == need)
                go = 0;
            else
                best = g - need;
        }
        while (go == 1) {
            g = b->next;
            if (g == 0) {
                g = end - (cur + b->size) - 12;
                go = 0;
            } else {
                g = g - (cur + b->size) - 12;
            }
            if (g == need || (g > need && best > g - need)) {
                cur = cur + b->size;
                cur += 12;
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

static inline void sMemMgr_Link(MemPool *p, MemBlock *b, unsigned int *off)
{
    int go = 1;
    unsigned int n;
    MemBlock *c;
    unsigned int m;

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
                    m = c->next;
                    if (m > *off) {
                        b->next = m;
                        c->next = *off;
                        go = 0;
                    } else if (m == 0) {
                        c->next = *off;
                        go = 0;
                    } else {
                        c = (MemBlock *)((char *)p + m);
                    }
                } while (go == 1);
            }
        }
    }
}

void *MemMgr_Malloc(void *mem, unsigned int size, void **ref)
{
    char *ret = NULL;
    int searching = 1;
    int bestd = 0x7fffffff;
    unsigned int gap = 0;
    unsigned int off = 0;
    unsigned int boff = 0;
    MemPool *bp = NULL;
    MemBlock *blk = NULL;
    unsigned int need, n;
    MemPool *q;
    MemPool *nx;
    char *c = NULL;
    MemBlock *b;

    if (mem == NULL) {
    } else {
        need = (size + 11) / 4 * 4 + 4;
        off = 28;
        q = mem;
        do {
            b = (MemBlock *)sMemMgr_Find(q, need, &gap, &off);
            c = (char *)b;
            if (b != NULL && bestd > (int)(gap - need)) {
                bestd = gap - need;
                if (bestd == 0)
                    searching = 0;
                bp = q;
                boff = off;
                blk = b;
                b->next = 0;
                b->size = need - 12;
                if (ref != NULL) {
                    c += 12;
                    *ref = c;
                }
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
                            {
                            c = (char *)blk;
                            c += 12;
                            *ref = c;
                        }
                        blk->ref = ref;
                        q->next = bp;
                        boff = 16;
                    }
                }
            }
        }
        if (blk == NULL) {
            ret = NULL;
        } else {
            sMemMgr_Link(bp, blk, &boff);
            ret = (char *)blk + 12;
        }
    }
    return ret;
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
    int ret = 0;
    int go = 1;
    unsigned int off;
    unsigned int gap;
    MemBlock *b;
    MemBlock *nb;
    char *c;
    MemPool *pp;

    if (p == NULL) {
        ret = (int)p;
    } else {
        pp = p;
        if (pp->first != 0) {
            off = pp->first;
            if (off != hdr) {
                b = (MemBlock *)((char *)pp + pp->first);
                gap = b->size + 12;
                pp->first = hdr;
                StarRec_PAL_memmove((char *)pp + hdr, b, gap);
                off = hdr;
                c = (char *)pp + pp->first;
                b = (MemBlock *)c;
                c += 12;
                *b->ref = c;
            }
            b = (MemBlock *)((char *)pp + pp->first);
            do {
                if (b->next != 0) {
                    off += b->size;
                    gap = b->next - off - 12;
                    if (gap == 0) {
                        off = b->next;
                    } else {
                        nb = (MemBlock *)((char *)pp + b->next);
                        b->next -= gap;
                        off = b->next;
                        StarRec_PAL_memmove((char *)b + b->size + 12, nb, nb->size + 12);
                        c = (char *)pp + b->next;
                        b = (MemBlock *)c;
                        c += 12;
                        *b->ref = c;
                    }
                } else {
                    go = 0;
                }
                c = (char *)pp + off;
                b = (MemBlock *)c;
            } while (go == 1);
        }
        ret = 1;
    }
    return ret;
}

static inline void sMemMgr_Merge(MemPool *p, unsigned int hdr, MemPool *q)
{
    MemBlock *last = NULL;
    char *dst = NULL;
    char *nb = NULL;
    MemBlock *src = NULL;
    MemBlock *from = NULL;
    int go = 1;
    unsigned int off = 0;
    unsigned int room;
    unsigned int end;
    int c;

    if (p == NULL || q == NULL)
        return;
    end = p->room + hdr;
    if (p->first != 0) {
        off = p->first;
        nb = (char *)p + off;
        last = (MemBlock *)nb;
        nb = (char *)last + last->size + 12;
        dst = nb;
        while (last->next != 0) {
            off = last->next;
            nb = (char *)p + off;
            last = (MemBlock *)nb;
            nb = (char *)last + last->size + 12;
            dst = nb;
        }
        room = end - (off + last->size) - 12;
    } else {
        room = end - hdr;
    }
    while (go == 1) {
        if (q->first != 0) {
            from = (MemBlock *)((char *)q + q->first);
            src = from;
        } else
            go = 0;
        if (src == NULL || last == NULL) {
        } else {
            if (c = room >= src->size + 12, c & go) {
                if (p->first == 0) {
                    q->first = src->next;
                    room = end - (hdr + src->size) - 12;
                    StarRec_PAL_memmove(dst, from, src->size + 12);
                    p->first = hdr;
                    nb = (char *)p + hdr;
                } else {
                    q->first = src->next;
                    src->next = 0;
                    room = end - (last->size + off + src->size) - 24;
                    StarRec_PAL_memmove(dst, from, src->size + 12);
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
                c = p->first + (unsigned int)p;
                b = (MemBlock *)c;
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
                } else if (q != NULL) {
                    c = go2;
                    while (c) {
                        sMemMgr_Merge(p, hdr, q);
                        if (q->first == 0) {
                            cur->next = q->next;
                            internStarRec_PAL_free(q);
                            q = cur->next;
                        } else {
                            go2 = 0;
                        }
                        c = q != NULL;
                        c = c & go2;
                    }
                    p = p->next;
                    hdr = 16;
                } else {
                    go = 0;
                }
            }
            ret = 1;
        }
    }
    if (ret > 0)
        ret = 1;
    else
        ret = 0;
    return ret;
}
