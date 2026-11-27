/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memmove=0x080450d8 */
extern "C" void *memmove(void *d, const void *s, unsigned n);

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

struct NvAud;
struct NvAudVt {
    void *v[17];
    int (*f17)(NvAud *s);
};

struct NvAud {
    NvAudVt *vt;
    char pad4[0x84];
    char ev[0x18];
    NvPtr<NvBuf> ptr;
    char pada4[0xd4];
    int x178;
};

int nv_ev_read(void *e, unsigned long long n, unsigned char *buf, unsigned long long *got) __asm__("FUN_0819cb20");
int nv_aud_hdr_parse(void *hdr, unsigned char *w) __asm__("FUN_080f31e0");

int nv_aud_src_reset(NvAud *s) __asm__("FUN_080f30a0");
int nv_aud_src_reset(NvAud *s)
{
    s->x178 = 0;
    return 0;
}

int nv_aud_src_release(NvAud *s) __asm__("FUN_080f30c0");
int nv_aud_src_release(NvAud *s)
{
    s->ptr.release();
    return 0;
}

int nv_aud_src_call17(NvAud *s) __asm__("FUN_080f3100");
int nv_aud_src_call17(NvAud *s)
{
    return s->vt->f17(s);
}

int nv_aud_sync(NvAud *s, int n, void *hdr) __asm__("FUN_080f3120");
int nv_aud_sync(NvAud *s, int n, void *hdr)
{
    unsigned char w[11] = { 0 };
    unsigned long long got;
    while (n--) {
        int r = nv_ev_read(s->ev, 1, &w[10], &got);
        if (NV_FAILED(r))
            return r;
        if (nv_aud_hdr_parse(hdr, w))
            return 0;
        memmove(w, w + 1, 10);
    }
    return 0x80000018;
}
