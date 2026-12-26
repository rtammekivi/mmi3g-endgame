#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include "hg.h"

typedef int img_lib_t;
extern char IO_FD[], IO_MEM[];
extern void *io_open(void *handler, int mode, ...);
extern int img_lib_attach(img_lib_t *ilib);
extern void img_lib_detach(img_lib_t ilib);

typedef struct HGIImageLib {
    img_lib_t lib;
    void *ctx;
    pthread_mutex_t mutex;
} HGIImageLib;

extern int hgMutexCreate(pthread_mutex_t *m);
extern void hgMutexDestroy(pthread_mutex_t *m);
extern int hgMutexLock(pthread_mutex_t *m);
extern int hgMutexUnlock(pthread_mutex_t *m);
extern void *hgSysMalloc(int size);
extern void hgSysFree(void *p);

HGIImageLib *hgiCreate(void *ctx);
void hgiDestroy(HGIImageLib *l);
typedef struct HGImage HGImage;

typedef struct HGIStream {
    HGImage *owner;
    int state;
    char *buf;
    int len;
    int cap;
    HGIImageLib *lib;
} HGIStream;

void hgiLoadFile(HGIImageLib *l, HGError *err, HGImage *out, const char *path);
HGIStream *hgiStreamCreate(HGIImageLib *l, HGImage *owner);
void hgiStreamDestroy(HGIStream *s);
int hgiStreamWrite(HGIStream *s, const void *data, int n);

static void *hgiFunctions[] = {
    hgiCreate,
    hgiDestroy,
    hgiLoadFile,
    hgiStreamCreate,
    hgiStreamDestroy,
    hgiStreamWrite,
};

void *hgiGetFunctions(void)
{
    return hgiFunctions;
}

void *hglGetNull(void)
{
    return 0;
}

HGIImageLib *hgiCreate(void *ctx)
{
    HGIImageLib *l = hgAlloc(ctx, sizeof(HGIImageLib), 0, 0, 0);

    if (l == 0) {
        hgOutOfMemory(ctx);
        return 0;
    }
    l->ctx = ctx;
    l->lib = 0;
    if (img_lib_attach(&l->lib) != 0) {
        hgError(ctx, 6, "Couldn't open image lib.");
        hgFree(ctx, l);
        return 0;
    }
    if (hgMutexCreate(&l->mutex))
        return l;
    hgError(ctx, 6, "Could't create mutex.");
    img_lib_detach(l->lib);
    hgFree(ctx, l);
    return 0;
}

void hgiDestroy(HGIImageLib *l)
{
    hgMutexDestroy(&l->mutex);
    img_lib_detach(l->lib);
    hgFree(l->ctx, l);
}

struct HGImage {
    int unk00[6];
    int width;
    int height;
    int unk20[21];
    void *pixels;
    void *data;
    int format;
};

typedef struct img_t {
    unsigned char *data;
    unsigned stride;
    unsigned w;
    unsigned h;
    unsigned format;
    unsigned npalette;
    void *palette;
    unsigned flags;
    unsigned transparency;
} img_t;

extern int img_load(img_lib_t ilib, void *io, void *decoder, img_t *img);
extern void io_close(void *io);

int hgiLoad(HGIImageLib *l, HGError *err, HGImage *out, void *io);

void hgiLoadFile(HGIImageLib *l, HGError *err, HGImage *out, const char *path)
{
    int fd;
    void *io;

    hgErrorInit(err);
    fd = open(path, O_RDONLY);
    if (fd == -1) {
        hgErrorSet(err, 0x100, "Could not open file.");
        return;
    }
    io = io_open(IO_FD, 1, fd);
    if (io == 0) {
        hgErrorSet(err, 0x100, "Could not create memory stream.");
        close(fd);
        return;
    }
    hgiLoad(l, err, out, io);
    close(fd);
}

HGIStream *hgiStreamCreate(HGIImageLib *l, HGImage *owner)
{
    void *ctx = l->ctx;
    HGIStream *s = hgAllocChecked(ctx, sizeof(HGIStream), 0, 0, 0);

    if (s == 0)
        return 0;
    s->buf = hgAllocChecked(ctx, 0x20000, 0, 0, 0);
    if (s->buf == 0) {
        hgFree(ctx, s);
        return 0;
    }
    s->owner = owner;
    s->len = 0;
    s->cap = 0x20000;
    s->state = 2;
    s->lib = l;
    return s;
}

void hgiStreamDestroy(HGIStream *s)
{
    if (s == 0)
        return;
    if (s->buf != 0)
        hgFree(s->lib->ctx, s->buf);
    hgFree(s->lib->ctx, s);
}

static void hgiStreamAppend(HGIStream *s, const void *data, int n);

int hgiStreamWrite(HGIStream *s, const void *data, int n)
{
    void *ctx = *(void **)s->owner;
    HGError err;
    void *io;
    int r;

    if (n == 0)
        return 2;
    if (n > 0) {
        hgiStreamAppend(s, data, n);
        return s->state;
    }
    io = io_open(IO_MEM, 1, s->cap, s->buf);
    if (io == 0) {
        hgError(ctx, 0x100, "Could not open memory stream.");
        return 1;
    }
    hgErrorInit(&err);
    r = hgiLoad(s->lib, &err, s->owner, io);
    hgErrorReport(&err, ctx);
    return r ? 3 : 1;
}

static void hgiStreamAppend(HGIStream *s, const void *data, int n)
{
    void *ctx = s->lib->ctx;
    int room = s->cap - s->len;

    if (n <= 0) {
        s->state = 2;
        return;
    }
    if (n > room) {
        char *p = hgRealloc(ctx, s->buf, s->cap + 0x8000);

        if (p == 0) {
            s->state = 0;
            hgOutOfMemory(ctx);
            return;
        }
        s->buf = p;
        s->cap += 0x8000;
    }
    s->state = 2;
    memcpy(s->buf + s->len, data, n);
    s->len += n;
}

static int hgiSetFormat(img_t *img, int format);

static __inline__ int hgiBytesPerPixel(unsigned format)
{
    switch (format) {
    case 1:
    case 2:
        return 4;
    case 3:
        return 1;
    }
    return 0;
}

int hgiLoad(HGIImageLib *l, HGError *err, HGImage *out, void *io)
{
    img_t img = {0};
    unsigned char *data, *dst;
    unsigned stride, row, y;
    int rc;

    if (!hgiSetFormat(&img, out->format)) {
        io_close(io);
        hgErrorSet(err, 6, "Unknown bitmap format.");
        return 0;
    }
    hgMutexLock(&l->mutex);
    rc = img_load(l->lib, io, 0, &img);
    hgMutexUnlock(&l->mutex);
    io_close(io);
    if (rc != 0) {
        hgErrorSet(err, 6, "Could not decode image.");
        return 0;
    }
    if (out->format == 3) {
        if (!(img.flags & 2)) {
            if (img.flags & 16)
                hgSysFree(img.data);
            hgErrorSet(err, 6, "Image lib did not set format.");
            return 0;
        }
        if (img.format != 8) {
            if (img.flags & 16)
                hgSysFree(img.data);
            hgErrorSet(err, 6, "Unsupported file format for alpha Bitmap.");
            return 0;
        }
    }
    data = img.data;
    stride = img.stride;
    row = img.w * hgiBytesPerPixel(out->format);
    if (!(img.flags & 16)) {
        hgErrorSet(err, 6, "Could not access decoded image.");
        return 0;
    }
    if (stride != row) {
        out->pixels = hgSysMalloc(img.h * row);
        if (out->pixels == 0) {
            hgErrorSet(err, 3, "");
            return 0;
        }
        dst = out->pixels;
        for (y = 0; y < img.h; y++)
            memcpy(dst + y * row, data + y * stride, row);
        hgSysFree(img.data);
    } else
        out->pixels = img.data;
    out->data = out->pixels;
    out->width = img.w;
    out->height = img.h;
    return 1;
}

static const int hgiEndian = 0x12345678;

static int hgiSetFormat(img_t *img, int format)
{
    switch (format) {
    case 1:
        img->flags |= 2;
        img->format = *(const char *)&hgiEndian != 0x12 ? 0x1520 : 0x1620;
        return 1;
    case 2:
        img->flags |= 2;
        img->format = *(const char *)&hgiEndian != 0x12 ? 0x1120 : 0x1220;
        return 1;
    case 3:
        return 1;
    }
    return 0;
}
