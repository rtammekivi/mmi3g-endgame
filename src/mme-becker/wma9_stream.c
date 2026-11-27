#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

struct wms_buf {
    int f0;
    int offset;
    int64_t time;
    int size;
    int f14;
};

struct wms_list {
    char pad[8];
    int count;
    char pad2[0x10 - 0xc];
    struct wms_buf *buf;
};

struct wms_priv {
    char pad[8];
    pthread_mutex_t m8;
    void *readlist;
    struct wms_list *list;
    int hdr;
    int f1c;
    int f20;
    char pad1[0x28 - 0x24];
    int64_t f28;
    int64_t f30;
    char pad2[0x50 - 0x38];
    int f50;
    int f54;
    char pad3[0x5c - 0x58];
    unsigned rate;
    int offset;
    char pad4[0x68 - 0x64];
    int f68;
    int align;
    unsigned f70;
    char pad5[0x190 - 0x74];
    int f190;
    int pad194;
    int64_t f198;
    int64_t t1a0;
    int f1a8;
    int pad1ac;
    int64_t f1b0;
    int f1b8;
};

struct wms_pad {
    char pad[0x418];
    int f418;
};

struct wms_obj {
    int type;
    char *name;
    struct wms_pad *pad;
    struct wms_pad *pad2;
    struct wms_priv *priv;
};

int wma9_parser_get_time(struct wms_obj *o, int64_t *off, int64_t *t);
int wma9_parser_offset_to_time(struct wms_obj *o, int64_t off, int64_t *t);
int MmfAcquireReadList(void *list, struct wms_list **out);
int MmfStreamerSetListMode(void *list, int mode);

int wma9_parser_scan_forward(struct wms_obj *o, int pct)
{
    int64_t off;
    int64_t t;
    int rc;
    int n;

    if (o->priv->f68 != 0) {
        if ((rc = wma9_parser_get_time(o, &off, &t)) != 0)
            return rc;
    } else if (o->priv->f198 < o->priv->offset)
        off = o->priv->f198 = o->priv->offset;
    else
        off = o->priv->f198;
    off -= o->priv->offset;
    o->priv->f1a8 = off;
    n = o->priv->f1b8 * o->priv->rate / 8000;
    n -= n % o->priv->align;
    if (n < o->priv->align)
        n = o->priv->align;
    pthread_mutex_lock(&o->priv->m8);
    o->priv->f190 = 0;
    o->priv->hdr = n;
    o->priv->f28 = (int64_t)n * 8000000 / o->priv->rate;
    o->priv->f1c = (unsigned)(n * pct) / 100 - n;
    if ((o->priv->f1c = o->priv->f1c / o->priv->align * o->priv->align) <= -n)
        o->priv->f1c += o->priv->align;
    o->priv->f30 = (int64_t)o->priv->f1c * 8000000 / o->priv->rate;
    if ((rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list)) != 0) {
        pthread_mutex_unlock(&o->priv->m8);
        return rc;
    }
    if (o->priv->f68 != 0) {
        o->priv->list->buf->f0 = 0;
        o->priv->list->buf->offset = o->priv->offset + off;
        o->priv->list->buf->size = o->priv->hdr;
        o->priv->list->buf->time = t;
        o->priv->list->count = 1;
        o->priv->f50 = 0x200;
        pthread_mutex_unlock(&o->priv->m8);
        if ((rc = MmfStreamerSetListMode(o->priv->readlist, 1)) != 0)
            return rc;
        o->priv->f50 = 0x200;
    } else {
        o->priv->f20 = 1;
        o->priv->f54 = 0x200;
        o->priv->list->buf->f0 = 0;
        o->priv->list->buf->offset = 0;
        o->priv->list->buf->size = o->pad->f418;
        o->priv->list->buf->time = 0;
        o->priv->list->count = 1;
        pthread_mutex_unlock(&o->priv->m8);
        if ((rc = MmfStreamerSetListMode(o->priv->readlist, 0)) != 0)
            return rc;
    }
    return 0;
}

int wma9_parser_scan_backward(struct wms_obj *o, int pct)
{
    int64_t off;
    int64_t t;
    int rc;
    int n;

    if (o->priv->f68 != 0) {
        if ((rc = wma9_parser_get_time(o, &off, &t)) != 0)
            return rc;
    } else if (o->priv->f198 < o->priv->offset)
        off = o->priv->f198 = o->priv->offset;
    else
        off = o->priv->f198;
    off -= o->priv->offset;
    if (o->priv->f70 != 0 && off > o->priv->f70) {
        off = o->priv->f70;
        if ((rc = wma9_parser_offset_to_time(o, off, &t)) != 0)
            return rc;
    }
    n = o->priv->f1b8 * o->priv->rate / 8000;
    n -= n % o->priv->align;
    if (n < o->priv->align)
        n = o->priv->align;
    pthread_mutex_lock(&o->priv->m8);
    o->priv->f190 = 0;
    o->priv->hdr = n;
    o->priv->f28 = (int64_t)n * 8000000 / o->priv->rate;
    o->priv->f1c = (unsigned)(n * pct) / 100 - n;
    if ((o->priv->f1c = o->priv->f1c / o->priv->align * o->priv->align) <= -n)
        o->priv->f1c += o->priv->align;
    o->priv->f30 = (int64_t)o->priv->f1c * 8000000 / o->priv->rate;
    if ((rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list)) != 0) {
        pthread_mutex_unlock(&o->priv->m8);
        return rc;
    }
    if (o->priv->f68 != 0) {
        o->priv->list->buf->f0 = 0;
        o->priv->list->buf->offset = o->priv->offset + off - o->priv->hdr;
        if (o->priv->list->buf->offset <= o->priv->offset) {
            o->priv->list->buf->offset = o->priv->offset;
            o->priv->list->buf->size = -1;
            o->priv->list->buf->time = 0;
        } else {
            o->priv->list->buf->size = o->priv->hdr;
            o->priv->list->buf->time = t - o->priv->f28;
        }
        o->priv->f1a8 = o->priv->list->buf->offset;
        o->priv->f1b0 = o->priv->list->buf->time;
        o->priv->list->count = 1;
        pthread_mutex_unlock(&o->priv->m8);
        if ((rc = MmfStreamerSetListMode(o->priv->readlist, 1)) != 0)
            return rc;
        o->priv->f50 = 0x400;
    } else {
        o->priv->f20 = 1;
        o->priv->f1a8 = off - o->priv->hdr;
        o->priv->f54 = 0x400;
        o->priv->list->buf->f0 = 0;
        o->priv->list->buf->offset = 0;
        o->priv->list->buf->size = o->pad->f418;
        o->priv->list->buf->time = 0;
        o->priv->list->count = 1;
        pthread_mutex_unlock(&o->priv->m8);
        if ((rc = MmfStreamerSetListMode(o->priv->readlist, 0)) != 0)
            return rc;
    }
    return 0;
}
