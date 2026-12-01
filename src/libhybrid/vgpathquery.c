#include "vgi.h"

float vgPathLength(VGPath path, int start, int n)
{
    float length;
    VGIContext *ctx = vgiGetContext(1);
    VGIPath *p;
    void *cache;
    if (ctx == 0)
        return -1.0f;
    length = -1.0f;
    vgiLock(1);
    if (!vgiIsPath(ctx, path)) {
        vgiSetError(ctx, VG_BAD_HANDLE_ERROR);
        vgiUnlock(1);
        return -1.0f;
    }
    p = vgiPathObject(path);
    if (!(p->caps & 0x80)) {
        vgiSetError(ctx, VG_PATH_CAPABILITY_ERROR);
        vgiUnlock(1);
        return -1.0f;
    }
    if ((start < 0 | n <= 0) || vgiAddSaturate(start, n) > p->numSegments) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        vgiUnlock(1);
        return -1.0f;
    }
    cache = &ctx->pathCache;
    if (!vgiPathLength(p, cache, start, n, &length))
        vgiSetError(ctx, VG_OUT_OF_MEMORY_ERROR);
    vgiUnlock(1);
    return length;
}

void vgPointAlongPath(VGPath path, int start, int n, float distance, float *x, float *y, float *tx, float *ty)
{
    VGIContext *ctx = vgiGetContext(1);
    VGIPath *p;
    float point[2];
    float tangent[2];
    void *cache;
    if (ctx == 0)
        return;
    vgiLock(1);
    if (!vgiIsPath(ctx, path)) {
        vgiSetError(ctx, VG_BAD_HANDLE_ERROR);
        vgiUnlock(1);
        return;
    }
    p = vgiPathObject(path);
    if (((x != 0 & y != 0) && !(p->caps & 0x100)) || ((tx != 0 & ty != 0) && !(p->caps & 0x200))) {
        vgiSetError(ctx, VG_PATH_CAPABILITY_ERROR);
        vgiUnlock(1);
        return;
    }
    if ((start < 0 | n <= 0) || vgiAddSaturate(start, n) > p->numSegments) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        vgiUnlock(1);
        return;
    }
    if (!vgiIsAligned(x, 4) || !vgiIsAligned(y, 4) || !vgiIsAligned(tx, 4) || !vgiIsAligned(ty, 4)) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        vgiUnlock(1);
        return;
    }
    cache = &ctx->pathCache;
    if (!vgiPointAlongPath(p, cache, start, n, distance, point, tangent)) {
        vgiSetError(ctx, VG_OUT_OF_MEMORY_ERROR);
    } else {
        if (x != 0 & y != 0) {
            *x = point[0];
            *y = point[1];
        }
        if (tx != 0 & ty != 0) {
            *tx = tangent[0];
            *ty = tangent[1];
        }
    }
    vgiUnlock(1);
}

void vgPathBounds(VGPath path, float *minX, float *minY, float *width, float *height)
{
    VGIContext *ctx = vgiGetContext(1);
    VGIPath *p;
    float maxY, x0, y0, maxX;
    if (ctx == 0)
        return;
    vgiLock(1);
    if (!vgiIsPath(ctx, path)) {
        vgiSetError(ctx, VG_BAD_HANDLE_ERROR);
        vgiUnlock(1);
        return;
    }
    p = vgiPathObject(path);
    if (!(p->caps & 0x400)) {
        vgiSetError(ctx, VG_PATH_CAPABILITY_ERROR);
        vgiUnlock(1);
        return;
    }
    if ((minX == 0 | minY == 0) || (width == 0 | height == 0)) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        vgiUnlock(1);
        return;
    }
    if (!vgiIsAligned(minX, 4) || !vgiIsAligned(minY, 4) || !vgiIsAligned(width, 4) || !vgiIsAligned(height, 4)) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        vgiUnlock(1);
        return;
    }
    if (!vgiPathBounds(p, &x0, &y0, &maxX, &maxY)) {
        vgiUnlock(1);
        vgiSetError(ctx, VG_OUT_OF_MEMORY_ERROR);
        return;
    }
    vgiUnlock(1);
    *minX = x0;
    *minY = y0;
    *width = maxX - x0;
    *height = maxY - y0;
}
