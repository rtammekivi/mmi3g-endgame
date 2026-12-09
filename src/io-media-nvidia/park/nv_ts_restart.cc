/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct ts_handle {
    virtual int AddRef();
    virtual int Release();
};

struct ts_fs {
    virtual int Open(void *path, int a, int b, ts_handle **h, int c);
};

ts_fs *ts_fs_get(void) __asm__("FUN_08170040");
int ts_file_attach(void *f, ts_handle *h) __asm__("FUN_0819bbe0");

template <class T> struct NvPtr {
    T *m_pT;
    NvPtr() : m_pT(0) {}
    ~NvPtr()
    {
        if (T *p = m_pT) {
            m_pT = 0;
            p->Release();
        }
    }
};

struct ts_src {
    char pad[0x94];
    char file[0x18];
};

int nv_ts_restart(ts_src *s, void *arg, int x) __asm__("FUN_080ea5e0");
static inline bool NV_FAILED(int r) { return r < 0; }

int nv_ts_restart(ts_src *s, void *arg, int x)
{
    int r;
    __asm__ volatile ("" : : "r" (r));
    NvPtr<ts_handle> h;
    r = ts_fs_get()->Open(arg, 0, 0, &h.m_pT, x != 0);
    __asm__ volatile ("" : : "r" (r));
    if (NV_FAILED(r))
        return r;
    r = ts_file_attach(s->file, h.m_pT);
    if (NV_FAILED(r))
        return r;
    return r;
}
