/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct mp_mv {
    int v[2];
};

static inline int mp_min(int a, int b)
{
    return a > b ? b : a;
}

static inline int mp_max(int a, int b)
{
    return a >= b ? a : b;
}

static inline void mp_copy(mp_mv *d, const mp_mv *s)
{
    d->v[0] = s->v[0];
    d->v[1] = s->v[1];
}

static inline int mp_median(int a, int b, int c)
{
    return a + b + c - mp_min(a, mp_min(b, c)) - mp_max(a, mp_max(b, c));
}

void mp_mvpred(void *ctx, int na, int nax, int nay, int nb, int nbx, int nby, int nc, int ncx, int ncy, mp_mv *a,
               mp_mv *b, mp_mv *c, int ra, int rb, int rc, int ref, mp_mv *out) __asm__("FUN_081e3aa0");
void mp_mvpred(void *ctx, int na, int nax, int nay, int nb, int nbx, int nby, int nc, int ncx, int ncy, mp_mv *a,
               mp_mv *b, mp_mv *c, int ra, int rb, int rc, int ref, mp_mv *out)
{
    if (nb < 0 && nc < 0 && na >= 0) {
        mp_copy(b, a);
        mp_copy(c, a);
        rb = ra;
        rc = ra;
    }
    if (ra == ref && rb != ref && rc != ref)
        mp_copy(out, a);
    else if (ra != ref && rb == ref && rc != ref)
        mp_copy(out, b);
    else if (ra != ref && rb != ref && rc == ref)
        mp_copy(out, c);
    else {
        out->v[0] = mp_median(a->v[0], b->v[0], c->v[0]);
        out->v[1] = mp_median(a->v[1], b->v[1], c->v[1]);
    }
}
