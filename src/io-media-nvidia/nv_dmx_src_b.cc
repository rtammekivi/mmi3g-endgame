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

struct NvDmx;
struct NvDmxVt {
    void *v[17];
    int (*f17)(NvDmx *s);
};

struct NvDmx {
    NvDmxVt *vt;
    char pad4[0xa1c];
    char ev[0x1c];
    char queue[0x68];
    NvPtr<NvBuf> pa;
    NvPtr<NvBuf> pb;
    unsigned long long dur;
};

int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");

int nv_dmx_src_release(NvDmx *s) __asm__("FUN_080f9180");
int nv_dmx_src_release(NvDmx *s)
{
    s->pa.release();
    s->pb.release();
    return 0;
}

int nv_dmx_src_call17(NvDmx *s) __asm__("FUN_080f91c0");
int nv_dmx_src_call17(NvDmx *s)
{
    return s->vt->f17(s);
}

int nv_dmx_src_get_dur(NvDmx *s, int x, unsigned long long *d) __asm__("FUN_080f91e0");
int nv_dmx_src_get_dur(NvDmx *s, int x, unsigned long long *d)
{
    *d = s->dur;
    return 0;
}

int nv_dmx_src_seek_ev(NvDmx *s, int x, unsigned long long pos) __asm__("FUN_080f9200");
int nv_dmx_src_seek_ev(NvDmx *s, int x, unsigned long long pos)
{
    return nv_ev_seek(s->ev, pos);
}
