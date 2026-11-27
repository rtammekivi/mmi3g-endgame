/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c */
extern "C" {
int fprintf(void *f, const char *fmt, ...);
}

extern const char s_m_pt[] __asm__("s_082a8abc");
extern const char s_assert[] __asm__("s_082a8ac4");
extern const char s_nvptr_h[] __asm__("s_082a8ae4");

#define NV_STDERR ((void *)0x08380678)

struct NvAtapi;
struct NvAtapiVt {
    void *v[9];
    int (*close)(NvAtapi *a);
};
struct NvAtapi {
    NvAtapiVt *vt;
    int Close() { return vt->close(this); }
};

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
};

struct DvdDrive {
    void *vt;
    char pad4[0x81c];
    NvPtr<NvAtapi> atapi;
};

int dvd_atapi_close(DvdDrive *d) __asm__("FUN_080ca220");
int dvd_atapi_close(DvdDrive *d)
{
    return d->atapi->Close();
}
