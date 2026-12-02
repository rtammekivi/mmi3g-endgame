#include <stdint.h>
#include <stdlib.h>

struct mmf_mra;

struct mmf_buffer {
    int pad0;
    char *start;
    unsigned size;
};

struct wpr_buf_iface {
    char pad[0xc];
    int (*acquire)(void *cookie, struct mmf_buffer **buf, int wait);
};

struct wpr_reader {
    char pad[0x18];
    int (*next)(void *cookie, struct mmf_mra **mra);
};

struct wpr_priv {
    unsigned size;
    int offset;
    unsigned pos;
    int discont;
    char id[4];
    int fsize;
    short format;
    short channels;
    char pad[0x28 - 0x1c];
    int align;
    char pad2[0x74 - 0x2c];
    struct mmf_mra *held;
    int held_index;
    struct wpr_reader *reader;
    void *release;
    char pad3[0x88 - 0x84];
    struct wpr_buf_iface *bufs;
    void *bufcookie;
    void *pool;
    void *gsm;
};

struct wpr_pad {
    char pad[0x418];
    int f418;
    char pad2[0x47c - 0x41c];
    void *cookie;
};

struct wpr_obj {
    int type;
    char *name;
    struct wpr_pad *pad2;
    struct wpr_pad *pad;
    struct wpr_priv *priv;
};

struct wpr_ipad {
    char pad[0x470];
    struct wpr_obj *filter;
};

void AoLog(int level, const char *fmt, ...);
int MmfAcquireMra(void *pool, struct mmf_mra **out, int nowait);
int MmfReleaseMra(struct mmf_mra *mra, void *iface);
int MmfSetMraBufferElement(struct mmf_mra *mra, int index, void *iface, struct mmf_buffer *buf, char *ptr,
                           unsigned len);
int MmfSetMraPropertyElement(struct mmf_mra *mra, int index, unsigned type, char *value, short extra);
int MmfGetMraPropertyElement(struct mmf_mra *mra, int index, int *type, char **value, short *extra);
int MmfGetMraBufferElement(struct mmf_mra *mra, unsigned index, struct mmf_buffer **buf, char **ptr,
                           unsigned *len);
int MmfGetMraElementType(struct mmf_mra *mra, unsigned index, int *type);
short wav_alaw_to_linear(unsigned char a);
short wav_ulaw_to_linear(unsigned char u);
int wav_ima_block(unsigned char *buf, int len, short *out, int channels);
int wav_msadpcm_block(char *src, int len, short *dst, int channels, int nsamples);
unsigned GSMDecompressPacket(void *g, char *src, int len, short *dst);

int wav_parser_process(struct wpr_ipad *p, struct mmf_mra **out)
{
    short extra;
    struct mmf_mra *in;
    struct mmf_mra *mra;
    char *value;
    int type;
    struct mmf_buffer *buf;
    char *data;
    unsigned len;
    struct mmf_buffer *ob;
    char *dst;
    int k;
    struct wpr_obj *o;
    struct wpr_pad *pad2;
    struct wpr_pad *pad;
    int format;
    int64_t t;
    unsigned i;
    int rc;
    unsigned n;
    unsigned j;
    int chunk;

    ob = NULL;
    dst = NULL;
    buf = NULL;
    data = NULL;
    i = 0;
    len = 0;
    k = 0;
    o = p->filter;
    pad2 = o->pad2;
    pad = o->pad;
    format = o->priv->format;
    if (o->priv->held == NULL) {
        int r = o->priv->reader->next(pad2->cookie, &in);
        if (r != 0x100)
            return r;
    } else {
        in = o->priv->held;
        i = o->priv->held_index;
        o->priv->held = NULL;
    }
    if (format != 1)
        MmfAcquireMra(o->priv->pool, &mra, 0);
    for (; MmfGetMraElementType(in, i, &type) == 0; i++) {
        if (type != 1) {
            int r = MmfGetMraPropertyElement(in, i, &type, &value, &extra);
            if (r != 0)
                continue;
            if (type == 3)
                o->priv->discont = 1;
            else if (type == 9 && o->priv->discont != 0) {
                t = (int64_t)(unsigned short)extra << 32 | (unsigned)value;
                o->priv->pos = t - o->priv->offset;
                o->priv->discont = 0;
            }
            if (format != 1) {
                int err = MmfSetMraPropertyElement(mra, k++, type, value, extra);
                if (err != 0)
                    AoLog(3, "wav_parser MmfSetMraPropertyElement() failed err = %d", err);
            }
            continue;
        }
        MmfGetMraBufferElement(in, i, &buf, &data, &len);
        if (len > o->priv->size - o->priv->pos)
            len = o->priv->size - o->priv->pos;
        if (format == 1) {
            o->priv->pos += len;
            *out = in;
            continue;
        }
        n = len * pad->f418 / pad2->f418;
        if (ob != NULL) {
            if (dst + n > ob->start + ob->size) {
                o->priv->held = in;
                o->priv->held_index = i;
                *out = mra;
                return 0x100;
            }
        } else {
            o->priv->bufs->acquire(o->priv->bufcookie, &ob, 0);
            dst = ob->start;
        }
        if (format == 2) {
            int left;
            char *src;
            short *d;

            n = 0;
            src = data;
            d = (short *)dst;
            for (left = len; left > 0; left -= chunk) {
                if (left > o->priv->align)
                    chunk = o->priv->align;
                else
                    chunk = left;
                rc = wav_msadpcm_block(src, chunk, d, o->priv->channels, o->priv->align);
                d += rc / 2;
                n += rc;
                src += chunk;
            }
            o->priv->pos += len;
            {
                int err = MmfSetMraBufferElement(mra, k++, o->priv->bufs, ob, dst, n);
                if (err != 0)
                    AoLog(3, "wav_parser MmfSetMraBufferElement() failed err = %d", err);
            }
            dst += n;
            *out = mra;
        } else if (format == 6) {
            char *s = data;

            for (j = 0; j < len; j++)
                ((short *)dst)[j] = wav_alaw_to_linear(s[j]);
            n = len * 2;
            o->priv->pos += len;
            {
                int err = MmfSetMraBufferElement(mra, k++, o->priv->bufs, ob, dst, n);
                if (err != 0)
                    AoLog(3, "wav_parser MmfSetMraBufferElement() failed err = %d", err);
            }
            dst += n;
            *out = mra;
        } else if (format == 7) {
            {
                short *d = (short *)ob->start;
                char *s = data;

                for (j = 0; j < len; j++)
                    d[j] = wav_ulaw_to_linear(s[j]);
            }
            n = len * 2;
            o->priv->pos += len;
            {
                int err = MmfSetMraBufferElement(mra, k++, o->priv->bufs, ob, dst, n);
                if (err != 0)
                    AoLog(3, "wav_parser MmfSetMraBufferElement() failed err = %d", err);
            }
            dst += n;
            *out = mra;
        } else if (format == 0x11) {
            int left;
            char *src;
            short *d;

            n = 0;
            src = data;
            d = (short *)ob->start;
            for (left = len; left > 0; left -= chunk) {
                chunk = left;
                if (left > o->priv->align)
                    chunk = o->priv->align;
                rc = wav_ima_block(src, chunk, d, o->priv->channels);
                src += chunk;
                d += rc / 2;
                n += rc;
            }
            o->priv->pos += len;
            {
                int err = MmfSetMraBufferElement(mra, k++, o->priv->bufs, ob, dst, n);
                if (err != 0)
                    AoLog(3, "wav_parser MmfSetMraBufferElement() failed err = %d", err);
            }
            dst += n;
            *out = mra;
        } else {
            if (format != 0x31)
                continue;
            {
                int left, chunk31;
                char *src = data;
                short *d = (short *)ob->start;

                for (left = len; left > 0; left -= chunk31) {
                    chunk31 = left;
                    if (left > o->priv->align)
                        chunk31 = o->priv->align;
                    n = GSMDecompressPacket(o->priv->gsm, src, chunk31, d);
                    {
                        int err = MmfSetMraBufferElement(mra, k++, o->priv->bufs, ob, (char *)d, n);
                        if (err != 0)
                            AoLog(3, "wav_parser MmfSetMraBufferElement() failed err = %d", err);
                    }
                    src += chunk31;
                    d += n / 2;
                    dst += n;
                }
            }
            o->priv->pos += len;
            *out = mra;
        }
    }
    if (format != 1) {
        MmfReleaseMra(in, o->priv->release);
        *out = mra;
    } else
        *out = in;
    return 0x100;
}
