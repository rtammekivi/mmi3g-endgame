#include <pthread.h>
#include <stdint.h>

struct mmf_mra;

struct wpp_cur {
    int f0;
    int f4;
    int64_t f8;
    int f10;
};

struct wpp_list {
    char pad[8];
    int f8;
    char pad2[4];
    struct wpp_cur *cur;
};

struct wpp_reader {
    char pad[0x18];
    int (*next)(void *cookie, struct mmf_mra **mra);
};

struct wpp_meta {
    char pad[0x7e8];
    int sent;
    char pad2[4];
    char info[8];
};

struct wpp_priv {
    int remain;
    short seq;
    pthread_mutex_t mutex;
    void *readlist;
    struct wpp_list *list;
    int f18;
    int pad1c;
    int pending;
    int skip;
    char pad28[0x50 - 0x28];
    int f50;
    int f54;
    char pad58[0x60 - 0x58];
    int f60;
    int f64;
    int f68;
    int f6c;
    char pad70[0x78 - 0x70];
    int64_t pos;
    struct wpp_reader *reader;
    void *bufs;
    void *f88;
    void *pool;
    struct wpp_meta *meta;
    char pad94[0x18c - 0x94];
    int nbytes;
    int seek;
    char pad194[0x198 - 0x194];
    int64_t seekpos;
    int64_t f1a0;
    int f1a8;
};

struct wpp_pad {
    char pad[0x47c];
    void *cookie;
};

struct wpp_obj {
    int type;
    char *name;
    struct wpp_pad *pad2;
    struct wpp_pad *pad;
    struct wpp_priv *priv;
};

struct wpp_ipad {
    char pad[0x470];
    struct wpp_obj *filter;
};

void AoLog(int level, const char *fmt, ...);
void wma9_parser_notify(struct wpp_obj *o, int what, void *data, int len);
int MmfAcquireMra(void *pool, struct mmf_mra **out, int nowait);
int MmfReleaseMra(struct mmf_mra *mra, void *iface);
int MmfSetMraBufferElement(struct mmf_mra *mra, int index, void *iface, char *buf, int ptr, int len);
int MmfSetMraPropertyElement(struct mmf_mra *mra, int index, unsigned type, unsigned value, short extra);
int MmfGetMraPropertyElement(struct mmf_mra *mra, int index, int *type, unsigned *value, unsigned short *extra);
int MmfGetMraBufferElement(struct mmf_mra *mra, int index, char **buf, int *ptr, int *len);
int MmfGetMraElementType(struct mmf_mra *mra, int index, int *type);
int MmfAcquireReadList(void *list, struct wpp_list **out);
int MmfStreamerSetListMode(void *list, int mode);

int wma9_parser_process(struct wpp_ipad *p, struct mmf_mra **out)
{
    unsigned short extra;
    struct mmf_mra *in;
    struct mmf_mra *mra;
    int type;
    unsigned value;
    char *buf = 0;
    int data = 0;
    int len = 0;
    int i = 0;
    struct wpp_obj *o;
    struct wpp_priv *v;
    struct wpp_pad *pad2;
    int k = 0;
    int rc;
    int64_t t;

    o = p->filter;
    pad2 = o->pad2;
    {
        int r = o->priv->reader->next(pad2->cookie, &in);
        if (r != 0x100)
            return r;
    }
    if (o->priv->meta != 0 && !o->priv->meta->sent) {
        o->priv->meta->sent = 1;
        wma9_parser_notify(o, 4, o->priv->meta->info, 8);
    }
    MmfAcquireMra(o->priv->pool, &mra, 0);
    while (MmfGetMraElementType(in, i, &type) == 0) {
        if (o->priv->skip == 1 && type != 4) {
            i++;
            continue;
        }
        o->priv->skip = 0;
        if (type != 1) {
            if (MmfGetMraPropertyElement(in, i++, &type, &value, &extra) != 0)
                continue;
            if (type == 3)
                o->priv->remain = 0;
            else if (type == 9) {
                t = (int64_t)extra << 32 | value;
                if (value == 0 && extra == 0) {
                    v = o->priv;
                    if (v->f60 != 0) {
                        if (v->f64 == 0)
                            v->f64 = v->f60;
                        MmfSetMraPropertyElement(mra, k++, 0x1a, o->priv->f60, 0);
                    }
                }
                if (t > o->priv->f60)
                    o->priv->pos = t - o->priv->f60;
                if (t > o->priv->f60)
                    value -= o->priv->f60;
            }
            if (o->priv->f68 != 0)
                MmfSetMraPropertyElement(mra, k++, type, value, extra);
            continue;
        }
        MmfGetMraBufferElement(in, i, &buf, &data, &len);
        o->priv->nbytes += len;
        o->priv->pos += len;
        while (len != 0) {
            v = o->priv;
            if (v->remain != 0) {
                if (v->remain <= len) {
                    MmfSetMraPropertyElement(mra, k++, 8, v->f6c, v->seq);
                    MmfSetMraBufferElement(mra, k++, o->priv->bufs, buf, data, o->priv->remain);
                    data += o->priv->remain;
                    len -= o->priv->remain;
                    o->priv->remain = 0;
                    o->priv->seq = 0;
                } else {
                    MmfSetMraPropertyElement(mra, k++, 7, v->f6c, v->seq++);
                    MmfSetMraBufferElement(mra, k++, o->priv->bufs, buf, data, len);
                    o->priv->remain -= len;
                    len = 0;
                }
            } else {
                if (v->f64 != 0) {
                    if (v->f64 > len) {
                        MmfSetMraBufferElement(mra, k, v->bufs, buf, data, len);
                        o->priv->f64 -= len;
                        len = 0;
                        k++;
                    } else {
                        MmfSetMraBufferElement(mra, k, v->bufs, buf, data, o->priv->f64);
                        data += o->priv->f64;
                        len -= o->priv->f64;
                        o->priv->f64 = 0;
                        k++;
                    }
                }
                if (o->priv->f64 != 0)
                    continue;
                o->priv->f68 = 1;
                v = o->priv;
                if (v->pending == 1) {
                    pthread_mutex_lock(&v->mutex);
                    o->priv->pending = 0;
                    o->priv->skip = 1;
                    rc = MmfAcquireReadList(o->priv->readlist, &o->priv->list);
                    if (rc != 0) {
                        pthread_mutex_unlock(&o->priv->mutex);
                        return rc;
                    }
                    o->priv->list->cur->f0 = 0;
                    o->priv->list->cur->f4 = o->priv->f60 + o->priv->f1a8;
                    o->priv->list->cur->f10 = o->priv->f18;
                    o->priv->list->cur->f8 = o->priv->f1a0;
                    o->priv->list->f8 = 1;
                    o->priv->f50 = o->priv->f54;
                    rc = MmfStreamerSetListMode(o->priv->readlist, 1);
                    if (rc != 0)
                        AoLog(2, "WMAP: MmfStreamerSetListMode ret=%d ", rc);
                    pthread_mutex_unlock(&o->priv->mutex);
                    break;
                }
                if (v->seek != 0) {
                    pthread_mutex_lock(&v->mutex);
                    o->priv->list->cur->f0 = 0;
                    o->priv->list->cur->f4 = o->priv->seekpos;
                    o->priv->list->cur->f8 = o->priv->f1a0;
                    o->priv->list->cur->f10 = 0;
                    o->priv->list->f8 = 1;
                    o->priv->skip = 1;
                    pthread_mutex_unlock(&o->priv->mutex);
                    o->priv->seek = 0;
                    o->priv->pos = o->priv->seekpos;
                    len = 0;
                    rc = MmfStreamerSetListMode(o->priv->readlist, 0);
                    if (rc != 0)
                        AoLog(2, "WMAP: MmfStreamerSetListMode ret=%d ", rc);
                    pthread_mutex_unlock(&o->priv->mutex);
                    break;
                }
                if (v->f6c > len) {
                    MmfSetMraPropertyElement(mra, k, 7, v->f6c, v->seq++);
                    MmfSetMraBufferElement(mra, k + 1, o->priv->bufs, buf, data, len);
                    o->priv->remain = o->priv->f6c - len;
                    len = 0;
                    k += 2;
                } else {
                    MmfSetMraBufferElement(mra, k, v->bufs, buf, data, o->priv->f6c);
                    len -= o->priv->f6c;
                    data += o->priv->f6c;
                    k++;
                }
            }
        }
        i++;
    }
    MmfReleaseMra(in, o->priv->bufs);
    *out = mra;
    return 0x100;
}
