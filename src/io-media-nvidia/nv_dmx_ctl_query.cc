/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvDmxCtl;
struct NvDmxCtlVt {
    void *v[9];
    int (*query)(NvDmxCtl *c);
};
struct NvDmxCtl {
    NvDmxCtlVt *vt;
};

struct NvDemux {
    void *h;
    long long pos;
    char padc[0x45c];
    int opened;
    NvDmxCtl *ctl;
};

int nv_dmx_ctl_query(NvDemux *d) __asm__("FUN_081168a0");
int nv_dmx_ctl_query(NvDemux *d)
{
    NvDmxCtl *c = d->ctl;
    if (__builtin_expect(c != 0, 0))
        return c->vt->query(c);
    return 0;
}
