/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 */
typedef int __attribute__((may_alias)) au_aint;
struct au_obj;
struct au_vt {
    void *f[5];
    long long (*now)(struct au_obj *);
    void *f2[2];
    int (*start)(struct au_obj *, int, int, long long);
    void *f3[20];
    int (*flush)(struct au_obj *);
};
struct au_sub {
    char pad[24];
    long long base;
    long long t;
};
struct au_lst_vt {
    void *f[2];
    void (*set_rate)(void *, float);
};
struct au_lst_obj {
    struct au_lst_vt *vt;
};
struct au_link {
    struct au_link *next;
    struct au_link *prev;
};
struct au_node {
    struct au_link link;
    struct au_lst_obj *obj;
};
struct au_obj {
    struct au_vt *vt;
    char pad[76];
    char lock[16];
    int flushing;
    char pad1[24];
    struct au_sub sub;
    char pad2[48];
    struct au_node *list;
    float rate;
    float dir;
};
struct au_guard {
    char c[8];
} __attribute__((aligned(4)));
struct au_it {
    struct au_link *n;
};

void f_08165640(struct au_guard *g, void *lock) __asm__("FUN_08165640");
void f_08165740(struct au_guard *g) __asm__("FUN_08165740");

int f_080b3680(struct au_obj *self, int a, int b, long long d) __asm__("FUN_080b3680");
int f_080b36c0(struct au_obj *self, float r) __asm__("FUN_080b36c0");
int f_080b3840(struct au_obj *self, float *out) __asm__("FUN_080b3840");

static inline void au_begin(struct au_it *it, struct au_node **l)
{
    it->n = (*l)->link.next;
}

static inline void au_end(struct au_it *it, struct au_node **l)
{
    it->n = (struct au_link *)*l;
}

static inline int au_ne(const struct au_it *a, const struct au_it *b)
{
    return a->n != b->n;
}

static inline struct au_lst_obj *au_deref(const struct au_it *it)
{
    return ((struct au_node *)*(struct au_link *volatile *)&it->n)->obj;
}

static inline void au_next(struct au_it *it)
{
    it->n = it->n->next;
}

int f_080b3680(struct au_obj *self, int a, int b, long long d)
{
    *(au_aint *)&self->flushing = 0;
    self->vt->start(self, a, b, d);
    return 0;
}

int f_080b36c0(struct au_obj *self, float r)
{
    long long t;

    if (r == self->rate)
        return 1;
    t = self->vt->now(self);
    {
        struct au_guard g;
        long long b;
        f_08165640(&g, self->lock);
        b = self->sub.base + (long long)((double)(t - self->sub.t) * self->rate);
        self->sub.t = t;
        self->sub.base = b;
        f_08165740(&g);
    }
    if (self->rate * r < 0.0) {
        self->vt->flush(self);
        self->flushing = 0;
    }
    self->rate = r;
    if (r != 0.0)
        self->dir = r;
    {
        struct au_it it;
        struct au_it end;
        for (au_begin(&it, &self->list), au_end(&end, &self->list); au_ne(&it, &end);
             au_next(&it), au_end(&end, &self->list)) {
            struct au_lst_obj *o = au_deref(&it);
            o->vt->set_rate(o, r);
        }
        __asm__("" : : "m"(it), "m"(end));
    }
    return 0;
}

int f_080b3840(struct au_obj *self, float *out)
{
    *out = self->rate;
    return 0;
}
