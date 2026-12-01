#include <stdlib.h>
#include <string.h>

struct mpega_io {
    void *f0;
    void *f4;
    long long (*read)(void *h, void *buf, unsigned long long len);
};

struct mpega_src {
    char *path;
    struct mpega_io *io;
    void *f8;
    void *handle;
};

int mpega_scansize(void);
int mpega_find_header(unsigned char *buf, int len, int *offset, unsigned char *ref);

const char s_id3[] __asm__("d_081f6be4") = "ID3";

int mpega_probe(struct mpega_src *s, int size)
{
    int ret = 0;
    unsigned char *buf;
    int n;
    int tag;
    char *ext;

    if (size == 0)
        size = mpega_scansize();
    n = size + 0xb44;
    buf = malloc(n);
    if (buf == NULL) {
fail:
        return 0;
    }
    n = s->io->read(s->handle, buf, (unsigned)n);
    if (n < 24 || (buf[0] == 0 && buf[1] == 0 && buf[2] == 1 && buf[3] == 0xba)) {
        free(buf);
        goto fail;
    }
    if (strncmp((char *)buf, s_id3, 3) == 0) {
        int off = 0;

        tag = buf[6] << 21 | buf[7] << 14 | buf[8] << 7 | buf[9];
        tag += 10;
        if (buf[5] & 0x10)
            tag += 10;
        free(buf);
        if (tag <= 0x8000) {
            n = (tag + size + 7) & ~3;
            buf = malloc(n);
            if (buf == NULL)
                goto fail;
            n = s->io->read(s->handle, buf, (unsigned)n);
            if ((unsigned)n < tag + 24 || mpega_find_header(buf + tag, n - tag, &off, NULL) != 0) {
                free(buf);
                goto fail;
            }
            free(buf);
            return 80;
        }
        ext = strrchr(s->path, '.');
        if (ext && (strnicmp(ext, ".mp1", 4) == 0 || strnicmp(ext, ".mp2", 4) == 0
                || strnicmp(ext, ".mp3", 4) == 0 || strnicmp(ext, ".mpa", 4) == 0))
            return 40;
        return 20;
    }
    if ((buf[0] == 0xff && (buf[1] & 0xf0) == 0xf0) || ((buf[1] & 0xf8) == 0xe0 && ((buf[1] & 6) >> 1) == 1)) {
        ret = 0;
        if (buf[1] & 6)
            ret = 80;
    } else if (mpega_find_header(buf, n, NULL, NULL) == 0)
        ret = 75;
    free(buf);
    return ret;
}

int mpega_probe0(struct mpega_src *s)
{
    return mpega_probe(s, 0);
}
