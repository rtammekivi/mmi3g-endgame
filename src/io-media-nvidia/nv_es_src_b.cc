/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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

struct NvEsCtl;
struct NvEsCtlVt {
    void *v[5];
    void (*done)(NvEsCtl *c);
};
struct NvEsCtl {
    NvEsCtlVt *vt;
};

struct NvEsOwner {
    int x0[3];
    NvEsCtl *ctl;
};

struct NvEsB;
struct NvEsBVt {
    void *v[17];
    int (*f17)(NvEsB *s);
};

struct NvEsB {
    NvEsBVt *vt;
    char pad4[0x78];
    NvEsOwner o;
    char pad8c[0x158];
    NvPtr<NvBuf> ptr;
    char pad1e8[0x1c];
    char info[4];
};

void nv_es_info_reset(void *p) __asm__("FUN_08120aa0");
void nv_src_notify(NvEsB *s, int x) __asm__("FUN_080f77a0");

int nv_es_src_zero(NvEsB *s) __asm__("FUN_080ee620");
int nv_es_src_zero(NvEsB *s)
{
    return 0;
}

int nv_es_src_release(NvEsB *s) __asm__("FUN_080ee640");
int nv_es_src_release(NvEsB *s)
{
    s->ptr.release();
    return 0;
}

int nv_es_src_reset(NvEsB *s) __asm__("FUN_080ee680");
int nv_es_src_reset(NvEsB *s)
{
    nv_es_info_reset(s->info);
    return 0;
}

int nv_es_src_done(NvEsB *s) __asm__("FUN_080ee6a0");
int nv_es_src_done(NvEsB *s)
{
    s->o.ctl->vt->done(s->o.ctl);
    nv_src_notify(s, 0);
    return 0;
}

int nv_es_src_call17(NvEsB *s) __asm__("FUN_080ee6e0");
int nv_es_src_call17(NvEsB *s)
{
    return s->vt->f17(s);
}
