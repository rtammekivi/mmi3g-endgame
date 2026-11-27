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
    void *v[6];
    int (*command)(NvAtapi *a, unsigned char *cdb, int cdblen, void *buf, int len, int dir);
    int (*fpga_key)(NvAtapi *a, char *key);
    int (*select)(NvAtapi *a);
};
struct NvAtapi {
    NvAtapiVt *vt;
    int Command(unsigned char *cdb, int cdblen, void *buf, int len, int dir)
    {
        return vt->command(this, cdb, cdblen, buf, len, dir);
    }
    int FpgaKey(char *key) { return vt->fpga_key(this, key); }
    int Select() { return vt->select(this); }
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

int dvd_fpga_key(DvdDrive *d, char *key) __asm__("FUN_080c92a0");
int dvd_fpga_key(DvdDrive *d, char *key)
{
    return d->atapi->FpgaKey(key);
}

int dvd_select(DvdDrive *d) __asm__("FUN_080c9320");
int dvd_select(DvdDrive *d)
{
    return d->atapi->Select();
}
