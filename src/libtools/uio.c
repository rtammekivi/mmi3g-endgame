#include "uio.h"

#define PARK(n) void n(void) {}

static struct uio_rec uio_tab[64] __attribute__((used));
static int uio_error __attribute__((used)) = 0;
static int uio_verbose __attribute__((used)) = 0;

static int FUN_00027504(unsigned x)
{
    return x >> 24;
}

int uio_getSwapFlag(int n)
{
    struct uio_rec *r = &uio_tab[n];

    if (r->type == 0) {
        r->error = 0x8481;
        uio_error = 0x8481;
        return -1;
    }
    return r->swap != 0;
}
extern int StarRec_PAL_strlen(const char *s);

static int FUN_00027568(int a, int b, const char *s)
{
    return StarRec_PAL_strlen(s);
}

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
    struct uio_rec *r;

    if ((src != 0) & (total != 0)) {
        r = &uio_tab[idx];
        if (total <= r->size - r->pos) {
            StarRec_PAL_memcpy(r->buf + r->pos, src, total);
            r->pos += total;
            return n;
        }
    }
    return 0;
}

PARK(FUN_0002766c);
static char *FUN_0002773c(char *dst, const char *src, int n)
{
    const char *e = src + n;
    char *d = dst;

    while (n > 0 && *--e == 32)
        n--;
    if (n > 0) {
        int i = n;
        while (i--)
            *d++ = *src++;
    }
    *d = 0;
    return dst;
}

PARK(FUN_00027778);
PARK(read_ni1);
PARK(skip_ni1);
PARK(FUN_0002791c);
PARK(FUN_00027a80);
int uio_getfd(unsigned n)
{
    int rc = 0;

    if (n < 64) {
        struct uio_rec *r = &uio_tab[n];
        if (r->size == 0)
            rc = r->fd;
    }
    return rc;
}

int uio_getErrorCode(unsigned n)
{
    struct uio_rec *r;

    if (n > 63)
        return uio_error;
    r = &uio_tab[n];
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
    struct uio_rec *r = &uio_tab[n];

    if (r->type == 0) {
        r->error = 0x8481;
        uio_error = 0x8481;
        return -1;
    }
    return r->version;
}

int uio_hasExtensions(int n)
{
    struct uio_rec *r = &uio_tab[n];

    if (r->type == 0) {
        r->error = 0x8481;
        uio_error = 0x8481;
        return -1;
    }
    return FUN_00027504(r->version) > 1;
}

int uio_getVersionMajor(int n)
{
    struct uio_rec *r = &uio_tab[n];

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
        struct uio_rec *r = &uio_tab[n];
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
