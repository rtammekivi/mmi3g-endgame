/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __divdi3=0x08045630 __sdivsi3_i4=0x08045000 */
static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

extern const long long nv_time_invalid __asm__("d_082a6a18");

struct nv_buf {
    virtual void v0();
    virtual int release();
};

struct nv_dsp;
struct nv_dsp_vt {
    int (*open)(nv_dsp *s, int *h, int *caps, int cfg);
    int (*close)(nv_dsp *s, int h);
    int (*query)(nv_dsp *s, int h, void *info);
    int (*reset)(nv_dsp *s, int h);
    int (*stop)(nv_dsp *s, int h);
    int (*write)(nv_dsp *s, int h, void *data, int len, long long ts, nv_buf *buf);
};
struct nv_dsp {
    nv_dsp_vt *vt;
};

struct nv_adec_dsp {
    char pad0[20];
    int h;
    void *ext;
    int cfg;
    nv_dsp *dsp;
};

struct nv_ainfo {
    int x0;
    int sync;
    int ok;
    int fmt;
    int dual;
    unsigned int rate;
    int chans;
    int bits;
};

struct nv_amode {
    int mode;
    int mode2;
    int notime;
    int xc;
};

struct nv_apkt {
    void *data;
    long long pts;
    char padc[8];
    int len;
    int chans;
    char pad1c[2];
    char valid;
    char pad1f[0x29];
    int bits;
};

struct nv_abufs {
    char pad0[28];
    nv_buf *buf;
};

struct nv_adec;
struct nv_adec_vt {
    void *v[19];
    void (*error)(nv_adec *a, int err);
};

struct nv_adec {
    nv_adec_vt *vt;
    char pad4[0xb8];
    nv_adec_dsp d;
    char cfg[0x5c];
    nv_ainfo info;
    nv_amode m;
    char pad16c[0x5b8];
    int pcm_mode;
    char pad728[0x54];
    nv_abufs bufs;
};

void nv_adec_put_data(nv_adec *a, nv_apkt *b) __asm__("FUN_080dfd60");
void nv_adec_put_data(nv_adec *a, nv_apkt *b)
{
    int r;
    if (!b->valid || !b->len) {
        a->bufs.buf->release();
        return;
    }
    nv_ainfo *s = &a->info;
    if (b->chans != s->chans || b->bits != s->bits) {
        s->chans = b->chans;
        s->bits = b->bits;
        nv_adec_dsp *d = &a->d;
        r = d->dsp->vt->reset(d->dsp, d->h);
        if (NV_FAILED(r)) {
            a->bufs.buf->release();
            a->vt->error(a, r);
            return;
        }
        r = d->dsp->vt->query(d->dsp, d->h, &a->info.sync);
        if (NV_FAILED(r)) {
            a->bufs.buf->release();
            a->vt->error(a, r);
            return;
        }
        if (b->chans != s->chans || b->bits != s->bits) {
            a->bufs.buf->release();
            a->vt->error(a, 0x80000018);
            return;
        }
    }
    int len = b->len;
    if (a->pcm_mode == 1)
        len = len / b->chans * 2;
    long long ts;
    if (a->m.notime)
        ts = nv_time_invalid;
    else
        ts = b->pts * 9 / 1000;
    nv_adec_dsp *d = &a->d;
    r = d->dsp->vt->write(d->dsp, d->h, b->data, len, ts, a->bufs.buf);
    if (NV_FAILED(r)) {
        a->bufs.buf->release();
        a->vt->error(a, r);
    }
}
