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

struct NvSrcN;
struct NvSrcNVt {
    void *v[17];
    int (*f17)(NvSrcN *s);
};

struct NvSrcN {
    NvSrcNVt *vt;
    char pad4[0xbc];
    NvPtr<NvBuf> ptr;
};

int nv_src_zero(NvSrcN *s) __asm__("FUN_080e3f20");
int nv_src_zero(NvSrcN *s)
{
    return 0;
}

int nv_src_release(NvSrcN *s) __asm__("FUN_080e3f40");
int nv_src_release(NvSrcN *s)
{
    s->ptr.release();
    return 0;
}

int nv_src_call17(NvSrcN *s) __asm__("FUN_080e3f80");
int nv_src_call17(NvSrcN *s)
{
    return s->vt->f17(s);
}
