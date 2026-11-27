/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct NvDmxDur {
    long long dur;
    int flag;
};

struct NvDmxCtl;
struct NvDmxCtlVt {
    void *v0;
    void *v1;
    void *v2;
    int (*seek)(NvDmxCtl *c, void *h, long long pos);
    int (*need)(NvDmxCtl *c, void *h, int n);
    void *v5;
    void *v6;
    void *v7;
    int (*set_dur)(NvDmxCtl *c, NvDmxDur *d);
};
struct NvDmxCtl {
    NvDmxCtlVt *vt;
};

struct NvDmxIdx {
    unsigned char stream;
    unsigned off;
    long long pos;
    int x10;
};

struct NvDemux {
    void *h;
    long long pos;
    char padc[0x45c];
    int opened;
    NvDmxCtl *ctl;
    int need;
    int state;
    int x478;
    int x47c;
    int x480;
    unsigned x484[2];
    double rate;
    double x494;
    long long dur;
    int x4a4;
    int err;
    int hdr;
    int x4b0;
    int x4b4;
    int x4b8;
    int x4bc[12];
    char pad4ec[0x400];
    short x8ec;
    short x8ee;
    short x8f0;
    short x8f2;
    int x8f4;
    int x8f8;
    long long x8fc;
    char pad904[0x20];
    int x924;
    unsigned char x928;
    char pad929[3];
    int x92c;
    int x930;
    int x934;
    unsigned x938;
    NvDmxIdx *idx;
    int x940;
    int x944;
    int x948;
    int x94c;
    int x950;
    int x954;
    NvDmxIdx *a958[2];
    unsigned x960[2];
    int x968;
    unsigned x96c;
};

int nv_dmx_idx_merge(NvDemux *d) __asm__("FUN_081144a0");

static inline int nv_dmx_seek_ctl(NvDemux *d, long long pos)
{
    NvDmxCtl *c = d->ctl;
    int r = 0x8000000a;
    if (__builtin_expect(c != 0, 0)) {
        r = c->vt->seek(c, d->h, pos);
        if (!r)
            d->pos = pos;
    }
    return r;
}

int nv_dmx_idx_next(NvDemux *d) __asm__("FUN_08114800");
int nv_dmx_idx_next(NvDemux *d)
{
    if (++d->x96c >= d->x960[d->x968]) {
        if (d->x968 == 1)
            return nv_dmx_idx_merge(d);
        d->x968 = 1;
        d->x96c = 0;
        if (d->x96c >= d->x960[d->x968])
            return nv_dmx_idx_merge(d);
    }
    long long pos = d->a958[d->x968][d->x96c].pos;
    int r = nv_dmx_seek_ctl(d, pos);
    if (!NV_SUCCEEDED(r))
        return nv_dmx_idx_merge(d);
    return 0;
}
