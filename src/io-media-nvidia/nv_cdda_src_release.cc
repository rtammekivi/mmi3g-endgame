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

struct NvCdSrc;
struct NvCdVt {
    void *v[17];
    int (*f17)(NvCdSrc *s);
};

struct NvCdSrc {
    NvCdVt *vt;
    char pad4[0xb0];
    NvPtr<NvBuf> ptr;
};

int nv_cd_src_zero(NvCdSrc *s) __asm__("FUN_080f47a0");
int nv_cd_src_zero(NvCdSrc *s)
{
    return 0;
}

int nv_cd_src_release(NvCdSrc *s) __asm__("FUN_080f47c0");
int nv_cd_src_release(NvCdSrc *s)
{
    s->ptr.release();
    return 0;
}

int nv_cd_src_call17(NvCdSrc *s) __asm__("FUN_080f4800");
int nv_cd_src_call17(NvCdSrc *s)
{
    return s->vt->f17(s);
}
