/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvDmxCtl;
struct NvDmxCtlVt {
    void *v0;
    void *v1;
    void *v2;
    int (*seek)(NvDmxCtl *c, void *h, long long pos);
};
struct NvDmxCtl {
    NvDmxCtlVt *vt;
};

struct NvDemux {
    void *h;
    long long pos;
    long long xc;
    int x14;
    char pad18[0x450];
    int opened;
    NvDmxCtl *ctl;
    int x470;
    int x474;
    int x478;
    int x47c;
    int x480;
    int x484;
    int x488;
    double x48c;
    double x494;
    long long x49c;
    int x4a4;
    int x4a8;
    int x4ac;
    int x4b0;
    char pad4b4[0x460];
    int x914;
    int x918;
    long long x91c;
    int x924;
    unsigned char x928;
    char pad929[7];
    unsigned char x930;
    char pad931[3];
    int x934;
    int x938;
    unsigned char *x93c;
    int x940;
    int x944;
    int x948;
    int x94c;
    int x950;
    int x954;
    unsigned char *a958[2];
    int x960;
    int x964;
    int x968;
    int x96c;
    unsigned char *a970[2];
    int x978;
    int x97c;
    int x980;
    int x984;
    int x988;
    unsigned char *x98c;
    int x990;
};

int nv_dmx_open(NvDemux *d, NvDmxCtl *ctl) __asm__("FUN_08113d40");
int nv_dmx_close(NvDemux *d) __asm__("FUN_08113e60");

void nv_dmx_init(NvDemux *d) __asm__("FUN_08113cc0");
void nv_dmx_init(NvDemux *d)
{
    d->opened = 0;
}

void nv_dmx_fini_base(NvDemux *d)
{
    nv_dmx_close(d);
}

void nv_dmx_fini(NvDemux *d) __asm__("FUN_08113d00");
void nv_dmx_fini(NvDemux *d)
{
    nv_dmx_close(d);
}

int nv_dmx_start(NvDemux *d) __asm__("FUN_08113d20");
int nv_dmx_start(NvDemux *d)
{
    return nv_dmx_open(d, d->ctl);
}

