#include <string.h>
#include "gf.h"
#include "hglquad.h"

typedef struct gf_alpha_t {
    unsigned mode;
    int mapX;
    int mapY;
    gf_surface_t map;
    unsigned char m1;
    unsigned char m2;
    unsigned reserved[4];
} gf_alpha_t;

typedef struct gf_surface_info_t {
    unsigned sid;
    int w;
    int h;
    int format;
    int stride;
    char *vaddr;
    unsigned long long paddr;
    int unk20[9];
} gf_surface_info_t;

extern int gf_context_set_fgcolor(gf_context_t ctx, unsigned color);
extern int gf_context_set_clipping(gf_context_t ctx, int x1, int y1, int x2, int y2);
extern void gf_context_disable_clipping(gf_context_t ctx);
extern void gf_context_disable_translation(gf_context_t ctx);
extern void gf_context_set_alpha(gf_context_t ctx, const gf_alpha_t *alpha);
extern void gf_context_disable_alpha(gf_context_t ctx);
extern void gf_context_set_planemask(gf_context_t ctx, unsigned mask);
extern int gf_surface_create(gf_surface_t *psurf, gf_dev_t dev, int w, int h, int format, void *palette, int flags);
extern int gf_surface_get_info(gf_surface_t surf, gf_surface_info_t *info);
extern int gf_draw_begin(gf_context_t ctx);
extern void gf_draw_end(gf_context_t ctx);
extern int gf_draw_rect(gf_context_t ctx, int x1, int y1, int x2, int y2);
extern int gf_draw_blit2(gf_context_t ctx, gf_surface_t src, gf_surface_t dst, int sx1, int sy1, int sx2, int sy2,
                         int dx, int dy);
extern int vgiFtoi(int x);

struct HGLTexture {
    gf_surface_t surf;
    int format;
    int width;
    int height;
};

typedef struct HGLMesh {
    int count;
    HGLQuad *quads;
} HGLMesh;

typedef struct HGLRenderer {
    void *ctx;
    int unk04;
    float x;
    float y;
    int width;
    int height;
    int clipped;
    int clipX1;
    int clipY1;
    int clipX2;
    int clipY2;
    unsigned color;
    gf_dev_t dev;
    gf_context_t target;
    gf_context_t scratch;
    int mode;
    int texMemory;
    int enabled;
    int error;
} HGLRenderer;

static __inline__ int hglSurfaceFormat(HGLRenderer *r, int format)
{
    if (r->mode == 0)
        return 0x1420;
    switch (format) {
    case 3:
        return 8;
    }
    return 0x1420;
}

static __inline__ int hglSurfaceBytes(int format)
{
    return format == 8 ? 1 : 4;
}

static __inline__ int hglRound(float x)
{
    HGFloat u;

    u.f = x;
    return vgiFtoi(u.i);
}

static void hglTextureFill(HGLRenderer *r, HGLTexture *t, int x1, int y1, int x2, int y2, unsigned color)
{
    gf_context_set_surface(r->scratch, t->surf);
    gf_draw_begin(r->scratch);
    gf_context_set_fgcolor(r->scratch, color);
    gf_draw_rect(r->scratch, x1, y1, x2, y2);
    gf_draw_end(r->scratch);
}

HGLRenderer *hglRendererCreate(void *ctx, HGFContext *c)
{
    HGLRenderer *r = hgAlloc(ctx, sizeof(HGLRenderer), 0, 0, 0);

    if (r == 0)
        return 0;
    r->x = 0.0f;
    r->y = 0.0f;
    r->width = 0;
    r->height = 0;
    r->color = -1;
    r->ctx = ctx;
    r->enabled = 1;
    r->texMemory = 0;
    r->error = 0;
    r->target = c->handle;
    r->dev = c->p->dev;
    r->mode = c->p->mode;
    gf_context_disable_clipping(r->target);
    r->clipped = 0;
    gf_context_disable_translation(r->target);
    gf_context_set_fgcolor(r->target, -1);
    gf_context_create(&r->scratch);
    gf_context_init(r->scratch);
    gf_context_disable_clipping(r->scratch);
    gf_context_disable_translation(r->scratch);
    gf_context_disable_alpha(r->scratch);
    gf_context_set_planemask(r->scratch, 0xffffff);
    return r;
}

void hglRendererDestroy(HGLRenderer *r)
{
    gf_context_free(r->scratch);
    hgFree(r->ctx, r);
}

void hglGetMaxTextureSize(HGLRenderer *r, int *w, int *h)
{
    *h = 0x400;
    *w = 0x400;
}

void hglSetViewport(HGLRenderer *r, int w, int h)
{
    r->width = w;
    r->height = h;
    gf_context_disable_clipping(r->target);
    r->clipped = 0;
}

void hglSetScissor(HGLRenderer *r, int x, int y, int w, int h)
{
    r->clipped = 1;
    r->clipX1 = x;
    r->clipY1 = y;
    r->clipX2 = x + w;
    r->clipY2 = y + h;
    gf_context_set_clipping(r->target, r->clipX1, r->clipY1, r->clipX2, r->clipY2);
}

void hglSetColor(HGLRenderer *r, unsigned color)
{
    r->color = color;
}

void hglSetTransform(HGLRenderer *r, float tx, float ty)
{
    r->x = tx;
    r->y = ty;
}

void hglClear(HGLRenderer *r, unsigned color)
{
    if (!r->enabled)
        return;
    if (r->clipped)
        gf_context_disable_clipping(r->target);
    gf_draw_begin(r->target);
    gf_context_set_fgcolor(r->target, color);
    gf_context_disable_alpha(r->target);
    gf_draw_rect(r->target, 0, 0, r->width - 1, r->height - 1);
    if (r->clipped)
        gf_context_set_clipping(r->target, r->clipX1, r->clipY1, r->clipX2, r->clipY2);
    gf_draw_end(r->target);
}

void hglReadPixels(HGLRenderer *r, void *buf, int w, int h)
{
}

void hglSetStencilTest(HGLRenderer *r, int enable)
{
}

HGLTexture *hglTextureCreate(HGLRenderer *r, int w, int h, int format)
{
    int flags = 5;
    int f = hglSurfaceFormat(r, format);
    HGLTexture *t = hgAlloc(r->ctx, sizeof(HGLTexture), 0, 0, 0);
    int err;

    if (t == 0)
        return 0;
    if (f == 8)
        flags |= 0x40;
    err = gf_surface_create(&t->surf, r->dev, w, h, f, 0, flags);
    if (err != 0) {
        r->error = err;
        hgFree(r->ctx, t);
        return 0;
    }
    t->width = w;
    t->height = h;
    t->format = format;
    r->texMemory += w * h * hglSurfaceBytes(f);
    return t;
}

void hglTextureDestroy(HGLRenderer *r, HGLTexture *t)
{
    if (t->surf != 0) {
        gf_surface_free(t->surf);
        r->texMemory -= t->width * t->height * hglSurfaceBytes(hglSurfaceFormat(r, t->format));
    }
    hgFree(r->ctx, t);
}

void hglTextureUpload(HGLRenderer *r, HGLTexture *t, int x, int y, int w, int h, const void *data)
{
    gf_surface_info_t info;
    const char *s;
    char *d;
    int sb, db, i, j;

    gf_surface_get_info(t->surf, &info);
    sb = t->format == 3 ? 1 : 4;
    db = hglSurfaceBytes(info.format);
    y = y * info.stride + x * db;
    d = info.vaddr + y;
    s = data;
    if (sb == 1 && db == 4) {
        for (i = 0; i < h; i++) {
            int *p = (int *)d;

            for (j = 0; j < w; j++)
                *p++ = *s++ << 24;
            d += info.stride;
        }
    } else if (sb == db) {
        for (i = 0; i < h; i++) {
            memcpy(d, s, w * db);
            d += info.stride;
            s += w * db;
        }
    }
}

HGLMesh *hglMeshCreate(HGLRenderer *r, HGLQuad *q, int n)
{
    HGLMesh *m = hgAlloc(r->ctx, sizeof(HGLMesh), 0, 0, 0);

    if (m == 0) {
        r->error = 1;
        return 0;
    }
    m->count = n;
    if (n == 0) {
        r->error = 1;
        m->quads = 0;
        return m;
    }
    m->quads = hgAlloc(r->ctx, n * sizeof(HGLQuad), 0, 0, 0);
    if (m->quads == 0) {
        r->error = 1;
        hgFree(r->ctx, m);
        return 0;
    }
    memcpy(m->quads, q, n * sizeof(HGLQuad));
    return m;
}

void hglMeshDestroy(HGLRenderer *r, HGLMesh *m)
{
    if (m->quads != 0)
        hgFree(r->ctx, m->quads);
    hgFree(r->ctx, m);
}

void hglDrawMesh(HGLRenderer *r, HGLMesh *m)
{
    gf_context_t c = r->target;
    gf_alpha_t alpha;
    int i;

    if (!r->enabled || m->count <= 0)
        return;
    memset(&alpha, 0, sizeof(alpha));
    alpha.m1 = r->color >> 24;
    for (i = 0; i < m->count; i++) {
        HGLQuad *q = &m->quads[i];
        int format = q->texture->format;

        if (hglSurfaceFormat(r, format) == 8) {
            alpha.mode = r->mode == 0 ? 0x80102 : 0x80702;
            alpha.map = q->texture->surf;
            alpha.mapX = q->sx;
            alpha.mapY = q->sy;
            int x, y, x2, y2;

            gf_draw_begin(c);
            gf_context_set_alpha(c, &alpha);
            gf_context_set_fgcolor(c, r->color | 0xff000000);
            x = hglRound(q->x + r->x);
            y = hglRound(q->y + r->y);
            x2 = x + q->sw - 1;
            y2 = y + q->sh - 1;
            gf_draw_rect(c, x, y, x2, y2);
            gf_draw_end(c);
        } else {
            int x, y;

            if (format == 3)
                hglTextureFill(r, q->texture, q->sx, q->sy, q->sx + q->sw - 1, q->sy + q->sh - 1, r->color);
            gf_draw_begin(c);
            alpha.mode = r->mode == 0 ? 0x50102 : 0x50702;
            gf_context_set_alpha(c, &alpha);
            x = hglRound(q->x + r->x);
            y = hglRound(q->y + r->y);
            gf_draw_blit2(c, q->texture->surf, 0, q->sx, q->sy, q->sx + q->sw - 1, q->sy + q->sh - 1, x, y);
            gf_draw_end(c);
        }
    }
}

void hglBeginCopy(HGLRenderer *r)
{
    r->enabled = 0;
}

void hglEndCopy(HGLRenderer *r)
{
    r->enabled = 1;
}

void hglBeginStencil(HGLRenderer *r)
{
    r->enabled = 0;
}

void hglResetStencil(HGLRenderer *r)
{
    r->enabled = 1;
}

int hglMeshSetColors(HGLRenderer *r, HGLMesh *m, const void *colors)
{
    return 1;
}

int hglGetTextureMemory(HGLRenderer *r)
{
    return r->texMemory;
}

int hglHasError(HGLRenderer *r)
{
    return 0;
}

static void *hglFunctions[] = {
    hglRendererCreate,
    hglRendererDestroy,
    hglSetViewport,
    hglSetScissor,
    hglSetColor,
    hglSetTransform,
    hglClear,
    hglReadPixels,
    hglSetStencilTest,
    hglTextureCreate,
    hglTextureDestroy,
    hglTextureUpload,
    hglMeshCreate,
    hglMeshSetColors,
    hglMeshDestroy,
    hglDrawMesh,
    hglGetMaxTextureSize,
    hglBeginCopy,
    hglEndCopy,
    hglBeginStencil,
    hglResetStencil,
    hglGetTextureMemory,
    hglHasError,
};

void *hglGetFunctions(void)
{
    return hglFunctions;
}
