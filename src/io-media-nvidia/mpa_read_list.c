/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c AoLog=0x080453f0 */
struct rdesc {
    int f0;
    int off;
    long long t;
    int f16;
    int f20;
};

struct rlist {
    int f0;
    int f4;
    int cnt;
    int f12;
    struct rdesc *d;
};

struct rpriv {
    char pad0[16];
    int mutex[2];
    char pad1[32 - 24];
    void *rq;
    struct rlist *list;
    int base;
    int skip;
    long long t48;
    long long t56;
    int pending;
    char pad2[72 - 68];
    long long ppos;
    long long ptime;
    int mode;
    int chunk;
    char pad3[100 - 96];
    int off;
};

struct rchan {
    char pad0[0x418];
    int format;
    char pad1[0x470 - 0x41c];
    struct rfilter *filter;
};

struct rfilter {
    int f0;
    int f4;
    struct rchan *in;
    int f12;
    struct rpriv *priv;
};

int pthread_mutex_lock(void *);
int pthread_mutex_unlock(void *);
int AoLog(int, const char *, ...);
extern const char s_082a4944[] __asm__("s_082a4944");
int FUN_08094c80(struct rfilter *, long long, long long *) __asm__("FUN_08094c80");
int FUN_08094d80(struct rfilter *, long long *, long long *) __asm__("FUN_08094d80");
int FUN_08095d80(void *, struct rlist **) __asm__("FUN_08095d80");
int FUN_08095e80(void *, int) __asm__("FUN_08095e80");

int FUN_08095300(struct rfilter *f)
{
    long long media, clk;
    int err;
    struct rdesc *d;

    err = FUN_08094d80(f, &media, &clk);
    if (err)
        return err;
    media -= f->priv->off;
    pthread_mutex_lock(&f->priv->mutex);
    err = FUN_08095d80(f->priv->rq, &f->priv->list);
    if (err) {
        pthread_mutex_unlock(&f->priv->mutex);
        return err;
    }
    f->priv->list->d->f0 = 0;
    f->priv->list->d->off = f->priv->off + (int)media;
    f->priv->list->d->f16 = f->in->format;
    f->priv->list->d->t = clk;
    f->priv->list->cnt = 1;
    f->priv->pending = 0;
    pthread_mutex_unlock(&f->priv->mutex);
    err = FUN_08095e80(f->priv->rq, 0);
    if (err)
        return err;
    f->priv->mode = 0;
    return 0;
}

int FUN_08095400(struct rchan *ch, struct rlist **out, struct rlist *l)
{
    struct rfilter *f = ch->filter;
    struct rpriv *p;
    int err;
    int off, v;
    long long t;

    pthread_mutex_lock(&f->priv->mutex);
    if (!l)
        goto done;
    if (l != f->priv->list) {
        *out = f->priv->list;
        pthread_mutex_unlock(&f->priv->mutex);
        AoLog(3, s_082a4944);
        return 0;
    }
    err = FUN_08095d80(f->priv->rq, &f->priv->list);
    if (err) {
        pthread_mutex_unlock(&f->priv->mutex);
        return err;
    }
    p = f->priv;
    if (p->mode == 0x400) {
        if (p->pending) {
            off = p->ppos;
            t = p->ptime;
            p->pending = 0;
        } else {
            off = l->d->off;
            t = l->d->t;
        }
        f->priv->list->d->f0 = 0;
        f->priv->list->d->off = v = off - (f->priv->skip + f->priv->base);
        if (v <= f->priv->off) {
            f->priv->list->d->off = f->priv->off;
            f->priv->list->d->f16 = -1;
            f->priv->list->d->t = 0;
        } else {
            f->priv->list->d->f16 = f->priv->base;
            f->priv->list->d->t = t - (f->priv->t56 + f->priv->t48);
        }
    } else if (p->mode == 0x200) {
        if (p->pending) {
            off = p->ppos;
            t = p->ptime;
            p->pending = 0;
        } else {
            off = l->d[l->cnt - 1].off + l->d[l->cnt - 1].f16;
            t = l->d[l->cnt - 1].t + p->t48;
        }
        f->priv->list->d->f0 = 0;
        f->priv->list->d->off = off + f->priv->skip;
        f->priv->list->d->t = t + f->priv->t56;
        f->priv->list->d->f16 = f->priv->base;
    } else
        goto bad;
    f->priv->list->cnt = 1;
    goto done;
bad:
    pthread_mutex_unlock(&p->mutex);
    return 0xfb9;
done:
    *out = f->priv->list;
    pthread_mutex_unlock(&f->priv->mutex);
    return 0;
}

int FUN_08095640(struct rfilter *f, long long pos, int flags)
{
    long long t;
    int err;

    if (!f || pos < 0 || flags)
        return 22;
    pos -= f->priv->off;
    if (pos < 0)
        pos = 0;
    pos = pos / f->priv->chunk * f->priv->chunk + f->priv->off;
    err = FUN_08094c80(f, pos, &t);
    if (err)
        return err;
    pthread_mutex_lock(&f->priv->mutex);
    if (f->priv->mode) {
        f->priv->pending = 1;
        f->priv->ppos = pos;
        f->priv->ptime = t;
        pthread_mutex_unlock(&f->priv->mutex);
        return 0;
    }
    err = FUN_08095d80(f->priv->rq, &f->priv->list);
    if (err) {
        pthread_mutex_unlock(&f->priv->mutex);
        return err;
    }
    f->priv->list->d->f0 = 0;
    f->priv->list->d->off = pos;
    f->priv->list->d->f16 = f->in->format;
    f->priv->list->d->t = t;
    f->priv->list->cnt = 1;
    pthread_mutex_unlock(&f->priv->mutex);
    err = FUN_08095e80(f->priv->rq, 0);
    if (err)
        return err;
    return 0;
}
