/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms:pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
struct stream_ops {
    void *f0;
    void *f4;
    void *f8;
    void *f12;
    void *f16;
    void *f20;
    long long (*size)(void *h);
};

struct stream {
    char *name;
    const struct stream_ops *ops;
    void *ctrl;
    void *handle;
};

struct sr_ops {
    int (*get)(void *h);
    int (*set)();
};

struct src_ops {
    void *f0;
    void *f4;
    int (*open)(void *x, int *a, int *b);
};

struct sr_priv {
    struct stream *s;
    const struct sr_ops *ops;
    int f8;
    void *x;
    const struct src_ops *src;
    int f20;
    int m24[2];
    int m32[2];
    int f40;
    int f44;
    int f48;
    int f52;
    int f56;
    int f60;
    long long size;
    int f72;
    int f76[7];
    int f104;
    int f108;
    int f112;
    int f116;
    int f120;
};

struct sr_link {
    void *a;
    struct sr_priv *p;
};

struct sr_chan {
    int f0;
    int f4;
    int type;
    int flags;
    char pad[0x458 - 16];
    int f458;
    char pad2[0x470 - 0x45c];
    void *filter;
    int f474;
    int f478;
    struct sr_link link;
};

struct sr_obj {
    int type;
    int f4;
    int f8;
    struct sr_chan *ch;
};

extern const char s_retry[] __asm__("s_082a3bd8");

int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int FUN_08095f00(void *p, int v, int n) __asm__("FUN_08095f00");
int FUN_0808dea0(struct sr_chan *ch, long long ab, int c, long long pos) __asm__("FUN_0808dea0");

int FUN_0808eea0(struct sr_chan *ch, const struct src_ops *src, void *x)
{
    int v[3];
    int flags;
    struct sr_link *l;
    struct stream *s;
    struct sr_priv *p;
    long long sz;
    const struct sr_ops *ops;
    int err;

    if (ch == 0 || ch->filter == 0 || src == 0 || x == 0)
        return 22;
    flags = ch->flags;
    if (!(flags & 1))
        return 0xfae;
    if (!(flags & 8))
        return 0xfb1;
    l = &ch->link;
    s = l->p->s;
    if (s) {
        sz = s->ops->size(s->handle);
        if (sz >= 0)
            l->p->size = sz;
        p = l->p;
        ops = p->ops;
        if (ops) {
            v[0] = 1;
            ops->set(p->s->handle, s_retry, v);
        }
    }
    l = &ch->link;
    l->p->src = src;
    l->p->x = x;
    err = src->open(x, &v[1], &v[2]);
    if (err)
        return err;
    return FUN_08095f00(&l->p->f8, v[1], 50);
}

int FUN_0808ef80(struct sr_obj *o, int v)
{
    struct sr_link *l;

    if (o == 0)
        return 22;
    l = &o->ch->link;
    pthread_mutex_lock(l->p->m24);
    l->p->f44 = 1;
    l->p->f40 = v;
    pthread_mutex_unlock(l->p->m24);
    return 0;
}

int FUN_0808efe0(struct sr_obj *o, int v)
{
    struct sr_link *l;

    if (o == 0)
        return 22;
    l = &o->ch->link;
    pthread_mutex_lock(l->p->m24);
    l->p->f20 = v;
    pthread_mutex_unlock(l->p->m24);
    return 0;
}

int FUN_0808f040(struct sr_obj *o)
{
    int v = o->ch->f458;

    if (!(v & 12))
        v = 2;
    return v;
}

int FUN_0808f060(struct sr_obj *o, long long ab, long long pos)
{
    struct sr_chan *ch = o->ch;
    struct sr_link *l;
    int err;

    if (pos == -1)
        return 0;
    l = &ch->link;
    pthread_mutex_lock(l->p->m24);
    err = FUN_0808dea0(ch, ab, 0, pos);
    if (err == 0) {
        l->p->f48 = err;
        l->p->f52 = err;
        l->p->f56 = 1;
    }
    pthread_mutex_unlock(l->p->m24);
    return err;
}
