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
    unsigned char c = 0;
    int st = 0;
    int ret = 0;
    int go = 1;
    int word;

    if (d == NULL) {
        ret = 3;
    } else do {
        if (GCFMem_Seek(d->mem, &d->pos, 1) == 3 || GCFMem_Peek(d->mem, d->pos, &c) == 1) {
            ret = 1;
            go = 0;
            continue;
        }
        word = 0;
        if ((unsigned char)(c - 'A') <= 25 || (unsigned char)(c - 'a') <= 25 || (unsigned char)(c - '0') <= 9) {
            word = 1;
        } else if ((unsigned char)d->prev == '/') {
            if (c == '*')
                st = 5;
            else if (c == '/')
                st = 2;
            d->prev = 0;
        } else if ((unsigned char)d->prev == '*') {
            if (c == '/') {
                d->prev = 0;
                st = 6;
            }
        }
        switch (d->state) {
        case 0:
            if (word == 1)
                break;
            if (st == 5) {
                st = 0;
                d->state = 1;
                d->depth++;
            } else if (st == 2) {
                st = 0;
                d->state = 2;
            } else {
                if (c == ';') {
                    ret = 0;
                    go = 0;
                } else if (c == '\'') {
                    d->state = 3;
                    break;
                } else if (c == '/') {
                    d->prev = c;
                    break;
                }
                d->prev = 0;
            }
            break;
        case 1:
            if (word == 1)
                break;
            if (st == 6) {
                st = 0;
                if (--d->depth == 0)
                    d->state = 0;
            } else if (st == 5) {
                st = 0;
                d->depth++;
            } else if (c == '*') {
                d->prev = c;
            } else {
                d->prev = 0;
            }
            break;
        case 2:
            if (word == 1)
                break;
            if (c == '\n' || c == '\f' || c == '\r')
                d->state = 0;
            break;
        case 3:
            if (c == '\'' && d->prev != '\\') {
                d->prev = 0;
                d->state = 0;
            } else if (c == '\\' && d->prev != '\\') {
                d->prev = c;
            } else {
                d->prev = 0;
            }
            break;
        }
    } while (go == 1);
    return ret;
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
