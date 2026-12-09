/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c __fixdfdi=0x08045b10 */
extern "C" {
int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
}

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void avi_trace_tcf(void) __asm__("FUN_08117180");
void avi_trace_nop(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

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

extern const char s_bad_avi[] __asm__("s_082b1e24");
extern const char s_bad_video[] __asm__("s_082b1e44");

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

struct NvDmxIdx;
struct NvDmxByte {
    unsigned v : 8;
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
    unsigned cnt[2];
    double rate[2];
    long long dur;
    int x4a4;
    int err;
    char pad4ac[0x450];
    long long x8fc;
    char pad904[0x20];
    int x924;
    unsigned char x928;
    char pad929[3];
    unsigned x92c;
    unsigned char x930;
    char pad931[3];
    int x934;
    unsigned x938;
    NvDmxIdx *idx;
    int x940;
    int x944;
};

int nv_dmx_skip(NvDemux *d, unsigned n) __asm__("FUN_08116e80");
int nv_dmx_read(NvDemux *d, unsigned n, unsigned char *buf) __asm__("FUN_08116ee0");
int nv_dmx_ctl_query(NvDemux *d) __asm__("FUN_081168a0");
int nv_dmx_idx_seek(NvDemux *d, unsigned char s) __asm__("FUN_08114280");

static inline int nv_dmx_need_ctl(NvDemux *d, int n)
{
    NvDmxCtl *c = d->ctl;
    int r = 0x8000000a;
    if (__builtin_expect(c != 0, 0))
        r = c->vt->need(c, d->h, n);
    if (__builtin_expect(r == 1, 1))
        d->need = n;
    return r;
}

static inline long long nv_dmx_ts(NvDemux *d, int i)
{
    return (long long)(d->cnt[i] * d->rate[i] + 0.5);
}

int nv_dmx_parse_chunk(NvDemux *d, unsigned char x) __asm__("FUN_081163a0");
int nv_dmx_parse_chunk(NvDemux *d, unsigned char x)
{
    int r;
    int k8 = 0x928;
    if (d->state == 4 || (!x && d->x944)) {
        r = nv_dmx_need_ctl(d, d->x478);
        if (r == 1)
            return 1;
        if (r < 0) {
            d->err = 1;
            nv_dmx_ctl_query(d);
            return r;
        }
        nv_dmx_read(d, d->x478, 0);
        if (d->state != 4)
            d->x944--;
    } else {
        if (__builtin_expect(!d->ctl, 0))
            return 0x8000000a;
        r = nv_dmx_skip(d, d->x478);
        if (r == 1 || r == (int)0x80000012)
            return r;
        if (r < 0) {
            d->err = 1;
            nv_dmx_ctl_query(d);
            return r;
        }
    }
    if (d->state != 4) {
        if (!d->x924) {
            d->x92c++;
            unsigned lim = 20;
            if (((NvDmxByte *)((char *)d + k8))->v)
                lim = 5;
            int k = 0x92c;
            if (*(unsigned *)((char *)d + k) > lim && !d->x930) {
                long long a = nv_dmx_ts(d, 1);
                long long b = nv_dmx_ts(d, 0);
                if (a < b && !d->x928)
                    nv_dmx_idx_seek(d, 1);
                else if (b < a && d->x928 == 1)
                    nv_dmx_idx_seek(d, 0);
                else if (d->x92c > 40 && !((!d->x928 && b + 1000000 < a) || (d->x928 == 1 && a + 1000000 < b)))
                    nv_dmx_idx_seek(d, 1 - d->x928);
            }
        } else if (d->idx && d->x480 != 100) {
            long long a = nv_dmx_ts(d, 1);
            long long b = nv_dmx_ts(d, 0);
            long long t = a - b;
            if (t > 2000000) {
                avi_trace_nop(nv_trace_get(), 3, s_bad_avi);
                d->x924 = 0;
                nv_dmx_idx_seek(d, 0);
            } else if (t < -2000000) {
                avi_trace_nop(nv_trace_get(), 3, s_bad_video);
                d->x924 = 0;
                nv_dmx_idx_seek(d, 1);
            }
        }
    }
    d->state = 1;
    d->x478 = 0;
    return 0;
}
