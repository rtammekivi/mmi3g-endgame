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

int mem_create(SseMem **out, char *buf, unsigned int size, char *buf2, unsigned int size2, unsigned int reserve)
{
    int ret = 0;

    if (out == 0) {
        ret = 0x101;
    } else if (buf != 0 && size != 0 && buf2 != 0 && size2 != 0) {
        unsigned int pad;
        pad = (unsigned int)buf & 7;
        if (pad != 0)
            pad = 8 - pad;
        if (pad + ((sizeof(SseMem) + 7) & ~7) <= size) {
            SseMem *m = (SseMem *)(buf + pad);
            char *p;
            StarRec_PAL_memset(m, 0, sizeof(SseMem));
            m->base = buf;
            p = buf + ((sizeof(SseMem) + 7) & ~7);
            m->cur = p + pad;
            m->end = buf + size;
            m->used = sizeof(SseMem);
            pad = (unsigned int)buf2 & 7;
            if (pad != 0)
                pad = 8 - pad;
            if (pad <= size2) {
                char *p2 = buf2 + pad;
                unsigned int avail = size2 - pad;
                m->f0c = p2;
                m->f1c = avail;
                if (reserve != 0) {
                    reserve = (reserve + 7) & ~7;
                    if (avail < reserve) {
                        ret = 0x100;
                    } else {
                        m->f10 = p2;
                        p2 += reserve;
                        m->f20 = reserve;
                        m->f0c = p2;
                        m->f1c = avail - reserve;
                    }
                }
                if (ret == 0)
                    *out = m;
            } else {
                ret = 0x100;
            }
        } else {
            ret = 0x100;
        }
    } else if (buf == 0 && size == 0 && buf2 == 0 && size2 == 0) {
        SseMem *m = (SseMem *)internStarRec_PAL_calloc(1, sizeof(SseMem));
        if (m != 0) {
            m->used = sizeof(SseMem);
            m->f20 = reserve;
            m->total = (sizeof(SseMem) + 7) & ~7;
            if (reserve != 0)
                ret = mem_alloc(m, 1, reserve, (void **)&m->f10);
            if (ret == 0)
                *out = m;
            else
                internStarRec_PAL_free(m);
        } else {
            ret = 0x100;
        }
    } else {
        ret = 0x10f;
    }
    if (ret != 0 && out != 0)
        *out = 0;
    return ret;
}
