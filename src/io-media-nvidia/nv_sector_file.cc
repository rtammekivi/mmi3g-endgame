/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c */
extern "C" {
int fprintf(void *f, const char *fmt, ...);
}

extern const char fr_sf_s_m_pt[] __asm__("s_082b9768");
extern const char fr_sf_s_assert[] __asm__("s_082b9770");
extern const char fr_sf_s_nvptr_h[] __asm__("s_082b9790");

#define FR_SF_STDERR ((void *)0x08380678)

template <class T> struct FrSfPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(FR_SF_STDERR, fr_sf_s_assert, fr_sf_s_nvptr_h, 0x85, fr_sf_s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
};

struct FrSfDev {
    virtual int AddRef();
    virtual int Release();
    virtual int m2();
    virtual int m3();
    virtual int ReadSectors(unsigned sector, unsigned count, void *buf, unsigned len);
};

struct FrSf {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int Select(int a, long long off);
    virtual int SetOffset2(int lo, int hi);
    virtual int m7();
    virtual int m8();
    virtual int m9();
    virtual int m10();
    virtual int GetData(void *buf, int len, int flags, long long *n);
    int x4;
    int x8;
    int x12;
    int x16;
    FrSfPtr<FrSfDev> dev;
    int x24;
    int x28;
    unsigned size;
    unsigned start;
    unsigned pos;
};

int fr_sf_zero(FrSf *f) __asm__("FUN_0819dba0");
int fr_sf_zero(FrSf *f)
{
    return 0;
}

int fr_sf_close(FrSf *f) __asm__("FUN_0819dbc0");
int fr_sf_close(FrSf *f)
{
    FrSfDev *d = f->dev.m_pT;
    if (d) {
        f->dev.m_pT = 0;
        d->Release();
    }
    return 0;
}

int fr_sf_not_impl(FrSf *f)
{
    return 0x8000000b;
}

int fr_sf_prepare(FrSf *f, int a, long long off) __asm__("FUN_0819de60");
int fr_sf_prepare_size(FrSf *f, int a, long long *size, int c) __asm__("FUN_0819de60");

int fr_sf_prepare2(FrSf *f, int a, int lo, int hi) __asm__("FUN_0819de60");
int fr_sf_open(FrSf *f, int a, int lo, int hi) __asm__("FUN_0819dc00");
int fr_sf_open(FrSf *f, int a, int lo, int hi)
{
    int r = fr_sf_prepare2(f, a, lo, hi);
    if (__builtin_expect(r < 0, 1))
        return r;
    return f->SetOffset2(lo, hi);
}

int fr_sf_set_offset(FrSf *f, unsigned off) __asm__("FUN_0819dc60");
int fr_sf_set_offset(FrSf *f, unsigned off)
{
    f->pos = off / 2352 * 2352;
    return 0;
}

int fr_sf_get_offset(FrSf *f, long long *off) __asm__("FUN_0819dc80");
int fr_sf_get_offset(FrSf *f, long long *off)
{
    *off = f->pos;
    return 0;
}

int fr_sf_open_size(FrSf *f, int a, long long *size, int c) __asm__("FUN_0819dca0");
int fr_sf_open_size(FrSf *f, int a, long long *size, int c)
{
    int r = fr_sf_prepare_size(f, a, size, c);
    if (r < 0)
        return r;
    *size = f->size;
    return 0;
}

int fr_sf_read(FrSf *f, long long len, void *buf, long long *n) __asm__("FUN_0819dce0");
int fr_sf_read(FrSf *f, long long len, void *buf, long long *n)
{
    *n = 0;
    unsigned sector = (f->start + f->pos) / 2352;
    unsigned cnt = (unsigned)len / 2352;
    if ((unsigned)len % 2352)
        cnt++;
    if (f->pos >= f->size)
        return 0x8000001c;
    int r = f->dev->ReadSectors(sector, cnt, buf, (unsigned)len);
    if (r < 0)
        return r;
    *n = len;
    f->pos += len;
    return 0;
}

int fr_sf_get_data_at(FrSf *f, int lo, int hi, int flags, void *buf, int len, long long *nread) __asm__("FUN_0819dde0");
int fr_sf_get_data_at(FrSf *f, int lo, int hi, int flags, void *buf, int len, long long *nread)
{
    int r = f->SetOffset2(lo, hi);
    if (__builtin_expect(r < 0, 1))
        return r;
    return f->GetData(buf, len, flags, nread);
}

int fr_sf_get_data_sel(FrSf *f, int a, long long off, void *buf, int len, int flags, long long *nread) __asm__("FUN_0819de20");
int fr_sf_get_data_sel(FrSf *f, int a, long long off, void *buf, int len, int flags, long long *nread)
{
    int r = f->Select(a, off);
    if (__builtin_expect(r < 0, 1))
        return r;
    return f->GetData(buf, len, flags, nread);
}
