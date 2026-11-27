/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: malloc=0x08045300 calloc=0x08045510 free=0x08045e64 strcmp=0x08045a50 strtol=0x080454bc */
void *malloc(unsigned);
void *calloc(unsigned, unsigned);
void free(void *);
int strcmp(const char *, const char *);
long strtol(const char *, char **, int);

struct strm_ops {
    int pad0[2];
    long long (*read)(void *, void *, long long);
    int pad1[4];
    long long (*size)(void *);
};

struct strm {
    int f0;
    struct strm_ops *ops;
    int f8;
    void *h;
};

struct meta {
    int pad[2];
    void *buf;
    const char *name[100];
    int v1[100];
    int v2[100];
    int v3[100];
    char pad1[400];
    int count;
};

struct mpa_state {
    char pad[152];
    void *meta;
    char pad1[24];
    int f180;
};

struct mpa_filter {
    int pad[4];
    struct mpa_state *st;
    int f20;
    void *graph;
};

struct scan {
    int size;
    int len;
    int f8;
    void *buf;
    int f16;
    int f20;
    long long total;
    struct meta *meta;
    int f36;
};

int FUN_0808fd00(void) __asm__("FUN_0808fd00");
int FUN_0808fd80(struct strm *, int) __asm__("FUN_0808fd80");
void FUN_08092d00(struct strm *, struct scan *, int, int) __asm__("FUN_08092d00");
const char *FUN_08095a20(void *, const char *) __asm__("FUN_08095a20");
extern const char s_quick_scan[] __asm__("s_082a48ac");

struct meta *FUN_08093240(struct strm *st)
{
    struct scan s = { 0 };
    int n = FUN_0808fd00();
    int r;

    if (!FUN_0808fd80(st, n))
        return 0;
    s.size = n + 0x8b44;
    s.buf = malloc(s.size);
    if (!s.buf)
        return 0;
    s.meta = calloc(1, 0x7f0);
    if (!s.meta) {
        free(s.buf);
        return 0;
    }
    r = st->ops->read(st->h, s.buf, n + 0xb44);
    s.len = r;
    if (r <= 23) {
        free(s.buf);
        free(s.meta);
        return 0;
    }
    s.total = st->ops->size(st->h);
    if (s.total < 0)
        s.total = 0;
    FUN_08092d00(st, &s, n, 0);
    if (s.meta->buf != s.buf)
        free(s.buf);
    return s.meta;
}

int FUN_08093380(struct meta *m, const char *name, int n, int *o1, int *o2, int *o3)
{
    int i;

    for (i = 0; i < m->count; i++) {
        if (!strcmp(name, m->name[i])) {
            if (!n) {
                *o1 = m->v1[i];
                *o2 = m->v2[i];
                *o3 = m->v3[i];
                return 1;
            }
            n--;
        }
    }
    return 0;
}

int FUN_08093420(struct meta *m, int *idx, const char **name, int *o1, int *o2, int *o3)
{
    if (*idx >= m->count)
        return 0;
    *name = m->name[*idx];
    *o1 = m->v1[*idx];
    *o2 = m->v2[*idx];
    *o3 = m->v3[*idx];
    (*idx)++;
    return 1;
}

int FUN_080934a0(struct mpa_filter *f, void **out)
{
    void *m;

    if (!f || !out)
        return 22;
    m = f->st->meta;
    if (m) {
        *out = m;
        return 0;
    }
    return 0xfcc;
}

void FUN_080934e0(void)
{
}

int FUN_08093500(struct meta *m, const char *name, int n, int *o1, int *o2, int *o3)
{
    return FUN_08093380(m, name, n, o1, o2, o3);
}

int FUN_08093540(struct meta *m, int *idx, const char **name, int *o1, int *o2, int *o3)
{
    return FUN_08093420(m, idx, name, o1, o2, o3);
}

int FUN_08093580(void *m, int *type, int *idx)
{
    if (!*idx) {
        *type = 4;
        (*idx)++;
        return 0;
    }
    return -1;
}

void FUN_080935c0(struct mpa_filter *f, int v)
{
    f->st->f180 = v;
}

int FUN_080935e0(void)
{
    return 0;
}

int FUN_08093600(struct mpa_filter *f)
{
    const char *s = FUN_08095a20(f->graph, s_quick_scan);

    if (s && strtol(s, 0, 10) > 0)
        return 1;
    return 0;
}
