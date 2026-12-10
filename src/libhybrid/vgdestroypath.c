#include "vgi.h"

void vgDestroyPath(VGPath path)
{
    VGIContext *ctx = vgiGetContext(1);
    if (ctx == 0)
        return;
    vgiLock(1);
    if (!vgiIsPath(ctx, path)) {
        vgiSetError(ctx, VG_BAD_HANDLE_ERROR);
        vgiUnlock(1);
        return;
    }
    vgiReleasePath(ctx, path);
    vgiUnlock(1);
}
