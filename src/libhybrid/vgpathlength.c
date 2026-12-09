#include "vgi.h"

typedef struct VGICacheHolder {
    char pad[64];
    struct {
        int unk00[8];
        int built;
    } s;
} VGICacheHolder;

typedef struct VGILenCache {
    void *path;
    float *lengths;
} VGILenCache;

extern int vgiPathCacheBuild(VGIPath *p, VGILenCache *c) __asm__("FUN_00032de0");

int vgiPathLength(VGIPath *p, VGILenCache *c, int start, int n, float *length)
{
    float lo;
    if (((VGICacheHolder *)p)->s.built == 0 || c->path != p) {
        if (!vgiPathCacheBuild(p, c))
            return 0;
    }
    if (start > 0)
        lo = c->lengths[start - 1];
    else
        lo = 0.0f;
    *length = c->lengths[start + n - 1] - lo;
    return 1;
}
