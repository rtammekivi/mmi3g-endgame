/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_dsp;
struct nv_dsp_vt {
    int (*open)(nv_dsp *s, int *h, int *caps, int cfg);
    int (*close)(nv_dsp *s, int h);
    int (*f2)(nv_dsp *s);
    int (*start)(nv_dsp *s, int h);
    int (*stop)(nv_dsp *s, int h);
};
struct nv_dsp {
    nv_dsp_vt *vt;
};

struct nv_adec_dsp {
    char pad0[12];
    int caps;
    char pad10[4];
    int h;
    void *ext;
    int cfg;
    nv_dsp *dsp;
};

struct nv_adec {
    void *vt;
    char pad4[4];
    char base[0xb4];
    nv_adec_dsp d;
    char pade0[0x65c];
    char lock[4];
};

int nv_adec_start(nv_adec *a) __asm__("FUN_080df680");
int nv_adec_start(nv_adec *a)
{
    nv_adec_dsp *d = &a->d;
    int r = d->dsp->vt->start(d->dsp, d->h);
    if (r)
        return r;
    return 0;
}

int nv_adec_stop(nv_adec *a) __asm__("FUN_080df6c0");
int nv_adec_stop(nv_adec *a)
{
    nv_adec_dsp *d = &a->d;
    int r = d->dsp->vt->stop(d->dsp, d->h);
    if (r)
        return r;
    return 0;
}
