/* asmtree-cflags: -gcc=2.95 -O2 -fno-gcse */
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

int mm_alloc_release(struct mm_mdesc *d)
{
    struct mm_mbuf *b;
    struct mm_alloc *a;
    struct mm_mdesc *e;

    if (d == 0 || (b = d->buf) == 0 || (a = b->alloc) == 0)
        return 22;
    if (b->ref != 0 && b->ref <= 1) {
        e = b->desc;
        pthread_mutex_lock(&a->mutex);
        if (e->next)
            e->next->prev = e->prev;
        if (e->prev)
            e->prev->next = e->next;
        else if (e->next)
            a->used = e->next;
        else
            a->used = 0;
        e->next = a->free;
        e->prev = 0;
        if (a->free)
            a->free->prev = e;
        a->free = e;
        d->buf->ref = 0;
        pthread_cond_signal(&a->cond);
        pthread_mutex_unlock(&a->mutex);
    } else
        return 11;
    return 0;
}

int mm_alloc_ref(struct mm_mdesc *d)
{
    struct mm_mbuf *b;

    if (d == 0 || (b = d->buf) == 0 || b->alloc == 0)
        return 22;
    atomic_add((volatile unsigned *)&b->ref, 1);
    return 0;
}

int mm_alloc_unref(struct mm_mdesc *d)
{
    struct mm_mbuf *b;

    if (d == 0 || (b = d->buf) == 0 || b->alloc == 0)
        return 22;
    atomic_sub((volatile unsigned *)&b->ref, 1);
    return mm_alloc_release(d);
}
