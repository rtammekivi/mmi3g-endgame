/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-expensive-optimizations -fno-thread-jumps */
/* asmtree-syms: fprintf=0x0804557c */
extern "C" {
int fprintf(void *f, const char *fmt, ...);
}
extern const char s_assert[] __asm__("s_082b0534");
extern const char s_m_pt[] __asm__("s_082b0578");
extern const char s_nvptr_h[] __asm__("s_082b0580");
#define NV_STDERR ((void *)0x08380678)
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvBufInfo {
    int a;
    int b;
};

struct NvBuf;
struct NvBufVt {
    int (*addref)(NvBuf *b);
    int (*release)(NvBuf *b);
};
struct NvBuf {
    NvBufVt *vt;
    unsigned char *data;
    int x8;
    int x12;
    unsigned len;
    unsigned long long pts;
    NvBufInfo info;
};

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
    NvPtr &operator=(const NvPtr &o)
    {
        if (o.m_pT)
            o.m_pT->vt->addref(o.m_pT);
        if (m_pT)
            m_pT->vt->release(m_pT);
        m_pT = o.m_pT;
        return *this;
    }
    void release_first()
    {
        T *p = m_pT;
        if (p) {
            m_pT = (T *)(p == 0);
            p->vt->release(p);
        }
    }
    void release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->vt->release(p);
        }
    }
};

struct NvAsfStream {
    char pad0[12];
    unsigned char id;
    char pad13[3];
    int key;
    char pad20[20];
    unsigned size;
};

struct NvAsfPkt {
    NvAsfStream *st;
    NvBufInfo info;
    unsigned len;
    unsigned off;
    int x20;
    unsigned t;
    int key;
    int done;
};

struct NvAsfSrc;
struct NvAsfSrcVt {
    void *v[22];
    int (*write)(NvAsfSrc *s, unsigned char *p, unsigned n, int x);
};

struct NvAsfSrc {
    NvAsfSrcVt *vt;
    char pad4[0x2a0];
    char queue[0x94];
    long long start;
};

int nv_queue_get(void *q, NvBuf **b, unsigned n) __asm__("FUN_08106f00");
int nv_asf_src_parse(NvAsfSrc *s, NvAsfPkt *p, unsigned char *d) __asm__("FUN_08101c60");

int nv_asf_src_put(NvAsfSrc *s, NvAsfPkt *p, int x, NvPtr<NvBuf> *cur, NvPtr<NvBuf> *out) __asm__("FUN_08101320");
int nv_asf_src_put(NvAsfSrc *s, NvAsfPkt *p, int x, NvPtr<NvBuf> *cur, NvPtr<NvBuf> *const out)
{
    register int z __asm__("r0");
    if (p->key)
        cur->release_first();
    __asm__ volatile ("" : "=r" (z));
    if (__builtin_expect(!cur->m_pT, 1)) {
        if (__builtin_expect(!p->key, 1))
            return 0;
        int r = nv_queue_get(s->queue, &cur->m_pT, p->st->size);
        __asm__ ("" : : "r" (z));
        if (r < 0)
            return r;
        (*cur)->pts = ((unsigned long long)p->t - s->start) * 90;
        (*cur)->info = p->info;
    }
    int r = s->vt->write(s, (*cur)->data + p->off, p->len, x);
    if (r < 0) {
        cur->release();
        return r;
    }
    r = nv_asf_src_parse(s, p, (*cur)->data + p->off);
    if (NV_FAILED(r)) {
        cur->release();
        return r;
    }
    if (!p->done)
        return 0;
    *out = *cur;
    cur->release();
    return 3;
}
