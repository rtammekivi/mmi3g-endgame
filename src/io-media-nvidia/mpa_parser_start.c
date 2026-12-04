/* asmtree-cflags: -gcc=2.95 -qnx -O2 -fno-function-cse */
/* asmtree-syms: memset=0x08045954 malloc=0x08045300 free=0x08045e64 AoLog=0x080453f0 calloc=0x08045510 strncmp=0x0804572c memcpy=0x0804524c strstr=0x080456cc sscanf=0x08045864 __divdi3_i4=0x08045630 __sdivsi3_i4=0x08045000 */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

struct mpega_io {
    void *f0;
    void *f4;
    long long (*read)(void *h, void *buf, long long len);
    long long (*read2)(void *h, void *buf, long long len);
    void *f10;
    long long (*seek)(void *h, long long off, int whence);
    void *f18;
    long long (*size)(void *h);
    int (*headers)(void *h, char **hdrs, int *len);
};

struct mpega_src {
    char *path;
    struct mpega_io *io;
    void *f8;
    void *handle;
};

struct mpega_meta {
    char pad[8];
    void *buf;
};

struct mpega_scan {
    int size;
    int n;
    int len;
    unsigned char *buf;
    long long pos;
    long long filesize;
    struct mpega_meta *meta;
    int f24;
};

struct mpega_xing {
    int id;
    int layer;
    int mode;
    int rate;
    int f10;
    int flags;
    int frames;
    int bytes;
    int scale;
    int info;
    unsigned char toc[100];
};

struct mp_info {
    int type;
    int fourcc;
    int channels;
    int bits;
    int rate;
    char pad0[0x408 - 0x14];
    int f408;
    int f40c;
    int f410;
    char pad1[0x434 - 0x414];
    int f434;
    long long duration;
    int bitrate;
    int f444;
    int f448;
    int f44c;
    char pad2[0x460 - 0x450];
};

struct mp_priv {
    int need;
    int held;
    unsigned char hdr[4];
    unsigned char ref[4];
    char pad0[0x5c - 0x10];
    int fsize;
    int bitrate;
    int offset;
    char pad1[0x70 - 0x68];
    int datalen;
    char pad2[0x80 - 0x74];
    int metaint;
    int meta_end;
    char pad3[0x98 - 0x88];
    struct mpega_meta *tags;
    char *metabuf;
    long long duration;
};

struct mp_obj;

struct mp_pad {
    int type;
    char *name;
    int f8;
    unsigned flags;
    struct mp_info info;
    struct mp_obj *filter;
};

struct mp_obj {
    int type;
    char *name;
    struct mp_pad *pad2;
    struct mp_pad *pad;
    struct mp_priv *priv;
    int f14;
    void *graph;
};

void AoLog(int level, const char *fmt, ...);
int MmfGetInputStream(struct mp_pad *p, struct mpega_src **src) __asm__("FUN_08095aa0");
int MmfGetGraphParams(void *graph, unsigned *params) __asm__("FUN_080959e0");
int mpega_scansize(void) __asm__("FUN_0808fd00");
int mpega_quick_scan(struct mp_obj *o) __asm__("FUN_08093600");
int mpega_scan(struct mpega_src *s, struct mpega_scan *sc, int size, int flags) __asm__("FUN_08092d00");
void mpega_tags_free(struct mpega_meta *t) __asm__("FUN_080908c0");
int mpega_find_header(unsigned char *buf, int len, int *offset, unsigned char *ref) __asm__("FUN_08090600");
int mpega_xing_parse(struct mpega_xing *x, unsigned char *h, int len) __asm__("FUN_0808f8c0");
int mpega_frame_bytes(unsigned char *h) __asm__("FUN_0808f780");
int mpega_frame_bitrate(unsigned char *h, int *rate) __asm__("FUN_0808f6a0");
int mpega_scan_frames(struct mpega_src *s, unsigned int segs, int frames, unsigned int start, long long size,
                      int *framelen, int *bitrate, int *rate) __asm__("FUN_08090040");
extern const char s_id3[] __asm__("d_082a45ec");
extern const char s_082a48c0[] __asm__("s_082a48c0");
extern const char s_082a48f0[] __asm__("s_082a48f0");
extern const char s_082a4930[] __asm__("s_082a4930");
extern const char s_082a4940[] __asm__("s_082a4940");

int FUN_08093660(struct mp_pad *p, struct mp_info *in, struct mp_info *out, int *done)
{
    struct mpega_xing x = { 0 };
    struct mpega_scan sc = { 0 };
    char buf[0x800];
    struct mpega_src *src;
    unsigned params;
    int sr;
    int found = 0;
    int flags = 1;
    int layer;
    int mode;
    int lsf;
    int size;
    char *hdrs;
    int len;
    struct mp_obj *o;
    unsigned char *h;
    int hsize;
    long long spf;
    long long secs;
    int rc;
    int n;
    char *q;

    if (p == NULL || p->filter == NULL || in == NULL)
        return 22;
    if ((rc = MmfGetInputStream(p, &src)) != 0)
        return rc;
    size = mpega_scansize();
    sc.size = size + 0x8b44;
    if ((sc.buf = malloc(sc.size)) == NULL)
        return 12;
    sc.n = src->io->read(src->handle, sc.buf, size + 0xb44);
    if (sc.n <= 23) {
        free(sc.buf);
        return 0xfa3;
    }
    sc.filesize = src->io->size(src->handle);
    if (sc.filesize < 0)
        sc.filesize = 0;
    o = p->filter;
    if (mpega_quick_scan(o)) {
        AoLog(5, s_082a48c0);
        flags = 3;
    }
    if (MmfGetGraphParams(o->graph, &params) != 0) {
        AoLog(3, s_082a48f0);
        params = found;
    }
    if (params & 1) {
        if ((sc.meta = calloc(1, 0x7f0)) == NULL) {
            free(sc.buf);
            return 12;
        }
        if ((o->priv->offset = mpega_scan(src, &sc, size, flags)) < 0) {
            if (sc.meta->buf != sc.buf)
                free(sc.buf);
            mpega_tags_free(sc.meta);
            o->priv->tags = NULL;
            return 48;
        }
        o->priv->tags = sc.meta;
    } else if (strncmp((char *)sc.buf, s_id3, 3) == 0) {
        hsize = sc.buf[6] << 21 | sc.buf[7] << 14 | sc.buf[8] << 7 | sc.buf[9];
        hsize += 10;
        if (sc.buf[5] & 0x10)
            hsize += 10;
        if (hsize <= 0x8000) {
            if ((sc.n = src->io->read(src->handle, sc.buf, hsize + size + 0xb44)) < hsize + 24) {
                free(sc.buf);
                return 48;
            }
            if (mpega_find_header(sc.buf + hsize, sc.n - hsize, &o->priv->offset, NULL) != 0) {
                free(sc.buf);
                return 48;
            }
            sc.pos = 0;
            o->priv->offset += hsize;
        } else {
            if (src->io->seek(src->handle, hsize, 0) < 0) {
                free(sc.buf);
                return 0xfa2;
            }
            sc.n = src->io->read2(src->handle, sc.buf, sc.size);
            if (sc.n <= 23) {
                free(sc.buf);
                return 48;
            }
            if (mpega_find_header(sc.buf, sc.n, &o->priv->offset, NULL) != 0) {
                free(sc.buf);
                return 48;
            }
            sc.pos = hsize;
            o->priv->offset += sc.pos;
        }
    } else if (mpega_find_header(sc.buf, sc.n, &o->priv->offset, NULL) != 0) {
        free(sc.buf);
        return 48;
    }

    h = sc.buf + (o->priv->offset - (int)sc.pos);
    layer = 3 - ((h[1] & 6) >> 1);
    mode = (h[3] & 0xc0) >> 6;
    lsf = (((signed char)h[1] >> 3) ^ 1) & 1;
    if (mpega_xing_parse(&x, h, sc.n - (o->priv->offset - (int)sc.pos)) && (x.flags & 2))
      if (x.flags & 1) {
        spf = 384;
        if (x.layer)
            spf = 1152;
        if (lsf)
            spf /= 2;
        if (x.rate != 0) {
            secs = spf * x.frames / x.rate;
            if (secs != 0) {
                o->priv->bitrate = x.bytes / secs / 125;
                o->priv->fsize = x.bytes / x.frames;
                o->priv->duration = spf * x.frames * 1000000 / x.rate;
                sr = x.rate;
                found = 1;
            }
        }
    }
    if (found == 0) {
        rc = 0;
        if ((flags & 2) || (rc = mpega_scan_frames(src, 6, 5, o->priv->offset, sc.filesize, &o->priv->fsize, &o->priv->bitrate, &sr)) != 0) {
            if (rc == 48) {
                if (sc.meta) {
                    if (sc.meta->buf != sc.buf)
                        free(sc.buf);
                    mpega_tags_free(sc.meta);
                    o->priv->tags = (struct mpega_meta *)found;
                } else
                    free(sc.buf);
                return rc;
            }
            o->priv->bitrate = mpega_frame_bitrate(h, &sr);
            o->priv->fsize = mpega_frame_bytes(h);
            if (o->priv->bitrate == 0 || o->priv->fsize == 0) {
                if (sc.meta) {
                    if (sc.meta->buf != sc.buf)
                        free(sc.buf);
                    mpega_tags_free(sc.meta);
                    o->priv->tags = (struct mpega_meta *)found;
                } else
                    free(sc.buf);
                return 48;
            }
        }
    }
    memcpy(o->priv->ref, h, 4);
    if (o->priv->offset > 0 && o->priv->offset > sc.pos
        && src->io->seek(src->handle, o->priv->offset, 0) < 0) {
        n = o->priv->offset - (int)sc.pos;
        while (n > 0) {
            int got;

            len = n;
            if (n > 0x800)
                len = 0x800;
            if ((got = src->io->read2(src->handle, buf, len)) <= 0)
                break;
            n -= got;
        }
    }
    if (src->io->headers(src->handle, &hdrs, &len) == 0 && (q = strstr(hdrs, s_082a4930)) != NULL) {
        sscanf(q + 12, s_082a4940, &o->priv->metaint);
        if (o->priv->metaint > 0) {
            o->priv->meta_end = o->priv->metaint - o->priv->offset;
            if ((o->priv->metabuf = calloc(1, 0xff0)) == NULL) {
                if (sc.meta) {
                    if (sc.meta->buf != sc.buf)
                        free(sc.buf);
                    mpega_tags_free(sc.meta);
                    o->priv->tags = NULL;
                } else
                    free(sc.buf);
                return 12;
            }
        }
    }
    if ((o->priv->datalen = sc.filesize) > 0) {
        o->priv->datalen -= o->priv->offset;
        if (o->priv->duration == 0 && o->priv->bitrate != 0)
            o->priv->duration = (long long)o->priv->datalen * 8000 / o->priv->bitrate;
    }
    if (out) {
        if (in->f408 % o->priv->fsize)
            in->f408 += o->priv->fsize - in->f408 % o->priv->fsize;
    }
    o->pad->info.type = 0x80000004;
    if (lsf) {
        if (layer == 0)
            o->pad->info.fourcc = 'M2A1';
        else if (layer == 1)
            o->pad->info.fourcc = 'M2A2';
        else
            o->pad->info.fourcc = 'M2A3';
        if (sr >= 16000 && sr <= 24000 && layer == 2)
            o->pad->info.fourcc = 'M2AP';
    } else {
        if (layer == 0)
            o->pad->info.fourcc = 'M1A1';
        else if (layer == 1)
            o->pad->info.fourcc = 'M1A2';
        else
            o->pad->info.fourcc = 'M1A3';
    }
    o->pad->info.f448 = in->f448;
    o->pad->info.f444 = in->f444;
    o->pad->info.f44c = in->f44c;
    o->pad->info.bitrate = o->priv->bitrate * 1000;
    o->pad->info.duration = o->priv->duration;
    o->pad->info.rate = sr;
    o->pad->info.bits = 16;
    o->pad->info.channels = mode == 3 ? 1 : 2;
    o->pad->info.f408 = in->f408;
    o->pad->info.f40c = in->f40c;
    o->pad->info.f434 = 2;
    o->pad->info.f410 = 2;
    if (sc.meta) {
        if (sc.meta->buf != sc.buf)
            free(sc.buf);
    } else
        free(sc.buf);
    return 0;
}
