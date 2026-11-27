/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: strcmp=0x08045a50 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c strlen=0x08045d20 memcmp=0x08045828 AoGetInterface=0x08045c84 */
struct pparam {
    const char *name;
    const char *desc;
    int off;
    int *range;
    unsigned flags;
};

struct pslot {
    const char *name;
    const char *desc;
    int *val;
    int *range;
    unsigned flags;
};

struct pparams {
    struct pslot p[4];
};

struct ppriv {
    char pad0[24];
    int mutex[2];
    char pad1[124 - 32];
    int stop;
    char pad2[176 - 128];
    struct pparams *params;
};

struct pfilter {
    int type;
    int f4;
    int f8;
    int f12;
    struct ppriv *priv;
};

struct pgraph {
    char pad0[16];
    void *clock;
    void *ops;
    void *ops2;
    char pad1[88 - 28];
    int err;
    char pad2[96 - 92];
    char **strs;
};

struct pmime {
    const char *name;
    const char *desc;
    const char *type;
};

struct pbuf {
    char pad0[48];
    void *data;
};

struct pchan {
    char pad0[12];
    unsigned flags;
    char pad1[0x478 - 16];
    struct pbuf *buf;
};

int strcmp(const char *, const char *);
unsigned strlen(const char *);
int memcmp(const void *, const void *, unsigned);
int pthread_mutex_lock(void *);
int pthread_mutex_unlock(void *);
void *AoGetInterface(void *, const char *, int, int);
extern struct pparam mpa_param_tab[] __asm__("d_082a42f8");
extern struct pmime mpa_mime_tab[] __asm__("d_082a4988");

struct pparams *FUN_080957e0(struct pfilter *f)
{
    if (f && f->type == 2)
        return f->priv->params;
    return 0;
}

int FUN_08095820(struct pfilter *f, const char *name, int *val)
{
    unsigned i;
    struct pslot *s;

    if (name && f && f->type == 2) {
        s = f->priv->params->p;
        for (i = 0; i < 4; i++) {
            if (!strcmp(mpa_param_tab[i].name, name) && (mpa_param_tab[i].flags & 0x20000000)) {
                if ((mpa_param_tab[i].flags & 0xff) == 1) {
                    int v = *val;
                    int *r = mpa_param_tab[i].range;
                    if (v < r[0])
                        v = r[0];
                    if (v > r[1])
                        v = r[1];
                    *s[i].val = v;
                }
                return 0;
            }
        }
    }
    return 22;
}

int FUN_08095900(const char *name)
{
    int i;

    for (i = 0; mpa_mime_tab[i].name; i++)
        if (!strcmp(mpa_mime_tab[i].name, name))
            return 80;
    return 0;
}

int FUN_08095960(struct pfilter *f)
{
    pthread_mutex_lock(&f->priv->mutex);
    f->priv->stop = 1;
    pthread_mutex_unlock(&f->priv->mutex);
    return 0;
}

int FUN_080959a0(struct pgraph *g, void **clock, void **ops)
{
    if (!g || !g->clock || !clock || !ops)
        return 22;
    if (g->ops)
        *ops = g->ops;
    else if (g->ops2)
        *ops = g->ops2;
    else
        return 22;
    *clock = g->clock;
    return 0;
}

int FUN_080959e0(struct pgraph *g, int *err)
{
    if (!g || !err)
        return 22;
    *err = g->err;
    return 0;
}

const char *FUN_08095a20(struct pgraph *g, const char *key)
{
    char **p;
    char *s;
    int len;

    if (g && key && (p = g->strs)) {
        len = strlen(key) + 1;
        for (s = *p++; s; s = *p++)
            if (!memcmp(s, key, len))
                return s + len;
    }
    return 0;
}

int FUN_08095aa0(struct pchan *ch, void **out)
{
    struct pbuf *b;
    void *d;

    if (!ch || !(b = ch->buf) || !out)
        return 22;
    if (!(ch->flags & 16) || !(d = b->data))
        return 0xfa1;
    *out = d;
    return 0;
}

void *FUN_08095b00(void *aoi, const char *name, int version, int flags)
{
    if (!aoi || !name)
        return 0;
    return AoGetInterface(aoi, name, version, flags);
}
