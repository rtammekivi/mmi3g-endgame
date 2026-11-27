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

struct NvAc3;
struct NvAc3Vt {
    void *v[17];
    int (*f17)(NvAc3 *s);
};

struct NvAc3 {
    NvAc3Vt *vt;
    char pad4[0x84];
    char ev[0x18];
    NvPtr<NvBuf> ptr;
    char pada4[0xc0];
    int x164;
};

struct NvAc3Hdr {
    int x0[4];
    unsigned x10;
};

int nv_ev_read(void *e, unsigned long long n, unsigned char *buf, unsigned long long *got) __asm__("FUN_0819cb20");
int nv_ev_tell(void *e, unsigned long long *pos) __asm__("FUN_0819be40");
int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_ac3_hdr_parse(void *hdr, unsigned char *w) __asm__("FUN_08104e60");

int nv_ac3_src_reset(NvAc3 *s) __asm__("FUN_08104cc0");
int nv_ac3_src_reset(NvAc3 *s)
{
    s->x164 = 0;
    return 0;
}

int nv_ac3_src_release(NvAc3 *s) __asm__("FUN_08104ce0");
int nv_ac3_src_release(NvAc3 *s)
{
    s->ptr.release();
    return 0;
}

int nv_ac3_src_call17(NvAc3 *s) __asm__("FUN_08104d20");
int nv_ac3_src_call17(NvAc3 *s)
{
    return s->vt->f17(s);
}

int nv_ac3_sync(NvAc3 *s, int n, void *hdr) __asm__("FUN_08104d40");
int nv_ac3_sync(NvAc3 *s, int n, void *hdr)
{
    unsigned char w[8] = { 0 };
    unsigned long long got;
    while (n--) {
        int r = nv_ev_read(s->ev, 1, &w[7], &got);
        if (NV_FAILED(r))
            return r;
        if (nv_ac3_hdr_parse(hdr, w))
            return 0;
        memmove(w, w + 1, 7);
    }
    return 0x80000018;
}

int nv_ac3_step_back(NvAc3 *s, int x, NvAc3Hdr *h) __asm__("FUN_08104de0");
int nv_ac3_step_back(NvAc3 *s, int x, NvAc3Hdr *h)
{
    unsigned long long pos;
    nv_ev_tell(s->ev, &pos);
    if (__builtin_expect(pos > h->x10, 1)) {
        pos -= h->x10;
        int r = nv_ev_seek(s->ev, pos);
        if (r < 0)
            return r;
        return 0;
    }
    return 0x8000001c;
}
