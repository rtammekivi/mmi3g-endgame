/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct ts_handle {
    virtual int AddRef();
    virtual int Release();
};

struct ts_fs {
    virtual int Open(void *path, int a, int b, ts_handle **h, int c);
};

ts_fs *ts_fs_get(void) __asm__("FUN_08170040");
int ts_file_attach(void *f, ts_handle *h)  __asm__("FUN_0819bbe0");

extern "C" int fprintf(void *f, const char *fmt, ...);
extern const char s_m_pt[] __asm__("s_082b1738");
extern const char s_assert[] __asm__("s_082b163c");
extern const char s_nvptr_h[] __asm__("s_082b165c");
#define NV_STDERR ((void *)0x08380678)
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
    T **operator&()
    {
        !m_pT || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x86, s_m_pt) && --*(volatile int *)0);
        return &m_pT;
    }
    operator T *() { return m_pT; }
};

struct ts_src {
    char pad[0x94];
    char file[0x18];
};

static inline bool to_bool(int x)
{
    if (x == 0)
        return false;
    return true;
}
static inline bool failed(int r) { return r < 0; }
int nv_ts_restart(ts_src *s, void *arg, int x) __asm__("FUN_080ea5e0");
int nv_ts_restart(ts_src *s, void *arg, int x)
{
    bool b = to_bool(x);
    NvPtr<ts_handle> h;
    int r = ts_fs_get()->Open(arg, 0, 0, &h, b);
    if (failed(r))
        return r;
    r = ts_file_attach(s->file, h);
    if (failed(r))
        return r;
    return 0;
}
