/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: fprintf=0x0804557c memcpy=0x0804524c __sdivsi3_i4=0x08045000 __udivdi3_i4=0x08045bac __fpscr_values=0x0837a6b4 */
extern "C" {
int fprintf(void *f, const char *fmt, ...);
void *memcpy(void *d, const void *s, unsigned n);
}

extern const char s_assert[] __asm__("s_082af1a4");
extern const char s_m_pt[] __asm__("s_082af1f4");
extern const char s_nvptr_h[] __asm__("s_082af1fc");
extern const char s_not_m_pt[] __asm__("s_082af214");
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
    unsigned long long t0;
    unsigned long long t1;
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
    void drop()
    {
        T *p = m_pT;
        if (p) {
            typeof(p->vt) vt = p->vt;
            m_pT = 0;
            vt->release(p);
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

struct NvMpaOwner {
    char pad0[8];
    NvSink *sink;
};

struct NvMpaHdr {
    int x0;
    unsigned w;
    int x8;
    int xc;
    unsigned x10;
    int x14;
    unsigned x18;
    unsigned x1c;
    int x20;
};

struct NvMpaSrc {
    void *vt;
    char pad4[0x44];
    volatile float speed;
    char pad4c[0x30];
    NvMpaOwner o;
    char demux[0x20];
    char ev[0x18];
    NvPtr<NvBuf> ptr;
    unsigned long long dur;
    char info[8];
    unsigned long long start;
    unsigned long long end;
    char pade4[8];
    int res;
    int rate;
    int xf4;
    int xf8;
    int xfc;
    int x100;
    volatile unsigned x104;
    unsigned x108;
    char queue[0x68];
    NvMpaHdr hdr;
    NvMpaHdr cur;
    int synced;
};

void nv_src_notify(NvMpaSrc *s, int x) __asm__("FUN_080f77a0");
int nv_queue_get(void *q, NvBuf **b, int t) __asm__("FUN_08106f00");
int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_ev_tell(void *e, unsigned long long *pos) __asm__("FUN_0819be40");
int nv_ev_read(void *e, unsigned long long n, void *buf, unsigned long long *got) __asm__("FUN_0819cb20");
int nv_mpa_sync(NvMpaSrc *s, int n, NvMpaHdr *h) __asm__("FUN_080f0d40");
int nv_mpa_prev(NvMpaSrc *s, int n, NvMpaHdr *h) __asm__("FUN_080f0ee0");
bool nv_mpa_hdr_same(NvMpaHdr *a, NvMpaHdr *b) __asm__("FUN_080f1560");
int nv_mpa_step(NvMpaSrc *s, float speed) __asm__("FUN_080f0aa0");

bool nv_mpa_src_process(NvMpaSrc *s) __asm__("FUN_080efa20");
bool nv_mpa_src_process(NvMpaSrc *s)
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
        s->ptr.drop();
    }
    if (!s->synced) {
        while (s->xf4) {
            if (s->speed > 0.0)
                { r = nv_mpa_sync(s, 0x8000, &s->cur); }
            else
                { r = nv_mpa_prev(s, 0x8000, &s->cur); }
            if (r == (int)0x8000001c) {
                s->o.sink->vt->done(s->o.sink);
                nv_src_notify(s, 0);
                ret = true;
                goto out;
            }
            if (NV_FAILED(r) && r != (int)0x80000018) {
                s->x104++;
                r = nv_mpa_step(s, s->speed);
                if (NV_FAILED(r) || s->x104 >= s->x108) {
                    s->o.sink->vt->done(s->o.sink);
                    nv_src_notify(s, 0);
                    ret = true;
                    goto out;
                }
            } else {
                if (!nv_mpa_hdr_same(&s->hdr, &s->cur)) {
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
            if (!(s->speed < 0.0)) {
                unsigned long long p;
                r = nv_ev_tell(s->ev, &p);
                if (r < 0) {
                    s->o.sink->vt->fail(s->o.sink, r);
                    nv_src_notify(s, 0);
                    ret = true;
                    goto out;
                }
                r = nv_ev_seek(s->ev, p + s->cur.x1c - 4);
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
            }
            s->xf4--;
        }
        r = nv_mpa_sync(s, 0x8000, &s->cur);
        if (r == (int)0x8000001c) {
            s->o.sink->vt->done(s->o.sink);
            nv_src_notify(s, 0);
            ret = true;
            goto out;
        }
        if (NV_FAILED(r) && r != (int)0x80000018) {
            s->x104++;
            r = nv_mpa_step(s, s->speed);
            if (NV_FAILED(r) || s->x104 >= s->x108) {
                { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
                s->o.sink->vt->done(s->o.sink);
                nv_src_notify(s, 0);
                ret = true;
                goto out;
            }
        } else {
            if (!nv_mpa_hdr_same(&s->hdr, &s->cur)) {
                ret = true;
                goto out;
            }
            if (r < 0) {
                s->o.sink->vt->done(s->o.sink);
                nv_src_notify(s, 0);
                ret = true;
                goto out;
            }
        }
        int rate = s->rate;
        s->res++;
        s->rate = rate + (s->cur.x14 - rate) / s->res;
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
        { __typeof__(s->synced) *pbv0_ = &(s->synced); *pbv0_ = 1; }
        if (--s->xfc == 0) {
            s->xf4 = s->xf8;
            s->xfc = s->x100;
        }
    }
    unsigned long long pos;
    r = nv_ev_tell(s->ev, &pos);
    if (NV_FAILED(r)) {
        s->o.sink->vt->fail(s->o.sink, r);
        nv_src_notify(s, 0);
        ret = true;
        goto out;
    }
    r = nv_queue_get(s->queue, &s->ptr, s->cur.x1c);
    if (r == (int)0x80000012) {
        ret = false;
        goto out;
    }
    if (r < 0) {
        s->o.sink->vt->fail(s->o.sink, r);
        nv_src_notify(s, 0);
        ret = true;
        goto out;
    }
    memcpy(s->ptr->data, &s->cur, 4);
    s->synced = 0;
    unsigned long long got;
    r = nv_ev_read(s->ev, s->cur.x1c - 4, (unsigned char *)s->ptr->data + 4, &got);
    if (r == (int)0x8000001c) {
        s->o.sink->vt->done(s->o.sink);
        nv_src_notify(s, 0);
        s->ptr.release();
        ret = true;
        goto out;
    }
    if (r < 0) {
        s->o.sink->vt->fail(s->o.sink, r);
        __asm__ volatile ("" : : "r" (r));
        nv_src_notify(s, 0);
        s->ptr.release();
        ret = true;
        goto out;
    }
    s->ptr->len = got + 4;
    s->ptr->t0 = (pos - 4) / s->cur.x1c * s->cur.x18 * 90000 / s->cur.x10;
    s->ptr->t1 = pos - 4;
    ret = true;
out:
    return ret;
}
