#include "vgi.h"

void vgRemovePathCapabilities(VGPath path, int caps)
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
    {
        VGIPath *p = vgiPathObject(path);
        int c = p->caps;
        p->caps = c & ~caps;
    }
    vgiUnlock(1);
}
