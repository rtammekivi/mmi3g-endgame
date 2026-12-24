#include <string.h>

typedef struct HGFontDir {
    void *errors;
} HGFontDir;

typedef struct HGFontStream {
    HGFontDir *dir;
    int unk04[7];
    unsigned char data[1024];
    int pos;
    int count;
} HGFontStream;

extern int hgFontFileRead(HGFontStream *f, void *buf, int off, int len) __attribute__((visibility("hidden")));
extern void hgError(void *errors, int code, const char *msg);
const char hgFontReadError[] __attribute__((visibility("hidden"))) = "Read error while reading font file";

static __inline__ int hgMin(int a, int b)
{
    if (b < a)
        a = b;
    return a;
}

int hgFontStreamRead(HGFontStream *f, void *buf, int off, int len)
{
    char *p = buf;
    int n = 0;
    int skip;
    int ok = 1;

    if (len == 0)
        return 0;
    if (len < 0)
        return -1;
    if (len > 1024) {
        int got = hgFontFileRead(f, p, off, len);

        if (got >= len)
            return got;
        hgError(f->dir->errors, 6, hgFontReadError);
        return -1;
    }
    skip = off - f->pos;
    if (skip >= 0) {
        n = hgMin(f->count - skip, len);
    }
    while (ok) {
        if (n > 0) {
            memcpy(p, f->data + skip, n);
            len -= n;
            p += n;
            off += n;
        }
        if (len == 0)
            break;
        f->count = hgFontFileRead(f, f->data, off, 1024);
        f->pos = off;
        if (f->count < len) {
            hgError(f->dir->errors, 6, hgFontReadError);
            break;
        }
        skip = 0;
        n = len;
    }
    return 0;
}
