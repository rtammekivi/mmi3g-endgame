/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoLog=0x080453f0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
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

extern const char s_badev[] __asm__("s_082a3bf0");

int AoLog(int level, const char *fmt, ...);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);

int FUN_0808f100(struct sr_obj *o)
{
    struct sr_priv *p = o->ch->link.p;

    pthread_mutex_lock(p->m32);
    p->f72 = 64;
    pthread_mutex_unlock(p->m32);
    return 0;
}

int FUN_0808f160(struct sr_obj *o)
{
    struct sr_priv *p = o->ch->link.p;

    pthread_mutex_lock(p->m32);
    p->f72 = 16;
    p->f60 = 16;
    pthread_mutex_unlock(p->m32);
    return 0;
}

int FUN_0808f1c0(struct sr_obj *o)
{
    struct sr_priv *p = o->ch->link.p;

    pthread_mutex_lock(p->m32);
    p->f72 = 64;
    pthread_mutex_unlock(p->m32);
    return 0;
}

int FUN_0808f220(struct sr_obj *o)
{
    struct sr_priv *p = o->ch->link.p;

    pthread_mutex_lock(p->m32);
    if (p->f72 == 64)
        p->f72 = 0x100;
    pthread_mutex_unlock(p->m32);
    return 0;
}

int FUN_0808f280(struct sr_obj *o)
{
    struct sr_priv *p = o->ch->link.p;
    int r;

    pthread_mutex_lock(p->m32);
    if (p->f60 == 4 && p->f72 == 0x100)
        r = 4;
    else
        r = p->f72;
    pthread_mutex_unlock(p->m32);
    return r;
}

int FUN_0808f2e0(struct sr_obj *o)
{
    struct sr_priv *p;
    struct stream *s;
    const struct sr_ops *ops;

    if (o && o->type == 2) {
        p = o->ch->link.p;
        s = p->s;
        if (s) {
            ops = p->ops;
            if (ops)
                return ops->get(s->handle);
        }
    }
    return 0;
}

int FUN_0808f340(struct sr_obj *o)
{
    struct sr_priv *p;
    struct stream *s;
    const struct sr_ops *ops;
    int r = 22;

    if (o && o->type == 2) {
        p = o->ch->link.p;
        s = p->s;
        if (s && (ops = p->ops) != 0)
            r = ops->set(s->handle);
        else
            r = 0xfc0;
    }
    return r;
}

int FUN_0808f3a0(void *o, int *ev, int *idx)
{
    switch (*idx) {
    case 0:
        *ev = 1;
        break;
    case 1:
        *ev = 6;
        break;
    case 2:
        *ev = 7;
        break;
    case 3:
        *ev = 8;
        break;
    default:
        return -1;
    }
    (*idx)++;
    return 0;
}

void FUN_0808f460(struct sr_obj *o, int v)
{
    o->ch->link.p->f104 = v;
}

int FUN_0808f480(struct sr_obj *o, int ev)
{
    struct sr_priv *p = o->ch->link.p;

    switch (ev) {
    case 1:
        p->f108 = p->f104;
        break;
    case 6:
        p->f112 = p->f104;
        break;
    case 7:
        p->f116 = p->f104;
        break;
    case 8:
        p->f120 = p->f104;
        break;
    default:
        AoLog(3, s_badev, ev);
        return -1;
    }
    return 0;
}
