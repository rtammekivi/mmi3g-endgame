#include <stdarg.h>
#include "scp.h"

#define DYNSTRING_BLOCK 128

void *internStarRec_PAL_realloc(void *ptr, unsigned int size);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);
int StarRec_utf8vsnprintf(char *buf, int size, const char *format, va_list args);

typedef struct DynString {
    char *buf;
    int len;
    int size;
    int reserved;
} DynString;

int dynstring_allocAppendBuffer(DynString *ds, int size);
int dynstring_nappend(DynString *ds, const char *text, int len);

static int sDynString_Grow(DynString *ds, int add)
{
    int ret = 0;
    char *buf;

    if (ds == NULL || add == 0) {
        ret = 1;
    } else {
        buf = internStarRec_PAL_realloc(ds->buf, ds->size + add + 1);
        if (buf == NULL) {
            ret = 2;
        } else {
            ds->buf = buf;
            ds->size += add;
        }
    }
    return ret;
}

int dynstring_init(DynString **pds)
{
    int ret = 0;
    DynString *ds;

    if (pds == NULL) {
        ret = 1;
    } else if (*pds != NULL) {
        ret = 1;
    } else {
        ds = internStarRec_PAL_calloc(1, sizeof(DynString));
        if (ds == NULL) {
            ret = 2;
        } else {
            ds->len = 0;
            ds->reserved = 0;
            ds->buf = internStarRec_PAL_calloc(DYNSTRING_BLOCK, 1);
            if (ds->buf == NULL) {
                ds->size = 0;
                internStarRec_PAL_free(ds);
                ret = 2;
            } else {
                ds->size = DYNSTRING_BLOCK;
                *pds = ds;
            }
        }
    }
    return ret;
}

int dynstring_allocAppendBuffer(DynString *ds, int size)
{
    int ret = 0;
    int avail;

    if (ds == NULL) {
        ret = 1;
    } else {
        avail = ds->size - ds->len;
        if (avail < size)
            ret = sDynString_Grow(ds, (((unsigned int)(size - avail) >> 7) + 1) << 7);
    }
    return ret;
}

int dynstring_reset(DynString *ds)
{
    int ret = 0;

    if (ds == NULL) {
        ret = 1;
    } else {
        StarRec_PAL_memset(ds->buf, 0, ds->size);
        ds->len = 0;
        ds->reserved = 0;
    }
    return ret;
}

int dynstring_deInit(DynString **pds)
{
    int ret = 0;

    if (pds == NULL) {
        ret = 1;
    } else if (*pds == NULL) {
        ret = 1;
    } else {
        (*pds)->len = 0;
        (*pds)->reserved = 0;
        if ((*pds)->size != 0 && (*pds)->buf != NULL) {
            internStarRec_PAL_free((*pds)->buf);
            (*pds)->buf = NULL;
            (*pds)->size = 0;
        }
        internStarRec_PAL_free(*pds);
        *pds = NULL;
    }
    return ret;
}

int dynstring_sprintf(DynString *ds, const char *format, ...)
{
    int ret = 0;
    int loop = 1;
    int err;
    va_list args;

    if (ds == NULL || format == NULL) {
        ret = 1;
    } else {
        ds->len = 0;
        do {
            va_start(args, format);
            err = StarRec_utf8vsnprintf(ds->buf + ds->len, ds->size - ds->len, format, args);
            if (err == 0) {
                ret = 0;
                loop = 0;
            } else if (err == 1) {
                if (sDynString_Grow(ds, DYNSTRING_BLOCK) != 0) {
                    ret = 2;
                    loop = 0;
                }
            } else {
                ret = 3;
                loop = 0;
            }
            va_end(args);
        } while (loop == 1);
        if (ret == 0)
            ds->len = StarRec_PAL_strlen(ds->buf);
    }
    return ret;
}

int dynstring_append(DynString *ds, const char *format, ...)
{
    int ret = 0;
    int loop = 1;
    int err;
    va_list args;

    if (ds == NULL || format == NULL) {
        ret = 1;
    } else {
        do {
            va_start(args, format);
            err = StarRec_utf8vsnprintf(ds->buf + ds->len, ds->size - ds->len, format, args);
            if (err == 0) {
                ret = 0;
                loop = 0;
            } else if (err == 1) {
                if (sDynString_Grow(ds, DYNSTRING_BLOCK) != 0) {
                    ret = 2;
                    loop = 0;
                }
            } else {
                ret = 3;
                loop = 0;
            }
            va_end(args);
        } while (loop == 1);
        if (ret == 0)
            ds->len = StarRec_PAL_strlen(ds->buf);
    }
    return ret;
}

int dynstring_nappend(DynString *ds, const char *text, int len)
{
    int ret = 0;

    if (ds == NULL) {
        ret = 1;
    } else if (text == NULL) {
        ret = 1;
    } else if (*text == '\0') {
        ret = 1;
    } else if (len == 0) {
        ret = 1;
    } else if (dynstring_allocAppendBuffer(ds, len + 1) != 0) {
        ret = 2;
    } else {
        StarRec_PAL_strncpy(ds->buf + ds->len, text, len);
        ds->buf[ds->len + len] = 0;
        ds->len += len;
    }
    return ret;
}

int dynstring_appendString(DynString *ds, const char *text)
{
    int ret = 1;

    if (ds != NULL) {
        if (text != NULL) {
            if (*text != '\0')
                ret = dynstring_nappend(ds, text, StarRec_PAL_strlen(text));
        }
    }
    return ret;
}

int dynstring_copyBuffer(DynString *ds, char *dst)
{
    int ret = 0;

    if (ds == NULL || dst == NULL) {
        ret = 1;
    } else {
        StarRec_PAL_memcpy(dst, ds->buf, ds->len);
        dst[ds->len] = 0;
    }
    return ret;
}

int dynstring_stringSize(DynString *ds)
{
    int ret = -1;

    if (ds != NULL)
        ret = ds->len;
    return ret;
}

int dynstring_freeSize(DynString *ds)
{
    int ret = -1;

    if (ds != NULL)
        ret = ds->size - ds->len;
    return ret;
}
