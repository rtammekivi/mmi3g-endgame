/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: __udivdi3_i4=0x08045bac memcpy=0x0804524c */
typedef unsigned u32;
typedef unsigned long long u64;

extern "C" void *memcpy(void *d, const void *s, unsigned n);

struct Mp4Smp {
    char pad[84];
    int (*skip)(Mp4Smp *s, u32 i, int *skip);
    void *x88;
    void *x92;
    int (*get)(Mp4Smp *s, u32 i, u64 *t, u64 *dts, u64 *dur);
    void *x100;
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

struct Mp4Buf {
    unsigned char *data;
};

struct Mp4Rd {
    int (*destroy)(Mp4Rd *r);
    int (*get_cur)(Mp4Rd *r, u32 *v);
    int (*set_cur)(Mp4Rd *r, u32 v);
    int (*seek)(Mp4Rd *r, u64 t);
    int (*read)(Mp4Rd *r, void *buf, u32 *len, u32 *flags, u32 *cts, u32 *dts, u32 *dur);
    int (*read_prev)(Mp4Rd *r, void *buf, u32 *len, u32 *flags, u32 *cts, u32 *dts, u32 *dur);
    int (*read_frame)(Mp4Rd *r, unsigned char **out, u32 *len);
    int (*set_flag)(Mp4Rd *r, int v);
    void *file;
    Mp4Trk *track;
    void *media;
    Mp4Buf *buf;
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

void *mp4_alloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_buf_create(u32 n, Mp4Buf **b) __asm__("FUN_081346c0");
int mp4_buf_destroy(Mp4Buf *b) __asm__("FUN_081348e0");
int mp4_buf_resize(Mp4Buf *b, u32 n) __asm__("FUN_08134760");
int mp4_track_media(Mp4Trk *t, void **m) __asm__("FUN_0812d240");
int mp4_media_check(void *m) __asm__("FUN_08132360");
int mp4_file_timescale(void *f, u32 *s) __asm__("FUN_0812f7e0");
int mp4_media_scale(void *m, u32 *s) __asm__("FUN_08131600");
int mp4_media_nsamples(void *m, u32 *n) __asm__("FUN_081316e0");
int mp4_media_find(void *m, u64 t, u32 *i, u64 *a, u64 *b, u32 *c) __asm__("FUN_08133140");
int mp4_media_sync(void *m, u32 i, u32 *n, u32 *len, u32 *a, u32 *flags, int *x, int z) __asm__("FUN_08132f60");
int mp4_media_read(void *m, u32 i, void *buf, u32 *len, u64 *dts, u32 *off, u64 *dur, u32 *flags, int *x) __asm__("FUN_08132cc0");
int mp4_track_atom(Mp4Trk *t, u32 type, void **a) __asm__("FUN_0812d560");
int mp4_decrypt(Mp4Trk *t, void *buf, u64 dts, void *a, int f) __asm__("FUN_082230c0");
int mp4_buf_size(void *buf, u32 *n) __asm__("FUN_081348a0");

int mp4_rd_fill(Mp4Rd *r) __asm__("FUN_0812ea20");
int mp4_rd_init(Mp4Rd *r) __asm__("FUN_0812ebc0");
int mp4_rd_create(void *file, Mp4Trk *track, Mp4Rd **out) __asm__("FUN_0812ec60");
int mp4_rd_ed60(Mp4Rd *r, void *a, void *b, void *c) __asm__("FUN_0812ed60");
int mp4_rd_destroy(Mp4Rd *r) __asm__("FUN_0812eda0");
int mp4_rd_get_cur(Mp4Rd *r, u32 *v) __asm__("FUN_0812ede0");
int mp4_rd_set_cur(Mp4Rd *r, u32 v) __asm__("FUN_0812ee00");
int mp4_rd_seek(Mp4Rd *r, u64 t) __asm__("FUN_0812ee20");
int mp4_rd_read(Mp4Rd *r, void *buf, u32 *len, u32 *flags, u32 *cts, u32 *dts, u32 *dur) __asm__("FUN_0812ee60");
int mp4_rd_read_prev(Mp4Rd *r, void *buf, u32 *len, u32 *flags, u32 *cts, u32 *dts, u32 *dur) __asm__("FUN_0812f080");
int mp4_rd_set_flag(Mp4Rd *r, int v) __asm__("FUN_0812f2e0");
int mp4_rd_read_frame(Mp4Rd *r, unsigned char **out, u32 *len) __asm__("FUN_0812f300");
int mp4_rd_create_mode(void *file, Mp4Trk *track, Mp4Rd **out) __asm__("FUN_0812f440");

int mp4_rd_fill(Mp4Rd *r)
{
    Mp4Smp *s = r->smp;
    int e = -8;
    int skip;
    u64 dur;
    u64 t;
    u32 end;
    if (!s)
        goto out;
    for (;;) {
        e = s->skip(s, r->idx, &skip);
        if (e)
            goto out;
        if (!skip)
            break;
        if (r->idx == r->count) {
            e = -8;
            goto out;
        }
        r->idx++;
    }
    e = s->get(s, r->idx, &r->start, &t, &dur);
    if (e)
        goto out;
    e = mp4_media_find(r->media, t, &r->cur, 0, 0, 0);
    if (e)
        goto out;
    r->end = (r->start + dur) * r->scale / r->timescale;
    e = mp4_media_find(r->media, t + dur * r->scale / r->timescale, &end, 0, 0, 0);
    if (e)
        goto out;
    r->nsamples = end - r->cur;
    r->base = r->start * r->scale / r->timescale;
out:
    return e;
}

int mp4_rd_init(Mp4Rd *r)
{
    Mp4Edts *ed = r->track->edts;
    int e;
    if (ed && ed->smp) {
        r->smp = ed->smp;
        r->count = r->smp->count(r->smp);
        r->idx = 1;
        r->x68 = 1;
        e = mp4_rd_fill(r);
    } else {
        u32 n;
        e = mp4_media_nsamples(r->media, &n);
        if (!e) {
            r->smp = 0;
            r->count = 1;
            r->idx = 0;
            r->cur = 1;
            r->nsamples = n;
            r->start = 0;
            r->x68 = 1;
            r->base = 0;
        }
    }
    return e;
}

