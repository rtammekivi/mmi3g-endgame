/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
struct Mp4Rd {
    int (*destroy)(Mp4Rd *r);
    int (*f4)(Mp4Rd *r, void *a);
    int (*f8)(Mp4Rd *r, void *a);
    int (*seek)(Mp4Rd *r, long long t);
    void *f16;
    void *f20;
    void *f24;
    int (*f28)(Mp4Rd *r, void *a);
    void *file;
    void *track;
    void *media;
    void *buf;
    int flag;
    void *smp;
    int x38;
    unsigned scale;
    unsigned count;
    unsigned idx;
    long long x48;
    long long x50;
    long long x58;
    unsigned x60;
    unsigned x64;
    int x68;
    unsigned cur;
    int x70;
};

int mp4_media_fn_1e20(void *m, int x, int *a, void *b) __asm__("FUN_08131e20");
int mp4_media_fn_1f40(void *m, int x, int *a, void *b) __asm__("FUN_08131f40");
int mp4_media_fn_1c80(void *m, int x, int *a, void *b) __asm__("FUN_08131c80");
int mp4_media_fn_2060(void *m, int x, void *a) __asm__("FUN_08132060");
int mp4_media_scale(void *m, unsigned *s) __asm__("FUN_08131600");
int mp4_fn_dac0(void *a, void *b, void *c, void *d, void *e, void *f, int g) __asm__("FUN_0812dac0");
int mp4_fn_db00(void *a, void *b, void *c, void *d, void *e, void *f, int g) __asm__("FUN_0812db00");

int mp4_rd_1e20(Mp4Rd *r, int *a, void *b) __asm__("FUN_0812e7e0");
int mp4_rd_1e20(Mp4Rd *r, int *a, void *b)
{
    if (!r || !*a)
        return -2;
    return mp4_media_fn_1e20(r->media, r->x68, a, b);
}

int mp4_rd_1f40(Mp4Rd *r, int *a, void *b) __asm__("FUN_0812e820");
int mp4_rd_1f40(Mp4Rd *r, int *a, void *b)
{
    if (!r || !*a)
        return -2;
    return mp4_media_fn_1f40(r->media, r->x68, a, b);
}

int mp4_rd_1c80(Mp4Rd *r, int *a, void *b) __asm__("FUN_0812e860");
int mp4_rd_1c80(Mp4Rd *r, int *a, void *b)
{
    if (!r || !*a)
        return -2;
    return mp4_media_fn_1c80(r->media, r->x68, a, b);
}

int mp4_rd_2060(Mp4Rd *r, void *a) __asm__("FUN_0812e8a0");
int mp4_rd_2060(Mp4Rd *r, void *a)
{
    if (!r || !a)
        return -2;
    return mp4_media_fn_2060(r->media, r->x68, a);
}

int mp4_rd_f4(Mp4Rd *r, void *a) __asm__("FUN_0812e8e0");
int mp4_rd_f4(Mp4Rd *r, void *a)
{
    return r->f4(r, a);
}

int mp4_rd_scale(Mp4Rd *r, unsigned long long *s) __asm__("FUN_0812e900");
int mp4_rd_scale(Mp4Rd *r, unsigned long long *s)
{
    unsigned v;
    int e = mp4_media_scale(r->media, &v);
    *s = v;
    return e;
}

int mp4_rd_seek(Mp4Rd *r, long long t) __asm__("FUN_0812e940");
int mp4_rd_seek(Mp4Rd *r, long long t)
{
    return r->seek(r, t);
}

int mp4_rd_f8(Mp4Rd *r, void *a) __asm__("FUN_0812e960");
int mp4_rd_f8(Mp4Rd *r, void *a)
{
    return r->f8(r, a);
}

int mp4_rd_dac0(void *a, void *b, void *c, void *d, void *e, void *f) __asm__("FUN_0812e980");
int mp4_rd_dac0(void *a, void *b, void *c, void *d, void *e, void *f)
{
    return mp4_fn_dac0(a, b, c, d, e, f, 0);
}

int mp4_rd_db00(void *a, void *b, void *c, void *d, void *e, void *f) __asm__("FUN_0812e9c0");
int mp4_rd_db00(void *a, void *b, void *c, void *d, void *e, void *f)
{
    return mp4_fn_db00(a, b, c, d, e, f, 0);
}

int mp4_rd_f28(Mp4Rd *r, void *a) __asm__("FUN_0812ea00");
int mp4_rd_f28(Mp4Rd *r, void *a)
{
    if (!r || !a)
        return -2;
    return r->f28(r, a);
}
