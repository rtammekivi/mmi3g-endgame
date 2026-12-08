#include "scp.h"
#include "gcf.h"

typedef struct GCFMem GCFMem;

int GCFMem_Init(GCFMem **pm, unsigned int block, unsigned int max);
int GCFMem_DeInit(GCFMem **pm);
int GCFMem_Clear(GCFMem *m);
int GCFMem_PutMemBlock(GCFMem *m, const unsigned char *data, unsigned int len);
int GCFMem_GetMemBlock(GCFMem *m, unsigned char *buf, unsigned int *len);
int GCFMem_Seek(GCFMem *m, unsigned int *pos, int dir);
int GCFMem_Peek(GCFMem *m, int offset, unsigned char *out);
int GCFMem_GetDataLen(GCFMem *m, int index, int *len);
int GCFMem_GetSize(GCFMem *m, unsigned int *cap, unsigned int *avail);

#define DECOLLATOR_MAGIC 0x8cde7421

typedef struct GCFDecollator {
    void (*cb)(struct GCFDecollator *d, void *arg);
    void *arg;
    GCFMem *mem;
    long state;
    int depth;
    char prev;
    unsigned int pos;
    unsigned int magic;
} GCFDecollator;

static int sGCFDecollator_Scan(GCFDecollator *d)
{
    return 0;
}

int GCFDecollator_Init(GCFDecollator **pd, void (*cb)(GCFDecollator *, void *), void *arg, unsigned int *block,
                       unsigned int *count)
{
    int ret = 0;
    GCFDecollator *d;

    if (pd == NULL || *pd != NULL || block == NULL || count == NULL) {
        ret = 3;
    } else {
        d = internStarRec_PAL_calloc(1, 32);
        *pd = d;
        if (d == NULL) {
            ret = 2;
        } else {
            d->cb = cb;
            d->depth = 0;
            d->magic = DECOLLATOR_MAGIC;
            d->pos = 0;
            d->state = 0;
            d->prev = 0;
            (*pd)->arg = arg;
            if (*block == 0)
                *block = 1024;
            if (*count == 0)
                *count = 25;
            if (GCFMem_Init(&(*pd)->mem, *block, *count * *block) == 2) {
                if (*pd != NULL) {
                    internStarRec_PAL_free(*pd);
                    *pd = NULL;
                }
                ret = 2;
            }
        }
    }
    return ret;
}

int GCFDecollator_DeInit(GCFDecollator **pd)
{
    int ret = 0;

    if (pd == NULL || *pd == NULL || (*pd)->magic != DECOLLATOR_MAGIC) {
        ret = 3;
    } else {
        GCFMem_DeInit(&(*pd)->mem);
        if (*pd != NULL) {
            internStarRec_PAL_free(*pd);
            *pd = NULL;
        }
    }
    return ret;
}

int GCFDecollator_NewData(GCFDecollator *d, const unsigned char *data, unsigned int len)
{
    int ret = 3;

    if (d == NULL || data == NULL) {
    } else if (d->magic != DECOLLATOR_MAGIC) {
        ret = 3;
    } else if (GCFMem_PutMemBlock(d->mem, data, len) != 0) {
        ret = 2;
    } else {
        ret = sGCFDecollator_Scan(d);
        if (ret == 0 && d->cb != NULL)
            d->cb(d, d->arg);
    }
    return ret;
}

int GCFDecollator_Clear(GCFDecollator *d)
{
    int ret = 0;

    if (d == NULL || d->magic != DECOLLATOR_MAGIC) {
        ret = 3;
    } else {
        GCFMem_Clear(d->mem);
        GCFMem_Seek(d->mem, &d->pos, 2);
    }
    return ret;
}

int GCFDecollator_GetGCFMsg(GCFDecollator *d, char **msg)
{
    unsigned int len = 0;
    unsigned int avail = 0;
    unsigned char c = 0;
    int ret = 0;

    if (d == NULL || msg == NULL || d->magic != DECOLLATOR_MAGIC) {
        ret = 3;
    } else {
        __asm__ ("" : "+r" (ret));
        GCFMem_GetSize(d->mem, &len, &avail);
        if (len == avail || GCFMem_Peek(d->mem, d->pos, &c) == 1) {
            ret = 1;
        } else {
            if (c != ';') {
                if (sGCFDecollator_Scan(d) == 1)
                    ret = 1;
            }
            if (ret != 1) {
                GCFMem_GetDataLen(d->mem, d->pos, (int *)&len);
                *msg = internStarRec_PAL_calloc(len + 1, 1);
                if (*msg == NULL) {
                    ret = 2;
                } else {
                    GCFMem_GetMemBlock(d->mem, (unsigned char *)*msg, &len);
                    (*msg)[len] = 0;
                    GCFMem_Seek(d->mem, &d->pos, 2);
                }
            }
        }
    }
    return ret;
}

int GCFDecollator_ReadGCFMsg(GCFDecollator *d, char *buf, unsigned int *size)
{
    int ret;
    unsigned int len = 0;
    unsigned int avail = 0;
    unsigned char c = 0;

    ret = 0;

    if (d == NULL || size == NULL || d->magic != DECOLLATOR_MAGIC) {
        ret = 3;
    } else if (GCFMem_GetSize(d->mem, &len, &avail) == 0) {
        __asm__ ("" : "+r" (ret));
        if (len == avail || GCFMem_Peek(d->mem, d->pos, &c) == 1) {
            ret = 1;
        } else {
            if (c != ';') {
                if (sGCFDecollator_Scan(d) == 1)
                    ret = 1;
            }
            if (ret != 1) {
                GCFMem_GetDataLen(d->mem, d->pos, (int *)&len);
                if (*size == 0) {
                    ret = 0;
                    *size = len + 1;
                } else if (buf != NULL) {
                    if (*size < len + 1) {
                        ret = 2;
                    } else {
                        *size = len + 1;
                        GCFMem_GetMemBlock(d->mem, (unsigned char *)buf, &len);
                        buf[len] = 0;
                        GCFMem_Seek(d->mem, &d->pos, 2);
                    }
                }
            }
        }
    }
    return ret;
}

int GCFDecollator_FreeGCFMsg(GCFDecollator *d, char **msg)
{
    int ret = 0;

    if (d == NULL || msg == NULL || *msg == NULL || d->magic != DECOLLATOR_MAGIC) {
        ret = 3;
    } else {
        internStarRec_PAL_free(*msg);
        *msg = NULL;
    }
    return ret;
}
