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

int nv_adec_unsupported(nv_adec *a) __asm__("FUN_080df560");
int nv_adec_unsupported(nv_adec *a)
{
    return 0x8000000a;
}

int nv_adec_set_ext(nv_adec *a, void *ext, int b) __asm__("FUN_080df580");
int nv_adec_set_ext(nv_adec *a, void *ext, int b)
{
    a->d.ext = ext;
    return nv_adec_base_set(a->base, b);
}
