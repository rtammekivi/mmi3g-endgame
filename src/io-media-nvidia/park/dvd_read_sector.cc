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

int dvd_read_sector(DvdDrive *d, int lba, void *buf) __asm__("FUN_080c93a0");
int dvd_read_sector(DvdDrive *d, int lba, void *buf)
{
    unsigned char cdb[10] = { 0 };
    cdb[3] = lba >> 16;
    cdb[0] = 0x28;
    cdb[2] = lba >> 24;
    cdb[4] = lba >> 8;
    cdb[5] = lba;
    cdb[7] = 0;
    cdb[8] = 1;
    if (__builtin_expect(d->atapi->Command(cdb, 10, buf, 0x800, 1) < 0, 1))
        return 0x8000000b;
    return 0;
}
