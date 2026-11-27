/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct FqSrc {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int Seek(int a, int b, int c);
};

struct FqDevice {
    void *vt;
    int x4[3];
    FqSrc *src;
};

extern char fq_dev_vtbl __asm__("d_082b94e4");

void fq_base_ctor(FqDevice *d) __asm__("FUN_081810c0");
int fq_dev_rewind(FqDevice *d, int a, int b) __asm__("FUN_08198740");

void fq_dev_ctor1(FqDevice *d) __asm__("FUN_081986a0");
void fq_dev_ctor1(FqDevice *d)
{
    fq_base_ctor(d);
    d->vt = &fq_dev_vtbl;
}

int fq_dev_attach(FqDevice *d, FqSrc *s) __asm__("FUN_081986c0");
int fq_dev_attach(FqDevice *d, FqSrc *s)
{
    d->src = s;
    return 0;
}

int fq_dev_close(FqDevice *d) __asm__("FUN_081986e0");
int fq_dev_close(FqDevice *d)
{
    d->src = 0;
    return 0;
}

static inline bool FQ_FAILED(int r) { return r < 0; }

int fq_dev_start(FqDevice *d, int x) __asm__("FUN_08198700");
int fq_dev_start(FqDevice *d, int x)
{
    int r = d->src->Seek(x, 0, 0);
    if (__builtin_expect(FQ_FAILED(r), 1))
        return r;
    r = fq_dev_rewind(d, 0, 0);
    if (FQ_FAILED(r))
        return r;
    return 0;
}
