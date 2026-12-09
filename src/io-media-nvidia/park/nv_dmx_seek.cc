/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c __floatdidf=0x08045030 __fixdfdi=0x08045b10 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" {
int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
}

void avi_trace_tcf(void) __asm__("FUN_08117180");
void nv_trace_nop(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

extern const char s_no_index[] __asm__("s_082b1e64");

static inline struct nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        struct nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(avi_trace_tcf);
    }
    return &nv_trace_obj;
}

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

struct NvDmxIdx {
    unsigned char stream;
    unsigned off;
    long long pos;
    int x10;
};

struct NvDemux {
    void *h;
    long long pos;
    char padc[8];
    int seekable;
    char pad18[0x450];
    int opened;
    NvDmxCtl *ctl;
    int need;
    int state;
    int x478;
    int x47c;
    int x480;
    unsigned x484[2];
    double rate[2];
    long long dur;
    int x4a4;
    int err;
    char pad4ac[0x450];
    long long x8fc;
    char pad904[0x18];
    long long x91c;
    int x924;
    unsigned char x928;
    char pad929[3];
    int x92c;
    unsigned char x930;
    unsigned x934;
    unsigned x938;
    NvDmxIdx *idx;
    int x940;
    unsigned x944;
    unsigned x948;
};

int nv_dmx_idx_seek(NvDemux *d, int st) __asm__("FUN_08114280");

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

int nv_dmx_seek(NvDemux *d, long long t, long long e, long long *out) __asm__("FUN_081168e0");
int nv_dmx_seek(NvDemux *d, long long t, long long e, long long *out)
{
    unsigned frame[2];
    unsigned aframe;
    long long apos;
    unsigned ai;
    unsigned vi;
    unsigned i;
    int found;
    int back;
    unsigned vframe;
    long long vpos;
    unsigned prev;
    int r;

    if (out)
        *out = -1;
    if (!d->idx) {
        nv_trace_nop(nv_trace_get(), 3, s_no_index);
        return 1;
    }
    for (i = 0; i < 2; i++)
        frame[i] = (unsigned)((double)t / d->rate[i]);
    found = 0;
    vframe = 0;
    aframe = 0;
    vpos = 0;
    apos = 0;
    vi = 0;
    back = 0;
    prev = 0;
    ai = 0;
    if (d->seekable) {
        if (t > e)
            back = 1;
    }
    for (i = 0; i < d->x934; i++) {
        NvDmxIdx *x = &d->idx[i];
        if (x->stream == 1 || x->stream > 2)
            continue;
        if (x->off > frame[0]) {
            if (!back || vframe >= d->x484[0])
                break;
            prev = 1;
        }
        if (x->x10 & 16) {
            found = 1;
            vframe = x->off;
            vpos = x->pos;
            __asm__ ("" : "+r" (vpos));
            __asm__ ("" : "+r" (vpos));
            vi = i;
            __asm__ ("" : "+r" (vi));
            if (prev)
                break;
        }
    }
    if (!found)
        return 1;
    d->x948 = vi;
    frame[1] = (unsigned)(d->rate[0] * (double)vframe / d->rate[1]);
    prev = vframe;
    for (i = 0; i < d->x934 && d->x480 != 100; i++) {
        NvDmxIdx *x = &d->idx[i];
        if (x->stream == 1) {
            if (x->off > frame[1])
                break;
            aframe = x->off;
            apos = x->pos;
            ai = i;
        }
    }
    if (d->x924) {
        if (d->x480 == 100)
            apos = vpos;
        if (apos < vpos) {
            for (i = ai; i < d->x934; i++) {
                if (d->idx[i].stream == 0) {
                    vframe = d->idx[i].off;
                    d->x948 = i;
                    break;
                }
            }
            d->x91c = (long long)((double)aframe * d->rate[1] + 0.5);
        } else {
            for (i = vi; i < d->x934; i++) {
                if (d->idx[i].stream == 1) {
                    aframe = d->idx[i].off;
                    break;
                }
            }
            apos = vpos;
            d->x91c = (long long)((double)vframe * d->rate[0] + 0.5);
        }
        r = nv_dmx_seek_ctl(d, apos);
        if (~(unsigned)r >> 31) {
            d->x940 = 1;
            d->x484[0] = vframe;
            d->x484[1] = aframe;
            d->x944 = prev - vframe;
        }
    } else {
        d->x940 = 1;
        d->x484[0] = vframe;
        d->x484[1] = aframe;
        d->x944 = d->x924;
        d->x91c = (long long)((double)aframe * d->rate[1] + 0.5);
        nv_dmx_idx_seek(d, 1);
    }
    if (out) {
        if (d->seekable && d->x924)
            *out = d->x91c;
        else
            *out = t;
    }
    d->x930 = 0;
    d->err = 0;
    d->state = 1;
    return 0;
}
