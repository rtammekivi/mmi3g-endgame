/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZnajRKSt9nothrow_t=0x08045e1c _ZSt7nothrow=0x083806d0 _ZdaPv=0x08045984 */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new[](unsigned int n, const std::nothrow_t &) throw();
void operator delete[](void *p) throw();
inline void *operator new(unsigned int, void *p) throw() { return p; }

struct CBuffers;
struct CBuffer;

struct CBufferVt {
    int (*add_ref)(CBuffer *b);
    int (*release)(CBuffer *b);
};

struct CBuffersVt {
    void *d1;
    void *d0;
    int (*alloc)(CBuffers *p, CBuffer *b);
    void (*free)(CBuffers *p, CBuffer *b);
};

struct CRef;
struct CRefVt {
    int (*add_ref)(CRef *r);
    int (*release)(CRef *r);
};
struct CRef {
    CRefVt *vt;
};

struct Lock {
    int d[2];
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
    CRef *ref;
    int x44;
    CBuffers *owner;
    int refs;
    CBuffer(CBuffers *o);
};

struct CBuffers {
    CBuffersVt *vt;
    unsigned esize;
    unsigned count;
    char *buf;
    CNvQueue q;
    int mutex[2];
    int Put(CBuffer *e) __asm__("FUN_081065c0");
};

extern CBufferVt cbuffer_vt __asm__("d_082b0b58");
extern const long long nv_time_invalid __asm__("d_082a6a18");

int q_init(CNvQueue *q) __asm__("FUN_08107940");
int q_put(CNvQueue *q, CBuffer **b, int t) __asm__("FUN_081079e0");
int q_get(CNvQueue *q, CBuffer **b, int t) __asm__("FUN_08107ae0");
void lock_ctor(Lock *l, void *m) __asm__("FUN_08165640");
void lock_dtor(Lock *l) __asm__("FUN_08165740");

int cbuffers_destroy(CBuffers *p) __asm__("FUN_081064e0");

int cbuffers_init(CBuffers *p, unsigned esize) __asm__("FUN_08106380");
int cbuffers_init(CBuffers *p, unsigned esize)
{
    cbuffers_destroy(p);
    p->esize = esize;
    char *b = new (std::nothrow) char[(esize + 56) * p->count];
    if (b != p->buf) {
        delete[] p->buf;
        p->buf = b;
    }
    if (!p->buf)
        return 0x80000010;
    for (unsigned i = 0; i < p->count; i++) {
        CBuffer *e = (CBuffer *)(p->buf + i * (p->esize + 56));
        CBuffer *t = 0;
        if (e) {
            new (e) CBuffer(p);
            t = e;
        }
        unsigned sz = p->esize;
        if (sz) {
            char *d = p->buf + i * (sz + 56) + 56;
            t->data = d;
            t->pos = d;
        } else {
            t->data = 0;
            t->pos = 0;
        }
        t->size = sz;
        t->len = p->esize;
    }
    q_init(&p->q);
    for (unsigned i = 0; i < p->count; i++) {
        char *m = p->buf;
        CBuffer *e = (CBuffer *)(m + i * (p->esize + 56));
        if (!q_put(&p->q, &e, 0))
            return 0x8000000b;
    }
    return 0;
}

int cbuffers_destroy(CBuffers *p)
{
    delete[] p->buf;
    p->buf = 0;
    return 0;
}

int cbuffers_get(CBuffers *p, CBuffer **out) __asm__("FUN_08106520");
int cbuffers_get(CBuffers *p, CBuffer **out)
{
    CBuffer *e;
    if (__builtin_expect(!q_get(&p->q, &e, 0), 0))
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

CBuffer *cbuffer_from_data(char *d) __asm__("FUN_081065a0");
CBuffer *cbuffer_from_data(char *d)
{
    return (CBuffer *)(d - 56);
}

int CBuffers::Put(CBuffer *e)
{
    if (e->ref) {
        e->ref->vt->release(e->ref);
        e->ref = 0;
    }
    if (esize == 0 && e->data) {
        vt->free(this, e);
        e->data = 0;
        e->pos = 0;
    }
    if (!q_put(&q, &e, 0))
        return 0x8000000b;
    return 0;
}

CBuffer::CBuffer(CBuffers *o)
{
    vt = &cbuffer_vt;
    owner = o;
    refs = 0;
    data = 0;
    size = 0;
    pos = 0;
    len = 0;
    time = nv_time_invalid;
    t2 = 0;
    x36 = 0;
    ref = 0;
}
extern "C" void FUN_08106680(void)
    __attribute__((alias("_ZN7CBufferC1EP8CBuffers")));

int cbuffer_add_ref(CBuffer *b) __asm__("FUN_081066c0");
int cbuffer_add_ref(CBuffer *b)
{
    Lock l;
    lock_ctor(&l, b->owner->mutex);
    int r = ++b->refs;
    lock_dtor(&l);
    return r;
}
