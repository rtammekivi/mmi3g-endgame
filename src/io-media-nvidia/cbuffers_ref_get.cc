/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct CBuffer;

struct CBufferVt {
    int (*add_ref)(CBuffer *b);
    int (*release)(CBuffer *b);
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
    void *owner;
    int refs;
};

struct CNvQueueCallback;

struct CBuffers {
    CBuffers(unsigned count);
    virtual ~CBuffers();
    virtual void notify();
    virtual void free(CBuffer *b);
    unsigned esize;
    unsigned count;
    char *buf;
    CNvQueue q;
    int mutex[2];
};

struct CBuffersReference : CBuffers {
    CBuffersReference(CNvQueueCallback *cb, unsigned count);
    virtual void notify();
    CNvQueueCallback *cb;
};

extern const long long nv_time_invalid __asm__("d_082a6a18");

int q_get(CNvQueue *q, CBuffer **b, int t) __asm__("FUN_08107ae0");

static inline int cbuffers_get(CBuffers *p, CBuffer **out)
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

int cbuffers_reference_get(CBuffersReference *p, CBuffer **out, CBuffer *ref) __asm__("FUN_08107240");
int cbuffers_reference_get(CBuffersReference *p, CBuffer **out, CBuffer *ref)
{
    int r = cbuffers_get(p, out);
    if (__builtin_expect(r >= 0, 0)) {
        (*out)->ref = ref;
        ref->vt->add_ref(ref);
        return 0;
    }
    return r;
}
