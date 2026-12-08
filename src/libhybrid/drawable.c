#include "hwg.h"

typedef struct HWGFontMetrics {
    int unk00[10];
    int ascent;
} HWGFontMetrics;

typedef struct HWGTextElementBase {
    HWGDrawable base;
    int unk74[4];
    HWGFontMetrics *font;
} HWGTextElementBase;

typedef struct HWGCompositeBase {
    HWGDrawable base;
    HWGDrawable *mask;
    struct {
        HWGDrawable *drawable;
        int z;
    } *entries;
    int count;
} HWGCompositeBase;

extern int hgFloatClean(int x) __asm__("FUN_00042ea8");
extern int hgUnitToByte(int x) __asm__("FUN_0004229c");
extern int hgFloor(int x) __asm__("FUN_0004306c");
extern int *hgjArrayIntsRW(HGJArray *a, int i, int n);
extern float *hgjArrayFloatsRW(HGJArray *a, int i, int n);
extern void HWGComposite_render(HWGDrawable *c, HWGRenderState *s);

static __inline__ float hwgClean(float x)
{
    HGFloat u;
    float f;

    u.f = x;
    u.i = hgFloatClean(u.i);
    f = u.f;
    return f;
}

static __inline__ int hwgUnitToByte(float x)
{
    HGFloat u;

    u.f = x;
    return hgUnitToByte(u.i);
}

static int HWGDrawable_getFadeWidth(HWGDrawable *d)
{
    int w;

    if (hwgHasFlag(d->flags, 0x1000)) {
        int e;

        w = d->width;
        e = d->fadeStart + d->fadeLength;
        if (e < w)
            w = e;
    } else
        w = d->width;
    return w;
}

int HWGDrawable_isVisible(HWGDrawable *d)
{
    return 1;
}

void HWGDrawable_init(HWGDrawable *d, HWGContextImpl *c)
{
    d->refs = 0;
    c->refs++;
    d->x = 0;
    d->y = 0;
    d->width = 0;
    d->height = 0;
    d->scaleX = 1.0f;
    d->scaleY = 1.0f;
    d->rotation = 0.0f;
    d->rotX = 0;
    d->rotY = 0;
    d->context = c;
    d->opacity = 1.0f;
    d->flags = 0x100;
    d->mesh = 0;
    d->color = -1;
    d->fadeStart = 0;
    d->fadeLength = 64;
    d->shadowColor = 0xff000000;
    d->shadowIntensity = 1.0f;
    d->shadowDx = 0.0f;
    d->shadowDy = 0.0f;
    d->shadowImage = 0;
    d->shadowMesh = 0;
    d->unk64 = 0;
    d->fadeImage = 0;
    d->fadeMesh = 0;
    d->unk70 = 0;
}

void HWGDrawable_releaseEffects(HWGDrawable *d);

void HWGDrawable_done(HWGDrawable *d)
{
    void *r = HWGContextImpl_getRenderer(d->context);

    HWGDrawable_releaseEffects(d);
    if (d->mesh != 0) {
        d->context->funcs->meshDestroy(r, d->mesh);
        d->mesh = 0;
    }
    d->context->refs--;
}

void HWGDrawable_releaseEffects(HWGDrawable *d)
{
    void *r = HWGContextImpl_getRenderer(d->context);

    if (d->fadeImage != 0) {
        hgPoolFree(d->context->pool, d->fadeImage);
        d->fadeImage = 0;
    }
    if (d->shadowImage != 0) {
        hgPoolFree(d->context->pool, d->shadowImage);
        d->shadowImage = 0;
    }
    if (d->fadeMesh != 0) {
        d->context->funcs->meshDestroy(r, d->fadeMesh);
        d->fadeMesh = 0;
    }
    if (d->shadowMesh != 0) {
        d->context->funcs->meshDestroy(r, d->shadowMesh);
        d->shadowMesh = 0;
    }
}

void HWGDrawable_setPosition(HWGDrawable *d, int x, int y)
{
    d->x = x;
    d->y = y;
    d->flags |= 0x100;
}

void HWGDrawable_getPosition(HWGDrawable *d, HGJArray *a)
{
    void *ctx = d->ctx;
    int *p;

    if (a == 0) {
        hgError(ctx, 1, 0);
        return;
    }
    p = hgjArrayIntsRW(a, 0, 2);
    p[0] = d->x;
    p[1] = d->y;
    hgjArrayRelease(a);
}

void HWGDrawable_setScale(HWGDrawable *d, float sx, float sy)
{
    if ((d->flags & 7) == 4) {
        hgError(d->context->ctx, 6, "Scaling a TextElement is not allowed.");
        return;
    }
    d->scaleX = sx;
    d->scaleY = sy;
    d->flags |= 0x100;
}

void HWGDrawable_getScale(HWGDrawable *d, HGJArray *a)
{
    void *ctx = d->ctx;
    register float *p __asm__("r10");

    if (a == 0) {
        hgError(ctx, 1, 0);
        return;
    }
    p = hgjArrayFloatsRW(a, 0, 2);
    *p = hwgClean(d->scaleX);
    p++;
    *p = hwgClean(d->scaleY);
    hgjArrayRelease(a);
}

void HWGDrawable_setRotation(HWGDrawable *d, float angle, int x, int y)
{
    if ((d->flags & 7) == 4) {
        hgError(d->context->ctx, 6, "Rotating a TextElement is not allowed.");
        return;
    }
    d->rotation = hwgClean(angle);
    d->rotX = x;
    d->rotY = y;
    d->flags |= 0x100;
}

float HWGDrawable_getRotationParams(HWGDrawable *d, HGJArray *a)
{
    void *ctx = d->ctx;
    int *p;

    if (a == 0) {
        hgError(ctx, 1, 0);
        return 0.0f;
    }
    p = hgjArrayIntsRW(a, 0, 2);
    p[0] = d->rotX;
    p[1] = d->rotY;
    hgjArrayRelease(a);
    return d->rotation;
}

static __inline__ float hwgClamp(float a, float lo, float hi)
{
    if (a < lo)
        return lo;
    if (a > hi)
        return hi;
    return a;
}

static __inline__ void hwgSetOpacity(HWGDrawable *d, float a)
{
    d->opacity = hwgClamp(a, 0.0f, 1.0f);
    d->flags |= 0x100;
}

void HWGDrawable_setOpacity(HWGDrawable *d, float a)
{
    register HWGDrawable *e __asm__("r3") = d;

    hwgSetOpacity(e, a);
}

float HWGDrawable_getOpacity(HWGDrawable *d)
{
    return d->opacity;
}

void HWGDrawable_commit(HWGDrawable *d)
{
    unsigned f = d->flags;
    int i;

    d->flags = f & ~0x120;
    if (f & 1) {
        HWGCompositeBase *c = (HWGCompositeBase *)d;

        for (i = 0; i < c->count; i++)
            HWGDrawable_commit(c->entries[i].drawable);
        if (c->mask != 0)
            HWGDrawable_commit(c->mask);
    }
}

void HWGDrawable_getSize(HWGDrawable *d, float *w, float *h)
{
    if (d->flags & 4) {
        *w = ((int *)d)[31];
        *h = ((int *)d)[32];
    } else
        *w = *h = 0.0f;
}

static __inline__ int hwgIsNegative(int x)
{
    int z = 0;

    __asm__ ("" : "+r" (z));
    return z > x;
}

static __inline__ int hwgPositiveMask(int x)
{
    int n = !hwgIsNegative(x);

    return -n;
}

void HWGDrawable_intersect(int *a, const int *b)
{
    int e = a[2];
    int bw;
    int s;
    int x;

    if (e >= 0 && (bw = b[2]) >= 0 && a[3] >= 0 && b[3] >= 0) {
        e += a[0];
        if (b[0] + bw < e)
            e = b[0] + bw;
        x = a[0];
        if (b[0] > x)
            x = b[0];
        a[0] = x;
        e -= x;
        e &= hwgPositiveMask(e);
        a[2] = e;
        s = a[1] + a[3];
        if (b[1] + b[3] < s)
            s = b[1] + b[3];
        e = a[1];
        if (b[1] > e)
            e = b[1];
        a[1] = e;
        s -= e;
        e = s;
        e &= hwgPositiveMask(e);
        a[3] = e;
    } else {
        a[0] = 0;
        a[1] = 0;
        a[2] = 0;
        a[3] = 0;
    }
}

void HWGDrawable_drawSelf(HWGDrawable *d, float opacity, float x, float y)
{
    register float z __asm__("fr15");
    HWGContextImpl *c;
    void *r;
    HWGRenderState s;

    __asm__ ("" : "=f" (z));
    c = d->context;
    r = HWGContextImpl_getRenderer(c);
    if (d->mesh != 0) {
        unsigned color, argb;

        if (d->flags & 4)
            y += ((HWGTextElementBase *)d)->font->ascent;
        color = -1;
        __asm__ ("" : "+r" (color));
        __asm__ ("" : "+r" (color));
        if (opacity < 1.0f) {
            float f = hgByteToFloat(color >> 24);
            unsigned t;

            color &= 0xffffff;
            t = hwgUnitToByte(f * opacity);
            argb = t;
            argb = (argb << 24) | color;
        } else
            argb = -1;
        c->funcs->setColor(r, argb);
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        c->funcs->setTransform(r, x, y, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
        c->funcs->drawMesh(r, d->mesh, 0, 0);
    } else if (d->flags & 1) {
        int w = d->width;
        int h = d->height;

        s.x = 0;
        s.y = 0;
        s.w = w;
        s.h = h;
        s.flags = 0;
        s.tx = x;
        s.ty = y;
        s.opacity = opacity;
        HWGComposite_render(d, &s);
    }
    __asm__ ("" : : "f" (z));
}

static __inline__ int hwgMin(int a, int b)
{
    if (b < a)
        a = b;
    return a;
}

static __inline__ int hwgLess(int a, int b)
{
    return a < b;
}

static __inline__ int hwgNotLess(int a, int b)
{
    return a >= b;
}

void HWGDrawable_fadeStops(HWGDrawable *d, float *s, int *n)
{
    int start = d->fadeStart;
    int end = start + d->fadeLength;
    int w = HWGDrawable_getFadeWidth(d);
    int k;

    if (hwgHasFlag(d->flags, 0x1000) && end > 0 && !hwgNotLess(start, w)) {
        k = !hwgLess(0, start);
        k = 2 - k;
        s[0] = 0.0f;
        if (k == 1)
            s[1] = hwgMin(w, end);
        else {
            s[1] = s[2] = d->fadeStart;
            s[3] = hwgMin(w, end);
        }
    } else {
        k = 1;
        s[0] = 0.0f;
        s[1] = w;
    }
    *n = k;
}

float HWGDrawable_fadeAlpha(HWGDrawable *d, int x)
{
    int start = d->fadeStart;
    int end = start + d->fadeLength;
    float r;

    __asm__ ("" : : "r" (x));
    if (start > x)
        r = 1.0f;
    else if (end <= x)
        r = 0.0f;
    else {
        register int len __asm__("r3");

        r = 1.0f;
        if ((len = d->fadeLength) != 0) {
            int s = start;

            __asm__ ("" : "+r" (s));
            r = 1.0f - (float)(x - s) / (float)len;
        }
    }
    return r;
}

static __inline__ float hwgFloor(float x)
{
    HGFloat u;
    float f;

    u.f = x;
    u.i = hgFloor(u.i);
    f = u.f;
    return f;
}

static __inline__ unsigned hwgColorAlpha(unsigned c, float a)
{
    return hwgUnitToByte(hgByteToFloat(c >> 24) * a) << 24 | (c & 0xffffff);
}

static __inline__ unsigned hwgFadeColor(unsigned c, float a)
{
    if (!(a < 1.0f))
        return c;
    return hwgColorAlpha(c, a);
}

static __inline__ unsigned hwgPremultiply(unsigned c)
{
    float a = hgByteToFloat(c >> 24);
    float r, g, b;

    if (a == 0.0f)
        return 0;
    if (a == 1.0f)
        return c;
    r = a * hgByteToFloat((c >> 16) & 0xff);
    g = a * hgByteToFloat((c >> 8) & 0xff);
    b = a * hgByteToFloat(c & 0xff);
    return (c & 0xff000000) | hwgUnitToByte(r) << 16 | hwgUnitToByte(g) << 8 | hwgUnitToByte(b);
}

static __inline__ unsigned hwgSwapRB(unsigned c)
{
    float r = hgByteToFloat((c >> 16) & 0xff);
    float b = hgByteToFloat(c & 0xff);

    c &= 0xff00ff00;
    c |= hwgUnitToByte(r);
    c |= hwgUnitToByte(b) << 16;
    return c;
}

void HWGDrawable_updateShadow(HWGDrawable *d, void *mesh, unsigned *cache, unsigned color, int premultiply)
{
    void *r = HWGContextImpl_getRenderer(d->context);
    int start = d->fadeStart;
    int end = start + d->fadeLength;
    float s[4];
    unsigned colors[8];
    int n, i;
    unsigned c, t;
    float a, f;

    if (hwgHasFlag(d->flags, 0x1000) && end > 0 && start < d->width) {
        if (*cache == color)
            return;
        HWGDrawable_fadeStops(d, s, &n);
        for (i = 0; i < n; i++) {
            a = HWGDrawable_fadeAlpha(d, (int)hwgFloor(s[i * 2]));
            c = hwgFadeColor(color, a);
            if (premultiply)
                c = hwgPremultiply(c);
            colors[i * 4] = colors[i * 4 + 2] = hwgSwapRB(c);
            c = color;
            a = HWGDrawable_fadeAlpha(d, (int)hwgFloor(s[i * 2 + 1]));
            if (!(a < 1.0f))
                t = color;
            else {
                f = hgByteToFloat(color >> 24);
                c &= 0xffffff;
                t = hwgUnitToByte(f * a);
                t = (t << 24) | c;
            }
            c = t;
            if (premultiply)
                c = hwgPremultiply(c);
            colors[i * 4 + 1] = colors[i * 4 + 3] = hwgSwapRB(c);
        }
        d->context->funcs->meshSetColors(r, mesh, colors);
        *cache = color;
        return;
    }
    if (mesh != 0)
        d->context->funcs->meshSetColors(r, mesh, 0);
    if (hwgHasFlag(d->flags, 0x1000) && end <= 0)
        d->context->funcs->setColor(r, 0);
    else {
        d->context->funcs->setColor(r, premultiply ? hwgPremultiply(color) : color);
    }
    *cache = 0;
}

static __inline__ int hwgSame(int a, int b)
{
    return a == b;
}

void HWGDrawable_updateFade(HWGDrawable *d)
{
    HGLQuad q[2];
    float s[4];
    int n;
    int ox, oy, sx, sy;
    void *r;
    int i;

    r = HWGContextImpl_getRenderer(d->context);
    if (d->fadeMesh != 0 && d->fadeImage == 0) {
        d->context->funcs->meshDestroy(r, d->fadeMesh);
        d->fadeMesh = 0;
    }
    if (d->shadowMesh != 0 && d->shadowImage == 0) {
        d->context->funcs->meshDestroy(r, d->shadowMesh);
        d->shadowMesh = 0;
    }
    if (hwgSame(d->fadeImage != 0, d->fadeMesh == 0) || hwgSame(d->shadowImage != 0, d->shadowMesh == 0)) {
        int k;

        HWGDrawable_fadeStops(d, s, &n);
        for (k = 0; k < n; k++) {
            q[k].x = s[k * 2];
            q[k].y = 0.0f;
            q[k].w = s[k * 2 + 1] - s[k * 2];
            q[k].h = d->height;
        }
        if (d->fadeMesh == 0 && d->fadeImage != 0) {
            hgPoolOffset(d->fadeImage, &ox, &oy);
            for (i = 0; i < n; i++) {
                q[i].texture = hgPoolTexture(d->fadeImage);
                q[i].sx = (int)q[i].x + ox;
                q[i].sy = (int)q[i].y + oy;
                q[i].sw = (int)q[i].w;
                q[i].sh = (int)q[i].h;
            }
            d->fadeMesh = d->context->funcs->meshCreate(r, q, n);
            d->unk70 = 0;
        }
        if (d->shadowMesh == 0 && d->shadowImage != 0) {
            for (i = 0; i < n; i++) {
                hgPoolOffset(d->shadowImage, &sx, &sy);
                q[i].texture = hgPoolTexture(d->shadowImage);
                q[i].sx = (int)(q[i].x * 0.5f) + sx;
                q[i].sy = (int)(q[i].y * 0.5f) + sy;
                q[i].sw = (int)(q[i].w * 0.5f);
                q[i].sh = (int)(q[i].h * 0.5f);
            }
            for (i = 0; i < n; i++) {
                q[i].x -= 4.0f;
                q[i].y -= 4.0f;
                q[i].h += 8.0f;
                q[i].sh += 4;
            }
            q[n - 1].w += 8.0f;
            q[n - 1].sw += 4;
            d->shadowMesh = d->context->funcs->meshCreate(r, q, n);
            d->unk64 = 0;
        }
    }
}

void HWGDrawable_drawShadow(HWGDrawable *d)
{
    HWGContextImpl *c = d->context;
    void *r = HWGContextImpl_getRenderer(c);
    void *tex;
    int x, y;

    if (d->fadeImage == 0) {
        d->fadeImage = hgPoolAlloc(c->pool, HWGDrawable_isVisible(d), HWGDrawable_getFadeWidth(d), d->height);
        if (d->fadeImage == 0) {
            hgOutOfMemory(d->ctx);
            return;
        }
    }
    tex = hgPoolTexture(d->fadeImage);
    hgPoolOffset(d->fadeImage, &x, &y);
    c->funcs->beginCopy(r, tex, x, y, HWGDrawable_getFadeWidth(d), d->height, 1.0f);
    HWGDrawable_drawSelf(d, 1.0f, 0.0f, 0.0f);
    c->funcs->endCopy(r, tex);
}

void HWGDrawable_blurShadow(HWGDrawable *d)
{
    static const float k[18] = {-1.5f, -1.5f, 0.0f, -1.5f, 1.5f, -1.5f, -1.5f, 0.0f, 0.0f, 0.0f, 1.5f, 0.0f, -1.5f, 1.5f, 0.0f, 1.5f, 1.5f, 1.5f};
    HWGContextImpl *c = d->context;
    void *r = HWGContextImpl_getRenderer(c);
    int w = (int)(HWGDrawable_getFadeWidth(d) * 0.5f + 4.0f);
    int h = (int)(d->height * 0.5f + 4.0f);
    int x, y;
    int n, i;
    float a;

    if (d->shadowImage == 0) {
        d->shadowImage = hgPoolAlloc(c->pool, 3, w, h);
        if (d->shadowImage == 0) {
            hgOutOfMemory(d->ctx);
            return;
        }
    }
    hgPoolOffset(d->shadowImage, &x, &y);
    c->funcs->beginCopy(r, hgPoolTexture(d->shadowImage), x, y, w, h, 0.5f);
    n = 9;
    __asm__ ("" : "+r" (n));
    a = d->shadowIntensity / n;
    for (i = 0; i < n; i++)
        HWGDrawable_drawSelf(d, a, k[i * 2] + 4.0f, k[i * 2 + 1] + 4.0f);
    c->funcs->endCopy(r, hgPoolTexture(d->shadowImage));
}

extern int HWGComposite_validate(HWGDrawable *d);
extern int HWGBitmap_update(HWGDrawable *d);
extern int HWGTextElement_validate(HWGDrawable *d);

int HWGDrawable_validate(HWGDrawable *d)
{
    int dirty = 1;
    void *ctx = d->ctx;
    int f;

    if (hwgHasFlag(d->flags, 0x20))
        return hwgHasFlag(d->flags, 0x100);
    d->flags |= 0x20;
    switch (d->flags & 7u) {
    case 1:
        dirty = HWGComposite_validate(d);
        break;
    case 2:
        dirty = HWGBitmap_update(d);
        break;
    case 4:
        dirty = HWGTextElement_validate(d);
        break;
    }
    if (hgHasError(ctx))
        return 0;
    f = 0x200;
    if (hwgHasFlag(d->flags, f)) {
        HWGDrawable_releaseEffects(d);
        hwgSetFlag(d, f, 0);
    }
    if (hwgHasFlag(d->flags, 0x800) || hwgHasFlag(d->flags, 0x1000)) {
        if ((d->fadeImage == 0) | (dirty != 0))
            HWGDrawable_drawShadow(d);
    } else {
        if (d->fadeImage != 0) {
            hgPoolFree(d->context->pool, d->fadeImage);
            d->fadeImage = 0;
        }
    }
    if (hwgHasFlag(d->flags, 0x2000)) {
        if (((d->shadowImage == 0) | (dirty != 0)) || hwgHasFlag(d->flags, 0x400)) {
            HWGDrawable_blurShadow(d);
            hwgSetFlag(d, 0x400, 0);
        }
    } else {
        if (d->shadowImage != 0) {
            hgPoolFree(d->context->pool, d->shadowImage);
            d->shadowImage = 0;
        }
    }
    if (hgHasError(ctx))
        return 0;
    HWGDrawable_updateFade(d);
    return hwgHasFlag(d->flags, 0x100) || dirty;
}

static __inline__ void hwgUpdateFade(HWGDrawable *d, unsigned col, int stencil)
{
    HWGDrawable_updateShadow(d, d->fadeMesh, (unsigned *)&d->unk70, col, stencil);
}

void HWGDrawable_render(HWGDrawable *d, HWGRenderState *s)
{
    static const float k[18] = {-2.25f, -2.25f, 0.0f, -2.25f, 2.25f, -2.25f, -2.25f, 0.0f, 0.0f, 0.0f, 2.25f, 0.0f, -2.25f, 2.25f, 0.0f, 2.25f, 2.25f, 2.25f};
    HWGContextImpl *c = d->context;
    void *r = HWGContextImpl_getRenderer(c);
    HWGRenderState st;
    int b[4];
    float ox, oy;
    HWGDrawable *m;
    HWGRenderState *p;
    unsigned col;
    register unsigned t __asm__("r7");
    float o, f, sx, sy, cx, cy;
    int i, n;

    st = *s;
    p = &st;
    if (d->flags & 1)
        m = ((HWGCompositeBase *)d)->mask;
    else
        m = 0;
    p->tx += d->x;
    p->ty += d->y;
    p->opacity *= d->opacity;
    if (p->opacity == 0.0f || p->w <= 0 || p->h <= 0)
        return;
    HWGDrawable_getSize(d, &ox, &oy);
    if (m != 0) {
        if (!(p->flags & 1)) {
            c->funcs->setScissor(r, p->x, p->y, p->w, p->h);
            p->flags |= 1;
        }
        c->funcs->beginStencil(r);
        c->funcs->setColor(r, -1);
        c->funcs->setTransform(r, p->tx + m->x, p->ty + m->y, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
        c->funcs->clear(r, 0);
        c->funcs->drawMesh(r, m->mesh, 0, 0);
        c->funcs->resetStencil(r);
        c->funcs->setStencilTest(r, 1);
    }
    if (d->shadowMesh != 0) {
        col = d->shadowColor;
        o = p->opacity;
        if (!(o < 1.0f))
            t = col;
        else {
            f = hgByteToFloat(col >> 24);
            col &= 0xffffff;
            t = hwgUnitToByte(f * o);
            t = t << 24 | col;
        }
        col = t;
        sx = p->tx + ox + d->shadowDx;
        sy = p->ty + oy + d->shadowDy;
        if (d->flags & 4)
            sy -= ((HWGTextElementBase *)d)->font->ascent;
        if (!(p->flags & 1)) {
            c->funcs->setScissor(r, p->x, p->y, p->w, p->h);
            p->flags |= 1;
        }
        HWGDrawable_updateShadow(d, d->shadowMesh, (unsigned *)&d->unk64, col, 0);
        n = 9;
        i = 0;
        __asm__ ("" : "+r" (i));
        for (; i < n; i++) {
            float cx = d->rotX, cy = d->rotY;

            c->funcs->setTransform(r, sx + k[i * 2], sy + k[i * 2 + 1], d->scaleX, d->scaleY, d->rotation, cx, cy);
            c->funcs->drawMesh(r, d->shadowMesh, 0, 1);
        }
    }
    if (d->fadeMesh != 0 || d->mesh != 0) {
        void *mesh;
        int stencil, smooth;

        mesh = d->fadeMesh;
        if (mesh == 0)
            mesh = d->mesh;
        stencil = 0;
        if (d->fadeMesh != 0 && HWGDrawable_isVisible(d) == 1)
            stencil = 1;
        col = d->color;
        o = p->opacity;
        if (!(o < 1.0f))
            t = col;
        else {
            f = hgByteToFloat(col >> 24);
            col &= 0xffffff;
            t = hwgUnitToByte(f * o);
            t = t << 24 | col;
        }
        col = t;
        if ((d->flags & 4) && d->fadeMesh != 0)
            oy -= ((HWGTextElementBase *)d)->font->ascent;
        if (!(p->flags & 1)) {
            c->funcs->setScissor(r, p->x, p->y, p->w, p->h);
            p->flags |= 1;
        }
        hwgUpdateFade(d, col, stencil);
        cx = d->rotX;
        cy = d->rotY;
        c->funcs->setTransform(r, p->tx + ox, p->ty + oy, d->scaleX, d->scaleY, d->rotation, cx, cy);
        smooth = 0;
        if (d->scaleX != 1.0f || d->scaleY != 1.0f || d->rotation != 0.0f)
            smooth = 1;
        c->funcs->drawMesh(r, mesh, stencil, smooth);
    } else if (d->flags & 1) {
        b[0] = (int)p->tx;
        b[1] = (int)p->ty;
        b[2] = d->width;
        b[3] = d->height;
        HWGDrawable_intersect(&p->x, b);
        p->flags &= ~1;
        HWGComposite_render(d, p);
        s->flags &= ~1;
    }
    if (m != 0)
        c->funcs->setStencilTest(r, 0);
}

void HWGDrawable_setShadowColor(HWGDrawable *d, unsigned c)
{
    if (d->shadowColor != c) {
        d->shadowColor = c;
        if (hwgHasFlag(d->flags, 0x2000))
            d->flags |= 0x100;
    }
}

unsigned HWGDrawable_getShadowColor(HWGDrawable *d)
{
    return d->shadowColor;
}

void HWGDrawable_setShadowIntensity(HWGDrawable *d, float a)
{
    float v = hwgClamp(a, 0.0f, 1.0f);

    if (d->shadowIntensity != v) {
        d->shadowIntensity = v;
        if (hwgHasFlag(d->flags, 0x2000)) {
            hwgSetFlag(d, 0x400, 1);
            hwgSetFlag(d, 0x100, 1);
        }
    }
}

float HWGDrawable_getShadowIntensity(HWGDrawable *d)
{
    return d->shadowIntensity;
}

void HWGDrawable_setShadowOffset(HWGDrawable *d, float dx, float dy)
{
    if (d->shadowDx != dx || d->shadowDy != dy) {
        d->shadowDx = dx;
        d->shadowDy = dy;
        if (hwgHasFlag(d->flags, 0x2000))
            d->flags |= 0x100;
    }
}

void HWGDrawable_enableShadow(HWGDrawable *d, int on)
{
    int f = 0x2000;

    if (hwgHasFlag(d->flags, f) != on) {
        hwgSetFlag(d, f, on);
        hwgSetFlag(d, 0x100, 1);
    }
}

void HWGDrawable_setFadeOutRamp(HWGDrawable *d, int start, int len)
{
    if (d->fadeStart != start || d->fadeLength != (len & hwgPositiveMask(len))) {
        int l;

        d->fadeStart = start;
        l = len;
        __asm__ ("" : "+r" (l));
        l &= hwgPositiveMask(len);
        d->fadeLength = l;
        if (hwgHasFlag(d->flags, 0x1000)) {
            int f = d->flags | 0x200;

            *(volatile int *)&d->flags = f;
            d->flags = f | 0x100;
        }
    }
}

void HWGDrawable_enableFade(HWGDrawable *d, int on)
{
    int f = 0x1000;

    if (hwgHasFlag(d->flags, f) != on) {
        hwgSetFlag(d, f, on);
        hwgSetFlag(d, 0x200, 1);
        hwgSetFlag(d, 0x100, 1);
    }
}
