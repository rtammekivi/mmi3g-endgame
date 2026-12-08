/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c _ZNSs6assignEPKcj=0x08044fe8 _ZNSs4_Rep11_S_terminalE=0x08380540 strlen=0x08045d20 */
extern "C" {
unsigned strlen(const char *s);
int fprintf(void *f, const char *fmt, ...);
}
extern const char s_m_pt[] __asm__("s_082adefc");
extern const char s_not_m_pt[] __asm__("s_082adf1c");
extern const char s_assert[] __asm__("s_082adeb8");
extern const char s_nvptr_h[] __asm__("s_082adf04");
#define NV_STDERR ((void *)0x08380678)
struct NvStr {
    struct Rep {
        static const char terminal __asm__("_ZNSs4_Rep11_S_terminalE");
        unsigned len;
        unsigned cap;
        int ref;
    };
    char *p;
    char *data() const { return p; }
    Rep *rep() const { return &((reinterpret_cast<Rep *>(data()))[-1]); }
    unsigned size() const { return rep()->len; }
    NvStr &assign(const char *s, unsigned n) __asm__("_ZNSs6assignEPKcj");
    NvStr &assign(const char *s) { return assign(s, strlen(s)); }
    const char *c_str() const
    {
        unsigned n = size();
        data()[n] = Rep::terminal;
        return data();
    }
};
static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }
struct NvSrcInfo {
    int size;
    int x4;
    int x8;
    int a;
    int c;
    int b;
    int pad[8];
    int valid;
};
struct NvSrcCfg {
    char pad0[16];
    int a;
    int b;
    int c;
};
struct NvSrcOwner {
    char pad0[8];
    void *owner;
};
struct NvSrc {
    void *vt;
    char pad4[0x78];
    NvSrcOwner o;
    char dev[0x20];
    char ev[0x14];
    NvSrcCfg cfg;
};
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
    long long dur;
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
    int (*eos)(NvOwner *o);
    void (*error)(NvOwner *o, int r);
};
struct NvOwner {
    NvOwnerVt *vt;
};
struct NvSrcOwnerN {
    char pad0[8];
    NvOwner *owner;
};
struct NvRead {
    int a;
    int b;
    int len;
    int more;
};
struct NvSrcN;
struct NvSrcNVt {
    void *v[17];
    int (*f17)(NvSrcN *s);
};
struct NvSrcBaseN {
    NvSrcNVt *vt;
    char pad4[0x78];
};
struct NvSrcHostN {
    char pad0[8];
    NvOwner *owner;
    int Poll(NvBuf *b) { return owner->vt->poll(owner, b); }
    void Eos() { owner->vt->eos(owner); }
    void Error(int r) { owner->vt->error(owner, r); }
};
struct NvSrcN : NvSrcBaseN, NvSrcHostN {
    char dev[0x20];
    char ev[0x18];
    NvPtr<NvBuf> ptr;
    NvStr name;
    int mode;
    char pad[0xc];
    char queue[4];
    int process() __asm__("FUN_080e3b40");
};
int nv_ev_init(void *e, int x) __asm__("FUN_0819b8e0");
int nv_ev_destroy(void *e) __asm__("FUN_0819bba0");
int nv_ev_set(void *e, int a, int b) __asm__("FUN_0819bca0");
int nv_dev_attach(void *d, void *e) __asm__("FUN_081986c0");
int nv_dev_close(void *d) __asm__("FUN_081986e0");
int nv_dev_open_name(void *d, const char *s) __asm__("FUN_08198700");
int nv_queue_init(void *q, int size) __asm__("FUN_08106b80");
int nv_queue_destroy(void *q) __asm__("FUN_08106ba0");
int nv_queue_get(void *q, NvBuf **b) __asm__("FUN_08106bc0");
int nv_ev_wait(void *e, NvRead *r) __asm__("FUN_0819be40");
int nv_ev_read(void *e, int size, int x, int id, int *len) __asm__("FUN_0819cb20");
void nv_src_stop(NvSrcN *s, int x) __asm__("FUN_080f77a0");
int NvSrcN:: process()
{
    register int pin_d0 __asm__("r7");
    NvRead rd;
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
    r = nv_ev_wait(ev, &rd);
    if (NV_FAILED(r)) {
        Error(r);
        nv_src_stop(this, 0);
        ptr.release();
        return 1;
    }
    ptr->pts = 0;
    ptr->dur = 0;
    r = nv_ev_read(ev, 0x800, 0, ptr->id, &rd.len);
    __asm__ volatile ("" : "=r" (pin_d0));
    if (r == (int)0x8000001c) {
        int l = rd.len;
        if (rd.more == 0) if (l == 0) {
            Eos();
            goto stop;
        }
    }
    if (NV_FAILED(r) && r != (int)0x8000001c) {
        __asm__ ("" : : "r" (pin_d0));
        Error(r);
    stop:
        nv_src_stop(this, 0);
        ptr.release();
        return 1;
    }
    ptr->len = rd.len;
    return 1;
}
