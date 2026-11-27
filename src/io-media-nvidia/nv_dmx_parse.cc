/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvDmxCtl;
struct NvDmxCtlVt {
    void *v0;
    void *v1;
    void *v2;
    void *v3;
    int (*need)(NvDmxCtl *c, void *h, int n);
};
struct NvDmxCtl {
    NvDmxCtlVt *vt;
};

struct NvDemux {
    void *h;
    char pad4[0x468];
    NvDmxCtl *ctl;
    int need;
    int state;
    char pad478[0x30];
    int err;
};

int nv_dmx_parse_hdr(NvDemux *d) __asm__("FUN_08114120");
int nv_dmx_parse_list(NvDemux *d) __asm__("FUN_08115be0");
int nv_dmx_parse_chunk(NvDemux *d, int x) __asm__("FUN_081163a0");
int nv_dmx_step(NvDemux *d) __asm__("FUN_08114040");

int nv_dmx_parse(NvDemux *d, void *h) __asm__("FUN_08113fc0");
int nv_dmx_parse(NvDemux *d, void *h)
{
    if (__builtin_expect(d->err != 0, 0))
        return 0x8000000a;
    d->h = h;
    return nv_dmx_step(d);
}

int nv_dmx_need(NvDemux *d, int n) __asm__("FUN_08114000");
int nv_dmx_need(NvDemux *d, int n)
{
    NvDmxCtl *c = d->ctl;
    if (__builtin_expect(!c, 1))
        return 0x8000000a;
    int r = c->vt->need(c, d->h, n);
    if (r == 1)
        d->need = n;
    return r;
}

int nv_dmx_step(NvDemux *d)
{
    switch (d->state) {
    case 0:
        return nv_dmx_parse_hdr(d);
    case 1:
        return nv_dmx_parse_list(d);
    case 2:
        return nv_dmx_parse_chunk(d, 0);
    case 3:
        return nv_dmx_parse_chunk(d, 1);
    case 4:
        return nv_dmx_parse_chunk(d, 100);
    }
    return 1;
}
