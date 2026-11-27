/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned long long u64;

struct Mp4Rd {
    void *fn[8];
    void *file;
    void *track;
    void *media;
    void *buf;
    int flag;
    void *smp;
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

int mp4_media_sync(void *m, u32 i, u32 *n, u32 *len, u32 *a, u32 *flags, int *x, int z) __asm__("FUN_08132f60");
int mp4_media_dts(void *m, u32 i, u64 *dts, u64 *b, u32 *c) __asm__("FUN_08133220");
int mp4_rd_fill(Mp4Rd *r) __asm__("FUN_0812ea20");

int mp4_rd_sync_prev(Mp4Rd *r, u64 *out) __asm__("FUN_0812d8a0");
int mp4_rd_sync_prev(Mp4Rd *r, u64 *out)
{
    u32 a;
    u32 flags;
    u32 n;
    u32 len;
    u64 dts = 0;
    u64 b = 0;
    u32 c = 0;
    int err;
    u32 saved;

    do {
        err = mp4_media_sync(r->media, r->cur, &n, &len, &a, &flags, &r->x68, 0);
        if (flags & 1) {
            if (--r->cur == 0) {
                r->cur = 1;
                err = 1;
                goto out;
            }
        }
    } while (err == 0 && (flags & 1));
    err = mp4_media_dts(r->media, r->cur, &dts, &b, &c);
    *out = dts;
    if (!r->smp) {
        r->idx = 0;
        goto out;
    }
    saved = r->cur;
    r->idx = 1;
    r->x68 = 1;
    do {
        err = mp4_rd_fill(r);
        if (err)
            goto out;
        r->idx++;
    } while (r->cur + r->nsamples < saved);
    r->idx--;
    r->x68 = 1;
    err = mp4_rd_fill(r);
    if (err)
        goto out;
    r->cur = saved;
out:
    return err;
}

int mp4_rd_sync_next(Mp4Rd *r, u64 *out) __asm__("FUN_0812d9e0");
int mp4_rd_sync_next(Mp4Rd *r, u64 *out)
{
    u32 a;
    u32 flags;
    u32 n;
    u32 len;
    u64 dts = 0;
    u64 b = 0;
    u32 c = 0;
    int err;
    u32 saved = r->cur;

    do {
        err = mp4_media_sync(r->media, r->cur, &n, &len, &a, &flags, &r->x68, 0);
        if (flags & 1) {
            if (++r->cur == r->nsamples) {
                r->cur = saved;
                break;
            }
        }
    } while (err == 0 && (flags & 1));
    if (err)
        r->cur = saved;
    err = mp4_media_dts(r->media, r->cur, &dts, &b, &c);
    *out = dts;
    return err;
}
