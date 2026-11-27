#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <pthread.h>

struct wml_buf {
    int f0;
    int offset;
    int64_t time;
    int size;
    int f14;
};

struct wml_list {
    char pad[8];
    int count;
    char pad2[0x10 - 0xc];
    struct wml_buf *buf;
};

struct wml_iface {
    const char *name;
    int type;
    void *value;
    int *range;
    unsigned flags;
};

struct wml_format {
    const char *name;
    int a;
    int b;
};

struct wml_priv {
    char pad[8];
    pthread_mutex_t m8;
    void *readlist;
    struct wml_list *list;
    int hdr;
    int f1c;
    int f20;
    char pad1[0x28 - 0x24];
    int64_t f28;
    int64_t f30;
    int f38;
    int pad3c;
    int64_t pending_off;
    int64_t pending_time;
    int f50;
    int f54;
    char pad3[0x5c - 0x58];
    unsigned rate;
    int offset;
    char pad4[0x68 - 0x64];
    int f68;
    int align;
    char pad5[0x188 - 0x70];
    struct wml_iface *ifaces;
};

struct wml_obj;

struct wml_pad {
    char pad[0x418];
    int f418;
    char pad2[0x470 - 0x41c];
    struct wml_obj *filter;
};

struct wml_obj {
    int type;
    char *name;
    struct wml_pad *pad;
    struct wml_pad *pad2;
    struct wml_priv *priv;
};

struct wml_meta {
    char pad[0x328];
    void *a[(0x4bc - 0x328) / 4];
    void *b[(0x650 - 0x4bc) / 4];
    int keep[(0x7e4 - 0x650) / 4];
    int count;
};

extern struct wml_iface wma9_ifaces[] __asm__("d_081dc8f4");
extern struct wml_format wma9_formats[] __asm__("d_081dccec");

int wma9_parser_get_time(struct wml_obj *o, int64_t *off, int64_t *t);
int wma9_parser_offset_to_time(struct wml_obj *o, int64_t off, int64_t *t);
int MmfAcquireReadList(void *list, struct wml_list **out);
int MmfStreamerSetListMode(void *list, int mode);

int wma9_parser_resync(struct wml_obj *o)
{
    int64_t off;
    int64_t t;
    int rc;

    if ((rc = wma9_parser_get_time(o, &off, &t)) != 0)
        return rc;
    off -= o->priv->offset;
    pthread_mutex_lock(&o->priv->m8);
    if ((rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list)) != 0) {
        pthread_mutex_unlock(&o->priv->m8);
        return rc;
    }
    o->priv->list->buf->f0 = 0;
    o->priv->list->buf->offset = o->priv->offset + off;
    o->priv->list->buf->size = o->pad->f418;
    o->priv->list->buf->time = t;
    o->priv->list->count = 1;
    o->priv->f38 = 0;
    pthread_mutex_unlock(&o->priv->m8);
    if ((rc = MmfStreamerSetListMode(o->priv->readlist, 0)) != 0)
        return rc;
    o->priv->f50 = 0;
    return 0;
}

int wma9_pad_get_list(struct wml_pad *p, struct wml_list **out, struct wml_list *prev)
{
    struct wml_obj *o = p->filter;
    int rc;
    int off;
    int64_t t;

    pthread_mutex_lock(&o->priv->m8);
    if (prev != NULL) {
        if (prev != o->priv->list) {
            *out = o->priv->list;
            pthread_mutex_unlock(&o->priv->m8);
            return 0;
        }
        if ((rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list)) != 0) {
            pthread_mutex_unlock(&o->priv->m8);
            return rc;
        }
        if (o->priv->f50 == 0x400) {
            if (o->priv->f38 != 0) {
                off = o->priv->pending_off;
                t = o->priv->pending_time;
                o->priv->f38 = 0;
            } else {
                off = prev->buf->offset;
                t = prev->buf->time;
            }
            if ((o->priv->list->buf->offset = off - (o->priv->f1c + o->priv->hdr)) <= o->priv->offset) {
                o->priv->list->buf->offset = o->priv->offset;
                o->priv->list->buf->size = -1;
                o->priv->list->buf->time = 0;
            } else {
                o->priv->list->buf->size = o->priv->hdr;
                o->priv->list->buf->time = t - (o->priv->f30 + o->priv->f28);
            }
            o->priv->list->count = 1;
        } else if (o->priv->f50 == 0x200) {
            if (o->priv->f38 != 0) {
                off = o->priv->pending_off;
                t = o->priv->pending_time;
                o->priv->f38 = 0;
            } else {
                off = prev->buf[prev->count - 1].offset + prev->buf[prev->count - 1].size;
                t = prev->buf[prev->count - 1].time + o->priv->f28;
            }
            o->priv->list->buf->f0 = 0;
            o->priv->list->buf->offset = off + o->priv->f1c;
            o->priv->list->buf->time = t + o->priv->f30;
            o->priv->list->buf->size = o->priv->hdr;
            o->priv->list->count = 1;
        } else {
            pthread_mutex_unlock(&o->priv->m8);
            return 0xfb9;
        }
    }
    *out = o->priv->list;
    pthread_mutex_unlock(&o->priv->m8);
    return 0;
}

int wma9_parser_seek(struct wml_obj *o, int64_t off, int whence)
{
    int64_t t;
    int rc;

    if (o == NULL || off < 0 || whence != 0)
        return 22;
    off -= o->priv->offset;
    if (off < 0)
        off = 0;
    off = off / o->priv->align * o->priv->align + o->priv->offset;
    if ((rc = wma9_parser_offset_to_time(o, off, &t)) != 0)
        return rc;
    pthread_mutex_lock(&o->priv->m8);
    if (o->priv->f50 != 0) {
        o->priv->f38 = 1;
        o->priv->pending_off = off;
        o->priv->pending_time = t;
        pthread_mutex_unlock(&o->priv->m8);
        return 0;
    }
    if ((rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list)) != 0) {
        pthread_mutex_unlock(&o->priv->m8);
        return rc;
    }
    o->priv->list->buf->f0 = 0;
    o->priv->list->buf->offset = off;
    o->priv->list->buf->size = o->pad->f418;
    o->priv->list->buf->time = t;
    o->priv->list->count = 1;
    pthread_mutex_unlock(&o->priv->m8);
    if ((rc = MmfStreamerSetListMode(o->priv->readlist, 0)) != 0)
        return rc;
    return 0;
}

struct wml_iface *wma9_parser_get_ifaces(struct wml_obj *o)
{
    if (o != NULL && o->type == 2)
        return o->priv->ifaces;
    return NULL;
}

int wma9_parser_set_iface(struct wml_obj *o, const char *name, int *val)
{
    unsigned i;
    struct wml_iface *e;

    if (name != NULL && o != NULL && o->type == 2) {
        e = o->priv->ifaces;
        for (i = 0; i < 2; i++) {
            if (strcmp(wma9_ifaces[i].name, name) == 0 && (wma9_ifaces[i].flags & 0x20000000)) {
                if ((wma9_ifaces[i].flags & 0xff) == 1) {
                    int v = *val;
                    int *r = wma9_ifaces[i].range;
                    if (v < r[0])
                        v = r[0];
                    if (v > r[1])
                        v = r[1];
                    *(int *)e[i].value = v;
                }
                return 0;
            }
        }
    }
    return 22;
}

int wma9_parser_accepts(const char *name)
{
    int i;

    for (i = 0; wma9_formats[i].name != NULL; i++)
        if (strcmp(wma9_formats[i].name, name) == 0)
            return 80;
    return 0;
}

void *wma9_memdup(const void *src, int n)
{
    void *p;

    p = calloc(1, n + 2);
    if (p == NULL)
        return NULL;
    memcpy(p, src, n);
    return p;
}

void wma9_meta_free(struct wml_meta *m)
{
    int i;

    if (m != NULL) {
        for (i = 0; i < m->count; i++) {
            free(m->a[i]);
            if (m->keep[i] == 0)
                free(m->b[i]);
        }
        free(m);
    }
}
