#include <string.h>
#include "a2dg.h"

typedef struct A2DGPathObject {
    void *ctx;
    int unk04;
    int unk08;
    VGPath path;
    int mutable;
    unsigned short *offsets;
    int capacity;
    int numSegments;
} A2DGPathObject;

static const int coordCount[13] = { 0, 2, 2, 1, 1, 4, 6, 2, 4, 5, 5, 5, 5 };

void A2DGPath_destroy(A2DGPathObject *p);
static const unsigned short ellipseCounts[4];
static const unsigned short rectangleCounts[5];
static const unsigned short roundedRectangleCounts[10];
static const unsigned short lineCounts[2];

A2DGPathObject *A2DGPath_create(int segments, int coords, void *ctx)
{
    A2DGPathObject *p = hgAllocChecked(ctx, sizeof(A2DGPathObject), 0, 0, 0);

    if (p == 0)
        return 0;
    if (!hgObjectCreate(p, 4, 2, (void (*)(void *))A2DGPath_destroy, ctx)) {
        hgFree(ctx, p);
        return 0;
    }
    p->unk08 = 0;
    p->path = 0;
    p->mutable = 1;
    p->numSegments = 0;
    p->offsets = 0;
    p->capacity = segments;
    p->path = vgCreatePath(0, 3, 1.0f, 0.0f, segments < 0 ? 0 : segments, coords < 0 ? 0 : coords, 0xfff);
    if (p->path == 0) {
        hgObjectAbort(p);
        hgOutOfMemory(ctx);
        return 0;
    }
    if (segments > 0) {
        p->offsets = hgAllocChecked(ctx, segments * 2, 0, 0, 0);
        if (p->offsets == 0) {
            hgObjectAbort(p);
            hgError(ctx, 3, 0);
            return 0;
        }
        p->offsets[0] = 0;
    }
    return p;
}

void A2DGPath_destroy(A2DGPathObject *p)
{
    void *ctx = p->ctx;

    if (p->path != 0)
        vgDestroyPath(p->path);
    if (p->offsets != 0)
        hgFree(ctx, p->offsets);
    hgObjectDone(p);
    hgFree(ctx, p);
}

int A2DGPath_getNumSegments(A2DGPathObject *p)
{
    return p->numSegments;
}

int A2DGPath_getNumCoordinates(A2DGPathObject *p)
{
    return vgGetParameteri(p->path, VG_PATH_NUM_COORDS);
}

void A2DGPath_modifyData(A2DGPathObject *p, int start, int n, HGJArray *a, int off)
{
    void *ctx = p->ctx;
    int end = start + n;
    int len;
    int count;
    float *data;

    if (a == 0) {
        hgError(ctx, 1, "Null array");
        return;
    }
    len = hgjArrayLength(a);
    if (n <= 0 || start < 0 || end > p->numSegments) {
        hgError(ctx, 2, "Invalid commands specified");
        return;
    }
    count = p->offsets[end - 1] - p->offsets[start];
    if (off < 0 || len - off < count) {
        hgError(ctx, 5, "Invalid coordinate array");
        return;
    }
    if (!p->mutable) {
        hgError(ctx, 4, "Immutable path");
        return;
    }
    data = hgjArrayFloats(a, off, count);
    if (data == 0) {
        hgError(ctx, 3, 0);
        return;
    }
    vgModifyPathCoords(p->path, start, n, data);
    hgjArrayRelease(a);
}

static __inline__ int a2dgMask(int c)
{
    return -c;
}

void A2DGPath_appendData(A2DGPathObject *p, HGJArray *cmds, HGJArray *coords)
{
    void *ctx = p->ctx;
    int total = 0;
    int ok = 1;
    int n;
    int ncoords;
    int newSegments;
    unsigned char *segs;
    unsigned char *src;
    float *data;
    int i;
    int k;

    if (cmds == 0 || coords == 0) {
        hgError(ctx, 1, "Null array");
        return;
    }
    n = hgjArrayLength(cmds);
    ncoords = hgjArrayLength(coords);
    newSegments = p->numSegments + n;
    if (!p->mutable) {
        hgError(ctx, 4, "Immutable path");
        return;
    }
    if (n == 0)
        return;
    if (p->capacity < newSegments) {
        unsigned short *o = hgRealloc(ctx, p->offsets, newSegments * 2);

        if (o != 0) {
            p->offsets = o;
            p->capacity = newSegments;
        } else {
            hgError(ctx, 3, 0);
            return;
        }
    }
    segs = hgTempAlloc(ctx, n);
    if (segs == 0) {
        hgError(ctx, 3, 0);
        return;
    }
    src = hgjArrayBytes(cmds, 0, n);
    if (src == 0) {
        hgTempFree(ctx, segs);
        hgError(ctx, 3, 0);
        return;
    }
    memcpy(segs, src, n);
    hgjArrayRelease(cmds);
    for (i = 0, k = p->numSegments + 1; i < n; i++, k++) {
        unsigned char c = segs[i] >> 1;

        if (c > 12) {
            ok = 0;
            break;
        }
        if (k < newSegments)
            p->offsets[k] = p->offsets[k - 1] + coordCount[c];
        total += coordCount[c];
        if (c >= 9 && c <= 12) {
            switch (c) {
            case 9:
                c = 10;
                break;
            case 10:
                c = 9;
                break;
            case 11:
                c = 12;
                break;
            case 12:
                c = 11;
                break;
            }
            segs[i] = (c << 1) | (segs[i] & 1);
        }
    }
    ok &= a2dgMask(ncoords >= total);
    if (!ok) {
        hgTempFree(ctx, segs);
        hgError(ctx, 2, "Invalid path data");
        return;
    }
    data = hgjArrayFloats(coords, 0, total);
    if (data == 0) {
        hgTempFree(ctx, segs);
        hgError(ctx, 3, 0);
        return;
    }
    vgAppendPathData(p->path, n, segs, data);
    p->numSegments = newSegments;
    hgTempFree(ctx, segs);
    hgjArrayRelease(coords);
}

void A2DGPath_clear(A2DGPathObject *p)
{
    vgClearPath(p->path, 0xfff);
    p->mutable = 1;
    p->numSegments = 0;
}

void A2DGPath_getBoundingBox(A2DGPathObject *p, HGJArray *a)
{
    void *ctx = p->ctx;
    float *b;

    if (a == 0) {
        hgError(ctx, 1, "Null array");
        return;
    }
    if (hgjArrayLength(a) < 4) {
        hgError(ctx, 5, "Array too small");
        return;
    }
    b = hgjArrayFloatsRW2(a, 0, 4);
    vgPathBounds(p->path, b, b + 1, b + 2, b + 3);
    hgjArrayRelease(a);
}

float A2DGPath_getLength(A2DGPathObject *p)
{
    if (p->numSegments > 0)
        return vgPathLength(p->path, 0, p->numSegments);
    return 0.0f;
}

void A2DGPath_getPointAndTangentOnPath(A2DGPathObject *p, float distance, HGJArray *point, HGJArray *tangent)
{
    void *ctx = p->ctx;
    float *xy = 0;
    float *t = 0;
    int ok = 1;

    if (p->numSegments == 0) {
        hgError(ctx, 4, "Empty path");
        return;
    }
    if (point != 0) {
        if (hgjArrayLength(point) < 2)
            ok = 0;
        else
            xy = hgjArrayFloatsRW2(point, 0, 2);
    }
    if (tangent != 0) {
        if (hgjArrayLength(tangent) < 2)
            ok = 0;
        else
            t = hgjArrayFloatsRW2(tangent, 0, 2);
    }
    if (!ok) {
        hgError(ctx, 2, "Invalid array");
        return;
    }
    vgPointAlongPath(p->path, 0, p->numSegments, distance, xy, xy ? xy + 1 : 0, t, t ? t + 1 : 0);
    if (xy != 0)
        hgjArrayRelease(point);
    if (t != 0)
        hgjArrayRelease(tangent);
}

void A2DGPath_setImmutable(A2DGPathObject *p)
{
    vgRemovePathCapabilities(p->path, 0x56);
    p->mutable = 0;
}

int A2DGPath_isMutable(A2DGPathObject *p)
{
    return p->mutable;
}

static int A2DGPath_addSegments(A2DGPathObject *p, int n, const unsigned short *counts)
{
    void *ctx = p->ctx;
    int total = p->numSegments + n;
    unsigned short off = 0;
    int i;

    if (p->capacity < total) {
        unsigned short *o = hgRealloc(ctx, p->offsets, total * 2);

        if (o != 0) {
            p->offsets = o;
            p->capacity = total;
        } else {
            hgError(ctx, 3, 0);
            return 0;
        }
    }
    if (p->numSegments > 0)
        off = p->offsets[p->numSegments - 1];
    for (i = 0; i < n; i++) {
        off += counts[i];
        p->offsets[p->numSegments + i] = off;
    }
    p->numSegments = total;
    return 1;
}

void A2DGPath_appendEllipse(A2DGPathObject *p, float cx, float cy, float width, float height)
{
    void *ctx = p->ctx;

    if (!p->mutable) {
        hgError(ctx, 4, "Immutable path");
        return;
    }
    if (!(width > 0.0f && height > 0.0f)) {
        hgError(ctx, 2, "Invalid ellipse dimensions");
        return;
    }
    if (!A2DGPath_addSegments(p, 4, ellipseCounts)) {
        hgError(ctx, 3, 0);
        return;
    }
    vguEllipse(p->path, cx, cy, width, height);
}

void A2DGPath_appendRectangle(A2DGPathObject *p, float x, float y, float width, float height)
{
    void *ctx = p->ctx;

    if (!p->mutable) {
        hgError(ctx, 4, "Immutable path");
        return;
    }
    if (!(width > 0.0f && height > 0.0f)) {
        hgError(ctx, 2, "Invalid rectangle dimensions");
        return;
    }
    if (!A2DGPath_addSegments(p, 5, rectangleCounts)) {
        hgError(ctx, 3, 0);
        return;
    }
    vguRect(p->path, x, y, width, height);
}

void A2DGPath_appendRoundedRectangle(A2DGPathObject *p, float x, float y, float width, float height,
    float arcWidth, float arcHeight)
{
    void *ctx = p->ctx;

    if (!p->mutable) {
        hgError(ctx, 4, "Immutable path");
        return;
    }
    if (!(width > 0.0f && height > 0.0f && arcWidth > 0.0f && arcHeight > 0.0f)) {
        hgError(ctx, 2, "Invalid rectangle dimensions");
        return;
    }
    if (!A2DGPath_addSegments(p, 10, roundedRectangleCounts)) {
        hgError(ctx, 3, 0);
        return;
    }
    vguRoundRect(p->path, x, y, width, height, arcWidth, arcHeight);
}

void A2DGPath_appendLine(A2DGPathObject *p, float x0, float y0, float x1, float y1)
{
    void *ctx = p->ctx;

    if (!p->mutable) {
        hgError(ctx, 4, "Immutable path");
        return;
    }
    if (!A2DGPath_addSegments(p, 2, lineCounts)) {
        hgError(ctx, 3, 0);
        return;
    }
    vguLine(p->path, x0, y0, x1, y1);
}

void A2DGPath_appendPolygon(A2DGPathObject *p, HGJArray *a, int closed)
{
    void *ctx = p->ctx;
    unsigned short off = 0;
    int len;
    int n;
    int segments;
    int total;
    float *points;
    int i;

    if (!p->mutable) {
        hgError(ctx, 4, "Immutable path");
        return;
    }
    if (a == 0) {
        hgError(ctx, 1, "Null array");
        return;
    }
    len = hgjArrayLength(a);
    n = len >> 1;
    segments = n + (closed != 0);
    total = p->numSegments + segments;
    if (len & 1) {
        hgError(ctx, 2, "Invalid array size");
        return;
    }
    if (p->capacity < total) {
        unsigned short *o = hgRealloc(ctx, p->offsets, total * 2);

        if (o != 0) {
            p->offsets = o;
            p->capacity = total;
        } else {
            hgError(ctx, 3, 0);
            return;
        }
    }
    points = hgjArrayFloats(a, 0, len);
    if (points == 0) {
        hgError(ctx, 3, 0);
        return;
    }
    if (p->numSegments > 0)
        off = p->offsets[p->numSegments - 1];
    for (i = 0; i < segments; i++) {
        p->offsets[p->numSegments + i] = off;
        off += 2;
    }
    p->numSegments = total;
    vguPolygon(p->path, points, n, closed);
    hgjArrayRelease(a);
}

static const unsigned short ellipseCounts[4] = { 0, 2, 7, 12 };
static const unsigned short rectangleCounts[5] = { 0, 2, 3, 4, 5 };
static const unsigned short roundedRectangleCounts[10] = { 0, 2, 3, 8, 9, 14, 15, 20, 21, 26 };
static const unsigned short lineCounts[2] = { 0, 2 };
