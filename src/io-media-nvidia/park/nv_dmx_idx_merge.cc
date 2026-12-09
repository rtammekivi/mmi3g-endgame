/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fixdfdi=0x08045b10 _Znaj=0x08044fdc _ZdaPv=0x08045984 */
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
    long long x904;
    char pad90c[0x18];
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
    NvDmxIdx *a970[2];
    unsigned cnt[2];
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

int nv_dmx_idx_merge(NvDemux *d) __asm__("FUN_081144a0");
int nv_dmx_idx_merge(NvDemux *d)
{
    unsigned total = d->cnt[0] + d->cnt[1];
    if (total && d->cnt[0]) {
        d->x934 = total;
        d->idx = new NvDmxIdx[total];
        long long first[2];
        long long last[2];
        unsigned i[2];
        int j = 0;
        for (unsigned k = 0; k < 2; k++) {
            i[k] = 0;
            __asm__ volatile ("" : : "r" (k));
            __asm__ volatile ("" : : "r" (k));
            last[k] = -1;
            first[k] = -1;
        }
        for (; i[1] < d->cnt[1] && d->cnt[0] > i[0]; j++) {
            int sel = 0;
            if (d->a970[1] && i[1] < d->cnt[1] && d->a970[1][i[1]].pos < d->a970[0][i[0]].pos)
                sel = 1;
            d->idx[j] = d->a970[sel][i[sel]];
            if (first[sel] == -1)
                first[sel] = d->idx[j].pos;
            if (d->idx[j].pos > last[sel])
                last[sel] = d->idx[j].pos;
            i[sel]++;
        }
        if (first[1] != -1 && first[0] != -1 && (first[1] > last[0] || first[0] > last[1])) {
            d->x924 = 0;
            d->x928 = 100;
        }
        if (last[0] > d->x904)
            d->x904 = last[0];
        if (last[1] > d->x904)
            d->x904 = last[1];
        d->dur = (long long)((double)(unsigned)(d->x94c + 1) * d->rate + 0.5);
        for (unsigned k = 0; k < 2; k++) {
            NvDmxIdx **p = &d->a958[k];
            __asm__ volatile ("" : : "r" (k));
            delete[] p[0];
            p[0] = 0;
            delete[] p[6];
            p[6] = 0;
        }
    }
    return nv_dmx_idx_done(d);
}
