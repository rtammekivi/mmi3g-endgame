/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: calloc=0x08045510 pthread_mutex_init=0x08045d14 pthread_cond_init=0x0804581c pthread_mutex_destroy=0x08045c3c free=0x08045e64 pthread_cond_destroy=0x08045cb4 mmap=0x08045438 munmap=0x08045108 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c pthread_cond_wait=0x08045c54 pthread_cond_signal=0x08045024 atomic_add=0x08045264 atomic_sub=0x08045a2c */
struct mm_alloc;

struct mm_mbuf {
    struct mm_alloc *alloc;
    struct mm_mdesc *desc;
    int ref;
};

struct mm_mdesc {
    struct mm_mbuf *buf;
    void *ptr;
    int len;
    struct mm_mdesc *next;
    struct mm_mdesc *prev;
};

struct mm_alloc {
    int nbufs;
    int size;
    int mutex[2];
    int cond[2];
    void *ch;
    struct mm_mbuf *bufs;
    struct mm_mdesc *descs;
    struct mm_mdesc *free;
    struct mm_mdesc *used;
};

struct mm_alloc_cfg {
    int size;
    int nbufs;
    int pad;
    int prot;
    int flags;
    int fd;
    void *addr;
};

struct mm_channel {
    char pad[0x478];
    struct {
        struct mm_alloc *ptr;
    } *buf;
};

void *calloc(unsigned n, unsigned s);
void free(void *p);
int pthread_mutex_init(void *m, void *a);
int pthread_mutex_destroy(void *m);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int pthread_cond_init(void *c, void *a);
int pthread_cond_destroy(void *c);
int pthread_cond_wait(void *c, void *m);
int pthread_cond_signal(void *c);
void *mmap(void *addr, unsigned len, int prot, int flags, int fd, long off);
int munmap(void *addr, unsigned len);
void atomic_add(volatile unsigned *p, unsigned v);
void atomic_sub(volatile unsigned *p, unsigned v);

int mm_alloc_release(struct mm_mdesc *d) __asm__("FUN_080887a0");

int mm_alloc_create(struct mm_alloc **out, struct mm_channel *ch, struct mm_alloc_cfg *cfg) __asm__("FUN_08088320");
int mm_alloc_destroy(struct mm_alloc *a) __asm__("FUN_080885a0");
int mm_alloc_info(struct mm_alloc *a, int *nbufs, int *size) __asm__("FUN_080886a0");
int mm_alloc_get(struct mm_alloc *a, struct mm_mdesc **out, int nonblock) __asm__("FUN_080886e0");
int mm_alloc_ref(struct mm_mdesc *d) __asm__("FUN_08088880");
int mm_alloc_unref(struct mm_mdesc *d) __asm__("FUN_080888c0");

int mm_alloc_create(struct mm_alloc **out, struct mm_channel *ch, struct mm_alloc_cfg *cfg)
{
    struct mm_alloc *a;
    struct mm_mdesc *descs;
    int r, i, fd;

    if (out == 0 || ch == 0 || ch->buf == 0 || cfg == 0)
        return 22;
    if (ch->buf->ptr != 0)
        return 16;
    if (cfg->nbufs <= 0 || cfg->size <= 0)
        return 37;
    *out = 0;
    a = calloc(1, 44);
    if (a == 0)
        return 12;
    if ((r = pthread_mutex_init(&a->mutex, 0) != 0)) {
        free(a);
        return r;
    }
    if ((r = pthread_cond_init(&a->cond, 0) != 0)) {
        pthread_mutex_destroy(&a->mutex);
        free(a);
        return r;
    }
    a->nbufs = cfg->nbufs;
    a->size = cfg->size;
    a->ch = ch;
    if ((a->descs = calloc(a->nbufs, 20)) == 0 || (a->bufs = calloc(a->nbufs, 12)) == 0) {
        pthread_mutex_destroy(&a->mutex);
        pthread_cond_destroy(&a->cond);
        free(a->descs);
        free(a->bufs);
        free(a);
        return 12;
    }
    descs = a->descs;
    fd = cfg->fd;
    if (fd == 0)
        fd = -1;
    for (i = 0; i < a->nbufs; i++) {
        void **p = &descs[i].ptr;
        *p = mmap(cfg->addr, cfg->size, cfg->prot, cfg->flags, fd, 0);
        if (*p == (void *)-1) {
            for (; descs; descs = descs->next)
                munmap(descs->ptr, descs->len);
            pthread_mutex_destroy(&a->mutex);
            pthread_cond_destroy(&a->cond);
            free(a->descs);
            free(a->bufs);
            free(a);
            return 12;
        }
        ((int *)p)[1] = a->size;
        descs[i].buf = &a->bufs[i];
        descs[i].buf->alloc = a;
        descs[i].buf->desc = &descs[i];
        descs[i].buf->ref = 0;
        if (i + 1 < a->nbufs)
            descs[i].next = &descs[i + 1];
        if (i)
            descs[i].prev = &descs[i - 1];
    }
    a->free = a->descs;
    ch->buf->ptr = a;
    *out = a;
    return 0;
}

int mm_alloc_destroy(struct mm_alloc *a)
{
    struct mm_mdesc *f, *u;
    int n, i;

    if (a) {
        f = a->free;
        u = a->used;
        n = 0;
        for (; f; f = f->next) {
            n++;
            munmap(f->ptr, f->len);
            f->ptr = 0;
        }
        for (; u; u = u->next) {
            n++;
            munmap(u->ptr, u->len);
            u->ptr = 0;
        }
        if (n != a->nbufs) {
            for (i = 0; i < a->nbufs; i++)
                if (a->descs[i].ptr)
                    munmap(a->descs[i].ptr, a->descs[i].len);
        }
        pthread_mutex_destroy(&a->mutex);
        pthread_cond_destroy(&a->cond);
        free(a->descs);
        free(a->bufs);
        free(a);
    }
    return 0;
}

int mm_alloc_info(struct mm_alloc *a, int *nbufs, int *size)
{
    if (a == 0 || nbufs == 0 || size == 0)
        return 22;
    *nbufs = a->nbufs;
    *size = a->size;
    return 0;
}

int mm_alloc_get(struct mm_alloc *a, struct mm_mdesc **out, int nonblock)
{
    struct mm_mdesc *d;

    if (a == 0 || out == 0)
        return 22;
    if (a->free == 0 && nonblock)
        return 11;
    pthread_mutex_lock(&a->mutex);
    while (a->free == 0)
        pthread_cond_wait(&a->cond, &a->mutex);
    *out = a->free;
    d = a->free;
    a->free = d->next;
    if (a->free)
        a->free->prev = 0;
    d->next = a->used;
    d->prev = 0;
    if (a->used)
        a->used->prev = d;
    a->used = d;
    (*out)->buf->ref = 1;
    pthread_mutex_unlock(&a->mutex);
    return 0;
}
