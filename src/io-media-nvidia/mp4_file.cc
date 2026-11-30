/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned long long u64;

struct Mp4Io;
struct Mp4Io {
    char pad[20];
    int (*close)(Mp4Io *o);
};

struct Mp4Src;
struct Mp4Src {
    char pad[36];
    int (*stop)(Mp4Src *s);
    int (*release)(Mp4Src *s);
};

struct Mp4Ext;
struct Mp4Ext {
    void *x0;
    void (*release)(Mp4Ext *e);
};

struct Mp4Dur {
    u32 lo;
    u32 hi;
};

struct Mp4Mvhd {
    char pad[92];
    u32 timescale;
    Mp4Dur duration;
};

struct Mp4Moov;
struct Mp4Moov {
    char pad[64];
    void (*release)(Mp4Moov *m);
    void *x68;
    u32 (*track_count)(Mp4Moov *m);
    char pad2[24];
    int (*parse_mvhd)(Mp4Moov *m);
    char pad3[36];
    Mp4Mvhd *mvhd;
};

struct Mp4File {
    int type;
    Mp4Src *src;
    Mp4Io *io;
    Mp4Moov *moov;
    Mp4Moov *x10;
    void *x14;
    Mp4Ext *ext;
};

extern int d_08381fc8;

void *mp4_alloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_lib_fini_a() __asm__("FUN_08137460");
int mp4_lib_fini_b() __asm__("FUN_08137440");
int mp4_buf_size(void *buf, u32 *n) __asm__("FUN_081348a0");
int mp4_io_open_mem(void *data, u32 n, Mp4Io **io) __asm__("FUN_08131020");
int mp4_file_parse(void *a, Mp4File *f, void *c) __asm__("FUN_08130ea0");
int mp4_src_open(void *a, Mp4Src **s) __asm__("FUN_08217580");
int mp4_io_open_src(Mp4Src *s, Mp4Io **io) __asm__("FUN_081349c0");

int mp4_file_close(Mp4File *f) __asm__("FUN_0812f480");
int mp4_file_close(Mp4File *f)
{
    int e = 0;
    if (!f) {
        e = -2;
        goto out;
    }
    if (f->io)
        f->io->close(f->io);
    if (f->src) {
        f->src->stop(f->src);
        f->src->release(f->src);
    }
    if (f->ext)
        f->ext->release(f->ext);
    if (f->moov)
        f->moov->release(f->moov);
    if (f->x10)
        f->x10->release(f->x10);
    mp4_free(f);
    if (d_08381fc8 == 1) {
        mp4_lib_fini_a();
        mp4_lib_fini_b();
    }
    d_08381fc8--;
out:
    return e;
}

int mp4_file_open_buf(void *a, unsigned char **buf, void *c) __asm__("FUN_0812f5c0");
int mp4_file_open_buf(void *a, unsigned char **buf, void *c)
{
    u32 n;
    int e = 0;
    Mp4File *f = (Mp4File *)mp4_alloc(28);
    if (!f) {
        e = -3;
        goto out;
    }
    f->type = 1;
    d_08381fc8++;
    f->moov = 0;
    e = mp4_buf_size(buf, &n);
    if (e)
        goto out;
    e = mp4_io_open_mem(*buf, n, &f->io);
    if (e)
        goto out;
    e = mp4_file_parse(a, f, c);
out:
    return e;
}

int mp4_file_open(void *a, void *b, void *c) __asm__("FUN_0812f660");
int mp4_file_open(void *a, void *b, void *c)
{
    int e = 0;
    Mp4File *f = (Mp4File *)mp4_alloc(28);
    if (!f) {
        e = -3;
        goto fail;
    }
    f->type = 1;
    d_08381fc8++;
    f->moov = 0;
    e = mp4_src_open(b, &f->src);
    if (e)
        goto fail;
    e = mp4_io_open_src(f->src, &f->io);
    if (e)
        goto fail;
    e = mp4_file_parse(a, f, c);
    if (!e)
        goto out;
fail:
    mp4_file_close(f);
out:
    return e;
}

int mp4_file_track_count(Mp4File *f, u32 *n) __asm__("FUN_0812f700");
int mp4_file_track_count(Mp4File *f, u32 *n)
{
    int e = 0;
    if (!f) {
        e = -2;
        goto out;
    }
    if (__builtin_expect(f->moov != 0, 1))
        *n = f->moov->track_count(f->moov);
    else
        *n = e;
out:
    return e;
}

int mp4_file_duration(Mp4File *f, Mp4Dur *d) __asm__("FUN_0812f780");
int mp4_file_duration(Mp4File *f, Mp4Dur *d)
{
    int e = -2;
    Mp4Moov *m;
    Mp4Mvhd *h;
    if (!f)
        goto out;
    m = f->moov;
    h = m->mvhd;
    if (!d)
        goto out;
    e = -8;
    if (!h)
        goto out;
    e = m->parse_mvhd(m);
    if (e)
        goto out;
    *d = h->duration;
out:
    return e;
}

int mp4_file_timescale(Mp4File *f, u32 *s) __asm__("FUN_0812f7e0");
int mp4_file_timescale(Mp4File *f, u32 *s)
{
    int e = 0;
    Mp4Mvhd *h;
    if (!f) {
        e = -2;
        goto out;
    }
    h = f->moov->mvhd;
    if (!s) {
        e = -2;
        goto out;
    }
    if (!h) {
        e = -8;
        goto out;
    }
    *s = h->timescale;
out:
    return e;
}
