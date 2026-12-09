/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c */
extern "C" {
int fprintf(void *f, const char *fmt, ...);
}
extern const char s_m_pt[] __asm__("s_082ae138");
extern const char s_not_m_pt[] __asm__("s_082ae158");
extern const char s_assert[] __asm__("s_082ae0f8");
extern const char s_nvptr_h[] __asm__("s_082ae140");
#define NV_STDERR ((void *)0x08380678)
static inline bool NV_FAILED(int r) { return r < 0; }
struct NvBuf;
struct NvBufVt {
    void *v0;
    int (*release)(NvBuf *b);
};
struct NvBuf {
    NvBufVt *vt;
    char pad4[8];
    int id;
    int len;
    long long pts;
    long long __attribute__((may_alias)) dur;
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
struct NvOwner;
struct NvOwnerVt {
    void *v[3];
    int (*poll)(NvOwner *o, NvBuf *b);
    void *v4;
    void (*eos)(NvOwner *o);
    void (*error)(NvOwner *o, int r);
};
struct NvOwner {
    NvOwnerVt *vt;
};
struct NvSrcBaseD {
    void *vt;
    char pad4[0x44];
    float speed;
    char pad4c[0x30];
};
struct NvSrcHostD {
    char pad0[8];
    NvOwner *owner;
    int Poll(NvBuf *b) { return owner->vt->poll(owner, b); }
    void Eos() { owner->vt->eos(owner); }
    void Error(int r) { owner->vt->error(owner, r); }
};
struct NvSrcD : NvSrcBaseD, NvSrcHostD {
    char dev[0x20];
    char ev[0x18];
    NvPtr<NvBuf> ptr;
    char padc4[0xc];
    unsigned rate;
    unsigned start;
    unsigned end;
    unsigned xdc;
    unsigned block;
    unsigned __attribute__((may_alias)) pos;
    unsigned skip;
    unsigned step0;
    unsigned step;
    char queue[4];
    int process() __asm__("FUN_080e52e0");
};
__asm__(".set __divdi3, FUN_08045630");
int nv_queue_get(void *q, NvBuf **b) __asm__("FUN_08106bc0");
int nv_ev_tell(void *e, unsigned long long *pos) __asm__("FUN_0819be40");
int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_ev_read(void *e, unsigned long long n, void *buf, unsigned long long *got) __asm__("FUN_0819cb20");
void nv_src_stop(NvSrcD *s, int x) __asm__("FUN_080f77a0");
int NvSrcD:: process()
{
    unsigned long long pos;
    unsigned long long got;
    int r;
    if (ptr.get() != 0) {
        r = Poll(ptr.get());
        if (r == (int)0x80000012)
            return 0;
        if (NV_FAILED(r)) {
            Error(r);
            nv_src_stop(this, 0);
            ptr.release();
            return 1;
        }
        ptr.release();
    }
    r = nv_queue_get(queue, &ptr);
    if (r == (int)0x80000012)
        return 0;
    if (NV_FAILED(r)) {
        Error(r);
        nv_src_stop(this, 0);
        return 1;
    }
    r = nv_ev_tell(ev, &pos);
    if (NV_FAILED(r)) {
        Error(r);
        nv_src_stop(this, 0);
        ptr.release();
        return 1;
    }
    if (this->pos != 0) {
        if (speed > 0.0) {
            pos += this->pos * block;
        } else {
            unsigned d = this->pos * block;
            if (pos < d) {
                Eos();
                nv_src_stop(this, 0);
                ptr.release();
                return 1;
            }
            pos -= d;
        }
        this->pos = 0;
        r = nv_ev_seek(ev, pos);
        if (NV_FAILED(r)) {
            Error(r);
            nv_src_stop(this, 0);
            ptr.release();
            return 1;
        }
    }
    if (--step0 == 0) {
        this->pos = skip;
        step0 = step;
    }
    unsigned long long q = pos / 4;
    ptr->pts = (long long)q * 90000 / rate;
    ptr->dur = pos;
    unsigned n = end - ((unsigned)pos - start);
    if (n > block)
        n = block;
    else if (n == 0) {
        Eos();
        nv_src_stop(this, 0);
        ptr.release();
        return 1;
    }
    r = nv_ev_read(ev, n, (void *)ptr->id, &got);
    if (r == (int)0x8000001c && got == 0) {
        Eos();
        goto stop;
    }
    if (NV_FAILED(r) && r != (int)0x8000001c) {
        Error(r);
    stop:
        nv_src_stop(this, 0);
        ptr.release();
        return 1;
    }
    ptr->len = got;
    return 1;
}
