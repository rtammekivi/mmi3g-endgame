/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvBuf;
struct NvBufVt {
    void *v0;
    int (*release)(NvBuf *b);
};
struct NvBuf {
    NvBufVt *vt;
};

template <class T> struct NvPtr {
    T *m_pT;
    void release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->vt->release(p);
        }
    }
};

struct NvG {
    void *vt;
    char pad4[0x260];
    char ev[0x1c];
    char pad280[0x8c];
    NvPtr<NvBuf> p0;
    NvPtr<NvBuf> p1;
    NvPtr<NvBuf> p2;
    NvPtr<NvBuf> p3;
    char pad31c[0xc];
    unsigned long long x328;
    unsigned long long x330;
    unsigned long long x338;
    char pad340[8];
    int x348;
    int x34c;
    int x350;
};

struct NvGInfo {
    char pad0[0x44];
    unsigned long long b;
    unsigned long long c;
    char pad54[8];
    unsigned long long a;
    int flags;
    int __attribute__((may_alias)) x68;
    int x6c;
};

int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_ev_read(void *e, unsigned long long n, unsigned char *buf, unsigned long long *got) __asm__("FUN_0819cb20");

int nv_src_g_flags(NvG *s) __asm__("FUN_080feac0");
int nv_src_g_flags(NvG *s)
{
    s->x348 = 1;
    s->x34c = 1;
    return 0;
}

int nv_src_g_release(NvG *s) __asm__("FUN_080feae0");
int nv_src_g_release(NvG *s)
{
    s->p0.release();
    s->p1.release();
    s->p2.release();
    s->p3.release();
    return 0;
}

int nv_src_g_read(NvG *s, unsigned char *buf, unsigned n, unsigned *out) __asm__("FUN_080feb60");
int nv_src_g_read(NvG *s, unsigned char *buf, unsigned n, unsigned *out)
{
    unsigned char tmp[0x400];
    if (buf) {
        unsigned long long got;
        int r = nv_ev_read(s->ev, n, buf, &got);
        if (NV_FAILED(r))
            return r;
        *out = got;
        return 0;
    }
    *out = 0;
    while (n) {
        unsigned c = n > 0x400 ? 0x400 : n;
        unsigned long long got = 0;
        int r = nv_ev_read(s->ev, c, tmp, &got);
        if (NV_FAILED(r))
            return r;
        n -= got;
        *out += got;
    }
    return 0;
}

int nv_src_g_seek(NvG *s, unsigned long long pos) __asm__("FUN_080fec20");
int nv_src_g_seek(NvG *s, unsigned long long pos)
{
    int r = nv_ev_seek(s->ev, pos);
    if (r < 0)
        return r;
    return 0;
}

int nv_src_g_set_info(NvG *s, const NvGInfo *i) __asm__("FUN_080fec40");
int nv_src_g_set_info(NvG *s, const NvGInfo *i)
{
    s->x338 = i->a;
    if (__builtin_expect(i->flags & 1, 0)) {
        s->x328 = 0;
        s->x330 = 0;
    } else {
        s->x328 = i->b;
        s->x330 = i->c - s->x338 * 10000;
    }
    if (i->x68 && i->x68 == i->x6c)
        s->x350 = i->x68;
    else
        s->x350 = 0;
    return 0;
}
