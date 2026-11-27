/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc _ZdaPv=0x08045984 _ZdlPv=0x08045420 _ZNSt15basic_streambufIcSt11char_traitsIcEE13_S_pback_sizeE=0x082b1df0 */
struct NvDmxCtl;
struct NvDmxCtlVt {
    void *v[5];
    int (*read)(NvDmxCtl *c, void *h, unsigned n, unsigned char *buf);
    int (*skip)(NvDmxCtl *c, void *h, unsigned n, void *x);
};
struct NvDmxCtl {
    NvDmxCtlVt *vt;
};

struct NvDemux {
    void *h;
    long long pos;
    char padc[0xc];
    char x18[0x450];
    int opened;
    NvDmxCtl *ctl;
    char pad470[0x51c];
    unsigned char *buf;
    unsigned buf_size;
};

int nv_dmx_skip(NvDemux *d, unsigned n) __asm__("FUN_08116e80");
int nv_dmx_skip(NvDemux *d, unsigned n)
{
    int r = 0x8000000a;
    NvDmxCtl *c = d->ctl;
    if (__builtin_expect(c != 0, 0)) {
        r = c->vt->skip(c, d->h, n, d->x18);
        if (__builtin_expect(r == 0, 1))
            d->pos += n;
    }
    return r;
}

static inline int nv_dmx_read_ctl(NvDemux *d, unsigned char *buf, unsigned n)
{
    int r = 0x8000000a;
    NvDmxCtl *c = d->ctl;
    if (__builtin_expect(c != 0, 0)) {
        r = c->vt->read(c, d->h, n, buf);
        if (__builtin_expect(r == 0, 1))
            d->pos += n;
    }
    return r;
}

int nv_dmx_read(NvDemux *d, unsigned n, unsigned char *buf) __asm__("FUN_08116ee0");
int nv_dmx_read(NvDemux *d, unsigned n, unsigned char *buf)
{
    if (n == 0)
        return 0;
    if (buf == 0) {
        if (n > d->buf_size) {
            delete[] d->buf;
            d->buf = new unsigned char[n + 0x400];
            d->buf_size = n + 0x3ff;
        }
        buf = d->buf;
    }
    return nv_dmx_read_ctl(d, buf, n);
}

int nv_dmx_read32(NvDemux *d, unsigned *v) __asm__("FUN_08116fc0");
int nv_dmx_read32(NvDemux *d, unsigned *v)
{
    unsigned char b[4];
    int r = nv_dmx_read(d, 4, b);
    if (r < 0)
        return r;
    *v = b[0] | b[1] << 8 | b[2] << 16 | b[3] << 24;
    return 0;
}

int nv_dmx_read16(NvDemux *d, unsigned short *v) __asm__("FUN_08117020");
int nv_dmx_read16(NvDemux *d, unsigned short *v)
{
    unsigned char b[2];
    int r = nv_dmx_read(d, 2, b);
    if (r < 0)
        return r;
    *v = b[0] | b[1] << 8;
    return 0;
}

int nv_dmx_read8(NvDemux *d, unsigned char *v) __asm__("FUN_08117060");
int nv_dmx_read8(NvDemux *d, unsigned char *v)
{
    return nv_dmx_read(d, 1, v);
}

#define RET(a, v) \
    int avi_cb_##a(void *p) __asm__("FUN_" #a); \
    int avi_cb_##a(void *p) { return v; }

RET(08117080, 0)
RET(081170a0, 0x8000000a)
RET(081170c0, 0x8000000a)
RET(081170e0, 0x8000000a)
RET(08117100, 0x8000000a)
RET(08117120, 0)
RET(08117140, 0)
RET(08117160, 1)

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");

extern "C" void _ZdaPv(void *p);
extern "C" void _ZdlPv(void *p);

void avi_trace_tcf(void) __asm__("FUN_08117180");
void avi_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

extern char avi_cb_vtbl[] __asm__("_ZNSt15basic_streambufIcSt11char_traitsIcEE13_S_pback_sizeE");

struct AviCallback {
    void *vt;
};

void avi_cb_dtor(AviCallback *p) __asm__("FUN_081171c0");
void avi_cb_dtor(AviCallback *p)
{
    p->vt = avi_cb_vtbl + 12;
}

void avi_cb_delete(AviCallback *p) __asm__("FUN_081171e0");
void avi_cb_delete(AviCallback *p)
{
    p->vt = avi_cb_vtbl + 12;
    _ZdlPv(p);
}
