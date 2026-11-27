#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

struct ms_buf {
    int f0;
    int offset;
    int64_t time;
    int size;
    int f14;
};

struct ms_list {
    char pad[8];
    int count;
    char pad2[0x10 - 0xc];
    struct ms_buf *buf;
};

struct ms_priv {
    char pad0[0x10];
    pthread_mutex_t m10;
    pthread_mutex_t m18;
    void *readlist;
    struct ms_list *list;
    int hdr;
    int skip;
    int64_t hdr_time;
    int64_t skip_time;
    int pending;
    int f44;
    int64_t pending_off;
    int64_t pending_time;
    int mode;
    int align;
    int rate;
    int offset;
    char pad1[0x6c - 0x68];
    int frames;
    int limit;
    char pad2[0xa8 - 0x74];
    int fa8;
    int fac;
};

struct ms_obj;

struct ms_pad {
    char pad[0x418];
    int f418;
    char pad2[0x470 - 0x41c];
    struct ms_obj *filter;
};

struct ms_obj {
    int type;
    char *name;
    struct ms_pad *pad2;
    void *pad;
    struct ms_priv *priv;
};

void AoLog(int level, const char *fmt, ...);
int mpega_parser_get_time(struct ms_obj *o, int64_t *off, int64_t *t);
int mpega_parser_time_to_offset(struct ms_obj *o, int64_t t, int64_t *off);
int mpega_parser_offset_to_time(struct ms_obj *o, int64_t off, int64_t *t);
int MmfAcquireReadList(void *list, struct ms_list **out);
int MmfStreamerSetListMode(void *list, int mode);

int mpega_parser_scan_forward(struct ms_obj *o, int pct)
{
    int64_t off;
    int64_t t;
    int rc;
    int n;
    int k = 1;

    if ((rc = mpega_parser_get_time(o, &off, &t)) != 0)
        return rc;
    off -= o->priv->offset;
    n = o->priv->fa8 * o->priv->rate / 8;
    n = n / o->priv->align * o->priv->align;
    if (n < o->priv->align)
        n = o->priv->align;
    pthread_mutex_lock(&o->priv->m10);
    if (o->priv->align != 0) {
        if (o->priv->fac != 0)
            k = 320 / o->priv->align + 11;
        o->priv->frames = n / o->priv->align + k - 1;
    }
    o->priv->skip = (unsigned)(n * pct) / 100 - n;
    if ((o->priv->skip = o->priv->skip / o->priv->align * o->priv->align) <= -n)
        o->priv->skip += o->priv->align;
    o->priv->skip -= k * o->priv->align;
    o->priv->skip_time = (int64_t)o->priv->skip * 8000 / o->priv->rate;
    n += k * o->priv->align;
    o->priv->hdr = n;
    o->priv->hdr_time = (int64_t)n * 8000 / o->priv->rate;
    if ((rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list)) != 0) {
        pthread_mutex_unlock(&o->priv->m10);
        return rc;
    }
    o->priv->list->buf->f0 = 0;
    o->priv->list->buf->offset = o->priv->offset + off;
    o->priv->list->buf->size = o->priv->hdr;
    o->priv->list->buf->time = t;
    o->priv->list->count = 1;
    pthread_mutex_unlock(&o->priv->m10);
    if ((rc = MmfStreamerSetListMode(o->priv->readlist, 1)) != 0)
        return rc;
    o->priv->mode = 0x200;
    return 0;
}

int mpega_parser_scan_backward(struct ms_obj *o, int pct)
{
    int64_t off;
    int64_t t;
    int rc;
    int n;
    int k = 1;

    if ((rc = mpega_parser_get_time(o, &off, &t)) != 0)
        return rc;
    off -= o->priv->offset;
    if (o->priv->limit > 0 && off > o->priv->limit) {
        off = o->priv->limit;
        if ((rc = mpega_parser_offset_to_time(o, off, &t)) != 0)
            return rc;
    }
    n = o->priv->fa8 * o->priv->rate / 8;
    n = n / o->priv->align * o->priv->align;
    if (n < o->priv->align)
        n = o->priv->align;
    pthread_mutex_lock(&o->priv->m10);
    if (o->priv->align != 0) {
        if (o->priv->fac != 0)
            k = 320 / o->priv->align + 11;
        o->priv->frames = n / o->priv->align + k - 1;
    }
    o->priv->skip = (unsigned)(n * pct) / 100 - n;
    if ((o->priv->skip = o->priv->skip / o->priv->align * o->priv->align) <= -n)
        o->priv->skip += o->priv->align;
    o->priv->skip += k * o->priv->align;
    o->priv->skip_time = (int64_t)o->priv->skip * 8000 / o->priv->rate;
    n += k * o->priv->align;
    o->priv->hdr = n;
    o->priv->hdr_time = (int64_t)n * 8000 / o->priv->rate;
    if ((rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list)) != 0) {
        pthread_mutex_unlock(&o->priv->m10);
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
        o->priv->list->buf->time = t - o->priv->hdr_time;
    }
    o->priv->list->count = 1;
    pthread_mutex_unlock(&o->priv->m10);
    if ((rc = MmfStreamerSetListMode(o->priv->readlist, 1)) != 0)
        return rc;
    o->priv->mode = 0x400;
    return 0;
}

int mpega_parser_resync(struct ms_obj *o)
{
    int64_t off;
    int64_t t;
    int rc;

    if ((rc = mpega_parser_get_time(o, &off, &t)) != 0)
        return rc;
    off -= o->priv->offset;
    pthread_mutex_lock(&o->priv->m10);
    if ((rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list)) != 0) {
        pthread_mutex_unlock(&o->priv->m10);
        return rc;
    }
    o->priv->list->buf->f0 = 0;
    o->priv->list->buf->offset = o->priv->offset + off;
    o->priv->list->buf->size = o->pad2->f418;
    o->priv->list->buf->time = t;
    o->priv->list->count = 1;
    o->priv->pending = 0;
    pthread_mutex_unlock(&o->priv->m10);
    if ((rc = MmfStreamerSetListMode(o->priv->readlist, 0)) != 0)
        return rc;
    o->priv->mode = 0;
    return 0;
}

int mpega_pad_get_list(struct ms_pad *p, struct ms_list **out, struct ms_list *prev)
{
    struct ms_obj *o = p->filter;
    int rc;
    int off;
    int64_t t;

    pthread_mutex_lock(&o->priv->m10);
    if (prev != NULL) {
        if (prev != o->priv->list) {
            *out = o->priv->list;
            pthread_mutex_unlock(&o->priv->m10);
            AoLog(3, "MPEGA_PARSER->GetNextReadList() returning  on spurious reader call");
            return 0;
        }
        if ((rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list)) != 0) {
            pthread_mutex_unlock(&o->priv->m10);
            return rc;
        }
        if (o->priv->mode == 0x400) {
            if (o->priv->pending != 0) {
                off = o->priv->pending_off;
                t = o->priv->pending_time;
                o->priv->pending = 0;
            } else {
                off = prev->buf->offset;
                t = prev->buf->time;
            }
            o->priv->list->buf->f0 = 0;
            if ((o->priv->list->buf->offset = off - (o->priv->skip + o->priv->hdr)) <= o->priv->offset) {
                o->priv->list->buf->offset = o->priv->offset;
                o->priv->list->buf->size = -1;
                o->priv->list->buf->time = 0;
            } else {
                o->priv->list->buf->size = o->priv->hdr;
                o->priv->list->buf->time = t - (o->priv->skip_time + o->priv->hdr_time);
            }
            o->priv->list->count = 1;
        } else if (o->priv->mode == 0x200) {
            if (o->priv->pending != 0) {
                off = o->priv->pending_off;
                t = o->priv->pending_time;
                o->priv->pending = 0;
            } else {
                off = prev->buf[prev->count - 1].offset + prev->buf[prev->count - 1].size;
                t = prev->buf[prev->count - 1].time + o->priv->hdr_time;
            }
            o->priv->list->buf->f0 = 0;
            o->priv->list->buf->offset = off + o->priv->skip;
            o->priv->list->buf->time = t + o->priv->skip_time;
            o->priv->list->buf->size = o->priv->hdr;
            o->priv->list->count = 1;
        } else {
            pthread_mutex_unlock(&o->priv->m10);
            return 0xfb9;
        }
    }
    *out = o->priv->list;
    pthread_mutex_unlock(&o->priv->m10);
    return 0;
}

int mpega_parser_seek(struct ms_obj *o, int64_t off, int whence)
{
    int64_t t;
    int rc;

    if (o == NULL || off < 0 || whence != 0)
        return 22;
    off -= o->priv->offset;
    if (off < 0)
        off = 0;
    off = off / o->priv->align * o->priv->align + o->priv->offset;
    if ((rc = mpega_parser_offset_to_time(o, off, &t)) != 0)
        return rc;
    pthread_mutex_lock(&o->priv->m10);
    if (o->priv->mode != 0) {
        o->priv->pending = 1;
        o->priv->pending_off = off;
        o->priv->pending_time = t;
        pthread_mutex_unlock(&o->priv->m10);
        return 0;
    }
    if ((rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list)) != 0) {
        pthread_mutex_unlock(&o->priv->m10);
        return rc;
    }
    o->priv->list->buf->f0 = 0;
    o->priv->list->buf->offset = off;
    o->priv->list->buf->size = o->pad2->f418;
    o->priv->list->buf->time = t;
    o->priv->list->count = 1;
    pthread_mutex_unlock(&o->priv->m10);
    if ((rc = MmfStreamerSetListMode(o->priv->readlist, 0)) != 0)
        return rc;
    return 0;
}
