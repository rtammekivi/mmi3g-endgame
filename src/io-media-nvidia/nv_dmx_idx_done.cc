/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fixdfdi=0x08045b10 */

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
};

int nv_dmx_idx_seek(NvDemux *d, int st) __asm__("FUN_08114280");
int nv_dmx_idx_done(NvDemux *d) __asm__("FUN_08114360");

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

int nv_dmx_idx_done(NvDemux *d)
{
    if (d->idx && !d->x924)
        nv_dmx_idx_seek(d, 0);
    else
        nv_dmx_seek_ctl(d, d->x8fc);
    d->x4b0 = 0;
    d->state = 1;
    if (!d->dur)
        d->dur = (long long)((double)(unsigned)(d->x4bc[5] + 1) * d->rate + 0.5);
    if (d->ctl) {
        NvDmxDur t;
        t.dur = d->dur;
        t.flag = d->idx && d->x938 > 2;
        d->ctl->vt->set_dur(d->ctl, &t);
    }
    return 0;
}
