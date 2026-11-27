#include <stdlib.h>
#include <stdint.h>

struct wm_vt {
    int pad0;
    int pad4;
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

int AoLog(int level, const char *fmt, ...);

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
