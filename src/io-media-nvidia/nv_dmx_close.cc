/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 */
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

int nv_dmx_close(NvDemux *d)
{
    delete[] d->x93c;
    d->x93c = 0;
    for (int i = 0; i < 2; i++) {
        unsigned char **p = &d->a958[i];
        delete[] p[0];
        p[0] = 0;
        delete[] p[6];
        p[6] = 0;
    }
    delete[] d->x98c;
    d->x98c = 0;
    d->opened = 0;
    return 0;
}

int nv_dmx_set_c(NvDemux *d, long long v)
{
    d->xc = v;
    return 0;
}

int nv_dmx_get_470(NvDemux *d, int *out)
{
    if (out)
        *out = d->x470;
    return 0;
}

int nv_dmx_seek_ctl(NvDemux *d, long long pos) __asm__("FUN_08113f80");
int nv_dmx_seek_ctl(NvDemux *d, long long pos)
{
    NvDmxCtl *c = d->ctl;
    if (!c)
        return 0x8000000a;
    int r = c->vt->seek(c, d->h, pos);
    if (!r)
        d->pos = pos;
    return r;
}
