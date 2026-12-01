/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" int fprintf(void *f, const char *fmt, ...);
__asm__(".set fprintf, 0x0804557c");

extern const char s_cb_assert[] __asm__("s_082b7704");
extern const char s_cb_nvptr_h[] __asm__("s_082b76ec");
extern const char s_cb_m_pt[] __asm__("s_082b76e4");

#define NV_STDERR ((void *)0x08380678)

template <class T> struct NvPtr {
    T *m_pT;
    NvPtr() : m_pT(0) {}
    ~NvPtr()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
    void Release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
    T **operator&()
    {
        (m_pT == 0) || (fprintf(NV_STDERR, s_cb_assert, s_cb_nvptr_h, 0x86, s_cb_m_pt) && --*(volatile int *)0);
        return &m_pT;
    }
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_cb_assert, s_cb_nvptr_h, 0x85, s_cb_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
};

struct NvtiBuf {
    virtual void AddRef();
    virtual int Release();
    char d[16];
    long long time;
    char d2[16];
    int x44;
};

struct NvtiSink {
    virtual void s0(), s1(), s2(), s3(), s4(), s5(), s6(), s7(), s8(), s9(), s10(), s11(), s12(), s13(), s14(), s15(),
        s16(), s17();
    virtual void Deliver(long long t);
};

struct NvtiCBuffersClient {
    int Get(NvtiBuf **out, char *d, unsigned n) __asm__("FUN_08106a00");
    char d[80];
};

struct NvtiAudioCb {
    void *vt;
    NvtiSink *sink;
    int owner;
    NvtiCBuffersClient bufs;
    int Submit(char *d, unsigned n, int x, long long t) __asm__("FUN_0817b1a0");
};

int NvtiAudioCb::Submit(char *d, unsigned n, int x, long long t)
{
    NvPtr<NvtiBuf> buf;
    int hr = bufs.Get(&buf, d, n);
    if (__builtin_expect(hr < 0, 1))
        return hr;
    buf->time = t;
    buf->x44 = x;
    sink->Deliver(buf->time);
    buf.Release();
    return 0;
}
