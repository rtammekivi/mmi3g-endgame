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

struct NvSrcC;
struct NvSrcCVt {
    void *v[17];
    int (*f17)(NvSrcC *s);
};

struct NvSrcC {
    NvSrcCVt *vt;
    char pad4[0xbc];
    NvPtr<NvBuf> ptr;
};

int nv_src_c_zero(NvSrcC *s) __asm__("FUN_080e5840");
int nv_src_c_zero(NvSrcC *s)
{
    return 0;
}

int nv_src_c_release(NvSrcC *s) __asm__("FUN_080e5860");
int nv_src_c_release(NvSrcC *s)
{
    s->ptr.release();
    return 0;
}

int nv_src_c_call17(NvSrcC *s) __asm__("FUN_080e58a0");
int nv_src_c_call17(NvSrcC *s)
{
    return s->vt->f17(s);
}
