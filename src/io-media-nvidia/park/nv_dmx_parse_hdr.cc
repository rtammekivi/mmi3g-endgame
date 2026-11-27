/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fixdfdi=0x08045b10 */
static inline bool NV_FAILED(int r) { return r < 0; }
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
};

int nv_dmx_parse_hdr(NvDemux *d) __asm__("FUN_08114120");
int nv_dmx_parse_list(NvDemux *d) __asm__("FUN_08115be0");
int nv_dmx_parse_chunk(NvDemux *d, int x) __asm__("FUN_081163a0");
int nv_dmx_read32(NvDemux *d, unsigned *v) __asm__("FUN_08116fc0");
int nv_dmx_idx_load(NvDemux *d) __asm__("FUN_081148e0");
int nv_dmx_idx_seek(NvDemux *d, unsigned char s) __asm__("FUN_08114280");
int nv_dmx_idx_done(NvDemux *d) __asm__("FUN_08114360");

static inline int nv_dmx_need_ctl(NvDemux *d, int n)
{
    NvDmxCtl *c = d->ctl;
    int r = 0x8000000a;
    if (__builtin_expect(c != 0, 0)) {
        r = c->vt->need(c, d->h, n);
        if (__builtin_expect(r == 1, 1))
            d->need = n;
    }
    return r;
}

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

int nv_dmx_parse_hdr(NvDemux *d)
{
    int r = nv_dmx_need_ctl(d, 12);
    if (r == 1)
        return 1;
    if (NV_FAILED(r)) {
        if (d->x4b0)
            return nv_dmx_idx_done(d);
        return r;
    }
    if (!d->hdr && !d->x4b0) {
        unsigned tag[2];
        nv_dmx_read32(d, &tag[0]);
        nv_dmx_read32(d, &tag[1]);
        if (tag[0] != 0x46464952)
            return 0x80000018;
        nv_dmx_read32(d, &tag[0]);
        if (tag[0] != 0x20495641 && tag[0] != 0x58495641)
            return 0x80000018;
        d->x8f8 = -1;
        d->hdr = 1;
        d->x8f0 = 0;
        d->x4bc[4] = 0;
        d->x8ec = 0;
        d->x4bc[3] = 0;
        d->x8ee = 0;
        d->x4bc[2] = 0;
        d->x4bc[1] = 0;
        d->x4bc[0] = 0;
        d->x4b8 = 0;
        d->x4b4 = 0;
        d->x4bc[8] = 0;
        d->x4bc[7] = 0;
        d->x4bc[6] = 0;
        d->x4bc[5] = 0;
        d->x8f2 = 0;
        d->x4bc[9] = 0;
        d->x4bc[11] = 0;
    }
    return nv_dmx_idx_load(d);
}
