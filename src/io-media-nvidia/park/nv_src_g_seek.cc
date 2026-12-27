/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __udivdi3_i4=0x08045bac __divdi3_i4=0x08045630 */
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
    int x12;
    int x16;
    long long pts;
};

template <class T> struct NvPtr {
    T *m_pT;
    operator T *() const { return m_pT; }
    void release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->vt->release(p);
        }
    }
};

typedef unsigned ua __attribute__((may_alias));
typedef unsigned long long ull_a __attribute__((may_alias));
struct NvG {
    void *vt;
    char pad4[0x8c];
    char demux[0x27c];
    NvPtr<NvBuf> p0;
    NvPtr<NvBuf> p1;
    NvPtr<NvBuf> p2;
    NvPtr<NvBuf> p3;
    char pad31c[0xc];
    unsigned long long x328;
    unsigned long long x330;
    unsigned long long x338;
    int x340;
    int x344;
    int x348;
    int x34c;
    union { unsigned x350; char u_x350_; };
    char pad354[8];
    unsigned long long x35c;
    char pad364[0x214];
    char index[0x10];
    int x588;
};

int nv_g_index(void *x, unsigned n, long long t, unsigned *idx) __asm__("FUN_08101960");
int nv_g_seek(void *d, unsigned long long pos) __asm__("FUN_081176c0");
int nv_g_process(void *d) __asm__("FUN_08117580");

int nv_src_g_seek_time(NvG *s, long long t, long long *out) __asm__("FUN_080fd3e0");

static inline long long ms_to_100ns(long long ms) { return ms * 10000; }

int nv_src_g_seek_time(NvG *s, long long t, long long *out)
{
    long long t2 = t * 1000 / 9;
    unsigned long long pos;
    if (s->x588 && s->x350) {
        unsigned idx;
        long long tt = ms_to_100ns(s->x338);
        tt += t2;
        int r = nv_g_index(s->index, s->x350, tt, &idx);
        if (NV_FAILED(r))
            return r;
        pos = idx * s->x350; pos += s->x35c;
    } else {
        if (__builtin_expect(!s->x350 || !s->x330 || !s->x328, 0))
            return 0x8000000a;
        pos = t2 * s->x328 / s->x330 * s->x350 + s->x35c;
    }
    int r = nv_g_seek(s->demux, pos);
    if (__builtin_expect(NV_FAILED(r), 0))
        return r;
    NvBuf *b;
    if (s->x340) {
        s->x348 = 1;
        do {
            r = nv_g_process(s->demux);
            if (NV_FAILED(r))
                return r;
        } while (s->x348 || !s->p2);
        b = s->p2;
    } else if (s->x344) {
        s->x34c = 1;
        do {
            r = nv_g_process(s->demux);
            if (NV_FAILED(r))
                return r;
        } while (s->x34c || !s->p3);
        b = s->p3;
    } else {
        return 0x8000000a;
    }
    *out = b->pts;
    s->p0.release();
    s->p1.release();
    s->p2.release();
    s->p3.release();
    r = nv_g_seek(s->demux, pos);
    if (NV_FAILED(r))
        return r;
    return 0;
}
