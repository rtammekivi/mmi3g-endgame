/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fixdfdi=0x08045b10 __movstr_i4_even=0x0804506c __fpscr_values=0x0837a6b4 */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvDmxVideo;

struct NvDmxCtl;
struct NvDmxCtlVt {
    void *v0;
    void *v1;
    int (*get_size)(NvDmxCtl *c, void *h, long long *size);
    int (*seek)(NvDmxCtl *c, void *h, long long pos);
    int (*need)(NvDmxCtl *c, void *h, int n);
    void *v5;
    void *v6;
    int (*set_video)(NvDmxCtl *c, NvDmxVideo *v);
};
struct NvDmxCtl {
    NvDmxCtlVt *vt;
};

struct NvDmxIdx {
    unsigned char stream;
    unsigned long off;
    long long pos;
    unsigned long flags;
};

struct NvDmxPalette {
    unsigned long c[256];
};

struct NvDmxVideo {
    unsigned long fourcc;
    unsigned long w;
    unsigned long h;
    unsigned long rate;
    unsigned long scale;
    float aspect;
    int has_pal;
    NvDmxPalette pal;
};

struct NvDmxAudio {
    unsigned short format;
    unsigned long channels;
    unsigned long freq;
    unsigned long bits;
    unsigned long bps;
};

struct NvDmxPkt {
    unsigned char stream;
    int key;
    long long start;
    long long end;
    long long n;
};

struct NvDemux {
    void *h;
    long long pos;
    long long size;
    int x14;
    NvDmxPkt pkt;
    NvDmxVideo video;
    NvDmxAudio audio;
    int opened;
    NvDmxCtl *ctl;
    int need;
    int state;
    int chunk;
    unsigned long stream[2];
    unsigned long cnt[2];
    double rate[2];
    long long dur;
    unsigned long block;
    int err;
    int hdr;
    int indexing;
    unsigned long usec;
    unsigned long vrate;
    unsigned long vscale;
    unsigned long bitrate;
    unsigned long x4c4;
    unsigned long w;
    unsigned long h_;
    unsigned long x4d0;
    unsigned long kind;
    unsigned long fourcc;
    unsigned long freq;
    unsigned long bps;
    unsigned long ncolors;
    int has_pal;
    NvDmxPalette pal;
    unsigned short depth;
    unsigned short format;
    unsigned short channels;
    unsigned short bits;
    unsigned short align;
    int nstream;
    long long movi;
    long long movi_end;
    long long base;
    unsigned long tag;
    unsigned long left;
    long long pts;
    int x924;
    unsigned char x928;
    unsigned long x92c;
    unsigned char x930;
    unsigned long nidx;
    unsigned long nkey;
    NvDmxIdx *idx;
    int seeking;
    int skip;
    unsigned long cur;
    unsigned long total[2];
    int odml;
    NvDmxIdx *super[2];
    unsigned long nsuper[2];
    int sk;
    unsigned long si;
    NvDmxIdx *std[2];
    unsigned long nstd[2];
    unsigned long cap[2];
    unsigned long skipped;
};

int nv_dmx_read32(NvDemux *d, unsigned long *v) __asm__("FUN_08116fc0");
int nv_dmx_read8(NvDemux *d, unsigned char *v) __asm__("FUN_08117060");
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

static inline long long nv_dmx_ts(NvDemux *d, int i) { return (long long)(d->cnt[i] * d->rate[i] + 0.5); }

#define NV_STREAM_NO(a, b)                                                                                   \
    ((a) >= '0' && (a) <= '9' && (b) >= '0' && (b) <= '9' ? (a) * 10 + (b) - ('0' * 10 + '0') : 100)

int nv_dmx_parse_list(NvDemux *d) __asm__("FUN_08115be0");
int nv_dmx_parse_list(NvDemux *d)
{
    unsigned char b0, b1, b2;
    unsigned long k = 255;
    int r = nv_dmx_need_ctl(d, 128);
    if (r == 1)
        return 0;
    if (NV_FAILED(r)) {
        d->err = 1;
        nv_dmx_ctl_query(d);
        return 0;
    }
    nv_dmx_read8(d, &b0);
    nv_dmx_read8(d, &b1);
    nv_dmx_read8(d, &b2);
    long long pos = d->pos;
    unsigned long n = 3;
    for (;;) {
        if (n >= 120)
            return 1;
        unsigned char c = b0;
        b0 = b1;
        b1 = b2;
        nv_dmx_read8(d, &b2);
        unsigned long tag = c | b0 << 8 | b1 << 16 | b2 << 24;
        pos++;
        n++;
        if (pos + 4 >= d->movi_end && d->movi_end > 0) {
            if (!d->x924 && !d->x930) {
                d->x930++;
                nv_dmx_idx_seek(d, 1 - d->x928);
                return 0;
            }
            d->err = 1;
            nv_dmx_ctl_query(d);
            return 0;
        }
        int s = NV_STREAM_NO(b1, b2);
        if ((c == 'i' && b0 == 'x' && s <= 1) || tag == 0x4b4e554a || tag == 0x31786469) {
            nv_dmx_read32(d, (unsigned long *)&d->chunk);
            d->state = 4;
            return 0;
        }
        s = NV_STREAM_NO(c, b0);
        if (s <= 1) {
            if (s == d->stream[0])
                k = 0;
            else if (s == d->stream[1])
                k = 1;
        }
        if ((b1 == 'w' && b2 == 'b') || (b1 == 'd' && b2 == 'c') || (b1 == 'd' && b2 == 'b') ||
            (b1 == 'i' && b2 == 'v')) {
            if (k <= 1) {
                nv_dmx_read32(d, (unsigned long *)&d->chunk);
                if (d->chunk == 0 && k == 0)
                    d->skipped++;
            } else {
                nv_dmx_read32(d, (unsigned long *)&d->chunk);
                d->state = 4;
            }
            if (!d->chunk) {
                d->state = 1;
                return 0;
            }
            break;
        }
    }
    if (d->x928 == 100)
        d->x928 = k;
    if (!d->x924) {
        if ((d->x928 == 0 && k == 1) || (d->x928 == 1 && k == 0)) {
            k = 100;
            d->state = 4;
        }
    }
    if (k == 0) {
        d->pts = nv_dmx_ts(d, 0);
        d->pkt.stream = k;
        d->pkt.key = 0;
        d->pkt.start = 0x8000000000000000LL;
        d->pkt.end = 0;
        if (d->skipped > 10) {
            d->cnt[0] += d->skipped;
            d->pts = nv_dmx_ts(d, 0);
        }
        if (d->seeking || d->skipped > 10) {
            d->pkt.start = d->pts;
            if (!d->skip)
                d->seeking = 0;
        }
        if (d->idx && d->nidx) {
            long long p = d->pos - 8;
            int found = 0;
            unsigned long i;
            for (i = d->cur; i < d->nidx; i++)
                if (d->idx[i].pos == p) {
                    d->cur = i;
                    found = 1;
                    break;
                }
            if (found) {
                if (d->idx[i].flags & 16) {
                    d->cnt[0] = d->idx[i].off;
                    d->pts = nv_dmx_ts(d, 0);
                    d->pkt.start = d->pts;
                    d->pkt.key = 1;
                }
            } else
                d->cur = 0;
        }
        d->cnt[0]++;
        d->pkt.n = d->cnt[0];
        d->state = 2;
    } else if (k == 1) {
        unsigned long n = 1;
        if (d->block)
            n = (d->chunk + d->block - 1) / d->block;
        long long start = nv_dmx_ts(d, 1);
        long long len = (long long)(n * d->rate[1] + 0.5);
        d->pkt.stream = k;
        d->pkt.key = 0;
        d->pkt.start = start;
        d->pkt.end = len;
        d->cnt[1] += n;
        d->pkt.n = d->cnt[1];
        d->state = 3;
    }
    d->skipped = 0;
    return 0;
}
