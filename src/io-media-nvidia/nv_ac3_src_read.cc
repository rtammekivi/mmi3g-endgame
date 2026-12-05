/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c memcpy=0x0804524c __udivdi3=0x08045bac __udivdi3_i4=0x08045bac */
extern "C" {
int fprintf(void *f, const char *fmt, ...);
void *memcpy(void *d, const void *s, unsigned n);
}

extern const char s_assert[] __asm__("s_082b08c0");
extern const char s_m_pt[] __asm__("s_082b0900");
extern const char s_nvptr_h[] __asm__("s_082b0908");
extern const char s_not_m_pt[] __asm__("s_082b0920");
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
    char ev[0x18];
    NvPtr<NvBuf> ptr;
    int xa4;
    int xa8;
    unsigned skip;
    unsigned skip_init;
    unsigned cnt;
    unsigned cnt_init;
};

struct nv_ac3_hdr {
    unsigned char raw[8];
    unsigned short sync;
    unsigned short crc1;
    unsigned bits;
    unsigned size;
    int bitrate;
    unsigned freq;
    int channels;
};

struct NvAudBlk {
    char pad0[8];
    nv_ac3_hdr hdr;
    int synced;
};

struct NvA0 {
};

struct NvAud : virtual NvA0 {
    virtual void v0();
    char pad4[0x44];
    float rate;
    char pad4c[0x30];
    NvAudOwner o;
    char queue[0x80];
    NvAudBlk blk;
};

void nv_src_notify(NvAud *s, int x) __asm__("FUN_080f77a0");
int nv_queue_get(void *q, NvBuf **b, int t) __asm__("FUN_08106f00");
int nv_ev_tell(void *e, unsigned long long *pos) __asm__("FUN_0819be40");
int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_ev_read(void *e, unsigned long long n, void *buf, unsigned long long *got) __asm__("FUN_0819cb20");
int nv_ac3_sync(NvAud *s, int n, nv_ac3_hdr *hdr) __asm__("FUN_08104d40");
int nv_ac3_sync_back(NvAud *s, int n, nv_ac3_hdr *hdr) __asm__("FUN_08104de0");

bool nv_ac3_src_read(NvAud *s) __asm__("FUN_081046e0");
bool nv_ac3_src_read(NvAud *s)
{
    bool ret;
    int r;
    if (s->o.ptr.get()) {
        r = s->o.sink->vt->deliver(s->o.sink, s->o.ptr.get());
        if (r == (int)0x80000012) {
            ret = false;
            goto out;
        }
        if (NV_FAILED(r)) {
            s->o.sink->vt->fail(s->o.sink, r);
            nv_src_notify(s, 0);
            s->o.ptr.release();
            ret = true;
            goto out;
        }
        s->o.ptr.release();
    }
    if (!s->blk.synced) {
        while (s->o.skip) {
            if (s->rate > 0.0)
                r = nv_ac3_sync(s, 0xf00, &s->blk.hdr);
            else
                r = nv_ac3_sync_back(s, 0xf00, &s->blk.hdr);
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
            if (!(s->rate < 0.0)) {
                unsigned long long cur;
                r = nv_ev_tell(s->o.ev, &cur);
                if (NV_FAILED(r)) {
                    s->o.sink->vt->fail(s->o.sink, r);
                    nv_src_notify(s, 0);
                    ret = true;
                    goto out;
                }
                r = nv_ev_seek(s->o.ev, cur + s->blk.hdr.size - 8);
                if (r == (int)0x8000001c) {
                    s->o.sink->vt->done(s->o.sink);
                    nv_src_notify(s, 0);
                    ret = true;
                    goto out;
                }
                if (NV_FAILED(r)) {
                    s->o.sink->vt->done(s->o.sink);
                    nv_src_notify(s, 0);
                    ret = true;
                    goto out;
                }
            }
            s->o.skip--;
        }
        r = nv_ac3_sync(s, 0xf00, &s->blk.hdr);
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
        if (--s->o.cnt == 0) {
            s->o.skip = s->o.skip_init;
            s->o.cnt = s->o.cnt_init;
        }
    }
    unsigned long long pos;
    r = nv_ev_tell(s->o.ev, &pos);
    if (NV_FAILED(r)) {
        s->o.sink->vt->fail(s->o.sink, r);
        nv_src_notify(s, 0);
        ret = true;
        goto out;
    }
    r = nv_queue_get(s->queue, &s->o.ptr, s->blk.hdr.size);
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
    memcpy(s->o.ptr->data, s->blk.hdr.raw, 8);
    s->blk.synced = 0;
    unsigned long long got;
    r = nv_ev_read(s->o.ev, s->blk.hdr.size - 8, (unsigned char *)s->o.ptr->data + 8, &got);
    if (r == (int)0x8000001c) {
        s->o.sink->vt->done(s->o.sink);
        nv_src_notify(s, 0);
        s->o.ptr.release();
        ret = true;
        goto out;
    }
    if (NV_FAILED(r)) {
        s->o.sink->vt->fail(s->o.sink, r);
        nv_src_notify(s, 0);
        s->o.ptr.release();
        ret = true;
        goto out;
    }
    s->o.ptr->len = got + 8;
    s->o.ptr->t0 = (pos - 8) / s->blk.hdr.size * 1536 * 90000 / s->blk.hdr.freq;
    s->o.ptr->t1 = pos - 8;
    ret = true;
out:
    return ret;
}
