/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include <stdarg.h>

typedef struct {
    char *buf;
    int len;
    int size;
    int pos;
} dynstring_t;

void *internStarRec_PAL_calloc(int n, int size);
void *internStarRec_PAL_realloc(void *p, int size);
void internStarRec_PAL_free(void *p);
void *StarRec_PAL_memset(void *p, int c, int n);
int StarRec_utf8vsnprintf(char *buf, int size, const char *fmt, va_list ap);
int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strncpy(char *d, const char *s, int n);
void *StarRec_PAL_memcpy(void *d, const void *s, int n);

int dynstring_grow(dynstring_t *ds, int add)
{
    int ret = 0;
    char *p;

    if (ds == 0 || add == 0) {
        ret = 1;
    } else {
        p = internStarRec_PAL_realloc(ds->buf, ds->size + add + 1);
        if (p == 0) {
            ret = 2;
        } else {
            ds->buf = p;
            ds->size += add;
        }
    }
    return ret;
}

int dynstring_init(dynstring_t **pds)
{
    int ret = 0;
    dynstring_t *ds;
    int size;

    if (pds == 0 || *pds != 0) {
        ret = 1;
    } else {
        ds = internStarRec_PAL_calloc(1, sizeof *ds);
        if (ds == 0) {
            ret = 2;
        } else {
            size = 128;
            ds->len = 0;
            ds->pos = 0;
            ds->buf = internStarRec_PAL_calloc(size, 1);
            if (ds->buf == 0) {
                ds->size = 0;
                internStarRec_PAL_free(ds);
                ret = 2;
            } else {
                ds->size = size;
                *pds = ds;
            }
        }
    }
    return ret;
}

int dynstring_allocAppendBuffer(dynstring_t *ds, int need)
{
    int ret = 0;
    int avail;

    if (ds == 0) {
        ret = 1;
    } else {
        avail = ds->size - ds->len;
        if (avail < need)
            ret = dynstring_grow(ds, (((unsigned)(need - avail) >> 7) + 1) << 7);
    }
    return ret;
}

int dynstring_reset(dynstring_t *ds)
{
    int ret = 0;

    if (ds == 0) {
        ret = 1;
    } else {
        StarRec_PAL_memset(ds->buf, 0, ds->size);
        ds->len = 0;
        ds->pos = 0;
    }
    return ret;
}

int dynstring_deInit(dynstring_t **pds)
{
    int ret = 0;
    dynstring_t *ds;

    if (pds == 0 || (ds = *pds) == 0) {
        ret = 1;
    } else {
        ds->len = 0;
        ds->pos = 0;
        if (ds->size != 0 && ds->buf != 0) {
            internStarRec_PAL_free(ds->buf);
            (*pds)->buf = 0;
            (*pds)->size = 0;
        }
        internStarRec_PAL_free(*pds);
        *pds = 0;
    }
    return ret;
}

int dynstring_sprintf(dynstring_t *ds, const char *fmt, ...)
{
    int ret = 0;
    int loop = 1;
    va_list ap;
    int r;

    if (ds == 0 || fmt == 0) {
        ret = 1;
    } else {
        ds->len = 0;
        do {
            va_start(ap, fmt);
            r = StarRec_utf8vsnprintf(ds->buf + ds->len, ds->size - ds->len, fmt, ap);
            va_end(ap);
            if (r == 0) {
                ret = 0;
                loop = 0;
            } else if (r == 1) {
                if (dynstring_grow(ds, 128) != 0) {
                    ret = 2;
                    loop = 0;
                }
            } else {
                ret = 3;
                loop = 0;
            }
        } while (loop == 1);
        if (ret == 0)
            ds->len = StarRec_PAL_strlen(ds->buf);
    }
    return ret;
}

int dynstring_append(dynstring_t *ds, const char *fmt, ...)
{
    int ret = 0;
    int loop = 1;
    va_list ap;
    int r;

    if (ds == 0 || fmt == 0) {
        ret = 1;
    } else {
        do {
            va_start(ap, fmt);
            r = StarRec_utf8vsnprintf(ds->buf + ds->len, ds->size - ds->len, fmt, ap);
            va_end(ap);
            if (r == 0) {
                ret = 0;
                loop = 0;
            } else if (r == 1) {
                if (dynstring_grow(ds, 128) != 0) {
                    ret = 2;
                    loop = 0;
                }
            } else {
                ret = 3;
                loop = 0;
            }
        } while (loop == 1);
        if (ret == 0)
            ds->len = StarRec_PAL_strlen(ds->buf);
    }
    return ret;
}

int dynstring_nappend(dynstring_t *ds, const char *s, int n)
{
    int ret = 0;

    if (ds == 0) {
        ret = 1;
    } else if (s == 0) {
        ret = 1;
    } else if (*s == 0) {
        ret = 1;
    } else if (n == 0) {
        ret = 1;
    } else if (dynstring_allocAppendBuffer(ds, n + 1) != 0) {
        ret = 2;
    } else {
        StarRec_PAL_strncpy(ds->buf + ds->len, s, n);
        ds->buf[ds->len + n] = 0;
        ds->len += n;
    }
    return ret;
}

int dynstring_copyBuffer(dynstring_t *ds, char *dst)
{
    int ret = 0;

    if (ds == 0 || dst == 0) {
        ret = 1;
    } else {
        StarRec_PAL_memcpy(dst, ds->buf, ds->len);
        dst[ds->len] = 0;
    }
    return ret;
}

int dynstring_stringSize(dynstring_t *ds)
{
    int ret = -1;

    if (ds != 0)
        ret = ds->len;
    return ret;
}

int dynstring_freeSize(dynstring_t *ds)
{
    int ret = -1;

    if (ds != 0)
        ret = ds->size - ds->len;
    return ret;
}
