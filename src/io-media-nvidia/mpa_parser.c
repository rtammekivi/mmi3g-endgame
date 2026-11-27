/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: calloc=0x08045510 strdup=0x080458d0 sprintf=0x08045aec malloc=0x08045300 pthread_mutex_init=0x08045d14 pthread_mutex_destroy=0x08045c3c free=0x08045e64 getenv=0x08045198 atoi=0x08045ca8 AoLog=0x080453f0 */
typedef struct { int a, b; } mutex_t;

struct mpa_param {
    const char *name;
    const char *desc;
    int off;
    void *def;
    int flags;
};

struct mpa_params {
    struct mpa_param p[5];
};

struct mpa_priv {
    int pad0[4];
    mutex_t m1;
    mutex_t m2;
    char pad1[120];
    void *thread;
    void *buf;
    char pad2[8];
    int size;
    char pad3[4];
    struct mpa_params *params;
    char pad4[4];
};

struct mpa_chan {
    int kind;
    char *name;
    int type;
    int flags;
    int fmt;
    char pad[0x45c];
    void *filter;
    char pad2[0x14];
};

struct mpa_filter {
    int type;
    char *name;
    struct mpa_chan *in;
    struct mpa_chan *out;
    struct mpa_priv *priv;
    int pad[2];
};

struct xing {
    int id;
    int layer;
    int mode;
    int rate;
    int pad;
    int flags;
    int frames;
    int bytes;
    int quality;
    int info;
    unsigned char toc[100];
};

void *calloc(unsigned n, unsigned size);
void *malloc(unsigned size);
char *strdup(const char *s);
int sprintf(char *buf, const char *fmt, ...);
void free(void *p);
int pthread_mutex_init(mutex_t *m, void *attr);
int pthread_mutex_destroy(mutex_t *m);
char *getenv(const char *name);
int atoi(const char *s);
int AoLog(int level, const char *fmt, ...);

unsigned get_be32(const unsigned char *p) __asm__("FUN_0808f580");
void mpa_thread_stop(void *t) __asm__("FUN_080908c0");

extern const int mpa_rates[4] __asm__("d_082a4554");
extern const struct mpa_params mpa_param_template __asm__("d_082a42f8");
extern int mpa_count __asm__("d_082c4d58");
extern const char str_parser[] __asm__("s_082a4564");
extern const char str_in[] __asm__("s_082a4574");
extern const char str_out[] __asm__("s_082a4580");
extern const char str_scansize[] __asm__("s_082a4594");
extern const char str_scansize_small[] __asm__("s_082a45a4");

int FUN_0808f8c0(struct xing *x, const unsigned char *h, int size)
{
    int m25 = 0;
    int sri, sr, i;

    if (h[0] == 0xff)
        m25 = (h[1] & 0xf0) == 0xe0;
    x->flags = 0;
    if (size <= 149)
        goto fail;
    x->id = (h[1] >> 3) & 1;
    x->layer = 3 - ((h[1] & 6) >> 1);
    x->mode = (h[3] & 0xc0) >> 6;
    sri = (h[2] >> 2) & 3;
    if (x->id)
        h += x->mode != 3 ? 36 : 21;
    else
        h += x->mode != 3 ? 21 : 13;
    if (h[0] == 'X' && h[1] == 'i' && h[2] == 'n' && h[3] == 'g')
        goto found;
    if (h[0] != 'I' || h[1] != 'n' || h[2] != 'f' || h[3] != 'o') {
fail:
        return 0;
    }
    x->info = 1;
found:
    h += 4;
    sr = mpa_rates[sri];
    x->rate = sr;
    if (!x->id) {
        if (m25)
            x->rate = sr >> 2;
        else
            x->rate = sr >> 1;
    }
    x->flags = get_be32(h);
    h += 4;
    if (x->flags & 1) {
        x->frames = get_be32(h);
        h += 4;
    }
    if (x->flags & 2) {
        x->bytes = get_be32(h);
        h += 4;
    }
    if (x->flags & 4) {
        for (i = 0; i < 100; i++)
            x->toc[i] = h[i];
        h += 100;
    }
    x->quality = -1;
    if (x->flags & 8)
        x->quality = get_be32(h);
    return 1;
}

int FUN_0808fa60(struct mpa_filter *f)
{
    if (!f)
        return 22;
    if (f->priv) {
        if (f->priv->thread) {
            mpa_thread_stop(f->priv->thread);
            f->priv->thread = 0;
        }
        if (f->priv->buf)
            free(f->priv->buf);
        if (f->priv->params)
            free(f->priv->params);
        pthread_mutex_destroy(&f->priv->m1);
        pthread_mutex_destroy(&f->priv->m2);
        free(f->priv);
    }
    if (f->in) {
        if (f->in->name)
            free(f->in->name);
        free(f->in);
    }
    if (f->out) {
        if (f->out->name)
            free(f->out->name);
        free(f->out);
    }
    if (f->name)
        free(f->name);
    free(f);
    return 0;
}

struct mpa_filter *FUN_0808fb40(void)
{
    char buf[32];
    struct mpa_filter *f;
    struct mpa_param *p;

    f = calloc(1, sizeof *f);
    if (!f)
        return 0;
    sprintf(buf, str_parser, mpa_count++);
    f->name = strdup(buf);
    if (!f->name)
        goto fail;
    f->type = 2;
    f->priv = calloc(1, sizeof *f->priv);
    if (!f->priv)
        goto fail;
    if (!(f->priv->params = malloc(sizeof *f->priv->params)))
        goto fail;
    *f->priv->params = mpa_param_template;
    for (p = f->priv->params->p; p->name; p++)
        p->off = (int)f->priv + p->off;
    f->in = calloc(1, sizeof *f->in);
    if (!f->in)
        goto fail;
    if (!(f->in->name = strdup(str_in)))
        goto fail;
    f->in->kind = 4;
    f->in->filter = f;
    f->in->flags |= 16;
    f->in->type = 1;
    f->in->fmt = 0x80000004;
    f->out = calloc(1, sizeof *f->out);
    if (!f->out)
        goto fail;
    if (!(f->out->name = strdup(str_out)))
        goto fail;
    if (pthread_mutex_init(&f->priv->m2, 0))
        goto fail;
    if (pthread_mutex_init(&f->priv->m1, 0))
        goto fail;
    f->out->kind = 4;
    f->out->filter = f;
    f->out->type = 2;
    f->out->fmt = 4;
    f->priv->size = 400;
    return f;
fail:
    FUN_0808fa60(f);
    return 0;
}

int FUN_0808fd00(void)
{
    int n = 0x2000;
    char *s = getenv(str_scansize);

    if (s) {
        n = (atoi(s) + 7) & ~3;
        if (n <= 0x7ff) {
            n = 0x800;
            AoLog(3, str_scansize_small, n);
        }
    }
    return n;
}
