typedef struct Q {
    int mode;
    int rd;
    int wr;
    int size;
    short data[1];
} Q;

typedef struct SRCOwner {
    int w0[5];
    int f20, f24;
    int w28[9];
    struct {
        short *p0;
    } b;
} SRCOwner;

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
void *StarRec_PAL_memset(void *d, int c, unsigned int n);
extern void *StarRec_SRC_AddrOfMedFilterParamSet(void);

int q_new(Q **pq, int size, int mode)
{
    int rc = 0x20003;
    Q *q;

    if (pq != 0) {
        q = 0;
        rc = 0;
        if ((unsigned int)(size - 2) > 0xfffe)
            rc = 0x20003;
        if (rc == 0) {
            if ((unsigned int)(mode - 1) > 1)
                rc = 0x20003;
        }
        if (rc == 0) {
            q = internStarRec_PAL_calloc(1, size * 2 + 18);
            if (q != 0) {
                q->size = size;
                q->mode = mode;
            } else {
                rc = 0x80020005;
            }
        }
        *pq = q;
    }
    return rc;
}

int q_delete(Q **pq)
{
    int rc = 0x20003;

    if (pq != 0) {
        Q *q = *pq;

        rc = 0x28001;
        if (q != 0) {
            internStarRec_PAL_free(q);
            *pq = 0;
            rc = 0;
        }
    }
    return rc;
}

static int q_used(Q *q)
{
    int n = q->wr - q->rd;

    if (n < 0)
        n += q->size;
    return n;
}

int q_discard(Q *q, unsigned int n, unsigned int *pdone) __asm__("FUN_00024c84");
int q_discard(Q *q, unsigned int n, unsigned int *pdone)
{
    int rc = 0x20003;
    unsigned int done;
    unsigned int rd;

    if (pdone != 0) {
        rc = 0x28001;
        done = 0;
        if (q != 0) {
            rc = 0;
            if (n != 0) {
                unsigned int used = q_used(q);

                if (n > used) {
                    n = used;
                    rc = 0x28004;
                }
                rd = q->rd + n;
                done = n;
                if (rd >= q->size)
                    rd -= q->size;
                q->rd = rd;
            }
        }
        *pdone = done;
    }
    return rc;
}

int q_sync(Q *q) __asm__("FUN_00024cfc");
int q_sync(Q *q)
{
    int rc = 0x28001;

    if (q != 0) {
        rc = 0;
        if (q->mode == 1)
            q->rd = q->wr;
        else if (q->mode == 2)
            q->wr = q->rd;
        else
            rc = 0x28005;
    }
    return rc;
}

static int q_freecnt(Q *q)
{
    int n = q->rd - q->wr - 1;

    if (n < 0)
        n += q->size;
    return n;
}

int q_get_free(Q *q, unsigned int *out) __asm__("FUN_00024d54");
int q_get_free(Q *q, unsigned int *out)
{
    int rc = 0x20003;

    if (out != 0) {
        *out = 0;
        rc = 0x28001;
        if (q != 0) {
            *out = q_freecnt(q);
            rc = 0;
        }
    }
    return rc;
}

int q_get_used(Q *q, unsigned int *out) __asm__("FUN_00024d9c");
int q_get_used(Q *q, unsigned int *out)
{
    int rc = 0x20003;

    if (out != 0) {
        *out = 0;
        rc = 0x28001;
        if (q != 0) {
            *out = q_used(q);
            rc = 0;
        }
    }
    return rc;
}

int q_push1(Q *q, short v)
{
    unsigned int wr;

    if (q == 0)
        return 0x28001;
    if (q_freecnt(q) == 0)
        return 0x28003;
    wr = q->wr;
    q->data[wr] = v;
    wr++;
    if (wr >= q->size)
        wr -= q->size;
    q->wr = wr;
    return 0;
}

int q_put(Q *q, short *src, unsigned int n, unsigned int *pdone) __asm__("FUN_00024e44");
int q_put(Q *q, short *src, unsigned int n, unsigned int *pdone)
{
    int rc;
    unsigned int done;
    unsigned int wr, rd, chunk, avail, bytes;

    rc = 0x20003;
    if (pdone != 0) {
        done = 0;
        if (src != 0) {
            rc = 0x28001;
            if (q != 0) {
                avail = q_freecnt(q);
                rc = 0;
                if (n > avail) {
                    rc = 0x28003;
                    n = avail;
                }
                rd = q->rd;
                wr = q->wr;
                chunk = n;
                if (wr >= rd && q->size - wr < n)
                    chunk = q->size - wr;
                bytes = chunk * 2;
                StarRec_PAL_memcpy(q->data + wr, src, bytes);
                done = chunk;
                if (chunk < n) {
                    chunk = n - done;
                    StarRec_PAL_memcpy(q->data, (char *)src + bytes, chunk * 2);
                    done += chunk;
                }
                wr += n;
                if (wr >= q->size)
                    wr -= q->size;
                q->wr = wr;
            }
        }
        *pdone = done;
    }
    return rc;
}

int q_pop1(Q *q, short *out)
{
    unsigned int rd;

    if (out == 0)
        return 0x20003;
    if (q == 0)
        return 0x28001;
    if (q_used(q) == 0)
        return 0x28004;
    rd = q->rd;
    *out = q->data[rd];
    rd++;
    if (rd >= q->size)
        rd -= q->size;
    q->rd = rd;
    return 0;
}

int q_get(Q *q, short *dst, unsigned int n, unsigned int *pdone)
{
    int rc;
    unsigned int done;
    unsigned int wr, rd, chunk, avail, bytes;

    rc = 0x20003;
    if (pdone != 0) {
        done = 0;
        if (dst != 0) {
            rc = 0x28001;
            if (q != 0) {
                avail = q_used(q);
                rc = 0;
                if (n > avail) {
                    rc = 0x28004;
                    n = avail;
                }
                rd = q->rd;
                wr = q->wr;
                chunk = n;
                if (rd > wr && q->size - rd < n)
                    chunk = q->size - rd;
                bytes = chunk * 2;
                StarRec_PAL_memcpy(dst, q->data + rd, bytes);
                done = chunk;
                if (chunk < n) {
                    chunk = n - done;
                    StarRec_PAL_memcpy((char *)dst + bytes, q->data, chunk * 2);
                    done += chunk;
                }
                rd += n;
                if (rd >= q->size)
                    rd -= q->size;
                q->rd = rd;
            }
        }
        *pdone = done;
    }
    return rc;
}

int q_info(int *out, Q *q)
{
    if (q == 0)
        return 0x30003;
    if (out != 0) {
        out[0] = q->wr;
        out[1] = q->wr;
    }
    return 0;
}

void *src_param_med(void)
{
    return StarRec_SRC_AddrOfMedFilterParamSet();
}

int q_ptr(SRCOwner *o, unsigned int idx, short **out) __asm__("FUN_000250ac");
int q_ptr(SRCOwner *o, unsigned int idx, short **out)
{
    int rc = 0x30003;
    short *p;

    if (out != 0) {
        p = 0;
        if (o != 0) {
            rc = 0x38008;
            if (idx <= o->f24 - o->f20) {
                rc = 0;
                p = o->b.p0 + o->f20;
            }
        }
        *out = p;
    }
    return rc;
}

void q_zero(SRCOwner *o) __asm__("FUN_000250e8");
void q_zero(SRCOwner *o)
{
    unsigned int n;

    if (o != 0) {
        n = o->f24;
        StarRec_PAL_memset(o->b.p0, 0, n * 2);
    }
}
