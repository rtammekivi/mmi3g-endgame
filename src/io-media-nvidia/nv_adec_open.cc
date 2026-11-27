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

static inline bool NV_FAILED(int r) { return r < 0; }

int nv_lock(void *l, int t) __asm__("FUN_08106b80");

int nv_adec_open(nv_adec *a, int cfg) __asm__("FUN_080df5a0");
int nv_adec_open(nv_adec *a, int cfg)
{
    int r = nv_lock(a->lock, 0x20000);
    if (NV_FAILED(r))
        return r;
    r = a->d.dsp->vt->open(a->d.dsp, &a->d.h, &a->d.caps, cfg);
    if (r)
        return r;
    a->d.cfg = cfg;
    return 0;
}
