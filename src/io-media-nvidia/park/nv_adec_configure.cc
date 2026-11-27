/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct nv_dsp;
struct nv_dsp_vt {
    int (*open)(nv_dsp *s, int *h, int *caps, int cfg);
    int (*close)(nv_dsp *s, int h);
    int (*query)(nv_dsp *s, int h, void *info);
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

struct nv_acfg {
    int x0;
    int mode;
    int x8;
    int rate;
    int bits;
    unsigned int chans;
    char pad18[0x28];
    int x40;
    int x44;
    int fmt;
    char pad4c[0x12];
};

struct nv_ainfo {
    int x0;
    int sync;
    int ok;
    int fmt;
    int dual;
    unsigned int chans;
    unsigned int rate;
    int bits;
};

struct nv_aout {
    char pad0[32];
    int x20;
    char pad24[8];
    int x2c;
    char pad30[8];
    int x38;
    char pad3c[4];
};

struct nv_amix {
    char pad0[4];
    int x4;
    char pad8[8];
    int x10;
    char pad14[8];
    int x1c;
    char pad20[8];
    int x28;
};

struct nv_aclk {
    int x0;
    char pad4[0x14];
    int x18;
    char pad1c[8];
    int x24;
};

struct nv_apcm {
    char pad0[16];
    int x10;
    int pad14;
    int rate;
    int chans;
    int bps;
    int bits;
    int z[6];
};

struct nv_apcm2 {
    char eos;
    char pad1[39];
    int x28;
    int rate;
    int chans;
    int bps;
    int bits;
    int x3c;
};

struct nv_adec;
struct nv_adec_vt {
    void *v[13];
    int (*probe)(nv_adec *a);
};

struct nv_adec {
    nv_adec_vt *vt;
    char pad4[0xb8];
    nv_adec_dsp d;
    char cfg[0x5c];
    nv_ainfo info;
    int mode;
    int mode2;
    char pad164[0x98];
    nv_aout out;
    nv_amix mix;
    char pad268[8];
    int x270;
    char pad274[8];
    nv_aclk clk;
    char pad2a4[0x38];
    int x2dc;
    char pad2e0[0x3dc];
    nv_apcm pcm;
    nv_apcm2 pcm2;
};

int nv_adec_configure(nv_adec *a, nv_acfg *c) __asm__("FUN_080df700");
int nv_adec_configure(nv_adec *a, nv_acfg *c)
{
    a->info.chans = c->chans;
    a->info.rate = c->rate;
    a->info.bits = c->bits;
    if (c->mode == 1)
        a->info.dual = 1;
    else
        a->info.dual = 0;
    int ac3 = 0;
    switch (a->mode) {
    case 1:
        ac3 = 1;
    case 0:
        a->info.sync = 0;
        if (a->info.rate > 2)
            a->info.rate = 2;
        break;
    case 2:
        a->info.sync = 0;
        break;
    case 3:
        {
            nv_ainfo *i = &a->info;
            int ok = 1;
            i->sync = ok;
            if (a->vt->probe(a))
                ok = 0;
            i->ok = ok;
        }
        break;
    default:
        return 0x8000000a;
    }
    switch (c->fmt) {
    case 0:
        a->info.fmt = c->fmt;
        break;
    case 1:
        a->info.fmt = c->fmt;
        break;
    case 2:
        a->info.fmt = c->fmt;
        break;
    default:
        return 0x80000024;
    }
    nv_adec_dsp *d = &a->d;
    int r = d->dsp->vt->query(d->dsp, d->h, &a->info.sync);
    if (r)
        return r;
    if (a->info.rate > 2) {
        nv_aout *o = &a->out;
        o->x2c = 2;
        o->x20 = 0;
        o->x38 = 1;
        nv_amix *m = &a->mix;
        m->x10 = 4;
        m->x4 = 5;
        m->x1c = 3;
        a->clk.x18 = 1;
        a->x2dc = 0;
        m->x28 = 7;
    } else {
        nv_aout *o = &a->out;
        o->x38 = 1;
        o->x20 = 0;
        o->x2c = 6;
        nv_amix *m = &a->mix;
        m->x10 = 6;
        m->x4 = 6;
        m->x1c = 6;
        a->clk.x18 = 0;
        a->x2dc = ac3;
        m->x28 = ac3 > 0 ? 0 : 2;
    }
    switch (a->mode2) {
    case 0:
        a->clk.x24 = 2;
        a->x270 = 0;
        a->clk.x0 = 0;
        break;
    case 1:
        a->clk.x24 = 2;
        a->x270 = 10000;
        a->clk.x0 = 10000;
        break;
    case 2:
        a->clk.x24 = 3;
        a->x270 = 0;
        a->clk.x0 = 0;
        break;
    default:
        return 0x8000000a;
    }
    if (c->mode == 1)
        a->pcm.x10 = 0;
    else
        a->pcm.x10 = 2;
    nv_apcm *p = &a->pcm;
    p->rate = c->rate;
    p->chans = c->chans;
    p->bps = c->chans >> 3;
    p->bits = c->bits;
    p->z[0] = 0;
    p->z[1] = 0;
    p->z[2] = 0;
    p->z[3] = 0;
    p->z[4] = 0;
    p->z[5] = 0;
    a->pcm2.eos = 0;
    if (a->info.sync == 1 && a->info.ok == 0)
        a->pcm2.x28 = 1;
    else
        a->pcm2.x28 = 0;
    nv_ainfo *s = &a->info;
    nv_apcm2 *q = &a->pcm2;
    unsigned int rate = s->rate;
    unsigned int chans = s->chans;
    int bits = s->bits;
    q->chans = chans;
    q->rate = rate;
    q->bps = chans >> 3;
    q->bits = bits;
    q->x3c = 0;
    memcpy(a->cfg, c, 94);
    return 0;
}
