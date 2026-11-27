/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c */
extern "C" {
int fprintf(void *f, const char *fmt, ...);
}

extern const char s_m_pt[] __asm__("s_082a8abc");
extern const char s_assert[] __asm__("s_082a8ac4");
extern const char s_nvptr_h[] __asm__("s_082a8ae4");

#define NV_STDERR ((void *)0x08380678)

struct NvAtapi {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int Command(unsigned char *cdb, int cdblen, unsigned char *buf, int len, int dir);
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

int dvd_report_title_key(DvdDrive *d, int agid, unsigned int lba, unsigned char *key, unsigned char *out) __asm__("FUN_080c9140");
int dvd_report_title_key(DvdDrive *d, int agid, unsigned int lba, unsigned char *key, unsigned char *out)
{
    unsigned char cdb[12] = { 0 };
    unsigned char buf[12] = { 0 };
    cdb[0] = 0xa4;
    cdb[10] = (agid << 6) | 4;
    cdb[8] = 0;
    cdb[9] = 12;
    cdb[2] = lba >> 24;
    cdb[3] = lba >> 16;
    cdb[4] = lba >> 8;
    cdb[5] = lba;
    bool ok = d->atapi->Command(cdb, 12, buf, 12, 1) >= 0;
    if (ok) {
        for (unsigned int i = 0; i < 5; i++)
            out[i] = buf[5 + i] ^ key[4 - i % 5];
        return 0;
    }
    return 0x8000000b;
}
