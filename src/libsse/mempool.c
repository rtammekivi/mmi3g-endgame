#include "sse.h"

int mem_destroy(SseMem **pp)
{
    if (pp != 0 && *pp != 0) {
        if ((*pp)->base == 0) {
            if ((*pp)->f0c != 0)
                internStarRec_PAL_free((*pp)->f0c);
            if ((*pp)->f10 != 0)
                internStarRec_PAL_free((*pp)->f10);
            internStarRec_PAL_free(*pp);
        }
        *pp = 0;
    }
    return 0;
}

int mem_getF10(SseMem *m, char **out)
{
    int ret = 0x100;

    if (m != 0 && out != 0) {
        *out = m->f10;
        ret = 0;
    }
    return ret;
}

int mem_reserved(SseMem *m)
{
    int ret = 0;

    if (m != 0)
        ret = m->f1c + m->f20;
    return ret;
}

int mem_used(SseMem *m)
{
    int ret = 0;

    if (m != 0) {
        if (m->base != 0)
            ret = m->cur - m->base;
        else {
            ret = m->used;
            ret -= mem_reserved(m);
        }
    }
    return ret;
}

int mem_total(SseMem *m)
{
    int ret = 0;

    if (m != 0) {
        if (m->base != 0)
            ret = m->cur - m->base;
        else {
            ret = m->total;
            if (m->f0c != 0)
                ret -= mem_reserved(m);
        }
    }
    return ret;
}

int mem_getF14(SseMem *m)
{
    int ret = 0;

    if (m != 0)
        ret = m->f14;
    return ret;
}

int mem_getF18(SseMem *m)
{
    int ret = 0;

    if (m != 0)
        ret = m->f18;
    return ret;
}

int mem_isStatic(SseMem *m)
{
    int ret = 0;

    if (m != 0 && m->base != 0)
        ret = 1;
    return ret;
}

static __inline__ void *mem_take(SseMem *m, unsigned n)
{
    char *p = 0;
    char *next;

    if (m != 0) {
        next = m->cur + ((n + 7) & ~7);
        if (next <= m->end) {
            p = m->cur;
            m->cur = next;
            StarRec_PAL_memset(p, 0, n);
        }
    }
    return p;
}

int mem_alloc(SseMem *m, int size, int count, void **out)
{
    int ret = 0;
    int n;

    if (m == 0 || out == 0)
        ret = 0x101;
    else {
        n = size * count;
        m->used += n;
        if (m->base == 0) {
            *out = internStarRec_PAL_calloc(size, count);
            m->total += (n + 7) & ~7;
        } else
            *out = mem_take(m, n);
        if (*out == 0)
            ret = 0x100;
    }
    return ret;
}
