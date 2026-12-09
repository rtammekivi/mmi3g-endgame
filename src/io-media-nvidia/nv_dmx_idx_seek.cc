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
int nv_dmx_idx_seek(NvDemux *d, int st) __asm__("FUN_08114280");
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

int nv_dmx_idx_seek(NvDemux *d, int st)
{
    unsigned char s = st;
    if (__builtin_expect(!((NvDmxIdx **)((char *)d + 0x93c))[0], 0))
        return 0x8000000a;
    unsigned lim = d->x484[s];
    for (int i = 0; i < d->x934; i++) {
        NvDmxIdx *e = &((NvDmxIdx **)((char *)d + 0x93c))[0][i];
        if (e->stream == s && lim <= e->off) {
            int r = nv_dmx_seek_ctl(d, e->pos);
            if (NV_SUCCEEDED(r)) {
                d->x928 = s;
                d->x92c = 0;
                return 0;
            }
            return 0x8000000a;
        }
    }
    return 0x8000000a;
}
