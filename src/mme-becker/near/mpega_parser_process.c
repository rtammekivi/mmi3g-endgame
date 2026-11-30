#include <string.h>
#include <pthread.h>

struct mmf_mra;

struct mmf_buffer {
    int pad0;
    char *start;
    unsigned size;
};

struct mpp_reader {
    char pad[0x18];
    int (*next)(void *cookie, struct mmf_mra **mra);
};

struct mpp_tags {
    char pad[0x7e0];
    int sent;
    int pad2;
    long long size;
};

struct mpp_priv {
    int need;
    int held;
    unsigned char hdr[4];
    unsigned char ref[4];
    pthread_mutex_t m10;
    pthread_mutex_t m18;
    char pad[0x58 - 0x20];
    int mode;
    int fsize;
    int f60;
    int offset;
    int frames;
    int limit;
    int f70;
    int pos;
    int newpos;
    int reset;
    int skip;
    int skip_end;
    struct mpp_reader *reader;
    void *bufs;
    void *f90;
    void *pool;
    struct mpp_tags *tags;
    char *skip_buf;
};

struct mpp_pad {
    char pad[0x47c];
    void *cookie;
};

struct mpp_obj {
    int type;
    char *name;
    struct mpp_pad *pad2;
    struct mpp_pad *pad;
    struct mpp_priv *priv;
};

struct mpp_ipad {
    char pad[0x470];
    struct mpp_obj *filter;
};

int MmfAcquireMra(void *pool, struct mmf_mra **out, int nowait);
int MmfReleaseMra(struct mmf_mra *mra, void *iface);
int MmfSetMraBufferElement(struct mmf_mra *mra, int index, void *iface, struct mmf_buffer *buf, char *ptr,
                           unsigned len);
int MmfSetMraPropertyElement(struct mmf_mra *mra, int index, unsigned type, char *value, short extra);
int MmfGetMraPropertyElement(struct mmf_mra *mra, int index, int *type, char **value, short *extra);
int MmfGetMraBufferElement(struct mmf_mra *mra, unsigned index, struct mmf_buffer **buf, char **ptr,
                           unsigned *len);
int MmfGetMraElementType(struct mmf_mra *mra, unsigned index, int *type);
void mpega_close_cb(struct mpp_obj *o, int event, void *data, int len);
int mpega_find_header(unsigned char *buf, int len, unsigned *offset, unsigned char *ref);
int mpega_frame_bytes(unsigned char *h) __asm__("FUN_0810a400");

int mpega_parser_process(struct mpp_ipad *p, struct mmf_mra **out)
{
    short extra;
    struct mmf_mra *in;
    struct mmf_mra *mra;
    char *value;
    int type;
    struct mmf_buffer *buf;
    char *data;
    int len;
    unsigned framelen;
    int stop;
    unsigned sz;
    struct mpp_obj *o;
    struct mpp_pad *pad2;
    int k;
    unsigned i;
    int cut;
    int rc;
    unsigned n;
    long long t;

    buf = NULL;
    data = NULL;
    k = 0;
    sz = 0;
    i = 0;
    len = 0;
    framelen = 0;
    cut = -1;
    o = p->filter;
    pad2 = o->pad2;
    pthread_mutex_lock(&o->priv->m18);
    if (o->priv->reset) {
        o->priv->reset = 0;
        o->priv->held = 0;
        o->priv->need = 0;
        if (o->priv->newpos) {
            o->priv->pos = o->priv->newpos;
            o->priv->newpos = 0;
        }
    }
    pthread_mutex_unlock(&o->priv->m18);
    if (o->priv->tags && !o->priv->tags->sent) {
        o->priv->tags->sent = 1;
        mpega_close_cb(o, 4, &o->priv->tags->size, 8);
    }
    if ((rc = o->priv->reader->next(pad2->cookie, &in)) != 0x100)
        return rc;
    MmfAcquireMra(o->priv->pool, &mra, 0);
    while (MmfGetMraElementType(in, i, &type) == 0) {
        if (type != 1) {
            if (MmfGetMraPropertyElement(in, i++, &type, &value, &extra) != 0)
                continue;
            if (type == 3) {
                o->priv->held = 0;
                o->priv->need = 0;
                o->priv->frames = 0;
            } else if (type == 9) {
                t = (long long)(unsigned short)extra << 32 | (unsigned)value;
                pthread_mutex_lock(&o->priv->m18);
                o->priv->pos = t - o->priv->offset;
                pthread_mutex_unlock(&o->priv->m18);
                value -= o->priv->offset;
            }
            MmfSetMraPropertyElement(mra, k++, type, value, extra);
            continue;
        }
        stop = 0;
        MmfGetMraBufferElement(in, i, &buf, &data, (unsigned *)&len);
        pthread_mutex_lock(&o->priv->m18);
        if (o->priv->skip && o->priv->skip_end < o->priv->pos + len) {
            cut = o->priv->skip_end - o->priv->pos;
            sz = (unsigned char)data[cut] << 4;
            if (data + cut + sz + 1 < data + len && sz)
                memcpy(o->priv->skip_buf, data + cut + 1, sz);
            o->priv->skip_end = o->priv->pos + cut + sz + o->priv->skip + 1;
        }
        o->priv->pos += len;
        pthread_mutex_unlock(&o->priv->m18);
        if (cut != -1)
            len = cut;
        i++;
        while (!stop && (o->priv->frames < o->priv->limit || (o->priv->mode != 0x200 && o->priv->mode != 0x400))) {
            if (o->priv->need) {
                if (o->priv->need <= len) {
                    MmfSetMraPropertyElement(mra, k++, 8, 0, 0);
                    MmfSetMraBufferElement(mra, k++, o->priv->bufs, buf, data, o->priv->need);
                    data += o->priv->need;
                    len -= o->priv->need;
                    o->priv->need = 0;
                } else {
                    MmfSetMraPropertyElement(mra, k++, 7, (char *)len, 0);
                    MmfSetMraBufferElement(mra, k++, o->priv->bufs, buf, data, len);
                    o->priv->need -= len;
                    len = 0;
                }
            }
            if (o->priv->held) {
                memcpy(o->priv->hdr + o->priv->held, data, 4 - o->priv->held);
                if (mpega_find_header(o->priv->hdr, 4, &framelen, o->priv->ref) == 0)
                    framelen = mpega_frame_bytes(o->priv->hdr) - o->priv->held;
                else if (mpega_find_header((unsigned char *)data, len, &framelen, o->priv->ref) != 0)
                    framelen = 0;
                if (framelen > len) {
                    MmfSetMraPropertyElement(mra, k++, 7, (char *)len, 0);
                    MmfSetMraBufferElement(mra, k++, o->priv->bufs, buf, data, len);
                    o->priv->need = framelen - len;
                    len = 0;
                } else {
                    MmfSetMraPropertyElement(mra, k++, 8, 0, 0);
                    MmfSetMraBufferElement(mra, k++, o->priv->bufs, buf, data, framelen);
                    data += framelen;
                    len -= framelen;
                }
                o->priv->held = 0;
            }
            rc = mpega_find_header((unsigned char *)data, len, &framelen, o->priv->ref);
            if (rc == 0) {
                n = mpega_frame_bytes((unsigned char *)data + framelen);
                o->priv->frames++;
                if (n == 0)
                    n = o->priv->fsize;
                if (n == 0) {
                    data += framelen + 1;
                    len -= framelen + 1;
                } else if (n > len - framelen) {
                    MmfSetMraPropertyElement(mra, k++, 7, (char *)n, rc);
                    MmfSetMraBufferElement(mra, k++, o->priv->bufs, buf, data + framelen, len - framelen);
                    o->priv->need = n - (len - framelen);
                    if (cut == -1)
                        stop = 1;
                    else
                        goto next;
                } else {
                    MmfSetMraBufferElement(mra, k++, o->priv->bufs, buf, data + framelen, n);
                    data += framelen + n;
                    len -= framelen + n;
                }
                continue;
            }
            if (len - 1 <= 2 && *(unsigned char *)data == 0xff) {
                MmfSetMraPropertyElement(mra, k++, 7, 0, 0);
                MmfSetMraBufferElement(mra, k++, o->priv->bufs, buf, data, len);
                o->priv->held = len;
                memcpy(o->priv->hdr, data, len);
            }
            if (cut == -1) {
                stop = 1;
                continue;
            }
next:
            data = buf->start + cut + sz + 1;
            len = buf->size - cut - (sz + 1);
            cut = -1;
        }
    }
    MmfReleaseMra(in, o->priv->bufs);
    *out = mra;
    return 0x100;
}
