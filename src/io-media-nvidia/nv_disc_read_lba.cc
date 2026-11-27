/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct FmDev {
    virtual void d0();
    virtual void d1();
    virtual int read(unsigned lba, int n);
};

struct FmDiscReader {
    void *vptr;
    FmDev *dev;
};

int fm_disc_read(FmDiscReader *r, int unused, long long off, int unused2, int n, long *bsize) __asm__("FUN_08180d40");
int fm_disc_read(FmDiscReader *r, int unused, long long off, int unused2, int n, long *bsize)
{
    unsigned lba = off >> 11;
    FmDev *d = r->dev;
    *bsize = 0x800;
    return d->read(lba, n);
}
