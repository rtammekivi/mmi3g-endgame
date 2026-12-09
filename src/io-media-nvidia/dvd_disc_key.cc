/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 fprintf=0x0804557c */
extern "C" {
void *memset(void *d, int c, unsigned int n);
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

int dvd_read_disc_key(DvdDrive *d, int agid, unsigned char *key, unsigned char *out) __asm__("FUN_080c9000");
int dvd_read_disc_key(DvdDrive *d, int agid, unsigned char *key, unsigned char *out)
{
    int s = 6;
    unsigned char cdb[12] = { 0 };
    unsigned char buf[0x804];
    memset(buf, 0, 0x804);
    cdb[0] = 0xad;
    cdb[7] = 2;
    cdb[10] = agid << s;
    cdb[8] = 8;
    cdb[9] = 4;
    bool ok = d->atapi->Command(cdb, 12, buf, 0x804, 1) >= 0;
    if (ok) {
        for (unsigned int i = 0; i < 0x800; i++)
            out[i] = buf[4 + i] ^ key[4 - i % 5];
        return 0;
    }
    return 0x8000000b;
}
