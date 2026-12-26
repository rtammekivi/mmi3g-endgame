#include <string.h>
#include "hwgplatform.h"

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
