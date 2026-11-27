#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

struct ws_buf {
    int f0;
    int offset;
    int64_t time;
    int size;
    int f14;
};

struct ws_list {
    char pad[8];
    int count;
    char pad2[0x10 - 0xc];
    struct ws_buf *buf;
};

struct ws_priv {
    int rate;
    int offset;
    char pad[0x20 - 8];
    int bitrate;
    char pad1[0x28 - 0x24];
    int align;
    pthread_mutex_t m2c;
    int f34;
    void *readlist;
    struct ws_list *list;
    int hdr;
    int f44;
    int64_t f48;
    int64_t f50;
    int f58;
    int f5c;
    int64_t pending_off;
    int64_t pending_time;
    int f70;
    char pad4[0xa8 - 0x74];
    int fa8;
};

struct ws_obj;

struct ws_pad {
    char pad[0x418];
    int f418;
    char pad2[0x470 - 0x41c];
    struct ws_obj *filter;
};

struct ws_obj {
    int type;
    char *name;
    struct ws_pad *pad2;
    void *pad;
    struct ws_priv *priv;
};

int wav_parser_get_time(struct ws_obj *o, int64_t *off, int64_t *t);
int wav_parser_offset_to_time(struct ws_obj *o, int64_t off, int64_t *t);
int wav_parser_offset_to_time(struct ws_obj *o, int64_t off, int64_t *t);
int MmfAcquireReadList(void *list, struct ws_list **out);
int MmfStreamerSetListMode(void *list, int mode);

int wav_parser_scan_forward(struct ws_obj *o, int pct)
{
    int64_t off;
    int64_t t;
    int rc;
    int n;

    if ((rc = wav_parser_get_time(o, &off, &t)) != 0)
        return rc;
    off -= o->priv->offset;
    n = o->priv->fa8 * o->priv->bitrate / 1000;
    n = n / o->priv->align * o->priv->align;
    if (n < o->priv->align)
        n = o->priv->align;
    pthread_mutex_lock(&o->priv->m2c);
    o->priv->hdr = n;
    o->priv->f48 = (int64_t)n * 1000000 / o->priv->bitrate;
    o->priv->f44 = (unsigned)(n * pct) / 100 - n;
    if ((o->priv->f44 = o->priv->f44 / o->priv->align * o->priv->align) <= -n)
        o->priv->f44 += o->priv->align;
    o->priv->f50 = (int64_t)o->priv->f44 * 1000000 / o->priv->bitrate;
    if ((rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list)) != 0) {
        pthread_mutex_unlock(&o->priv->m2c);
        return rc;
    }
    o->priv->list->buf->f0 = 0;
    o->priv->list->buf->offset = o->priv->offset + off;
    o->priv->list->buf->size = o->priv->hdr;
    o->priv->list->buf->time = t;
    o->priv->list->count = 1;
    pthread_mutex_unlock(&o->priv->m2c);
    if ((rc = MmfStreamerSetListMode(o->priv->readlist, 1)) != 0)
        return rc;
    o->priv->f70 = 0x200;
    return 0;
}

int wav_parser_scan_backward(struct ws_obj *o, int pct)
{
    int64_t off;
    int64_t t;
    int rc;
    int n;

    if ((rc = wav_parser_get_time(o, &off, &t)) != 0)
        return rc;
    off -= o->priv->offset;
    if (o->priv->rate > 0 && off > o->priv->rate) {
        off = o->priv->rate;
        if ((rc = wav_parser_offset_to_time(o, off, &t)) != 0)
            return rc;
    }
    n = o->priv->fa8 * o->priv->bitrate / 1000;
    n = n / o->priv->align * o->priv->align;
    if (n < o->priv->align)
        n = o->priv->align;
    pthread_mutex_lock(&o->priv->m2c);
    o->priv->hdr = n;
    o->priv->f48 = (int64_t)n * 1000000 / o->priv->bitrate;
    o->priv->f44 = (unsigned)(n * pct) / 100 - n;
    if ((o->priv->f44 = o->priv->f44 / o->priv->align * o->priv->align) <= -n)
        o->priv->f44 += o->priv->align;
    o->priv->f50 = (int64_t)o->priv->f44 * 1000000 / o->priv->bitrate;
    if ((rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list)) != 0) {
        pthread_mutex_unlock(&o->priv->m2c);
        return rc;
    }
    o->priv->list->buf->f0 = 0;
    o->priv->list->buf->offset = o->priv->offset + off - o->priv->hdr;
    if (o->priv->list->buf->offset <= o->priv->offset) {
        o->priv->list->buf->offset = o->priv->offset;
        o->priv->list->buf->size = -1;
        o->priv->list->buf->time = 0;
    } else {
        o->priv->list->buf->size = o->priv->hdr;
        o->priv->list->buf->time = t - o->priv->f48;
    }
    o->priv->list->count = 1;
    pthread_mutex_unlock(&o->priv->m2c);
    if ((rc = MmfStreamerSetListMode(o->priv->readlist, 1)) != 0)
        return rc;
    o->priv->f70 = 0x400;
    return 0;
}

int wav_parser_resync(struct ws_obj *o)
{
    int64_t off;
    int64_t t;
    int rc;

    if ((rc = wav_parser_get_time(o, &off, &t)) != 0)
        return rc;
    off -= o->priv->offset;
    pthread_mutex_lock(&o->priv->m2c);
    if ((rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list)) != 0) {
        pthread_mutex_unlock(&o->priv->m2c);
        return rc;
    }
    o->priv->list->buf->f0 = 0;
    o->priv->list->buf->offset = o->priv->offset + off;
    o->priv->list->buf->size = o->pad2->f418;
    o->priv->list->buf->time = t;
    o->priv->list->count = 1;
    o->priv->f58 = 0;
    pthread_mutex_unlock(&o->priv->m2c);
    if ((rc = MmfStreamerSetListMode(o->priv->readlist, 0)) != 0)
        return rc;
    o->priv->f70 = 0;
    return 0;
}

int wav_pad_get_list(struct ws_pad *p, struct ws_list **out, struct ws_list *prev)
{
    struct ws_obj *o = p->filter;
    int rc;
    int off;
    int64_t t;

    pthread_mutex_lock(&o->priv->m2c);
    if (prev != NULL) {
        if (prev != o->priv->list) {
            *out = o->priv->list;
            pthread_mutex_unlock(&o->priv->m2c);
            return 0;
        }
        if ((rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list)) != 0) {
            pthread_mutex_unlock(&o->priv->m2c);
            return rc;
        }
        if (o->priv->f70 == 0x400) {
            if (o->priv->f58 != 0) {
                off = o->priv->pending_off;
                t = o->priv->pending_time;
                o->priv->f58 = 0;
            } else {
                off = prev->buf->offset;
                t = prev->buf->time;
            }
            o->priv->list->buf->f0 = 0;
            if ((o->priv->list->buf->offset = off - (o->priv->f44 + o->priv->hdr)) <= o->priv->offset) {
                o->priv->list->buf->offset = o->priv->offset;
                o->priv->list->buf->time = 0;
                o->priv->list->buf->size = -1;
            } else {
                o->priv->list->buf->size = o->priv->hdr;
                o->priv->list->buf->time = t - (o->priv->f50 + o->priv->f48);
            }
            o->priv->list->count = 1;
        } else if (o->priv->f70 == 0x200) {
            if (o->priv->f58 != 0) {
                off = o->priv->pending_off;
                t = o->priv->pending_time;
                o->priv->f58 = 0;
            } else {
                off = prev->buf[prev->count - 1].offset + prev->buf[prev->count - 1].size;
                t = prev->buf[prev->count - 1].time + o->priv->f48;
            }
            o->priv->list->buf->f0 = 0;
            o->priv->list->buf->offset = off + o->priv->f44;
            o->priv->list->buf->time = t + o->priv->f50;
            o->priv->list->buf->size = o->priv->hdr;
            o->priv->list->count = 1;
        } else {
            pthread_mutex_unlock(&o->priv->m2c);
            return 0xfb9;
        }
    }
    *out = o->priv->list;
    pthread_mutex_unlock(&o->priv->m2c);
    return 0;
}

int wav_parser_seek(struct ws_obj *o, int64_t off, int whence)
{
    int64_t t;
    int rc;

    if (o == NULL || off < 0 || whence != 0)
        return 22;
    off -= o->priv->offset;
    if (off < 0)
        off = 0;
    off = off / o->priv->align * o->priv->align + o->priv->offset;
    if ((rc = wav_parser_offset_to_time(o, off, &t)) != 0)
        return rc;
    pthread_mutex_lock(&o->priv->m2c);
    if (o->priv->f70 != 0) {
        o->priv->f58 = 1;
        o->priv->pending_off = off;
        o->priv->pending_time = t;
        pthread_mutex_unlock(&o->priv->m2c);
        return 0;
    }
    if ((rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list)) != 0) {
        pthread_mutex_unlock(&o->priv->m2c);
        return rc;
    }
    o->priv->list->buf->f0 = 0;
    o->priv->list->buf->offset = off;
    o->priv->list->buf->size = o->pad2->f418;
    o->priv->list->buf->time = t;
    o->priv->list->count = 1;
    pthread_mutex_unlock(&o->priv->m2c);
    if ((rc = MmfStreamerSetListMode(o->priv->readlist, 0)) != 0)
        return rc;
    return 0;
}
