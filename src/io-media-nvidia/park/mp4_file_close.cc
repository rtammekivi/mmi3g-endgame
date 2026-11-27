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
    int (*release)(Mp4Ext *e);
};

struct Mp4Mvhd {
    char pad[92];
    u32 timescale;
    u64 duration;
};

struct Mp4Moov;
struct Mp4Moov {
    char pad[64];
    int (*release)(Mp4Moov *m);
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

