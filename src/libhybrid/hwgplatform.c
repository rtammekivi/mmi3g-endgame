#include <stdio.h>
#include <string.h>
#include "hwg.h"

typedef struct HWGPathNode {
    char *path;
    struct HWGPathNode *next;
} HWGPathNode;

typedef struct HWGPathList {
    HWGPathNode *head;
    HWGPathNode *tail;
    void *ctx;
} HWGPathList;

typedef struct HWGImageBackend {
    void *(*create)(void *ctx);
    void (*destroy)(void *lib);
    HWGImageCodec codec;
} HWGImageBackend;

typedef struct HWGSurface {
    void *ctx;
    int unk04;
    int refs;
    int unk0c;
    HWGDisplay *display;
    void *target;
} HWGSurface;

struct HWGPlatform {
    void *ctx;
    int unk04;
    int refs;
    void *impl;
    void *gl;
    HWGContextImpl *current;
    HWGSurface *surface;
    HWGDisplay *displays[2];
    HWGImageBackend *backend;
    void *imageLib;
    void *queue;
};

extern void hgLogInfo(int level, const char *msg);
extern int hgObjectLink(void *a, void *b) __asm__("hgRefAdd");
extern void *hgFontManagerCreate(void *ctx, int n, HWGPathList *paths) __asm__("FUN_00006dd4");
extern void hgFontManagerDestroy(void *m) __asm__("FUN_00006e54");
extern void *hgfCreate(void *ctx);
extern void hgfDestroy(void *p);
extern int hgfGetError(void *p);
extern void *hgfDisplayCreate(void *p, int idx);
extern void hgfDisplayDestroy(void *d);
extern int hgfMakeCurrent(void *d, void *t, void *c);
extern int hgfSwap(void *d, void *t);
extern HWGImageBackend *hgiGetFunctions(void);
extern HWGImageBackend *hglGetNull(void);
extern char *hgjStringUTFDefault(HGJString *s);
extern void hgjStringRelease(HGJString *s);
extern HWGContextImpl *HWGContextImpl_create(HWGDisplay *d);
extern void HWGContextImpl_setSurface(HWGContextImpl *c, void *s);
extern void *HWGLoadQueue_create(void *ctx);
extern HWGSurface *HWGPlatformSurfaceImpl_create(HWGDisplay *d, void *win);

void HWGPlatform_destroy(HWGPlatform *p);
HWGDisplay *HWGDisplay_create(int id, HWGPlatform *p);
void HWGDisplay_destroy(HWGDisplay *d);

void HWGPlatform_checkLibraryVersion(void *ctx, HGJString *s)
{
    const char *v = "20080626";
    char *j;

    printf("Audi-2D library version: %s\n", v);
    if (strcmp(v, "IGNORE") == 0) {
        hgLogInfo(0, "Ignoring version information");
        return;
    }
    if ((s == 0) | (v == 0)) {
        hgLogInfo(0, "No version info, assuming development build");
        return;
    }
    j = hgjStringUTFDefault(s);
    if (j == 0) {
        hgOutOfMemory(ctx);
        return;
    }
    if (strcmp(v, j) != 0)
        hgError(ctx, 6, "Java and native library version mismatch");
    hgjStringRelease(s);
}

HWGPathList *HWGPlatform_createPathList(void *ctx)
{
    HWGPathList *l = hgAlloc(ctx, sizeof(HWGPathList), 0, 0, 0);

    if (l == 0) {
        hgOutOfMemory(ctx);
        return 0;
    }
    l->head = 0;
    l->tail = 0;
    l->ctx = ctx;
    return l;
}

void HWGPlatform_destroyPathList(HWGPathList *l)
{
    void *ctx = l->ctx;
    HWGPathNode *n = l->head;

    while (n != 0) {
        HWGPathNode *next = n->next;

        hgFree(ctx, n);
        n = next;
    }
    hgFree(ctx, l);
}

void HWGPlatform_addFontPath(HWGPathList *l, HGJString *s, void *ctx)
{
    char *p;
    int n;
    HWGPathNode *node;

    if (s == 0)
        return;
    p = hgjStringUTFDefault(s);
    if (p == 0) {
        hgOutOfMemory(ctx);
        return;
    }
    n = strlen(p);
    node = hgAlloc(l->ctx, n + 9, 0, 0, 0);
    if (node == 0) {
        hgjStringRelease(s);
        hgOutOfMemory(ctx);
        return;
    }
    node->path = (char *)(node + 1);
    memcpy(node->path, p, n + 1);
    node->next = 0;
    if (l->tail == 0)
        l->head = node;
    else
        l->tail->next = node;
    l->tail = node;
    hgjStringRelease(s);
}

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

void HWGPlatform_deinitDisplays(HWGPlatform *p)
{
    int i;

    for (i = 0; i < 2; i++) {
        HWGPlatform *q = (HWGPlatform *)(i * 4 + (int)p);

        if (q->displays[0] != 0) {
            hgObjectAbort(q->displays[0]);
            q->displays[0] = 0;
        }
    }
    if (p->queue != 0) {
        hgObjectAbort(p->queue);
        p->queue = 0;
    }
}

void HWGPlatform_destroy(HWGPlatform *p)
{
    if (p->impl != 0)
        hgFontManagerDestroy(p->impl);
    if (p->gl != 0)
        hgfDestroy(p->gl);
    if (p->imageLib != 0)
        p->backend->destroy(p->imageLib);
    hgObjectDone(p);
    hgFree(p->ctx, p);
}

void *hwgPlatformImpl(HWGPlatform *p)
{
    return p->impl;
}

void *hwgPlatformGL(HWGPlatform *p)
{
    return p->gl;
}

HWGContextImpl *hwgPlatformCurrent(HWGPlatform *p)
{
    return p->current;
}

HWGDisplay *HWGPlatform_getDisplay(HWGPlatform *p, unsigned id)
{
    void *ctx = p->ctx;

    if (id > 1) {
        hgError(ctx, 2, "Invalid display ID");
        return 0;
    }
    if (p->displays[id] == 0) {
        HWGDisplay *d = HWGDisplay_create(id, p);

        if (d == 0)
            return 0;
        p->displays[id] = d;
        if (!hgObjectLink(p, d))
            return 0;
    }
    return p->displays[id];
}

HWGContextImpl *HWGPlatform_createContext(HWGPlatform *p, HWGDisplay *d)
{
    return HWGContextImpl_create(d);
}

HWGSurface *HWGPlatform_createWindowSurface(HWGPlatform *p, HWGDisplay *d, void *win)
{
    return HWGPlatformSurfaceImpl_create(d, win);
}

void HWGPlatform_makeCurrent(HWGPlatform *p, HWGContextImpl *c, HWGSurface *s)
{
    void *ctx = p->ctx;

    if (((c != 0) & (s == 0)) || ((c == 0) & (s != 0))) {
        hgError(ctx, 2, "Either both or neither of context and surface must be null");
        return;
    }
    if (((s != 0) & (c != 0)) && s->display != c->display) {
        hgError(ctx, 2, "Context and Surface belong to different displays");
        return;
    }
    if (p->surface != 0)
        p->surface->refs--;
    if (p->current != 0)
        p->current->refs--;
    if ((c == 0) & (s == 0)) {
        if (p->surface != 0)
            hgfMakeCurrent(p->surface->display->hgf, 0, 0);
        p->surface = 0;
        p->current = 0;
        return;
    }
    hgfMakeCurrent(s->display->hgf, s->target, c->gl);
    p->surface = s;
    p->current = c;
    HWGContextImpl_setSurface(c, s);
    c->refs++;
    s->refs++;
}

void HWGPlatform_swapBuffers(HWGPlatform *p, HWGSurface *s)
{
    void *ctx = p->ctx;

    if (hgfSwap(s->display->hgf, s->target) == 0) {
        char *m = hgAlloc(ctx, 20, 0, 0, 0);

        snprintf(m, 20, "Platform error %d", hgfGetError(p->gl));
        hgError(ctx, 6, m);
        hgFree(ctx, m);
        return;
    }
    if (p->surface == s && p->current != 0)
        HWGContextImpl_setSurface(p->current, p->surface);
}

HWGDisplay *HWGDisplay_create(int id, HWGPlatform *p)
{
    void *ctx = p->ctx;
    HWGDisplay *d = hgAllocChecked(ctx, sizeof(HWGDisplay), 0, 0, 0);

    if (d == 0)
        return 0;
    if (!hgObjectCreate(d, 3, 1, (void (*)(void *))HWGDisplay_destroy, ctx)) {
        hgFree(ctx, p);
        return 0;
    }
    p->refs = 0;
    d->platform = p;
    d->hgf = hgfDisplayCreate(p->gl, id);
    if (d->hgf == 0) {
        hgObjectAbort(d);
        hgError(ctx, 6, "Couldn't initialize display");
        return 0;
    }
    if (hgObjectLink(d, p))
        return d;
    hgObjectAbort(d);
    return 0;
}

void HWGDisplay_destroy(HWGDisplay *d)
{
    void *ctx = d->ctx;

    if (d->hgf != 0) {
        hgfDisplayDestroy(d->hgf);
        d->hgf = 0;
    }
    hgObjectDone(d);
    hgFree(ctx, d);
}

HWGImageCodec *hwgPlatformCodec(HWGPlatform *p)
{
    return &p->backend->codec;
}

void *hwgPlatformImageLib(HWGPlatform *p)
{
    return p->imageLib;
}

void *HWGPlatform_getLoadQueue(HWGPlatform *p)
{
    return p->queue;
}
