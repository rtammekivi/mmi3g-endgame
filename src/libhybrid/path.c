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

void A2DGPath_destroy(A2DGPathObject *p);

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
