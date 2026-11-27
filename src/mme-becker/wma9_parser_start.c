#include <stdlib.h>
#include <string.h>
#include <stdint.h>

struct wm_vt {
    int pad[2];
    int64_t (*read)(void *, void *, int64_t);
};

struct wm_src {
    int pad;
    struct wm_vt *vt;
    void *ctrl;
    void *cookie;
};

struct wm_cache {
    struct wm_src *src;
    unsigned char *buf;
    unsigned size;
    unsigned base;
    unsigned nread;
    int seeked;
};

struct wm_guid {
    unsigned long d1;
    unsigned short d2;
    unsigned short d3;
    unsigned char d4[8];
};

struct wm_hdr {
    struct wm_cache *cache;
    int f4[3];
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    int f24;
    int f28[2];
    int f30;
    int f34;
    int f38;
    unsigned short f3c;
    short f3e;
    int f40[2];
    unsigned short f48;
    short f4a;
    int f4c[35];
    short fd8;
    short fda;
    int fdc;
    unsigned (*get_data)(void *, unsigned, unsigned, unsigned char **);
};

struct wm_packet {
    struct wm_cache *cache;
    int f4;
    int f8[54];
    unsigned (*get_data)(void *, unsigned, unsigned, unsigned char **);
    int fe4[11];
    int f110;
    int f114[30];
};

struct wm_pad {
    int type;
    char *name;
    int f8;
    unsigned flags;
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    int f24[2];
    struct wm_hdr hdr;
    char pad[0x408 - 0x110];
    int f408;
    int f40c;
    int f410[2];
    int f418;
    int f41c;
    int f420;
    char pad2[0x444 - 0x424];
    int f444;
    int f448;
    int f44c;
    int f450;
    int f454;
    int f458;
    int f45c;
    char pad3[0x470 - 0x460];
    struct wm_obj *filter;
};

struct wm_priv {
    char pad[0x5c];
    int f5c;
    int f60;
    int f64;
    int f68;
    int f6c;
    int f70;
    char pad2[0x90 - 0x74];
    void *meta;
    void *notify;
    struct wm_hdr hdr;
    int f17c;
    uint64_t f180;
};

struct wm_obj {
    int type;
    char *name;
    struct wm_pad *pad;
    struct wm_pad *pad2;
    struct wm_priv *priv;
    int f14;
    void *graph;
};

extern struct wm_guid CLSID_CAsfHeaderObjectV0;

int AoLog(int level, const char *fmt, ...);
int MmfGetInputStream(struct wm_pad *pad, struct wm_src **src);
int MmfGetGraphParams(void *graph, unsigned *params);
int WMA_ParseAsfHeader(struct wm_hdr *hdr, int full);
int WMA_ParsePacketHeader(struct wm_packet *pk);
void WMAFileFreeHdr(struct wm_hdr *hdr);
void *wma9_meta_build(struct wm_src *src) __asm__("FUN_08081ee0");
unsigned wma9_file_get_data(void *f, unsigned offset, unsigned len, unsigned char **data) __asm__("FUN_0807fde0");

int wma9_parser_start(struct wm_pad *pad, struct wm_pad *in, int align, int *done)
{
    struct wm_cache c = { 0, 0, 0, 0, 0, 0 };
    struct wm_guid g;
    struct wm_packet pk;
    unsigned params;
    struct wm_obj *o;
    unsigned char *buf;
    unsigned char *p;
    int rc;
    int n;

    if (pad == NULL || (o = pad->filter) == NULL || in == NULL)
        return 22;
    if ((rc = MmfGetInputStream(pad, &c.src)) != 0)
        return rc;
    buf = calloc(1, 0x2000);
    c.buf = buf;
    if (buf == NULL)
        return 12;
    c.size = 0x2000;
    c.nread = c.src->vt->read(c.src->cookie, c.buf, 0x2000);
    if (c.nread < 16) {
        free(c.buf);
        return 0xfa3;
    }
    p = buf;
    g.d1 = (p[3] << 24) + (p[2] << 16) + (p[1] << 8) + p[0];
    p += 4;
    g.d2 = (p[1] << 8) + p[0];
    p += 2;
    g.d3 = (p[1] << 8) + p[0];
    p += 2;
    g.d4[0] = *p++;
    g.d4[1] = *p++;
    g.d4[2] = *p++;
    g.d4[3] = *p++;
    g.d4[4] = *p++;
    g.d4[5] = *p++;
    g.d4[6] = *p++;
    g.d4[7] = *p;
    if (memcmp(&CLSID_CAsfHeaderObjectV0, &g, 16) != 0)
        goto fail;
    o->priv->hdr.cache = &c;
    o->priv->hdr.get_data = wma9_file_get_data;
    o->priv->hdr.fd8 = 1;
    if ((rc = WMA_ParseAsfHeader(&o->priv->hdr, 1) != 0) != 0) {
        AoLog(5, "WMA_PARSER->WMA_ParseAsfHeader() failed err = %d ruling out file as unsupported", rc);
        goto fail;
    }
    if (o->priv->hdr.f48 > 16) {
        AoLog(5, "WMA_PARSER unsupported bit depth of %d detected ", o->priv->hdr.f48);
        goto fail;
    }
    memset(&pk, 0, sizeof pk);
    pk.cache = &c;
    pk.get_data = wma9_file_get_data;
    pk.f4 = o->priv->hdr.f24;
    if (WMA_ParsePacketHeader(&pk) == 0 && pk.f110 != 0) {
        AoLog(5, "WMA_PARSER MBR (Multiple bitrate) file detected ruling out as unsupported\n");
fail:
        free(c.buf);
        return 48;
    }
    if (MmfGetGraphParams(o->graph, &params) == 0 && (params & 1))
        o->priv->meta = wma9_meta_build(c.src);
    o->priv->f60 = o->priv->hdr.f24;
    o->priv->f6c = o->priv->hdr.f10;
    o->priv->f64 = o->priv->f60;
    o->priv->f5c = o->priv->hdr.f34 * 8;
    o->priv->f180 = (uint64_t)(unsigned)(o->priv->hdr.f1c - o->priv->hdr.f20) * 1000;
    o->priv->f70 = o->priv->hdr.f10 * o->priv->hdr.f18;
    if (align) {
        n = o->priv->f6c;
        if (in->f408 != in->f408 / n * n)
            in->f408 += n - in->f408 % n;
    }
    o->pad2->f458 = in->f448;
    o->pad2->f45c = in->f44c;
    o->pad2->f450 = o->priv->f5c;
    *(uint64_t *)&o->pad2->f448 = o->priv->f180;
    o->pad2->f10 = 0x80000004;
    o->pad2->f20 = o->priv->hdr.f30;
    o->pad2->f1c = o->priv->hdr.f48;
    o->pad2->f18 = o->priv->hdr.f3c;
    o->pad2->hdr = o->priv->hdr;
    o->pad2->f418 = in->f408;
    o->pad2->f14 = 0x574d4141;
    o->pad2->f41c = in->f40c;
    o->pad2->f444 = 2;
    o->pad2->f420 = 2;
    pad->flags |= 2;
    free(c.buf);
    WMAFileFreeHdr(&o->priv->hdr);
    return 0;
}
