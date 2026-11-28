/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 */
struct fk_listener {
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual int notify(int id, int ev);
};

struct fk_lst_obj {
    virtual void f0();
    virtual void f1();
    virtual void set_rate(float r);
};

struct fk_link {
    fk_link *next;
    fk_link *prev;
};

struct fk_node {
    fk_link link;
    fk_lst_obj *obj;
};

struct fk_it {
    fk_link *n;
};

struct fk_guard {
    char c[8];
} __attribute__((aligned(4)));

struct fk_sub {
    char pad[24];
    long long base;
    long long t;
};

struct fk_player;
struct fk_src;

void fk_lock(fk_guard *g, void *lock) __asm__("FUN_08165640");
void fk_unlock(fk_guard *g) __asm__("FUN_08165740");
int fk_base_flush(fk_src *s) __asm__("FUN_080b3560");
int fk_player_set_rate(fk_player *p, float r) __asm__("FUN_08226420");

struct fk_src {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual long long now();
    char pad[76];
    char lock[16];
    int flushing;
    char pad1[24];
    fk_sub sub;
    char pad2[48];
    fk_node *list;
    float rate;
    float dir;
    char pad3[20];
    fk_player *player;
    fk_listener *listener;
    int id;
    int started;
    void notify(int ev)
    {
        if (listener && id != -1)
            listener->notify(id, ev);
    }
};

static inline void fk_begin(fk_it *it, fk_node **l)
{
    it->n = (*l)->link.next;
}

static inline void fk_end(fk_it *it, fk_node **l)
{
    it->n = (fk_link *)*l;
}

static inline int fk_ne(const fk_it *a, const fk_it *b)
{
    return a->n != b->n;
}

static inline fk_lst_obj *fk_deref(const fk_it *it)
{
    return ((fk_node *)*(fk_link *volatile *)&it->n)->obj;
}

static inline void fk_next(fk_it *it)
{
    it->n = it->n->next;
}

int fk_src_set_rate(fk_src *s, float r) __asm__("FUN_08179780");
int fk_src_set_rate(fk_src *s, float r)
{
    long long t;

    s->notify(4);
    if (r == s->rate)
        return 1;
    t = s->now();
    {
        fk_guard g;
        long long b;
        fk_lock(&g, s->lock);
        b = s->sub.base + (long long)((double)(t - s->sub.t) * s->rate);
        s->sub.t = t;
        s->sub.base = b;
        fk_unlock(&g);
    }
    if (s->rate * r < 0.0) {
        fk_base_flush(s);
        s->flushing = 0;
    }
    s->rate = r;
    if (r != 0.0)
        s->dir = r;
    {
        fk_it it;
        fk_it end;
        for (fk_begin(&it, &s->list), fk_end(&end, &s->list); fk_ne(&it, &end);
             fk_next(&it), fk_end(&end, &s->list)) {
            fk_lst_obj *o = fk_deref(&it);
            o->set_rate(r);
        }
        __asm__("" : : "m"(it), "m"(end));
    }
    if (!s->player)
        return 0x8000000a;
    return fk_player_set_rate(s->player, r);
}
