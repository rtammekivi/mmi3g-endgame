/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned long long u64;

struct Mp4Smp {
    char pad[104];
    u32 (*count)(Mp4Smp *s);
};

struct Mp4Edts {
    char pad[80];
    Mp4Smp *smp;
};

struct Mp4Trk {
    char pad[156];
    Mp4Edts *edts;
};

struct Mp4Rd {
    void *ops[8];
    void *file;
    Mp4Trk *track;
    void *media;
    void *buf;
    int flag;
    Mp4Smp *smp;
    u32 timescale;
    u32 scale;
    u32 count;
    u32 idx;
    u64 end;
    u64 start;
    u64 base;
    u32 hdr;
    u32 nsamples;
    int x68;
    u32 cur;
    int mode;
};

int mp4_media_nsamples(void *m, u32 *n) __asm__("FUN_081316e0");
int mp4_rd_fill(Mp4Rd *r) __asm__("FUN_0812ea20");

int mp4_rd_init(Mp4Rd *r) __asm__("FUN_0812ebc0");
int mp4_rd_init(Mp4Rd *r)
{
    Mp4Edts *ed = r->track->edts;
    int e;
    if (!ed || !ed->smp) {
        u32 n;
        e = mp4_media_nsamples(r->media, &n);
        if (!e) {
            r->smp = 0;
            r->count = 1;
            r->idx = 0;
            r->nsamples = n;
            r->cur = 1;
            r->start = 0;
            r->x68 = 1;
            r->base = 0;
        }
    } else {
        r->smp = ed->smp;
        r->count = r->smp->count(r->smp);
        r->idx = 1;
        r->x68 = 1;
        e = mp4_rd_fill(r);
    }
    return e;
}
