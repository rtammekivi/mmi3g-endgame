#include <stdio.h>
#include <string.h>
#include "hwgplatform.h"

extern void *hgFontManagerCreate(void *ctx, int n, HWGPathList *paths);
extern void *hgBitmapFontManagerCreate(void *ctx, int n, HWGPathList *paths);
extern void *hgfCreate(void *ctx);
extern HWGImageBackend *hgiGetFunctions(void);
extern HWGImageBackend *hglGetNull(void);
extern void *HWGLoadQueue_create(void *ctx);

HWGPlatform *HWGPlatform_create(void *ctx, HWGPathList *paths)
{
    HWGPlatform *p = hgAllocChecked(ctx, sizeof(HWGPlatform), 0, 0, 0);
    int i;

    if (p == 0) {
        HWGPlatform_destroyPathList(paths);
        return 0;
    }
    memset(p, 0, sizeof(HWGPlatform));
    if (!hgObjectCreate(p, 3, 0, (void (*)(void *))HWGPlatform_destroy, ctx)) {
        hgFree(ctx, p);
        HWGPlatform_destroyPathList(paths);
        return 0;
    }
    p->refs = 0;
    p->impl = hgFontManagerCreate(ctx, 74, paths);
    p->fonts = hgBitmapFontManagerCreate(ctx, 74, paths);
    if (p->impl == 0)
        printf("No valid font files located in the following search path: %s\n", paths->head->path);
    HWGPlatform_destroyPathList(paths);
    if (p->impl == 0) {
        hgObjectAbort(p);
        hgError(ctx, 6, "No valid font files located!");
        return 0;
    }
    p->current = 0;
    for (i = 0; i < 2; i++)
        p->displays[i] = 0;
    p->gl = hgfCreate(ctx);
    if (p->gl == 0) {
        hgError(ctx, 6, "Error creating platform backend!");
        return 0;
    }
    p->backend = hgiGetFunctions();
    if (p->backend == 0) {
        p->backend = hglGetNull();
        if (p->backend == 0) {
            hgError(ctx, 6, "Error getting image loader backend!");
            return 0;
        }
    }
    p->imageLib = p->backend->create(ctx);
    if (hgHasError(ctx))
        return 0;
    p->queue = HWGLoadQueue_create(ctx);
    if (p->queue == 0) {
        hgError(ctx, 6, "Error creating load queue.");
        return 0;
    }
    if (!hgObjectLink(p, p->queue))
        return 0;
    return p;
}
