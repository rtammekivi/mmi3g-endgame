#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <stdint.h>

struct wm_iface {
    const char *name;
    int type;
    void *value;
    int *range;
    unsigned flags;
};

struct wm_ifaces {
    struct wm_iface e[3];
};

struct wm_pad {
    int type;
    char *name;
    int f8;
    unsigned flags;
    int f10;
    char pad[0x470 - 0x14];
    void *filter;
    char pad2[0x488 - 0x474];
};

struct wm_obj;

struct wm_priv {
    char pad[8];
    pthread_mutex_t m8;
    char pad2[0x90 - 0x10];
    void *meta;
    void (*notify)(struct wm_obj *, int, void *, int);
    char pad3[0x188 - 0x98];
    struct wm_iface *ifaces;
    char pad4[0x1b8 - 0x18c];
    int f1b8;
    char pad5[0x1c0 - 0x1bc];
};

struct wm_obj {
    int type;
    char *name;
    struct wm_pad *pad;
    struct wm_pad *pad2;
    struct wm_priv *priv;
    int f14;
    int f18;
};

struct wm_vt {
    int pad[2];
    int64_t (*read)(void *, void *, int64_t);
    int64_t (*read2)(void *, void *, int64_t);
    int pad10;
    int64_t (*seek)(void *, int64_t, int);
};

struct wm_src {
    int pad;
    struct wm_vt *vt;
    void *ctrl;
    void *cookie;
};

struct wm_guid {
    unsigned long d1;
    unsigned short d2;
    unsigned short d3;
    unsigned char d4[8];
};

extern struct wm_guid CLSID_CAsfHeaderObjectV0;
extern int wma9_parser_count __asm__("d_082250fc");
extern struct wm_ifaces wma9_iface_template __asm__("d_081dc8f4");

void wma9_meta_free(void *m);

void wma9_parser_notify(struct wm_obj *o, int what, void *data, int len)
{
    if (o->priv->notify != NULL)
        o->priv->notify(o, what, data, len);
}

int wma9_parser_destroy(struct wm_obj *o)
{
    if (o->priv != NULL) {
        if (o->priv->meta != NULL) {
            wma9_meta_free(o->priv->meta);
            o->priv->meta = NULL;
        }
        free(o->priv->ifaces);
        pthread_mutex_destroy(&o->priv->m8);
        free(o->priv);
    }
    if (o->pad != NULL) {
        if (o->pad->name != NULL)
            free(o->pad->name);
        free(o->pad);
    }
    if (o->pad2 != NULL) {
        if (o->pad2->name != NULL)
            free(o->pad2->name);
        free(o->pad2);
    }
    if (o->name != NULL)
        free(o->name);
    free(o);
    return 0;
}

struct wm_obj *wma9_parser_create(void)
{
    struct wm_obj *o;
    struct wm_iface *e;
    char buf[32];
    int n;

    o = calloc(1, 0x1c);
    if (o != NULL) {
        n = wma9_parser_count++;
        sprintf(buf, "WMAParser%d", n);
        if ((o->name = strdup(buf)) != NULL) {
            o->type = 2;
            if ((o->priv = calloc(1, 0x1c0)) != NULL
                && pthread_mutex_init(&o->priv->m8, 0) == 0) {
                if ((o->priv->ifaces = malloc(0x3c)) != NULL) {
                    *(struct wm_ifaces *)o->priv->ifaces = wma9_iface_template;
                    for (e = o->priv->ifaces; e->name != NULL; e++)
                        e->value = (char *)o->priv + (int)e->value;
                    if ((o->pad = calloc(1, 0x488)) != NULL) {
                        if ((o->pad->name = strdup("WMAAudioIn")) != NULL) {
                            o->pad->type = 4;
                            o->pad->filter = o;
                            o->pad->flags |= 0x10;
                            o->pad->f8 = 1;
                            o->pad->f10 = 0x80000004;
                            if ((o->pad2 = calloc(1, 0x488)) != NULL) {
                                if ((o->pad2->name = strdup("WMAAudioPacketsOut")) != NULL) {
                                    o->pad2->type = 4;
                                    o->pad2->filter = o;
                                    o->pad2->f8 = 2;
                                    o->pad2->f10 = 4;
                                    o->priv->f1b8 = 500;
                                    return o;
                                }
                            }
                        }
                    }
                }
            }
        }
        wma9_parser_destroy(o);
    }
    return NULL;
}

int wma9_parser_probe(struct wm_src *src)
{
    unsigned char buf[24];
    struct wm_guid g;
    unsigned char *p;

    if (src->vt->read(src->cookie, buf, 24) != -1) {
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
        if (memcmp(&CLSID_CAsfHeaderObjectV0, &g, 16) == 0)
            return 80;
    }
    return 0;
}

struct wm_cache {
    struct wm_src *src;
    unsigned char *buf;
    unsigned size;
    unsigned base;
    unsigned nread;
    int seeked;
};

struct wm_file {
    struct wm_cache *cache;
};

void AoLog(int level, const char *fmt, ...);

unsigned wma9_file_get_data(struct wm_file *f, unsigned offset, unsigned len, unsigned char **data)
{
    struct wm_cache *c;
    unsigned char *p;
    unsigned end;
    unsigned sz;

    if (len == 0 || f == NULL || (c = f->cache) == NULL)
        return 0;
    if (c->seeked == 0) {
        end = offset + len;
        if (end <= c->nread) {
            *data = c->buf + offset;
            return len;
        }
        if (c->nread < c->size) {
            AoLog(3, "WMA_PARSER->myWMAFileCBGetData() file is too short");
            return 0;
        }
        sz = end;
        if (end <= 0x7fff) {
            if (end & 0x1fff)
                sz = end + (0x2000 - (end & 0x1fff));
            if (c->size < sz) {
                if ((p = realloc(c->buf, sz)) == NULL) {
                    AoLog(3, "WMA_PARSER->myWMAFileCBGetData() couldn't realloc %d bytes", sz);
                    return 0;
                }
                c->buf = p;
                c->size = sz;
                c->nread = c->src->vt->read(c->src->cookie, p, sz);
                if (c->nread < end) {
                    AoLog(3, "WMA_PARSER->myWMAFileCBGetData() couldn't sniff %d bytes", end);
                    return 0;
                }
                *data = c->buf + offset;
                return len;
            }
        }
    }
    if (offset >= c->base && offset + len <= c->base + c->nread) {
        *data = c->buf + (offset - c->base);
        return len;
    }
    AoLog(5, "WMA_PARSER->myWMAFileCBGetData() need to seek to %d blen = %d nread = %d offset = %d",
          offset, c->size, c->nread, c->base);
    c->base = c->src->vt->seek(c->src->cookie, offset, 0);
    if (c->base != offset) {
        AoLog(3, "WMA_PARSER->myWMAFileCBGetData() couldn't seek to %d", offset);
        c->base = 0;
        return 0;
    }
    c->seeked = 1;
    c->nread = c->src->vt->read2(c->src->cookie, c->buf, c->size);
    if (c->nread < len) {
        AoLog(3, "WMA_PARSER->myWMAFileCBGetData() couldn't read %d bytes got %d", len, c->nread);
        return 0;
    }
    if (c->src->vt->seek(c->src->cookie, 0, 0) < 0) {
        AoLog(3, "WMA_PARSER->myWMAFileCBGetData() couldn't seek to 0");
        return 0;
    }
    *data = c->buf + (offset - c->base);
    return len;
}
