#include "uio.h"

#define PARK(n) void n(void) {}
#define PARK_BODY(n)

static struct uio_rec uio_tab[64] __attribute__((used));
static char uio_skipbuf[256] __attribute__((used));
static int uio_error __attribute__((used)) = 0;
static int uio_verbose __attribute__((used)) = 0;

static int FUN_00027504(unsigned x)
{
    return x >> 24;
}

int uio_getSwapFlag(int n)
{
    struct uio_rec *base = uio_tab;
    struct uio_rec *r = &base[n];

    if (r->type == 0) {
        r->error = 0x8481;
        uio_error = 0x8481;
        return -1;
    }
    return r->swap != 0;
}
PARK(FUN_00027568);

static void FUN_00027590(char *p)
{
    char t = p[0];
    p[0] = p[3];
    p[3] = t;
    t = p[1];
    p[1] = p[2];
    p[2] = t;
}

static int FUN_000275b8(unsigned n, int err)
{
    uio_error = err;
    if (n < 64)
        uio_tab[n].error = err;
    return err;
}

extern void *StarRec_PAL_memcpy(void *d, const void *s, unsigned n);

static int FUN_000275f8(const void *src, unsigned size, unsigned n, int idx)
{
    unsigned total = size * n;
    struct uio_rec *base;
    struct uio_rec *r;
    int rc = 0;

    if ((src != 0) & (total != 0)) {
        base = uio_tab;
        r = &base[idx];
        if (total <= r->size - r->pos) {
            StarRec_PAL_memcpy(r->buf + r->pos, src, total);
            rc = n;
            r->pos += total;
        }
    }
    return rc;
}

PARK(FUN_0002766c);
PARK(FUN_0002773c);

extern int StarRec_PAL_fread(void *p, int size, int n, void *fp);

int FUN_00027778(int idx, char *dst, int n)
{
    struct uio_rec *base = uio_tab;
    struct uio_rec *r = &base[idx];
    struct uio_rec *q;
    struct uio_rec *b2;
    int rc;

    if (r->type == 0) {
        r->error = 0x8481;
        uio_error = 0x8481;
        return -1;
    }
    if (r->remain != 0) {
        int left = r->remain - r->limit;
        if (n > left)
            n = left;
        if (n == 0) {
            r->error = 0x8408;
            return 0;
        }
        r->limit += n;
    }
    b2 = uio_tab;
    q = &b2[idx];
    if (q->size == 0) {
        rc = StarRec_PAL_fread(dst, 1, n, (void *)q->fd);
        if (rc == -1)
            FUN_000275b8(idx, 0x8405);
    } else {
        int left;
        if (dst == 0) {
            FUN_000275b8(idx, 0x8405);
            return -1;
        }
        left = q->size - q->pos;
        if (n > left)
            n = left;
        if (n <= 0) {
            FUN_000275b8(idx, 0x8408);
            return 0;
        }
        StarRec_PAL_memcpy(dst, q->buf + q->pos, n);
        q->pos += n;
        rc = n;
    }
    return rc;
}

int read_ni1(int idx, char *dst, int n) {}
PARK_BODY(read_ni1);

int skip_ni1(int idx, int n)
{
    int left = n;
    int r;

    while (left > 256) {
        r = read_ni1(idx, uio_skipbuf, 256);
        if (r != 256)
            return -1;
        left -= r;
    }
    if (left != 0) {
        r = read_ni1(idx, uio_skipbuf, left);
        if (r != left)
            return -1;
    }
    return n;
}

PARK(FUN_0002791c);
PARK(FUN_00027a80);
int uio_getfd(unsigned n)
{
    int rc = 0;

    if (n < 64) {
        struct uio_rec *base = uio_tab;
    struct uio_rec *r = &base[n];
        if (r->size == 0)
            rc = r->fd;
    }
    return rc;
}

int uio_getErrorCode(unsigned n)
{
    struct uio_rec *base;
    struct uio_rec *r;

    if (n > 63)
        return uio_error;
    base = uio_tab;
    r = &base[n];
    if (r->type == 0) {
        r->error = 0x8481;
        uio_error = 0x8481;
        return 0x8481;
    }
    return r->error;
}

int uio_setVerbose(int v)
{
    int old = uio_verbose;
    uio_verbose = v;
    return old;
}

int uio_getVersionRaw(int n)
{
    struct uio_rec *base = uio_tab;
    struct uio_rec *r = &base[n];

    if (r->type == 0) {
        r->error = 0x8481;
        uio_error = 0x8481;
        return -1;
    }
    return r->version;
}

int uio_hasExtensions(int n)
{
    struct uio_rec *base = uio_tab;
    struct uio_rec *r = &base[n];

    if (r->type == 0) {
        r->error = 0x8481;
        uio_error = 0x8481;
        return -1;
    }
    return FUN_00027504(r->version) > 1;
}

int uio_getVersionMajor(int n)
{
    struct uio_rec *base = uio_tab;
    struct uio_rec *r = &base[n];

    if (r->type == 0) {
        r->error = 0x8481;
        uio_error = 0x8481;
        return -1;
    }
    return FUN_00027504(r->version);
}

int uio_getBufferPos(unsigned n)
{
    int rc = -1;

    if (n < 64) {
        struct uio_rec *base = uio_tab;
    struct uio_rec *r = &base[n];
        if (r->type == 1) {
            if (r->size != 0)
                rc = r->pos;
        }
    }
    return rc;
}

PARK(closefile);
PARK(uio_open_buffer);
PARK(uio_open);
PARK(read_ni2);
PARK(read_i2);
PARK(read_ni2p);
PARK(write_ni2);
PARK(write_i2);
PARK(write_ni1);
PARK(read_ni4);
PARK(read_i4);
PARK(FUN_00028488);
PARK(read_i2_array);
PARK(skip_ni4);
PARK(read_ni4p);
PARK(read_i4_array);
PARK(write_ni4);
PARK(write_i4);
PARK(FUN_00028774);
PARK(write_i2_array);
PARK(openfile);
PARK(write_i4_array);
PARK(read_nr4);
PARK(read_r4);
PARK(read_nr4p);
PARK(read_r4_array);
PARK(write_nr4);
PARK(write_r4);
PARK(write_r4_array);
PARK(writestring);
