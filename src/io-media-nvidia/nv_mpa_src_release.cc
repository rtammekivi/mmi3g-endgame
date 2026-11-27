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

struct NvMpaSrc;
struct NvMpaVt {
    void *v[17];
    int (*f17)(NvMpaSrc *s);
};

struct NvMpaSrc {
    NvMpaVt *vt;
    char pad4[0xbc];
    NvPtr<NvBuf> ptr;
    char padc4[0xf8];
    int x1bc;
};

int nv_mpa_src_clear(NvMpaSrc *s) __asm__("FUN_080f0140");
int nv_mpa_src_clear(NvMpaSrc *s)
{
    s->x1bc = 0;
    return 0;
}

int nv_mpa_src_release(NvMpaSrc *s) __asm__("FUN_080f0160");
int nv_mpa_src_release(NvMpaSrc *s)
{
    s->ptr.release();
    return 0;
}

int nv_mpa_src_call17(NvMpaSrc *s) __asm__("FUN_080f01a0");
int nv_mpa_src_call17(NvMpaSrc *s)
{
    return s->vt->f17(s);
}
