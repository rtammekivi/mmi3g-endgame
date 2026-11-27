/* asmtree-cflags: -O0 -fomit-frame-pointer -nopad */
/* asmtree-syms: _ZdaPv=0x08045984 _Znaj=0x08044fdc memcpy=0x0804524c pthread_mutex_init=0x08045d14 pthread_cond_init=0x0804581c pthread_mutex_destroy=0x08045c3c pthread_cond_destroy=0x08045cb4 */
struct nv_handle {
    char *p;
};

struct nv_props {
    int x0;
    int x4;
    float x8;
    float xc;
    int x10;
    int x14;
    int size;
    struct nv_handle buf;
    int x20;
};

struct nv_sync {
    int x0;
    char mutex[8];
    char cond[8];
};

struct nv_triple {
    int a;
    int b;
    int c;
};

extern const char str_mutex[] __asm__("s_0829b9d8");
extern const char graphs_file[] __asm__("s_0829b9e0");

extern "C" {
void *_Znaj(unsigned n);
void _ZdaPv(void *p);
void *memcpy(void *d, const void *s, unsigned n);
int pthread_mutex_init(void *m, const void *a);
int pthread_cond_init(void *c, const void *a);
int pthread_mutex_destroy(void *m);
int pthread_cond_destroy(void *c);
}
void nv_buf_free(struct nv_handle *h) __asm__("FUN_0804fb24");
int mutex_lock_dbg(void *m, const char *name, const char *file, int line) __asm__("FUN_08062710");
int mutex_unlock_dbg(void *m, const char *name) __asm__("FUN_08062830");

struct nv_props *nv_props_assign(struct nv_props *d, const struct nv_props *s) __asm__("FUN_08063388");
char *nv_buf_assign(struct nv_handle *h, char *v) __asm__("FUN_08063464");
char *nv_buf_get(const struct nv_handle *h) __asm__("FUN_080634a0");
void nv_sync_init(struct nv_sync *s) __asm__("FUN_080634b0");
void nv_sync_fini(struct nv_sync *s) __asm__("FUN_08063508");
void nv_alloc_ctor(void *a) __asm__("FUN_08063550");
void nv_alloc_dtor(void *a) __asm__("FUN_0806355a");
void nv_triple_ctor(struct nv_triple *t, void *a) __asm__("FUN_08063564");
void nv_triple_base_ctor(struct nv_triple *t, void *a) __asm__("FUN_08063584");
void nv_triple_impl_ctor(struct nv_triple *t, void *a) __asm__("FUN_080635a4");

struct nv_props *nv_props_assign(struct nv_props *d, const struct nv_props *s)
{
    d->x0 = s->x0;
    d->x4 = s->x4;
    d->x8 = s->x8;
    d->xc = s->xc;
    d->x10 = s->x10;
    d->x14 = s->x14;
    d->size = s->size;
    d->x20 = s->x20;
    nv_buf_free(&d->buf);
    if (d->size) {
        nv_buf_assign(&d->buf, (char *)_Znaj(d->size));
        memcpy(nv_buf_get(&d->buf), nv_buf_get(&s->buf), d->size);
    }
    return d;
}

char *nv_buf_assign(struct nv_handle *h, char *v)
{
    if (v != h->p) {
        if (h->p)
            _ZdaPv(h->p);
        h->p = v;
    }
    return h->p;
}

char *nv_buf_get(const struct nv_handle *h)
{
    return h->p;
}

void nv_sync_init(struct nv_sync *s)
{
    pthread_mutex_init(s->mutex, 0);
    pthread_cond_init(s->cond, 0);
    mutex_lock_dbg(s->mutex, str_mutex, graphs_file, 374);
}

void nv_sync_fini(struct nv_sync *s)
{
    mutex_unlock_dbg(s->mutex, str_mutex);
    pthread_cond_destroy(s->cond);
    pthread_mutex_destroy(s->mutex);
}

void nv_alloc_ctor(void *a)
{
}

void nv_alloc_dtor(void *a)
{
}

void nv_triple_ctor(struct nv_triple *t, void *a)
{
    nv_triple_base_ctor(t, a);
}

void nv_triple_base_ctor(struct nv_triple *t, void *a)
{
    nv_triple_impl_ctor(t, a);
}

void nv_triple_impl_ctor(struct nv_triple *t, void *a)
{
    t->a = 0;
    t->b = 0;
    t->c = 0;
}
