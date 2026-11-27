#include <stdlib.h>
#include <stdint.h>

struct mpega_io {
    void *f0;
    void *f4;
    int64_t (*read)(void *h, void *buf, int64_t len);
    void *fc;
    void *f10;
    void *f14;
    void *f18;
    int64_t (*size)(void *h);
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
    int f8;
    unsigned char *buf;
    int f10;
    int f14;
    int64_t filesize;
    struct mpega_meta *meta;
    int f24;
};

int mpega_scansize(void);
int mpega_probe(struct mpega_src *s, int size) __asm__("FUN_0810aa00");
void mpega_scan(struct mpega_src *s, struct mpega_scan *sc, int size, int flags);

struct mpega_meta *mpega_read_metadata(struct mpega_src *s)
{
    struct mpega_scan sc = { 0 };
    int size;

    size = mpega_scansize();
    if (!mpega_probe(s, size))
        return NULL;
    sc.size = size + 0x8b44;
    if ((sc.buf = malloc(sc.size)) == NULL)
        return NULL;
    if ((sc.meta = calloc(1, 0x7f0)) == NULL) {
        free(sc.buf);
        return NULL;
    }
    sc.n = s->io->read(s->handle, sc.buf, size + 0xb44);
    if (sc.n <= 23) {
        free(sc.buf);
        free(sc.meta);
        return NULL;
    }
    sc.filesize = s->io->size(s->handle);
    if (sc.filesize < 0)
        sc.filesize = 0;
    mpega_scan(s, &sc, size, 0);
    if (sc.meta->buf != sc.buf)
        free(sc.buf);
    return sc.meta;
}
