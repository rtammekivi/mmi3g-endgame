/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fixdfdi=0x08045b10 __movstr_i4_even=0x0804506c __fpscr_values=0x0837a6b4 _Znaj=0x08044fdc */
static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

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
    unsigned long n;
    int x1c;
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

int nv_dmx_read(NvDemux *d, unsigned long n, unsigned char *buf) __asm__("FUN_08116ee0");
int nv_dmx_read32(NvDemux *d, unsigned long *v) __asm__("FUN_08116fc0");
int nv_dmx_read16(NvDemux *d, unsigned short *v) __asm__("FUN_08117020");
int nv_dmx_read8(NvDemux *d, unsigned char *v) __asm__("FUN_08117060");
int nv_dmx_ctl_query(NvDemux *d) __asm__("FUN_081168a0");
int nv_dmx_idx_done(NvDemux *d) __asm__("FUN_08114360");
int nv_dmx_idx_next(NvDemux *d) __asm__("FUN_08114800");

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

void *operator new[](unsigned int n) __asm__("_Znaj");

int nv_dmx_idx_load(NvDemux *d) __asm__("FUN_081148e0");
int nv_dmx_idx_load(NvDemux *d)
{
    unsigned long tag = d->tag;
    unsigned long i, j;
    unsigned long left = d->left;
    while (d->hdr || d->indexing) {
        int r = nv_dmx_need_ctl(d, 8);
        if (r == 1)
            return 0;
        if (NV_FAILED(r)) {
            if (d->indexing)
                return nv_dmx_idx_done(d);
            d->err = 1;
            nv_dmx_ctl_query(d);
            return 0;
        }
        if (!tag && !left) {
            nv_dmx_read32(d, &tag);
            nv_dmx_read32(d, &left);
        }
        if (tag != 0x5453494c && tag != 0x46464952) {
            r = nv_dmx_need_ctl(d, left);
            if (r == 1) {
                d->tag = tag;
                d->left = left;
                return 0;
            }
            if (NV_FAILED(r)) {
                if (d->indexing)
                    return nv_dmx_idx_done(d);
                d->err = 1;
                nv_dmx_ctl_query(d);
                return 0;
            }
        }
        d->left = 0;
        d->tag = 0;
        switch (tag) {
        case 0x46464952:
            if (d->indexing)
                return nv_dmx_idx_done(d);
            break;
        case 0x5453494c:
            if (d->indexing)
                return nv_dmx_idx_done(d);
            nv_dmx_read32(d, &tag);
            if (tag == 0x69766f6d) {
                d->movi = d->pos - 4;
                d->base = d->movi;
                d->movi_end = left ? d->movi + left : 0;
                d->hdr = 0;
            }
            break;
        case 0x68697661: {
            unsigned long x;
            nv_dmx_read32(d, &d->usec);
            nv_dmx_read32(d, &d->bitrate);
            d->bitrate <<= 3;
            nv_dmx_read(d, 16, 0);
            nv_dmx_read32(d, &d->x4c4);
            nv_dmx_read32(d, &x);
            nv_dmx_read32(d, &d->w);
            nv_dmx_read32(d, &d->h_);
            left -= 40;
            nv_dmx_read(d, left, 0);
            break;
        }
        case 0x68727473: {
            unsigned long handler;
            d->nstream++;
            nv_dmx_read32(d, &tag);
            nv_dmx_read32(d, &handler);
            left -= 8;
            if ((tag == 0x73646976 && d->stream[0] != 100) || (tag == 0x73647561 && d->stream[1] != 100))
                tag = 0x78787878;
            switch (tag) {
            case 0x73646976: {
                unsigned long x;
                d->stream[0] = d->nstream;
                d->kind = 0;
                nv_dmx_read(d, 12, 0);
                nv_dmx_read32(d, &d->vscale);
                nv_dmx_read32(d, &d->vrate);
                nv_dmx_read32(d, &x);
                nv_dmx_read32(d, &d->x4d0);
                if (!d->vscale || !d->vrate) {
                    d->vscale = 1;
                    d->vrate = 25;
                }
                d->rate[0] = (double)(long long)((unsigned long long)d->vscale * 1000000) / d->vrate;
                left -= 28;
                break;
            }
            case 0x73647561: {
                unsigned long scale, rate;
                d->stream[1] = d->nstream;
                d->kind = 1;
                nv_dmx_read(d, 12, 0);
                nv_dmx_read32(d, &scale);
                nv_dmx_read32(d, &rate);
                nv_dmx_read(d, 16, 0);
                nv_dmx_read32(d, &d->block);
                if (!scale || !rate) {
                    scale = 1;
                    rate = 25;
                }
                d->rate[1] = (double)(long long)((unsigned long long)scale * 1000000) / rate;
                left -= 40;
                break;
            }
            default:
                d->kind = 100;
                break;
            }
            nv_dmx_read(d, left, 0);
            break;
        }
        case 0x66727473:
            if (d->kind == 0) {
                unsigned long x;
                unsigned short planes;
                nv_dmx_read32(d, &x);
                nv_dmx_read32(d, &d->w);
                nv_dmx_read32(d, &d->h_);
                nv_dmx_read16(d, &planes);
                nv_dmx_read16(d, &d->depth);
                nv_dmx_read32(d, &d->fourcc);
                left -= 20;
                if (left >= 20) {
                    nv_dmx_read32(d, &x);
                    nv_dmx_read32(d, &x);
                    nv_dmx_read32(d, &x);
                    nv_dmx_read32(d, &d->ncolors);
                    nv_dmx_read32(d, &x);
                    left -= 20;
                    if (d->depth <= 8) {
                        j = d->ncolors;
                        if (!j)
                            j = d->depth;
                        if (left >= j * 4 && j <= 256) {
                            d->has_pal = 1;
                            for (i = 0; i < j; i++)
                                nv_dmx_read32(d, &d->pal.c[i]);
                            left -= j * 4;
                        }
                    }
                }
            } else if (d->kind == 1) {
                nv_dmx_read16(d, &d->format);
                nv_dmx_read16(d, &d->channels);
                nv_dmx_read32(d, &d->freq);
                nv_dmx_read32(d, &d->bps);
                d->bps <<= 3;
                nv_dmx_read16(d, &d->align);
                nv_dmx_read16(d, &d->bits);
                left -= 16;
            }
            nv_dmx_read(d, left, 0);
            break;
        case 0x78646e69:
            if (d->kind <= 1) {
                unsigned long total = 0;
                unsigned long x, count;
                nv_dmx_read32(d, &x);
                nv_dmx_read32(d, &count);
                nv_dmx_read32(d, &x);
                nv_dmx_read32(d, &x);
                nv_dmx_read32(d, &x);
                nv_dmx_read32(d, &x);
                left -= 24;
                d->super[d->kind] = new NvDmxIdx[count + 1];
                d->nsuper[d->kind] = count;
                for (i = 0; i < count; i++) {
                    unsigned long lo, hi, size, dur;
                    nv_dmx_read32(d, &lo);
                    nv_dmx_read32(d, &hi);
                    nv_dmx_read32(d, &size);
                    nv_dmx_read32(d, &dur);
                    left -= 16;
                    long long pos = ((long long)hi << 32) | lo;
                    d->super[d->kind][i].pos = pos;
                    total += size >> 3;
                }
                d->cap[d->kind] = total;
                d->std[d->kind] = new NvDmxIdx[total + 1];
            }
            nv_dmx_read(d, left, 0);
            break;
        case 0x30307869:
        case 0x31307869: {
            unsigned char type, sub;
            unsigned short longs;
            nv_dmx_read16(d, &longs);
            nv_dmx_read8(d, &sub);
            nv_dmx_read8(d, &type);
            left -= 4;
            if (sub == 0 && type == 1) {
                int k;
                unsigned long last;
                unsigned long n, x, lo, hi;
                nv_dmx_read32(d, &n);
                nv_dmx_read32(d, &x);
                nv_dmx_read32(d, &lo);
                nv_dmx_read32(d, &hi);
                nv_dmx_read32(d, &x);
                nv_dmx_read32(d, &x);
                nv_dmx_read32(d, &x);
                long long base = (long long)hi << 32 | lo;
                last = 0;
                k = d->sk;
                bool key;
                unsigned long m = d->nstd[k];
                for (j = 0; j < n; j++) {
                    unsigned long off;
                    int size;
                    key = false;
                    nv_dmx_read32(d, &off);
                    nv_dmx_read32(d, (unsigned long *)&size);
                    if (size >= 0)
                        key = true;
                    size &= 0x7fffffff;
                    if (m >= d->cap[k])
                        continue;
                    if (j > 1 && off > last + 1000000)
                        continue;
                    last = off;
                    d->std[k][m].stream = k;
                    d->std[k][m].pos = base + off - 8;
                    d->std[k][m].flags = key ? 16 : 0;
                    d->std[k][m].off = d->total[k];
                    if (key && k == 0)
                        d->nkey++;
                    if (k == 1 && d->block)
                        d->total[k] += (size + d->block - 1) / d->block;
                    else
                        d->total[k]++;
                    d->nstd[k]++;
                    m++;
                }
            }
            return nv_dmx_idx_next(d);
        }
        case 0x31786469: {
            unsigned long n = left >> 4;
            long long first[2], last[2];
            d->nidx = n;
            d->idx = new NvDmxIdx[n];
            int i;
            for (i = 0; i < 2; i++)
                first[i] = last[i] = -1;

            for (i = 0; i < (int)n; i++) {
                unsigned long id, flags, off, size;
                nv_dmx_read32(d, &id);
                nv_dmx_read32(d, &flags);
                nv_dmx_read32(d, &off);
                nv_dmx_read32(d, &size);
                d->idx[i].stream = 100;
                unsigned long s = (id & 255) * 10 + (id >> 8 & 255) - 528;
                if (s > d->nstream)
                    continue;
                unsigned long k = 100;
                if (s == d->stream[0])
                    k = 0;
                else if (s == d->stream[1])
                    k = 1;
                if (k > 2)
                    continue;
                {
                    if (i == 0 && off > d->base)
                        d->base = 0;
                    off += d->base;
                    d->idx[i].stream = k;
                    d->idx[i].pos = off;
                    d->idx[i].flags = flags;
                    d->idx[i].off = d->total[k];
                    if ((flags >> 4 & 1) & (k == 0))
                        d->nkey++;
                    if (k == 1 && d->block)
                        d->total[k] += (size + d->block - 1) / d->block;
                    else
                        d->total[k]++;
                    if (first[k] == -1)
                        first[k] = off;
                    last[k] = off;
                }
            }
            if (first[1] != -1 && first[0] != -1 && (first[1] > last[0] || first[0] > last[1])) {
                d->x924 = 0;
                d->x928 = 100;
            }
            d->dur = (long long)((double)(d->total[0] + 1) * d->rate[0] + 0.5);
            return nv_dmx_idx_done(d);
        }
        case 0x686c6d64:
            d->odml = 1;
            left += left & 1;
            nv_dmx_read(d, left, 0);
            break;
        default:
            left += left & 1;
            nv_dmx_read(d, left, 0);
            break;
        }
        left = 0;
        tag = 0;
    }
    if (d->stream[1] <= 99) {
        if (!d->bits)
            d->bits = 16;
        d->audio.format = d->format;
        d->audio.channels = d->channels;
        d->audio.freq = d->freq;
        d->audio.bits = d->bits;
        d->audio.bps = d->bps;
        d->block = d->align;
        if (!d->block)
            if (d->format != 1)
                d->block = 1;
            else
                d->block = (d->bits >> 3) * d->channels;
    } else
        d->audio.format = 0;
    if (d->stream[0] <= 99) {
        d->video.fourcc = d->fourcc;
        d->video.w = d->w;
        d->video.h = d->h_;
        d->video.has_pal = d->has_pal;
        if (d->has_pal)
            d->video.pal = d->pal;
        if (!d->vscale || !d->vrate) {
            if (d->usec) {
                d->vscale = d->usec;
                d->vrate = 1000000;
            } else {
                d->vscale = 1;
                d->vrate = 25;
            }
        }
        d->video.rate = d->vrate;
        d->video.scale = d->vscale;
        d->video.aspect = (float)d->w / (float)d->h_;
    } else {
        d->video.fourcc = 0;
        d->video.scale = 1;
        d->video.rate = 25;
    }
    if (d->ctl) {
        d->ctl->vt->get_size(d->ctl, d->h, &d->size);
        if (d->ctl)
            d->ctl->vt->set_video(d->ctl, &d->video);
    }
    if (d->odml) {
        long long p = 0;
        if (d->super[0] && d->nsuper[0])
            p = d->super[0][0].pos;
        if (p < d->size && p > 0) {
            if (NV_SUCCEEDED(nv_dmx_seek_ctl(d, p))) {
                d->indexing = 1;
                return 0;
            }
        }
    }
    {
        long long q = d->movi_end;
        if (q > 0 && d->size > q) {
            if (NV_SUCCEEDED(nv_dmx_seek_ctl(d, q))) {
                d->indexing = 1;
                return 0;
            }
        }
    }
    return nv_dmx_idx_done(d);
}
