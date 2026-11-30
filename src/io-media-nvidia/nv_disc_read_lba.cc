/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN12FmDiscReaderD1Ev=FUN_08180d80,_ZN12FmDiscReaderD0Ev=FUN_08180e40 -lsda=FUN_08180d80=d_0837ca38,FUN_08180e40=d_0837ca3e */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 _ZTV12FmDiscReader=0x082b8274 _ZTV6FmBase=0x082a8c24 _ZN5FmBufD1Ev=0x08182a40 */
inline void *operator new(unsigned, void *p) throw() { return p; }

struct FmDev {
    virtual void d0();
    virtual void d1();
    virtual int read(unsigned lba, int n);
};

struct FmBase {
    virtual void key();
    virtual ~FmBase() {}
};

struct FmBuf {
    ~FmBuf();
    int x[9];
};

struct FmDiscReader : FmBase {
    virtual void key2() {}
    FmDev *dev;
    FmBuf buf;
    FmDiscReader() {}
};

int fm_disc_read(FmDiscReader *r, int unused, long long off, int unused2, int n, long *bsize) __asm__("FUN_08180d40");
int fm_disc_read(FmDiscReader *r, int unused, long long off, int unused2, int n, long *bsize)
{
    unsigned lba = off >> 11;
    FmDev *d = r->dev;
    *bsize = 0x800;
    return d->read(lba, n);
}

template <class T> void _fdr_root(void *p) { new (p) T(); }
template void _fdr_root<FmDiscReader>(void *p);

__asm__(".set _ZTV12FmDiscReader, 0x082b8274\n\t.set _ZTV6FmBase, 0x082a8c24\n\t.set _ZN5FmBufD1Ev, FUN_08182a40");
