/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c fprintf=0x0804557c __divdi3_i4=0x08045630 __fpscr_values=0x0837a6b4 _ZN7NvEsPktC1Ev=0x08120bc0 */
extern const char nv_es_src_read_rc_expr[] = "__INvRefCountIMPL_m_ulRefCount == 0";
extern "C" {
int fprintf(void *f, const char *fmt, ...);
int atexit(void (*fn)(void));
}

extern const char nv_es_src_read_assert[] = "%s:%d: NV_ASSERT failed: %s\n";
extern const char nv_es_src_read_common_include_nvrefcountimpl_h[] = "common/include/NvRefCountImpl.h";
#define NV_STDERR ((void *)0x08380678)

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("nv_trace_obj");
extern char nv_trace_guard __asm__("nv_trace_guard");

void nv_es_src_trace_tcf(void) __asm__("FUN_080ee840");
void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

struct nv_place {
};
inline void *operator new(unsigned int, void *p, nv_place) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf(new char[0x2000]) {}
};

static inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(nv_es_src_trace_tcf);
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
    unsigned char *x4;
    unsigned x8;
    unsigned char *data;
    unsigned len;
    long long t0;
    long long t1;
    int type;
};

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, nv_es_src_read_assert, "common/include/NvPtr.h", 0x85, "m_pT") && --*(volatile int *)0);
        return m_pT;
    }
    T **operator&()
    {
        (!m_pT) || (fprintf(NV_STDERR, nv_es_src_read_assert, "common/include/NvPtr.h", 0x6a, "!m_pT") && --*(volatile int *)0);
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

struct NvEsCtl;
struct NvEsCtlVt {
    void *v[2];
    int (*deliver)(NvEsCtl *c, NvBuf *b);
    int (*deliver_audio)(NvEsCtl *c, NvBuf *b);
    void *v4;
    void (*done)(NvEsCtl *c);
    void (*fail)(NvEsCtl *c, int err);
};
struct NvEsCtl {
    NvEsCtlVt *vt;
};

struct NvEsOwner {
    int x0[3];
    NvEsCtl *ctl;
};

struct NvEsPkt {
    int type;
    unsigned char *data;
    unsigned cap;
    unsigned long len;
    long long pts;
    int x18[4];
    NvEsPkt();
};

struct NvEsDmx {
    int Read(NvEsPkt *p) __asm__("FUN_081211a0");
    int Next(int *which) __asm__("FUN_081210a0");
};

struct NvEsSt {
    char pad0[0x28];
    NvPtr<NvBuf> ptr;
    unsigned abuf;
    union {
        unsigned vbuf;
    };
    int has_audio;
    int has_video;
    unsigned step;
};

struct NvEs {
    void *vt;
    char pad4[0x44];
    volatile float speed;
    char pad4c[0x30];
    NvEsOwner o;
    NvEsDmx demux;
    char pad8d[0xef];
    char queue[0x40];
    NvEsSt st;
    long long pos;
};

int nv_queue_get(void *q, NvBuf **b, int t) __asm__("FUN_08106f00");
int nv_es_check_eos(NvEs *s) __asm__("FUN_080f7780");
void nv_src_notify(NvEs *s, int x) __asm__("FUN_080f77a0");

bool nv_es_src_read(NvEs *s) __asm__("FUN_080edde0");
bool nv_es_src_read(NvEs *s)
{
    int r;
    NvBuf *b = s->st.ptr.get();
    if (b) {
        if (b->type == 1)
            r = s->o.ctl->vt->deliver_audio(s->o.ctl, b);
        else
            r = s->o.ctl->vt->deliver(s->o.ctl, b);
        if (r == (int)0x80000012)
            return false;
        if (NV_FAILED(r)) {
            s->st.ptr.release();
            s->o.ctl->vt->fail(s->o.ctl, r);
            nv_src_notify(s, 0);
            return true;
        }
        s->st.ptr.release();
    }
    {
        NvEsPkt pkt;
        if (s->st.has_audio && s->st.has_video) {
            r = s->demux.Next(&pkt.type);
            if (NV_FAILED(r)) {
            fail:
                s->o.ctl->vt->fail(s->o.ctl, r);
                nv_src_notify(s, 0);
                return true;
            }
        } else if (s->st.has_audio)
            pkt.type = 1;
        else if (s->st.has_video)
            pkt.type = 0;
        else {
            nv_src_notify(s, 0);
            return true;
        }
        bool audio = pkt.type == 1;
        r = nv_queue_get(s->queue, &s->st.ptr, audio ? s->st.abuf : s->st.vbuf);
        if (r == (int)0x80000012)
            return false;
        if (NV_FAILED(r))
            goto fail;
        pkt.data = s->st.ptr->x4;
        pkt.cap = s->st.ptr->x8;
        r = s->demux.Read(&pkt);
        if (NV_FAILED(r))
            goto fail;
        s->st.ptr->type = pkt.type;
        s->st.ptr->x4 = s->st.ptr->data = pkt.data;
        s->st.ptr->x8 = pkt.cap;
        s->st.ptr->len = pkt.len;
        s->st.ptr->t0 = (s->st.has_video ? pkt.pts : s->pos) * 9 / 100;
        if (audio) {
            if (pkt.cap > s->st.abuf) {
                unsigned n = pkt.cap * 125 / 100 & ~1;
                nv_trace_nop(nv_trace_get(), 3, "%s - Bumping audio buffer size to %u from %u\n", n, s->st.abuf);
                s->st.abuf = n;
            }
        } else {
            if (pkt.cap > s->st.vbuf) {
                unsigned n = pkt.cap * 125 / 100 & ~1;
                nv_trace_nop(nv_trace_get(), 3, "%s - Bumping video buffer size to %u from %u\n", n, s->st.vbuf);
                s->st.vbuf = pkt.cap * 125 / 100;
            }
        }
        if (!nv_es_check_eos(s)) {
            s->st.ptr.release();
            return true;
        }
        if (s->st.ptr->type == 1) {
            float f = s->speed;
            if (f > 1.0) {
                if (--s->st.step == 0)
                    s->st.step = (unsigned)(s->speed + 0.99);
                else
                    s->st.ptr.release();
            } else if (f < 0.0) {
                if (--s->st.step != 0)
                    s->st.ptr.release();
                else
                    s->st.step = (unsigned)(-s->speed + 0.99);
            }
        }
        return true;
    }
}
