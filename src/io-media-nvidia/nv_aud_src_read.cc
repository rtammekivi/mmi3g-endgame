/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c memcpy=0x0804524c __divdi3=0x08045630 __divdi3_i4=0x08045630 */
extern "C" {
int fprintf(void *f, const char *fmt, ...);
void *memcpy(void *d, const void *s, unsigned n);
}

extern const char s_assert[] __asm__("s_082af50c");
extern const char s_m_pt[] __asm__("s_082af54c");
extern const char s_nvptr_h[] __asm__("s_082af554");
extern const char s_not_m_pt[] __asm__("s_082af56c");
#define NV_STDERR ((void *)0x08380678)

static inline bool NV_FAILED(int r) { return r < 0; }

struct NvBuf;
struct NvBufVt {
    void *v0;
    int (*release)(NvBuf *b);
};
struct NvBuf {
    NvBufVt *vt;
    int x4;
    int x8;
    void *data;
    unsigned len;
    long long t0;
    long long t1;
};

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
    T **operator&()
    {
        (!m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x6a, s_not_m_pt) && --*(volatile int *)0);
        return &m_pT;
    }
    T *get() { return m_pT; }
    void release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->vt->release(p);
        }
    }
};

struct NvSink;
struct NvSinkVt {
    void *v[3];
    int (*deliver)(NvSink *k, NvBuf *b);
    void *v4;
    void (*done)(NvSink *k);
    void (*fail)(NvSink *k, int err);
};
struct NvSink {
    NvSinkVt *vt;
};

struct NvAudOwner {
    char pad0[8];
    NvSink *sink;
};

struct nv_dts_hdr {
    unsigned char raw[12];
    unsigned sync;
    unsigned w16;
    unsigned w20;
    unsigned size;
    int bitrate;
    int channels;
    unsigned freq;
    unsigned samples;
};

struct NvAudBlk {
    char pad0[0x10];
    nv_dts_hdr hdr;
    int synced;
    long long frames_time(unsigned v)
    {
        unsigned m = v * hdr.samples;
        unsigned k = 90000;
        return (long long)((unsigned long long)m * k) / hdr.freq;
    }
};

struct NvA0 {
};

struct NvAud : virtual NvA0 {
    virtual void v0();
    char pad4[0x78];
    NvAudOwner o;
    char ev[0x18];
    NvPtr<NvBuf> ptr;
    unsigned long long dur;
    long long base;
    unsigned count;
    char queue[0x84];
    NvAudBlk blk;
};

void nv_src_notify(NvAud *s, int x) __asm__("FUN_080f77a0");
int nv_queue_get(void *q, NvBuf **b, int t) __asm__("FUN_08106f00");
int nv_ev_tell(void *e, unsigned long long *pos) __asm__("FUN_0819be40");
int nv_ev_read(void *e, unsigned long long n, void *buf, unsigned long long *got) __asm__("FUN_0819cb20");
int nv_aud_sync(NvAud *s, int n, void *hdr) __asm__("FUN_080f3120");

bool nv_aud_src_read(NvAud *s) __asm__("FUN_080f2c40");
bool nv_aud_src_read(NvAud *s)
{
    bool ret;
    int r;
    if (s->ptr.get()) {
        r = s->o.sink->vt->deliver(s->o.sink, s->ptr.get());
        if (r == (int)0x80000012) {
            ret = false;
            goto out;
        }
        if (NV_FAILED(r)) {
            s->o.sink->vt->fail(s->o.sink, r);
            nv_src_notify(s, 0);
            s->ptr.release();
            ret = true;
            goto out;
        }
        s->ptr.release();
    }
    if (!s->blk.synced) {
        r = nv_aud_sync(s, 0x2000, &s->blk.hdr);
        if (r == (int)0x8000001c) {
            s->o.sink->vt->done(s->o.sink);
            nv_src_notify(s, 0);
            ret = true;
            goto out;
        }
        if (NV_FAILED(r)) {
            s->o.sink->vt->fail(s->o.sink, r);
            nv_src_notify(s, 0);
            ret = true;
            goto out;
        }
        s->blk.synced = 1;
    }
    unsigned long long pos;
    r = nv_ev_tell(s->ev, &pos);
    if (NV_FAILED(r)) {
        s->o.sink->vt->fail(s->o.sink, r);
        nv_src_notify(s, 0);
        ret = true;
        goto out;
    }
    r = nv_queue_get(s->queue, &s->ptr, s->blk.hdr.size);
    if (r == (int)0x80000012) {
        ret = false;
        goto out;
    }
    if (NV_FAILED(r)) {
        s->o.sink->vt->fail(s->o.sink, r);
        nv_src_notify(s, 0);
        ret = true;
        goto out;
    }
    memcpy(s->ptr->data, s->blk.hdr.raw, 11);
    s->blk.synced = 0;
    unsigned long long got;
    r = nv_ev_read(s->ev, s->blk.hdr.size - 11, (unsigned char *)s->ptr->data + 11, &got);
    if (r == (int)0x8000001c) {
        s->o.sink->vt->done(s->o.sink);
        nv_src_notify(s, 0);
        s->ptr.release();
        ret = true;
        goto out;
    }
    if (NV_FAILED(r)) {
        s->o.sink->vt->fail(s->o.sink, r);
        nv_src_notify(s, 0);
        s->ptr.release();
        ret = true;
        goto out;
    }
    s->ptr->len = got + 11;
    s->ptr->t0 = s->base + s->blk.frames_time(s->count);
    s->count++;
    s->ptr->t1 = pos - 11;
    ret = true;
out:
    return ret;
}
