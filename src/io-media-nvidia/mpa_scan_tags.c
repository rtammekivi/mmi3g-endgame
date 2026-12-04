/* asmtree-cflags: -gcc=2.95 -qnx -O2 -fno-function-cse */
/* asmtree-syms: memcpy=0x0804524c AoLog=0x080453f0 strncmp=0x0804572c */
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

struct mpega_io {
    void *f0;
    void *f4;
    int64_t (*read)(void *h, void *buf, int64_t len);
    int64_t (*read2)(void *h, void *buf, int64_t len);
    void *f10;
    int64_t (*seek)(void *h, int64_t off, int whence);
    void *f18;
    int64_t (*size)(void *h);
};

struct mpega_src {
    char *path;
    struct mpega_io *io;
    void *f8;
    void *handle;
};

struct mpega_id3 {
    int size;
    unsigned char *cur;
    unsigned char *buf;
    char pad[0x7e8 - 12];
    int64_t v1pos;
};

struct mpega_scan {
    int size;
    int n;
    int len;
    unsigned char *buf;
    int64_t pos;
    int64_t filesize;
    struct mpega_id3 *meta;
    int f24;
};

void AoLog(int level, const char *fmt, ...);
extern const char s_id3[] __asm__("d_082a45ec"); extern const char s_082a47f4[] __asm__("s_082a47f4"); extern const char s_082a4828[] __asm__("s_082a4828"); extern const char s_082a4868[] __asm__("s_082a4868");
int mpega_find_header(unsigned char *buf, int len, unsigned int *offset, unsigned char *ref) __asm__("FUN_08090600");
int mpega_parse_id3v22(struct mpega_id3 *t) __asm__("FUN_080918a0");
int mpega_parse_id3v2(struct mpega_id3 *t, int v4) __asm__("FUN_08090d60");
int mpega_parse_id3v1(struct mpega_id3 *t, struct mpega_src *s) __asm__("FUN_080920a0");
int mpega_parse_frames(struct mpega_id3 *t, int64_t remain, unsigned char *buf, int64_t len) __asm__("FUN_08092620");

int FUN_08092d00(struct mpega_src *s, struct mpega_scan *sc, int size, int flags)
{
    unsigned char hdr[10];
    unsigned char ext[4];
    unsigned int off = 0;
    int64_t remain = 0;
    struct mpega_id3 *t = sc->meta;
    int extsize = 0;
    int64_t pos;
    int need;
    int n, len;
    unsigned char *p;

    if (strncmp(sc->buf, s_id3, 3) == 0) {
        memcpy(hdr, sc->buf, 10);
        t->size = n = sc->buf[6] << 21 | sc->buf[7] << 14 | sc->buf[8] << 7 | sc->buf[9];
        p = sc->buf;
        sc->len = n + 10;
        len = sc->len;
        if (p[5] & 0x10)
            len = n + 20;
        sc->len = len;
        if (len <= 0x8000) {
            need = size + len + 0xb44;
            if (sc->n < need) {
                sc->n = s->io->read(s->handle, p, need);
                if (sc->n < sc->len + 24)
                    return -1;
            }
            t->cur = t->buf = sc->buf;
            if ((unsigned char)(hdr[3] - 2) <= 2 && hdr[4] == 0) {
                if ((unsigned char)(sc->buf[3] - 3) <= 1 && (sc->buf[5] & 0x40)) {
                    memcpy(ext, sc->buf + 10, 4);
                    extsize = ext[0] << 21 | ext[1] << 14 | ext[2] << 7 | ext[3];
                }
                extsize += 10;
                if (extsize < sc->len) {
                    t->cur = t->buf + extsize;
                    switch (hdr[3]) {
                    case 2:
                        mpega_parse_id3v22(t);
                        break;
                    case 3:
                        mpega_parse_id3v2(t, 0);
                        break;
                    case 4:
                        mpega_parse_id3v2(t, 1);
                        break;
                    }
                } else
                    AoLog(2, s_082a47f4);
            }
            if (sc->filesize != 0)
                remain = sc->filesize - sc->len;
            mpega_parse_frames(t, remain, sc->buf + sc->len, sc->n - sc->len);
            if (mpega_find_header(sc->buf + sc->len, sc->n - sc->len, &off, 0) == 0)
                return sc->len + off;
        } else if (s->io->seek(s->handle, sc->len, 0) != -1) {
            sc->pos = sc->len;
            if ((sc->n = s->io->read2(s->handle, sc->buf, sc->size)) > 24
                && mpega_find_header(sc->buf, sc->n, &off, 0) == 0) {
                if (sc->filesize != 0)
                    remain = sc->filesize - sc->len - off;
                if (mpega_parse_frames(t, remain, sc->buf + off, sc->n - off))
                    t->v1pos = 0;
                if (!(flags & 2)) {
                    sc->pos = s->io->seek(s->handle, -128, 2);
                    if (sc->pos != -1) {
                        if (mpega_parse_id3v1(t, s) > 0)
                            t->v1pos = sc->pos;
                        else
                            AoLog(3, s_082a4828, hdr[3],
                                  sc->len, 0x8000, s->path);
                    }
                }
                if ((flags & 1) && s->io->seek(s->handle, sc->len, 0) < 0) {
                    AoLog(2, s_082a4868);
                    return -1;
                }
                sc->pos = sc->len;
                return sc->pos + off;
            }
        }
    } else if (mpega_find_header(sc->buf, sc->n, &off, 0) == 0) {
        if (sc->filesize != 0)
            remain = sc->filesize - off;
        mpega_parse_frames(t, remain, sc->buf + off, sc->n - off);
        if (!(flags & 2)) {
            pos = s->io->seek(s->handle, -128, 2);
            if (pos != -1) {
                if (mpega_parse_id3v1(t, s) > 0)
                    t->v1pos = pos;
                if ((flags & 1) && s->io->seek(s->handle, 0, 0) < 0)
                    return -1;
            }
        }
        return off;
    }
    return -1;
}
