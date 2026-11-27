/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c */
extern "C" {
int fprintf(void *f, const char *fmt, ...);
}
extern const char s_assert[] __asm__("s_082aeb24");
extern const char s_not_m_pt[] __asm__("s_082aeb68");
extern const char s_nvptr_h[] __asm__("s_082aeb70");
extern const char s_m_pt[] __asm__("s_082aeb88");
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
    void release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->vt->release(p);
        }
    }
};

struct NvPsCtl;
struct NvPsCtlVt {
    void *v[5];
    void (*done)(NvPsCtl *c);
    int (*fail)(NvPsCtl *c, int err);
};
struct NvPsCtl {
    NvPsCtlVt *vt;
};

struct NvPsOwner {
    char pad0[12];
    NvPsCtl *ctl;
};

struct NvPsPair {
    int x[2];
};

struct NvPsInfo7 {
    int x[7];
};

struct NvPsInfo {
    int x[8];
};

struct NvPs {
    void *vt;
    char pad4[0x78];
    NvPsOwner o;
    char demux[0xc04];
    char ev[0x1c];
    char queue[0x68];
    NvPtr<NvBuf> ptr;
    char pad18[0xd20 - 0xd18];
    int xd20;
    NvPsPair pair;
    NvPsInfo7 info7;
    NvPsInfo info;
};

int nv_queue_get(void *q, NvBuf **b, int t) __asm__("FUN_08106f00");
int nv_ps_check_eos(NvPs *s) __asm__("FUN_080f7780");
void nv_src_notify(NvPs *s, int x) __asm__("FUN_080f77a0");

int nv_ps_src_get(NvPs *s, int x, int t, int *id, NvBuf **b) __asm__("FUN_080ec060");
int nv_ps_src_get(NvPs *s, int x, int t, int *id, NvBuf **b)
{
    s->ptr.release();
    int r = nv_queue_get(s->queue, &s->ptr, t);
    if (NV_FAILED(r))
        return r;
    *id = s->ptr->x4;
    *b = s->ptr.m_pT;
    return 0;
}

int nv_ps_src_set_pair(NvPs *s, const NvPsPair *i) __asm__("FUN_080ec160");
int nv_ps_src_set_pair(NvPs *s, const NvPsPair *i)
{
    s->pair = *i;
    return 0;
}

int nv_ps_src_set_info7(NvPs *s, const NvPsInfo7 *i) __asm__("FUN_080ec180");
int nv_ps_src_set_info7(NvPs *s, const NvPsInfo7 *i)
{
    s->info7 = *i;
    return 0;
}

int nv_ps_src_set_info(NvPs *s, const NvPsInfo *i) __asm__("FUN_080ec1c0");
int nv_ps_src_set_info(NvPs *s, const NvPsInfo *i)
{
    s->info = *i;
    return 0;
}

int nv_ps_src_flag(NvPs *s) __asm__("FUN_080ec200");
int nv_ps_src_flag(NvPs *s)
{
    s->xd20 = 1;
    return 3;
}

int nv_ps_src_eos(NvPs *s) __asm__("FUN_080ec220");
int nv_ps_src_eos(NvPs *s)
{
    if (__builtin_expect(nv_ps_check_eos(s) != 1, 0))
        return 0x80000018;
    s->o.ctl->vt->done(s->o.ctl);
    nv_src_notify(s, 0);
    return 0;
}

int nv_ps_src_fail(NvPs *s, int err) __asm__("FUN_080ec260");
int nv_ps_src_fail(NvPs *s, int err)
{
    s->o.ctl->vt->fail(s->o.ctl, err);
    return 0;
}
