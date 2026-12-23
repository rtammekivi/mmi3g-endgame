#include "vgi.h"

static __inline__ int vgiIsS32(int t)
{
    return t == 2;
}

extern int vgiPathAppend(VGIPath *p, const unsigned char *segments, int n, const void *data) __asm__("FUN_0003430c");
extern int vgiPathModify(VGIPath *p, int start, int n, const void *data) __asm__("FUN_000344a0");

void vgAppendPathData(VGPath path, int n, const unsigned char *segments, const void *data)
{
    VGIContext *ctx = vgiGetContext(1);
    VGIPath *p;
    int i;
    if (ctx == 0)
        return;
    vgiLock(1);
    if (!vgiIsPath(ctx, path)) {
        vgiSetError(ctx, VG_BAD_HANDLE_ERROR);
        vgiUnlock(1);
        return;
    }
    p = vgiPathObject(path);
    if (!(p->caps & 2)) {
        vgiSetError(ctx, VG_PATH_CAPABILITY_ERROR);
        vgiUnlock(1);
        return;
    }
    if ((n <= 0 | segments == 0) || data == 0) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        vgiUnlock(1);
        return;
    }
    if ((p->datatype == 1 && !vgiIsAligned(data, 2)) || ((vgiIsS32(p->datatype) || p->datatype == 3) && !vgiIsAligned(data, 4))) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        vgiUnlock(1);
        return;
    }
    for (i = 0; i < n; i++) {
        int op = segments[i] & 0x1e;

        if (op > 24) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            vgiUnlock(1);
            return;
        }
        if (op & ~0x1f) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            vgiUnlock(1);
            return;
        }
    }
    if (!vgiPathAppend(p, segments, n, data))
        vgiSetError(ctx, VG_OUT_OF_MEMORY_ERROR);
    vgiUnlock(1);
}

void vgModifyPathCoords(VGPath path, int start, int n, const void *data)
{
    VGIContext *ctx = vgiGetContext(1);
    VGIPath *p;
    if (ctx == 0)
        return;
    vgiLock(1);
    if (!vgiIsPath(ctx, path)) {
        vgiSetError(ctx, VG_BAD_HANDLE_ERROR);
        vgiUnlock(1);
        return;
    }
    p = vgiPathObject(path);
    if (!(p->caps & 4)) {
        vgiSetError(ctx, VG_PATH_CAPABILITY_ERROR);
        vgiUnlock(1);
        return;
    }
    if ((data == 0 | start < 0) || n <= 0 || start + n > p->numSegments) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        vgiUnlock(1);
        return;
    }
    if ((p->datatype == 1 && !vgiIsAligned(data, 2)) || ((vgiIsS32(p->datatype) || p->datatype == 3) && !vgiIsAligned(data, 4))) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        vgiUnlock(1);
        return;
    }
    if (!vgiPathModify(p, start, n, data))
        vgiSetError(ctx, VG_OUT_OF_MEMORY_ERROR);
    vgiUnlock(1);
}
