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

int nv_adec_base_set(void *base, int b) __asm__("FUN_080e1140");
int nv_lock(void *l, int t) __asm__("FUN_08106b80");
int nv_unlock(void *l) __asm__("FUN_08106ba0");

int nv_adec_close(nv_adec *a) __asm__("FUN_080df620");
int nv_adec_close(nv_adec *a)
{
    nv_adec_dsp *d = &a->d;
    int r = d->dsp->vt->close(d->dsp, d->h);
    if (r)
        return r;
    nv_unlock(a->lock);
    d->ext = 0;
    return 0;
}
