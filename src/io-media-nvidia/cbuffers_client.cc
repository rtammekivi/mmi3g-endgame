/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct CBuffer;

struct CRef;
struct CRefVt {
    int (*add_ref)(CRef *r);
    int (*release)(CRef *r);
};
struct CRef {
    CRefVt *vt;
};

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
    CRef *ref;
};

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

struct CNvQueueCallbackVt;
struct CNvQueueCallback {
    CNvQueueCallbackVt *vt;
    CBuffers *owner;
};

struct CBuffersClient : CBuffers {
    CBuffersClient(CBuffers *client, unsigned count);
    virtual ~CBuffersClient();
    CBuffers *client;
};

struct CBuffersFixed : CBuffers {
    CBuffersFixed(CNvQueueCallback *cb, unsigned count);
    virtual ~CBuffersFixed();
    CNvQueueCallback *cb;
};

extern CNvQueueCallbackVt cnvqueuecallback_vt __asm__("d_082b0b40");
extern const long long nv_time_invalid __asm__("d_082a6a18");

int cbuffers_init(CBuffers *p, unsigned esize) __asm__("FUN_08106380");
int cbuffers_destroy(CBuffers *p) __asm__("FUN_081064e0");
int q_get(CNvQueue *q, CBuffer **b, int t) __asm__("FUN_08107ae0");

void cnvqueuecallback_ctor(CNvQueueCallback *c, CBuffers *owner) __asm__("FUN_081068e0");
void cnvqueuecallback_ctor(CNvQueueCallback *c, CBuffers *owner)
{
    c->vt = &cnvqueuecallback_vt;
    c->owner = owner;
}

void cnvqueuecallback_full(CNvQueueCallback *c) __asm__("FUN_08106900");
void cnvqueuecallback_full(CNvQueueCallback *c)
{
}

void cnvqueuecallback_notify(CNvQueueCallback *c) __asm__("FUN_08106920");
void cnvqueuecallback_notify(CNvQueueCallback *c)
{
    c->owner->notify();
}

CBuffersClient::CBuffersClient(CBuffers *client, unsigned count) : CBuffers(count), client(client)
{
}
extern "C" void FUN_08106980(void)
    __attribute__((alias("_ZN14CBuffersClientC1EP8CBuffersj")));

int cbuffers_client_init(CBuffersClient *p) __asm__("FUN_081069c0");
int cbuffers_client_init(CBuffersClient *p)
{
    return cbuffers_init(p, 0);
}

int cbuffers_client_destroy(CBuffersClient *p) __asm__("FUN_081069e0");
int cbuffers_client_destroy(CBuffersClient *p)
{
    return cbuffers_destroy(p);
}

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

int cbuffers_client_get(CBuffersClient *p, CBuffer **out, char *d, unsigned n) __asm__("FUN_08106a00");
int cbuffers_client_get(CBuffersClient *p, CBuffer **out, char *d, unsigned n)
{
    int r = cbuffers_get(p, out);
    if (r >= 0) {
        CBuffer *e = *out;
        e->data = d;
        e->pos = d;
        e->size = n;
        e->len = n;
        return 0;
    }
    return r;
}

void cbuffers_client_notify(CBuffersClient *p) __asm__("FUN_08106ac0");
void cbuffers_client_notify(CBuffersClient *p)
{
    p->client->notify();
}

void cbuffers_client_free(CBuffersClient *p, CBuffer *b) __asm__("FUN_08106ae0");
void cbuffers_client_free(CBuffersClient *p, CBuffer *b)
{
    p->client->free(b);
}

CBuffersFixed::CBuffersFixed(CNvQueueCallback *cb, unsigned count) : CBuffers(count), cb(cb)
{
}
extern "C" void FUN_08106b40(void)
    __attribute__((alias("_ZN13CBuffersFixedC1EP16CNvQueueCallbackj")));

int cbuffers_fixed_init(CBuffersFixed *p, unsigned esize) __asm__("FUN_08106b80");
int cbuffers_fixed_init(CBuffersFixed *p, unsigned esize)
{
    return cbuffers_init(p, esize);
}

int cbuffers_fixed_destroy(CBuffersFixed *p) __asm__("FUN_08106ba0");
int cbuffers_fixed_destroy(CBuffersFixed *p)
{
    return cbuffers_destroy(p);
}

int cbuffers_fixed_get(CBuffersFixed *p, CBuffer **out) __asm__("FUN_08106bc0");
int cbuffers_fixed_get(CBuffersFixed *p, CBuffer **out)
{
    return cbuffers_get(p, out);
}

__asm__(".set _ZN8CBuffersC2Ej, FUN_08105d00\n\t.set _ZTV14CBuffersClient, d_082b0b20\n\t"
        ".set _ZTV13CBuffersFixed, d_082b0b08");
