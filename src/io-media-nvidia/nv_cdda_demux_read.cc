/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c fprintf=0x0804557c __divdi3_i4=0x08045630 __fpscr_values=0x0837a6b4 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" {
int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
int fprintf(void *f, const char *fmt, ...);
}

void cdx_trace_tcf(void) __asm__("FUN_081a46e0");
void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

extern const char s_assert[] __asm__("s_082b9ac4");
extern const char s_m_pt[] __asm__("s_082b9b28");
extern const char s_nvptr_h[] __asm__("s_082b9b30");
extern const char s_not_m_pt[] __asm__("s_082b9c78");
extern const char s_func[] __asm__("s_082b9c20");
extern const char s_cdx_reading[] __asm__("s_082b9c34");
extern const char s_cdx_no_bytes[] __asm__("s_082b9c50");
#define NV_STDERR ((void *)0x08380678)

static inline nv_trace *nv_trace_get()
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(cdx_trace_tcf);
    }
    return &nv_trace_obj;
}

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

struct CdxDev {
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void m2();
    virtual void m3();
    virtual int Read(unsigned lba, unsigned count, void *buf, unsigned size);
};

struct CdxPlay {
    unsigned pos;
    unsigned start;
    unsigned end;
    unsigned skip;
    unsigned step;
    unsigned count;
    unsigned mult;
};

struct cdx_demux {
    void *vt;
    char pad4[0x44];
    float speed;
    char pad4c[0x38];
    char queue[0x54];
    NvPtr<NvBuf> ptr;
    NvSink *sink;
    char pade0[0x14];
    NvPtr<CdxDev> dev;
    char padf8[0x20];
    unsigned total;
    char pad11c[0x18];
    unsigned base;
    union {
        CdxPlay play;
    };
};

int nv_bq_get(void *q, NvBuf **out) __asm__("FUN_08106bc0");
void nv_src_notify(cdx_demux *s, int x) __asm__("FUN_080f77a0");

bool cdx_demux_read(cdx_demux *s) __asm__("FUN_081a3f80");
bool cdx_demux_read(cdx_demux *s)
{
    int r;
    unsigned pos;
    long long v;
    unsigned n;
    unsigned lba;
    unsigned cnt;
    if (s->ptr.get()) {
        r = s->sink->vt->deliver(s->sink, s->ptr.get());
        if (r == (int)0x80000012)
            return false;
        if (NV_FAILED(r)) {
            s->sink->vt->fail(s->sink, r);
            nv_src_notify(s, 0);
            s->ptr.release();
            return true;
        }
        s->ptr.release();
    }
    r = nv_bq_get(s->queue, &s->ptr);
    if (r == (int)0x80000012)
        return false;
    if (NV_FAILED(r)) {
        s->sink->vt->fail(s->sink, r);
        nv_src_notify(s, 0);
        return true;
    }
    pos = s->play.pos;
    if (s->play.skip != 0) {
        if (s->speed > 0.0) {
            pos += s->play.skip * 0x930;
        } else {
            if (pos < s->play.skip * 0x930 || (s->play.end != 0 && pos - s->play.skip * 0x930 < s->play.start)) {
                s->sink->vt->done(s->sink);
                nv_src_notify(s, 0);
                s->ptr.release();
                return true;
            }
            pos -= s->play.skip * 0x930;
        }
        s->play.skip = 0;
        s->play.pos = pos / 0x930 * 0x930;
    }
    if (--s->play.count == 0) {
        s->play.skip = s->play.step;
        s->play.count = s->play.mult;
    }
    v = pos >> 2;
    s->ptr->t0 = v * 90000 / 44100;
    s->ptr->t1 = pos;
    if (s->play.end != 0)
        n = s->play.end >= pos ? s->play.end - pos : 0;
    else
        n = s->total >= pos ? s->total - pos : 0;
    if (n > 0x930) {
        n = 0x930;
    } else if (n == 0) {
        nv_trace_nop(nv_trace_get(), 3, s_cdx_no_bytes, s_func, s->play.pos);
        s->sink->vt->done(s->sink);
        nv_src_notify(s, 0);
        s->ptr.release();
        return true;
    }
    nv_trace_nop(nv_trace_get(), 5, s_cdx_reading, s_func, s->play.pos);
    lba = (s->play.pos + s->base) / 0x930;
    cnt = n / 0x930;
    if (n % 0x930)
        cnt++;
    r = s->dev->Read(lba, cnt, s->ptr->data, n);
    if (r == (int)0x8000001c) {
        s->sink->vt->done(s->sink);
        nv_src_notify(s, 0);
        s->ptr.release();
        return true;
    }
    if (NV_FAILED(r)) {
        s->sink->vt->fail(s->sink, r);
        nv_src_notify(s, 0);
        s->ptr.release();
        return true;
    }
    s->play.pos += n;
    s->ptr->len = n;
    return true;
}
