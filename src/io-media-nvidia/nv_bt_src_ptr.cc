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

struct NvBtSrc;
struct NvBtSrcVt {
    void *v[17];
    int (*f17)(NvBtSrc *s);
};

struct NvBtSrc {
    NvBtSrcVt *vt;
    char pad4[0x88];
    NvPtr<NvBuf> ptr;
};

int nv_bt_src_zero(NvBtSrc *s) __asm__("FUN_080f6220");
int nv_bt_src_zero(NvBtSrc *s)
{
    return 0;
}

int nv_bt_src_release(NvBtSrc *s) __asm__("FUN_080f6240");
int nv_bt_src_release(NvBtSrc *s)
{
    s->ptr.release();
    return 0;
}

int nv_bt_src_call17(NvBtSrc *s) __asm__("FUN_080f6280");
int nv_bt_src_call17(NvBtSrc *s)
{
    return s->vt->f17(s);
}
