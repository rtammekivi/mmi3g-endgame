#include "scp.h"
#include "gcf.h"

void *StarRec_PAL_memmove(void *dst, const void *src, unsigned int size);

typedef struct GCFMem {
    unsigned int block;
    unsigned int max;
    unsigned int low;
    unsigned int high;
    unsigned int fail;
    int state;
    unsigned char *buf;
    unsigned int cap;
    unsigned int avail;
    unsigned int wr;
    unsigned int rd;
} GCFMem;

int GCFMem_Init(GCFMem **pm, unsigned int block, unsigned int max)
{
    int ret = 0;
    GCFMem *m;

    if (pm == NULL || *pm != NULL || max == 0 || max < block) {
        ret = 3;
    } else {
        m = internStarRec_PAL_malloc(44);
        *pm = m;
        if (m == NULL) {
            ret = 2;
        } else {
            m->state = 2;
            m->cap = 0;
            m->fail = 0;
            m->low = 0;
            m->high = 0;
            m->avail = 0;
            m->buf = NULL;
            m->wr = 0;
            m->rd = 0;
            m->block = block;
            m->max = max;
            m->buf = internStarRec_PAL_calloc(block, 1);
            if ((*pm)->buf == NULL) {
                ret = 2;
            } else {
                (*pm)->avail = (*pm)->block;
                (*pm)->cap = (*pm)->block;
                (*pm)->low = (*pm)->max;
                (*pm)->high = (*pm)->block;
            }
        }
    }
    return ret;
}

int GCFMem_DeInit(GCFMem **pm)
{
    int ret = 0;

    if (pm == NULL || *pm == NULL) {
        ret = 3;
    } else {
        if ((*pm)->buf != NULL) {
            internStarRec_PAL_free((*pm)->buf);
            (*pm)->buf = NULL;
        }
        internStarRec_PAL_free(*pm);
        *pm = NULL;
    }
    return ret;
}

int GCFMem_Clear(GCFMem *m)
{
    int ret = 0;
    unsigned char *p;

    if (m == NULL) {
        ret = 3;
    } else {
        m->state = 2;
        m->rd = 0;
        m->wr = 0;
        if (m->cap == m->block) {
            m->avail = m->block;
        } else {
            p = internStarRec_PAL_realloc(m->buf, m->block);
            if (p != NULL) {
                m->buf = p;
                m->avail = m->block;
                m->cap = m->block;
            }
        }
    }
    return ret;
}

int GCFMem_PutMemBlock(GCFMem *m, const unsigned char *data, unsigned int len)
{
    int ret = 0;
    unsigned int room;

    if (m == NULL || data == NULL) {
        ret = 3;
    } else {
        if (m->avail < len) {
            room = len - m->avail;
            {
                GCFMem *g = m;
                register int r __asm__("r13") = 0;
                unsigned int oldCap, oldAvail;
                unsigned char *p;

                if (g == NULL) {
                    r = 3;
                } else {
                    room = ((room - 1) / g->block + 1) * g->block;
                    if (g->cap + room > g->max || (p = internStarRec_PAL_realloc(g->buf, g->cap + room)) == NULL) {
                        r = 2;
                    } else {
                        oldCap = g->cap;
                        oldAvail = g->avail;
                        g->cap = oldCap + room;
                        g->avail = oldAvail + room;
                        g->buf = p;
                        if (oldCap + room == oldAvail + room || g->wr > g->rd) {
                            r = 0;
                        } else if (g->wr == g->rd && g->wr == 0) {
                            g->wr = oldCap;
                        } else {
                            room = oldCap - g->rd;
                            StarRec_PAL_memmove(p + g->cap - room, p + g->rd, room);
                            g->rd = g->cap - room;
                        }
                    }
                }
                ret = r;
            }
            if (ret == 2) {
                m->fail = m->cap + len - m->avail;
            } else {
                m->low = m->cap < m->low ? m->cap : m->low;
                m->high = m->high >= m->cap ? m->high : m->cap;
            }
        }
        if (ret == 0) {
            if (m->wr < m->rd) {
                StarRec_PAL_memcpy(m->buf + m->wr, data, len);
            } else {
                room = m->cap - m->wr;
                if (room >= len) {
                    StarRec_PAL_memcpy(m->buf + m->wr, data, len);
                } else {
                    StarRec_PAL_memcpy(m->buf + m->wr, data, room);
                    StarRec_PAL_memcpy(m->buf, data + room, len - room);
                }
            }
            m->wr = (m->wr + m->cap + len) % m->cap;
            m->avail -= len;
        }
    }
    return ret;
}

static inline int sGCFMem_Shrink(GCFMem *m)
{
    int ret = 0;
    unsigned int thr, cap, newCap, n, t;
    unsigned char *p;

    if (m == NULL) {
        ret = 3;
    } else {
        thr = (m->block >> 1) + m->block;
        if (m->avail > thr && m->cap >= m->block * 2) {
            cap = m->cap;
            newCap = (thr + (cap - m->avail)) / m->block * m->block;
            if (newCap != cap) {
                if (m->wr < m->rd) {
                    n = cap - m->rd;
                    StarRec_PAL_memmove(m->buf + newCap - n, m->buf + m->rd, n);
                    m->rd = newCap - n;
                }
                if (m->wr > m->rd && m->wr >= newCap) {
                    StarRec_PAL_memmove(m->buf, m->buf + m->rd, m->wr - m->rd);
                    t = m->rd;
                    m->rd = 0;
                    m->wr -= t;
                }
                if (m->wr == m->rd) {
                    m->wr = 0;
                    m->rd = 0;
                }
                p = internStarRec_PAL_realloc(m->buf, newCap);
                if (p == NULL) {
                    ret = 0;
                } else {
                    cap = m->cap;
                    m->buf = p;
                    m->cap = newCap;
                    m->avail = newCap - (cap - m->avail);
                }
            }
        }
    }
    return ret;
}

static inline unsigned int sMin(unsigned int a, unsigned int b)
{
    if (a > b)
        a = b;
    return a;
}

int GCFMem_GetMemBlock(GCFMem *m, unsigned char *buf, unsigned int *len)
{
    int ret = 0;
    unsigned int n, tail, rd, cap, t;

    if (m == NULL || buf == NULL || len == NULL) {
        ret = 3;
    } else {
        n = m->cap - m->avail;
        n = sMin(n, *len);
        *len = n;
        if (n != 0) {
            tail = m->cap;
            rd = m->rd;
            tail -= rd;
            if (tail > n) {
                StarRec_PAL_memcpy(buf, m->buf + rd, n);
                rd = m->rd;
                cap = m->cap;
                t = rd + cap + *len;
            } else {
                StarRec_PAL_memcpy(buf, m->buf + rd, tail);
                n = *len;
                buf += tail;
                tail = n - tail;
                m->rd = 0;
                StarRec_PAL_memcpy(buf, m->buf, tail);
                rd = m->rd;
                cap = m->cap;
                t = rd + cap + tail;
            }
            m->rd = t % cap;
            m->avail += *len;
            ret = sGCFMem_Shrink(m);
            cap = m->cap;
            m->low = cap < m->low ? cap : m->low;
            m->high = m->high < cap ? cap : m->high;
        }
    }
    return ret;
}

int GCFMem_Seek(GCFMem *m, unsigned int *pos, int dir)
{
    int ret = 0;
    unsigned int n;

    if (m == NULL || pos == NULL) {
        ret = 4;
    } else {
        switch (dir) {
        case 2:
            *pos = 0;
            m->state = 2;
            ret = 2;
            break;
        case 1:
            if (m->avail != m->cap) {
                if (m->state == 2 && *pos == 0) {
                    m->state = 0;
                    break;
                }
                n = m->cap - m->avail;
                if (*pos < n - 1)
                    goto inc;
            }
            m->state = 3;
            ret = 3;
            break;
inc:
            *pos = *pos + 1;
            break;
        default:
            ret = 4;
            break;
        }
    }
    return ret;
}

int GCFMem_Peek(GCFMem *m, int offset, unsigned char *out)
{
    int ret = 0;

    if (m == NULL || out == NULL) {
        ret = 3;
    } else if (m->cap == m->avail) {
        ret = 1;
    } else {
        *out = m->buf[(m->rd + m->cap + offset) % m->cap];
    }
    return ret;
}

int GCFMem_GetDataLen(GCFMem *m, int index, int *len)
{
    int ret = 0;

    if (m == NULL || len == NULL)
        ret = 4;
    else
        *len = index + 1;
    return ret;
}

int GCFMem_GetSize(GCFMem *m, unsigned int *cap, unsigned int *avail)
{
    int ret = 0;

    if (m == NULL || cap == NULL || avail == NULL) {
        ret = 4;
    } else {
        *avail = m->avail;
        *cap = m->cap;
    }
    return ret;
}
