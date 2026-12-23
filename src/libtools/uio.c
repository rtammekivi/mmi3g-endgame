#include "uio.h"

#define PARK(n) void n(void) {}
#define PARK_BODY(n)

static struct uio_rec uio_tab[64] __attribute__((used));
static char uio_skipbuf[256] __attribute__((used));
static int uio_error __attribute__((used)) = 0;
static int uio_verbose __attribute__((used)) = 0;
static int uio_inited __attribute__((used)) = 0;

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
extern int StarRec_PAL_strlen(const char *s);
extern int StarRec_PAL_fopen(const char *name, const char *mode);
extern int StarRec_PAL_fwrite(const void *p, int size, int n, void *fp);

static void FUN_00027568(int a, const char *b, const char *c)
{
    int r = StarRec_PAL_strlen(c);

    if (r != 0) {
    }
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

extern char *StarRec_PAL_strncpy(char *d, const char *s, int n);


struct uio_hdr {
    int magic;
    int size;
    int version;
    int w12;
    int w16;
    char text[64];
};

void FUN_0002766c(int idx, const char *s, int n, int ver)
{
    struct uio_hdr h;
    struct uio_hdr *p = &h;
    struct uio_rec *base;
    struct uio_rec *r;
    int i;

    h.text[0] = 0;
    h.magic = ver != 0 ? 0x3220100 : 0x3020100;
    p->size = 0;
    p->version = ver;
    p->w12 = 0;
    p->w16 = 0;
    for (i = 0; i < 64; i++)
        p->text[i] = 0;
    if (s != 0)
        StarRec_PAL_strncpy(p->text, s, n > 63 ? 63 : n);
    base = uio_tab;
    r = &base[idx];
    if (r->size == 0) {
        if (StarRec_PAL_fwrite(&h, 84, 1, (void *)r->fd) != 84)
            FUN_000275b8(idx, 0x8407);
    } else {
        if (FUN_000275f8(&h, 1, 84, idx) != 84)
            FUN_000275b8(idx, 0x8407);
    }
}
char *FUN_0002773c(char *d, const char *s, int n)
{
    const char *p = s + n;
    int i;

    while (n > 0 && *--p == ' ')
        n--;
    p = d;
    for (i = 0; i < n; i++)
        *d++ = *s++;
    *d = 0;
    return (char *)p;
}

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

int read_ni1(int idx, char *dst, int n)
{
    int r = FUN_00027778(idx, dst, n);

    if (r != 0) {
    }
    return r;
}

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


static inline int uio_check(int idx, struct uio_hdr *h, int got)
{
    struct uio_rec *base;
    struct uio_rec *r;

    if (got != 84) {
        base = uio_tab;
        r = &base[idx];
        r->error = 0x8408;
        uio_error = 0x8408;
        return 0;
    }

    switch (h->magic) {
    case 0x3020100:
    case 0x3220100:
        base = uio_tab;
        r = &base[idx];
        r->swap = 0;
        break;
    case 0x10203:
    case 0x12203:
        base = uio_tab;
        r = &base[idx];
        r->swap = 1;
        break;
    default:
        base = uio_tab;
        r = &base[idx];
        r->error = 0x840a;
        uio_error = 0x840a;
        return 0;
    }
    return 1;
}
int FUN_0002791c(int idx, int name, int a, int b)
{
    struct uio_hdr h;
    int ok;
    int got = FUN_00027778(idx, (char *)&h, 84);
    if (got == -1) {
        FUN_000275b8(idx, 0x8405);
        return 0;
    }
    ok = uio_check(idx, &h, got);
    if (ok != 0) {
        struct uio_rec *base = uio_tab;
        struct uio_rec *r = &base[idx];
        r->limit = 84;
        r->remain = h.size;
        r->version = h.version;
        if (r->swap != 0) {
            FUN_00027590((char *)&uio_tab[idx].limit);
            FUN_00027590((char *)&uio_tab[idx].remain);
            FUN_00027590((char *)&uio_tab[idx].version);
        }
        if (a != 0)
            StarRec_PAL_memcpy((void *)a, h.text, b);
        return 1;
    }
    return 0;
}
static int FUN_00027a80(int h, int got, int total, int size)
{
    char tmp[16];
    int i;

    if ((unsigned)(got + 1) > 1) {
        for (i = 0; i < total - got; i++) {
            int r = FUN_00027778(h, tmp, size);
            if (r <= 0)
                return r;
        }
    }
    return got;
}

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

extern int StarRec_PAL_fclose(void *fp);

void closefile(unsigned idx, int name, const char *what, int trace)
{
    struct uio_rec *base;
    struct uio_rec *r;

    if (idx <= 63) {
        base = uio_tab;
        r = &base[idx];
        if (r->size == 0)
            StarRec_PAL_fclose((void *)r->fd);
        if (trace != 0)
            FUN_00027568(name, "closed", what);
        r->type = 0;
        r->fd = 0;
        r->buf = 0;
        r->size = 0;
    }
}
extern int StarRec_PAL_printf(const char *fmt, ...);

#define UIO_FREE(i)                                                                                     \
    do {                                                                                                \
        for ((i) = 0; (i) < 64; (i)++)                                                                  \
            if (uio_tab[i].fd == 0)                                                                     \
                break;                                                                                  \
    } while (0)

int uio_open_buffer(char *buf, int size, int a, int b, int mode, int kind)
{
    int i;
    struct uio_rec *r;
    const char *nm = "Buffer";
    if (uio_inited == 0) {
        uio_tab[0].fd = uio_inited;
        for (i = 1; i < 64; i++)
            uio_tab[i].fd = 0;
        uio_inited = 1;
    }
    if (kind == 4) {
        UIO_FREE(i);
        if (i > 63)
            goto full;
        if (buf == 0) {
            uio_error = 0x8406;
            return -1;
        }
        if (size < 1) {
            uio_error = 0x8406;
            return -1;
        }
        r = &uio_tab[i];
        r->pos = 0;
        r->limit = 0;
        r->type = 1;
        r->fd = 1;
        r->buf = buf;
        r->size = size;
        r->remain = 0;
        r->version = 0;
        if (FUN_0002791c(i, (int)nm, a, b) == 0) {
            closefile(i, (int)nm, "", 0);
            return -1;
        }
        if (uio_verbose != 0) {
            StarRec_PAL_printf("uio_open_buffer/r %s (V=0x%08lx, fd=%ld)\n", nm, r->version, i);
            return i;
        }
        goto ret;
    }
    if (kind == 8) {
        UIO_FREE(i);
        if (i > 63) {
        full:
            uio_error = 0x840e;
            return -1;
        }
        if (buf == 0) {
            uio_error = 0x8406;
            return -1;
        }
        if (size < 1) {
            uio_error = 0x8406;
            return -1;
        }
        if (mode == 1) {
            r = &uio_tab[i];
            r->pos = 0;
            r->error = 0;
            r->type = 1;
            r->fd = 1;
            r->buf = buf;
            r->size = size;
            FUN_0002766c(i, a, b, 0x2000000);
            if (r->error != 0) {
                closefile(i, (int)nm, "", 0);
                return -1;
            }
            r->version = 0x2000000;
            if (uio_verbose != 0) {
                StarRec_PAL_printf("uio_open_buffer/w %s (Ver=0x%08lx, fd=%ld)\n", nm, 0x2000000, i);
                return i;
            }
            goto ret;
        }
    }
    uio_error = 0x8401;
    return -1;
ret:
    return i;
}
int uio_open(const char *name, int a, int b, int mode, int kind)
{
    int i;
    struct uio_rec *r;
    const char *m;
    int fp;

    if (name == 0)
        return -1;
    if (uio_inited == 0) {
        uio_tab[0].fd = uio_inited;
        for (i = 1; i < 64; i++)
            uio_tab[i].fd = 0;
        uio_inited = 1;
    }
    if (kind == 4) {
        UIO_FREE(i);
        if (i > 63)
            goto full;
        fp = StarRec_PAL_fopen(name, "rb");
        if (fp == 0) {
            FUN_000275b8(i, 0x8406);
            return -1;
        }
        r = &uio_tab[i];
        r->type = 1;
        r->limit = 0;
        r->remain = 0;
        r->version = 0;
        r->fd = fp;
        r->buf = 0;
        r->size = 0;
        r->pos = 0;
        if (FUN_0002791c(i, (int)name, a, b) == 0) {
            closefile(i, (int)name, "", 0);
            return -1;
        }
        if (uio_verbose != 0)
            StarRec_PAL_printf("uio_open/r %s (V=0x%08lx, fd=%ld)\n", name, r->version, i);
    } else if (kind == 8) {
        switch (mode) {
        case 2:
            m = "ab";
            break;
        case 1:
            m = "wb";
            break;
        default:
            goto bad;
        }
        UIO_FREE(i);
        if (i > 63) {
        full:
            uio_error = 0x840e;
            return -1;
        }
        fp = StarRec_PAL_fopen(name, m);
        if (fp == 0) {
            FUN_000275b8(i, 0x8406);
            return -1;
        }
        r = &uio_tab[i];
        r->fd = fp;
        FUN_0002766c(i, (const char *)a, b, 0x2000000);
        r->version = 0x2000000;
        if (uio_verbose != 0)
            StarRec_PAL_printf("uio_open/w %s (Ver=0x%08lx, fd=%ld)\n", name, 0x2000000, i);
    } else {
    bad:
        uio_error = 0x8401;
        return -1;
    }
    uio_tab[i].type = 1;
    return i;
}
int read_ni2(int idx, short *buf, int n)
{
    unsigned got = FUN_00027778(idx, (char *)buf, n * 2);
    struct uio_rec *base;
    int i;

    if (got + 1 > 1) {
        base = uio_tab;
        if (base[idx].swap != 0) {
            for (i = 0; i < n; i++) {
                *buf = ((unsigned short)*buf >> 8) | (*buf << 8);
                buf++;
            }
        }
        return got >> 1;
    }
    return got;
}

int read_i2(int h, short *p)
{
    return read_ni2(h, p, 1);
}

int read_ni2p(int idx, int swap, short *buf, int n)
{
    unsigned got = FUN_00027778(idx, (char *)buf, n * 2);
    int i;

    if (got + 1 > 1) {
        if (swap != 0) {
            for (i = 0; i < n; i++) {
                *buf = ((unsigned short)*buf >> 8) | (*buf << 8);
                buf++;
            }
        }
        return got >> 1;
    }
    return got;
}

int write_ni2(int idx, const void *p, int n)
{
    struct uio_rec *base;
    struct uio_rec *r;
    int rc = -1;
    int w;

    if (n > 0) {
        base = uio_tab;
        r = &base[idx];
        if (r->type == 0) {
            r->error = 0x8481;
            uio_error = 0x8481;
            return -1;
        }
        if (p != 0) {
            if (r->size == 0)
                w = StarRec_PAL_fwrite(p, 2, n, (void *)r->fd);
            else
                w = FUN_000275f8(p, 2, n, idx);
            if (w == n)
                rc = w;
            else {
                FUN_000275b8(idx, 0x8407);
                rc = -1;
            }
        } else {
            r->error = 0x8407;
            uio_error = 0x8407;
        }
    } else
        rc = 0;
    return rc;
}

int write_i2(int h, short *p)
{
    return write_ni2(h, p, 1);
}

int write_ni1(int idx, const void *p, int n)
{
    struct uio_rec *base;
    struct uio_rec *r;
    int rc = -1;
    int w;

    if (n > 0) {
        base = uio_tab;
        r = &base[idx];
        if (r->type == 0) {
            r->error = 0x8481;
            uio_error = 0x8481;
            return -1;
        }
        if (p != 0) {
            if (r->size == 0)
                w = StarRec_PAL_fwrite(p, 1, n, (void *)r->fd);
            else
                w = FUN_000275f8(p, 1, n, idx);
            if (w == n)
                rc = w;
            else {
                rc = -1;
                FUN_000275b8(idx, 0x8407);
            }
        } else
            FUN_000275b8(idx, 0x8407);
    } else
        rc = 0;
    return rc;
}

int read_ni4(int idx, int *buf, int n)
{
    int tmp;
    unsigned got = FUN_00027778(idx, (char *)buf, n * 4);
    struct uio_rec *base;
    char *q;
    int i;
    unsigned j;

    if (got + 1 > 1) {
        base = uio_tab;
        if (base[idx].swap != 0) {
            q = (char *)buf;
            for (i = 0; i < n; i++) {
                char *t;
                tmp = *(int *)q;
                t = (char *)&tmp + 3;
                for (j = 0; j < 4; j++)
                    *q++ = *t--;
            }
        }
        return got >> 2;
    }
    return got;
}

int read_i4(int h, int *p)
{
    return read_ni4(h, p, 1);
}


static int FUN_00028488(int h, char *buf, int max)
{
    int n;
    int rc = read_i4(h, &n);

    if ((unsigned)(rc + 1) > 1) {
        int cnt = max;
        if (max > n)
            cnt = n;
        rc = read_ni1(h, buf, cnt);
        rc = FUN_00027a80(h, rc, n, 1);
    }
    return rc;
}

int read_i2_array(int h, short *buf, int max)
{
    int n;
    int rc = read_i4(h, &n);

    if ((unsigned)(rc + 1) > 1) {
        int cnt = max;
        if (max > n)
            cnt = n;
        rc = read_ni2(h, buf, cnt);
        rc = FUN_00027a80(h, rc, n, 2);
    }
    return rc;
}

int skip_ni4(int h, int n)
{
    int tmp;
    int i;

    for (i = 0; i < n; i++) {
        if (read_i4(h, &tmp) != 1)
            return -1;
    }
    return n;
}

int read_ni4p(int idx, int swap, int *buf, int n)
{
    int tmp;
    unsigned got = FUN_00027778(idx, (char *)buf, n * 4);
    char *q;
    int i;
    unsigned j;

    if (got + 1 > 1) {
        if (swap != 0) {
            q = (char *)buf;
            for (i = 0; i < n; i++) {
                char *t;
                tmp = *(int *)q;
                t = (char *)&tmp + 3;
                for (j = 0; j < 4; j++)
                    *q++ = *t--;
            }
        }
        return got >> 2;
    }
    return got;
}

int read_i4_array(int h, int *buf, int max)
{
    int n;
    int rc = read_i4(h, &n);

    if ((unsigned)(rc + 1) > 1) {
        int cnt = max;
        if (max > n)
            cnt = n;
        rc = read_ni4(h, buf, cnt);
        rc = FUN_00027a80(h, rc, n, 4);
    }
    return rc;
}

int write_ni4(int idx, const void *p, int n)
{
    struct uio_rec *base;
    struct uio_rec *r;
    int rc = -1;
    int w;

    if (n > 0) {
        base = uio_tab;
        r = &base[idx];
        if (r->type == 0) {
            r->error = 0x8481;
            uio_error = 0x8481;
            return -1;
        }
        if (p != 0) {
            if (r->size == 0)
                w = StarRec_PAL_fwrite(p, 4, n, (void *)r->fd);
            else
                w = FUN_000275f8(p, 4, n, idx);
            if (w == n)
                rc = w;
            else {
                FUN_000275b8(idx, 0x8407);
                rc = -1;
            }
        } else
            FUN_000275b8(idx, 0x8407);
    } else
        rc = 0;
    return rc;
}

int write_i4(int h, int *p)
{
    return write_ni4(h, p, 1);
}


static int FUN_00028774(int h, char *p, int n)
{
    int cnt = n;

    if (write_i4(h, &cnt) == -1)
        return -1;
    return write_ni1(h, p, cnt);
}

int write_i2_array(int h, short *p, int n)
{
    int cnt = n;

    if (write_i4(h, &cnt) == -1)
        return -1;
    return write_ni2(h, p, cnt);
}

static inline int uio_skip_header(int h)
{
    int v;

    while (1) {
        if (read_i4(h, &v) != 1)
            return -1;
        if (v == 0)
            return 0;
        skip_ni4(h, v & 0xffffff);
    }
}

int openfile(const char *name, int a, int b, int mode, int kind, const char *what, int trace)
{
    int i;
    const char *m;
    int fp;
    int version;

    if (name == 0)
        return -1;
    if (uio_inited == 0) {
        uio_tab[0].fd = uio_inited;
        for (i = 1; i < 64; i++)
            uio_tab[i].fd = 0;
        uio_inited = 1;
    }
    switch (kind) {
    case 4: {
        struct uio_rec *r;

        UIO_FREE(i);
        if (i > 63)
            goto full;
        fp = StarRec_PAL_fopen(name, "rb");
        if (fp == 0) {
            FUN_000275b8(i, 0x8406);
            return -1;
        }
        r = &uio_tab[i];
        r->type = 1;
        r->limit = 0;
        r->remain = 0;
        r->version = 0;
        r->fd = fp;
        r->buf = 0;
        r->size = 0;
        r->pos = 0;
        if (FUN_0002791c(i, (int)name, a, b) == 0) {
            closefile(i, (int)name, what, 0);
            return -1;
        }
        r->type = 1;
        if (FUN_00027504(r->version) > 1) {
            if (uio_skip_header(i) != 0) {
                closefile(i, (int)name, what, 0);
                uio_error = 0x8483;
                return -1;
            }
        }
        break;
    }
    case 8: {
        struct uio_rec *r;

        switch (mode) {
        case 2:
            m = "ab";
            break;
        case 1:
            m = "wb";
            break;
        default:
            goto bad;
        }
        UIO_FREE(i);
        if (i > 63) {
        full:
            uio_error = 0x840e;
            return -1;
        }
        fp = StarRec_PAL_fopen(name, m);
        if (fp == 0) {
            FUN_000275b8(i, 0x8406);
            return -1;
        }
        version = 0;
        r = &uio_tab[i];
        r->fd = fp;
        FUN_0002766c(i, (const char *)a, b, version);
        r->version = version;
        r->type = 1;
        if (FUN_00027504(r->version) > 1) {
            int v = 0;
            if (write_i4(i, &v) != 1)
                return -1;
        }
        break;
    }
    default:
    bad:
        uio_error = 0x8401;
        return -1;
    }
    if (trace != 0)
        FUN_00027568((int)name, "opened", what);
    return i;
}
int write_i4_array(int h, int *p, int n)
{
    int cnt = n;

    if (write_i4(h, &cnt) == -1)
        return -1;
    return write_ni4(h, p, cnt);
}

int read_nr4(int h, int *p, int n)
{
    return read_ni4(h, p, n);
}

int read_r4(int h, int *p)
{
    return read_nr4(h, p, 1);
}

int read_nr4p(int h, int swap, int *p, int n)
{
    return read_ni4p(h, swap, p, n);
}

int read_r4_array(int h, int *buf, int max)
{
    int n;
    int rc = read_i4(h, &n);

    if ((unsigned)(rc + 1) > 1) {
        int cnt = max;
        if (max > n)
            cnt = n;
        rc = read_nr4(h, buf, cnt);
        rc = FUN_00027a80(h, rc, n, 4);
    }
    return rc;
}

int write_nr4(int idx, const void *p, int n)
{
    struct uio_rec *base;
    struct uio_rec *r;
    int rc = -1;
    int w;

    if (n > 0) {
        base = uio_tab;
        r = &base[idx];
        if (r->type == 0) {
            r->error = 0x8481;
            uio_error = 0x8481;
            return -1;
        }
        if (p != 0) {
            if (r->size == 0)
                w = StarRec_PAL_fwrite(p, 4, n, (void *)r->fd);
            else
                w = FUN_000275f8(p, 4, n, idx);
            if (w == n)
                rc = w;
            else {
                rc = -1;
                FUN_000275b8(idx, 0x8407);
            }
        } else
            FUN_000275b8(idx, 0x8407);
    } else
        rc = 0;
    return rc;
}

int write_r4(int h, int *p)
{
    return write_nr4(h, p, 1);
}

int write_r4_array(int h, int *p, int n)
{
    int cnt = n;

    if (write_i4(h, &cnt) == -1)
        return -1;
    return write_nr4(h, p, cnt);
}

int writestring(int h, const char *str, int len)
{
    int cnt = len;
    int rc, w;
    struct uio_rec *base;
    struct uio_rec *r;

    rc = write_i4(h, &cnt);
    if (rc == 1) {
        rc = 0;
        if (cnt > 0) {
            if (str != 0) {
                base = uio_tab;
                r = &base[h];
                if (r->size == 0)
                    w = StarRec_PAL_fwrite(str, 1, cnt, (void *)r->fd);
                else
                    w = FUN_000275f8(str, 1, cnt, h);
                rc = w;
                if (w != cnt) {
                    rc = -1;
                    FUN_000275b8(h, 0x8407);
                }
            } else {
                rc = -1;
                FUN_000275b8(h, 0x8407);
            }
        }
    }
    return rc;
}

int writecstring(int h, const char *s)
{
    if (s != 0)
        return writestring(h, s, StarRec_PAL_strlen(s));
    FUN_000275b8(h, 0x8407);
    return -1;
}

int readstring(int h, char *buf, int max)
{
    int len;
    int n = read_i4(h, &len);

    if (n != 0 && n != -1) {
        int m = len;

        if (m > max)
            m = max;
        n = FUN_00027a80(h, FUN_00027778(h, buf, m), len, 1);
    }
    return n;
}

int readcstring(int h, char *buf, int max)
{
    int n = readstring(h, buf, max - 1);

    if (n != 0 && n != -1) {
        buf[n] = 0;
        return n + 1;
    }
    return n;
}

static int FUN_00028e74(int h, int swap, char *buf, int max)
{
    int len;
    int n = read_ni4p(h, swap, &len, 1);

    if (n != 0 && n != -1) {
        int m = len;

        if (m > max)
            m = max;
        n = FUN_00027a80(h, FUN_00027778(h, buf, m), len, 1);
    }
    return n;
}

int readcstringp(int h, int swap, char *buf, int max)
{
    int n = FUN_00028e74(h, swap, buf, max - 1);

    if (n != 0 && n != -1) {
        buf[n] = 0;
        return n + 1;
    }
    return n;
}

extern int uio_trim(char *dst, const char *src, int n) __asm__("FUN_0002773c");
extern int uio_openfile(int name, int a, int b, int c, int d, int e, int f) __asm__("openfile");

int FUN_00028f20(const char *a, int *n1, int c, int *d, int *s0, int *s1, const char *s2, int *s3, int *s4)
{
    char name[64];
    char path[128];
    int n = *n1;

    return uio_openfile(uio_trim(name, a, n > 63 ? 63 : n), c, *d, *s0, *s1, uio_trim(path, s2, *s3 > 127 ? 127 : *s3), *s4);
}

void FUN_00028fb8(unsigned *a, const char *b, int *c, const char *d, int *s0, int *s1)
{
    char name[64];
    char path[128];
    int n = *c;
    int r, m;

    if (n > 63)
        n = 63;
    r = uio_trim(name, b, n);
    m = *s0;
    if (m > 127)
        m = 127;
    closefile(*a, r, (const char *)uio_trim(path, d, m), *s1);

}
