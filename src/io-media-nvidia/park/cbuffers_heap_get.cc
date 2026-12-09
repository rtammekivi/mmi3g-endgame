/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZnajRKSt9nothrow_t=0x08045e1c _ZSt7nothrow=0x083806d0 _ZdaPv=0x08045984 */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new[](unsigned int n, const std::nothrow_t &) throw();
void operator delete[](void *p) throw();

struct CBuffer;
struct CBuffersHeap;

struct CBufferVt {
    int (*add_ref)(CBuffer *b);
    int (*release)(CBuffer *b);
};

struct CBuffersHeapVt {
    void *d1;
    void *d0;
    void (*notify)(CBuffersHeap *p);
};

struct CNvQueue {
    char d[56];
};

struct CBuffer {
    CBufferVt *vt;
    char *data;
    unsigned size;
    char *pos;
    unsigned len;
    long long time;
    long long t2;
    int x36;
    CBuffer *ref;
};

struct CNvQueueCallback;

struct CNvQueueCallbackVt {
    void *d1;
    void *d0;
    void (*notify)(CNvQueueCallback *c);
};

struct CNvQueueCallback {
    CNvQueueCallbackVt *vt;
};

struct CBuffersHeap {
    CBuffersHeapVt *vt;
    unsigned esize;
    unsigned count;
    char *buf;
    CNvQueue q;
    int mutex[2];
    CNvQueueCallback *cb;
    int use_new;
    int lock[2];
    unsigned avail;
    int waiting;
};

extern const long long nv_time_invalid __asm__("d_082a6a18");

int q_get(CNvQueue *q, CBuffer **b, int t) __asm__("FUN_08107ae0");
void mutex_lock(void *m) __asm__("FUN_08165460");
void mutex_unlock(void *m) __asm__("FUN_08165540");
char *nv_heap_alloc(unsigned n) __asm__("FUN_0816fec0");

static inline int cbuffers_get(CBuffersHeap *p, CBuffer **out)
{
    CBuffer *e;
    if (!q_get(&p->q, &e, 0))
        return 0x80000012;
    e->vt->add_ref(e);
    e->pos = e->data;
    e->size = p->esize;
    e->len = p->esize;
    e->time = nv_time_invalid;
    e->t2 = 0;
    e->x36 = 0;
    *(char **)&e->ref = 0;
    *out = e;
    return 0;
}

int cbuffers_heap_get(CBuffersHeap *p, CBuffer **out, unsigned n) __asm__("FUN_08106f00");
int cbuffers_heap_get(CBuffersHeap *p, CBuffer **out, unsigned n)
{
    mutex_lock(p->lock);
    if (__builtin_expect(n > p->avail, 0)) {
        p->waiting = 1;
        mutex_unlock(p->lock);
        return 0x80000012;
    }
    p->avail -= n;
    mutex_unlock(p->lock);
    int r = cbuffers_get(p, out);
    if (__builtin_expect(r >= 0, 1)) {
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        char *d;
        if (__builtin_expect(p->use_new != 0, 1))
            d = new (std::nothrow) char[n];
        else
            d = nv_heap_alloc(n);
        if (__builtin_expect(!d, 0)) {
            (*out)->vt->release(*out);
            mutex_lock(p->lock);
            p->avail += n;
            mutex_unlock(p->lock);
            __asm__ volatile ("" : : "r" (n));
            __asm__ volatile ("" : : "r" (out));
            return 0x80000010;
        }
        CBuffer *b = *out;
        b->size = n;
        b->len = n;
        __asm__ volatile ("");
        b->pos = d;
        b->data = d;
        return 0;
    }
    mutex_lock(p->lock);
    p->avail += n;
    mutex_unlock(p->lock);
    return r;
}
